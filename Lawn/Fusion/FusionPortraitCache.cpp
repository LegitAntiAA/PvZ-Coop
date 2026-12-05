#include "FusionAssetIO.h"
#include "FusionPortraitCache.h"
#include "FusionAnimation.h"
#include "FusionCatalog.h"
#include "../../include/ImageLib/ImageLib.h"
#include <windows.h>
#include <bcrypt.h>
#include <array>
#include <set>
#pragma comment(lib,"bcrypt.lib")
#include "FusionNativeZombieVisual.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include "../../SexyAppFramework/Graphics.h"
#include "../../SexyAppFramework/MemoryImage.h"
#include "../../third_party/nlohmann/json.hpp"
#include <algorithm>
#include <cmath>
#include <deque>
#include <filesystem>
#include <fstream>
#include <list>
#include <map>
#include <stdexcept>

namespace LawnFusion
{
namespace
{
using Json = nlohmann::json;
namespace fs = std::filesystem;
constexpr int kPortraitSize = 160;
constexpr size_t kCachedPortraits = 96;
constexpr size_t kAtlasCachePages377 = 3;
// Increment when native Bake/preview fit or rendering policy changes.
constexpr unsigned kPortraitBakeRevision377 = 2;
constexpr uint32_t kNoAtlas377 = 0xffffffffU;

bool ValidGroup(FusionPortraitGroup group)
{
    return group == FusionPortraitGroup::Plants || group == FusionPortraitGroup::Zombies;
}

uint32_t PortraitKey(FusionPortraitGroup group, uint16_t id)
{
    return static_cast<uint32_t>(id) | (group == FusionPortraitGroup::Zombies ? 0x10000U : 0U);
}

Json ReadJson(const fs::path& path)
{
    FusionAssetInputStream input(path);
    if (!input) throw std::runtime_error("cannot open portrait JSON: "+path.string());
    return Json::parse(input);
}

void RequireNoPortraitReparse377(fs::path path, const fs::path& root)
{
    for (;;)
    {
        const DWORD attributes = GetFileAttributesW(path.c_str());
        if (attributes == INVALID_FILE_ATTRIBUTES)
        {
            const DWORD error = GetLastError();
            if (error != ERROR_FILE_NOT_FOUND && error != ERROR_PATH_NOT_FOUND)
                throw std::runtime_error("cannot inspect portrait asset path");
        }
        else if (attributes & FILE_ATTRIBUTE_REPARSE_POINT)
            throw std::runtime_error("portrait asset path contains a reparse point");
        if (path == root) return;
        const auto parent = path.parent_path();
        if (parent == path || parent.empty()) throw std::runtime_error("invalid portrait asset root");
        path = parent;
    }
}

fs::path ResolveFile(const fs::path& root, const fs::path& base, const std::string& relative)
{
    const fs::path path = fs::u8path(relative);
    if (relative.empty() || path.has_root_path())
        throw std::runtime_error("portrait asset path must be relative");
    const fs::path source = fs::absolute(base/path).lexically_normal();
    const fs::path logicalWithin = source.lexically_relative(root);
    if (logicalWithin.empty() || logicalWithin.has_root_path() || *logicalWithin.begin() == "..")
        throw std::runtime_error("portrait asset logical path is outside its manifest directory: "+relative);
    RequireNoPortraitReparse377(source, root);
    const fs::path actual = source.extension()==".png" ? ResolveFusionTexturePath(source) : ResolveFusionAssetPath(source);
    if (actual != source && source.extension() == ".png")
    {
        const fs::path fusion = root.parent_path().parent_path();
        const fs::path shared = fusion/"shared-textures";
        if (root.filename() != "portraits" || root.parent_path().filename() != "almanac" ||
            fusion.filename() != "fusion" || source.parent_path() != root/"textures" ||
            actual.parent_path() != shared)
            throw std::runtime_error("invalid portrait shared texture alias");
        RequireNoPortraitReparse377(actual, fusion);
        const auto resolved = fs::canonical(actual);
        if (!fs::is_regular_file(resolved) || resolved.parent_path() != fs::canonical(shared))
            throw std::runtime_error("portrait shared texture escapes its pool");
        return resolved;
    }
    RequireNoPortraitReparse377(actual, root);
    const fs::path resolved = fs::canonical(actual);
    const fs::path within = resolved.lexically_relative(root);
    if (within.empty() || within.has_root_path() || *within.begin() == ".." || !fs::is_regular_file(resolved))
        throw std::runtime_error("portrait asset is outside its manifest directory: "+relative);
    return resolved;
}

std::string FileHash377(const fs::path& path)
{
    FusionAssetInputStream input(path,std::ios::binary);if(!input)throw std::runtime_error("cannot open portrait hash input: "+path.string());
    BCRYPT_ALG_HANDLE algorithm=nullptr;BCRYPT_HASH_HANDLE hash=nullptr;std::vector<unsigned char> object;
    try
    {
        DWORD size=0,returned=0;if(BCryptOpenAlgorithmProvider(&algorithm,BCRYPT_SHA256_ALGORITHM,nullptr,0)<0||BCryptGetProperty(algorithm,BCRYPT_OBJECT_LENGTH,reinterpret_cast<PUCHAR>(&size),sizeof(size),&returned,0)<0)throw std::runtime_error("portrait SHA256 provider unavailable");
        object.resize(size);if(BCryptCreateHash(algorithm,&hash,object.data(),size,nullptr,0,0)<0)throw std::runtime_error("cannot create portrait SHA256");
        std::array<char,65536> bytes;while(input){input.read(bytes.data(),bytes.size());if(input.gcount()&&BCryptHashData(hash,reinterpret_cast<PUCHAR>(bytes.data()),ULONG(input.gcount()),0)<0)throw std::runtime_error("cannot hash portrait input");}
        if(!input.eof())throw std::runtime_error("cannot read portrait hash input");
        std::array<unsigned char,32> digest{};if(BCryptFinishHash(hash,digest.data(),ULONG(digest.size()),0)<0)throw std::runtime_error("cannot finish portrait SHA256");
        BCryptDestroyHash(hash);hash=nullptr;BCryptCloseAlgorithmProvider(algorithm,0);algorithm=nullptr;
        constexpr char hex[]="0123456789abcdef";std::string result;result.reserve(64);for(auto b:digest){result+=hex[b>>4];result+=hex[b&15];}return result;
    }
    catch(...){if(hash)BCryptDestroyHash(hash);if(algorithm)BCryptCloseAlgorithmProvider(algorithm,0);throw;}
}

void RequireAtlasPng377(const fs::path& path)
{
    // GetImage(stem,false) still falls through to these other formats when PNG
    // decoding fails. Alpha composition is disabled by the false argument.
    if(path.extension()!=".png")throw std::runtime_error("baked portrait atlas must use exact .png extension");
    auto stem=path;stem.replace_extension();
    for(const char* extension:{".tga",".jpg",".gif",".j2k",".jp2"})
        if(fs::exists(fs::path(stem.string()+extension)))throw std::runtime_error("ambiguous baked portrait decoder sibling");
}

struct BorrowPng377:ImageLib::Image{~BorrowPng377(){mBits=nullptr;}};

struct Bounds
{
    float minX, minY, maxX, maxY;
};

Bounds ReadBounds(const Json& data)
{
    Bounds bounds{data.at("minX").get<float>(), data.at("minY").get<float>(),
        data.at("maxX").get<float>(), data.at("maxY").get<float>()};
    const float width = bounds.maxX-bounds.minX, height = bounds.maxY-bounds.minY;
    if (!std::isfinite(bounds.minX) || !std::isfinite(bounds.minY) ||
        !std::isfinite(bounds.maxX) || !std::isfinite(bounds.maxY) ||
        !std::isfinite(width) || !std::isfinite(height) || width <= 0 || height <= 0)
        throw std::runtime_error("invalid portrait visual bounds");
    return bounds;
}
}

struct FusionPortraitCache::Impl
{
    struct Entry
    {
        fs::path package;
        uint32_t atlas377 = kNoAtlas377;
        Sexy::Rect crop377;
        Bounds bounds{};
        std::unique_ptr<Sexy::MemoryImage> image;
        std::list<uint32_t>::iterator recent;
        bool failed = false;
        bool queued = false;
        bool model = false;
        uint16_t id = 0;
    };

    struct Atlas377
    {
        fs::path path;std::string sha;int width=0,height=0;bool failed=false;
        std::unique_ptr<Sexy::MemoryImage> image;std::list<uint32_t>::iterator recent;
    };
    std::map<uint32_t,Atlas377> atlases377;
    std::list<uint32_t> atlasRecent377;
    bool baked377 = false;
    bool useBaked377 = true;

    LawnApp* app = nullptr;
    fs::path root;
    fs::path manifestPath;
    fs::file_time_type manifestVersion;
    uintmax_t manifestBytes = 0;
    std::map<uint32_t, Entry> entries;
    std::list<uint32_t> recent;
    std::deque<uint32_t> pending;
    bool deferred = false;

    std::unique_ptr<Sexy::MemoryImage> Bake(const Entry& entry) const
    {
        if (entry.model)
        {
            NativeZombieVisuals model;
            std::string error;
            if (!model.EnsurePreview(app, entry.id, error)) throw std::runtime_error(error);
            auto image = std::make_unique<Sexy::MemoryImage>(app);
            image->Create(kPortraitSize, kPortraitSize);
            image->Clear();
            Sexy::Graphics preview(image.get());
            preview.SetLinearBlend(true);
            if (!model.DrawPreview(&preview, entry.id, Sexy::Rect(2, 2, kPortraitSize-4, kPortraitSize-4)))
                throw std::runtime_error("source model portrait pose is unavailable");
            const auto* pixels = image->GetBits();
            if (std::none_of(pixels, pixels+kPortraitSize*kPortraitSize, [](auto pixel){ return (pixel>>24)!=0; }))
                throw std::runtime_error("source model portrait rendered no visible pixels");
            return image;
        }
        const Json package = ReadJson(entry.package);
        if (package.at("schema") != 1 || !package.value("static", false) ||
            !package.at("clips").empty() || !package.at("controller").at("states").empty())
            throw std::runtime_error("portrait package must contain a static visible pose");
        const Bounds bounds = ReadBounds(package.at("visualBounds"));
        if (bounds.minX != entry.bounds.minX || bounds.minY != entry.bounds.minY ||
            bounds.maxX != entry.bounds.maxX || bounds.maxY != entry.bounds.maxY)
            throw std::runtime_error("portrait bounds differ from its manifest");
        for (const auto& variant : package.at("spriteVariants"))
        {
            if (variant.value("hasBoneMetadata", true))
                throw std::runtime_error("skinned portrait sprites are unsupported");
            ResolveFile(root, entry.package.parent_path(), variant.at("texture").get<std::string>());
        }
        const int rootIndex = package.at("root").get<int>();
        const auto& nodes = package.at("nodes");
        if (rootIndex < 0 || rootIndex >= static_cast<int>(nodes.size()) || nodes[rootIndex].at("parent") != -1)
            throw std::runtime_error("invalid portrait root transform");
        const float fit = (std::min)((kPortraitSize-4)/(bounds.maxX-bounds.minX),
            (kPortraitSize-4)/(bounds.maxY-bounds.minY));
        // Schema1 visualBounds already excludes the prefab root translation,
        // matching FusionAnimation::DrawPose. Retained Almanac UI ancestor
        // translations remain in both. Do not add the editor root position.
        const float x = kPortraitSize*0.5f-fit*(bounds.minX+bounds.maxX)*0.5f;
        const float y = kPortraitSize*0.5f+fit*(bounds.minY+bounds.maxY)*0.5f;
        if (!std::isfinite(fit) || fit <= 0 || !std::isfinite(x) || !std::isfinite(y))
            throw std::runtime_error("invalid portrait fit transform");

        auto image = std::make_unique<Sexy::MemoryImage>(app);
        image->Create(kPortraitSize, kPortraitSize);
        image->Clear();
        {
            FusionAnimation animation;
            std::string error;
            if (!animation.Load(app, entry.package.string(), error)) throw std::runtime_error(error);
            Sexy::Graphics preview(image.get());
            preview.SetLinearBlend(true);
            FusionAnimationDrawOptions options;
            // A static single-Sprite icon uses the Sprite image even when its
            // preview prefab starts with a transparent SpriteRenderer.
            const auto& sprites=package.at("sprites");
            if(animation.IsStatic()&&sprites.size()==1&&sprites[0].value("enabled",true)&&sprites[0].at("color").at("a")==0)
                options.spriteAlphaOverride41=1;
            animation.DrawPose(&preview,x,y,fit/100.0f,animation.GetDefaultStateName(),0,nullptr,-1,1,&options);
        }
        // No source atlas reference survives the bake. SharedImageRef release
        // schedules zero-ref atlas deletion at the framework's normal cleanup.
        const auto* pixels = image->GetBits();
        bool visible = false;
        for (int index = 0; index < kPortraitSize*kPortraitSize; ++index)
            if ((pixels[index] >> 24) != 0) { visible = true; break; }
        if (!visible) throw std::runtime_error("portrait rendered no visible pixels");
        return image;
    }

    void LoadBaked377()
    {
        const auto path=root/"baked"/"manifest.json";
        if(!fs::exists(path))return;
        if(!fs::is_regular_file(path))throw std::runtime_error("baked portrait manifest is not a regular file");
        const auto baked=ReadJson(path);
        if(baked.at("schema")!=1||baked.at("bakeRevision")!=kPortraitBakeRevision377||baked.at("portraitSize")!=kPortraitSize||!baked.at("complete").get<bool>()||baked.at("sourceManifestSha256")!=FileHash377(manifestPath))throw std::runtime_error("baked portrait manifest identity incomplete or stale");
        const size_t pageCount=(FusionPlantAlmanacCount()+39)/40+(FusionZombieAlmanacCount()+24)/25;
        if(baked.at("pages").size()!=pageCount)throw std::runtime_error("baked portrait page count differs");
        for(const auto& page:baked.at("pages"))
        {
            const uint32_t key=page.at("key").get<uint32_t>();Atlas377 atlas;
            atlas.path=ResolveFile(root,path.parent_path(),page.at("file").get<std::string>());atlas.sha=page.at("sha256").get<std::string>();
            atlas.width=page.at("width").get<int>();atlas.height=page.at("height").get<int>();
            if(atlas.width<=0||atlas.width>1280||atlas.height<=0||atlas.height>800||!atlases377.emplace(key,std::move(atlas)).second)throw std::runtime_error("invalid baked portrait atlas");
        }
        size_t seen=0;
        for(const auto group:{FusionPortraitGroup::Plants,FusionPortraitGroup::Zombies})
        {
            const char* name=group==FusionPortraitGroup::Plants?"plants":"zombies";
            const size_t count=group==FusionPortraitGroup::Plants?FusionPlantAlmanacCount():FusionZombieAlmanacCount();
            const size_t capacity=group==FusionPortraitGroup::Plants?40:25,columns=group==FusionPortraitGroup::Plants?8:5;
            const auto& records=baked.at("groups").at(name);if(records.size()!=count)throw std::runtime_error("incomplete baked portrait catalog");
            for(size_t index=0;index<count;++index)
            {
                const auto* source=group==FusionPortraitGroup::Plants?FusionPlantAlmanacAt(index):FusionZombieAlmanacAt(index);
                if(!source)throw std::runtime_error("missing almanac source entry");
                const auto& item=records.at(std::to_string(source->id));auto& entry=entries.at(PortraitKey(group,source->id));
                const uint32_t page=PortraitKey(group,uint16_t(index/capacity));
                const int x=int(index%capacity%columns)*kPortraitSize,y=int(index%capacity/columns)*kPortraitSize;
                if(item.at("status")!="ready"||item.at("page")!=page||item.at("x")!=x||item.at("y")!=y||item.at("visiblePixels").get<int>()<=0||!atlases377.contains(page))throw std::runtime_error("baked portrait cell identity differs");
                const auto& atlas=atlases377.at(page);if(atlas.width!=int(columns)*kPortraitSize||atlas.height!=int(capacity/columns)*kPortraitSize)throw std::runtime_error("baked portrait page layout differs");
                entry.atlas377=page;entry.crop377=Sexy::Rect(x,y,kPortraitSize,kPortraitSize);++seen;
            }
        }
        if(seen!=entries.size())throw std::runtime_error("baked portrait catalog ID coverage differs");baked377=true;
    }
    bool PrepareAtlas377(uint32_t key)
    {
        auto& atlas=atlases377.at(key);if(atlas.failed)return false;
        if(atlas.image){atlasRecent377.splice(atlasRecent377.begin(),atlasRecent377,atlas.recent);return true;}
        try
        {
            RequireAtlasPng377(atlas.path);
            if(FileHash377(atlas.path)!=atlas.sha)throw std::runtime_error("baked portrait PNG hash differs");
            // ImageLib's existing API appends .png, so pass an extensionless path.
            auto imagePath=atlas.path;imagePath.replace_extension();
            std::unique_ptr<ImageLib::Image> decoded(ImageLib::GetImage(Sexy::StringToSexyString(imagePath.string()),false));
            if(!decoded||decoded->mWidth!=atlas.width||decoded->mHeight!=atlas.height)throw std::runtime_error("baked portrait PNG dimensions differ");
            RequireAtlasPng377(atlas.path);
            if(FileHash377(atlas.path)!=atlas.sha)throw std::runtime_error("baked portrait PNG changed during decode");
            auto image=std::make_unique<Sexy::MemoryImage>(app);image->SetBits(decoded->mBits,decoded->mWidth,decoded->mHeight);
            if(atlasRecent377.size()==kAtlasCachePages377){atlases377.at(atlasRecent377.back()).image.reset();atlasRecent377.pop_back();}
            atlasRecent377.push_front(key);atlas.recent=atlasRecent377.begin();atlas.image=std::move(image);return true;
        }
        catch(const std::exception& e){atlas.failed=true;LawnNet::NetTrace("Fusion baked portrait atlas unavailable key=%u reason=%s",key,e.what());return false;}
    }

    void Prepare(uint32_t key)
    {
        auto& entry = entries.at(key);
        if (entry.image || entry.failed) return;
        try
        {
            auto image = Bake(entry);
            if (recent.size() == kCachedPortraits)
            {
                entries.at(recent.back()).image.reset();
                recent.pop_back();
            }
            recent.push_front(key);
            entry.recent = recent.begin();
            entry.image = std::move(image);
        }
        catch (const std::exception& exception)
        {
            entry.failed = true;
            LawnNet::NetTrace("Fusion portrait unavailable group=%s id=%u reason=%s",
                (key & 0x10000U) ? "zombies" : "plants", static_cast<unsigned>(entry.id), exception.what());
        }
    }
};

FusionPortraitCache::FusionPortraitCache() = default;
FusionPortraitCache::~FusionPortraitCache() = default;

bool FusionPortraitCache::Load(LawnApp* app, const std::string& path, std::string& error, bool useBakedPages377)
{
    try
    {
        if (!app) throw std::runtime_error("portrait loading needs an initialized application");
        const fs::path manifestPath = fs::canonical(fs::u8path(path));
        const auto version = fs::last_write_time(manifestPath);
        const auto bytes = fs::file_size(manifestPath);
        if (mImpl && mImpl->app == app && mImpl->manifestPath == manifestPath &&
            mImpl->manifestVersion == version && mImpl->manifestBytes == bytes && mImpl->useBaked377 == useBakedPages377)
        { error.clear(); return true; }
        const Json manifest = ReadJson(manifestPath);
        if (manifest.at("schema") != 1 || manifest.at("animationSchema") != 1 ||
            !manifest.at("staticOnly").get<bool>())
            throw std::runtime_error("unsupported portrait manifest schema");
        auto result = std::make_unique<Impl>();
        result->app = app;
        result->useBaked377 = useBakedPages377;
        result->root = manifestPath.parent_path();
        result->manifestPath = manifestPath;
        result->manifestVersion = version;
        result->manifestBytes = bytes;
        const bool bakedManifestPresent377=useBakedPages377&&fs::exists(result->root/"baked"/"manifest.json");
        for (const auto group : {FusionPortraitGroup::Plants, FusionPortraitGroup::Zombies})
        {
            const char* name = group == FusionPortraitGroup::Plants ? "plants" : "zombies";
            const auto& records = manifest.at("groups").at(name);
            if (!records.is_object()) throw std::runtime_error("invalid portrait manifest group");
            for (auto it = records.begin(); it != records.end(); ++it)
            {
                const Json& record = it.value();
                if (!record.at("id").is_number_integer()) throw std::runtime_error("invalid portrait source ID");
                const int64_t id = record.at("id").get<int64_t>();
                if (id < 0 || id >= 65535 || std::to_string(id) != it.key())
                    throw std::runtime_error("portrait source ID differs from its manifest key");
                Impl::Entry entry;
                entry.id = static_cast<uint16_t>(id);
                if (record.at("status") == "ready" && record.at("publicAccepted").get<bool>())
                {
                    // Complete baked-page admission below owns every runtime image.
                    // The offline exporter loads with useBakedPages377=false and
                    // retains strict source package/path validation before Bake.
                    if(!bakedManifestPresent377)entry.package = ResolveFile(result->root, result->root, record.at("package").get<std::string>());
                    entry.bounds = ReadBounds(record.at("visualBounds"));
                }
                else if (group == FusionPortraitGroup::Zombies) entry.model = true;
                else continue;
                result->entries.emplace(PortraitKey(group, static_cast<uint16_t>(id)), std::move(entry));
            }
        }
        if(useBakedPages377)result->LoadBaked377();
        mImpl = std::move(result);
        error.clear();
        return true;
    }
    catch (const std::exception& exception) { mImpl.reset(); error = exception.what(); return false; }
}

bool FusionPortraitCache::HasBakedPages377() const
{return mImpl&&mImpl->baked377;}

bool FusionPortraitCache::ExportBakedPages377(const std::string& outputDirectory,std::string& error)
{
    try
    {
        if(!mImpl)throw std::runtime_error("portrait exporter needs a loaded manifest");
        const fs::path output=fs::absolute(fs::u8path(outputDirectory)).lexically_normal();
        if(fs::exists(output)&&(!fs::is_directory(output)||!fs::is_empty(output)))throw std::runtime_error("portrait export output must be a fresh empty directory");
        fs::create_directories(output);const auto fusionRoot=fs::canonical(mImpl->root.parent_path().parent_path());
        Json result{{"schema",1},{"bakeRevision",kPortraitBakeRevision377},{"portraitSize",kPortraitSize},{"sourceManifestSha256",FileHash377(mImpl->manifestPath)},{"complete",false},{"pages",Json::array()},{"groups",Json::object()},{"sourceInputs",Json::object()}};
        std::set<std::string> inputs;
        const auto input=[&](const fs::path& file)
        {
            const auto canonical=fs::canonical(file),relative=canonical.lexically_relative(fusionRoot);
            if(relative.empty()||relative.has_root_path()||*relative.begin()==".."||!fs::is_regular_file(canonical))throw std::runtime_error("portrait source input is outside Fusion asset root");
            const auto name=relative.generic_string();if(inputs.insert(name).second)result["sourceInputs"][name]={{"sha256",FileHash377(canonical)},{"bytes",ReadFusionAssetText(canonical).size()}};
        };
        input(mImpl->manifestPath);const auto sourceManifest=ReadJson(mImpl->manifestPath);size_t ready=0,unavailable=0;
        std::set<std::string> verifiedStaticTextures377;
        for(const auto group:{FusionPortraitGroup::Plants,FusionPortraitGroup::Zombies})
        {
            const char* name=group==FusionPortraitGroup::Plants?"plants":"zombies";
            const size_t count=group==FusionPortraitGroup::Plants?FusionPlantAlmanacCount():FusionZombieAlmanacCount();
            const size_t capacity=group==FusionPortraitGroup::Plants?40:25,columns=group==FusionPortraitGroup::Plants?8:5;
            result["groups"][name]=Json::object();result["counts"][name]=count;
            for(size_t first=0;first<count;first+=capacity)
            {
                const uint32_t pageKey=PortraitKey(group,uint16_t(first/capacity));
                Sexy::MemoryImage atlas(mImpl->app);atlas.Create(int(columns)*kPortraitSize,int(capacity/columns)*kPortraitSize);atlas.Clear();
                for(size_t index=first;index<(std::min)(first+capacity,count);++index)
                {
                    const auto* source=group==FusionPortraitGroup::Plants?FusionPlantAlmanacAt(index):FusionZombieAlmanacAt(index);
                    if(!source)throw std::runtime_error("portrait catalog order unavailable");
                    const int x=int((index-first)%columns)*kPortraitSize,y=int((index-first)/columns)*kPortraitSize;
                    Json record{{"id",source->id},{"page",pageKey},{"x",x},{"y",y}};
                    try
                    {
                        const auto& entry=mImpl->entries.at(PortraitKey(group,source->id));
                        if(entry.model)
                        {
                            std::vector<std::string> paths;std::string why;
                            if(!GetNativeZombiePreviewInputs377(source->id,paths,why))throw std::runtime_error(why);
                            for(const auto& path:paths)input(fs::u8path(path));
                        }
                        else
                        {
                            if(FileHash377(entry.package)!=sourceManifest.at("groups").at(name).at(std::to_string(source->id)).at("packageSha256").get<std::string>())throw std::runtime_error("primary portrait package hash differs");
                            input(entry.package);const auto package=ReadJson(entry.package);
                            for(const auto& variant:package.at("spriteVariants"))
                            {
                                const auto texture=ResolveFile(mImpl->root,entry.package.parent_path(),variant.at("texture").get<std::string>());
                                const auto relative=texture.lexically_relative(mImpl->root).generic_string();
                                if(!verifiedStaticTextures377.contains(relative))
                                {
                                    const auto& proofs=sourceManifest.at("textures");
                                    const auto bytes=fs::file_size(texture);const auto sha=FileHash377(texture);
                                    auto proof=proofs.find(relative);
                                    if(proof==proofs.end())
                                    {
                                        // Some unchanged source packages retain a local texture alias.
                                        // Trust only byte identity with an existing primary manifest proof.
                                        proof=std::find_if(proofs.begin(),proofs.end(),[&](const Json& record)
                                        {return bytes==record.at("bytes").get<uint64_t>()&&sha==record.at("sha256").get<std::string>();});
                                        if(proof!=proofs.end())LawnNet::NetTrace("SMOKE_PORTRAIT_EXPORT377_TEXTURE_ALIAS path=%s primary=%s trustedPrimaryMap=1",relative.c_str(),proof.key().c_str());
                                    }
                                    if(proof==proofs.end()||bytes!=proof->at("bytes").get<uint64_t>()||sha!=proof->at("sha256").get<std::string>())throw std::runtime_error("primary portrait texture hash/bytes differs");
                                    verifiedStaticTextures377.insert(relative);
                                }
                                input(texture);
                            }
                        }
                        auto image=mImpl->Bake(entry);const auto* from=image->GetBits();auto* to=atlas.GetBits();int visible=0;
                        for(int row=0;row<kPortraitSize;++row)for(int col=0;col<kPortraitSize;++col)
                        {const auto pixel=from[row*kPortraitSize+col];to[(y+row)*atlas.mWidth+x+col]=pixel;if(pixel>>24)++visible;}
                        if(!visible)throw std::runtime_error("native portrait Bake produced no visible alpha");
                        record["status"]="ready";record["visiblePixels"]=visible;record["modelPortrait"]=entry.model;++ready;
                    }
                    catch(const std::exception& e)
                    {record["status"]="unavailable";record["reason"]=e.what();++unavailable;LawnNet::NetTrace("SMOKE_PORTRAIT_EXPORT377_UNAVAILABLE group=%s id=%u reason=%s",name,unsigned(source->id),e.what());}
                    result["groups"][name][std::to_string(source->id)]=std::move(record);
                    // Export never retains hundreds of source atlases in x86 memory.
                    mImpl->app->CleanSharedImages();
                }
                atlas.BitsChanged();const auto filename=std::string(name)+"_"+std::to_string(first/capacity)+".png";const auto path=output/filename;
                BorrowPng377 encoded;encoded.mWidth=atlas.mWidth;encoded.mHeight=atlas.mHeight;encoded.mBits=atlas.GetBits();
                if(!ImageLib::WritePNGImage(Sexy::StringToSexyString(path.string()),&encoded))throw std::runtime_error("native PNG export failed: "+path.string());
                result["pages"].push_back({{"key",pageKey},{"file",filename},{"sha256",FileHash377(path)},{"width",atlas.mWidth},{"height",atlas.mHeight}});
                LawnNet::NetTrace("SMOKE_PORTRAIT_EXPORT377_PAGE group=%s page=%zu ready=%zu unavailable=%zu actualNativeBake=1",name,first/capacity,ready,unavailable);
            }
        }
        result["verifiedStaticTextures"]=verifiedStaticTextures377.size();result["declaredStaticTextures"]=sourceManifest.at("textures").size();
        result["ready"]=ready;result["unavailable"]=unavailable;result["complete"]=unavailable==0;
        std::ofstream file(output/"manifest.json",std::ios::binary);file<<result.dump(2)<<'\n';file.close();if(!file)throw std::runtime_error("cannot write portrait export manifest");
        if(unavailable)throw std::runtime_error("native portrait export incomplete; inspect per-ID source Bake failures");
        error.clear();return true;
    }
    catch(const std::exception& e){error=e.what();return false;}
}

bool FusionPortraitCache::Has(FusionPortraitGroup group, uint16_t id) const
{
    if (!mImpl || !ValidGroup(group)) return false;
    const auto found = mImpl->entries.find(PortraitKey(group, id));
    return found != mImpl->entries.end() && !found->second.failed &&
        (found->second.atlas377==kNoAtlas377||!mImpl->atlases377.at(found->second.atlas377).failed);
}

void FusionPortraitCache::SetDeferredLoading(bool deferred)
{ if (mImpl) mImpl->deferred = deferred; }

void FusionPortraitCache::Request(FusionPortraitGroup group, uint16_t id, bool priority)
{
    if (!Has(group, id)) return;
    const uint32_t key = PortraitKey(group, id);
    auto& entry = mImpl->entries.at(key);
    if(entry.atlas377!=kNoAtlas377){mImpl->PrepareAtlas377(entry.atlas377);return;}
    if (entry.image) return;
    if (entry.queued)
    {
        if (!priority) return;
        std::erase(mImpl->pending, key);
    }
    if (priority) mImpl->pending.push_front(key);
    else mImpl->pending.push_back(key);
    entry.queued = true;
}

void FusionPortraitCache::ProcessPending()
{
    if (!mImpl || mImpl->pending.empty()) return;
    const uint32_t key = mImpl->pending.front();
    mImpl->pending.pop_front();
    mImpl->entries.at(key).queued = false;
    mImpl->Prepare(key);
}

void FusionPortraitCache::ClearPending()
{
    if (!mImpl) return;
    for (const uint32_t key : mImpl->pending) mImpl->entries.at(key).queued = false;
    mImpl->pending.clear();
}

bool FusionPortraitCache::IsPending(FusionPortraitGroup group, uint16_t id) const
{
    if(!Has(group,id))return false;const auto& entry=mImpl->entries.at(PortraitKey(group,id));
    return entry.atlas377!=kNoAtlas377?!mImpl->atlases377.at(entry.atlas377).image:!entry.image;
}

bool FusionPortraitCache::IsModelPortrait(FusionPortraitGroup group, uint16_t id) const
{
    return Has(group, id) && mImpl->entries.at(PortraitKey(group, id)).model;
}

bool FusionPortraitCache::Draw(Sexy::Graphics* graphics, FusionPortraitGroup group, uint16_t id,
    const Sexy::Rect& bounds, int grayness)
{
    if (!graphics || !Has(group, id) || bounds.mWidth <= 0 || bounds.mHeight <= 0) return false;
    const uint32_t key = PortraitKey(group, id);
    auto& entry = mImpl->entries.at(key);
    const bool baked=entry.atlas377!=kNoAtlas377;
    if(baked&&!mImpl->PrepareAtlas377(entry.atlas377))return false;
    if (!baked&&!entry.image)
    {
        if (mImpl->deferred) { Request(group, id); return false; }
        mImpl->Prepare(key);
        if (!entry.image) return false;
    }
    if(!baked)mImpl->recent.splice(mImpl->recent.begin(), mImpl->recent, entry.recent);
    const int side = (std::min)(bounds.mWidth, bounds.mHeight);
    const Sexy::Rect fitted(bounds.mX+(bounds.mWidth-side)/2, bounds.mY+(bounds.mHeight-side)/2, side, side);
    const int gray = std::clamp(grayness, 0, 255);
    graphics->PushState();
    graphics->ClipRect(bounds);
    graphics->SetColorizeImages(true);
    graphics->SetColor(Sexy::Color(gray, gray, gray));
    graphics->DrawImage(baked?mImpl->atlases377.at(entry.atlas377).image.get():entry.image.get(), fitted, baked?entry.crop377:Sexy::Rect(0, 0, kPortraitSize, kPortraitSize));
    graphics->PopState();
    return true;
}
}
