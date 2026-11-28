#pragma once
// Private NetTrace sink. No gameplay state or protocol depends on this policy.
#include <windows.h>
#include <io.h>
#include <fcntl.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cctype>
#include <cstdarg>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <filesystem>
#include <map>
#include <mutex>
#include <regex>
#include <string>
#include <thread>
#include <vector>

namespace LawnNet::TraceDetail
{
class Log
{
public:
    static constexpr uint64_t FileLimit=2ULL*1024*1024, RetentionLimit=24ULL*1024*1024;
    Log():mFlusher([this]{std::unique_lock<std::mutex> lock(mMutex);while(!mStop){mWake.wait_for(lock,std::chrono::seconds(1));if(mFile){const auto now=GetTickCount64();for(auto& item:mFormats)if(now-item.second.at>=(item.second.important?1000ULL:10000ULL)){Summary(item.first,item.second);item.second.at=now;}if(mFile){const auto before=mFull?GetTickCount64():0;fflush(mFile);if(mFull)IoMarker("TRACE_IO_FLUSH",0,0,GetTickCount64()-before);}}}}){}
    ~Log(){{std::lock_guard<std::mutex> lock(mMutex);mStop=true;}mWake.notify_all();mFlusher.join();Close();}
    void Open(const std::filesystem::path& directory,const char* role,bool full,unsigned protocol)
    {
        std::lock_guard<std::mutex> lock(mMutex);CloseLocked();mFull=full;mDiagnostics.store(full,std::memory_order_relaxed);mSequence=0;mFormats.clear();
        std::error_code ec;std::filesystem::create_directories(directory,ec);if(ec)return;
        mDirectory=std::filesystem::absolute(directory,ec).lexically_normal();if(ec||!SafeDirectory())return;
        SYSTEMTIME t{};GetLocalTime(&t);char stem[128];
        const char* safeRole=role&&std::string(role)=="host"?"host":role&&std::string(role)=="client"?"client":"unknown";
        sprintf_s(stem,"coop_%s%04u%02u%02u_%02u%02u%02u_%s_%lu_",full?"full_":"",t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond,safeRole,GetCurrentProcessId());mStem=stem;
        if(!NewPart())return;
        char header[256];sprintf_s(header,"PvZ Co-op diagnostic trace role=%s protocol=%u pid=%lu policy=%s fileLimit=%llu retentionLimit=%llu\n",safeRole,protocol,GetCurrentProcessId(),full?"FULL_EXPLICIT_UNBOUNDED":"BUFFERED_AGGREGATED",FileLimit,RetentionLimit);
        Raw(header);fflush(mFile);Prune();
    }
    void Close(){std::lock_guard<std::mutex> lock(mMutex);CloseLocked();}
    void Write(const char* format,va_list args)
    {
        const bool diagnostic=mDiagnostics.load(std::memory_order_relaxed);
        const auto before=diagnostic?GetTickCount64():0;
        std::unique_lock<std::mutex> lock(mMutex);
        // Declared after the lock: every return records after the original event,
        // while the file is still protected, including the full-trace fast path.
        ProducerObservation observation(*this,diagnostic&&mFull,diagnostic?GetTickCount64()-before:0);
        if(!mFile||!format)return;
        char message[16384];const int length=vsnprintf(message,sizeof(message),format,args);
        if(length<0)strcpy_s(message,"[trace formatting failed]");
        else if(size_t(length)>=sizeof(message))strcpy_s(message+sizeof(message)-32,32," [trace truncated at 16KiB]");
        if(mFull){Emit(message);return;}
        const bool important=Important(message);const ULONGLONG now=GetTickCount64();
        std::string key(format, strnlen_s(format,2048));
        auto found=mFormats.find(key);
        if(found==mFormats.end())
        {
            if(mFormats.size()>=256){auto oldest=mFormats.begin();Summary(oldest->first,oldest->second);mFormats.erase(oldest);}
            found=mFormats.emplace(std::move(key),Entry{}).first;
        }
        auto& entry=found->second;++entry.total;entry.important|=important;
        entry.latest.assign(message,(std::min)(size_t(2048),strlen(message)));
        if(entry.total<=3){Emit(message);entry.at=now;if(important)fflush(mFile);return;}
        ++entry.suppressed;
        if(now-entry.at>=(entry.important?1000ULL:10000ULL)){Summary(found->first,entry);entry.at=now;}
    }
private:
    struct ProducerObservation
    {
        Log& log;bool enabled;ULONGLONG wait;
        ProducerObservation(Log& owner,bool active,ULONGLONG waited):log(owner),enabled(active),wait(waited)
        {log.mProducerIoMs=0;log.mMeasureProducerIo=enabled;}
        ~ProducerObservation()
        {
            log.mMeasureProducerIo=false;
            if(enabled)log.IoMarker("TRACE_IO_STALL",wait,log.mProducerIoMs,0);
        }
    };
    struct Entry{uint64_t total=0,suppressed=0;ULONGLONG at=0;bool important=false;std::string latest;};
    std::mutex mMutex;std::condition_variable mWake;bool mStop=false,mFull=false;
    std::atomic<bool> mDiagnostics{false};bool mMeasureProducerIo=false;ULONGLONG mProducerIoMs=0;
    FILE* mFile=nullptr;uint64_t mBytes=0;unsigned mSequence=0;std::filesystem::path mDirectory,mCurrent;std::string mStem;
    std::map<std::string,Entry> mFormats;
    std::thread mFlusher;
    static bool Important(std::string message)
    {
        for(char& c:message)c=char(tolower(static_cast<unsigned char>(c)));
        // Status fields commonly say failed=0 or error= with an empty value.
        for(const char* harmless:{"failed=0","error=0","error=none","error= ","error=\"\""})
            for(size_t p=message.find(harmless);p!=std::string::npos;p=message.find(harmless))message.erase(p,strlen(harmless));
        if(message.size()>=6&&message.compare(message.size()-6,6,"error=")==0)message.resize(message.size()-6);
        for(const char* word:{"error","fail","reject","invalid","mismatch","timeout","corrupt","desync","fatal","assert","seq-gap","exception"})if(message.find(word)!=std::string::npos)return true;
        return false;
    }
    bool SafeDirectory() const
    {
        std::filesystem::path path;
        for(const auto& component:mDirectory){path/=component;if(path==path.root_name())continue;const DWORD attr=GetFileAttributesW(path.c_str());if(attr==INVALID_FILE_ATTRIBUTES||(attr&FILE_ATTRIBUTE_REPARSE_POINT))return false;}
        return true;
    }
    bool NewPart()
    {
        if(!SafeDirectory())return false;
        while(mSequence<1000000)
        {
            char suffix[32];sprintf_s(suffix,"%06u.log",mSequence++);mCurrent=mDirectory/(mStem+suffix);
            HANDLE handle=CreateFileW(mCurrent.c_str(),GENERIC_WRITE,FILE_SHARE_READ,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
            if(handle==INVALID_HANDLE_VALUE){if(GetLastError()==ERROR_FILE_EXISTS)continue;return false;}
            const int fd=_open_osfhandle(reinterpret_cast<intptr_t>(handle),_O_WRONLY|_O_BINARY);
            if(fd<0){CloseHandle(handle);return false;}mFile=_fdopen(fd,"wb");if(!mFile){_close(fd);return false;}
            setvbuf(mFile,nullptr,_IOFBF,64*1024);mBytes=0;return true;
        }
        return false;
    }
    void Prune()
    {
        if(mFull||!SafeDirectory())return;
        struct Item{std::filesystem::path path;uint64_t size;std::filesystem::file_time_type time;};std::vector<Item> files;uint64_t total=mBytes;
        static const std::wregex owned(L"^coop_[0-9]{8}_[0-9]{6}_(host|client|unknown)_[0-9]+(_[0-9]{6})?\\.log$");
        std::error_code ec;
        for(std::filesystem::directory_iterator it(mDirectory,ec),end;!ec&&it!=end;it.increment(ec))
        {
            const auto path=it->path();const DWORD attr=GetFileAttributesW(path.c_str());
            if(path==mCurrent||attr==INVALID_FILE_ATTRIBUTES||(attr&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))||!std::regex_match(path.filename().wstring(),owned))continue;
            const auto size=it->file_size(ec);if(ec)break;const auto time=it->last_write_time(ec);if(ec)break;files.push_back({path,size,time});total+=size;
        }
        std::sort(files.begin(),files.end(),[](const Item& a,const Item& b){return a.time<b.time;});
        for(const auto& item:files)
        {
            // Reserve one complete current part. An exclusive handle protects live
            // writers and denies path replacement while marking this exact file.
            if(total+FileLimit<=RetentionLimit)break;
            if(!SafeDirectory())break;
            HANDLE file=CreateFileW(item.path.c_str(),DELETE|FILE_READ_ATTRIBUTES,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
            if(file==INVALID_HANDLE_VALUE)continue;BY_HANDLE_FILE_INFORMATION info{};
            if(GetFileInformationByHandle(file,&info)&&!(info.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT)))
            {FILE_DISPOSITION_INFO remove{TRUE};if(SetFileInformationByHandle(file,FileDispositionInfo,&remove,sizeof(remove)))total-=item.size;}
            CloseHandle(file);
        }
    }
    void Raw(const char* text){if(mFile){const size_t length=strlen(text);mBytes+=fwrite(text,1,length,mFile);}}
    void IoMarker(const char* tag,ULONGLONG wait,ULONGLONG emit,ULONGLONG flush)
    {
        if(!mFile||!mFull||(wait<=50&&emit<=50&&flush<=50))return;
        char message[192];sprintf_s(message,"%s waitMs=%llu emitIoMs=%llu workerFlushMs=%llu thresholdMs=50 diagnostic=1",tag,wait,emit,flush);
        // Direct sink only: never calls NetTrace/Write or measures its own marker.
        Emit(message);
    }
    void Emit(const char* message)
    {
        if(!mFile)return;SYSTEMTIME t{};GetLocalTime(&t);char prefix[96];sprintf_s(prefix,"[%04u-%02u-%02u %02u:%02u:%02u] [tid=%lu] ",t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond,GetCurrentThreadId());
        const uint64_t bytes=strlen(prefix)+strlen(message)+1;
        if(!mFull&&mBytes+bytes>FileLimit){fclose(mFile);mFile=nullptr;if(!NewPart())return;Prune();}
        const auto ioAt=mMeasureProducerIo?GetTickCount64():0;
        Raw(prefix);Raw(message);Raw("\n");
        if(mMeasureProducerIo)mProducerIoMs+=GetTickCount64()-ioAt;
    }
    void Summary(const std::string&,Entry& entry)
    {
        if(!entry.suppressed)return;char counts[160];sprintf_s(counts,"TRACE_REPEAT total=%llu suppressed=%llu important=%d latest=",entry.total,entry.suppressed,entry.important?1:0);
        Emit((std::string(counts)+entry.latest).c_str());entry.suppressed=0;if(entry.important&&mFile)fflush(mFile);
    }
    void CloseLocked(){if(!mFile)return;for(auto& item:mFormats)Summary(item.first,item.second);Emit("--- trace closed ---");if(mFile)fclose(mFile);mFile=nullptr;mFormats.clear();}
};
}
