#include "FusionAlmanac41Tests.h"
#include "../../Lawn/Fusion/FusionAlmanacText.h"
#include "../../Lawn/Fusion/FusionCatalog.h"
#include "../../third_party/nlohmann/json.hpp"
#include <Windows.h>
#include <bcrypt.h>
#pragma comment(lib, "bcrypt.lib")
#include <array>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <set>
#include <vector>

namespace
{
using namespace LawnFusion;
using Json = nlohmann::json;
namespace fs = std::filesystem;
FusionAlmanac41TestResult result;
std::set<uint16_t> SourcePlantBookIds()
{
    std::set<uint16_t> ids;
    for(int id=0;id<=5008;++id)
        if((id >= 0 && id <= 44) || (id >= 210 && id <= 245) ||
        (id >= 248 && id <= 256) || (id >= 300 && id <= 313) ||
        (id >= 350 && id <= 368) || (id >= 900 && id <= 1503) || id == 3000 ||
        (id >= 3500 && id <= 3502) || (id >= 4000 && id <= 4001) ||
        (id >= 5000 && id <= 5008))ids.insert(static_cast<uint16_t>(id));
    return ids;
}
std::set<uint16_t> SourceZombieBookIds()
{
    std::set<uint16_t> ids;
    for(int id=0;id<=339;++id)
        if(((id<=135)||(id>=200&&id<=262)||(id>=300&&id<=339))&&id!=247)
            ids.insert(static_cast<uint16_t>(id));
    return ids;
}
void CheckBookIds(const Json& book,const std::set<uint16_t>& expected);
void Check(bool ok,const char* expression,int line)
{
    ++result.mChecks;
    if(!ok){++result.mFailures;std::printf("    Almanac41 failed line=%d: %s\n",line,expression);}
}
#define CHECK(expression) Check(!!(expression),#expression,__LINE__)
void CheckBookIds(const Json& book,const std::set<uint16_t>& expected)
{
    std::set<uint16_t> actual;
    for(const auto& row:book.at("entries"))
    {
        CHECK(row.at("id").is_number_integer());
        CHECK(actual.insert(row.at("id").get<uint16_t>()).second);
    }
    CHECK(actual==expected);
}
Json Read(const fs::path& path)
{
    std::ifstream input(path);
    if(!input)throw std::runtime_error("cannot read almanac fixture: "+path.string());
    return Json::parse(input);
}
void Write(const fs::path& path,const Json& document)
{
    std::ofstream output(path,std::ios::binary|std::ios::trunc);
    output<<document.dump(2)<<'\n';
    if(!output)throw std::runtime_error("cannot write private almanac fixture");
}
std::string Sha256(const fs::path& path)
{
    std::ifstream input(path,std::ios::binary);
    if(!input)throw std::runtime_error("cannot open source catalog for SHA256");
    std::string bytes((std::istreambuf_iterator<char>(input)),std::istreambuf_iterator<char>());
    BCRYPT_ALG_HANDLE algorithm=nullptr;
    if(BCryptOpenAlgorithmProvider(&algorithm,BCRYPT_SHA256_ALGORITHM,nullptr,0)<0)
        throw std::runtime_error("test SHA256 provider unavailable");
    std::array<unsigned char,32> digest{};
    const auto status=BCryptHash(algorithm,nullptr,0,
        reinterpret_cast<PUCHAR>(bytes.data()),static_cast<ULONG>(bytes.size()),digest.data(),static_cast<ULONG>(digest.size()));
    BCryptCloseAlgorithmProvider(algorithm,0);
    if(status<0)throw std::runtime_error("test SHA256 failed");
    const char* hex="0123456789abcdef";std::string hash;
    for(auto byte:digest){hash+=hex[byte>>4];hash+=hex[byte&15];}
    return hash;
}
fs::path CatalogDirectory(const char* supplied)
{
    if(supplied&&*supplied)return fs::u8path(supplied);
    auto directory=fs::current_path();
    for(int depth=0;depth<9;++depth)
    {
        for(const auto& candidate:{directory/"assets"/"fusion"/"catalog",directory/"fusion"/"catalog"})
            if(fs::is_regular_file(candidate/"almanac.json"))return candidate;
        const auto parent=directory.parent_path();if(parent==directory)break;directory=parent;
    }
    throw std::runtime_error("repo/runtime Fusion catalog not found; pass catalogDirectory or run from repo");
}
struct Fixture
{
    fs::path root;
    explicit Fixture(const fs::path& catalog)
    {
        const auto parent=fs::temp_directory_path();
        root=parent/("PvZAlmanac41_"+std::to_string(GetCurrentProcessId())+"_"+std::to_string(GetTickCount64()));
        if(!fs::equivalent(root.parent_path(),parent)||!fs::create_directory(root))throw std::runtime_error("cannot create exclusive private fixture");
        try
        {
            for(const auto& file:fs::directory_iterator(catalog))
            {
                const auto name=file.path().filename().string();
                if(file.is_regular_file()&&(name=="almanac.json"||name=="almanac.source41.en.json"||
                    name=="almanac.source41.ru.json"||name=="almanac.source41.zombies.en.json"||name=="almanac.source41.zombies.ru.json"||
                    (name.rfind("almanac.ru.",0)==0&&file.path().extension()==".json")))
                    fs::copy_file(file.path(),root/file.path().filename());
            }
        }
        catch(...){std::error_code ignored;fs::remove_all(root,ignored);throw;}
    }
    ~Fixture(){std::error_code ignored;fs::remove_all(root,ignored);}
    fs::path Overlay(const char* language)const{return root/(std::string("almanac.source41.")+language+".json");}
};
bool Matches(const FusionAlmanacTranslation* text,const Json& row)
{
    return text&&text->nameUtf8==row.at("name").get<std::string>()&&text->infoUtf8==row.at("info").get<std::string>()&&
        text->loreUtf8==row.at("introduce").get<std::string>()&&text->costUtf8==row.at("cost").get<std::string>();
}
Json Row(const FusionAlmanacEntry& source)
{
    // Synthetic legacy translation book, not a claim about real English text.
    return {{"id",source.id},{"name","Legacy name "+std::to_string(source.id)},
        {"info","Legacy info "+std::to_string(source.id)},
        {"introduce",*source.loreUtf8?"Legacy lore":""},{"cost",*source.costUtf8?"Legacy cost":""},
        {"sourceFieldsSha256",source.sourceFieldsSha256}};
}
Json CompleteLegacyEnglish(const fs::path& catalog)
{
    Json book={{"schema",1},{"language","en"},{"sourceCatalogSha256",Sha256(catalog/"almanac.json")},
        {"groups",{{"plants",Json::array()},{"zombies",Json::array()}}}};
    for(size_t i=0;i<FusionReferencePlantAlmanacCount231();++i)
    {
        const auto* current=FusionPlantAlmanacAt(i);
        const auto* legacy=FusionFindReferencePlantAlmanac231(current->id);
        if(!legacy)throw std::runtime_error("missing reference231 almanac entry");
        book["groups"]["plants"].push_back(Row(*legacy));
    }
    for(size_t i=0;i<FusionReferenceZombieAlmanacCount231();++i)
        book["groups"]["zombies"].push_back(Row(*FusionFindReferenceZombieAlmanac231(FusionZombieAlmanacAt(i)->id)));
    return book;
}
template<typename Function>void Test(const char* name,Function function)
{
    std::printf("[ RUN      ] Fusion.Almanac41.%s\n",name);const int before=result.mFailures;
    try{function();}
    catch(const std::exception& exception){++result.mChecks;++result.mFailures;std::printf("    exception: %s\n",exception.what());}
    std::printf(before==result.mFailures?"[       OK ] Fusion.Almanac41.%s\n":"[  FAILED  ] Fusion.Almanac41.%s\n",name);
}
}

FusionAlmanac41TestResult RunFusionAlmanac41Tests(const char* catalogDirectory)
{
    result={};
    try
    {
        const auto catalog=CatalogDirectory(catalogDirectory);
        const auto ruOverlay=Read(catalog/"almanac.source41.ru.json");
        const auto enOverlay=Read(catalog/"almanac.source41.en.json");
        const auto ruZombies=Read(catalog/"almanac.source41.zombies.ru.json");
        const auto enZombies=Read(catalog/"almanac.source41.zombies.en.json");
        const auto plantIds=SourcePlantBookIds(),zombieIds=SourceZombieBookIds();
        CHECK(plantIds.size()==742);CHECK(zombieIds.size()==238);
        CheckBookIds(ruOverlay,plantIds);CheckBookIds(enOverlay,plantIds);
        CheckBookIds(ruZombies,zombieIds);CheckBookIds(enZombies,zombieIds);
        Test("NativeRichTextStylesAndFieldIsolation",[&]
        {
            CHECK(FusionAlmanacRichText("<color=#3D1400>A<color=red>B</color>C</color>")==
                "{KEYWORD}A{STAT}B{KEYWORD}C{NORMAL}{NORMAL}");
            CHECK(FusionAlmanacRichText("<align=left><color=black>HP:</color><color=#4B0082>270</color></align>")==
                "{KEYWORD}HP:{NORMAL}{STAT}270{NORMAL}{NORMAL}");
            CHECK(FusionAlmanacRichText("<color=#8B0000>one\\n<color=#0077b6>two\\r")==
                "{STAT}one\n{STAT}two{NORMAL}");
            CHECK(FusionAlmanacRichText("next field")=="next field{NORMAL}");
            CHECK(FusionAlmanacRichText("x < 3 and <unknown> remains")=="x < 3 and <unknown> remains{NORMAL}");
            for(const auto* overlay:{&ruOverlay,&enOverlay,&ruZombies,&enZombies})
                for(const auto& row:overlay->at("entries"))
                    for(const char* key:{"info","introduce","cost"})
                    {
                        const auto rendered=FusionAlmanacRichText(row.at(key).get<std::string>());
                        CHECK(rendered.find("<color=")==std::string::npos);
                        CHECK(rendered.find("</color>")==std::string::npos);
                        CHECK(rendered.find("<align=")==std::string::npos);
                    }
        });
        Test("ActualBundledRussianCohort",[&]
        {
            Fixture f(catalog);FusionAlmanacTextProvider provider;std::string error;
            CHECK(provider.Load(f.root.string(),error));if(!error.empty())std::printf("    load error: %s\n",error.c_str());CHECK(error.empty());
            for(const auto& row:ruOverlay.at("entries"))CHECK(Matches(provider.FindRussian(FusionPortraitGroup::Plants,row.at("id").get<uint16_t>()),row));
            CHECK(provider.FindRussian(FusionPortraitGroup::Plants,1)!=nullptr);
            CHECK(provider.FindRussian(FusionPortraitGroup::Zombies,0)!=nullptr);
            CHECK(ruZombies.at("entries").size()==238);
            for(const auto& row:ruZombies.at("entries"))CHECK(Matches(provider.FindRussian(FusionPortraitGroup::Zombies,row.at("id").get<uint16_t>()),row));
        });
        Test("CompleteLegacyEnglishThenExactCurrentCohort",[&]
        {
            Fixture f(catalog);const auto book=CompleteLegacyEnglish(f.root);const auto path=f.root/"legacy.en.json";Write(path,book);
            FusionAlmanacTextProvider provider;std::string error;CHECK(provider.LoadLocalized(f.root.string(),"en",path.string(),error));
            for(const auto& row:enOverlay.at("entries"))
            {
                bool english=false;const auto id=row.at("id").get<uint16_t>();const auto* translated=provider.Find(FusionPortraitGroup::Plants,id,&english);
                CHECK(english);CHECK(Matches(translated,row));
                const auto* source=FusionFindPlantAlmanac(id);
                CHECK(translated&&source&&translated->nameUtf8==source->nameUtf8&&translated->infoUtf8==source->infoUtf8&&
                    translated->loreUtf8==source->loreUtf8&&translated->costUtf8==source->costUtf8);
            }
            bool english=false;const auto* untouched=provider.Find(FusionPortraitGroup::Plants,2,&english);
            CHECK(english&&untouched&&untouched->nameUtf8=="Cherry Bomb");
            const auto* zombie=provider.Find(FusionPortraitGroup::Zombies,5,&english);
            CHECK(english&&zombie&&zombie->nameUtf8==FusionFindZombieAlmanac(5)->nameUtf8);
            CHECK(!provider.Find(FusionPortraitGroup::Plants,246,&english)&&!english);
            CHECK(!provider.Find(FusionPortraitGroup::Zombies,247,&english)&&!english);
            CHECK(enZombies.at("entries").size()==238);
            for(const auto& row:enZombies.at("entries"))
            {
                const auto* text=provider.Find(FusionPortraitGroup::Zombies,row.at("id").get<uint16_t>(),&english);
                CHECK(english);CHECK(Matches(text,row));
            }
        });
        Test("OverlayForeignDuplicateAndMissingReject",[&]
        {
            Fixture f(catalog);
            for(int variant=0;variant<3;++variant)
            {
                auto bad=ruOverlay;
                if(variant==0)bad["entries"][0]["id"]=65534;
                if(variant==1)bad["entries"][1]["id"]=bad["entries"][0]["id"];
                if(variant==2)bad["entries"].erase(bad["entries"].begin());
                Write(f.Overlay("ru"),bad);FusionAlmanacTextProvider provider;std::string error;
                CHECK(!provider.Load(f.root.string(),error));CHECK(error.find(variant==2?"coverage mismatch":"foreign or duplicate")!=std::string::npos);
            }
        });
        Test("OverlayHashAndMetadataReject",[&]
        {
            Fixture f(catalog);
            for(int variant=0;variant<3;++variant)
            {
                auto bad=ruOverlay;
                if(variant==0)bad["entries"][0]["sourceFieldsSha256"]=std::string(64,'0');
                if(variant==1)bad["sourceVersion"]="2.3";
                if(variant==2)bad["entries"][0]["id"]=0.0;
                Write(f.Overlay("ru"),bad);FusionAlmanacTextProvider provider;std::string error;
                CHECK(!provider.Load(f.root.string(),error));const char* expected=variant==0?"source mismatch":variant==1?"schema":"invalid source4.1 almanac ID";
                CHECK(error.find(expected)!=std::string::npos);
            }
        });
        Test("ZombieOverlaySourceAndCoverageReject",[&]
        {
            Fixture f(catalog);
            for(int variant=0;variant<3;++variant)
            {
                auto bad=ruZombies;
                if(variant==0)bad["entries"][0]["id"]=65534;
                if(variant==1)bad["entries"][0]["sourceFieldsSha256"]=std::string(64,'0');
                if(variant==2)bad["entries"].erase(bad["entries"].begin());
                Write(f.root/"almanac.source41.zombies.ru.json",bad);
                FusionAlmanacTextProvider provider;std::string error;
                CHECK(!provider.Load(f.root.string(),error));CHECK(!error.empty());
            }
        });
        Test("OverlayNameInfoAndOptionalCoverageReject",[&]
        {
            Fixture f(catalog);
            for(const char* field:{"name","info","introduce","cost"})
            {
                auto bad=ruOverlay;bad["entries"][0][field]="";Write(f.Overlay("ru"),bad);
                FusionAlmanacTextProvider provider;std::string error;CHECK(!provider.Load(f.root.string(),error));
                CHECK(error.find("field coverage")!=std::string::npos);
            }
        });
        Test("BadOverwrittenLegacyEnglishHashStillRejects",[&]
        {
            Fixture f(catalog);auto book=CompleteLegacyEnglish(f.root);
            for(auto& row:book["groups"]["plants"])if(row["id"]==1000)row["sourceFieldsSha256"]=std::string(64,'0');
            const auto path=f.root/"legacy.en.json";Write(path,book);FusionAlmanacTextProvider provider;std::string error;
            CHECK(!provider.LoadLocalized(f.root.string(),"en",path.string(),error));
            CHECK(error.find("English almanac source mismatch: plants/1000")!=std::string::npos);
            bool english=true;const auto* fallback=provider.Find(FusionPortraitGroup::Plants,1000,&english);
            const Json* expected=nullptr;
            for(const auto& row:ruOverlay.at("entries"))if(row.at("id")==1000)expected=&row;
            CHECK(!english&&fallback&&expected&&Matches(fallback,*expected));
        });
        Test("LegacyRussianUsesReferenceHashBeforeOverlay",[&]
        {
            Fixture f(catalog);bool changed=false;
            for(const auto& entry:fs::directory_iterator(f.root))
            {
                const auto name=entry.path().filename().string();if(name.rfind("almanac.ru.",0)!=0)continue;
                auto batch=Read(entry.path());if(batch.at("group")!="plants")continue;
                for(auto& row:batch["entries"])if(row["id"]==1000)
                {
                    CHECK(std::string(FusionFindReferencePlantAlmanac231(1000)->sourceFieldsSha256)!=FusionFindPlantAlmanac(1000)->sourceFieldsSha256);
                    row["sourceFieldsSha256"]=FusionFindPlantAlmanac(1000)->sourceFieldsSha256;changed=true;
                }
                Write(entry.path(),batch);
            }
            CHECK(changed);FusionAlmanacTextProvider provider;std::string error;CHECK(!provider.Load(f.root.string(),error));
            CHECK(error.find("almanac translation source mismatch: plants/1000")!=std::string::npos);
        });
        Test("FailedRussianCandidatePreservesPriorMap",[&]
        {
            Fixture f(catalog);FusionAlmanacTextProvider provider;std::string error;CHECK(provider.Load(f.root.string(),error));
            const auto* prior=provider.FindRussian(FusionPortraitGroup::Plants,0);CHECK(prior!=nullptr);
            const auto oldName=prior?prior->nameUtf8:std::string();auto bad=ruOverlay;
            bad["entries"][0]["name"]="This candidate must never commit";
            bad["entries"].back()["sourceFieldsSha256"]=std::string(64,'0');Write(f.Overlay("ru"),bad);
            CHECK(!provider.Load(f.root.string(),error));const auto* after=provider.FindRussian(FusionPortraitGroup::Plants,0);
            CHECK(after&&after->nameUtf8==oldName);CHECK(Matches(after,ruOverlay.at("entries").at(0)));
        });
    }
    catch(const std::exception& exception)
    {
        ++result.mChecks;++result.mFailures;std::printf("    Almanac41 setup failed: %s\n",exception.what());
    }
    return result;
}
