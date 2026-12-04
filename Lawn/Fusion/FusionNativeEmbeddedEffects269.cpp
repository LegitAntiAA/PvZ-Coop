#include "FusionAssetIO.h"
#include "FusionNativeExtendedZombie313Bridge.h"
#include "FusionNativeNightZombie291Bridge.h"
#include "FusionNativeEmbeddedEffects269.h"
#include "FusionSourceNpc41Visual.h"
#include "FusionNativeCapturedSourcePlant314.h"
#include "FusionNativeWorldParticle269.h"
#include "FusionNative.h"
#include "FusionNativeVisual.h"
#include "FusionNativeLaserConnections269.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeDayZombie273.h"
#include "FusionNativeSourceClock313.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/EffectSystem.h"
#include "../../Sexy.TodLib/TodParticle.h"
#include "../../third_party/nlohmann/json.hpp"
#include <Windows.h>
#include <wincrypt.h>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <tuple>
#include <vector>
namespace LawnFusion
{
bool FusionUsesSource41Zombie(int id); // Source4.1 complete-family admission.
const char* NativeSourceZombiePartNode284(uint8_t part)
{
    const char* paths[]={"LoseArm","LoseHead","LoseCone","LosePaper","LoseHead/LoseGlasses"};
    return part<std::size(paths)?paths[part]:nullptr;
}
const char* NativeSourceZombiePartNode313(uint16_t kind,uint8_t part)
{
    if(kind==1&&part==uint8_t(LawnNet::NetFusionZombiePart284::Flag))return "LoseHead/LoseFlag";
    if(kind==4&&part==uint8_t(LawnNet::NetFusionZombiePart284::FirstArmor))return "LoseBucket";
    if(kind==114&&part==uint8_t(LawnNet::NetFusionZombiePart284::SecondArmor))return "LoseDoor";
    if((kind==114||kind==43||kind==212)&&part==uint8_t(LawnNet::NetFusionZombiePart284::FirstArmor))return "LoseBucket";
    return NativeSourceZombiePartNode284(part);
}
namespace
{
using Json=nlohmann::json;
Json Read(const std::string& path){FusionAssetInputStream file(path);if(!file)throw std::runtime_error("missing embedded source particle metadata");return Json::parse(file);}
std::string Digest(const std::string& value)
{
    HCRYPTPROV provider=0;HCRYPTHASH hash=0;if(!CryptAcquireContextW(&provider,nullptr,nullptr,PROV_RSA_AES,CRYPT_VERIFYCONTEXT))throw std::runtime_error("embedded SHA provider unavailable");
    bool okay=CryptCreateHash(provider,CALG_SHA_256,0,0,&hash)!=0;
    for(std::size_t i=0;okay&&i<value.size();i+=65536)okay=CryptHashData(hash,reinterpret_cast<const BYTE*>(value.data()+i),DWORD((std::min)(size_t(65536),value.size()-i)),0)!=0;
    BYTE bytes[32]{};DWORD count=32;if(okay)okay=CryptGetHashParam(hash,HP_HASHVAL,bytes,&count,0)!=0&&count==32;if(hash)CryptDestroyHash(hash);CryptReleaseContext(provider,0);
    if(!okay)throw std::runtime_error("embedded SHA validation failed");std::string out;for(BYTE b:bytes){out+="0123456789abcdef"[b>>4];out+="0123456789abcdef"[b&15];}return out;
}
struct Binding
{
    int64_t component=0,renderer=0,sortingLayer=0;uint16_t resource=0;std::string path,package;bool emission=true;int sortingOrder=0;NativeWorldParticle269Definition* definition=nullptr;
};
void ValidateOwnerDestroyedParticle273(uint16_t kind,const Json& entry,const std::string& modelPath)
{
    // Source Doll.FirstArmorFall synchronously activates Cone.LoseCone and
    // destroys its owning root with Die(2), before any rendering. Retain and
    // verify both serialized components; this does not choose a null-Sprite
    // fallback or permit other dormant/unimplemented particle systems.
    const char* proofHash=kind==21?"4cb918fe380100c4a163eef3bc4ad3dcb24c4b7fa4f3537618bddff7ea7568b5":
        kind==22?"a797f4452feeff9ca28937ece6a5d3054a31a4630277377b646b3b8cbbb8416f":
        kind==23?"a468ea2e0ec6ff7f78bf911b74d9cd460953e3a01801116550e2d82f5360b807":
        kind==105?"83231d793562388d370f438b8012fae04a9382e7b37374b70a01227778222886":
        kind==110?"a9f8c104bf918f95d7ca999b5c6b13085485b78e456a4782a301e718406774a6":
        kind==215?"6529435f392b27097a453bfe62a864055e6724b92e595a7ef2af241ee60ee166":nullptr;
    const char* modelHash=kind==21?"d83ea3808a7c29e19c1898bc64d8ec7ab4b50b1bd72ca1762ea39c01a8df381c":
        kind==22?"339a11cdf48a1be7899f9368ee00cabcbcb7442ea4ca8159796cd1cee9082703":
        kind==23?"24acb26ca0edb834836f978ad8e84dd3a4cf4411665708b98bf852832b4fb0b4":
        kind==105?"9674a5743d9c3eb75667ce1732f53e1dfad037d5024c43af7d9a3e4f02ac09a5":
        kind==110?"234a5f24d0e3cfe8d3ae473a3fe988837cf6ea28cf3b14f2b12a4a4c8cda3284":
        kind==215?"8ca996acc46de5b018d73929b2cecb4b9c395058e18ebbff6d803a00620086cd":nullptr;
    if(FusionUsesSource41Zombie(kind)&&(kind==21||kind==22||kind==23))
    {
        if(kind==21){proofHash="0b55e41e4481a924a8c855d24d6a8fec35a4000584e6286e0c1814e4bc4f0999";modelHash="7b049c0509dc3cb87437d86e233d7da1b9344d57d8d3aee91c43628e188bf22c";}
        else if(kind==22){proofHash="7d98f7de80ce17b6cea547acce40af0882b5f3feb5308f52249c7afad034f44b";modelHash="55710549ab928b007c09e8c0eceb5a25c62a0c87e6fe9df1edef432a62712d35";}
        else if(kind==23){proofHash="bb1fb96e0227c350bf5901e200cada568a7e16520a2be19a79106baf898d529b";modelHash="3d25a6dbe5d8ea9efcc2e2adf79443a0d7077e2dbb8842cf4020d6c1773ac10e";}
    }
    const auto& proof=entry.at("lifecycleProof");
    if(!proofHash||entry.at("nativeLifecycle")!="ownerDestroyedBeforeRender"||
        entry.at("canonicalProofSha256")!=proofHash||Digest(proof.dump())!=proofHash||
        entry.at("sourceModelSha256")!=modelHash)
        throw std::runtime_error("source Doll particle lifecycle proof differs");
    for(const char* field:{"sourceZombieKind","sourcePrefab","sourceParticleFileId","sourceRendererFileId",
        "serializedParticleSha256","serializedRendererSha256","nodePath"})
        if(proof.at(field)!=entry.at(field))throw std::runtime_error("source Doll lifecycle binding differs");
    FusionAssetInputStream file(modelPath,std::ios::binary);const std::string bytes((std::istreambuf_iterator<char>(file)),{});
    if(!file||Digest(bytes)!=modelHash)throw std::runtime_error("source Doll lifecycle model hierarchy differs");
}
std::vector<Binding> LoadBindings(uint16_t kind,const std::string& modelPath,const std::string& manifestPath,bool projectile=false,bool zombie=false,bool field=false)
{
    const Json model=Read(modelPath),manifest=Read(manifestPath);if(manifest.at("schema")!=1)throw std::runtime_error("unknown embedded source manifest");
    const auto& families=manifest.at(field?"fields":zombie?"zombies":projectile?"projectiles":"plants");const char* key=field?"sourceSceneType":projectile?"modelKey":"kind";
    const auto plant=std::find_if(families.begin(),families.end(),[=](const Json& p){return p.at(key)==kind;});
    if(plant==families.end()||plant->at("status")!="Passed")throw std::runtime_error("source embedded particle family remains blocked");
    if(projectile&&kind==3139)
    {
        FusionAssetInputStream exactFile(modelPath,std::ios::binary);const std::string exactBytes((std::istreambuf_iterator<char>(exactFile)),{});
        if(!exactFile||manifest.at("ownerScope")!="nativeFirstFamily41"||manifest.at("sourceVersion")!="4.1"||
           Digest(exactBytes)!="0ebc1df14674fc0eb3948e41be679c3ba1eba06c15e1ccdec15655ede42c0f69"||plant->at("sourceModelSha256")!="0ebc1df14674fc0eb3948e41be679c3ba1eba06c15e1ccdec15655ede42c0f69"||
           model.at("sourcePrefab")!="Resources/bullet/prefabs/Bullet_lotusSpruce.prefab"||
           model.at("nodes").size()!=2||!model.at("sprites").empty()||!model.at("clips").empty()||
           !model.at("ignoredBindings").empty()||model.at("deferredComponents")!=Json::array({198,199}))
            throw std::runtime_error("source139 particle-only exact model differs");
    }
    const bool actor41=!field&&!projectile&&!zombie&&NativeActorParticleModelHash41(kind);
    if(actor41)
    {
        FusionAssetInputStream input(modelPath,std::ios::binary);const std::string bytes((std::istreambuf_iterator<char>(input)),{});
        if(!input||Digest(bytes)!=NativeActorParticleModelHash41(kind)||plant->at("sourceModelSha256")!=NativeActorParticleModelHash41(kind)||
            manifest.at("ownerScope")!=NativeActorParticleModelProfile41(kind)->ownerScope||manifest.at("sourceVersion")!="4.1")throw std::runtime_error("source41 ordinary actor exact model/scope differs");
    }
    const bool snow=zombie&&(kind==55||kind==84||kind==85);
    const auto* npc=zombie?FindNativeNpc41Model(kind):nullptr;
    if(npc)
    {
        FusionAssetInputStream file(modelPath,std::ios::binary);const std::string bytes((std::istreambuf_iterator<char>(file)),{});
        if(!FusionUsesSource41Zombie(kind)||manifest.at("ownerScope")!="nativeSource41Npcs"||manifest.at("sourceVersion")!="4.1"||
            !file||Digest(bytes)!=npc->modelSha||plant->at("sourceModelSha256")!=npc->modelSha||
            model.at("sourcePrefab")!=npc->prefab||plant->at("sourcePrefab")!=npc->prefab)
            throw std::runtime_error("source41 NPC complete model/PS scope differs");
    }
    if(snow)
    {
        const char* prefab=kind==55?"Resources/zombies/_prefab/SnowConeZombie.prefab":kind==84?"Resources/zombies/_prefab/SnowNormalZombie.prefab":"Resources/zombies/_prefab/SnowBucketZombie.prefab";
        FusionAssetInputStream file(modelPath,std::ios::binary);const std::string bytes((std::istreambuf_iterator<char>(file)),{});
        if(!FusionUsesSource41Zombie(kind)||manifest.at("ownerScope")!="nativeSource41Snow"||manifest.at("sourceVersion")!="4.1"||plant->at("count")!=2||
            !file||Digest(bytes)!=plant->at("sourceModelSha256").get<std::string>()||
            model.at("sourcePrefab").get<std::string>()!=prefab||plant->at("sourcePrefab").get<std::string>()!=prefab)
            throw std::runtime_error("source41 Snow particle/model scope differs");
    }
    if(field)
    {
        const bool field41=NativeField41ModelHash(kind)!=nullptr;
        const char* prefab=kind==1?"Resources/background/prefab/Night.prefab":kind==2?"Resources/background/prefab/Pool.prefab":
            kind==3?"Resources/background/prefab/NightPool.prefab":kind==4?"Resources/background/prefab/Roof.prefab":
            kind==18?"Resources/background/prefab/Snow.prefab":kind==20?"Resources/background/prefab/Snow_6.prefab":kind==40?"Resources/background/prefab/NightSnow.prefab":nullptr;
        const char* background=kind==1?"BACKGROUND_2_NIGHT":kind==2?"BACKGROUND_3_POOL":kind==3?"BACKGROUND_4_FOG":kind==4?"BACKGROUND_5_ROOF":kind==40?"BACKGROUND_2_NIGHT":"BACKGROUND_1_DAY";
        FusionAssetInputStream file(modelPath,std::ios::binary);const std::string bytes((std::istreambuf_iterator<char>(file)),{});
        if(!prefab||manifest.at("ownerScope")!=(field41?"nativeBoardField41":"nativeBoardField277")||plant->at("nativeBackground").get<std::string>()!=background||
            model.at("sourcePrefab").get<std::string>()!=prefab||plant->at("sourcePrefab").get<std::string>()!=prefab||!file||Digest(bytes)!=plant->at("sourceModelSha256").get<std::string>())
            throw std::runtime_error("source field model identity differs");
        if(field41&&(manifest.at("sourceVersion")!="4.1"||Digest(bytes)!=NativeField41ModelHash(kind)||plant->at("count")!=2))
            throw std::runtime_error("source41 field pinned model/count differs");
    }
    std::map<std::pair<int,int64_t>,std::string> actual;
    for(const auto& component:model.at("nonRenderingComponents"))
    {
        const int type=component.at("typeId").get<int>();if(type!=198&&type!=199)continue;
        const auto key=std::make_pair(type,component.at("fileId").get<int64_t>());
        if(!actual.emplace(key,component.at("serializedComponent").get<std::string>()).second)throw std::runtime_error("duplicate source particle component");
    }
    if(actual.empty()&&!field)throw std::runtime_error("model has no source particle components");
    std::set<std::pair<int,int64_t>> covered;std::vector<Binding> result;size_t bindingCount=0;
    const char* ownerKey=field?"sourceSceneType":zombie?"sourceZombieKind":projectile?"modelKey":"plantKind";
    for(const auto& entry:manifest.at("bindings"))if(entry.contains(ownerKey)&&entry.at(ownerKey)==kind)
    {
        if(entry.at("status")!="Passed"||entry.at("sourcePrefab")!=model.at("sourcePrefab"))throw std::runtime_error("embedded source binding differs");
        const int64_t ps=entry.at("sourceParticleFileId").get<int64_t>(),renderer=entry.at("sourceRendererFileId").get<int64_t>();
        for(const auto pair:{std::make_pair(198,ps),std::make_pair(199,renderer)})
        {
            const auto found=actual.find(pair);if(found==actual.end()||!covered.insert(pair).second)throw std::runtime_error("foreign/duplicate embedded particle component");
            const auto hash=entry.at(pair.first==198?"serializedParticleSha256":"serializedRendererSha256").get<std::string>();
            if(Digest(found->second)!=hash)throw std::runtime_error("source particle component hash differs");
        }
        ++bindingCount;
        if(entry.contains("nativeLifecycle"))
        {
            if(!zombie||projectile||field)throw std::runtime_error("foreign source particle lifecycle proof");
            ValidateOwnerDestroyedParticle273(kind,entry,modelPath);continue;
        }
        Binding binding;binding.component=ps;binding.renderer=renderer;const int id=entry.at("resourceKind").get<int>();if(id<1||id>65535)throw std::runtime_error("invalid native particle resource key");binding.resource=uint16_t(id);
        if(field&&!((kind==2&&id==6000)||(kind==3&&id==6001)))throw std::runtime_error("unregistered native field particle resource");
        if(snow)
        {
            const auto node=entry.at("nodePath").get<std::string>();const int base=kind==55?7100:kind==84?7102:7104;
            if((node!="LoseHead"&&node!="LoseArm")||id!=base+(node=="LoseArm"?1:0)||entry.at("sourceModelSha256")!=plant->at("sourceModelSha256"))
                throw std::runtime_error("source41 Snow exact loss resource differs");
        }
        if(npc)
        {
            const auto* exact=FindNativeNpc41Particle(uint16_t(id));
            if(!exact||exact->kind!=kind||exact->component!=ps||exact->renderer!=renderer||entry.at("nodePath")!=exact->node||
                entry.at("effectSha256")!=exact->effectSha||entry.at("sourceModelSha256")!=npc->modelSha)
                throw std::runtime_error("source41 NPC exact PS/cache binding differs");
        }
        binding.path=entry.at("nodePath").get<std::string>();binding.emission=entry.at("defaultEmissionEnabled").get<bool>();
        if(std::none_of(model.at("nodes").begin(),model.at("nodes").end(),[&](const Json& n){return n.at("path")==binding.path;}))throw std::runtime_error("missing actual source particle node");
        const auto resource=std::find_if(manifest.at("resources").begin(),manifest.at("resources").end(),[&](const Json& r){return r.at("resourceKind")==id;});
        if(resource==manifest.at("resources").end()||resource->at("status")!="Passed")throw std::runtime_error("missing compiled source particle resource");
        const auto relative=std::filesystem::path(resource->at("package").get<std::string>());if(relative.is_absolute()||relative.lexically_normal().string().find("..")!=std::string::npos)throw std::runtime_error("invalid embedded particle resource path");
        binding.package=(std::filesystem::path(manifestPath).parent_path()/relative).string();FusionAssetInputStream file(binding.package,std::ios::binary);const std::string bytes((std::istreambuf_iterator<char>(file)),{});
        if(!file||Digest(bytes)!=resource->at("effectSha256").get<std::string>())throw std::runtime_error("compiled source particle resource hash differs");
        if(projectile&&kind==3139)
        {
            const Json effect=Json::parse(bytes);const auto& descriptor=effect.at("emitters").at(0).at("shape").at("projectedTorus");
            if(id!=3139||ps!=198099118695303065LL||renderer!=199243736805655561LL||binding.path!="Particle System"||
               resource->at("effectSha256")!="7456d524ad9f7d86775a34b52678edc085f62ddb492e9b9b9eaf983ad32877f2"||effect.at("sourceKind")!=3139||effect.at("sourceComponentIds")!=Json::array({198099118695303065LL})||
               effect.at("sourcePrefab")!=model.at("sourcePrefab")||effect.at("emitters").size()!=1||descriptor.at("sourceModelSha256")!="0ebc1df14674fc0eb3948e41be679c3ba1eba06c15e1ccdec15655ede42c0f69"||
               effect.at("sourcePrefabSha256")!="b35991f53cf0319e8cb6c6c0d77e80ba35908ddeec31b4441ddb69155452b8ee")
                throw std::runtime_error("source139 exact torus/PS/material binding differs");
        }
        if(actor41)
        {
            const auto* profile=FindNativeActorParticle41(uint16_t(id));const Json effect=Json::parse(bytes);
            if(!profile||profile->kind!=kind||profile->component!=ps||profile->renderer!=renderer||binding.path!=profile->node||
                resource->at("effectSha256")!=profile->effectSha||effect.at("sourceKind")!=kind||effect.at("sourceComponentIds")!=Json::array({ps})||
                effect.at("sourcePrefab")!=model.at("sourcePrefab")||effect.at("emitters").size()!=1||effect.at("emitters").at(0).at("sourceStopAction")!=profile->stopAction)
                throw std::runtime_error("source41 ordinary actor PS/cache/source identity differs");
        }
        if(field)
        {
            const Json effect=Json::parse(bytes);const auto& shape=effect.at("emitters").at(0).at("shape");
            const bool field41=NativeField41ModelHash(kind)!=nullptr;
            const auto* profile=field41?FindNativeField41Particle(uint16_t(id)):nullptr;
            if(field41&&(!profile||profile->scene!=kind||profile->component!=ps||binding.path!=profile->node||resource->at("effectSha256")!=profile->effectSha||shape.at("type")!=12))
                throw std::runtime_error("source41 field scene/cache/component identity differs");
            const auto& rectangle=shape.at(field41?"projectedEdge":"projectedRectangle");
            if(entry.at("sourceModelSha256")!=plant->at("sourceModelSha256")||
                rectangle.at("sourceModelSha256")!=plant->at("sourceModelSha256")||
                effect.at("sourceComponentIds")!=Json::array({ps})||effect.at("sourcePrefab")!=model.at("sourcePrefab")||
                effect.at("sourceKind")!=(field41?int(kind):id)||!effect.at("ignoredBindings").empty()||!effect.at("deferredComponents").empty()||
                rectangle.at("sourcePrefabSha256")!=entry.at("sourcePrefabSha256")||effect.at("sourcePrefabSha256")!=entry.at("sourcePrefabSha256"))
                throw std::runtime_error("source field particle/model proof differs");
            const auto& chain=entry.at("sourceHierarchy");
            if(chain.size()!=rectangle.at("ancestorTrs").size()||chain.size()!=rectangle.at("ancestorPaths").size())
                throw std::runtime_error("source field particle ancestry count differs");
            int parent=-1;
            for(size_t i=0;i<chain.size();++i)
            {
                const auto& record=chain.at(i);const auto& nodes=model.at("nodes");
                const auto node=std::find_if(nodes.begin(),nodes.end(),[&](const Json& n){return n.at("path")==record.at("path");});
                if(node==nodes.end()||node->at("parent")!=parent||record.at("path")!=rectangle.at("ancestorPaths").at(i))
                    throw std::runtime_error("source field particle ancestry differs");
                for(const char* transform:{"position","rotation","scale"})
                    if(node->at(transform)!=record.at(transform)||record.at(transform)!=rectangle.at("ancestorTrs").at(i).at(transform))
                        throw std::runtime_error("source field particle transform differs");
                parent=int(node-nodes.begin());
            }
            if(chain.empty()||chain.back().at("path")!=binding.path)
                throw std::runtime_error("source field particle node differs");
        }
        const auto& raw=actual.at({199,renderer});const std::string tag="  m_SortingOrder: ";const auto at=raw.find(tag);if(at!=std::string::npos)binding.sortingOrder=std::stoi(raw.substr(at+tag.size()));
        const std::string layerTag="  m_SortingLayerID: ";const auto layerAt=raw.find(layerTag);
        if(layerAt!=std::string::npos)binding.sortingLayer=std::stoll(raw.substr(layerAt+layerTag.size()));
        result.push_back(std::move(binding));
    }
    if(covered.size()!=actual.size()||bindingCount!=plant->at("count").get<std::size_t>())throw std::runtime_error("unbound source particle/renderer component");return result;
}
}
struct NativeEmbeddedEffects269::Impl
{
    struct Lease {uint32_t system=0;bool active=false,stopped=false,detached=false;int emission=-1;};
    LawnApp* app=nullptr;TodParticleHolder* holder=nullptr;
    std::map<uint16_t,std::vector<Binding>> bindings;
    std::map<std::pair<uint32_t,int64_t>,Lease> leases;
    std::set<std::tuple<uint32_t,uint16_t,uint32_t,int64_t>> retiredActor41;
    std::map<uint32_t,std::pair<uint32_t,uint16_t>> capturedOwners314; // actual ownerLocalUID -> captureToken/kind.
    std::map<std::tuple<uint32_t,uint32_t,uint16_t,int64_t>,Lease> capturedLeases314;

    // Separate real DataArray domain: a Plant and Projectile may have the same
    // generation. Model key also distinguishes source AUX families/components.
    std::map<uint16_t,std::vector<Binding>> projectileBindings;
    std::map<std::tuple<uint32_t,uint16_t,int64_t>,Lease> projectileLeases;
    std::map<std::tuple<uint32_t,uint16_t,int64_t>,Lease> derivedPlantLeases;
    std::map<uint16_t,std::vector<Binding>> zombieBindings;
    std::map<uint16_t,std::vector<Binding>> fieldBindings;
    std::map<uint16_t,Lease> fieldLeases41;uint64_t fieldOwnerSerial41=0;uint16_t fieldScene41=0;
    uint16_t fieldScene=0,fieldResource=0;uint32_t fieldSystem=0;float fieldX=0,fieldY=0;
    std::map<std::tuple<uint32_t,uint16_t,int64_t>,Lease> zombieLeases;
    // Separate from actor-owned polling leases: a reliable loss can arrive
    // before the first actor snapshot or after its native array slot is gone.
    using LimbKey=std::tuple<uint32_t,uint16_t,uint32_t,uint16_t,uint8_t>;
    std::map<LimbKey,uint32_t> limbEvents; // Seen key -> optional real native PS ID.
    uint32_t limbEpoch=0;
    // Never evict canonical keys to make old packets replayable. At this board
    // budget (16-bit actor ID space x two parts), further cosmetics only drop.
    static constexpr size_t maximumLimbEvents=2u*(std::numeric_limits<uint16_t>::max)();
    TodParticleSystem* System(uint32_t id) const
    {return id&&app&&app->mEffectSystem&&app->mEffectSystem->mParticleHolder==holder?app->ParticleTryToGet(static_cast<ParticleSystemID>(id)):nullptr;}
    void Kill(Lease& lease){if(auto* system=System(lease.system))system->ParticleSystemDie();lease.system=0;}
    void StopField41(){for(auto& p:fieldLeases41)Kill(p.second);fieldLeases41.clear();fieldOwnerSerial41=0;fieldScene41=0;}
    void StopField(){if(auto* system=System(fieldSystem))system->ParticleSystemDie();fieldScene=fieldResource=0;fieldSystem=0;fieldX=fieldY=0;}
    bool Valid(Board* board) const{return board&&app&&app->mBoard==board&&board->mApp==app&&IsNativeFusionBoard(board)&&app->mEffectSystem&&app->mEffectSystem->mParticleHolder==holder&&holder;}
};
NativeEmbeddedEffects269::NativeEmbeddedEffects269(LawnApp* app):mImpl(std::make_unique<Impl>())
{mImpl->app=app;mImpl->holder=app&&app->mEffectSystem?app->mEffectSystem->mParticleHolder:nullptr;}
NativeEmbeddedEffects269::~NativeEmbeddedEffects269(){mImpl->StopField41();mImpl->StopField();for(auto& entry:mImpl->leases)mImpl->Kill(entry.second);for(auto& entry:mImpl->capturedLeases314)mImpl->Kill(entry.second);for(auto& entry:mImpl->projectileLeases)mImpl->Kill(entry.second);for(auto& entry:mImpl->derivedPlantLeases)mImpl->Kill(entry.second);for(auto& entry:mImpl->zombieLeases)mImpl->Kill(entry.second);for(auto& entry:mImpl->limbEvents)if(auto* system=mImpl->System(entry.second))system->ParticleSystemDie();}
bool NativeEmbeddedEffects269::Ensure(Board* board,uint16_t kind,const std::string& model,const std::string& manifest,std::string& error)
{
    try
    {
        if(!mImpl->Valid(board))throw std::runtime_error("native embedded particle board unavailable");if(mImpl->bindings.contains(kind)){error.clear();return true;}
        auto bindings=LoadBindings(kind,model,manifest);for(auto& binding:bindings){binding.definition=FindNativeActorParticle41(binding.resource)?EnsureNativeActor41ParticleResource(board,binding.resource,binding.package,error):EnsureNativeEmbeddedParticle269Resource(board,binding.resource,binding.package,error);if(!binding.definition)return false;}
        mImpl->bindings.emplace(kind,std::move(bindings));error.clear();return true;
    }
    catch(const std::exception& ex){error=ex.what();return false;}
}
bool NativeEmbeddedEffects269::EnsureProjectile(Board* board,uint16_t kind,const std::string& model,const std::string& manifest,std::string& error)
{
    try
    {
        if(!kind||!mImpl->Valid(board))throw std::runtime_error("native embedded projectile board unavailable");
        if(mImpl->projectileBindings.contains(kind)){error.clear();return true;}
        auto bindings=LoadBindings(kind,model,manifest,true);
        for(auto& binding:bindings){binding.definition=EnsureNativeEmbeddedParticle269Resource(board,binding.resource,binding.package,error);if(!binding.definition)return false;}
        mImpl->projectileBindings.emplace(kind,std::move(bindings));error.clear();return true;
    }
    catch(const std::exception& ex){error=ex.what();return false;}
}
bool NativeEmbeddedEffects269::EnsureZombie(Board* board,uint16_t kind,const std::string& model,const std::string& manifest,std::string& error)
{
    try
    {
        if(!mImpl->Valid(board))throw std::runtime_error("native embedded zombie board unavailable");
        if(mImpl->zombieBindings.contains(kind)){error.clear();return true;}
        auto bindings=LoadBindings(kind,model,manifest,false,true);
        for(auto& binding:bindings){binding.definition=EnsureNativeEmbeddedParticle269Resource(board,binding.resource,binding.package,error);if(!binding.definition)return false;}
        mImpl->zombieBindings.emplace(kind,std::move(bindings));error.clear();return true;
    }
    catch(const std::exception& ex){error=ex.what();return false;}
}
bool NativeEmbeddedEffects269::EnsureField277(Board* board,uint16_t scene,const std::string& model,const std::string& manifest,std::vector<int64_t>& proof,std::string& error)
{
    proof.clear();
    try
    {
        if(!mImpl->Valid(board))throw std::runtime_error("native field particle Board unavailable");
        if(scene==21){
            uint16_t actual=0;
            if(!QueryNativeSourceCampaignScene41(board,actual)||actual!=21||board->mBackground!=BACKGROUND_3_POOL||GetNativeFusionRowCount(board)!=6)
                throw std::runtime_error("source21 actual scene differs");
            FusionAssetInputStream input(model,std::ios::binary);const std::string bytes((std::istreambuf_iterator<char>(input)),{});
            const auto body=Json::parse(bytes);
            if(!input||Digest(bytes)!=NativeField41ModelHash(21)||body.at("sourcePrefab")!="Resources/background/prefab/ReversalPool.prefab"||
                body.at("nodes").size()!=22||body.at("sprites").size()!=11||!body.at("ignoredBindings").empty()||body.at("deferredComponents")!=Json::array({198,199}))
                throw std::runtime_error("source21 pinned hierarchy/cosmetic PS differs");
            std::set<std::pair<int,int64_t>> actualComponents;
            for(const auto&component:body.at("nonRenderingComponents")){
                const int type=component.at("typeId").get<int>();if(type==198||type==199)actualComponents.emplace(type,component.at("fileId").get<int64_t>());
            }
            const std::set<std::pair<int,int64_t>> expected={{198,198841364053301648LL},{199,199967328832014496LL},{198,198344419225485095LL},{199,199919942235722503LL}};
            if(actualComponents!=expected)throw std::runtime_error("source21 cosmetic PS component identity differs");
            for(const auto&component:actualComponents)proof.push_back(component.second);
            error.clear();return true;
        }
        uint16_t actualScene=0;const bool field41=NativeField41ModelHash(scene)!=nullptr;
        const bool actualField41=field41&&QueryNativeSourceCampaignScene41(board,actualScene)&&actualScene==scene&&
            board->mBackground==(scene==40?BACKGROUND_2_NIGHT:BACKGROUND_1_DAY)&&GetNativeFusionRowCount(board)==(scene==20?6:5);
        if(!(actualField41||(scene==1&&board->mBackground==BACKGROUND_2_NIGHT)||(scene==2&&board->mBackground==BACKGROUND_3_POOL)||
             (scene==3&&board->mBackground==BACKGROUND_4_FOG)||(scene==4&&board->mBackground==BACKGROUND_5_ROOF)))
            throw std::runtime_error("native field scene/background differs");
        auto found=mImpl->fieldBindings.find(scene);
        if(found==mImpl->fieldBindings.end())
        {
            auto bindings=LoadBindings(scene,model,manifest,false,false,true);
            for(auto& binding:bindings){binding.definition=field41?EnsureNativeField41ParticleResource(board,binding.resource,binding.package,error):EnsureNativeEmbeddedParticle269Resource(board,binding.resource,binding.package,error);if(!binding.definition)return false;}
            found=mImpl->fieldBindings.emplace(scene,std::move(bindings)).first;
        }
        for(const auto& b:found->second){proof.push_back(b.component);proof.push_back(b.renderer);}
        error.clear();return true;
    }
    catch(const std::exception& e){error=e.what();return false;}
}
bool NativeEmbeddedEffects269::ActorResourceAdmitted41(uint16_t resource) const
{
    const auto* profile=FindNativeActorParticle41(resource);if(!profile)return false;
    const auto owner=mImpl->bindings.find(profile->kind);if(owner==mImpl->bindings.end())return false;
    return std::any_of(owner->second.begin(),owner->second.end(),[&](const Binding& b){return b.resource==resource&&b.component==profile->component&&b.definition;});
}
bool NativeEmbeddedEffects269::FieldResourceAdmitted277(uint16_t resource) const
{
    if(const auto* profile=FindNativeField41Particle(resource))
    {
        const auto found=mImpl->fieldBindings.find(profile->scene);
        return found!=mImpl->fieldBindings.end()&&found->second.size()==2&&
            std::any_of(found->second.begin(),found->second.end(),[&](const Binding& b){return b.resource==resource&&b.component==profile->component&&b.definition;});
    }
    const auto found=mImpl->fieldBindings.find(resource==6000?2:resource==6001?3:0);
    return (resource==6000||resource==6001)&&found!=mImpl->fieldBindings.end()&&found->second.size()==1&&
        found->second.front().resource==resource&&found->second.front().definition;
}
void NativeEmbeddedEffects269::ReconcileField41(Board* board,uint16_t scene,std::span<const NativeField41ParticleAnchor> anchors,int order)
{
    uint16_t actual=0;const uint64_t serial=GetNativeContextLifetimeSerial41(board);
    if(!mImpl->Valid(board)||!serial||!NativeField41ModelHash(scene)||!QueryNativeSourceCampaignScene41(board,actual)||actual!=scene||anchors.size()!=2)
    {mImpl->StopField41();return;}
    const auto found=mImpl->fieldBindings.find(scene);
    if(found==mImpl->fieldBindings.end()||found->second.size()!=2){mImpl->StopField41();return;}
    for(const auto& b:found->second)
    {
        const auto count=std::count_if(anchors.begin(),anchors.end(),[&](const auto& a){return a.component==b.component&&std::isfinite(a.x)&&std::isfinite(a.y);});
        if(count!=1){mImpl->StopField41();return;}
    }
    if(mImpl->fieldOwnerSerial41!=serial||mImpl->fieldScene41!=scene)mImpl->StopField41();
    mImpl->fieldOwnerSerial41=serial;mImpl->fieldScene41=scene;
    for(const auto& b:found->second)
    {
        const auto& a=*std::find_if(anchors.begin(),anchors.end(),[&](const auto& a){return a.component==b.component;});
        auto& lease=mImpl->fieldLeases41[b.resource];
        if(!a.active){mImpl->Kill(lease);continue;}
        auto* system=mImpl->System(lease.system);
        if(!system||system->mDead)
        {
            system=CreateNativeEmbeddedParticle269System(board,b.resource,b.definition,a.x,a.y,order,b.emission);
            if(system&&!b.definition->PrewarmSource41(system)){system->ParticleSystemDie();system=nullptr;}
            lease.system=system?uint32_t(mImpl->app->ParticleGetID(system)):0;
            if(system)LawnNet::NetTrace("Fusion field41 particle born scene=%u resource=%u component=%lld system=%u localOnly=1",scene,b.resource,static_cast<long long>(b.component),lease.system);
        }
        if(system){system->mDontUpdate=board->mPaused;system->mRenderOrder=order;system->SystemMove(a.x,a.y);}
    }
}
void NativeEmbeddedEffects269::ReconcileField277(Board* board,uint16_t scene,bool enabled,float x,float y,int order)
{
    if(!enabled||!mImpl->Valid(board)||
        !((scene==2&&board->mBackground==BACKGROUND_3_POOL)||(scene==3&&board->mBackground==BACKGROUND_4_FOG))||!std::isfinite(x)||!std::isfinite(y))
    {mImpl->StopField();return;}
    const auto found=mImpl->fieldBindings.find(scene);
    if(found==mImpl->fieldBindings.end()||found->second.size()!=1){mImpl->StopField();return;}
    const auto& b=found->second.front();
    if(mImpl->fieldScene!=scene||mImpl->fieldResource!=b.resource)mImpl->StopField();
    mImpl->fieldScene=scene;mImpl->fieldResource=b.resource;mImpl->fieldX=x;mImpl->fieldY=y;
    auto* system=mImpl->System(mImpl->fieldSystem);
    if(!system||system->mDead)
    {
        system=CreateNativeEmbeddedParticle269System(board,b.resource,b.definition,x,y,order,b.emission);
        mImpl->fieldSystem=system?uint32_t(mImpl->app->ParticleGetID(system)):0;
        if(system)LawnNet::NetTrace("Fusion field277 water started background=%d resource=%u system=%u anchor=(%.3f,%.3f) order=%d localOnly=1",int(board->mBackground),b.resource,mImpl->fieldSystem,x,y,order);
    }
    if(system){system->mDontUpdate=board->mPaused;system->mRenderOrder=order;system->SystemMove(x,y);}
}
bool NativeEmbeddedEffects269::QueryField277(const Board* board,uint16_t& resource,uint32_t& id,float& x,float& y) const
{
    resource=0;id=0;x=y=0;
    if(!mImpl->Valid(const_cast<Board*>(board))||(mImpl->fieldScene!=2&&mImpl->fieldScene!=3))return false;
    resource=mImpl->fieldResource;x=mImpl->fieldX;y=mImpl->fieldY;
    const auto* system=mImpl->System(mImpl->fieldSystem);
    const auto found=mImpl->fieldBindings.find(mImpl->fieldScene);
    if(system&&!system->mDead&&system->mEffectType==PARTICLE_FUSION_EMBEDDED269&&found!=mImpl->fieldBindings.end()&&
        found->second.size()==1&&system->mParticleDef==found->second.front().definition->Data(found->second.front().emission))id=mImpl->fieldSystem;
    return true;
}
bool NativeEmbeddedEffects269::PlayZombieLimbEvent(Board* board,const LawnNet::NetFusionLimbEvent276& event,bool& newEvent)
{
    newEvent=false;
    const auto* context=GetNativeContext(board);
    if(!mImpl->Valid(board)||!context||context->epoch!=event.mEpoch||
        !IsNativeSourceWorld313(board)||event.mRow>=GetNativeFusionRowCount(board)||
        !LawnNet::NetFusionLimbEvent276Valid(event))return false;
    if(mImpl->limbEpoch!=event.mEpoch)
    {
        for(auto& entry:mImpl->limbEvents)if(auto* system=mImpl->System(entry.second))system->ParticleSystemDie();
        mImpl->limbEvents.clear();mImpl->limbEpoch=event.mEpoch;
    }
    const uint8_t part=uint8_t(event.mPart);
    const char* path=NativeSourceZombiePartNode313(event.mSourceKind,part);
    const char* names[]={"arm","head","first-armor","second-armor","glasses","flag"};
    const char* partName=names[part]; // Canonical event validation bounds part.
    const Impl::LimbKey key{event.mEpoch,event.mZombieId,event.mZombieToken,event.mSourceKind,part};
    if(mImpl->limbEvents.contains(key))
    {
        LawnNet::NetTrace("Fusion Day limb276 duplicate epoch=%u kind=%u id=%u token=%u part=%s role=%s",
            event.mEpoch,event.mSourceKind,event.mZombieId,event.mZombieToken,partName,
            mImpl->app->NetIsClient()?"client":"host");return true;
    }
    if(mImpl->limbEvents.size()>=Impl::maximumLimbEvents)
    {
        LawnNet::NetTrace("Fusion Day limb276 dropped epoch=%u kind=%u id=%u token=%u part=%s row=%u birth=(%.3f,%.3f) reason=board-seen-capacity role=%s",
            event.mEpoch,event.mSourceKind,event.mZombieId,event.mZombieToken,partName,event.mRow,
            event.mX,event.mY,mImpl->app->NetIsClient()?"client":"host");return true;
    }
    // Consume BEFORE any resource/particle allocation. A cosmetic failure is
    // terminal for this event, independent of gameplay and owner lifetime.
    auto& systemId=mImpl->limbEvents.emplace(key,0).first->second;newEvent=true;
    const auto drop=[&](const char* reason)
    {
        LawnNet::NetTrace("Fusion Day limb276 dropped epoch=%u kind=%u id=%u token=%u part=%s node=%s row=%u birth=(%.3f,%.3f) reason=%s role=%s",
            event.mEpoch,event.mSourceKind,event.mZombieId,event.mZombieToken,partName,path,event.mRow,
            event.mX,event.mY,reason,mImpl->app->NetIsClient()?"client":"host");return true;
    };
    std::string error;
    // Resources are admitted without requiring the owner to exist. The selected
    // model's exact source bindings retain their genuine scales/lifetimes.
    if(!EnsureNativeSourceZombieVisuals(board,event.mSourceKind,&error))return drop("source-resource");
    const auto found=mImpl->zombieBindings.find(event.mSourceKind);
    if(found==mImpl->zombieBindings.end())return drop("source-binding");
    const auto binding=std::find_if(found->second.begin(),found->second.end(),[&](const Binding& b){return b.path==path;});
    if(binding==found->second.end())return drop("source-loss-node");
    auto* definition=EnsureNativeEmbeddedParticle269Resource(board,binding->resource,binding->package,error);
    if(!definition)return drop("particle-resource");
    // AnimLoseActive37EF60 overwrites the serialized PS renderer order(19/20)
    // with owner SortingGroup+1. Do not add that discarded source default.
    int order=event.mRenderOrder+1;
    if(event.mPart==LawnNet::NetFusionZombiePart284::Glasses||event.mPart==LawnNet::NetFusionZombiePart284::Flag)
    {
        // AnimLoseActive changes only its direct renderer. The nested PS
        // retains source layer "up" (TagManager ID327025431), order19.
        if(binding->sortingLayer!=327025431)return drop("unmapped-detached-source-layer");
        order=RENDER_LAYER_TOP+binding->sortingOrder;
    }
    auto* system=CreateNativeEmbeddedParticle269System(board,binding->resource,definition,event.mX,event.mY,order,binding->emission);
    if(!system)return drop("particle-capacity");
    // AnimLoseActive adds a plane to the directly selected PS only; its
    // already-active nested glasses retain their original collision module.
    if(event.mPart!=LawnNet::NetFusionZombiePart284::Glasses&&event.mPart!=LawnNet::NetFusionZombiePart284::Flag&&
        !definition->BindSourceCollision(system,float(board->GridToPixelY(0,event.mRow)+80),true,&error))
    {system->ParticleSystemDie();return drop("collision-plane");}
    systemId=uint32_t(mImpl->app->ParticleGetID(system));
    LawnNet::NetTrace("Fusion Day limb276 started epoch=%u kind=%u id=%u token=%u part=%s node=%s row=%u resource=%u system=%u birth=(%.3f,%.3f) order=%d role=%s",
        event.mEpoch,event.mSourceKind,event.mZombieId,event.mZombieToken,partName,path,event.mRow,binding->resource,systemId,event.mX,event.mY,order,
        mImpl->app->NetIsClient()?"client":"host");
    return true;
}
void NativeEmbeddedEffects269::Update(Board* board)
{
    if(!mImpl->Valid(board)||board->mPaused||mImpl->app->mGameScene!=SCENE_PLAYING)return;
    // Raw-body resource preflight can precede background adoption. Resolve the
    // current immutable projection definition on the real native update phase.
    for(auto& entry:mImpl->bindings)for(auto& binding:entry.second)
    {
        std::string error;auto* definition=FindNativeActorParticle41(binding.resource)?EnsureNativeActor41ParticleResource(board,binding.resource,binding.package,error):EnsureNativeEmbeddedParticle269Resource(board,binding.resource,binding.package,error);
        if(definition==binding.definition)continue;
        for(auto& held:mImpl->leases)if(held.first.second==binding.component)
        {
            auto* owner=board->mPlants.DataArrayTryToGet(held.first.first);const auto* data=owner?GetNativePlantData(owner):nullptr;
            if(data&&data->kind==entry.first){mImpl->Kill(held.second);held.second.active=false;}
        }
        binding.definition=definition; // Failed projection admission cannot use old geometry.
    }
    for(auto it=mImpl->retiredActor41.begin();it!=mImpl->retiredActor41.end();)
    {
        const auto* owner=board->mPlants.DataArrayTryToGet(std::get<0>(*it));const auto* data=owner?GetNativePlantData(owner):nullptr;
        if(!data||data->kind!=std::get<1>(*it)||data->instanceToken!=std::get<2>(*it))it=mImpl->retiredActor41.erase(it);else ++it;
    }
    std::set<std::pair<uint32_t,int64_t>> observed;Plant* plant=nullptr;const auto* context=GetNativeContext(board);
    while(board->IteratePlants(plant))
    {
        const auto* data=GetNativePlantData(plant);if(!data||plant->mDead||!plant->IsOnBoard())continue;
        bool held=false;for(const auto& hold:context->gloveHolds)if(hold.plantId==plant->mNetId&&hold.instanceToken==data->instanceToken)held=true;if(held){const auto* profile=NativeActorParticleModelProfile41(data->kind);if(!FusionUsesSource41Plant(data->kind)||!profile||!profile->movingCircle)continue;}
        const auto found=mImpl->bindings.find(data->kind);if(found==mImpl->bindings.end())continue;const uint32_t generation=board->mPlants.DataArrayGetID(plant);
        for(const auto& binding:found->second)
        {
            const auto key=std::make_pair(generation,binding.component);observed.insert(key);auto& lease=mImpl->leases[key];bool active=false;float x=0,y=0;
            if(!binding.definition){mImpl->Kill(lease);lease.active=false;continue;}
            const auto retiredKey=std::make_tuple(generation,data->kind,data->instanceToken,binding.component);
            if(const auto* profile=FindNativeActorParticle41(binding.resource);profile&&profile->stopAction==2)
            {
                const auto* previous=mImpl->System(lease.system);
                if(lease.active&&lease.system&&(!previous||previous->mDead))mImpl->retiredActor41.insert(retiredKey);
                if(mImpl->retiredActor41.contains(retiredKey)){mImpl->Kill(lease);lease.active=false;continue;}
            }
            if(!GetNativeSourcePlantNodeActivity(plant,binding.path.c_str(),active)||!GetNativeSourcePlantNodePoint(plant,binding.path.c_str(),x,y)||!std::isfinite(x)||!std::isfinite(y))active=false;
            if(!active){mImpl->Kill(lease);lease.active=false;lease.stopped=false;continue;}
            const bool emission=lease.emission<0?binding.emission:lease.emission!=0;active=active&&!lease.stopped;
            if(!active){mImpl->Kill(lease);lease.active=false;continue;}
            if(!lease.active)
            {
                if(auto* system=CreateNativeEmbeddedParticle269System(board,binding.resource,binding.definition,x,y,plant->mRenderOrder+binding.sortingOrder+1,emission))lease.system=uint32_t(mImpl->app->ParticleGetID(system));
                else continue; // Actual failed allocation may retry; no fake accepted birth.
                lease.active=true;
                if(const auto* proof=std::getenv("PVZ_COOP_SMOKE_FUSION_BITE41");proof&&!std::strcmp(proof,"1"))
                    LawnNet::NetTrace("SMOKE_BITE41_PS role=%s kind=%u id=%u token=%u stage=%u resource=%u system=%u node=%s component=%lld generation=%u",
                        board->mApp->NetIsClient()?"client":"host",data->kind,plant->mNetId,data->instanceToken,
                        data->damageStage,binding.resource,lease.system,binding.path.c_str(),static_cast<long long>(binding.component),generation);
            }
            if(auto* system=mImpl->System(lease.system)){binding.definition->SetEmission(system,emission);system->SystemMove(x,y);}
            // Natural one-shot completion keeps active=true. Only a real source
            // node re-enable/Play rearms it; a draw/update never restarts the clock.
        }
    }
    for(auto it=mImpl->leases.begin();it!=mImpl->leases.end();)if(!observed.contains(it->first)){mImpl->Kill(it->second);it=mImpl->leases.erase(it);}else ++it;
    // Plant.Die5 removed only the source Plant component/main Animator. The
    // retained actual Tod leases stay under the real capture owner generation.
    for(const auto& item:mImpl->capturedOwners314)
    {
        const auto ownerUID=item.first,token=item.second.first;const auto kind=item.second.second;
        const auto found=mImpl->bindings.find(kind);if(found==mImpl->bindings.end())continue;
        for(const auto& binding:found->second)
        {
            auto& lease=mImpl->capturedLeases314[{ownerUID,token,kind,binding.component}];
            bool active=false;float x=0,y=0;int order=0;
            if(!binding.definition||!GetCapturedSourcePlant314Node(board,ownerUID,kind,binding.path.c_str(),x,y,active,order)||!active)
            {mImpl->Kill(lease);lease.active=false;continue;}
            if(lease.stopped)continue;const bool emission=lease.emission<0?binding.emission:lease.emission!=0;
            if(!lease.active)
            {
                // Late join starts a genuine CURRENT continuous presentation.
                // Historical transient particles/trail segments are not replayed.
                if(auto* ps=CreateNativeEmbeddedParticle269System(board,binding.resource,binding.definition,x,y,order,emission))lease.system=uint32_t(mImpl->app->ParticleGetID(ps));
                else continue;lease.active=true;
            }
            if(auto* ps=mImpl->System(lease.system)){binding.definition->SetEmission(ps,emission);ps->SystemMove(x,y);ps->mRenderOrder=order;}
        }
    }
    for(auto& entry:mImpl->projectileBindings)for(auto& binding:entry.second)
    {
        std::string error;auto* definition=EnsureNativeEmbeddedParticle269Resource(board,binding.resource,binding.package,error);
        if(definition==binding.definition)continue;
        for(auto& held:mImpl->projectileLeases)if(std::get<1>(held.first)==entry.first&&std::get<2>(held.first)==binding.component)
        {mImpl->Kill(held.second);held.second.active=false;}
        for(auto& held:mImpl->derivedPlantLeases)if(std::get<1>(held.first)==entry.first&&std::get<2>(held.first)==binding.component)
        {mImpl->Kill(held.second);held.second.active=false;}
        binding.definition=definition;
    }
    std::set<std::tuple<uint32_t,uint16_t,int64_t>> projectileObserved;Projectile* projectile=nullptr;
    while(board->IterateProjectiles(projectile))
    {
        if(projectile->mDead)continue;const uint16_t kind=GetNativeEmbedded269ProjectileModelKey(projectile);if(!kind)continue;
        const auto found=mImpl->projectileBindings.find(kind);if(found==mImpl->projectileBindings.end())continue;
        const uint32_t generation=board->mProjectiles.DataArrayGetID(projectile);if(!generation)continue;
        for(const auto& binding:found->second)
        {
            const auto key=std::make_tuple(generation,kind,binding.component);projectileObserved.insert(key);auto& lease=mImpl->projectileLeases[key];
            bool active=false;float x=0,y=0;
            if(!binding.definition||!GetNativeSourceProjectile269NodeActivity(projectile,binding.path.c_str(),active)||
               !GetNativeSourceProjectile269NodePoint(projectile,binding.path.c_str(),x,y)||!std::isfinite(x)||!std::isfinite(y))active=false;
            if(!active){mImpl->Kill(lease);lease.active=false;continue;}
            if(!lease.active)
            {
                if(auto* system=CreateNativeEmbeddedParticle269System(board,binding.resource,binding.definition,x,y,projectile->mRenderOrder+binding.sortingOrder+1,binding.emission))
                {
                    // This exact source PS genuinely enables Prewarm. Birth
                    // runs one native warm phase; reconciliation never repeats it.
                    if(binding.resource==3139&&!binding.definition->PrewarmSource41(system)){system->ParticleSystemDie();continue;}
                    lease.system=uint32_t(mImpl->app->ParticleGetID(system));
                }
                else continue;
                lease.active=true;
            }
            if(auto* system=mImpl->System(lease.system)){binding.definition->SetEmission(system,binding.emission);system->SystemMove(x,y);}
        }
    }
    for(auto it=mImpl->projectileLeases.begin();it!=mImpl->projectileLeases.end();)
        if(!projectileObserved.contains(it->first)){mImpl->Kill(it->second);it=mImpl->projectileLeases.erase(it);}else ++it;
    // External LightBall belongs to the actual connected main Plant generation.
    // Resource cache is shared; leases are a separate real Plant identity domain.
    std::set<std::tuple<uint32_t,uint16_t,int64_t>> derivedObserved;plant=nullptr;
    while(board->IteratePlants(plant))
    {
        if(plant->mDead)continue;const uint16_t kind=GetNativeEmbedded269DerivedPlantModelKey(plant);if(!kind)continue;
        const auto found=mImpl->projectileBindings.find(kind);if(found==mImpl->projectileBindings.end())continue;
        const uint32_t generation=board->mPlants.DataArrayGetID(plant);if(!generation)continue;
        float ballX=0,ballY=0;int row=plant->mRow;
        if(kind==4937&&!GetNativeLaserConnections269BallPoint(plant,ballX,ballY,row))continue;
        for(const auto& binding:found->second)
        {
            const auto key=std::make_tuple(generation,kind,binding.component);derivedObserved.insert(key);auto& lease=mImpl->derivedPlantLeases[key];
            bool active=false;float x=0,y=0;
            if(!binding.definition||!GetNativeSourceDerivedPlant269NodeActivity(plant,binding.path.c_str(),active)||
               !GetNativeSourceDerivedPlant269NodePoint(plant,binding.path.c_str(),x,y)||!std::isfinite(x)||!std::isfinite(y))active=false;
            if(!active){mImpl->Kill(lease);lease.active=false;continue;}
            if(!lease.active)
            {
                if(auto* system=CreateNativeEmbeddedParticle269System(board,binding.resource,binding.definition,x,y,
                   Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,row,binding.sortingOrder+1),binding.emission))lease.system=uint32_t(mImpl->app->ParticleGetID(system));
                else continue;
                lease.active=true;
            }
            if(auto* system=mImpl->System(lease.system)){binding.definition->SetEmission(system,binding.emission);system->SystemMove(x,y);}
        }
    }
    for(auto it=mImpl->derivedPlantLeases.begin();it!=mImpl->derivedPlantLeases.end();)
        if(!derivedObserved.contains(it->first)){mImpl->Kill(it->second);it=mImpl->derivedPlantLeases.erase(it);}else ++it;
    std::set<std::tuple<uint32_t,uint16_t,int64_t>> zombieObserved;Zombie* zombie=nullptr;
    while(board->IterateZombies(zombie))
    {
        const auto* data=GetNativeSourceZombieData(zombie);if(!data||zombie->mDead)continue;
        const auto found=mImpl->zombieBindings.find(data->kind);if(found==mImpl->zombieBindings.end())continue;
        const uint32_t generation=board->mZombies.DataArrayGetID(zombie);if(!generation)continue;
        for(auto& binding:found->second)
        {
            const auto key=std::make_tuple(generation,data->kind,binding.component);zombieObserved.insert(key);
            // Reliable callbacks own exact part births, including after the
            // owner disappears. A hydrated missing part never starts a lease.
            bool reliable=false;
            for(uint8_t part=0;part<=uint8_t(LawnNet::NetFusionZombiePart284::Flag);++part)
            {
                if(!LawnNet::NetFusionZombiePart284Supported(data->kind,LawnNet::NetFusionZombiePart284(part)))continue;
                const char* path=NativeSourceZombiePartNode313(data->kind,part);
                if(path&&binding.path==path){reliable=true;break;}
            }
            if(reliable||(IsNativeDayZombie273(zombie)&&binding.path.starts_with("LoseHead/")))continue;
            auto& lease=mImpl->zombieLeases[key];bool active=false;float x=0,y=0;
            // AnimLoseActive detached the real source subtree. Its native Tod
            // particles now keep their birth transform and own lifetime.
            if(lease.detached)continue;
            std::string error;auto* definition=EnsureNativeEmbeddedParticle269Resource(board,binding.resource,binding.package,error);
            if(definition!=binding.definition){mImpl->Kill(lease);lease.active=false;binding.definition=definition;}
            if(!definition||!GetNativeSourceZombie269NodeActivity(zombie,binding.path.c_str(),active)||
               !GetNativeSourceZombie269NodePoint(zombie,binding.path.c_str(),x,y))active=false;
            if(!active){mImpl->Kill(lease);lease.active=false;continue;}
            if(board->mApp->NetIsClient()&&data->kind==207&&binding.path=="Trail_1/Trail_1")
            {const auto* v=GetNativeJackson291(zombie);lease.emission=v&&!v->moonWalkFinished&&v->phase!=FusionNightZombie281Phase::Death?1:0;}
            if(board->mApp->NetIsClient()&&data->kind==208&&binding.path=="Trail/Trail_1")
            {const auto* v=GetNativeExtendedZombie313(zombie);lease.emission=v&&v->quickMove208?1:0;}
            const bool emission=lease.emission<0?binding.emission:lease.emission!=0;
            if(!lease.active)
            {
                auto* system=CreateNativeEmbeddedParticle269System(board,binding.resource,definition,x,y,
                    zombie->mRenderOrder+binding.sortingOrder+1,emission);
                if(!system)continue;
                const bool detached=binding.path=="LoseHead"||binding.path.starts_with("LoseHead/")||
                    binding.path=="LoseArm"||binding.path.starts_with("LoseArm/");
                const bool sourcePlane=binding.path=="LoseHead"||binding.path=="LoseArm";
                // Native flat-row floor projection; roof is not admitted here.
                // Nested PS did not receive AnimLoseActive's AddPlane callback.
                if(sourcePlane&&!definition->BindSourceCollision(system,float(board->GridToPixelY(0,zombie->mRow)+80),true,&error))
                {system->ParticleSystemDie();continue;}
                lease.system=uint32_t(mImpl->app->ParticleGetID(system));lease.active=true;
                lease.detached=detached;
            }
            if(auto* system=mImpl->System(lease.system))
            {if(!lease.detached){definition->SetEmission(system,emission);system->SystemMove(x,y);}}
        }
    }
    for(auto it=mImpl->zombieLeases.begin();it!=mImpl->zombieLeases.end();)
        if(!zombieObserved.contains(it->first)){if(!it->second.detached)mImpl->Kill(it->second);it=mImpl->zombieLeases.erase(it);}else ++it;
}
bool NativeEmbeddedEffects269::SetEmission(Plant* plant,const char* path,bool enabled)
{
    const auto* data=GetNativePlantData(plant);if(!data||!path||!mImpl->Valid(plant->mBoard))return false;const auto found=mImpl->bindings.find(data->kind);if(found==mImpl->bindings.end())return false;
    for(const auto& binding:found->second)if(binding.path==path){auto& lease=mImpl->leases[{plant->mBoard->mPlants.DataArrayGetID(plant),binding.component}];lease.emission=enabled?1:0;return true;}return false;
}
bool NativeEmbeddedEffects269::Play(Plant* plant,const char* path)
{
    const auto* data=GetNativePlantData(plant);if(!data||!path||!mImpl->Valid(plant->mBoard))return false;const auto found=mImpl->bindings.find(data->kind);if(found==mImpl->bindings.end())return false;
    for(const auto& binding:found->second)if(binding.path==path){auto& lease=mImpl->leases[{plant->mBoard->mPlants.DataArrayGetID(plant),binding.component}];if(mImpl->System(lease.system)&&!lease.stopped)return true;mImpl->Kill(lease);lease.active=false;lease.stopped=false;return true;}return false;
}
bool NativeEmbeddedEffects269::StopAndClear(Plant* plant,const char* path)
{
    const auto* data=GetNativePlantData(plant);if(!data||!path||!mImpl->Valid(plant->mBoard))return false;const auto found=mImpl->bindings.find(data->kind);if(found==mImpl->bindings.end())return false;
    for(const auto& binding:found->second)if(binding.path==path){auto& lease=mImpl->leases[{plant->mBoard->mPlants.DataArrayGetID(plant),binding.component}];mImpl->Kill(lease);lease.stopped=true;return true;}return false;
}
}

namespace LawnFusion {
void NativeEmbeddedEffects269::CapturePlant314(Board* board,uint32_t oldUID,uint32_t ownerUID,uint32_t token,uint16_t kind)
{
 if(!mImpl->Valid(board)||!ownerUID||!token)return;
 mImpl->capturedOwners314[ownerUID]={token,kind};const auto found=mImpl->bindings.find(kind);if(found==mImpl->bindings.end())return;
 for(const auto& binding:found->second)
 {const auto at=mImpl->leases.find({oldUID,binding.component});if(at==mImpl->leases.end())continue;
  mImpl->capturedLeases314[{ownerUID,token,kind,binding.component}]=std::move(at->second);mImpl->leases.erase(at);}
}
void NativeEmbeddedEffects269::ReleaseCapturedPlant314(uint32_t ownerUID,uint32_t token)
{
 for(auto at=mImpl->capturedLeases314.begin();at!=mImpl->capturedLeases314.end();)
  if(std::get<0>(at->first)==ownerUID&&std::get<1>(at->first)==token){mImpl->Kill(at->second);at=mImpl->capturedLeases314.erase(at);}else ++at;
 const auto at=mImpl->capturedOwners314.find(ownerUID);if(at!=mImpl->capturedOwners314.end()&&at->second.first==token)mImpl->capturedOwners314.erase(at);
}
}

namespace LawnFusion {
bool NativeEmbeddedEffects269::SetEmission(Zombie* z,const char* path,bool enabled)
{
 const auto* d=GetNativeSourceZombieData(z);if(!d||!path||!mImpl->Valid(z->mBoard))return false;
 const auto found=mImpl->zombieBindings.find(d->kind);if(found==mImpl->zombieBindings.end())return false;
 const auto uid=z->mBoard->mZombies.DataArrayGetID(z);if(!uid||z->mBoard->mZombies.DataArrayTryToGet(uid)!=z)return false;
 for(const auto& b:found->second)if(b.path==path){mImpl->zombieLeases[{uid,d->kind,b.component}].emission=enabled?1:0;return true;}
 return false;
}
}
