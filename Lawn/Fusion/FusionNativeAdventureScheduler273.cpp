#include "FusionNativeAdventureScheduler273.h"
#include "FusionNativeAdventure273.h"
#include "FusionNativeHammer19_41.h"
#include "FusionNativeGraveItem41.h"
#include "FusionNativeHeavyZombie313BBridge.h"
#include "FusionNativeLastPlants269.h"
#include "FusionNative.h"
#include "FusionNativeSnowMap41.h"
#include "FusionSourceSeedRain43Data.h"
#include "FusionNativeZombies.h"
#include "FusionNativeZombiePreflight280.h"
#include "FusionSourceZombieClosure280.h"
#include "FusionCampaign272Rules.h"
#include "FusionCampaign342Rules.h"
#include "FusionCampaign41WavePlanner.h"
#include "FusionCampaign41Adapter.h"
#include "FusionConveyor305Rules.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativeZombieVisual.h"
#include "../Board.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include <cmath>
#include <algorithm>
#include <vector>

namespace LawnFusion
{
namespace
{
using Result=FusionAdventureScheduler273Result;
struct Adapter
{
    Board* board;
    std::string* error;
    std::vector<uint16_t> prepared;
    FusionCampaign342Plan plan;
    FusionAdventureScheduler273Random random;
};
bool Reject(Adapter& a,const char* message)
{if(a.error)*a.error=message;return false;}
bool Current(Board* b)
{return IsNativeSourceAdventureWorld342(b);}
bool Input41(const FusionCampaign342Plan& plan,int cycle,int difficulty,int coop,FusionCampaign41WaveInput& output,std::string* error)
{
    const auto* source=plan.source;
    if(plan.campaign41){
        const auto*d=plan.campaign41;FusionCampaign41WaveInput next;next.key=d->key;next.cycle=cycle;next.sourceDifficulty=difficulty;next.coopDifficulty=coop;
        if(!FusionCampaign41InitialSettings(d->key,next.settings)){if(error)*error="Source strategy initial settings unavailable.";return false;}
        output=next;return true;
    }
    const auto* d=source?FindFusionCampaign41({0,source->level}):nullptr;
    const auto fail=[&](const char* why){if(error)*error=why;return false;};
    if(!source||!d||d->registeredLevelData||d->scene!=source->scene||d->rows!=source->rows||
       d->columns!=source->columns||d->firstCycleWaves!=source->firstCycleWaves)
        return fail("Source4.1 mode0 descriptor differs from its native scene/session projection.");
    FusionCampaign41Settings before;before.sun=source->initialSun;before.money=source->initialMoney;
    FusionCampaign41WaveInput next;next.key=d->key;next.cycle=cycle;next.sourceDifficulty=difficulty;next.coopDifficulty=coop;
    if(!ApplyFusionCampaign41Setup(*d,before,next.settings))return fail("Source4.1 mode0 typed setup rejected.");
    if(FusionCampaign41HasTag(next.settings,FusionCampaign41Field::isConvey)!=source->conveyor||next.settings.cardBank==source->conveyor)
        return fail("Source4.1 mode0 native bank/controller policy differs.");
    if(source->conveyor)
    {
        const auto* belt=FindFusionConveyor305Profile(source->level);
        if(!belt||belt->intervalSeconds!=next.settings.conveyorInterval||belt->orderedPool.size()!=d->conveyor.size()||
           !std::equal(belt->orderedPool.begin(),belt->orderedPool.end(),d->conveyor.begin()))
            return fail("Source4.1 mode0 conveyor differs from its existing native feed.");
    }
    output=next;return true;
}
bool Dependencies41(const FusionCampaign342Plan& plan,const FusionCampaign41WaveInput& input,std::vector<uint16_t>& output,std::string* error,bool strictSource41=false)
{
    std::vector<uint16_t> nominal,roots,closure;std::string why;
    if(CollectFusionCampaign41WaveDependencies(input,nominal,why)!=FusionCampaign41WaveResult::Okay)
    {if(error)*error=why;return false;}
    for(auto kind:nominal)
    {
        std::vector<uint16_t> variants;if(!FusionCampaign342SpawnKinds(plan,kind,variants))return false;
        for(auto variant:variants)if(std::find(roots.begin(),roots.end(),variant)==roots.end())roots.push_back(variant);
    }
    if(!BuildFusionSourceZombieClosure280(roots,closure,error))return false;
    // Strict4.1 parity is separate from existing working native playability.
    // Both paths require exact source nominal/remapped kinds in the canonical
    // native factory closure; neither substitutes unknown NPCs. Later reviewed
    // source cohort additions update strict parity without a second NPC list.
    for(auto kind:closure)if(strictSource41&&!FusionUsesSource41Zombie(kind))
    {if(error)*error="Source4.1 campaign NPC dependencyKind="+std::to_string(kind)+" is not admitted";return false;}
    output=std::move(closure);return true;
}
bool Ready(void* user,uint16_t kind)
{
    auto& a=*static_cast<Adapter*>(user);
    std::vector<uint16_t> actual;if(!FusionCampaign342SpawnKinds(a.plan,kind,actual)||actual.empty())return false;
    return std::all_of(actual.begin(),actual.end(),[&](uint16_t k){return std::find(a.prepared.begin(),a.prepared.end(),k)!=a.prepared.end();})||
        Reject(a,"Source scheduler actual row variant is absent from its prepared dependency closure.");
}
bool Health(void* user,float& output)
{
    auto& a=*static_cast<Adapter*>(user);std::vector<FusionAdventureScheduler273Health> actors;
    Zombie* z=nullptr;
    // Source zombieArray keeps dying/non-destroyed records. Native mDead is
    // not the DataArray destruction boundary and must not filter the cache.
    while(a.board->mZombies.IterateNext(z))if(!z->mMindControlled)
    {
        const auto* source=GetNativeSourceZombieData(z);
        if(!source)return Reject(a,"Untyped enemy leaked into source Adventure health cache.");
        actors.push_back({source->health,z->mHelmHealth,z->mShieldHealth,false});
    }
    return TrySumFusionAdventureHealth273(actors,output);
}
bool CanSpawn(void* user,std::span<const uint16_t> kinds)
{
    auto& a=*static_cast<Adapter*>(user);auto* b=a.board;
    if(NativeSourceHammer19_41World(b))return PreflightNativeSourceHammer19Wave41(b);
    if(!Current(b)||b->mApp->NetIsClient()||b->mPaused||b->mApp->mGameScene!=SCENE_PLAYING)
        return Reject(a,"Source scheduler cannot spawn outside its active host Board.");
    if(FusionCampaign342Rows(a.plan)==5)return CanAllocateNativeSourceZombieBatch280(b,kinds,a.error);
    FusionSourceDeathBudget319 peak;
    for(auto kind:kinds)
    {
        std::vector<uint16_t> variants;
        if(!FusionCampaign342SpawnKinds(a.plan,kind,variants))return Reject(a,"Invalid source row variants before row RNG.");
        FusionSourceDeathBudget319 maximum;
        for(auto variant:variants)
        {
            FusionSourceDeathBudget319 own;const uint16_t one[]={variant};
            if(!GetNativeSourceZombieBirthBudget319(b,one,own,a.error))return false;
#define MAXIMUM(field) maximum.field=(std::max)(maximum.field,own.field)
            MAXIMUM(zombies);MAXIMUM(projectiles);MAXIMUM(reanimations);MAXIMUM(attachments);
            MAXIMUM(coins);MAXIMUM(droppedCards);MAXIMUM(particleSystems);MAXIMUM(emitters);
#undef MAXIMUM
        }
        if(!AddFusionSourceDeathBudget319(peak,maximum,peak))return Reject(a,"Source whole-wave row-variant peak overflow.");
    }
    return CanAllocateNativeSourceBudget319(b,peak,a.error);
}
bool Spawn(void* user,int wave,std::span<const FusionAdventureScheduler273Spawn> batch,float& output)
{
    auto& a=*static_cast<Adapter*>(user);auto* b=a.board;
    if(NativeSourceHammer19_41World(b)){output=0;return SpawnNativeSourceHammer19Wave41(b,wave);}
    // Source SetZombie sentinel9.9 => last cell's source X +2.6. Existing Board
    // cell spacing projects the recovered source1.35 world-unit column step.
    const float sourceRootX=float(b->GetCellCenterX(b->GetColumnCount()-1,0))+
        2.6f*(float(b->GetCellPitchX())/1.35f);
    if(!std::isfinite(sourceRootX))return Reject(a,"Source scheduler spawn projection is invalid.");
    std::vector<uint8_t> ice(size_t(FusionCampaign342Rows(a.plan)));
    // Native projection of source iceRoadX==35 (no road), not a new ice clock.
    for(size_t row=0;row<ice.size();++row)ice[row]=b->mIceTimer[row]>0?1:0;
    std::vector<FusionAdventureScheduler273Spawn> projected;projected.reserve(batch.size());
    for(const auto& spawn:batch)
    {
        FusionAdventureScheduler273Spawn actual;
        if(!ResolveFusionCampaign342Spawn(a.plan,spawn.kind,spawn.row,ice,a.random,actual))
            return Reject(a,"Source row/canonical-kind projection failed before birth.");
        projected.push_back(actual);
    }
    const auto*scene=a.plan.campaign41;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;auto*app=b->mApp;
    if(scene&&(scene->scene==18||scene->scene==20)&&(wave%10==0||wave==a.plan.maximumWaves)){
        if(!StartNativeSourceBigSnow41(b))return Reject(a,"Source huge-wave BigSnow receiver unavailable.");
        if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
    }
    std::vector<FusionAdventureScheduler273Health> health;health.reserve(projected.size());
    for(const auto& spawn:projected)
    {
        auto* z=SpawnNativeSourceZombie(b,spawn.kind,spawn.row,wave);
        const auto* source=GetNativeSourceZombieData(z);float rootX=0,rootY=0;
        if(!z||!source||source->kind!=spawn.kind||!z->mNetId||!source->instanceToken||
            !GetNativeSourceZombie269NodePoint(z,"",rootX,rootY))
            return Reject(a,"Source scheduler actual native source actor/root initialization failed; batch must not retry.");
        // Birth-only translation of the actual posed source ROOT. A shadow
        // anchor has a nonzero source offset and must not be mistaken for root.
        z->mPosX+=sourceRootX-rootX;z->mX=int(z->mPosX);
        if(spawn.kind==45&&a.plan.campaign41&&a.plan.campaign41->key==FusionCampaign41Key{10,55}&&!ConfigureNativeCampaignBungee55_41(z))return Reject(a,"Actual Source55 bungee delivery initializer unavailable.");
        NativeSourceNaturalGoldLeader41(z,wave);
        b->RustleBushForZombie(z);
        health.push_back({source->health,z->mHelmHealth,z->mShieldHealth,false});
    }
    if(!TrySumFusionAdventureBirthHealth273(health,output))return Reject(a,"Source scheduler actual birth health is invalid.");
    if(!NativeSourceGraveItemWave41(b,wave,wave==a.plan.maximumWaves))return Reject(a,"Source final-wave Grave summon unavailable.");
    if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
    LawnNet::NetTrace("Fusion source Adventure273 wave=%d count=%zu birthHP=%.9g rootX=%.9g sourceRows=%u nativeSlotAdaptation=0",
        wave,batch.size(),output,sourceRootX,FusionCampaign342Rows(a.plan));
    return true;
}
}
bool NativeSourceAdventureLevelReady41(int level,uint32_t cycle,std::string* error)
{
    if(error)error->clear();
    if(!NativeSourceAdventureLevelReady280(level,cycle,error))return false;
    FusionCampaign342Plan plan;FusionCampaign41WaveInput input;std::vector<uint16_t> dependencies;
    return BuildFusionCampaign342Plan(level,cycle,plan,error)&&Input41(plan,int(cycle),2,1,input,error)&&
        Dependencies41(plan,input,dependencies,error,true);
}
bool NativeSourceCampaignLevelReady41(FusionCampaign41Key key,uint32_t cycle,std::string*error,int coop)
{
 if(key.mode==0)return NativeSourceAdventureLevelReady41(key.level,cycle,error);
 const auto*d=FindFusionCampaign41(key);
 // Source19 Hammer/graves,22 cards,43 SeedRain and45 Indestructible have genuine native controllers;43 still requires its complete source plant pool.
 // The other Night/Pool strategies use the genuine shared conveyor, column,
 // root-scale, source terrain and ordered ordinary placement receivers.
 if(!d||!((key.mode==8&&key.level>=1&&key.level<=18)||(key.mode==10&&key.level>=1&&key.level<=72))){if(error)*error="Source campaign strategy batch is not admitted.";return false;}
 if(key==FusionCampaign41Key{10,43}&&!SourceSeedRain43PoolAdmitted41()){if(error)*error="Actual Source43 complete unfiltered seed pool has unavailable native bodies.";return false;}
 if(key.mode==8&&key.level>=10&&(GetNativeSeedForPlant(4000)==SEED_NONE||(key.level!=10&&GetNativeSeedForPlant(4001)==SEED_NONE))){if(error)*error="Actual NightSnow4000/4001 helper factory unavailable.";return false;}
 FusionCampaign342Plan plan;FusionCampaign41WaveInput input;std::vector<uint16_t>deps;
 if(!BuildFusionCampaign41SpawnPlan(key,cycle,plan,error,coop)||!Input41(plan,int(cycle),2,coop,input,error)||
    !Dependencies41(plan,input,deps,error,true))return false;
 if(key==FusionCampaign41Key{10,19})for(auto kind:sourceHammer19Cards41)if(!FusionUsesSource41Plant(kind)||GetNativeSeedForPlant(kind)==SEED_NONE){if(error)*error="Actual Source19 fixed card body unavailable.";return false;}
 if(key==FusionCampaign41Key{10,22})for(auto kind:sourcePlantCards22_41)if(!FusionUsesSource41Plant(kind)||GetNativeSeedForPlant(kind)==SEED_NONE){if(error)*error="Source22 ordinary card body unavailable.";return false;}
 for(auto kind:d->conveyor)if(!FusionUsesSource41Plant(kind)||GetNativeSeedForPlant(kind)==SEED_NONE){if(error)*error="Source strategy conveyor factory is not admitted.";return false;}
 if(error)error->clear();return true;
}
Result InitializeNativeAdventureScheduler273(Board* board,FusionAdventureScheduler273State& state,
    int level,int cycle,int difficulty,const FusionAdventureScheduler273Random& random,std::string* error,int coopDifficulty,uint8_t sourceMode41)
{
    if(error)error->clear();
    if(!board||!board->mApp||board->mApp->NetIsClient())return Result::NotHost;
    Adapter adapter{board,error};adapter.random=random;
    const FusionCampaign41Key key{sourceMode41,uint16_t(level)};
    if(!Current(board)||!NativeSourceCampaignLevelReady41(key,uint32_t(cycle),error,coopDifficulty))
    {Reject(adapter,"Source scheduler requires the shared admitted source scene/controller policy.");return Result::NotReady;}
    if(!BuildFusionCampaign41SpawnPlan(key,uint32_t(cycle),adapter.plan,error,coopDifficulty)){Reject(adapter,"Source scheduler descriptor is unavailable.");return Result::NotReady;}
    const auto* context=GetNativeContext(board);
    if(!context||!context->sourceCampaign41Enabled||context->sourceCampaign41Key!=key||
       !NativeSourceDamage41WorldSupported(board))
    {Reject(adapter,"Source4.1 campaign requires its canonical ordinary host world.");return Result::NotReady;}
    FusionCampaign41WaveInput input;
    if(!Input41(adapter.plan,cycle,difficulty,coopDifficulty,input,error)||
       !Dependencies41(adapter.plan,input,adapter.prepared,error)||
       !EnsureNativeSourceZombieClosure280(board,adapter.prepared,error))return Result::NotReady;
    FusionCampaign41WavePlan plan;std::string why;
    const auto planned=BuildFusionCampaign41Waves(input,random,&adapter,Ready,plan,why);
    if(planned!=FusionCampaign41WaveResult::Okay)
    {if(error)*error=why;return planned==FusionCampaign41WaveResult::RandomFailed?Result::RandomFailed:Result::NotReady;}
    return InitializeFusionCampaign41Scheduler(state,true,input.key,cycle,difficulty,coopDifficulty,
        input.settings,plan.waves,&adapter,Ready);
}
Result UpdateNativeAdventureScheduler273(Board* board,FusionAdventureScheduler273State& state,
    const FusionAdventureScheduler273Input& input,const FusionAdventureScheduler273Random& random,
    FusionAdventureScheduler273Events& events,std::string* error)
{
    events={};if(error)error->clear();
    if(!board||!board->mApp||board->mApp->NetIsClient())return Result::NotHost;
    Adapter adapter{board,error};adapter.random=random;
    const FusionCampaign41Key key{state.sourceMode41,uint16_t(state.level)};
    if(!Current(board)||!NativeSourceCampaignLevelReady41(key,uint32_t(state.cycle),error,state.coopDifficulty))
    {Reject(adapter,"Source scheduler lost its admitted native source Board.");return Result::NotReady;}
    if(!BuildFusionCampaign41SpawnPlan(key,uint32_t(state.cycle),adapter.plan,error,state.coopDifficulty))return Result::NotReady;
    auto effective=input;effective.host=input.host&&!board->mApp->NetIsClient();
    effective.paused=input.paused||board->mPaused||board->mApp->mGameScene!=SCENE_PLAYING;
    FusionAdventureScheduler273Callbacks callbacks;
    callbacks.user=&adapter;callbacks.random=random;callbacks.health=Health;
    callbacks.canSpawn=CanSpawn;callbacks.spawn=Spawn;
    const auto result=UpdateFusionAdventureScheduler273(state,effective,callbacks,events);
    if(result==Result::Okay&&NativeSourceHammer19_41World(board)&&events.shortenedWave>0&&events.shortenedWave%5==0&&!SupplyNativeSourceGraveItem41(board))return Result::SpawnFailed;
    return result;
}
}
