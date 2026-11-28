#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "UpdateService.h"
#include "../../third_party/nlohmann/json.hpp"
#include <windows.h>
#include <winhttp.h>
#include <bcrypt.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <condition_variable>
#include <ctime>
#include <fstream>
#include <functional>
#include <iomanip>
#include <mutex>
#include <optional>
#include <set>
#include <sstream>
#include <stdexcept>
#include <thread>
#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "bcrypt.lib")

namespace LawnUpdate
{
namespace
{
using Json = nlohmann::json;
namespace fs = std::filesystem;
constexpr uint64_t kMaximumUnpacked = 16ULL * 1024 * 1024 * 1024;
struct Cancelled : std::runtime_error { Cancelled() : std::runtime_error("Cancelled") {} };
struct Handle
{
    HANDLE value = INVALID_HANDLE_VALUE;
    ~Handle() { if(value != INVALID_HANDLE_VALUE && value) CloseHandle(value); }
};
struct HttpHandle
{
    HINTERNET value = nullptr;
    ~HttpHandle() { if(value) WinHttpCloseHandle(value); }
};
std::string Lower(std::string value)
{
    for(char& c:value) if(c >= 'A' && c <= 'Z') c += 'a'-'A';
    return value;
}
std::string Normal(std::string value)
{ std::replace(value.begin(),value.end(),'\\','/'); return Lower(std::move(value)); }
bool Digest(std::string_view hash)
{ return hash.size()==64 && std::all_of(hash.begin(),hash.end(),[](char c){return (c>='0'&&c<='9')||(c>='a'&&c<='f');}); }
bool Https(std::string_view url)
{ return url.starts_with("https://") && url.size()<8192 && url.find_first_of("\r\n\0",0,3)==std::string_view::npos; }
std::wstring Wide(std::string_view value)
{
    if(value.empty())return {};
    const int length=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,value.data(),int(value.size()),nullptr,0);
    if(!length)throw std::runtime_error("Invalid UTF-8 update text");
    std::wstring result(length,L'\0');
    MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,value.data(),int(value.size()),result.data(),length);return result;
}
fs::path Child(const fs::path& root,const std::string& relative)
{
    if(!SafeRelativePath(relative))throw std::runtime_error("Invalid relative update path");
    return root/fs::path(Wide(relative));
}
void NoReparse(const fs::path& path,const fs::path& root)
{
    auto cursor=path.lexically_normal();const auto stop=root.lexically_normal();
    for(;;)
    {
        const DWORD attributes=GetFileAttributesW(cursor.c_str());
        if(attributes!=INVALID_FILE_ATTRIBUTES && (attributes&FILE_ATTRIBUTE_REPARSE_POINT))
            throw std::runtime_error("Update directory contains a reparse point");
        if(cursor==stop)break;
        const auto parent=cursor.parent_path();
        if(parent==cursor||parent.empty())throw std::runtime_error("Update directory escapes install root");
        cursor=parent;
    }
}
bool Protected(std::string path,ArtifactKind kind)
{
    path=Normal(std::move(path));
    if(kind==ArtifactKind::Language)return path!="main.pak"&&!path.starts_with("languages/en/");
    const auto first=path.substr(0,path.find('/'));
    for(const char* value:{"main.pak","properties","userdata","saves","profiles","coop.ini","languages",".updates","cached","cache","coop_logs","logs"})
        if(first==value)return true;
    return false;
}
std::string Read(const fs::path& path,uint64_t maximum=32*1024*1024)
{
    if(fs::file_size(path)>maximum)throw std::runtime_error("Update metadata exceeds its size limit");
    std::ifstream input(path,std::ios::binary);if(!input)throw std::runtime_error("Cannot read update metadata");
    return std::string(std::istreambuf_iterator<char>(input),{});
}
void AtomicWrite(const fs::path& path,const std::string& text)
{
    fs::create_directories(path.parent_path());auto temp=path;temp+=L".tmp";
    Handle output;output.value=CreateFileW(temp.c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(output.value==INVALID_HANDLE_VALUE)throw std::runtime_error("Cannot create update state");
    DWORD written=0;
    if(text.size()>MAXDWORD||!WriteFile(output.value,text.data(),DWORD(text.size()),&written,nullptr)||written!=text.size()||!FlushFileBuffers(output.value))
        throw std::runtime_error("Cannot persist update state");
    CloseHandle(output.value);output.value=INVALID_HANDLE_VALUE;
    if(!MoveFileExW(temp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))
        throw std::runtime_error("Cannot commit update state");
}
std::string HashBytes(const std::function<void(const std::function<void(const char*,size_t)>&)>& read)
{
    BCRYPT_ALG_HANDLE algorithm=nullptr;BCRYPT_HASH_HANDLE hash=nullptr;
    std::vector<unsigned char> object;std::array<unsigned char,32> digest{};
    try
    {
        DWORD size=0,returned=0;
        if(BCryptOpenAlgorithmProvider(&algorithm,BCRYPT_SHA256_ALGORITHM,nullptr,0)<0||
           BCryptGetProperty(algorithm,BCRYPT_OBJECT_LENGTH,reinterpret_cast<PUCHAR>(&size),sizeof(size),&returned,0)<0)
            throw std::runtime_error("SHA256 provider unavailable");
        object.resize(size);
        if(BCryptCreateHash(algorithm,&hash,object.data(),size,nullptr,0,0)<0)throw std::runtime_error("Cannot create SHA256 hash");
        read([&](const char* data,size_t length)
        {if(length>MAXDWORD||BCryptHashData(hash,reinterpret_cast<PUCHAR>(const_cast<char*>(data)),ULONG(length),0)<0)throw std::runtime_error("Cannot hash update content");});
        if(BCryptFinishHash(hash,digest.data(),DWORD(digest.size()),0)<0)throw std::runtime_error("Cannot finish SHA256 hash");
        BCryptDestroyHash(hash);hash=nullptr;BCryptCloseAlgorithmProvider(algorithm,0);algorithm=nullptr;
        constexpr char digits[]="0123456789abcdef";std::string text; text.reserve(64);
        for(unsigned char byte:digest){text.push_back(digits[byte>>4]);text.push_back(digits[byte&15]);}return text;
    }
    catch(...){if(hash)BCryptDestroyHash(hash);if(algorithm)BCryptCloseAlgorithmProvider(algorithm,0);throw;}
}
std::string HashFile(const fs::path& path,const std::atomic<bool>* cancelled=nullptr)
{
    return HashBytes([&](const auto& consume)
    {
        std::ifstream input(path,std::ios::binary);if(!input)throw std::runtime_error("Cannot verify downloaded file");
        std::array<char,65536> bytes;
        while(input){if(cancelled&&cancelled->load())throw Cancelled();input.read(bytes.data(),bytes.size());if(input.gcount())consume(bytes.data(),size_t(input.gcount()));}
        if(!input.eof())throw std::runtime_error("Cannot read downloaded file");
    });
}
bool Matches(const fs::path& path,uint64_t size,const std::string& hash,const std::atomic<bool>* cancel=nullptr)
{return fs::is_regular_file(path)&&fs::file_size(path)==size&&HashFile(path,cancel)==hash;}
InstallFile TrustedRussianBackup(const fs::path& install,const std::atomic<bool>* cancel=nullptr)
{
    const auto metadata=install/L"languages/ru/backup.json",pak=install/L"languages/ru/main.pak";
    NoReparse(metadata,install);NoReparse(pak,install);
    if(!fs::is_regular_file(metadata))throw std::runtime_error("Russian backup has no trusted identity; restore the original Russian main.pak before selecting English");
    const auto json=Json::parse(Read(metadata,4096));
    InstallFile file{"main.pak","main.ru.pak",json.at("sha256").get<std::string>(),json.at("size").get<uint64_t>()};
    if(json.at("schema").get<int>()!=1||!Digest(file.sha256)||!file.size||file.size>kMaximumUnpacked||!Matches(pak,file.size,file.sha256,cancel))
        throw std::runtime_error("Russian backup differs from its trusted size/SHA256");
    return file;
}
Json BuildJson(const BuildIdentity& build)
{return {{"buildId",build.buildId},{"commit",build.commit},{"architecture",build.architecture},{"buildUtcMs",build.buildUtcMs}};}
Json PlanJson(const ArtifactPlan& plan)
{
    Json result={{"schema",1},{"kind",plan.kind==ArtifactKind::Game?"game":"language"},{"releaseId",plan.releaseId},
        {"tag",plan.tag},{"releaseUrl",plan.releaseUrl},{"build",BuildJson(plan.build)},{"archive",plan.archive},{"locale",plan.locale},
        {"downloads",Json::array()},{"files",Json::array()}};
    for(const auto& file:plan.downloads)result["downloads"].push_back({{"name",file.name},{"url",file.url},{"sha256",file.sha256},{"size",file.size},{"cachePath",file.cachePath}});
    for(const auto& file:plan.files)result["files"].push_back({{"path",file.path},{"source",file.source},{"sha256",file.sha256},{"size",file.size}});
    return result;
}
std::string JobId(const ArtifactPlan& plan)
{
    const auto text=PlanJson(plan).dump();
    return HashBytes([&](const auto& consume){consume(text.data(),text.size());}).substr(0,32);
}
uint64_t ProcessStart()
{
    FILETIME created{},exit{},kernel{},user{};
    if(!GetProcessTimes(GetCurrentProcess(),&created,&exit,&kernel,&user))throw std::runtime_error("Cannot identify game process");
    return (uint64_t(created.dwHighDateTime)<<32)|created.dwLowDateTime;
}
fs::path PowerShell()
{
    std::array<wchar_t,32768> directory{};const UINT length=GetSystemDirectoryW(directory.data(),UINT(directory.size()));
    if(!length||length>=directory.size())throw std::runtime_error("Cannot locate Windows PowerShell");
    return fs::path(std::wstring(directory.data(),length))/L"WindowsPowerShell/v1.0/powershell.exe";
}
bool Launch(const fs::path& script,const fs::path& job,const wchar_t* mode,bool wait,const std::atomic<bool>* cancel=nullptr)
{
    const auto shell=PowerShell();
    std::wstring command=QuoteWindowsArgument(shell.native())+L" -NoProfile -NonInteractive -WindowStyle Hidden -ExecutionPolicy Bypass -File "+
        QuoteWindowsArgument(script.native())+L" -Mode "+mode+L" -Job "+QuoteWindowsArgument(job.native());
    STARTUPINFOW startup{};startup.cb=sizeof(startup);startup.dwFlags=STARTF_USESHOWWINDOW;startup.wShowWindow=SW_HIDE;
    PROCESS_INFORMATION process{};
    if(!CreateProcessW(shell.c_str(),command.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,job.parent_path().c_str(),&startup,&process))
        throw std::runtime_error("Cannot launch update helper: "+std::to_string(GetLastError()));
    Handle thread{process.hThread},child{process.hProcess};
    if(!wait)return true;
    for(;;)
    {
        const auto state=WaitForSingleObject(child.value,100);
        if(state==WAIT_OBJECT_0)break;
        if(state==WAIT_FAILED)throw std::runtime_error("Cannot wait for update staging");
        if(cancel&&cancel->load())
        {
            // Only the private Stage process is cancellable; Apply is launched separately.
            TerminateProcess(child.value,1);WaitForSingleObject(child.value,5000);throw Cancelled();
        }
    }
    DWORD code=1;if(!GetExitCodeProcess(child.value,&code))throw std::runtime_error("Cannot read update helper result");
    return code==0;
}
void HttpGet(const std::string& url,const std::atomic<bool>& cancel,const std::function<void(const char*,size_t)>& consume)
{
    if(!Https(url))throw std::runtime_error("Update downloads require HTTPS");
    const auto wide=Wide(url);URL_COMPONENTS parsed{};parsed.dwStructSize=sizeof(parsed);
    parsed.dwHostNameLength=parsed.dwUrlPathLength=parsed.dwExtraInfoLength=DWORD(-1);
    if(!WinHttpCrackUrl(wide.c_str(),DWORD(wide.size()),0,&parsed)||parsed.nScheme!=INTERNET_SCHEME_HTTPS)
        throw std::runtime_error("Invalid update URL");
    const std::wstring host(parsed.lpszHostName,parsed.dwHostNameLength);
    std::wstring path=parsed.dwUrlPathLength?std::wstring(parsed.lpszUrlPath,parsed.dwUrlPathLength):L"/";
    if(parsed.dwExtraInfoLength)path.append(parsed.lpszExtraInfo,parsed.dwExtraInfoLength);
    HttpHandle session{WinHttpOpen(L"PvZ-Coop/Updater",WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,WINHTTP_NO_PROXY_NAME,WINHTTP_NO_PROXY_BYPASS,0)};
    if(!session.value)throw std::runtime_error("Cannot initialize update HTTPS");
    if(!WinHttpSetTimeouts(session.value,5000,5000,5000,5000))throw std::runtime_error("Cannot set update timeouts");
    HttpHandle connection{WinHttpConnect(session.value,host.c_str(),parsed.nPort,0)};
    if(!connection.value)throw std::runtime_error("Cannot connect to update server");
    HttpHandle request{WinHttpOpenRequest(connection.value,L"GET",path.c_str(),nullptr,WINHTTP_NO_REFERER,WINHTTP_DEFAULT_ACCEPT_TYPES,WINHTTP_FLAG_SECURE)};
    if(!request.value)throw std::runtime_error("Cannot create update request");
    DWORD redirects=5;WinHttpSetOption(request.value,WINHTTP_OPTION_MAX_HTTP_AUTOMATIC_REDIRECTS,&redirects,sizeof(redirects));
    DWORD policy=WINHTTP_OPTION_REDIRECT_POLICY_DISALLOW_HTTPS_TO_HTTP;
    WinHttpSetOption(request.value,WINHTTP_OPTION_REDIRECT_POLICY,&policy,sizeof(policy));
    const wchar_t headers[]=L"Accept: application/vnd.github+json\r\nX-GitHub-Api-Version: 2022-11-28\r\n";
    if(cancel.load())throw Cancelled();
    if(!WinHttpSendRequest(request.value,headers,DWORD(-1),WINHTTP_NO_REQUEST_DATA,0,0,0)||!WinHttpReceiveResponse(request.value,nullptr))
        throw std::runtime_error("Update request failed: "+std::to_string(GetLastError()));
    DWORD status=0,size=sizeof(status);
    if(!WinHttpQueryHeaders(request.value,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,WINHTTP_HEADER_NAME_BY_INDEX,&status,&size,WINHTTP_NO_HEADER_INDEX)||status!=200)
        throw std::runtime_error("Update server HTTP "+std::to_string(status));
    std::array<char,65536> buffer{};
    for(;;){if(cancel.load())throw Cancelled();DWORD bytes=0;if(!WinHttpReadData(request.value,buffer.data(),DWORD(buffer.size()),&bytes))throw std::runtime_error("Update download failed: "+std::to_string(GetLastError()));if(!bytes)break;consume(buffer.data(),bytes);}
}
std::string HttpText(const std::string& url,const std::atomic<bool>& cancel,uint64_t limit)
{
    std::string text;HttpGet(url,cancel,[&](const char* data,size_t length)
    {if(length>limit-text.size())throw std::runtime_error("Update response exceeds its size limit");text.append(data,length);});return text;
}
uint64_t PublishedMilliseconds(const std::string& value)
{
    std::tm time{};std::istringstream input(value);input>>std::get_time(&time,"%Y-%m-%dT%H:%M:%SZ");
    if(input.fail())return 0;const auto seconds=_mkgmtime64(&time);return seconds<0?0:uint64_t(seconds)*1000;
}
bool Busy(Phase value)
{return value==Phase::Checking||value==Phase::Downloading||value==Phase::Preparing||value==Phase::Applying;}
}

bool SafeRelativePath(std::string_view path)
{
    if(path.empty()||path.size()>1024||path.front()=='/'||path.front()=='\\')return false;
    size_t begin=0;
    while(begin<path.size())
    {
        const size_t end=path.find_first_of("/\\",begin);const auto part=path.substr(begin,end==path.npos?path.size()-begin:end-begin);
        if(part.empty()||part=="."||part==".."||part.back()=='.'||part.back()==' ')return false;
        for(unsigned char c:part)if(c<32||std::string_view("<>:\"|?*").find(char(c))!=std::string_view::npos)return false;
        auto base=Lower(std::string(part.substr(0,part.find('.'))));
        if(base=="con"||base=="prn"||base=="aux"||base=="nul"||(base.size()==4&&(base.starts_with("com")||base.starts_with("lpt"))&&base[3]>='1'&&base[3]<='9'))return false;
        if(end==path.npos)return true;begin=end+1;
    }
    return false;
}
bool ParseArtifactManifest(std::string_view text,ArtifactPlan& result,std::string& error)
{
    try
    {
        if(text.size()>32*1024*1024)throw std::runtime_error("Update manifest exceeds its size limit");
        const Json json=Json::parse(text);ArtifactPlan plan;plan.schema=json.at("schema").get<int>();
        if(json.value("minimumUpdaterSchema",1)!=1)throw std::runtime_error("This release requires a newer updater");
        const auto kind=json.value("kind",std::string("game"));if(kind!="game"&&kind!="language")throw std::runtime_error("Unknown update kind");
        plan.kind=kind=="game"?ArtifactKind::Game:ArtifactKind::Language;
        plan.releaseId=json.value("releaseId",uint64_t(0));plan.tag=json.value("tag",std::string());plan.releaseUrl=json.value("releaseUrl",std::string());
        const auto& build=json.at("build");plan.build={build.at("buildId").get<std::string>(),build.at("commit").get<std::string>(),build.at("architecture").get<std::string>(),build.at("buildUtcMs").get<uint64_t>()};
        plan.archive=json.value("archive",std::string());plan.locale=json.value("locale",std::string());
        if(!json.at("downloads").is_array()||!json.at("files").is_array()||json.at("downloads").size()>16||json.at("files").size()>50000)throw std::runtime_error("Invalid update manifest lists");
        for(const auto& row:json.at("downloads"))plan.downloads.push_back({row.at("name").get<std::string>(),row.value("url",std::string()),row.at("sha256").get<std::string>(),row.at("size").get<uint64_t>(),row.value("cachePath",std::string())});
        for(const auto& row:json.at("files")){const auto path=row.at("path").get<std::string>();plan.files.push_back({path,row.value("source",path),row.at("sha256").get<std::string>(),row.at("size").get<uint64_t>()});}
        result=std::move(plan);error.clear();return true;
    }
    catch(const std::exception& exception){error=exception.what();return false;}
}
bool ValidateArtifactPlan(const ArtifactPlan& plan,const Options& options,std::string& error)
{
    const auto reject=[&](const char* message){error=message;return false;};
    if(plan.schema!=1||plan.files.empty()||plan.files.size()>50000||plan.downloads.size()>16)return reject("Unsupported update manifest schema/count");
    if(plan.build.architecture!=options.current.architecture||(plan.build.architecture!="Win32"&&plan.build.architecture!="x64"))return reject("Update architecture differs from this game");
    if(plan.kind==ArtifactKind::Game&&(plan.build.buildId.empty()||!plan.build.buildUtcMs||!SafeRelativePath(plan.archive)||plan.archive.find_first_of("/\\")!=std::string::npos))return reject("Incomplete game update identity/archive");
    if(plan.kind==ArtifactKind::Language&&(!plan.archive.empty()||(plan.locale!="en"&&plan.locale!="ru")))return reject("Invalid language update plan");
    std::set<std::string> downloads,files;uint64_t total=0;bool executable=false,pak=false;
    for(const auto& file:plan.downloads)
    {
        if(!SafeRelativePath(file.name)||file.name.find_first_of("/\\")!=std::string::npos||!downloads.insert(Normal(file.name)).second||!Digest(file.sha256)||!file.size||file.size>kMaximumUnpacked||!Https(file.url))return reject("Invalid update download descriptor");
        if(!file.cachePath.empty()&&(!SafeRelativePath(file.cachePath)||!Normal(file.cachePath).starts_with("languages/en/")))return reject("Invalid reusable language cache path");
    }
    if(plan.kind==ArtifactKind::Game&&!downloads.contains(Normal(plan.archive)))return reject("Game archive is missing from downloads");
    for(const auto& file:plan.files)
    {
        if(!SafeRelativePath(file.path)||!SafeRelativePath(file.source)||Protected(file.path,plan.kind)||!files.insert(Normal(file.path)).second||!Digest(file.sha256)||file.size>kMaximumUnpacked-total)return reject("Unsafe, duplicate, protected or oversized install file");
        if(plan.kind==ArtifactKind::Game&&Normal(file.source)!=Normal(file.path))return reject("Game archive paths differ from manifest");
        if(plan.kind==ArtifactKind::Language&&!downloads.contains(Normal(file.source))&&!(plan.locale=="ru"&&file.source=="main.ru.pak"))return reject("Language install source is not downloaded");
        total+=file.size;executable|=Normal(file.path)=="plantsvszombies.exe";pak|=Normal(file.path)=="main.pak";
    }
    if((plan.kind==ArtifactKind::Game&&!executable)||(plan.kind==ArtifactKind::Language&&!pak))return reject("Update lacks its executable or main.pak");
    error.clear();return true;
}
bool IsNewerBuild(const BuildIdentity& local,const ArtifactPlan& remote,uint64_t installed)
{
    return remote.build.architecture==local.architecture&&remote.build.buildId!=local.buildId&&
        (!installed||installed!=remote.releaseId)&&remote.build.buildUtcMs>local.buildUtcMs;
}
std::wstring QuoteWindowsArgument(std::wstring_view value)
{
    std::wstring result=L"\"";size_t slashes=0;
    for(wchar_t c:value)
    {
        if(c==L'\\'){++slashes;continue;}
        if(c==L'\"'){result.append(slashes*2+1,L'\\');result.push_back(c);slashes=0;continue;}
        result.append(slashes,L'\\');slashes=0;result.push_back(c);
    }
    result.append(slashes*2,L'\\');result.push_back(L'\"');return result;
}

struct UpdateService::Impl
{
    enum class Action { Check, Download, Russian };
    struct Request {Action action;ArtifactPlan plan;};
    Options options;mutable std::mutex mutex;std::condition_variable wake;std::optional<Request> pending;
    Snapshot snapshot;std::thread worker;std::atomic<bool> stopping{false},cancelled{false};fs::path readyRoot;
    explicit Impl(Options value):options(std::move(value))
    {
        options.installRoot=fs::absolute(options.installRoot).lexically_normal();
        worker=std::thread([this]{Run();});
    }
    fs::path StateRoot() const{return options.installRoot/L".updates";}
    void Change(Phase phase,std::string message={})
    {std::lock_guard lock(mutex);snapshot.phase=phase;snapshot.message=std::move(message);}
    void SetPlan(const ArtifactPlan& plan)
    {std::lock_guard lock(mutex);snapshot.hasPlan=true;snapshot.plan=plan;snapshot.kind=plan.kind;snapshot.tag=plan.tag;snapshot.releaseUrl=plan.releaseUrl;snapshot.locale=plan.locale;}
    bool Submit(Request request)
    {
        std::lock_guard lock(mutex);if(stopping||pending||Busy(snapshot.phase))return false;
        cancelled=false;pending=std::move(request);snapshot=Snapshot{};readyRoot.clear();
        if(pending->action==Action::Russian){snapshot.kind=ArtifactKind::Language;snapshot.locale="ru";}
        else if(pending->action==Action::Download)
        {const auto& plan=pending->plan;snapshot.hasPlan=true;snapshot.plan=plan;snapshot.kind=plan.kind;snapshot.tag=plan.tag;snapshot.releaseUrl=plan.releaseUrl;snapshot.locale=plan.locale;}
        snapshot.phase=pending->action==Action::Check?Phase::Checking:pending->action==Action::Russian?Phase::Preparing:Phase::Downloading;
        wake.notify_one();return true;
    }
    Json Job(const ArtifactPlan& plan,const char* phase)
    {
        auto json=PlanJson(plan);const auto root=options.installRoot.u8string();json["installRoot"]=std::string(root.begin(),root.end());json["phase"]=phase;
        json["waitPid"]=0;json["waitStart100ns"]=0;json["restart"]=false;return json;
    }
    uint64_t InstalledId() const
    {try{return Json::parse(Read(StateRoot()/L"installed.json")).value("releaseId",uint64_t(0));}catch(...){return 0;}}
    bool Restore()
    {
        try
        {
            const auto index=StateRoot()/L"state.json";if(!fs::is_regular_file(index))return false;
            const auto id=Json::parse(Read(index,4096)).value("readyJob",std::string());
            if(id.size()!=32||!std::all_of(id.begin(),id.end(),[](char c){return (c>='a'&&c<='f')||(c>='0'&&c<='9');}))return false;
            const auto root=Child(StateRoot()/L"jobs",id);NoReparse(root,options.installRoot);
            const auto json=Json::parse(Read(root/L"state.json"));if(json.value("phase",std::string())!="Ready")return false;
            ArtifactPlan plan;std::string error;if(!ParseArtifactManifest(json.dump(),plan,error)||!ValidateArtifactPlan(plan,options,error)||JobId(plan)!=id)return false;
            if(plan.kind==ArtifactKind::Game&&!IsNewerBuild(options.current,plan,InstalledId()))return false;
            if(plan.kind==ArtifactKind::Language&&plan.locale=="ru")
            {const auto trusted=TrustedRussianBackup(options.installRoot,&cancelled);for(const auto& file:plan.files)if(Normal(file.path)=="main.pak"&&(file.sha256!=trusted.sha256||file.size!=trusted.size))return false;}
            for(const auto& file:plan.files)
            {const auto path=Child(root/L"stage",file.path);NoReparse(path,options.installRoot);if(!Matches(path,file.size,file.sha256,&cancelled))return false;}
            uint64_t total=0;for(const auto& file:plan.downloads)total+=file.size;
            SetPlan(plan);{std::lock_guard lock(mutex);readyRoot=root;snapshot.receivedBytes=snapshot.totalBytes=total;}
            Change(Phase::Ready);return true;
        }
        catch(const Cancelled&){throw;}
        catch(...){return false;}
    }
    void Check()
    {
        if(Restore())return;
        Json releases=Json::array();
        for(int page=1;page<=5;++page)
        {
            const auto url=options.apiBaseUrl+"/repos/"+options.repository+"/releases?per_page=100&page="+std::to_string(page);
            const auto rows=Json::parse(HttpText(url,cancelled,8*1024*1024));if(!rows.is_array())throw std::runtime_error("GitHub returned an invalid release list");
            for(const auto& release:rows)if(!release.value("draft",false)&&release.contains("published_at")&&release["published_at"].is_string())releases.push_back(release);
            if(rows.size()<100)break;
        }
        if(releases.empty()){Change(Phase::UpToDate);return;}
        std::sort(releases.begin(),releases.end(),[](const Json& a,const Json& b){return a.at("published_at").get<std::string>()>b.at("published_at").get<std::string>();});
        const auto& release=releases.front();const auto id=release.at("id").get<uint64_t>();
        const auto tag=release.at("tag_name").get<std::string>(),url=release.at("html_url").get<std::string>();
        const Json* manifest=nullptr;const auto wanted="update-manifest-"+options.current.architecture+".json";
        for(const auto& asset:release.at("assets"))if(asset.at("name")==wanted||(!manifest&&asset.at("name")=="update-manifest.json"))manifest=&asset;
        if(!manifest)
        {
            {std::lock_guard lock(mutex);snapshot.hasPlan=false;snapshot.tag=tag;snapshot.releaseUrl=url;}
            Change(id==InstalledId()||PublishedMilliseconds(release.at("published_at"))<=options.current.buildUtcMs?Phase::UpToDate:Phase::ManualDownload,
                "This release has no verified automatic-update manifest");return;
        }
        const auto text=HttpText(manifest->at("browser_download_url").get<std::string>(),cancelled,32*1024*1024);
        ArtifactPlan plan;std::string error;if(!ParseArtifactManifest(text,plan,error))throw std::runtime_error(error);
        if(plan.kind!=ArtifactKind::Game)throw std::runtime_error("Release manifest is not a game update");
        plan.releaseId=id;plan.tag=tag;plan.releaseUrl=url;
        for(auto& file:plan.downloads)
        {
            const Json* asset=nullptr;for(const auto& candidate:release.at("assets"))if(candidate.at("name")==file.name){if(asset)throw std::runtime_error("Ambiguous release asset");asset=&candidate;}
            if(!asset||asset->at("size").get<uint64_t>()!=file.size)throw std::runtime_error("Release archive size differs from manifest");
            file.url=asset->at("browser_download_url").get<std::string>();
            if(asset->contains("digest")&&(*asset)["digest"].is_string())
            {const auto digest=asset->at("digest").get<std::string>();if(digest.starts_with("sha256:")&&digest.substr(7)!=file.sha256)throw std::runtime_error("Release asset digest differs from manifest");}
        }
        if(!ValidateArtifactPlan(plan,options,error))throw std::runtime_error(error);SetPlan(plan);
        Change(IsNewerBuild(options.current,plan,InstalledId())?Phase::Available:Phase::UpToDate);
    }
    void Download(ArtifactPlan plan,bool russian=false)
    {
        std::string error;if(!ValidateArtifactPlan(plan,options,error))throw std::runtime_error(error);SetPlan(plan);
        const auto id=JobId(plan);const auto root=Child(StateRoot()/L"jobs",id);NoReparse(root,options.installRoot);
        const auto downloads=root/L"downloads";fs::create_directories(downloads);const auto state=root/L"state.json";
        AtomicWrite(state,Job(plan,"Downloading").dump(2));
        uint64_t total=0,received=0;for(const auto& file:plan.downloads)total+=file.size;
        {std::lock_guard lock(mutex);snapshot.totalBytes=total;}
        if(russian)fs::copy_file(options.installRoot/L"languages/ru/main.pak",downloads/L"main.ru.pak",fs::copy_options::overwrite_existing);
        for(const auto& file:plan.downloads)
        {
            if(cancelled)throw Cancelled();const auto destination=Child(downloads,file.name);NoReparse(destination,options.installRoot);
            if(!Matches(destination,file.size,file.sha256,&cancelled))
            {
                bool reused=false;
                if(!file.cachePath.empty())
                {
                    const auto cache=Child(options.installRoot,file.cachePath);NoReparse(cache,options.installRoot);
                    if(Matches(cache,file.size,file.sha256,&cancelled)){fs::copy_file(cache,destination,fs::copy_options::overwrite_existing);reused=true;}
                }
                if(!reused)
                {
                    auto partial=destination;partial+=L".part";Handle output;
                    output.value=CreateFileW(partial.c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
                    if(output.value==INVALID_HANDLE_VALUE)throw std::runtime_error("Cannot create update download");
                    uint64_t count=0;
                    HttpGet(file.url,cancelled,[&](const char* data,size_t length)
                    {
                        if(length>file.size-count)throw std::runtime_error("Downloaded asset exceeds its expected size");
                        DWORD written=0;if(!WriteFile(output.value,data,DWORD(length),&written,nullptr)||written!=length)throw std::runtime_error("Cannot write update download");
                        count+=length;std::lock_guard lock(mutex);snapshot.receivedBytes=received+count;
                    });
                    if(!FlushFileBuffers(output.value))throw std::runtime_error("Cannot flush update download");
                    CloseHandle(output.value);output.value=INVALID_HANDLE_VALUE;
                    if(count!=file.size||HashFile(partial,&cancelled)!=file.sha256)throw std::runtime_error("Downloaded asset size/SHA256 mismatch");
                    if(!MoveFileExW(partial.c_str(),destination.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))throw std::runtime_error("Cannot commit downloaded asset");
                }
            }
            received+=file.size;{std::lock_guard lock(mutex);snapshot.receivedBytes=received;}
        }
        Change(Phase::Preparing);
        const auto helper=options.installRoot/options.helperRelativePath;NoReparse(helper,options.installRoot);
        if(!fs::is_regular_file(helper))throw std::runtime_error("Update helper is missing from this installation");
        const auto jobHelper=root/L"ApplyUpdate.ps1";fs::copy_file(helper,jobHelper,fs::copy_options::overwrite_existing);
        if(!Launch(jobHelper,state,L"Stage",true,&cancelled))
        {
            std::string reason="Update archive staging failed";
            try{reason=Json::parse(Read(root/L"progress.json",65536)).value("message",reason);}catch(...){}
            throw std::runtime_error(reason);
        }
        if(cancelled)throw Cancelled();
        for(const auto& file:plan.files)if(!Matches(Child(root/L"stage",file.path),file.size,file.sha256,&cancelled))throw std::runtime_error("Staged update file failed verification");
        AtomicWrite(state,Job(plan,"Ready").dump(2));AtomicWrite(StateRoot()/L"state.json",Json{{"schema",1},{"readyJob",id}}.dump());
        {std::lock_guard lock(mutex);readyRoot=root;}Change(Phase::Ready);
    }
    void Russian()
    {
        ArtifactPlan plan;plan.kind=ArtifactKind::Language;plan.locale="ru";plan.build=options.current;
        plan.files.push_back(TrustedRussianBackup(options.installRoot,&cancelled));Download(std::move(plan),true);
    }
    void Run()
    {
        for(;;)
        {
            Request request;{std::unique_lock lock(mutex);wake.wait(lock,[&]{return stopping||pending.has_value();});if(stopping)return;request=std::move(*pending);pending.reset();}
            try{if(request.action==Action::Check)Check();else if(request.action==Action::Russian)Russian();else Download(std::move(request.plan));}
            catch(const Cancelled&){Change(Phase::Cancelled,"Download cancelled; completed verified files were retained");}
            catch(const std::exception& exception){Change(Phase::Failed,exception.what());}
        }
    }
};

UpdateService::UpdateService(Options options):mImpl(std::make_unique<Impl>(std::move(options))){}
UpdateService::~UpdateService(){Shutdown();}
bool UpdateService::StartCheck(){return mImpl->Submit({Impl::Action::Check,{}});}
bool UpdateService::StartDownload(const ArtifactPlan& plan)
{std::string error;if(!ValidateArtifactPlan(plan,mImpl->options,error))return false;return mImpl->Submit({Impl::Action::Download,plan});}
bool UpdateService::DownloadAvailable()
{
    const auto snapshot=GetSnapshot();
    if(!snapshot.hasPlan||(snapshot.phase!=Phase::Available&&snapshot.phase!=Phase::Failed&&snapshot.phase!=Phase::Cancelled))return false;
    return StartDownload(snapshot.plan);
}
bool UpdateService::PrepareRussianLanguage(){return mImpl->Submit({Impl::Action::Russian,{}});}
Snapshot UpdateService::GetSnapshot() const{std::lock_guard lock(mImpl->mutex);return mImpl->snapshot;}
void UpdateService::Cancel(){mImpl->cancelled=true;}
void UpdateService::Shutdown()
{
    if(!mImpl)return;mImpl->stopping=true;mImpl->cancelled=true;mImpl->wake.notify_one();
    if(mImpl->worker.joinable())mImpl->worker.join();
}
bool UpdateService::LaunchInstallAndRestart(std::string& error)
{
    try
    {
        fs::path root;ArtifactPlan expected;
        {std::lock_guard lock(mImpl->mutex);if(mImpl->snapshot.phase!=Phase::Ready)throw std::runtime_error("No verified update is ready");root=mImpl->readyRoot;expected=mImpl->snapshot.plan;}
        NoReparse(root,mImpl->options.installRoot);
        auto data=Json::parse(Read(root/L"state.json"));ArtifactPlan plan;std::string validation;
        if(!ParseArtifactManifest(data.dump(),plan,validation)||!ValidateArtifactPlan(plan,mImpl->options,validation)||
           PlanJson(plan)!=PlanJson(expected)||root.filename()!=fs::path(Wide(JobId(plan))))throw std::runtime_error("Ready update identity changed");
        if(plan.kind==ArtifactKind::Game&&!IsNewerBuild(mImpl->options.current,plan,mImpl->InstalledId()))throw std::runtime_error("Ready game update is already installed or older than this build");
        data["waitPid"]=GetCurrentProcessId();data["waitStart100ns"]=ProcessStart();data["restart"]=true;
        AtomicWrite(root/L"state.json",data.dump(2));
        if(!Launch(root/L"ApplyUpdate.ps1",root/L"state.json",L"Apply",false))throw std::runtime_error("Could not start update installation");
        mImpl->Change(Phase::Applying);error.clear();return true;
    }
    catch(const std::exception& exception){error=exception.what();return false;}
}
RecoveryResult RecoverPendingInstall(const Options& options,std::string& error)
{
    try
    {
        const auto install=fs::absolute(options.installRoot).lexically_normal(),jobs=install/L".updates/jobs";
        if(!fs::is_directory(jobs)){error.clear();return RecoveryResult::NotNeeded;}
        NoReparse(jobs,install);
        for(const auto& item:fs::directory_iterator(jobs))if(item.is_directory())
        {
            NoReparse(item.path(),install);const auto journal=item.path()/L"journal.json";
            if(!fs::is_regular_file(journal))continue;
            if(Json::parse(Read(journal)).value("status",std::string())!="Applying")continue;
            const auto state=item.path()/L"state.json";auto data=Json::parse(Read(state));
            data["waitPid"]=GetCurrentProcessId();data["waitStart100ns"]=ProcessStart();data["restart"]=true;AtomicWrite(state,data.dump(2));
            Launch(item.path()/L"ApplyUpdate.ps1",state,L"Recover",false);error.clear();return RecoveryResult::Launched;
        }
        error.clear();return RecoveryResult::NotNeeded;
    }
    catch(const std::exception& exception){error=exception.what();return RecoveryResult::Failed;}
}
}
