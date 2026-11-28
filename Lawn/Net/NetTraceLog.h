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
#include <deque>
#include <filesystem>
#include <map>
#include <memory>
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
    static constexpr size_t QueueByteLimit=8ULL*1024*1024, QueueRecordLimit=8192;
    // Internal deterministic test seam. Production uses the null default; no
    // environment switch or callback ever runs on a producer thread.
    using WorkerIoHook=void(*)(void*);
    explicit Log(WorkerIoHook hook=nullptr,void* context=nullptr):mWorkerHook(hook),mWorkerContext(context),mFlusher([this]{Run();}){}
    ~Log()
    {
        try{Close();}catch(...){}
        {std::lock_guard<std::mutex> lock(mMutex);mStop=true;}
        mWake.notify_all();mFlusher.join();
    }
    void Open(const std::filesystem::path& directory,const char* role,bool full,unsigned protocol)
    {
        std::lock_guard<std::mutex> control(mControlMutex);
        auto completion=std::make_shared<Completion>();
        Work work;work.kind=Kind::Open;work.directory=directory;work.full=full;work.protocol=protocol;work.completion=completion;
        work.role=role&&std::string(role)=="host"?"host":role&&std::string(role)=="client"?"client":"unknown";
        {
            std::lock_guard<std::mutex> lock(mMutex);
            if(mWorkerExited.load(std::memory_order_relaxed))return;
            SummariesLocked();GapLocked();mFormats.clear();mFull=full;
            ++mQueuedRecords;mQueue.push_back(std::move(work));mAccepting.store(true,std::memory_order_relaxed);
            mDroppedRecords.store(0,std::memory_order_relaxed);mSinkFailed.store(false,std::memory_order_relaxed);
        }
        mWake.notify_one();Wait(completion);
    }
    void Flush(){Barrier(Kind::Flush);}
    void Close(){Barrier(Kind::Close);}
    uint64_t DroppedRecords()const{return mDroppedRecords.load(std::memory_order_relaxed);}
    bool SinkFailed()const{return mSinkFailed.load(std::memory_order_relaxed);}
    void Write(const char* format,va_list args)
    {
        if(!format||!mAccepting.load(std::memory_order_relaxed))return;
        const Stamp stamp=CaptureStamp();
        char message[16384];const int length=vsnprintf(message,sizeof(message),format,args);
        if(length<0)strcpy_s(message,"[trace formatting failed]");
        else if(size_t(length)>=sizeof(message))strcpy_s(message+sizeof(message)-32,32," [trace truncated at 16KiB]");
        {
            std::lock_guard<std::mutex> lock(mMutex);
            if(!mAccepting.load(std::memory_order_relaxed))return;
            if(mFull)EnqueueLocked(stamp,message,false);
            else
            {
                const bool important=Important(message);const ULONGLONG now=GetTickCount64();
                std::string key(format,strnlen_s(format,2048));auto found=mFormats.find(key);
                if(found==mFormats.end())
                {
                    if(mFormats.size()>=256){auto oldest=mFormats.begin();SummaryLocked(oldest->second);mFormats.erase(oldest);}
                    found=mFormats.emplace(std::move(key),Entry{}).first;
                }
                auto& entry=found->second;++entry.total;entry.important|=important;
                entry.latest.assign(message,(std::min)(size_t(2048),strlen(message)));entry.stamp=stamp;
                if(entry.total<=3){EnqueueLocked(stamp,message,important);entry.at=now;}
                else{++entry.suppressed;if(now-entry.at>=(entry.important?1000ULL:10000ULL)){SummaryLocked(entry);entry.at=now;}}
            }
        }
        mWake.notify_one();
    }
private:
    struct Stamp{SYSTEMTIME time{};DWORD tid=0;};
    struct Completion{std::mutex mutex;std::condition_variable wake;bool done=false;};
    enum class Kind{Record,Open,Flush,Close};
    struct Work
    {
        Kind kind=Kind::Record;std::string line,role;std::filesystem::path directory;
        bool full=false,flush=false;unsigned protocol=0;std::shared_ptr<Completion> completion;
    };
    struct Entry{uint64_t total=0,suppressed=0;ULONGLONG at=0;bool important=false;std::string latest;Stamp stamp;};
    std::mutex mMutex,mControlMutex;std::condition_variable mWake;bool mStop=false,mFull=false;
    std::atomic<bool> mAccepting{false},mSinkFailed{false},mWorkerExited{false};std::atomic<uint64_t> mDroppedRecords{0};
    std::deque<Work> mQueue;size_t mQueuedBytes=0,mQueuedRecords=0;
    uint64_t mGapRecords=0,mGapBytes=0;Stamp mGapFirst,mGapLast;
    std::map<std::string,Entry> mFormats;
    // The worker owns every field below. No filesystem/stdio operation uses mMutex.
    FILE* mFile=nullptr;bool mSinkFull=false;uint64_t mBytes=0;unsigned mSequence=0;
    std::filesystem::path mDirectory,mCurrent;std::string mStem;
    WorkerIoHook mWorkerHook=nullptr;void* mWorkerContext=nullptr;std::thread mFlusher;
    static Stamp CaptureStamp(){Stamp stamp;GetLocalTime(&stamp.time);stamp.tid=GetCurrentThreadId();return stamp;}
    static std::string Line(const Stamp& stamp,const char* message)
    {
        const auto& t=stamp.time;char prefix[96];sprintf_s(prefix,"[%04u-%02u-%02u %02u:%02u:%02u] [tid=%lu] ",t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond,stamp.tid);
        std::string line;line.reserve(strlen(prefix)+strlen(message)+1);line.append(prefix);line.append(message);line.push_back('\n');return line;
    }
    static void Wait(const std::shared_ptr<Completion>& completion)
    {std::unique_lock<std::mutex> lock(completion->mutex);completion->wake.wait(lock,[&]{return completion->done;});}
    static void Complete(const std::shared_ptr<Completion>& completion)
    {if(completion){{std::lock_guard<std::mutex> lock(completion->mutex);completion->done=true;}completion->wake.notify_all();}}
    void Barrier(Kind kind)
    {
        std::lock_guard<std::mutex> control(mControlMutex);
        auto completion=std::make_shared<Completion>();Work work;work.kind=kind;work.completion=completion;
        {
            std::lock_guard<std::mutex> lock(mMutex);
            if(mWorkerExited.load(std::memory_order_relaxed))return;
            SummariesLocked();GapLocked();++mQueuedRecords;mQueue.push_back(std::move(work));
            if(kind==Kind::Close){mAccepting.store(false,std::memory_order_relaxed);mFormats.clear();}
        }
        mWake.notify_one();Wait(completion);
    }
    void GapLocked()
    {
        if(!mGapRecords)return;
        char message[384];sprintf_s(message,"TRACE_QUEUE_OVERFLOW droppedRecords=%llu droppedBytes=%llu firstTid=%lu lastTid=%lu evidenceIncomplete=1 policy=DROP_NEW_EXPLICIT_GAP queueByteLimit=%zu queueRecordLimit=%zu",mGapRecords,mGapBytes,mGapFirst.tid,mGapLast.tid,QueueByteLimit,QueueRecordLimit);
        Work work;work.line=Line(mGapFirst,message);mQueuedBytes+=work.line.size();++mQueuedRecords;
        mQueue.push_back(std::move(work));mGapRecords=0;mGapBytes=0;
    }
    void EnqueueLocked(const Stamp& stamp,const char* message,bool flush)
    {
        auto line=Line(stamp,message);
        // Reserve one bounded gap record (<=512 bytes) and one lifecycle control.
        // Existing gaps count against both caps; a stream of service records
        // therefore cannot bypass the record/byte limits.
        const size_t extraRecords=mGapRecords?2:1,extraBytes=line.size()+(mGapRecords?512:0);
        if(mQueuedRecords+extraRecords>QueueRecordLimit-2||mQueuedBytes>QueueByteLimit-512||extraBytes>QueueByteLimit-512-mQueuedBytes)
        {
            if(!mGapRecords)mGapFirst=stamp;mGapLast=stamp;++mGapRecords;mGapBytes+=line.size();
            mDroppedRecords.fetch_add(1,std::memory_order_relaxed);return;
        }
        // A recovered queue records the gap before any later accepted message.
        GapLocked();Work work;work.line=std::move(line);work.flush=flush;
        mQueuedBytes+=work.line.size();++mQueuedRecords;mQueue.push_back(std::move(work));
    }
    void SummaryLocked(Entry& entry)
    {
        if(!entry.suppressed)return;char counts[160];sprintf_s(counts,"TRACE_REPEAT total=%llu suppressed=%llu important=%d latest=",entry.total,entry.suppressed,entry.important?1:0);
        EnqueueLocked(entry.stamp,(std::string(counts)+entry.latest).c_str(),entry.important);entry.suppressed=0;
    }
    void SummariesLocked(){for(auto& item:mFormats)SummaryLocked(item.second);}
    void Run() noexcept
    {
        try{Pump();}
        catch(...)
        {
            mSinkFailed.store(true,std::memory_order_relaxed);
            {
                std::lock_guard<std::mutex> lock(mMutex);
                mAccepting.store(false,std::memory_order_relaxed);
            }
            // Fatal-worker Close/Flush barriers cannot complete before close I/O.
            // New controls may queue while this close runs; they wait below.
            if(mFile){fclose(mFile);mFile=nullptr;}
            std::deque<Work> pending;
            {
                std::lock_guard<std::mutex> lock(mMutex);
                mWorkerExited.store(true,std::memory_order_relaxed);
                mAccepting.store(false,std::memory_order_relaxed);mSinkFailed.store(true,std::memory_order_relaxed);
                pending.swap(mQueue);mQueuedBytes=0;mQueuedRecords=0;
            }
            for(auto& work:pending)Complete(work.completion);
        }
    }
    void Pump()
    {
        using Clock=std::chrono::steady_clock;auto deadline=Clock::now()+std::chrono::seconds(1);
        for(;;)
        {
            std::deque<Work> batch;bool periodic=false;
            {
                std::unique_lock<std::mutex> lock(mMutex);
                mWake.wait_until(lock,deadline,[&]{return mStop||!mQueue.empty()||mGapRecords;});
                if(mStop&&mQueue.empty()&&!mGapRecords)break;
                periodic=Clock::now()>=deadline;
                if(periodic)
                {
                    const auto now=GetTickCount64();for(auto& item:mFormats)if(now-item.second.at>=(item.second.important?1000ULL:10000ULL)){SummaryLocked(item.second);item.second.at=now;}
                }
                GapLocked();batch.swap(mQueue);mQueuedBytes=0;mQueuedRecords=0;
            }
            // This hook deliberately blocks outside the producer lock in tests.
            try{if(mWorkerHook)mWorkerHook(mWorkerContext);}catch(...){mSinkFailed.store(true,std::memory_order_relaxed);}
            for(auto& work:batch)
            {
                try
                {
                    switch(work.kind)
                    {
                    case Kind::Record:SinkEmit(work.line);if(work.flush)SinkFlush();break;
                    case Kind::Open:SinkOpen(work);break;
                    case Kind::Flush:SinkFlush();break;
                    case Kind::Close:SinkClose();break;
                    }
                }
                catch(...){mSinkFailed.store(true,std::memory_order_relaxed);if(mFile){fclose(mFile);mFile=nullptr;}}
                Complete(work.completion);
            }
            if(periodic)
            {
                try{SinkFlush();}catch(...){mSinkFailed.store(true,std::memory_order_relaxed);if(mFile){fclose(mFile);mFile=nullptr;}}
                deadline=Clock::now()+std::chrono::seconds(1);
            }
        }
        SinkClose(); // Stop also closes the worker-owned sink if a caller failed to enqueue Close.
    }
    void SinkOpen(const Work& work)
    {
        SinkClose();mSinkFull=work.full;mSequence=0;
        std::error_code ec;std::filesystem::create_directories(work.directory,ec);if(ec){mSinkFailed.store(true,std::memory_order_relaxed);return;}
        mDirectory=std::filesystem::absolute(work.directory,ec).lexically_normal();if(ec||!SafeDirectory()){mSinkFailed.store(true,std::memory_order_relaxed);return;}
        SYSTEMTIME t{};GetLocalTime(&t);char stem[128];
        sprintf_s(stem,"coop_%s%04u%02u%02u_%02u%02u%02u_%s_%lu_",mSinkFull?"full_":"",t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond,work.role.c_str(),GetCurrentProcessId());mStem=stem;
        if(!NewPart()){mSinkFailed.store(true,std::memory_order_relaxed);return;}
        char header[384];sprintf_s(header,"PvZ Co-op diagnostic trace role=%s protocol=%u pid=%lu policy=%s fileLimit=%llu retentionLimit=%llu queueByteLimit=%zu queueRecordLimit=%zu overflow=DROP_NEW_EXPLICIT_GAP\n",work.role.c_str(),work.protocol,GetCurrentProcessId(),mSinkFull?"FULL_EXPLICIT_UNBOUNDED":"BUFFERED_AGGREGATED",FileLimit,RetentionLimit,QueueByteLimit,QueueRecordLimit);
        Raw(header);SinkFlush();Prune();
    }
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
        if(mSinkFull||!SafeDirectory())return;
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
    void Raw(const char* text)
    {
        if(!mFile)return;const size_t length=strlen(text),written=fwrite(text,1,length,mFile);mBytes+=written;
        if(written!=length)mSinkFailed.store(true,std::memory_order_relaxed);
    }
    void SinkEmit(const std::string& line)
    {
        if(!mFile)return;
        if(!mSinkFull&&mBytes+line.size()>FileLimit){fclose(mFile);mFile=nullptr;if(!NewPart()){mSinkFailed.store(true,std::memory_order_relaxed);return;}Prune();}
        Raw(line.c_str());
    }
    void SinkFlush()
    {
        if(!mFile)return;const auto before=mSinkFull?GetTickCount64():0;
        if(fflush(mFile))mSinkFailed.store(true,std::memory_order_relaxed);
        const auto elapsed=mSinkFull?GetTickCount64()-before:0;
        if(elapsed>50)
        {char message[192];sprintf_s(message,"TRACE_IO_FLUSH waitMs=0 emitIoMs=0 workerFlushMs=%llu thresholdMs=50 diagnostic=1",elapsed);SinkEmit(Line(CaptureStamp(),message));}
    }
    void SinkClose()
    {
        if(!mFile)return;SinkEmit(Line(CaptureStamp(),"--- trace closed ---"));
        if(mFile&&fclose(mFile))mSinkFailed.store(true,std::memory_order_relaxed);mFile=nullptr;
    }
};
}
