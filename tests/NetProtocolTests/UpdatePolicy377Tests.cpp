#include "../../Lawn/Update/UpdateService.h"
#include <cstdio>
#include <chrono>
#include <fstream>
#include <stdexcept>
#include <thread>
#include <vector>

int RunUpdatePolicy377Tests(int* totalChecks = nullptr)
{
    using namespace LawnUpdate;
    int checks=0,failures=0;
    const auto check=[&](bool condition,const char* name){++checks;if(!condition){++failures;std::printf("FAIL updater377 %s\n",name);}};
    for(const char* path:{"PlantsVsZombies.exe","fusion/pilot/plant/animation.json","folder with spaces/file.json","languages/en/main.pak"})check(SafeRelativePath(path),"valid relative path");
    for(const char* path:{"","/root","\\server\\share","C:/file","../escape","a/../escape","a//b","a/","a\\","a/./b","a/file:stream","a/NUL.txt","a/COM1","a/Lpt9.txt","a/trailing.","a/trailing ","a/*.dll"})check(!SafeRelativePath(path),"unsafe relative path rejected");
    check(QuoteWindowsArgument(L"C:\\game dir\\") == L"\"C:\\game dir\\\\\"","trailing backslash command argument");
    check(QuoteWindowsArgument(L"a\"b") == L"\"a\\\"b\"","embedded quote command argument");
    Options options;options.current={"local","abc","Win32",1000};
    ArtifactPlan plan;plan.releaseId=5;plan.build={"new","def","Win32",2000};plan.archive="game.zip";
    const std::string hash(64,'a');plan.downloads.push_back({"game.zip","https://github.com/a/b/releases/download/v/game.zip",hash,100,{}});
    plan.files.push_back({"PlantsVsZombies.exe","PlantsVsZombies.exe",hash,40});
    std::string error;
    check(ValidateArtifactPlan(plan,options,error),"ordinary game plan");
    check(IsNewerBuild(options.current,plan,0),"newer build offered");
    check(!IsNewerBuild(options.current,plan,5),"installed release not offered again");
    auto other=plan;other.build.buildId="local";check(!IsNewerBuild(options.current,other,0),"identical build not offered");
    other=plan;other.build.buildUtcMs=500;check(!IsNewerBuild(options.current,other,0),"local development build never downgraded");
    other=plan;other.build.architecture="x64";check(!ValidateArtifactPlan(other,options,error),"other architecture rejected");
    for(const char* path:{"main.pak","coop.ini","properties/LawnStrings.txt","userdata/user1.dat","languages/en/main.pak",".updates/state.json"})
    {other=plan;other.files.push_back({path,path,hash,1});check(!ValidateArtifactPlan(other,options,error),"game update preserves user/original files");}
    other=plan;other.files.push_back({"plantsvszombies.EXE","plantsvszombies.EXE",hash,1});check(!ValidateArtifactPlan(other,options,error),"Windows case collision rejected");
    other=plan;other.downloads[0].url="http://github.com/file";check(!ValidateArtifactPlan(other,options,error),"HTTP rejected");
    other=plan;other.downloads[0].sha256="bad";check(!ValidateArtifactPlan(other,options,error),"bad digest rejected");
    other=plan;other.files[0].size=17ULL*1024*1024*1024;check(!ValidateArtifactPlan(other,options,error),"unpacked size cap");
    other=plan;other.kind=ArtifactKind::Language;other.locale="en";other.archive.clear();other.downloads={{"main.en.pak","https://raw.githubusercontent.com/a/b/main/main.pak",hash,40,"languages/en/main.pak"}};
    other.files={{"main.pak","main.en.pak",hash,40},{"languages/en/main.pak","main.en.pak",hash,40}};
    check(ValidateArtifactPlan(other,options,error),"English separate pak/cache plan");
    other.files.push_back({"coop.ini","main.en.pak",hash,1});check(!ValidateArtifactPlan(other,options,error),"language cannot overwrite config");
    other=plan;other.kind=ArtifactKind::Language;other.locale="ru";other.archive.clear();other.downloads.clear();other.files={{"main.pak","main.ru.pak",hash,40}};
    check(ValidateArtifactPlan(other,options,error),"Russian offline restore plan");
    ArtifactPlan parsed;check(!ParseArtifactManifest("{}",parsed,error),"missing manifest fields");
    check(!ParseArtifactManifest("not json",parsed,error),"malformed manifest");
    const auto json="{\"schema\":1,\"build\":{\"buildId\":\"remote\",\"commit\":\"abc\",\"architecture\":\"Win32\",\"buildUtcMs\":2000},\"archive\":\"game.zip\",\"downloads\":[],\"files\":[{\"path\":\"PlantsVsZombies.exe\",\"sha256\":\""+hash+"\",\"size\":40}]}";
    check(ParseArtifactManifest(json,parsed,error)&&parsed.files[0].source==parsed.files[0].path,"manifest source defaults to archive path");
    if(totalChecks)*totalChecks+=checks;
    std::printf("UpdatePolicy377: passed=%d failed=%d\n",checks-failures,failures);return failures;
}
#ifdef UPDATE_POLICY377_STANDALONE
int main(int argc,char** argv)
{
    using namespace LawnUpdate;
    int failures=RunUpdatePolicy377Tests();
    if(argc>1)
    {
        try
        {
            const auto root=std::filesystem::absolute(argv[1]);
            const auto wait=[](UpdateService& service)
            {
                for(int i=0;i<300;++i){auto snapshot=service.GetSnapshot();if(snapshot.phase==Phase::Ready||snapshot.phase==Phase::Failed||snapshot.phase==Phase::Cancelled||snapshot.phase==Phase::ManualDownload||snapshot.phase==Phase::Available||snapshot.phase==Phase::UpToDate)return snapshot;std::this_thread::sleep_for(std::chrono::milliseconds(100));}
                return service.GetSnapshot();
            };
            if(argc>5&&std::string_view(argv[2])=="game-ready")
            {
                Options options;options.installRoot=root;options.current={argv[3],"localcommit","Win32",std::stoull(argv[4])};options.apiBaseUrl="http://invalid.test";
                UpdateService service(options);if(!service.StartCheck())throw std::runtime_error("Game Ready check submission failed");
                const auto state=wait(service);const bool expected=std::string_view(argv[5])=="ready";
                if((state.phase==Phase::Ready)!=expected)throw std::runtime_error("Cached game freshness guard disagrees with current build");
                if(expected)
                {
                    {std::ofstream installed(root/".updates/installed.json");installed<<"{\"releaseId\":"<<state.plan.releaseId<<"}";}
                    std::string error;if(service.LaunchInstallAndRestart(error)||error.find("already installed or older")==std::string::npos)throw std::runtime_error("Launch did not recheck game freshness");
                    std::puts("UpdateService377: fresh game Ready + install launch freshness recheck Passed (helper not launched)");
                }
                else std::puts("UpdateService377: stale/equal cached game Ready rejected Passed");
                return failures?1:0;
            }
            if(std::filesystem::exists(root))throw std::runtime_error("Service test root must be fresh");
            std::filesystem::create_directories(root/"tools");std::filesystem::create_directories(root/"languages/ru");
            std::filesystem::copy_file("tools/ApplyUpdate.ps1",root/"tools/ApplyUpdate.ps1");
            {std::ofstream pak(root/"languages/ru/main.pak",std::ios::binary);pak<<"RUSSIAN TEST CACHE";}
            {std::ofstream metadata(root/"languages/ru/backup.json");metadata<<"{\"schema\":1,\"size\":18,\"sha256\":\"155904e1eed1a71963f467d5631059d29578ff84f13ce7a62e051c6aff130e09\"}";}
            Options options;options.installRoot=root;options.current={"local","abcdef0","Win32",1000};
            options.apiBaseUrl="http://invalid.test"; // No request can leave this isolated worker fixture.
            {
                UpdateService service(options);if(!service.PrepareRussianLanguage())throw std::runtime_error("Russian test job submission failed");
                const auto state=wait(service);if(state.phase!=Phase::Ready||!state.hasPlan||state.locale!="ru"||state.totalBytes)throw std::runtime_error("Offline Russian job failed: "+state.message);
                std::puts("UpdateService377: offline Russian staging Passed");
            }
            {
                options.current={"manually-newer-build","newcommit","Win32",3000};
                UpdateService service(options);if(!service.StartCheck())throw std::runtime_error("Restore test submission failed");
                const auto state=wait(service);if(state.phase!=Phase::Ready||state.locale!="ru")throw std::runtime_error("Completed cache restore failed: "+state.message);
                std::puts("UpdateService377: durable language Ready restore unaffected by newer game Passed");
                std::filesystem::remove(root/".updates/state.json");
                if(!service.StartCheck())throw std::runtime_error("New check after Ready failed");
                const auto failed=wait(service);
                if(failed.phase!=Phase::Failed||failed.hasPlan||failed.kind!=ArtifactKind::Game)throw std::runtime_error("New check retained a previous language retry plan");
                std::puts("UpdateService377: new check clears previous language plan Passed");
                {std::ofstream pak(root/"languages/ru/main.pak",std::ios::binary);pak<<"PARTIAL";}
                if(!service.PrepareRussianLanguage()||wait(service).phase!=Phase::Failed)throw std::runtime_error("Corrupt Russian backup was accepted by self-hash");
                std::puts("UpdateService377: corrupted Russian backup rejected against trusted identity Passed");
                std::filesystem::remove(root/"languages/ru/backup.json");
                if(!service.PrepareRussianLanguage()||wait(service).phase!=Phase::Failed)throw std::runtime_error("Untrusted Russian backup was accepted");
                std::puts("UpdateService377: existing Russian backup without trusted identity rejected Passed");
            }
            if(argc>2&&std::string_view(argv[2])=="github")
            {
                options.installRoot=root/"public-github-check";options.apiBaseUrl="https://api.github.com";
                UpdateService service(options);if(!service.StartCheck())throw std::runtime_error("Public GitHub check submission failed");
                const auto state=wait(service);
                if(state.phase!=Phase::ManualDownload&&state.phase!=Phase::Available&&state.phase!=Phase::UpToDate)throw std::runtime_error("Public GitHub check failed: "+state.message);
                std::printf("UpdateService377: public GitHub HTTPS discovery Passed phase=%d tag=%s\n",int(state.phase),state.tag.c_str());
            }
        }
        catch(const std::exception& error){++failures;std::printf("FAIL UpdateService377 %s\n",error.what());}
    }
    return failures?1:0;
}
#endif
