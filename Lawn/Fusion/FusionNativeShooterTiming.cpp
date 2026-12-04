#include "FusionNativeAttributeClock41.h"
#include <limits>
#include "FusionSourcePeaPult41Rules.h"
#include "FusionSourceMelonScaredy1500_41Rules.h"
#include "FusionSourceUltimateMelon914_41Rules.h"
#include "FusionNativeSpruce41.h"
#include "FusionSourceShooter33Rules.h"
#include "FusionSourceShooterGraphLeaf41Rules.h"
#include "FusionSourceShooterGrowth3_41Rules.h"
#include "FusionNativePotTrajectory41.h"
#include "FusionNativeDefender.h"
#include "FusionSourcePlantShootEvent41Rules.h"
#include "FusionNativeDroppedCards269.h"
#include "FusionPlantTags41.h"
#include <bit>
#include "FusionNativeVisual.h"
#include "FusionNativeBasePlants.h"
#include "FusionNativeRoof350.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionNativeZombies.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeTravelBuff369.h"
#include "FusionNativeBase41Bridge.h"
#include "../Zombie.h"
#include "../Projectile.h"
#include "../Net/NetPresentation.h"
#include "../Net/NetCommon.h"
#include "FusionNativePlantDamage.h"
#include <cmath>
#include <algorithm>
#include "FusionBatchActionRules.h"
#include <map>
#include <string_view>
#include "../Board.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativePlantDisable363.h"
#include "FusionSourceThrower41Rules.h"
#include "FusionNative.h"
#include "FusionNativeCampaignRewards41.h"
#include "FusionNativeAction267.h"
#include "FusionSplitShooterRules.h"
#include "FusionLobberRules.h"
#include "FusionNativeLobber.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativeRecipientShooters.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativeLastPlants269.h"
#include "FusionNativeWorldRemainder269.h"
#include "FusionNativeStar269.h"
#include "FusionNativeDoom269.h"
#include "FusionNativeHypno269.h"
#include "FusionNativeSolar269.h"
#include "FusionNativeSummonPlants269.h"
#include "FusionNativeMorePlants269.h"
#include "FusionNativeMorePlants269Backend.h"
#include "FusionNativeCompanions269.h"
#include "FusionNativeWorldActors269.h"
#include "FusionNativeRemainingPlants269.h"
#include "../Plant.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/TodCommon.h"

namespace LawnFusion
{
namespace
{
NativePlantData* HostData(Plant* plant, const FusionShooterTimingProfile& profile)
{
    if (!plant || !plant->mApp || !plant->mBoard || plant->mDead || plant->mNetGhost ||
        plant->mApp->NetIsClient() || GetNativeSeedForPlant(profile.kind) == SEED_NONE ||
        !FindFusionShooterTimingProfile(profile.kind) || !FusionShooterTimingProfileValid(profile)) return nullptr;
    auto* data = GetNativePlantData(plant);
    return data && data->kind == profile.kind ? data : nullptr;
}
}

namespace
{
bool Attack41Current(const Plant* p,bool writing)
{
    if(!p||!p->mApp||p->mApp->mBoard!=p->mBoard||!p->mBoard||p->mDead||!p->mIsOnBoard||
       !NativeSourcePlantDamage41WorldSupported(p->mBoard))return false;
    if(writing&&(p->mNetGhost||p->mApp->NetIsClient()||p->mBoard->mPaused))return false;
    const auto* d=GetNativePlantData(p);
    if(!d||!FusionUsesSource41Plant(d->kind)||!d->sourceDamage41.ready||!d->sourceTagsReady41||
       !NativePlantSourceTags41Valid(*d)||!NativePlantSourceDamage41Valid(*d))return false;
    const auto uid=p->mBoard->mPlants.DataArrayGetID(const_cast<Plant*>(p));
    return uid&&p->mBoard->mPlants.DataArrayTryToGet(uid)==p&&GetNativeContextLifetimeSerial41(p->mBoard)!=0;
}
struct Attack41Key
{
    LawnApp* app;Board* board;uint64_t serial;uint32_t uid,token,epoch;uint16_t kind;
    explicit Attack41Key(Plant* p):app(p->mApp),board(p->mBoard),serial(GetNativeContextLifetimeSerial41(board)),
        uid(board->mPlants.DataArrayGetID(p)),token(GetNativePlantData(p)->instanceToken),epoch(GetNativeContext(board)->epoch),kind(GetNativePlantData(p)->kind){}
    NativePlantData* Resolve()const
    {
        if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||!GetNativeContext(board)||GetNativeContext(board)->epoch!=epoch)return nullptr;
        auto* p=board->mPlants.DataArrayTryToGet(uid);if(!p||!Attack41Current(p,true))return nullptr;
        auto* d=GetNativePlantData(p);return d&&d->kind==kind&&d->instanceToken==token?d:nullptr;
    }
};
}
#include "FusionSourcePlantDamageAlias41.inc"
bool InitializeNativeSourceAttack41(Plant* p,SourcePlantAttack41Policy policy,float actualInitialCountdown)
{
    if(!Attack41Current(p,true))return false;auto* d=GetNativePlantData(p);
    if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Unbound||
       (policy==SourcePlantAttack41Policy::GatlingDoom930?(d->kind!=930&&d->kind!=972):
        policy==SourcePlantAttack41Policy::PeaScaredy1425?d->kind!=1425:
        policy==SourcePlantAttack41Policy::PlainPlant?(d->kind!=973&&d->kind!=1487&&d->kind!=34&&d->kind!=941&&d->kind!=1066&&d->kind!=1372&&d->kind!=1417&&d->kind!=1237&&d->kind!=1458&&d->kind!=915&&d->kind!=1007&&d->kind!=975):
        policy==SourcePlantAttack41Policy::Thrower?!FindSourceThrower41(d->kind):
        policy==SourcePlantAttack41Policy::Shooter?d->kind!=300&&d->kind!=311&&d->kind!=909&&d->kind!=998&&!SourceThreePeaterLeaf41Kind(d->kind)&&d->kind!=1409&&!SourceSolarLunar41Kind(d->kind)&&!SourceCabbageCannon41Kind(d->kind)&&d->kind!=1047&&d->kind!=943&&d->kind!=940&&!SourceUltimateMelon914Kind41(d->kind)&&!SourcePeaPult41Kind(d->kind)&&d->kind!=1500&&!SourceCactus4Kind41(d->kind)&&d->kind!=1170&&d->kind!=243&&!SourceShooterTail5Kind41(d->kind)&&d->kind!=312&&d->kind!=979&&!SourceLanternPea41Kind(d->kind)&&!FindSourceDirectShooterTail8Profile41(d->kind)&&!FindSourceSniperLeaves41Profile(d->kind)&&!FindSourceSeaMelee5_41Profile(d->kind)&&!FindSourceShooter33Profile41(d->kind)&&!FindSourceShooterGraphLeaf41Profile(d->kind)&&!FindSourceShooterGrowth3_41Profile(d->kind):
        policy!=SourcePlantAttack41Policy::DamageOnly||d->kind==930||d->kind==1425))return false;
    const auto* def=FusionFindPlant(d->kind);if(!def||!def->hasStats)return false;
    SourcePlantAttack41State next;
    const bool mutableTiming=policy!=SourcePlantAttack41Policy::DamageOnly;
    if(!TryInitializeSourcePlantAttack41(policy,def->damage,mutableTiming?def->attackIntervalSeconds:0,actualInitialCountdown,next))return false;
    Attack41Key key(p);auto* current=key.Resolve();if(!current)return false;
    auto candidate=*current;candidate.sourceAttack41=next;if(!NativePlantSourceAttack41Valid(candidate))return false;
    current->sourceAttack41=std::move(next);return true;
}
bool QueryNativeSourceAttack41(const Plant* p,SourceAttack41View& out)
{
    if(!Attack41Current(p,false))return false;const auto* d=GetNativePlantData(p);
    if(!NativePlantSourceAttack41Valid(*d)||d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound)return false;
    const auto& s=d->sourceAttack41;
    out={s.damage,s.interval,s.speedAdder,s.attributeSpeed,s.countdown,s.shootSpeedWritten,s.shootSpeed};
    if(d->kind==1497){out.speedAdder+=d->sourceShooterGroup41.selfSpeed;out.attributeSpeed+=d->sourceShooterGroup41.selfSpeed;}
    if(d->kind==1042&&d->sourceScaredy41.ready)out.interval=d->sourceScaredy41.interval;
    if(d->kind==1448&&d->sourceSniper41.ready){out.interval=d->sourceSniper41.attackInterval;out.countdown=d->sourceSniper41.countdown;}
    return true;
}
bool GetNativeSourceAttackDamage41(const Plant* p,int& damage)
{SourceAttack41View current;if(!QueryNativeSourceAttack41(p,current))return false;damage=current.damage;return true;}
bool SetNativeSourceUltimateIce2Modifier52_41(Plant* p,float value)
{
 if(!Attack41Current(p,true)||GetNativePlantData(p)->kind!=995||!FusionUsesSource41Plant(995))return false;
 auto*d=GetNativePlantData(p);if(!NativePlantSourceAttack41Valid(*d)||d->sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly)return false;
 Attack41Key owner(p);auto next=d->sourceAttack41;if(!TrySetSourceUltimateIce2Modifier52_41(next,value))return false;
 d=owner.Resolve();if(!d)return false;auto candidate=*d;candidate.sourceAttack41=std::move(next);if(!NativePlantSourceAttack41Valid(candidate))return false;
 d->sourceAttack41=std::move(candidate.sourceAttack41);return true;
}
bool SetNativeSourceAttackModifier27_41(Plant* p,float value)
{
    if(!Attack41Current(p,true))return false;auto*d=GetNativePlantData(p);
    if(d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound&&!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
    d=GetNativePlantData(p);if(!NativePlantSourceAttack41Valid(*d))return false;Attack41Key key(p);auto next=d->sourceAttack41;
    return PrepareSourceDictionaryWrite41(key,next)&&TrySetSourcePlantAttackModifier27_41(next,value)&&CommitSourceModifier41(key,std::move(next),true);
}
bool GrowNativeSourceSeaShroom41(Plant* p)
{
    if(!Attack41Current(p,true)||GetNativePlantData(p)->kind!=1431)return false;
    auto*d=GetNativePlantData(p);if(!NativePlantSourceAttack41Valid(*d))return false;
    Attack41Key key(p);auto next=d->sourceAttack41;
    if(!TryGrowSourceSeaShroom54_41(next))return false;
    auto*current=key.Resolve();if(!current)return false;current->sourceAttack41=std::move(next);return true;
}
bool SetNativeSourceAttackDamage41(Plant* p,int value)
{
    if(value<0||!Attack41Current(p,true))return false;auto* d=GetNativePlantData(p);
    if(d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound&&
       !InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
    d=GetNativePlantData(p);if(!NativePlantSourceAttack41Valid(*d))return false;
    Attack41Key key(p);auto next=d->sourceAttack41;
    if(!TryAssignSourcePlantDamage41(next,value))return false;
    auto* current=key.Resolve();if(!current)return false;current->sourceAttack41=std::move(next);return true;
}
namespace {
bool SourceModifierOwner41(Plant* p)
{
    if(!Attack41Current(p,true))return false;auto*d=GetNativePlantData(p);
    if(d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound&&!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
    return NativePlantSourceAttack41Valid(*GetNativePlantData(p));
}
}
bool ModifyNativeSourcePlantDamage41(Plant* p,uint8_t key,float value,bool add,std::optional<float> maximum)
{
    if((key>65||(key>=8&&key<=11)||key==13)||!std::isfinite(value)||(maximum&&!std::isfinite(*maximum))||!SourceModifierOwner41(p))return false;Attack41Key owner(p);auto next=GetNativePlantData(p)->sourceAttack41;
    return PrepareSourceDictionaryWrite41(owner,next)&&TryModifySourcePlantDamage41(next,key,value,add,maximum)&&CommitSourceModifier41(owner,std::move(next),true);
}
bool ModifyTempNativeSourcePlantDamage41(Plant* p,uint8_t key,float value,float seconds,bool stack)
{
    if((key!=0&&key!=15&&key!=20&&key!=55&&key!=56&&key!=58&&key!=61)||!std::isfinite(value)||!std::isfinite(seconds)||
       (stack&&(seconds<0||double(seconds*1000.f)>=2147483648.))||!SourceModifierOwner41(p))return false;Attack41Key owner(p);auto next=GetNativePlantData(p)->sourceAttack41;
    return PrepareSourceDictionaryWrite41(owner,next)&&TryModifyTempSourcePlantDamage41(next,key,value,seconds,stack,p->mBoard->mMainCounter)&&CommitSourceModifier41(owner,std::move(next),true);
}
bool CanSetNativeSourcePortalBalloon102_41(Plant* p)
{
 if(!Attack41Current(p,true))return false;const auto*d=GetNativePlantData(p);auto next=d->sourceAttack41;
 if(next.policy==SourcePlantAttack41Policy::Unbound){
  const auto*def=FusionFindPlant(d->kind);if(!def||!def->hasStats||
   !TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,def->damage,0,0,next))return false;
 }
 if(next.portalBalloonRemaining102==0&&next.baseDamage&&!PrepareSourceDictionaryWrite41(Attack41Key(p),next))return false;
 if(!TrySetSourcePortalBalloon102_41(next))return false;auto candidate=*d;candidate.sourceAttack41=std::move(next);
 return NativePlantSourceAttack41Valid(candidate);
}
bool SetNativeSourcePortalBalloon102_41(Plant* p)
{
 if(!CanSetNativeSourcePortalBalloon102_41(p)||!SourceModifierOwner41(p))return false;
 Attack41Key owner(p);auto next=GetNativePlantData(p)->sourceAttack41;
 const bool write=next.portalBalloonRemaining102==0&&next.baseDamage!=0;
 return (!write||PrepareSourceDictionaryWrite41(owner,next))&&TrySetSourcePortalBalloon102_41(next)&&CommitSourceModifier41(owner,std::move(next),write);
}
bool HasNativeSourcePortalBalloon102_41(const Plant* p)
{const auto*d=GetNativePlantData(p);return d&&d->sourceAttack41.portalBalloonRemaining102>0;}
void UpdateNativeSourcePlantDamageModifiers41(Board* board)
{
    if(!board||!board->mApp||board->mApp->mBoard!=board||board->mApp->NetIsClient()||!IsNativeFusionBoard(board)||board->mPaused||board->mApp->mGameScene!=SCENE_PLAYING)return;
    // The real DataArray contains live Glove originals as well as ordinary
    // on-board plants. No per-controller/Animator eligibility gates a UniTask.
    Plant* p=nullptr;while(board->mPlants.IterateNext(p)){
        if(!Attack41Current(p,true))continue;auto*d=GetNativePlantData(p);
        if((d->sourceAttack41.tempDamage41.empty()&&d->sourceAttack41.portalBalloonRemaining102==0)||!NativePlantSourceAttack41Valid(*d))continue;
        Attack41Key owner(p);auto next=d->sourceAttack41;if(!PrepareSourceDictionaryWrite41(owner,next))continue;
        bool tempWrite=false;const bool portalWrite=next.baseDamage!=0&&next.portalBalloonRemaining102>0&&next.portalBalloonRemaining102<=.01f;
        if(TryStepSourcePortalBalloon102_41(next,.01f)&&TryStepSourceTempPlantDamage41(next,.01f,board->mMainCounter,&tempWrite))
            (void)CommitSourceModifier41(owner,std::move(next),portalWrite||tempWrite);
    }
}
bool SetNativeSourceImitateWheat18_41(Plant* p,int32_t count)
{
    if(!Attack41Current(p,true))return false;auto* d=GetNativePlantData(p);
    if(d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound&&
       !InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
    d=GetNativePlantData(p);if(!NativePlantSourceAttack41Valid(*d))return false;
    Attack41Key key(p);auto next=d->sourceAttack41;
    return PrepareSourceDictionaryWrite41(key,next)&&TrySetSourceImitateWheat18_41(next,count)&&CommitSourceModifier41(key,std::move(next),true);
}
bool PrepareNativeSource930Shot41(Plant* p,SourceAttackEmission41& out)
{
    if(!Attack41Current(p,true)||(GetNativePlantData(p)->kind!=930&&GetNativePlantData(p)->kind!=972))return false;
    auto* d=GetNativePlantData(p);if(!NativePlantSourceAttack41Valid(*d))return false;
    Attack41Key key(p);auto state=d->sourceAttack41;auto count=d->batchShotCount;SourceAttackEmission41 shot;
    if(!TrySource930Shot41(state,count,shot))return false;
    auto* current=key.Resolve();if(!current)return false;
    current->sourceAttack41=std::move(state);current->batchShotCount=count;out=shot;return true;
}
bool PrepareNativeSource1425Shot41(Plant* p,SourceAttackEmission41& out)
{
    if(!Attack41Current(p,true)||GetNativePlantData(p)->kind!=1425)return false;
    auto* d=GetNativePlantData(p);if(!NativePlantSourceAttack41Valid(*d))return false;
    Attack41Key key(p);auto state=d->sourceAttack41;SourceAttackEmission41 shot;
    if(!TrySource1425Shot41(state,shot))return false;auto* current=key.Resolve();if(!current)return false;
    current->sourceAttack41=std::move(state);out=shot;return true;
}
bool ApplyNativeSource1425Scared41(Plant* p)
{
    if(!Attack41Current(p,true)||GetNativePlantData(p)->kind!=1425)return false;
    auto* d=GetNativePlantData(p);if(!NativePlantSourceAttack41Valid(*d))return false;
    Attack41Key key(p);auto state=d->sourceAttack41;
    if(!TrySource1425Scared41(state))return false;auto* current=key.Resolve();if(!current)return false;
    current->sourceAttack41=std::move(state);return true;
}
bool AddNativeSourcePotSpeedLease41(Plant*p,float value)
{
 if(!Attack41Current(p,true))return false;auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound&&
    !InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
 d=GetNativePlantData(p);if(!NativePlantSourceAttack41Valid(*d))return false;Attack41Key key(p);auto next=d->sourceAttack41;
 if(!TryAddSourcePotSpeedLease41(next,value,p->mBoard->mMainCounter))return false;
 d=key.Resolve();if(!d)return false;d->sourceAttack41=std::move(next);return true;
}
bool AddNativeSourceJalaCornLease41(Plant* p,float sourceSeconds)
{
    if(!Attack41Current(p,true))return false;
    auto* d=GetNativePlantData(p);uint32_t tags=0;
    if(!NativePlantSourceAttack41Valid(*d)||!TryGetNativeSourcePlantTags41(p,tags)||(tags&(1u<<18))==0)return false;
    Attack41Key key(p);auto state=d->sourceAttack41;
    return PrepareSourceDictionaryWrite41(key,state)&&TryAddSourceJalaCornLease41(state,sourceSeconds)&&CommitSourceModifier41(key,std::move(state),true);
}
bool AddNativeSourceSunRepairLease31_41(Plant* p)
{
    if(!Attack41Current(p,true))return false;auto* d=GetNativePlantData(p);
    if(d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound&&
       !InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
    d=GetNativePlantData(p);if(!NativePlantSourceAttack41Valid(*d))return false;
    Attack41Key key(p);auto state=d->sourceAttack41;
    return PrepareSourceDictionaryWrite41(key,state)&&TryAddSourceSunRepairLease31_41(state)&&CommitSourceModifier41(key,std::move(state),true);
}
bool StepNativeSourceAttack41(Plant* p,float sourceDelta,float resolvedWorkSpeed,bool advanceCountdown)
{
    if(!Attack41Current(p,true))return false;
    auto* d=GetNativePlantData(p);if(!NativePlantSourceAttack41Valid(*d))return false;
    Attack41Key key(p);auto state=d->sourceAttack41;
    if(!PrepareSourceDictionaryWrite41(key,state))return false;bool write=false;
    return TryStepSourcePlantAttack41(state,sourceDelta,resolvedWorkSpeed,advanceCountdown,&write)&&CommitSourceModifier41(key,std::move(state),write);
}


namespace
{
bool Timeline41Bindings(Plant* p,const SourceAttackTimelineCallbacks41& ops)
{
    if(!Attack41Current(p,true)||!ops.bindingsReady||!ops.shootable||!ops.queryTalent43||!ops.queryTravel2004||!ops.onPlantShootEvent5||!ops.emitShoot1)return false;
    const auto* d=GetNativePlantData(p);
    if(!NativePlantSourceAttack41Valid(*d)||!std::isfinite(d->animationSpeed)||d->animationSpeed<=0||
       (d->kind!=930&&d->kind!=972&&d->kind!=1425)||((d->kind==930||d->kind==972)&&!ops.scared930))return false;
    Attack41Key key(p);
    // A callback labelled preflight is still re-resolved before any access.
    return ops.bindingsReady(p)&&key.Resolve()!=nullptr;
}
}

bool ParentAnimShoot41(Plant* p,const SourceAttackTimelineCallbacks41& ops)
{
    if(!Attack41Current(p,true))return false;Attack41Key key(p);auto* d=key.Resolve();if(!d)return false;
    auto next=d->sourceAttack41.parent;bool talent=false,travel=false;
    // Exact930/1425 lineage is non-Thrower. Query source globals only where the
    // actual body does, preserving CheckTalent's short circuit before Travel.
    if(SourceShooterParent41NeedsTalentQuery(next,false))
    {
        if(!ops.queryTalent43(p,talent))return false;d=key.Resolve();if(!d)return true;
        if(!talent){if(!ops.queryTravel2004(p,travel))return false;d=key.Resolve();if(!d)return true;}
    }
    SourceShooterParent41Plan plan;
    if(!TrySourceShooterParent41(next,false,talent,travel,true,plan))return false;
    d=key.Resolve();if(!d)return true;d->sourceAttack41.parent=next;
    if(plan.event5)ops.onPlantShootEvent5(p);
    (void)key.Resolve();return true;
}
bool EmitMutableShoot1_41(Plant* p,const SourceAttackTimelineCallbacks41& ops)
{
    if(!Attack41Current(p,true))return false;Attack41Key key(p);auto* d=key.Resolve();if(!d)return false;
    SourceAttackEmission41 emission;
    if(!((d->kind==930||d->kind==972)?PrepareNativeSource930Shot41(p,emission):PrepareNativeSource1425Shot41(p,emission)))return false;
    d=key.Resolve();if(!d)return true;ops.emitShoot1(p,emission);(void)key.Resolve();return true;
}

bool InitializeNativeSourceAttackTimeline41(Plant* p,const SourceAttackTimelineCallbacks41& ops)
{
    if(!Timeline41Bindings(p,ops))return false;Attack41Key key(p);
    auto next=GetNativePlantData(p)->sourceAttack41;
    if(!TryInitializeSourceAttackTimeline41(next))return false;
    auto* current=key.Resolve();if(!current)return false;current->sourceAttack41=std::move(next);return true;
}
namespace
{
struct ClientAttackEntry41
{
    uint32_t token=0;uint16_t kind=0,netId=0;
    SourcePlantAttack41State state;bool waiting=false;
};
struct ClientAttackPresentation41
{
    Board* board=nullptr;LawnApp* app=nullptr;uint64_t lifetime=0;uint32_t epoch=0;
    std::map<uint32_t,ClientAttackEntry41> plants;
};
ClientAttackPresentation41* ClientPresentation41(const Board* b)
{
    static ClientAttackPresentation41 cache;
    if(!b||!b->mApp||b->mApp->mBoard!=b||!b->mApp->NetIsClient())return nullptr;
    const auto* c=GetNativeContext(b);if(!c||!c->lifetimeSerial)return nullptr;
    if(cache.board!=b||cache.app!=b->mApp||cache.lifetime!=c->lifetimeSerial||cache.epoch!=c->epoch)
    {cache={};cache.board=const_cast<Board*>(b);cache.app=b->mApp;cache.lifetime=c->lifetimeSerial;cache.epoch=c->epoch;}
    return &cache;
}
bool CurrentClientEntry41(const Plant* p,const ClientAttackEntry41& e)
{
    if(!p)return false;const auto* d=GetNativePlantData(p);
    return !p->mDead&&p->mIsOnBoard&&p->mNetGhost&&d&&d->kind==e.kind&&d->instanceToken==e.token&&
        p->mNetId==e.netId&&d->sourceAttack41.timeline.ready&&NativePlantSourceAttack41Valid(*d);
}
}
bool AdoptNativeSourceAttackPresentation41(Plant* p)
{
    if(!p||!p->mBoard)return false;auto* cache=ClientPresentation41(p->mBoard);if(!cache)return false;
    const auto uid=p->mBoard->mPlants.DataArrayGetID(p);const auto* d=GetNativePlantData(p);
    if(!uid||p->mBoard->mPlants.DataArrayTryToGet(uid)!=p||!d)return false;
    if(d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound||d->sourceAttack41.policy==SourcePlantAttack41Policy::DamageOnly||
       d->sourceAttack41.policy==SourcePlantAttack41Policy::PlainPlant||d->sourceAttack41.policy==SourcePlantAttack41Policy::Thrower)
    {cache->plants.erase(uid);return true;}
    if(!Attack41Current(p,false)||!p->mNetGhost||!d->sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(*d))return false;
    cache->plants[uid]={d->instanceToken,d->kind,p->mNetId,d->sourceAttack41,false};return true;
}
void TickNativeSourceAttackPresentation41(Board* board)
{
    auto* cache=ClientPresentation41(board);if(!cache)return;
    for(auto it=cache->plants.begin();it!=cache->plants.end();)
    {
        auto* p=board->mPlants.DataArrayTryToGet(it->first);
        if(!CurrentClientEntry41(p,it->second)||!Attack41Current(p,false))
        {it=cache->plants.erase(it);continue;}
        if(!board->mPaused&&!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished&&
           p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE)
        {
            const auto* d=GetNativePlantData(p);
            if(!TryProjectSourceAttackTimeline41(it->second.state,d->animationSpeed,.01f,it->second.waiting))
            {it=cache->plants.erase(it);continue;}
        }
        ++it;
    }
}
bool QueryNativeSourceAttackTimeline41(const Plant* p,SourceAttackTimelinePose41& out)
{
    if(!Attack41Current(p,false))return false;const auto* d=GetNativePlantData(p);
    if(!NativePlantSourceAttack41Valid(*d))return false;
    if(auto* cache=ClientPresentation41(p->mBoard))
    {
        const auto uid=p->mBoard->mPlants.DataArrayGetID(const_cast<Plant*>(p));
        const auto it=cache->plants.find(uid);
        if(it!=cache->plants.end()&&CurrentClientEntry41(p,it->second))
            return TryGetSourceAttackTimelinePose41(it->second.state,d->animationSpeed,out);
    }
    return TryGetSourceAttackTimelinePose41(d->sourceAttack41,d->animationSpeed,out);
}
bool UpdateNativeSourceAttackClock41(Plant* p,float delta,float workSpeed,bool advance,const SourceAttackTimelineCallbacks41& ops)
{
    if(!std::isfinite(delta)||delta<0||delta>1||!Timeline41Bindings(p,ops)||!GetNativePlantData(p)->sourceAttack41.timeline.ready)return false;
    Attack41Key key(p);if(!StepNativeSourceAttack41(p,delta,workSpeed,advance))return false;
    auto* d=key.Resolve();if(!d)return true;
    if(delta==0||!advance||d->sourceAttack41.countdown>=0)return true;
    // Source resets even when Shootable will be false, and does not change phase here.
    d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);
    if(!NativePlantSourceAttack41Valid(*d))return false;
    const bool shoot=ops.shootable(p);d=key.Resolve();if(!d)return true;
    return TrySetSourceAttackTimelineInputs41(d->sourceAttack41,shoot,d->sourceAttack41.timeline.nearZombie);
}
bool SetNativeSourceAttackNear41(Plant* p,bool nearZombie,const SourceAttackTimelineCallbacks41& ops)
{
    if(!Timeline41Bindings(p,ops)||!GetNativePlantData(p)->sourceAttack41.timeline.ready)return false;
    Attack41Key key(p);auto* d=key.Resolve();if(!d)return false;
    if(!TrySetSourceAttackTimelineInputs41(d->sourceAttack41,false,nearZombie))return false;
    if(!nearZombie)return true;
    if(d->kind==1425)return ApplyNativeSource1425Scared41(p);
    ops.scared930(p); // Real source operation; never a fabricated no-op.
    (void)key.Resolve();return true;
}
bool AdvanceNativeSourceAttackTimeline41(Plant* p,float delta,const SourceAttackTimelineCallbacks41& ops)
{
    if(!std::isfinite(delta)||delta<0||delta>1||!Timeline41Bindings(p,ops)||!GetNativePlantData(p)->sourceAttack41.timeline.ready)return false;
    if(delta==0)return true;Attack41Key key(p);float remaining=delta;
    // Ordinary states make <=16 boundaries per <=1s; explicit guard also bounds
    // malformed/extreme input. It reports failure, never drops/approves time.
    for(unsigned boundaries=0;remaining>0&&boundaries<256;++boundaries)
    {
        auto* d=key.Resolve();if(!d)return true;auto next=d->sourceAttack41;
        float advanced=0;bool animShoot=false;
        if(!TryStepSourceAttackTimeline41(next,d->animationSpeed,remaining,advanced,animShoot)||advanced<0||advanced>remaining)return false;
        d=key.Resolve();if(!d)return true;d->sourceAttack41=std::move(next);
        remaining=remaining-advanced; // Commit exact event phase before source-node query.
        if(animShoot)
        {
            if(!ParentAnimShoot41(p,ops))return false;d=key.Resolve();if(!d)return true;
            if(!EmitMutableShoot1_41(p,ops))return false;if(!key.Resolve())return true;
        }
        if(advanced==0&&!animShoot)return false;
    }
    return remaining==0;
}


bool AdvanceNativeSourceShooterFixed41(Plant* p,float dt,bool active,const SourceAttackTimelineCallbacks41& ops)
{
    if(!Timeline41Bindings(p,ops)||!GetNativePlantData(p)->sourceAttack41.timeline.ready)return false;
    Attack41Key key(p);auto* d=key.Resolve();if(!d)return false;auto next=d->sourceAttack41.parent;bool directShot=false;
    if(!TryBeginSourceShooterFixed41(next,dt,active,directShot))return false;
    d=key.Resolve();if(!d)return true;d->sourceAttack41.parent=next;
    if(directShot)
    {
        if(!ParentAnimShoot41(p,ops))return false;d=key.Resolve();if(!d)return true;
        if(!EmitMutableShoot1_41(p,ops))return false;d=key.Resolve();if(!d)return true;
    }
    // Event5/Shoot1 may change dreamTime or retire/replace the actor.
    next=d->sourceAttack41.parent;if(!TryFinishSourceShooterFixed41(next,dt,active))return false;
    d=key.Resolve();if(!d)return true;d->sourceAttack41.parent=next;return true;
}

bool InitializeNativeShooterTiming(Plant* plant, const FusionShooterTimingProfile& profile, bool wake)
{
    auto* data = HostData(plant, profile);
    if (!data) return false; // Classic/unknown/unsupported consumes no RNG.
    plant->mLaunchRate = static_cast<int>(profile.attackIntervalSeconds * 100.0f);
    data->animationSpeed = RandRangeFloat(.9f, 1.1f);
    if (wake)
    {
        plant->SetSleeping(false);
        plant->mWakeUpCounter = 0;
    }
    if (!TryGetFusionShooterInitialTicks(profile, RandRangeFloat(.2f, .8f), plant->mLaunchCounter)) return false;
    data->productionTicks = data->pendingProductionTicks = 0;
    data->idleSeconds = 0;
    data->shootSeconds = -1;
    return true;
}

bool ResetNativeShooterLaunchCounter(Plant* plant, const FusionShooterTimingProfile& profile)
{
    if (!HostData(plant, profile)) return false;
    if (FindFusionLobberProfile(profile.kind))
        return ResetNativeLobberLaunchCounter(plant);
    return TryGetFusionShooterCycleTicks(profile, RandRangeFloat(.95f, 1.05f), plant->mLaunchCounter);
}

bool BeginNativeShooterShot(Plant* plant, const FusionShooterTimingProfile& profile)
{
    auto* data = HostData(plant, profile);
    if (!data || !TryGetFusionShooterShotCounter(profile, data->animationSpeed, plant->mShootingCounter)) return false;
    data->shootSeconds = 0;
    return true;
}

void UpdateNativeShooterPhase(Plant* plant, const FusionShooterTimingProfile& profile)
{
    auto* data = HostData(plant, profile);
    if (!data) return;
    data->idleSeconds += .01f;
    if (data->shootSeconds < 0) return;
    if (plant->mShootingCounter > 0)
    {
        int initial = 0;
        if (!TryGetFusionShooterShotCounter(profile, data->animationSpeed, initial)) return;
        data->shootSeconds = static_cast<float>(initial - plant->mShootingCounter) * .01f;
    }
    else data->shootSeconds += .01f;
    if (data->shootSeconds >= FusionShooterDuration(profile, data->animationSpeed)) data->shootSeconds = -1;
}

bool DispatchNativeShooterEvents(Plant* plant)
{
    if(DispatchNativeSourceSpruce41(plant))return true;
    if(NativePlantDisabled363(plant))return true;
    if (auto* source=GetNativePlantData(plant); source && FusionUsesSource41Plant(source->kind))
    {
        const auto* profile=source->kind==1025&&plant->mState==STATE_KERNELPULT_BUTTER?
            FindFusionSource41ShooterTimingProfile(source->kind,"shoot1"):
            FindFusionSource41ShooterTimingProfile(source->kind);
        int initial=0;
        if (profile && source->shootSeconds>=0 &&
            TryGetFusionShooterShotCounter(*profile,source->animationSpeed,initial) &&
            plant->mShootingCounter>0 && plant->mShootingCounter<=initial)
            source->shootSeconds=float(initial-plant->mShootingCounter)*.01f;
    }
    // Event callbacks sample animated source nodes before the one ordinary
    // phase update at the native tick tail. Mirror the real counter here;
    // do not advance idleSeconds or introduce another animation clock.
    const FusionShooterTimingProfile* source269 = nullptr;
    if (IsNativeLastPlants269(plant)) source269 = FindFusionLastPlants269Timing(GetNativePlantData(plant)->kind);
    else if (IsNativeWorldRemainder269Plant(plant)) source269 = FindFusionWorldRemainder269Timing(GetNativePlantData(plant)->kind);
    else if (IsNativeWorld269Plant(plant)) source269 = GetNativeWorld269Timing(plant);
    else if (IsNativeStar269Plant(plant)) source269 = GetNativeStar269Timing(plant);
    else if (IsNativeDoom269Plant(plant)) source269 = FindFusionDoom269Timing(GetNativePlantData(plant)->kind);
    else if (IsNativeHypno269Plant(plant)) source269 = GetNativeHypno269Timing(plant);
    else if (IsNativeSolar269(plant)) source269 = GetNativeLobberTimingProfile(plant);
    if (!source269&&IsNativeMorePlants269(plant))source269=FindFusionMorePlants269Timing(GetNativePlantData(plant)->kind,GetNativePlantData(plant)->batchBagCount);
    if (source269)
        if (auto* source = HostData(plant,*source269))
        {
            int initial = 0;
            if (source->shootSeconds >= 0 && TryGetFusionShooterShotCounter(*source269,source->animationSpeed,initial) &&
                plant->mShootingCounter > 0 && plant->mShootingCounter <= initial)
                source->shootSeconds = static_cast<float>(initial-plant->mShootingCounter)*.01f;
        }
    if(DispatchNativeDerivedFume41Events(plant))return true;
    if(DispatchNativeLastPlants269Events(plant)||DispatchNativeWorldRemainder269Shot(plant))return true;
    if(DispatchNativeMorePlants269Events(plant)||DispatchNativeRemainingLeaves269Events(plant)||DispatchNativeRemaining269Events(plant)||DispatchNativeSummonPlants269Events(plant)||DispatchNativeCompanions269Events(plant)||DispatchNativeWorld269Shot(plant))return true;
    if (DispatchNativeStar269Shot(plant)) return true;
    if (DispatchNativeDoom269Events(plant)) return true;
    if (DispatchNativeHypno269Shot(plant)) return true;
    if (DispatchNativeAction267Events(plant)) return true;
    if (DispatchNativeShooterBatchShot(plant)) return true;
    if (DispatchNativeRecipientShot(plant)) return true;
    if (DispatchNativeBatchShot(plant)) return true;
    const auto* data = GetNativePlantData(plant);
    const bool lobber = IsNativeLobber(plant);
    const auto* profile = lobber ? GetNativeLobberTimingProfile(plant) : data ? FindFusionShooterTimingProfile(data->kind) : nullptr;
    if (!profile || GetNativeSeedForPlant(profile->kind) == SEED_NONE) return lobber; // Known source family never falls into vanilla Kernel events.
    if (!HostData(plant, *profile)) return true;
    const auto emissions = GetFusionSplitEmissionSpecs(data->kind);
    for (std::size_t event = 0; event < profile->eventClipSeconds.size(); ++event)
    {
        bool due = false;
        if (!TryGetFusionShooterEventAtCounter(*profile, data->animationSpeed, plant->mShootingCounter, event, due) || !due) continue;
        // Thrower.AnimShoot2 calls virtual Shoot2 directly; only AnimShoot owns Event5.
        if(FusionUsesSource41Plant(data->kind)&&(!lobber||std::string_view(profile->visualState)!="shoot2")){
            NativePlant41Key key;if(!TryBindNativePlant41(plant,key)||!DispatchNativeSourcePlantOnShoot41(plant,lobber))return true;
            plant=ResolveNativeAttributePlant41(key);if(!plant)return true;data=GetNativePlantData(plant);
        }
        if (emissions.empty()) plant->Fire(nullptr, plant->mRow, WEAPON_PRIMARY);
        else for (const auto& emission : emissions)
            if (emission.eventIndex == event) plant->Fire(nullptr, plant->mRow, WEAPON_PRIMARY, &emission);
    }
    return true;
}
namespace {
bool Source1425Ordinary41(const Plant* p)
{
    if(!p||!p->mBoard||!p->mApp||p->mApp->mBoard!=p->mBoard||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return false;
    const auto* c=GetNativeContext(p->mBoard);
    return c&&c->lifetimeSerial&&c->adventure.enabled&&!c->adventureTeardown&&c->sourceCampaign41Enabled&&
        FusionCampaign41OrdinaryActorMode(c->sourceCampaign41Key.mode)&&FindFusionCampaign41(c->sourceCampaign41Key)!=nullptr;
}
bool Source1425Event5BoardBindings41(Board* board)
{return NativeSourcePlantShootEvent5Bindings41(board);}

bool Source1425Bindings41(Plant* p)
{
    bool dream=false;float x=0,y=0;
    return IsNativeSource1425Plant41(p)&&Source1425Ordinary41(p)&&Source1425Event5BoardBindings41(p->mBoard)&&
        TryQueryNativeSourceScaredyDream41(p->mBoard,dream)&&
        GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&GetNativeSourcePlantNodePoint(p,"Shoot",x,y);
}
bool Source1425Shootable41(Plant* p)
{bool answer=false;return QueryNativeSource1425Shootable41(p,answer)&&answer;}
bool Source1425Talent43_41(Plant* p,bool& value)
{
    if(!Source1425Ordinary41(p))return false;
    // MainMenu.EnterClassicAdvanture->EnterGame raw LevelType0; source
    // AdvantureData.CheckTalent returns false before HasSet access unless raw10.
    value=false;return true;
}
bool Source1425Travel2004_41(Plant* p,bool& value)
{
    if(!Source1425Ordinary41(p))return false;const auto* t=GetNativeTravelBuff369(p->mBoard);
    if(!t||t->advanced||t->ultimate)return false;value=false;return true;
}
void Source1425Event5_41(Plant* p)
{(void)DispatchNativeSourcePlantShootEvent5_41(p);}

void EmitSource1425Shot41(Plant* p,const SourceAttackEmission41& emission)
{
    if(!Attack41Current(p,true)||!Source1425Bindings41(p)||emission.projectile!=0||
       emission.bulletStatus!=SourceAttackBulletStatus41::Default||emission.damage<0)return;
    Attack41Key key(p);float x=0,y=0,groundX=0,groundY=0;
    if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y)||!GetNativeSourcePlantNodePoint(p,"Shadow",groundX,groundY)||!key.Resolve())return;
    NativeProjectileData data;data.kind=0;data.damage=emission.damage;
    if(!PrepareNativeProjectileSource41(data,1425,0)||!MarkNativeSourceCapturedAttack41(data,p)||!NativeProjectileMetadataValid(data,PROJECTILE_PEA,MOTION_STRAIGHT))return;
    auto* board=p->mBoard;auto* shot=board->AddProjectile(int(x-20),int(y-20),p->mRenderOrder+1,p->mRow,PROJECTILE_PEA);
    if(!shot)return;
    shot->mPosX=x-20;shot->mPosY=y-20;shot->mPosZ=0;shot->mX=int(shot->mPosX);shot->mY=int(shot->mPosY);shot->mShadowY=groundY;
    shot->mVelX=3.2f;shot->mVelY=shot->mVelZ=shot->mAccZ=0;shot->mMotionType=MOTION_STRAIGHT;
    if(!shot->mNetId)shot->mNetId=board->NetAllocId();
    // Fully initialize the physical body BEFORE strict metadata attachment.
    if(!shot->mNetId||!AttachNativeProjectile(board,shot,data)){shot->Die();return;}
    if(!key.Resolve())return;
    LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1.f);
}
SourceAttackTimelineCallbacks41 Source1425Callbacks41()
{return {Source1425Bindings41,Source1425Shootable41,Source1425Talent43_41,Source1425Travel2004_41,Source1425Event5_41,EmitSource1425Shot41,nullptr};}
}
namespace {
const char* DoomScaredyMuzzle41(const Plant*p){return GetNativePlantData(p)->kind==972?"Shoot":"Shoot/ScaredyShroom_mouth";}
bool Source930Bindings41(Plant* p)
{
    if(!IsNativeSource930Plant41(p)||!Source1425Ordinary41(p)||!Source1425Event5BoardBindings41(p->mBoard))return false;
    bool dream=false;float x=0,y=0;return TryQueryNativeSourceScaredyDream41(p->mBoard,dream)&&
        GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&GetNativeSourcePlantNodePoint(p,DoomScaredyMuzzle41(p),x,y)&&
        EnsureNativeProjectileVisuals(p->mBoard,GetNativePlantData(p)->kind==972?194:23)&&EnsureNativeProjectileVisuals(p->mBoard,GetNativePlantData(p)->kind==972?195:126);
}
void EmitSource930Shot41(Plant* p,const SourceAttackEmission41& shot)
{
    if(!Attack41Current(p,true)||!Source930Bindings41(p))return;Attack41Key key(p);float x=0,y=0;
    if(!GetNativeSourcePlantNodePoint(p,DoomScaredyMuzzle41(p),x,y)||!key.Resolve())return;
    const uint16_t report=GetNativePlantData(p)->kind;const uint16_t payload=report==972?(shot.projectile==126?195:194):shot.projectile;
    (void)LaunchNativeSourceDoom41(p,payload,shot.damage,p->mRow,0,uint8_t(shot.bulletStatus),x,y,report);
    if(key.Resolve())LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(3+Sexy::Rand(2)),.5f,1.f);
}
void ScaredSource930_41(Plant* p)
{
    if(!Source930Bindings41(p))return;Attack41Key key(p);auto*d=key.Resolve();if(!d)return;
    if(d->kind==972){
        if(d->sourceDoomScaredyCooldown41==0){int attack=0;if(!GetNativeSourceAttackDamage41(p,attack))return;const int64_t raw=int64_t(attack)*6;
            if(raw>(std::numeric_limits<int>::max)())return;auto*b=p->mBoard;
            const float x=float(b->GetCellCenterX(p->mPlantCol,p->mRow)-.3*kFusionBasePixelsX);
            const float land=b->StageHasRoof()?GetNativeFusionRoofRowY350(b,x,p->mRow):float(b->GridToPixelY(0,p->mRow));const float y=land+50-float(.5*GetNativeFusionPixelsY(b));
            if(!CanApplyNativeSourceDoom41(b,x,y,p->mPlantCol,p->mRow,false,false,int(raw),972))return;
            (void)ApplyNativeSourceDoom41(b,x,y,p->mPlantCol,p->mRow,false,false,int(raw),972);d=key.Resolve();if(!d)return;d->sourceDoomScaredyCooldown41=3;
        }
        (void)TryApplySource930ScaredReset41(d->sourceAttack41);return;
    }
    Source930Scared41Plan plan;if(!TryPlanSource930Scared41(d->sourceAttack41,false,false,plan))return;
    if(plan.explode){auto*b=p->mBoard;const float x=float(b->GetCellCenterX(p->mPlantCol,p->mRow)-.3*kFusionBasePixelsX);
        const float land=b->StageHasRoof()?GetNativeFusionRoofRowY350(b,x,p->mRow):float(b->GridToPixelY(0,p->mRow));
        const float y=land+50-float(.5*GetNativeFusionPixelsY(b));const int col=p->mPlantCol,row=p->mRow;
        if(!CanApplyNativeSourceDoom41(b,x,y,col,row,true,false,1800,930))return;
        (void)ApplyNativeSourceDoom41(b,x,y,col,row,true,false,1800,930);d=key.Resolve();if(!d)return;
        p->Die(0);d=key.Resolve();if(!d)return;
    }
    if(plan.resetInterval)(void)TryApplySource930ScaredReset41(d->sourceAttack41);
}
SourceAttackTimelineCallbacks41 Source930Callbacks41()
{return {Source930Bindings41,Source1425Shootable41,Source1425Talent43_41,Source1425Travel2004_41,Source1425Event5_41,EmitSource930Shot41,ScaredSource930_41};}
}
bool IsNativeSource930Plant41(const Plant* p)
{const auto*d=GetNativePlantData(p);return d&&(d->kind==930||d->kind==972)&&FusionUsesSource41Plant(d->kind);}
bool InitializeNativeSource930Plant41(Plant* p)
{
    if(!IsNativeSource930Plant41(p)||!Attack41Current(p,true)||!Source930Bindings41(p))return false;
    const auto*f=FusionFindPlant(GetNativePlantData(p)->kind);if(!f||!f->hasStats||f->attackIntervalSeconds<=0)return false;
    auto*d=GetNativePlantData(p);d->sourceDoomScaredyCooldown41=0;d->animationSpeed=RandRangeFloat(.9f,1.1f);d->batchShotCount=0;
    const float countdown=f->attackIntervalSeconds*RandRangeFloat(.2f,.8f);
    if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::GatlingDoom930,countdown)||!InitializeNativeSourceAttackTimeline41(p,Source930Callbacks41()))return false;
    d=GetNativePlantData(p);d->productionTicks=d->pendingProductionTicks=d->batchRageTicks=d->batchBagCount=d->batchMode=0;d->shootSeconds=-1;d->idleSeconds=0;
    p->mState=STATE_READY;p->mShootingCounter=p->mLaunchCounter=p->mDoSpecialCountdown=0;return true;
}
bool UpdateNativeSource930Plant41(Plant* p)
{
    if(!IsNativeSource930Plant41(p))return false;if(!p->mApp||p->mApp->NetIsClient()||p->mNetGhost||p->mDead||p->mBoard->mPaused)return true;
    const auto ops=Source930Callbacks41();if(!Timeline41Bindings(p,ops))return true;Attack41Key key(p);
    const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;
    if((p->mBoard->mMainCounter&1)==0){if(!AdvanceNativeSourceShooterFixed41(p,.02f,active,ops)||!key.Resolve())return true;
        bool nearZombie=false;if(!QueryNativeSource1425Near41(p,nearZombie)||!SetNativeSourceAttackNear41(p,nearZombie,ops)||!key.Resolve())return true;}
    if(active)if(auto*d=key.Resolve();d&&d->kind==972)d->sourceDoomScaredyCooldown41=(std::max)(0.f,d->sourceDoomScaredyCooldown41-.01f);
    if(!UpdateNativeSourceAttackClock41(p,.01f,1.f,active,ops)||!key.Resolve())return true;
    if(active)(void)AdvanceNativeSourceAttackTimeline41(p,.01f,ops);return true;
}

bool TryQueryNativeSourceScaredyDream41(const Board* board,bool& out)
{
    if(!board||!board->mApp||board->mApp->mBoard!=board||!NativeSourcePlantDamage41WorldSupported(board))return false;
    const auto* c=GetNativeContext(board);if(!c||!c->lifetimeSerial||!c->adventure.enabled||c->adventureTeardown||
        !c->sourceCampaign41Enabled||!FusionCampaign41OrdinaryActorMode(c->sourceCampaign41Key.mode)||c->sourceCampaign41Key.level<1)return false;
    const auto* level=FindFusionCampaign41(c->sourceCampaign41Key);
    if(!level||level->registeredLevelData||level->scene>4)return false;
    // Exact ordinary scenes0..4 path, pinned in primary/world-proof.json and
    // scenes-increment/grid*.raw.json: fresh Board ctor-zero tag; no scene
    // handler keys0..4, and SceneSettings/common BoxGrid tail never writes +250;
    // the full mode0 SetUniqueLevel branch exits before legacy mode1 +250 writer.
    // Registered/custom/serialized/Star/IZ/Eve/plugin worlds are unbound.
    out=false;return true;
}

bool IsNativeSource1425Plant41(const Plant* p)
{const auto* d=GetNativePlantData(p);return d&&d->kind==1425&&FusionUsesSource41Plant(1425);}
bool QueryNativeSource1425Near41(Plant* p,bool& answer)
{
    if(!Attack41Current(p,false)||(!IsNativeSource1425Plant41(p)&&!IsNativeSource930Plant41(p))||!Source1425Ordinary41(p))return false;
    float axisX=0,axisY=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",axisX,axisY))return false;
    // Actual GetPumpkinType1200 bypass, not recipe ancestry or seed alias.
    if(auto* pumpkin=p->mBoard->GetPumpkinAt(p->mPlantCol,p->mRow))
        if(const auto* d=GetNativePlantData(pumpkin);d&&d->kind==1200){answer=false;return true;}
    Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))
    {
        const auto* d=GetNativeSourceZombieData(z);if(z->mDead||!d||!Source1425NearTarget41(GetNativeFusionZombieStatus(z),z->mMindControlled)||
            d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
        std::array<MiasmaPoint41,8> projected{};uint8_t count=0;bool active=false;
        if(!QueryNativeMiasmaRootCollider41(z,projected,count,active))return false;
        if(!active)continue;std::array<SourceAttackPoint41,8> source{};
        for(unsigned n=0;n<count;++n)source[n]={(projected[n].x-axisX)/kFusionBasePixelsX,-(projected[n].y-axisY)/GetNativeFusionPixelsY(p->mBoard)};
        bool touches=false;if(!TrySource1425NearBox41(0,0,source.data(),count,touches))return false;
        if(touches){answer=true;return true;}
    }
    answer=false;return true;
}
bool QueryNativeSourceScaredyShootable41(Plant* p,bool& answer)
{
    if(!Attack41Current(p,false)||(!IsNativeSource1425Plant41(p)&&!IsNativeSource930Plant41(p)&&!SourceScaredy41MainKind(GetNativePlantData(p)->kind))||!Source1425Ordinary41(p))return false;
    bool dream=false;if(!TryQueryNativeSourceScaredyDream41(p->mBoard,dream))return false;
    if(dream){answer=true;return true;}
    float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
    const double vision=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX;
    Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))
    {
        const auto* d=GetNativeSourceZombieData(z);if(z->mDead||!d)continue;
        const int status=GetNativeFusionZombieStatus(z);
        // Source SearchBoss is independent of row, allegiance and beforeDying.
        if((d->kind==44||d->kind==46)&&status!=21){answer=true;return true;}
        float zx=0,zy=0;if(z->mRow==p->mRow&&Source1425SearchTarget41(status,z->mMindControlled)&&
            z->GetShadowCenter(zx,zy)&&zx>x&&zx<vision){answer=true;return true;}
    }
    answer=NativeGoldMagnet269CanTrigger(p);return true;
}
bool QueryNativeSource1425Shootable41(Plant*p,bool&answer){if(!IsNativeSource1425Plant41(p)&&!IsNativeSource930Plant41(p))return false;return QueryNativeSourceScaredyShootable41(p,answer);}
bool CanCreateNativeSource1425Plant41(Board* board)
{
    bool dream=false;
    return FusionUsesSource41Plant(1425)&&TryQueryNativeSourceScaredyDream41(board,dream)&&Source1425Event5BoardBindings41(board);
}
bool InitializeNativeSource1425Plant41(Plant* p)
{
    if(!IsNativeSource1425Plant41(p)||!Attack41Current(p,true)||!Source1425Bindings41(p)||
       !EnsureNativeProjectileVisuals(p->mBoard,0))return false;
    const auto* def=FusionFindPlant(1425);if(!def||def->damage!=20||def->attackIntervalSeconds!=1.5f)return false;
    Attack41Key key(p);const float idleSpeed=RandRangeFloat(.9f,1.1f);
    const float firstCountdown=def->attackIntervalSeconds*RandRangeFloat(.2f,.8f);
    auto* d=key.Resolve();if(!d)return false;d->animationSpeed=idleSpeed;d->batchShotCount=0;
    if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::PeaScaredy1425,firstCountdown))return false;
    if(!InitializeNativeSourceAttackTimeline41(p,Source1425Callbacks41()))return false;
    // These native carrier counters do not drive this source-owned timeline.
    p->mState=STATE_READY;p->mShootingCounter=0;p->mLaunchCounter=0;return true;
}
bool RestoreNativeSource1425AttackClock41(Plant* p)
{
    if((!IsNativeSource1425Plant41(p)&&!IsNativeSource930Plant41(p))||!Attack41Current(p,true))return false;
    Attack41Key key(p);auto* d=key.Resolve();if(!d)return false;auto next=d->sourceAttack41;
    if(!TrySourceMutableAttackReenabled41(next))return false;
    d=key.Resolve();if(!d)return false;d->sourceAttack41=std::move(next);return true;
}
bool UpdateNativeSource1425Plant41(Plant* p)
{
    if(!IsNativeSource1425Plant41(p))return false;
    if(!p->mApp||p->mApp->NetIsClient()||p->mNetGhost||p->mDead||p->mBoard->mPaused)return true;
    const auto ops=Source1425Callbacks41();if(!Timeline41Bindings(p,ops))return true;
    Attack41Key key(p);const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished&&
        p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;
    // Same canonical native100Hz step; source FixedTimestep.02 everysecond step.
    if((p->mBoard->mMainCounter&1)==0)
    {
        if(!AdvanceNativeSourceShooterFixed41(p,.02f,active,ops)||!key.Resolve())return true;
        bool nearZombie=false;if(!QueryNativeSource1425Near41(p,nearZombie)||!SetNativeSourceAttackNear41(p,nearZombie,ops)||!key.Resolve())return true;
    }
    if(!UpdateNativeSourceAttackClock41(p,.01f,1.f,active,ops)||!key.Resolve())return true;
    if(active)AdvanceNativeSourceAttackTimeline41(p,.01f,ops);
    return true;
}
#include "FusionNativePlantShootEvent41.inc"
#include "FusionNativePotTrajectory41.inc"

}
