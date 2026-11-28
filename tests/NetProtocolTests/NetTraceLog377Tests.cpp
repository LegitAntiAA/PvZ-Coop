#include "../../Lawn/Net/NetTraceLog.h"
#include <atomic>
#include <fstream>
#include <iostream>

namespace
{
namespace fs=std::filesystem;
using LawnNet::TraceDetail::Log;

void Write(Log& log,const char* format,...)
{
    va_list args;va_start(args,format);log.Write(format,args);va_end(args);
}

std::string Read(const fs::path& path)
{
    std::ifstream in(path,std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(in),{});
}

std::string Logs(const fs::path& directory)
{
    std::string text;
    for(const auto& file:fs::directory_iterator(directory))
        if(file.path().extension()==L".log")text+=Read(file.path());
    return text;
}

struct PrivateDirectory
{
    fs::path base,path;
    bool created=false;
    PrivateDirectory()
    {
        base=fs::canonical(fs::temp_directory_path());
        static std::atomic<unsigned> serial{0};
        for(int attempt=0;attempt<32&&!created;++attempt)
        {
            LARGE_INTEGER time{};QueryPerformanceCounter(&time);
            path=base/(L"PvZNetTrace377_"+std::to_wstring(GetCurrentProcessId())+L"_"+
                std::to_wstring(time.QuadPart)+L"_"+std::to_wstring(++serial));
            created=fs::create_directory(path);
        }
        if(!created)throw std::runtime_error("Cannot create private logger fixture directory");
    }
    bool Cleanup() noexcept
    {
        try
        {
            if(!created)return true;
            if(path.parent_path()!=base||path.filename().wstring().rfind(L"PvZNetTrace377_",0)!=0)return false;
            // Refuse recursive removal if the target or any descendant is an alias.
            fs::path component;
            for(const auto& part:path)
            {
                component/=part;if(component==component.root_name())continue;
                const DWORD attributes=GetFileAttributesW(component.c_str());
                if(attributes==INVALID_FILE_ATTRIBUTES||(attributes&FILE_ATTRIBUTE_REPARSE_POINT))return false;
            }
            for(const auto& entry:fs::recursive_directory_iterator(path))
            {
                const DWORD attributes=GetFileAttributesW(entry.path().c_str());
                if(attributes==INVALID_FILE_ATTRIBUTES||(attributes&FILE_ATTRIBUTE_REPARSE_POINT))return false;
            }
            fs::remove_all(path);created=false;return !fs::exists(path);
        }
        catch(...){return false;}
    }
    ~PrivateDirectory(){Cleanup();}
};

struct FileHandle
{
    HANDLE value=INVALID_HANDLE_VALUE;
    ~FileHandle(){if(value!=INVALID_HANDLE_VALUE)CloseHandle(value);}
};

bool Counted(const std::string& text,bool important,const char* sample)
{
    const std::regex line("TRACE_REPEAT total=([0-9]+) suppressed=([0-9]+) important=([01]) latest=([^\\r\\n]+)");
    uint64_t maximum=0,suppressed=0;
    for(std::sregex_iterator it(text.begin(),text.end(),line),end;it!=end;++it)
        if((*it)[3].str()==(important?"1":"0")&&(*it)[4].str().find(sample)==0)
        {
            maximum=(std::max)(maximum,std::stoull((*it)[1].str()));
            suppressed+=std::stoull((*it)[2].str());
        }
    return maximum==100000&&suppressed==99997;
}
}

int RunNetTraceLog377Tests(int& checks)
{
    int failures=0;
    const auto check=[&](bool value,const char* why){++checks;if(!value){++failures;std::cerr<<"NetTraceLog377: "<<why<<'\n';}};
    try
    {
        PrivateDirectory fixture;
        check(fixture.created&&fixture.path.parent_path()==fixture.base,"private per-run temporary root");
        try
        {
            Log log;
            const auto repeat=fixture.path/L"repeat";log.Open(repeat,"host",false,72);
            for(int i=0;i<100000;++i)
            {
                Write(log,"routine ok=1 error= failed=0 frame=%d",i);
                Write(log,"genuine failed: socket error=%d sample=%d",10054,i);
            }
            log.Close();const auto repeated=Logs(repeat);
            check(repeated.size()<65536,"200k recurring calls remain bounded");
            check(repeated.find("frame=0")!=std::string::npos,"first normal sample");
            check(repeated.find("sample=0")!=std::string::npos,"first genuine error");
            check(repeated.find("frame=99999")!=std::string::npos,"latest normal sample");
            check(repeated.find("sample=99999")!=std::string::npos,"latest genuine error");
            check(Counted(repeated,true,"genuine failed:"),"all real errors counted across timed summaries");
            check(Counted(repeated,false,"routine ok=1"),"empty error and failed-zero counted as ordinary");
            check(repeated.find("frame=1")!=std::string::npos&&repeated.find("frame=2")!=std::string::npos,"initial normal samples retained");
            check(repeated.find("sample=1")!=std::string::npos&&repeated.find("sample=2")!=std::string::npos,"initial genuine error samples retained");
            check(repeated.find("policy=BUFFERED_AGGREGATED")!=std::string::npos,"default policy explicit");

            const auto rotation=fixture.path/L"rotation";fs::create_directory(rotation);
            std::ofstream(rotation/L"foreign.log")<<"FOREIGN";
            std::ofstream(rotation/L"coop_bad_host_1.log")<<"LOOKALIKE";
            const std::string block(1024*1024,'x');
            for(int i=0;i<16;++i)
            {
                const auto name="coop_20260101_000000_host_"+std::to_string(i+1000)+".log";
                std::ofstream old(rotation/name,std::ios::binary);old<<block<<block;
            }
            const auto protectedPath=rotation/L"coop_20250101_000000_host_777.log";
            std::ofstream(protectedPath)<<"LIVE";FileHandle protectedFile;
            protectedFile.value=CreateFileW(protectedPath.c_str(),GENERIC_WRITE,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr);
            check(protectedFile.value!=INVALID_HANDLE_VALUE,"protected writer handle established");
            log.Open(rotation,"host",false,72);const std::string payload(8000,'x');
            for(int i=0;i<1800;++i)
            {
                const auto format="unique_"+std::to_string(i)+" %s";Write(log,format.c_str(),payload.c_str());
            }
            Write(log,"fatal error sentinel retained");
            check(Logs(rotation).find("fatal error sentinel retained")!=std::string::npos,"emitted error durable before close");
            log.Close();uint64_t total=0;int parts=0,legacyParts=0;bool bounded=true;
            for(const auto& file:fs::directory_iterator(rotation))
            {
                const auto name=file.path().filename().wstring();
                if(name.rfind(L"coop_",0)!=0||name==L"coop_bad_host_1.log")continue;
                total+=file.file_size();bounded&=file.file_size()<=Log::FileLimit;++parts;
                if(name.rfind(L"coop_20260101_",0)==0)++legacyParts;
            }
            check(bounded,"every owned part bounded");
            check(total<=Log::RetentionLimit,"global owned retention bounded");
            check(parts>1,"actual file rotation");
            check(Read(rotation/L"foreign.log")=="FOREIGN","foreign file unchanged");
            check(Read(rotation/L"coop_bad_host_1.log")=="LOOKALIKE","lookalike filename unchanged");
            check(Read(protectedPath)=="LIVE","protected other writer unchanged");
            check(legacyParts<16,"old owned parts actually pruned");
            check(Logs(rotation).find("unique_1799 ")!=std::string::npos,"latest rotated payload retained");

            const auto buffered=fixture.path/L"buffered";log.Open(buffered,"client",false,72);
            Write(log,"ordinary buffered sample");Sleep(1200);
            check(Logs(buffered).find("ordinary buffered sample")!=std::string::npos,"idle one-second buffer flush");
            log.Close();check(Logs(buffered).find("--- trace closed ---")!=std::string::npos,"close footer durable");
            const auto full=fixture.path/L"full";log.Open(full,"host",true,72);
            for(int i=0;i<100;++i)Write(log,"SMOKE_SNAPSHOT_TX seq=%d hash=abcdef",i);
            log.Close();const auto evidence=Logs(full);int snapshots=0;
            for(size_t p=0;(p=evidence.find("SMOKE_SNAPSHOT_TX",p))!=std::string::npos;++p)++snapshots;
            check(evidence.find("policy=FULL_EXPLICIT_UNBOUNDED")!=std::string::npos,"full diagnostic policy explicit");
            check(snapshots==100,"all actual snapshot evidence retained");
            check(evidence.find("TRACE_REPEAT")==std::string::npos,"full diagnostics never aggregate");
            bool fullNames=true;for(const auto& file:fs::directory_iterator(full))fullNames&=file.path().filename().wstring().rfind(L"coop_full_",0)==0;
            check(fullNames,"full diagnostics separate from default retention names");
        }
        catch(const std::exception& error){check(false,error.what());}
        catch(...){check(false,"unexpected fixture exception");}
        check(fixture.Cleanup(),"owned non-reparse temporary tree removed");
    }
    catch(const std::exception& error){check(false,error.what());}
    catch(...){check(false,"unexpected temporary directory exception");}
    return failures;
}
