#include "FusionNativeAdventureScheduler273.h"
#include "FusionNativeAdventure273.h"
#include "FusionNative.h"
#include "FusionNativeZombies.h"
#include "FusionNativeZombiePreflight280.h"
#include "FusionSourceZombieClosure280.h"
#include "FusionCampaign272Rules.h"
#include "FusionCampaign342Rules.h"
#include "FusionCampaign41WavePlanner.h"
#include "FusionCampaign41Adapter.h"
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
bool Ready(void* user,uint16_t kind)
{
    auto& a=*static_cast<Adapter*>(user);
    return std::find(a.prepared.begin(),a.prepared.end(),kind)!=a.prepared.end()||
        Reject(a,"Source scheduler kind is absent from its prepared descriptor dependency closure.");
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
    if(!Current(b)||b->mApp->NetIsClient()||b->mPaused||b->mApp->mGameScene!=SCENE_PLAYING)
        return Reject(a,"Source scheduler cannot spawn outside its active host Board.");
    if(a.plan.source->rows==5)return CanAllocateNativeSourceZombieBatch280(b,kinds,a.error);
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
    // Source SetZombie sentinel9.9 => last cell's source X +2.6. Existing Board
    // cell spacing projects the recovered source1.35 world-unit column step.
    const float sourceRootX=float(b->GetCellCenterX(b->GetColumnCount()-1,0))+
        2.6f*(float(b->GetCellPitchX())/1.35f);
    if(!std::isfinite(sourceRootX))return Reject(a,"Source scheduler spawn projection is invalid.");
    std::vector<uint8_t> ice(size_t(a.plan.source->rows));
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
        b->RustleBushForZombie(z);
        health.push_back({source->health,z->mHelmHealth,z->mShieldHealth,false});
    }
    if(!TrySumFusionAdventureBirthHealth273(health,output))return Reject(a,"Source scheduler actual birth health is invalid.");
    LawnNet::NetTrace("Fusion source Adventure273 wave=%d count=%zu birthHP=%.9g rootX=%.9g sourceRows=%u nativeSlotAdaptation=0",
        wave,batch.size(),output,sourceRootX,a.plan.source->rows);
    return true;
}
}
Result InitializeNativeAdventureScheduler273(Board* board,FusionAdventureScheduler273State& state,
    int level,int cycle,int difficulty,const FusionAdventureScheduler273Random& random,std::string* error,int coopDifficulty)
{
    if(error)error->clear();
    if(!board||!board->mApp||board->mApp->NetIsClient())return Result::NotHost;
    Adapter adapter{board,error};adapter.random=random;
    if(!Current(board)||!NativeSourceAdventureLevelReady273(level,uint32_t(cycle)))
    {Reject(adapter,"Source scheduler requires the shared admitted source scene/controller policy.");return Result::NotReady;}
    const auto* config=FindFusionSourceAdventure272(level);
    if(!config||!BuildFusionCampaign342Plan(level,uint32_t(cycle),adapter.plan,error,coopDifficulty)){Reject(adapter,"Source scheduler descriptor is unavailable.");return Result::NotReady;}
    const auto* context=GetNativeContext(board);
    if(!context||!context->sourceCampaign41Enabled||context->sourceCampaign41Key!=FusionCampaign41Key{0,uint16_t(level)}||
       !NativeSourceDamage41WorldSupported(board))
    {Reject(adapter,"Source4.1 campaign requires its canonical ordinary host world.");return Result::NotReady;}
    const auto* descriptor=FindFusionCampaign41(context->sourceCampaign41Key);
    if(!descriptor||descriptor->registeredLevelData||!descriptor->setup.empty()||descriptor->scene!=config->scene||
       descriptor->rows!=config->rows||descriptor->columns!=config->columns||descriptor->firstCycleWaves!=config->firstCycleWaves)
    {Reject(adapter,"Source4.1 mode0 descriptor differs from its native scene/session projection.");return Result::NotReady;}
    auto roots=adapter.plan.possibleKinds; // Full row variants before any host RNG.
    // InitZombie877650 inserts the actual Flag1 on every huge wave.
    if(descriptor->firstCycleWaves>=10&&descriptor->scene!=40&&
       std::find(roots.begin(),roots.end(),uint16_t(1))==roots.end())roots.push_back(1);
    if(!BuildFusionSourceZombieClosure280(roots,adapter.prepared,error)||
        !EnsureNativeSourceZombieClosure280(board,adapter.prepared,error))return Result::NotReady;
    FusionCampaign41WaveInput input;
    input.key=descriptor->key;input.cycle=cycle;input.sourceDifficulty=difficulty;input.coopDifficulty=coopDifficulty;
    // The canonical mode0 boot binds the default world profile. Source isSingle
    // is a BoardTag and must never be inferred from the number of co-op peers.
    input.settings.sun=config->initialSun;input.settings.money=config->initialMoney;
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
    if(!Current(board)||!NativeSourceAdventureLevelReady273(state.level,uint32_t(state.cycle)))
    {Reject(adapter,"Source scheduler lost its admitted native source Board.");return Result::NotReady;}
    if(!BuildFusionCampaign342Plan(state.level,uint32_t(state.cycle),adapter.plan,error,state.coopDifficulty))return Result::NotReady;
    auto effective=input;effective.host=input.host&&!board->mApp->NetIsClient();
    effective.paused=input.paused||board->mPaused||board->mApp->mGameScene!=SCENE_PLAYING;
    FusionAdventureScheduler273Callbacks callbacks;
    callbacks.user=&adapter;callbacks.random=random;callbacks.health=Health;
    callbacks.canSpawn=CanSpawn;callbacks.spawn=Spawn;
    return UpdateFusionAdventureScheduler273(state,effective,callbacks,events);
}
}
