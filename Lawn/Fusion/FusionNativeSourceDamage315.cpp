#include "FusionNativeTravelConsumers369.h"
#include "FusionDriver363Rules.h"
#include "FusionNativeQuickJackson367.h"
#include "FusionNativeExtendedZombie347.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeSummon269.h"
#include "FusionNativeCold.h"
#include "FusionNativeBoss361Bridge.h"
#include "FusionSourceDamage315Rules.h"
#include "FusionSourceDamage41InitialFacts.h"
#include "FusionNativeTravelBuff369.h"
#include "../Projectile.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "FusionNative.h"
#include "FusionNativeAdventure273.h"
#include "FusionNativeCharred311.h"
#include "FusionNativeSourceAnimated317.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativeZombie313Dispatch.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativeHeavyZombie313BBridge.h"
#include "FusionNativeExtendedZombie313Bridge.h"
#include "FusionNativeDayZombie273Bridge.h"
#include "FusionNativeNightZombie291Bridge.h"
#include "FusionNativeJackbox309Bridge.h"
#include "FusionNativeZombieVisual.h"
#include "../Zombie.h"
#include "../Board.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"

namespace LawnFusion
{
namespace
{
bool Authority(Zombie* z)
{return z&&z->mApp&&z->mBoard&&z->mApp->mBoard==z->mBoard&&!z->mApp->NetIsClient()&&
    !z->mNetGhost&&!z->mDead&&GetNativeSourceZombieData(z)&&IsNativeSourceWorld313(z->mBoard);}
bool Capture(Zombie* z,SourceCharred311Birth& birth,bool& visual,std::string* error)
{
    const auto* d=GetNativeSourceZombieData(z);if(!d)return false;
    int status=GetNativeFusionZombieStatus(z);bool inWater=z->mInPool,beforeDying=d->beforeDying;
    bool flip=z->IsWalkingBackwards();
    NativeZombie313Semantics semantics;
    if(IsNativeZombie313(z))
    {if(!GetNativeZombie313Semantics(z,semantics))return false;status=semantics.status;inWater=semantics.inWater;beforeDying=semantics.beforeDying;flip=semantics.rootFlip;}
    const uint8_t variant=SourceCharred311SourceVariant(d->kind,status,true,inWater,beforeDying);
    visual=variant!=0;
    if(!visual)return true;
    if(const auto* jackson=GetNativeJackson291(z))flip=z->mMindControlled!=jackson->lookBack;
    return TryMakeNativeSourceCharred311(z,status,inWater,beforeDying,flip,birth,error);
}
bool Terminal(Zombie* z)
{
    SourceCharred311Birth birth;bool visual=false;
    if(!CanRetireNativeSourceZombie313(z,2)||!Capture(z,birth,visual,nullptr))return false;
    if(visual&&!EnsureNativeSourceAnimated317(z->mBoard,birth.variant))return false;
    auto* app=z->mApp;auto* board=z->mBoard;const uint32_t uid=board->mZombies.DataArrayGetID(z);
    // DieEvent may explode and retire other real actors. Consume its source
    // reason2 before native teardown, then re-resolve this exact generation.
    if(!RetireNativeSourceZombie313(z,2))return false;
    if(app->mBoard!=board)return true;
    // Commit the immutable cosmetic birth after the recursive gameplay callback
    // succeeds. Its captured identity/pose remain valid if that callback already
    // retired the owner; no actor or callback is recreated for the picture.
    if(visual)
    {
        if(!StartNativeSourceCharred311(board,birth))return false;
        LawnNet::NetBroadcastSourceCharred315(app,birth);
    }
    (void)uid; // The source dispatcher already retired the captured generation.
    return true;
}
}
bool NativeSourceDamage41WorldSupported(const Board* board)
{
    const auto* c=GetNativeContext(board);const auto* travel=GetNativeTravelBuff369(board);
    return board&&board->mApp&&board->mApp->mBoard==board&&c&&
        c->sourceDamageProfile41==LawnFusionGenerated41::SourceDamage41WorldProfile::OrdinaryAdventureDefault&&
        (c->adventure.enabled||c->validation)&&(!c->adventure.enabled||c->adventure.sourceDifficulty<=5)&&
        travel&&!travel->advanced&&!travel->ultimate&&IsNativeSourceWorld313(board);
}
namespace {
using namespace LawnFusionGenerated41;
bool QueryDamage41(Zombie* z,int raw,bool fix,int report,SourceDamage41Inputs& out)
{
    if(!Authority(z)||raw<0)return false;
    const auto* d=GetNativeSourceZombieData(z);const auto* c=GetNativeContext(z->mBoard);
    const auto* initial=FindSourceDamage41InitialFacts(d->kind);
    if(!FusionUsesSource41Zombie(d->kind)||!initial||!initial->baseDispatchContract||!c||
       !NativeSourceDamage41WorldSupported(z->mBoard)||
       (report!=-1&&!FusionFindPlant(report)))return false;
    // Source CheckExist234 reads Board.zombieTypeCount, not target.kind. The
    // ordinary admitted cohort excludes this global RNG/callback modifier.
    Zombie* other=nullptr;
    while(z->mBoard->mZombies.IterateNext(other))
        if(!other->mDead)if(const auto* source=GetNativeSourceZombieData(other);source&&source->kind==234)return false;
    SourceDamage41Inputs s;s.profile=c->sourceDamageProfile41;s.fix=fix;s.fromType=report;
    s.difficulty=c->adventure.enabled?c->adventure.sourceDifficulty:kFusionZombieSourcePreset;
    s.mindControlled=z->mMindControlled;s.takeMultiplier=d->sourceTakeDamageMultiplier41;
    s.fragileValue=d->sourceFragileValue41;s.armor=d->sourceArmor41;s.fragile=d->sourceFragile41;
    // The only live source-health dependency is fragile's integer division.
    // A fractional legacy health value is not silently converted to source long.
    if(s.fragile&&std::trunc(d->health)!=d->health)return false;
    s.health=int64_t(d->health);s.maximumHealth=z->mBodyMaxHealth;
    s.firstHealth=z->mHelmHealth;s.firstMaximum=z->mHelmMaxHealth;
    if(const auto* action=GetNativeZombieActionData(z))
    {s.jala=action->jalaedOnDeath;s.ember=action->sourceEmberActive41;s.ultiEmbered=action->sourceUltiEmbered41;}
    int check=0;if(!TrySourceBaseDamage41(raw,s,check))return false;
    out=s;return true;
}
bool ResolveDamage41(Zombie* z,int raw,bool fix,int report,int& resolved,bool commit)
{
    SourceDamage41Inputs s;if(!QueryDamage41(z,raw,fix,report,s))return false;
    if(!commit)return TrySourceBaseDamage41(raw,s,resolved);
    return TryResolveSourceBaseDamage41(raw,s,[]{return RandRangeFloat(0.f,1.f);},resolved);
}
bool MutateDamage41(Zombie* z,float take,float fragile,float armor,bool flag)
{
    if(!Authority(z)||!FusionUsesSource41Zombie(GetNativeSourceZombieData(z)->kind)||
       !SourceDamage41MutableFactsValid({take,fragile,armor,flag}))return false;
    auto* d=GetNativeSourceZombieData(z);d->sourceTakeDamageMultiplier41=take;d->sourceFragileValue41=fragile;
    d->sourceArmor41=armor;d->sourceFragile41=flag;return true;
}
}
bool InitializeNativeSource41DamageFacts(Zombie* z)
{
    const auto* d=GetNativeSourceZombieData(z);if(!d)return false;
    if(!FusionUsesSource41Zombie(d->kind))return true;
    const auto* initial=FindSourceDamage41InitialFacts(d->kind);
    return initial&&MutateDamage41(z,initial->takeMultiplier,initial->fragileValue,initial->armor,initial->fragile);
}
bool SetNativeSourceTakeDamageMultiplier41(Zombie* z,float v)
{const auto* d=GetNativeSourceZombieData(z);return d&&MutateDamage41(z,v,d->sourceFragileValue41,d->sourceArmor41,d->sourceFragile41);}
bool SetNativeSourceFragileValue41(Zombie* z,float v)
{const auto* d=GetNativeSourceZombieData(z);return d&&MutateDamage41(z,d->sourceTakeDamageMultiplier41,v,d->sourceArmor41,d->sourceFragile41);}
bool SetNativeSourceArmor41(Zombie* z,float v)
{const auto* d=GetNativeSourceZombieData(z);return d&&MutateDamage41(z,d->sourceTakeDamageMultiplier41,d->sourceFragileValue41,v,d->sourceFragile41);}
bool SetNativeSourceFragile41(Zombie* z,bool v)
{const auto* d=GetNativeSourceZombieData(z);return d&&MutateDamage41(z,d->sourceTakeDamageMultiplier41,d->sourceFragileValue41,d->sourceArmor41,v);}
bool CanApplyNativeSourceTypedDamage41(Zombie* z,int type,int raw,int report,bool fix)
{
    if(!Authority(z)||!NativeSourceDamage41WorldSupported(z->mBoard)||raw<0||!SourceTypedDamage315Supported(type)||
       (report!=-1&&!FusionFindPlant(report)))return false;
    const auto* d=GetNativeSourceZombieData(z);
    if(SourceTypedDamage315ColdBeforeArmor(type)&&HasNativeSource41Controls(z)&&!GetNativeColdPolicy(z).coldImplemented)return false;
    // Reserve the possible source Die2 closure before calculator RNG or any
    // armor callback. Money overrides the complete pipeline and never uses it.
    if(type==11&&raw>0&&!IsFusionSummon269Money(d->kind)&&!CanRetireNativeSourceZombie313(z,2))return false;
    if(!FusionUsesSource41Zombie(d->kind))return true; // Existing admitted2.3 virtual bridge remains authoritative.
    // Money.TakeDamage6A9D70 overrides the complete pipeline: INT32 subtraction,
    // brightness=.3, virtual UpdateHealthText; no calculator, armor or crit RNG.
    if(IsFusionSummon269Money(d->kind))return NativeSourceDamage41WorldSupported(z->mBoard);
    SourceDamage41Inputs inputs;return QueryDamage41(z,raw,fix,report,inputs);
}
bool CanApplyNativeSourceProjectileDamage41(Projectile* p,Zombie* z,int type,int raw,int report,bool fix)
{
    const auto* shot=GetNativeProjectileData(p);
    if(!p||!shot||!shot->sourceRevision41||shot->sourceFromType41!=report||!Authority(z)||
       p->mBoard!=z->mBoard||p->mDead||p->mNetGhost||p->mApp->NetIsClient()||p->mBoard->mPaused||
       !CanApplyNativeFusionGameplay(p->mBoard)||raw<0||!SourceTypedDamage315Supported(type)||
       (report!=-1&&!FusionFindPlant(report)))return false;
    return CanApplyNativeSourceTypedDamage41(z,type,raw,report,fix);
}
bool ApplyNativeSourceTypedDamage41(Zombie* z,int type,int raw,int report,bool fix)
{
    if(!CanApplyNativeSourceTypedDamage41(z,type,raw,report,fix))return false;
    const auto* d=GetNativeSourceZombieData(z);
    if(FusionUsesSource41Zombie(d->kind)&&IsFusionSummon269Money(d->kind))return NativeSummon269MoneyDamage(z,raw);
    return ApplyNativeSourceTypedDamage313(z,type,raw,fix,report);
}
bool ApplyNativeSourceProjectileDamage41(Projectile* p,Zombie* z,int type,int raw,int report,bool fix)
{
    if(!CanApplyNativeSourceProjectileDamage41(p,z,type,raw,report,fix))return false;
    return ApplyNativeSourceTypedDamage41(z,type,raw,report,fix);
}
bool ResolveNativeSourceBaseDamage315(Zombie* z,int raw,bool fix,int& resolved,int sourceReportType)
{
    if(!z||!GetNativeSourceZombieData(z))return false;
    if(FusionUsesSource41Zombie(GetNativeSourceZombieData(z)->kind))return ResolveDamage41(z,raw,fix,sourceReportType,resolved,true);
    if(GetNativeSourceZombieData(z)->kind==207&&!ResolveNativeQuickJackson367RawDamage(z,raw,fix,raw))return false;
    const auto* action=GetNativeZombieActionData(z);
    const auto* context=GetNativeContext(z->mBoard);
    return TrySourceBaseDamage315(raw,z->mMindControlled,action&&action->jalaedOnDeath,resolved,
        context&&context->extendedBoard313.ultimateCount>0,fix,HasNativeTravelAdvanced369(z->mBoard,11),HasNativeTravelAdvanced369(z->mBoard,15),HasNativeTravelAdvanced369(z->mBoard,28));
}
bool CanApplyNativeSourceCharred315(Zombie* z,int damage,std::string* error,int report)
{
    if(!Authority(z)||damage<0||(report!=-1&&!FusionFindPlant(report))){if(error)*error="Source Charred requires an authoritative ordinary source world.";return false;}
    if(const auto* d=GetNativeSourceZombieData(z);d&&(d->kind==222||d->kind==218||d->kind==219||d->kind==220||d->kind==221||d->kind==224))return true;
    if(FusionBoss361Kind(GetNativeSourceZombieData(z)->kind))return true;
    if(UsesNativeHeavyCharred313B(z))return CanApplyNativeHeavyCharred313B(z,damage,false,error);
    // Validate the exact current picture before any shield/armor callback. A
    // status/flag that excludes standalone art still permits genuine Die2.
    SourceCharred311Birth birth;bool visual=false;
    if(!Capture(z,birth,visual,error))return false;
    int resolved=0;
    const auto* d=GetNativeSourceZombieData(z);
    if(!SourceCharred315Direct(d->health,z->mHelmHealth,damage,kFusionZombieSourcePreset)&&
       !(FusionUsesSource41Zombie(d->kind)?ResolveDamage41(z,damage,false,report,resolved,false):ResolveNativeSourceBaseDamage315(z,damage,false,resolved,report)))return false;
    return !visual||EnsureNativeSourceAnimated317(z->mBoard,birth.variant,1,error);
}
bool ApplyNativeSourceCharred315(Zombie* z,int damage,int report)
{
    if(GetNativeSourceZombieData(z)&&GetNativeSourceZombieData(z)->kind==222)return ApplyNativeSourceTypedDamage313(z,10,damage,false,report);
    if(!CanApplyNativeSourceCharred315(z,damage,nullptr,report))return false;
    if(FusionBoss361Kind(GetNativeSourceZombieData(z)->kind))return ApplyNativeSourceTypedDamage313(z,4,damage,false,report);
    if(ApplyNativeExtended347Charred(z,damage,false))return true;
    if(UsesNativeHeavyCharred313B(z))return ApplyNativeHeavyCharred313B(z,damage,false);
    const auto* d=GetNativeSourceZombieData(z);
    if(SourceCharred315Direct(d->health,z->mHelmHealth,damage,kFusionZombieSourcePreset))return Terminal(z);
    return ApplyNativeSourceTypedDamage313(z,12,damage,false,report);
}
bool ApplyNativeSourceTypedDamage313(Zombie* z,int sourceType,int raw,bool fix,int sourceReportType)
{
    if(!Authority(z)||raw<0||!SourceTypedDamage315Supported(sourceType))return false;
    if(sourceType==12&&!CanApplyNativeSourceCharred315(z,raw,nullptr,sourceReportType))return false;
    int filtered=raw;if(FilterNativeJackbox309Damage(z,raw,filtered)&&filtered==0)return true;
    if(GetNativeSourceZombieData(z)->kind==222)filtered=(std::min)(5000,filtered);
    int remaining=0;
    if(const auto* d=GetNativeSourceZombieData(z);d&&FusionExtendedZombie347Kind(d->kind))
    {if(!ResolveNativeExtended347Damage(z,filtered,fix,remaining))return false;}
    else if(!ResolveNativeSourceBaseDamage315(z,filtered,fix,remaining,sourceReportType))return false;
    remaining=ResolveNativeHeavyDamage313B(z,remaining);
    if(const auto* d=GetNativeSourceZombieData(z);d&&FindFusionExtendedZombie313Profile(d->kind))
        if(!TryCapFusionExtendedZombie313Damage(d->kind,remaining,remaining))return false;
    if(ApplyNativeHeavyTakeDamage313B(z,remaining,sourceType))return true;
    auto* app=z->mApp;auto* board=z->mBoard;const uint32_t uid=board->mZombies.DataArrayGetID(z);
    const uint64_t lifetime=GetNativeContextLifetimeSerial41(board);const uint32_t epoch=GetNativeContext(board)->epoch;
    const auto live=[&]() -> Zombie* {if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=lifetime)return nullptr;
        const auto* c=GetNativeContext(board);return c&&c->epoch==epoch?board->mZombies.DataArrayTryToGet(uid):nullptr;};
    // Actual source case11 tests resolved GetDamage against body+FIRST armor
    // before touching second armor. Die2 is the canonical virtual lifecycle;
    // it does not create a Charred picture or substitute a native damage flag.
    if(sourceType==11&&SourceType11Crush315(GetNativeSourceZombieData(z)->health,z->mHelmHealth,remaining))
        return RetireNativeSourceZombie313(z,2);
    if(SourceTypedDamage315ColdBeforeArmor(sourceType)&&(raw!=0||sourceType==5))
    {ApplyNativeColdSlow(z);z=live();if(!z||z->mDead)return true;}
    // Source702FB0: source4 bypasses second armor ONLY; source1/3/6/10/12 damage second armor
    // independently; source0 consumes it before the same first-armor path.
    if(SourceTypedDamage315SecondDamages(sourceType)&&remaining>0&&z->mShieldType!=SHIELDTYPE_NONE)
    {
        const int after=z->TakeShieldDamage(remaining,sourceType==0?0U:2U);
        if(SourceTypedDamage315SecondConsumes(sourceType))remaining=after;
    }
    z=live();if(!z||z->mDead)return true;
    if(remaining>0&&z->mHelmType!=HELMTYPE_NONE)
    {const int after=z->TakeHelmDamage(remaining,0U);if(SourceTypedDamage315FirstConsumes(sourceType))remaining=after;}
    z=live();if(!z||z->mDead||remaining==0)return true;
    const auto* d=GetNativeSourceZombieData(z);if(!d)return false;
    if(sourceType==12&&SourceType12Charred315(d->health,remaining))return Terminal(z);
    z->TakeBodyDamage(remaining,0U);return true;
}
bool CanApplyNativeJackbox309Charred(Zombie* z,int damage,std::string* error)
{return CanApplyNativeSourceCharred315(z,damage,error);}
bool ApplyNativeJackbox309Charred(Zombie* z,int damage)
{return ApplyNativeSourceCharred315(z,damage);}
}
