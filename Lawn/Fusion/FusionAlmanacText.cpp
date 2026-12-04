#include "FusionAlmanacText.h"
#include "FusionCatalog.h"
#include "../../third_party/nlohmann/json.hpp"
#include <algorithm>
#include <array>
#include <Windows.h>
#include <bcrypt.h>
#pragma comment(lib, "bcrypt.lib")
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <stdexcept>
#include <vector>

namespace LawnFusion
{
namespace
{
uint32_t TextKey(FusionPortraitGroup group, uint16_t id)
{
    return static_cast<uint32_t>(id) | (group == FusionPortraitGroup::Zombies ? 0x10000U : 0U);
}

bool Sha256Text(const std::string& value)
{
    return value.size() == 64 && std::all_of(value.begin(), value.end(), [](char ch)
        { return (ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'f'); });
}

std::string CatalogFileSha256(const std::filesystem::path& path)
{
    std::ifstream input(path, std::ios::binary);
    if (!input) throw std::runtime_error("cannot open source almanac catalog");
    BCRYPT_ALG_HANDLE algorithm = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    std::vector<unsigned char> object;
    try
    {
        DWORD size = 0, returned = 0;
        if (BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, nullptr, 0) < 0 ||
            BCryptGetProperty(algorithm, BCRYPT_OBJECT_LENGTH, reinterpret_cast<PUCHAR>(&size),
                sizeof(size), &returned, 0) < 0)
            throw std::runtime_error("SHA256 provider unavailable");
        object.resize(size);
        if (BCryptCreateHash(algorithm, &hash, object.data(), size, nullptr, 0, 0) < 0)
            throw std::runtime_error("cannot create catalog SHA256 hash");
        std::array<char, 65536> bytes;
        while (input)
        {
            input.read(bytes.data(), bytes.size());
            if (input.gcount() && BCryptHashData(hash, reinterpret_cast<PUCHAR>(bytes.data()),
                static_cast<ULONG>(input.gcount()), 0) < 0)
                throw std::runtime_error("cannot hash source almanac catalog");
        }
        if (!input.eof()) throw std::runtime_error("cannot read source almanac catalog");
        std::array<unsigned char, 32> digest{};
        if (BCryptFinishHash(hash, digest.data(), static_cast<ULONG>(digest.size()), 0) < 0)
            throw std::runtime_error("cannot finish catalog SHA256 hash");
        BCryptDestroyHash(hash); hash = nullptr;
        BCryptCloseAlgorithmProvider(algorithm, 0); algorithm = nullptr;
        constexpr char digits[] = "0123456789abcdef";
        std::string result;
        result.reserve(64);
        for (const auto byte : digest) { result += digits[byte >> 4]; result += digits[byte & 15]; }
        return result;
    }
    catch (...)
    {
        if (hash) BCryptDestroyHash(hash);
        if (algorithm) BCryptCloseAlgorithmProvider(algorithm, 0);
        throw;
    }
}

bool SameText(const FusionAlmanacTranslation& a, const FusionAlmanacTranslation& b)
{
    return a.nameUtf8 == b.nameUtf8 && a.infoUtf8 == b.infoUtf8 &&
        a.loreUtf8 == b.loreUtf8 && a.costUtf8 == b.costUtf8;
}

void ApplySource41Overlay(const std::filesystem::path& root,const char* locale,
    std::map<uint32_t,FusionAlmanacTranslation>& entries,FusionPortraitGroup group=FusionPortraitGroup::Plants)
{
    const bool plants=group==FusionPortraitGroup::Plants;
    const char* groupName=plants?"plants":"zombies";
    std::ifstream input(root/(std::string("almanac.source41.")+(plants?"":"zombies.")+locale+".json"));
    if(!input)throw std::runtime_error("missing source4.1 almanac overlay");
    const auto book=nlohmann::json::parse(input);
    if(book.at("schema")!=1||book.at("sourceVersion")!="4.1"||book.at("language")!=locale||book.at("group")!=groupName)
        throw std::runtime_error("invalid source4.1 almanac overlay schema");
    size_t expected=0;
    for(size_t i=0;i<(plants?FusionPlantAlmanacCount():FusionZombieAlmanacCount());++i)
    {
        const auto* entry=plants?FusionPlantAlmanacAt(i):FusionZombieAlmanacAt(i);
        if(entry&&(plants?FusionUsesSource41Plant(entry->id):FusionUsesSource41Zombie(entry->id)))++expected;
    }
    const auto& rows=book.at("entries");
    if(!rows.is_array()||rows.size()!=expected)throw std::runtime_error("source4.1 almanac overlay coverage mismatch");
    std::set<int> seen;
    for(const auto& row:rows)
    {
        if(!row.at("id").is_number_integer())throw std::runtime_error("invalid source4.1 almanac ID");
        const auto id=row.at("id").get<int64_t>();
        if(id<0||id>=65535||!(plants?FusionUsesSource41Plant(static_cast<int>(id)):FusionUsesSource41Zombie(static_cast<int>(id)))||!seen.insert(static_cast<int>(id)).second)
            throw std::runtime_error("foreign or duplicate source4.1 almanac ID");
        const auto* source=plants?FusionFindPlantAlmanac(static_cast<int>(id)):FusionFindZombieAlmanac(static_cast<int>(id));
        if(!source||row.at("sourceFieldsSha256").get<std::string>()!=source->sourceFieldsSha256)
            throw std::runtime_error("source4.1 almanac overlay source mismatch");
        FusionAlmanacTranslation text{row.at("name").get<std::string>(),row.at("info").get<std::string>(),
            row.at("introduce").get<std::string>(),row.at("cost").get<std::string>()};
        if(text.nameUtf8.empty()||text.infoUtf8.empty()||text.loreUtf8.empty()!=(!source->loreUtf8||!*source->loreUtf8)||
            text.costUtf8.empty()!=(!source->costUtf8||!*source->costUtf8))
            throw std::runtime_error(std::string("source4.1 almanac overlay field coverage mismatch: ")+groupName+"/"+std::to_string(id));
        entries[TextKey(group,static_cast<uint16_t>(id))]=std::move(text);
    }
}
}

std::string FusionAlmanacRichText(const std::string& source)
{
    std::string result;
    std::vector<std::string> colors;
    for(size_t i=0;i<source.size();)
    {
        if(source[i]=='<')
        {
            const auto end=source.find('>',i+1);
            if(end!=std::string::npos)
            {
                std::string tag=source.substr(i+1,end-i-1);
                std::transform(tag.begin(),tag.end(),tag.begin(),[](unsigned char c)
                    {return char(c>='A'&&c<='Z'?c-'A'+'a':c);});
                if(tag.rfind("color=",0)==0)
                {
                    const auto color=tag.substr(6);
                    const bool hex=(color.size()==4||color.size()==7||color.size()==9)&&color[0]=='#'&&
                        std::all_of(color.begin()+1,color.end(),[](char c)
                            {return (c>='0'&&c<='9')||(c>='a'&&c<='f');});
                    const bool named=color=="black"||color=="red"||color=="white"||color=="blue"||color=="green"||color=="yellow";
                    if(hex||named)
                    {
                        colors.emplace_back(color=="black"||color=="#3d1400"||color=="#4a2900"?"{KEYWORD}":"{STAT}");
                        result+=colors.back();i=end+1;continue;
                    }
                }
                else if(tag=="/color")
                {
                    if(!colors.empty())colors.pop_back();
                    result+=colors.empty()?"{NORMAL}":colors.back();i=end+1;continue;
                }
                else if(tag=="align=left"||tag=="align=center"||tag=="align=right"||tag=="/align")
                {i=end+1;continue;}
            }
        }
        if(source.compare(i,2,"\\n")==0){result+='\n';i+=2;}
        else if(source.compare(i,2,"\\r")==0)i+=2;
        else result+=source[i++];
    }
    result+="{NORMAL}";
    return result;
}

struct FusionAlmanacTextProvider::Impl
{
    std::map<uint32_t, FusionAlmanacTranslation> entries, englishEntries;
    bool useEnglish = false;
};

FusionAlmanacTextProvider::FusionAlmanacTextProvider() = default;
FusionAlmanacTextProvider::~FusionAlmanacTextProvider() = default;

bool FusionAlmanacTextProvider::Load(const std::string& directory, std::string& error)
{
    try
    {
        const auto root = std::filesystem::u8path(directory);
        std::vector<std::filesystem::path> files;
        for (const auto& item : std::filesystem::directory_iterator(root))
        {
            const std::string name = item.path().filename().string();
            if (item.is_regular_file() && name.rfind("almanac.ru.", 0) == 0 && item.path().extension() == ".json")
                files.push_back(item.path());
        }
        std::sort(files.begin(), files.end());
        auto result = std::make_unique<Impl>();
        for (const auto& path : files)
        {
            std::ifstream input(path);
            if (!input) throw std::runtime_error("cannot open almanac translation batch: "+path.string());
            const auto batch = nlohmann::json::parse(input);
            if (batch.at("schema") != 1 || batch.at("language") != "ru" ||
                !Sha256Text(batch.at("sourceCatalogSha256").get<std::string>()))
                throw std::runtime_error("invalid almanac translation batch schema: "+path.filename().string());
            const std::string groupName = batch.at("group").get<std::string>();
            if (groupName != "plants" && groupName != "zombies")
                throw std::runtime_error("almanac translation group must be explicit");
            const auto group = groupName == "plants" ? FusionPortraitGroup::Plants : FusionPortraitGroup::Zombies;
            const auto& rows = batch.at("entries");
            if (!rows.is_array()) throw std::runtime_error("invalid almanac translation entries");
            for (const auto& row : rows)
            {
                if (!row.at("id").is_number_integer()) throw std::runtime_error("invalid almanac translation ID");
                const int64_t id = row.at("id").get<int64_t>();
                if (id < 0 || id >= 65535) throw std::runtime_error("almanac translation ID is out of range");
                const auto* source = group == FusionPortraitGroup::Plants ?
                    FusionFindReferencePlantAlmanac231(static_cast<int>(id)) : FusionFindReferenceZombieAlmanac231(static_cast<int>(id));
                const auto hash = row.at("sourceFieldsSha256").get<std::string>();
                if (!source || !Sha256Text(hash) || !source->sourceFieldsSha256 || hash != source->sourceFieldsSha256)
                    throw std::runtime_error("almanac translation source mismatch: "+groupName+"/"+std::to_string(id));
                FusionAlmanacTranslation text{row.at("name").get<std::string>(), row.at("info").get<std::string>(),
                    row.at("introduce").get<std::string>(), row.at("cost").get<std::string>()};
                if (text.nameUtf8.empty() || text.infoUtf8.empty()) throw std::runtime_error("empty almanac translation name/info");
                const uint32_t key = TextKey(group, static_cast<uint16_t>(id));
                const auto found = result->entries.find(key);
                if (found != result->entries.end())
                {
                    if (!SameText(found->second, text)) throw std::runtime_error("conflicting almanac translation: "+groupName+"/"+std::to_string(id));
                }
                else result->entries.emplace(key, std::move(text));
            }
        }
        ApplySource41Overlay(root,"ru",result->entries);
        ApplySource41Overlay(root,"ru",result->entries,FusionPortraitGroup::Zombies);
        mImpl = std::move(result);
        error.clear();
        return true;
    }
    catch (const std::exception& exception) { error = exception.what(); return false; }
}

bool FusionAlmanacTextProvider::LoadLocalized(const std::string& directory, const std::string& locale,
    const std::string& englishJsonFile, std::string& error)
{
    if (mImpl) { mImpl->useEnglish = false; mImpl->englishEntries.clear(); }
    if (!Load(directory, error)) return false;
    if (locale == "ru") return true;
    try
    {
        if (locale != "en") throw std::runtime_error("unsupported almanac locale");
        std::ifstream input(std::filesystem::u8path(englishJsonFile));
        if (!input) throw std::runtime_error("cannot open English almanac");
        const auto book = nlohmann::json::parse(input);
        if (book.at("schema") != 1 || book.at("language") != "en")
            throw std::runtime_error("invalid English almanac schema/locale");
        const auto catalogHash = book.at("sourceCatalogSha256").get<std::string>();
        if (!Sha256Text(catalogHash) || catalogHash != CatalogFileSha256(std::filesystem::u8path(directory)/"almanac.json"))
            throw std::runtime_error("English almanac source catalog mismatch");
        const auto& groups = book.at("groups");
        if (!groups.is_object() || groups.size() != 2)
            throw std::runtime_error("English almanac needs both complete groups");
        std::map<uint32_t, FusionAlmanacTranslation> translated;
        for (const auto group : {FusionPortraitGroup::Plants, FusionPortraitGroup::Zombies})
        {
            const std::string groupName = group == FusionPortraitGroup::Plants ? "plants" : "zombies";
            const auto expected = group == FusionPortraitGroup::Plants ? FusionReferencePlantAlmanacCount231() : FusionReferenceZombieAlmanacCount231();
            const auto& rows = groups.at(groupName);
            if (!rows.is_array() || rows.size() != expected)
                throw std::runtime_error("English almanac group coverage mismatch: "+groupName);
            for (const auto& row : rows)
            {
                if (!row.at("id").is_number_integer()) throw std::runtime_error("invalid English almanac ID");
                const auto id = row.at("id").get<int64_t>();
                if (id < 0 || id >= 65535) throw std::runtime_error("English almanac ID is out of range");
                const auto* source = group == FusionPortraitGroup::Plants ?
                    FusionFindReferencePlantAlmanac231(static_cast<int>(id)) : FusionFindReferenceZombieAlmanac231(static_cast<int>(id));
                const auto hash = row.at("sourceFieldsSha256").get<std::string>();
                if (!source || !Sha256Text(hash) || !source->sourceFieldsSha256 || hash != source->sourceFieldsSha256)
                    throw std::runtime_error("English almanac source mismatch: "+groupName+"/"+std::to_string(id));
                FusionAlmanacTranslation text{row.at("name").get<std::string>(), row.at("info").get<std::string>(),
                    row.at("introduce").get<std::string>(), row.at("cost").get<std::string>()};
                if (text.nameUtf8.empty() || text.infoUtf8.empty()) throw std::runtime_error("empty English almanac name/info");
                if (text.loreUtf8.empty() != (!source->loreUtf8 || !*source->loreUtf8) ||
                    text.costUtf8.empty() != (!source->costUtf8 || !*source->costUtf8))
                    throw std::runtime_error("English almanac optional field coverage mismatch: "+groupName+"/"+std::to_string(id));
                if (!translated.emplace(TextKey(group, static_cast<uint16_t>(id)), std::move(text)).second)
                    throw std::runtime_error("duplicate English almanac ID: "+groupName+"/"+std::to_string(id));
            }
        }
        ApplySource41Overlay(std::filesystem::u8path(directory),"en",translated);
        ApplySource41Overlay(std::filesystem::u8path(directory),"en",translated,FusionPortraitGroup::Zombies);
        mImpl->englishEntries = std::move(translated);
        mImpl->useEnglish = true;
        error.clear();
        return true;
    }
    catch (const std::exception& exception) { error = exception.what(); return false; }
}

const FusionAlmanacTranslation* FusionAlmanacTextProvider::Find(FusionPortraitGroup group, uint16_t id, bool* english) const
{
    if (english) *english = false;
    if (!mImpl || (group != FusionPortraitGroup::Plants && group != FusionPortraitGroup::Zombies)) return nullptr;
    if (!mImpl->useEnglish) return FindRussian(group, id);
    const auto found = mImpl->englishEntries.find(TextKey(group, id));
    if (found == mImpl->englishEntries.end()) return nullptr;
    if (english) *english = true;
    return &found->second;
}

const FusionAlmanacTranslation* FusionAlmanacTextProvider::FindRussian(FusionPortraitGroup group, uint16_t id) const
{
    if (!mImpl || (group != FusionPortraitGroup::Plants && group != FusionPortraitGroup::Zombies)) return nullptr;
    const auto found = mImpl->entries.find(TextKey(group, id));
    return found == mImpl->entries.end() ? nullptr : &found->second;
}
}
