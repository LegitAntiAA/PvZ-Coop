#include "FusionNativeFleet5_41.h"
#include "FusionNativeRemaining6_41.h"
#include "FusionNativeInstead41.h"
#include "FusionNativeUltimateSword24441.h"
#include "FusionNativeProducer.h"
#include "FusionNativeReactive41.h"
#include "FusionSourceZombieDamageEvent41Rules.h"
#include "FusionNativeTravelConsumers369.h"
#include "FusionDriver363Rules.h"
#include "FusionNativeQuickJackson367.h"
#include "FusionNativeExtendedZombie347.h"
#include "FusionNativeHorse41.h"
#include "FusionNativeGarg41.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeSummon269.h"
#include "FusionNativeCold.h"
#include "FusionNativeBoss361Bridge.h"
#include "FusionSourceDamage315Rules.h"
#include "FusionSourceHypnoPot41Rules.h"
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
// Zombie.TakeDamage712250 emits DamageInfo after virtual ApplyDamage.
// Keep the full allocation through native death callbacks; never rebind a slot.
struct SourceZombieDamageEvent315Scope {
 LawnApp* app;Board* board;uint32_t uid,token,epoch;uint64_t lifetime;int report;int64_t resolvedDamage;int damageType;
 SourceZombieDamageEvent315Scope(Zombie*z,int from,int64_t resolved,int type):app(z->mApp),board(z->mBoard),uid(board->mZombies.DataArrayGetID(z)),
  token(GetNativeSourceZombieData(z)->instanceToken),epoch(GetNativeContext(board)->epoch),lifetime(GetNativeContextLifetimeSerial41(board)),report(from),resolvedDamage(resolved),damageType(type){}
 ~SourceZombieDamageEvent315Scope(){
  if(!SourceZombieDamageEvent41Report(report)||app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=lifetime)return;
  const auto*c=GetNativeContext(board);if(!c||c->epoch!=epoch)return;auto*z=board->mZombies.DataArrayTryToGet(uid);
  const auto*d=GetNativeSourceZombieData(z);if(z&&d&&d->instanceToken==token){const bool enemy=!z->mMindControlled;NativeSourceUltimateIce2Damage41(z,report,resolvedDamage);if(enemy&&app->mBoard==board&&GetNativeContextLifetimeSerial41(board)==lifetime)ReportNativeSourceStarMissionDamage41(board,report,resolvedDamage,damageType);}
 }
};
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
    const auto missionSerial=GetNativeContextLifetimeSerial41(board);const auto missionEpoch=GetNativeContext(board)->epoch;
    if(!RetireNativeSourceZombie313(z,2))return false;
    if(app->mBoard==board&&GetNativeContextLifetimeSerial41(board)==missionSerial&&GetNativeContext(board)&&GetNativeContext(board)->epoch==missionEpoch)AddNativeSourceStarMissionCount41(board,18);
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
bool CanForceNativeSourceCarred41(Zombie*z,int report)
{
 if(!Authority(z)||!NativeSourceDamage41WorldSupported(z->mBoard)||report<0||!FusionUsesSource41Plant(report))return false;
 SourceCharred311Birth birth;bool visual=false;
 return CanRetireNativeSourceZombie313(z,2)&&Capture(z,birth,visual,nullptr)&&
  (!visual||EnsureNativeSourceAnimated317(z->mBoard,birth.variant));
}
bool ForceNativeSourceCarred41(Zombie*z,int report)
{
 if(!CanForceNativeSourceCarred41(z,report))return false;
 GetNativeSourceZombieData(z)->health=0;z->mBodyHealth=0;z->mHelmHealth=0;z->mShieldHealth=0;
 // No TakeDamage/event995 is synthesized. Source's post-SetCarred damage-report
 // text is a cosmetic statistics tail; real death callbacks/points run in Die2.
 return Terminal(z);
}
namespace {
using namespace LawnFusionGenerated41;
bool SourceMaxDamage14Npc41(uint16_t kind)
{return kind==339||kind==234||kind==235||kind==260||kind==261||kind==228||kind==244||kind==231||kind==229||kind==230||kind==249||kind==232||kind==259||kind==43||kind==44||kind==46||kind==212||kind==218||kind==220||kind==221||kind==222||kind==223||kind==224;}
bool SourceBossDamageGate41(Zombie* z,bool& immune)
{
    immune=false;const auto* d=GetNativeSourceZombieData(z);
    if(d&&d->kind==259&&FusionUsesSource41Zombie(259)){const auto*s=GetNativeExtendedZombie313(z);if(!s)return false;immune=s->sourceStatus==0;return true;}
    if(!d||!FusionUsesSource41Zombie(d->kind)||!FusionBoss361Kind(d->kind))return true;
    int status=0;bool collider=false;if(!GetNativeBoss361Semantics(z,status,collider))return false;
    immune=status==21;return true; // Source72DD70 whole virtualTakeDamage RET.
}
int SourceProtectedPaperType41(Zombie* z,int type)
{
    const auto* d=GetNativeSourceZombieData(z);if(!d||!FusionUsesSource41Zombie(d->kind))return type;
    if(SourceGatlingPaper41Kind(d->kind)&&z->mZombiePhase!=PHASE_NEWSPAPER_MAD)return 0;
    if(d->kind==15&&z->mZombiePhase==PHASE_NEWSPAPER_READING)return 0;
    if(d->kind==203)if(const auto* s=GetNativeHeavyZombie313B(z);s&&s->gold.status==4)return 0;
    if(d->kind==223)if(const auto* s=GetNativeHeavyZombie313B(z);s&&s->gold.status!=6)return 0;
    return type;
}
bool SourcePaperCharredRedirect41(Zombie* z)
{
    const auto* d=GetNativeSourceZombieData(z);if(!d||!FusionUsesSource41Zombie(d->kind))return false;
    if(d->kind==15||d->kind==242||SourceGatlingPaper41Kind(d->kind))return z->mZombiePhase!=PHASE_NEWSPAPER_MAD;
    if(d->kind==203)if(const auto* s=GetNativeHeavyZombie313B(z))return s->gold.status!=6;
    return false;
}
bool QueryDamage41(Zombie* z,int& raw,bool fix,int report,SourceDamage41Inputs& out,bool wide=false)
{
    if(!Authority(z)||raw<0)return false;
    const auto* d=GetNativeSourceZombieData(z);const auto* c=GetNativeContext(z->mBoard);
    const auto* initial=FindSourceDamage41InitialFacts(d->kind);
    if(!FusionUsesSource41Zombie(d->kind)||!initial||(!initial->baseDispatchContract&&d->kind!=240&&d->kind!=241&&d->kind!=69&&d->kind!=250&&d->kind!=54&&d->kind!=132&&!FusionSnowBroad41Kind(d->kind)&&d->kind!=207&&d->kind!=45&&d->kind!=63&&d->kind!=24&&d->kind!=30&&d->kind!=15&&d->kind!=242&&!SourceGatlingPaper41Kind(d->kind)&&d->kind!=203&&d->kind!=14&&d->kind!=200&&d->kind!=211&&d->kind!=219&&!SourceMaxDamage14Npc41(d->kind))||!c||
       !NativeSourceDamage41WorldSupported(z->mBoard)||
       (report!=-1&&!FusionFindPlant(report)))return false;
    // Source CheckExist234 reads Board.zombieTypeCount, not target.kind. The
    // ordinary admitted cohort excludes this global RNG/callback modifier.
    Zombie* other=nullptr;
    while(z->mBoard->mZombies.IterateNext(other))
        if(!other->mDead)if(const auto* source=GetNativeSourceZombieData(other);source&&source->kind==234)return false;
    if(d->kind==69&&!ResolveNativeSourceHorse69Raw41(z,raw,raw))return false;
    // QuickJackson.GetDamage6B61B0 transforms raw BEFORE the base4.1 calculator.
    // Query's local input is then shared by preview/commit, so no double divide.
    if(d->kind==207&&!ResolveNativeQuickJackson367RawDamage(z,raw,fix,raw))return false;
    SourceDamage41Inputs s;s.profile=c->sourceDamageProfile41;s.fix=fix;s.fromType=report;
    s.difficulty=c->adventure.enabled?c->adventure.sourceDifficulty:kFusionZombieSourcePreset;
    s.mindControlled=z->mMindControlled;s.takeMultiplier=d->sourceTakeDamageMultiplier41;
    s.fragileValue=d->sourceFragileValue41;s.armor=d->sourceArmor41;
    if(const auto*a=GetNativeZombieActionData(z);a&&a->sourceGoldCurseRemaining41>0)s.armor+=100.f;s.fragile=d->sourceFragile41;
    // The only live source-health dependency is fragile's integer division.
    // A fractional legacy health value is not silently converted to source long.
    if(s.fragile&&std::trunc(d->health)!=d->health)return false;
    s.health=int64_t(d->health);s.maximumHealth=z->mBodyMaxHealth;
    s.allowControlledZeroMaximum=d->kind==132&&z->mMindControlled&&s.maximumHealth==0;
    s.firstHealth=z->mHelmHealth;s.firstMaximum=z->mHelmMaxHealth;
    if(const auto* action=GetNativeZombieActionData(z))
    {s.jala=action->jalaedOnDeath;s.ember=action->sourceEmberActive41;s.ultiEmbered=action->sourceUltiEmbered41;}
    if(wide){int64_t check=0;if(d->kind!=54||!TrySourceBaseDamageLong41(raw,s,check))return false;}
    else{int check=0;if(!TrySourceBaseDamage41(raw,s,check))return false;}
    out=s;return true;
}
bool ResolveDamage41(Zombie* z,int raw,bool fix,int report,int& resolved,bool commit)
{
    if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==129&&FusionUsesSource41Zombie(129))return ResolveNativeSourceNut129Damage41(z,commit,resolved);
    if(const auto* d=GetNativeSourceZombieData(z);d&&d->kind==60&&FusionUsesSource41Zombie(60)){resolved=raw;return raw>=0;} // Actual6B4730 returns the input, bypassing base modifiers.
    bool bossImmune=false;if(!SourceBossDamageGate41(z,bossImmune))return false;
    if(bossImmune&&raw>=0){resolved=0;return true;}
    const auto* d=GetNativeSourceZombieData(z);int filtered=raw;
    if(d&&(d->kind==24||d->kind==30)&&FilterNativeJackbox309Damage(z,raw,filtered)&&filtered==0)
    {resolved=0;return true;}
    SourceDamage41Inputs s;if(!QueryDamage41(z,raw,fix,report,s))return false;
    const bool okay=commit?TryResolveSourceBaseDamage41(raw,s,[]{return RandRangeFloat(0.f,1.f);},resolved):TrySourceBaseDamage41(raw,s,resolved);
    // Actual6FB610: baseGetDamage first, then min(result, sourcelevel*300), ALLtypes.
    if(okay&&d&&d->kind==219)resolved=(std::min)(resolved,d->sourceLevel41*300);
    return okay;
}
bool MutateDamage41(Zombie* z,float take,float fragile,float armor,bool flag)
{
    if(!Authority(z)||!FusionUsesSource41Zombie(GetNativeSourceZombieData(z)->kind)||
       !SourceDamage41MutableFactsValid({take,fragile,armor,flag}))return false;
    auto* d=GetNativeSourceZombieData(z);d->sourceTakeDamageMultiplier41=take;d->sourceFragileValue41=fragile;
    d->sourceArmor41=armor;d->sourceFragile41=flag;return true;
}
}
bool ResolveNativeSourceBaseDamageLong41(Zombie*z,int raw,bool fix,int64_t&resolved,int report,bool commit)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||d->kind!=54||!FusionUsesSource41Zombie(54))return false;
 LawnFusionGenerated41::SourceDamage41Inputs input;if(!QueryDamage41(z,raw,fix,report,input,true))return false;
 if(commit&&raw>0&&!input.mindControlled)input.criticalRoll=RandRangeFloat(0.f,1.f);
 return LawnFusionGenerated41::TrySourceBaseDamageLong41(raw,input,resolved);
}
bool InitializeNativeSource41DamageFacts(Zombie* z)
{
    const auto* d=GetNativeSourceZombieData(z);if(!d)return false;
    if(!FusionUsesSource41Zombie(d->kind))return true;
    const auto* initial=FindSourceDamage41InitialFacts(d->kind);
    return initial&&MutateDamage41(z,initial->takeMultiplier,initial->fragileValue,initial->armor,initial->fragile);
}
bool SetNativeSourceZombieLevel41(Zombie* z,int value)
{
    if(!Authority(z)||!FusionUsesSource41Zombie(GetNativeSourceZombieData(z)->kind)||value<1||value>7158278)return false;
    GetNativeSourceZombieData(z)->sourceLevel41=value;return true;
}
bool SetNativeSourceTakeDamageMultiplier41(Zombie* z,float v)
{const auto* d=GetNativeSourceZombieData(z);return d&&MutateDamage41(z,v,d->sourceFragileValue41,d->sourceArmor41,d->sourceFragile41);}
bool SetNativeSourceFragileValue41(Zombie* z,float v)
{const auto* d=GetNativeSourceZombieData(z);return d&&MutateDamage41(z,d->sourceTakeDamageMultiplier41,v,d->sourceArmor41,d->sourceFragile41);}
bool SetNativeSourceArmor41(Zombie* z,float v)
{const auto* d=GetNativeSourceZombieData(z);return d&&MutateDamage41(z,d->sourceTakeDamageMultiplier41,d->sourceFragileValue41,v,d->sourceFragile41);}
bool ModifyNativeSourceZombieArmor41(Zombie*z,uint8_t key,float value,bool add,float limit)
{
 if((key!=2&&key!=3)||!Authority(z)||!NativeSourceDamage41WorldSupported(z->mBoard))return false;
 auto*d=GetNativeSourceZombieData(z);if(!d||!FusionUsesSource41Zombie(d->kind))return false;
 const float previous=key==2?d->sourceLevitationArmor41:d->sourceHypnoArmor41;
 float entry=0,total=0;if(!TrySourceZombieArmorEntry41(d->sourceArmor41,previous,value,add,limit,entry,total))return false;
 if(!SetNativeSourceArmor41(z,total))return false;
 d=GetNativeSourceZombieData(z);if(key==2)d->sourceLevitationArmor41=entry;else d->sourceHypnoArmor41=entry;return true;
}
bool ApplyNativeSourceFlyArmor41(Zombie*z){
 const auto*d=GetNativeSourceZombieData(z);if(!d||!FusionUsesSource41Zombie(d->kind))return false;if(d->sourceFlyArmor41)return true;
 if(!SetNativeSourceArmor41(z,(std::max)(0.f,d->sourceArmor41-200.f)))return false;GetNativeSourceZombieData(z)->sourceFlyArmor41=true;return true;
}
bool SetNativeSourceFragile41(Zombie* z,bool v)
{const auto* d=GetNativeSourceZombieData(z);return d&&MutateDamage41(z,d->sourceTakeDamageMultiplier41,d->sourceFragileValue41,d->sourceArmor41,v);}
bool TryGetNativeSourceTotalAllHealth41(const Zombie*z,int64_t&out)
{
 const auto*d=GetNativeSourceZombieData(z);if(!z||!d||!FusionUsesSource41Zombie(d->kind)||!NativeSourceDamage41WorldSupported(z->mBoard))return false;
 // The existing source315 six-vital snapshot uses these same three native
 // MAX mirrors. Each native I32 is sign-extended before the source I64 sum.
 out=int64_t(z->mBodyMaxHealth)+int64_t(z->mHelmMaxHealth)+int64_t(z->mShieldMaxHealth);return true;
}
bool CanApplyNativeSourceTypedDamage41(Zombie* z,int type,int raw,int report,bool fix)
{
    if(!Authority(z)||!NativeSourceDamage41WorldSupported(z->mBoard)||raw<0||!SourceTypedDamage315Supported(type)||
       (report!=-1&&!FusionFindPlant(report)))return false;
    const auto* d=GetNativeSourceZombieData(z);
    if(d->kind==247&&FusionUsesSource41Zombie(247))return CanApplyNativeVoodoo24741(z,type,raw,report,fix);
    if(NativeLegionFake41(z))return CanRetireNativeSourceZombie313(z,0);
    if(SourceLegionKind41(d->kind)&&FusionUsesSource41Zombie(d->kind))fix=false;
    if(d->kind==250&&FusionUsesSource41Zombie(250)&&IsNativeSourcePortalBalloon250Fake41(z))return true;
    if(d->kind==54&&FusionUsesSource41Zombie(54))return CanApplyNativeTrainingDummy54Damage(z,type,raw,report,fix);
    if(d->kind==132&&FusionUsesSource41Zombie(132)&&!z->mMindControlled)return true;
    bool swordImmune=false;if(!NativeSword244DamageInput41(z,type,fix,swordImmune))return false;if(swordImmune)return true;
    if(d->kind==230&&FusionUsesSource41Zombie(230)){if(GetNativeFusionZombieStatus(z)==43)return true;fix=false;}
    int ownRaw=raw;if(FusionUsesSource41Zombie(d->kind)&&!CanApplyNativeSourceInstead41(z,raw,ownRaw))return false;raw=ownRaw;
    if(d->kind==241&&FusionUsesSource41Zombie(241)){int transformed=0;bool immune=false;if(!NativeGarg41RawDamage(z,raw,fix,transformed,immune))return false;if(immune)return true;}
    bool bossImmune=false;if(!SourceBossDamageGate41(z,bossImmune))return false;if(bossImmune)return true;
    // ElitePaper.TakeDamage6891B0 changes only damageMaker=self and type0 in4;
    // actual disassembly preserves incoming reportType and fix stack arguments.
    type=SourceProtectedPaperType41(z,type);
    if(type==2&&FusionUsesSource41Zombie(d->kind))
    {FusionSource41ArmorFacts f;if(!QueryNativeSource41ArmorFacts(z,f)||(!f.secondPresent&&!GetNativeColdPolicy(z).coldImplemented))return false;}
    if(SourceTypedDamage315ColdBeforeArmor(type)&&HasNativeSource41Controls(z)&&!GetNativeColdPolicy(z).coldImplemented)return false;
    // Reserve the possible source Die2 closure before calculator RNG or any
    // armor callback. Money overrides the complete pipeline and never uses it.
    if(type==11&&raw>0&&!IsFusionSummon269Money(d->kind)&&!CanRetireNativeSourceZombie313(z,2))return false;
    if(!FusionUsesSource41Zombie(d->kind))return true; // Existing admitted2.3 virtual bridge remains authoritative.
    // Money.TakeDamage6A9D70 overrides the complete pipeline: INT32 subtraction,
    // brightness=.3, virtual UpdateHealthText; no calculator, armor or crit RNG.
    if(IsFusionSummon269Money(d->kind))return NativeSourceDamage41WorldSupported(z->mBoard);
    if(FusionSourceGargFamily41Kind(d->kind)){int transformed=0;bool immune=false;if(!NativeGarg41RawDamage(z,raw,fix,transformed,immune))return false;if(immune)return true;raw=transformed;}
    if(d->kind==129){int preview=0;return ResolveNativeSourceNut129Damage41(z,false,preview);}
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
static bool CanApplyNativeSourceType12Picture315(Zombie* z,int damage,std::string* error,int report,bool fix)
{
    if(!Authority(z)||damage<0||(report!=-1&&!FusionFindPlant(report))){if(error)*error="Source Charred requires an authoritative ordinary source world.";return false;}
    if(const auto* d=GetNativeSourceZombieData(z);d&&(d->kind==222||d->kind==218||d->kind==219||d->kind==220||d->kind==221||d->kind==224))return true;
    if(FusionBoss361Kind(GetNativeSourceZombieData(z)->kind))return true;
    if(UsesNativeHeavyCharred313B(z))return CanApplyNativeHeavyCharred313B(z,damage,fix,error);
    // Validate the exact current picture before any shield/armor callback. A
    // status/flag that excludes standalone art still permits genuine Die2.
    SourceCharred311Birth birth;bool visual=false;
    if(!Capture(z,birth,visual,error))return false;
    int resolved=0;
    const auto* d=GetNativeSourceZombieData(z);
    if(!SourceCharred315Direct(d->health,z->mHelmHealth,damage,kFusionZombieSourcePreset)&&
       !(FusionUsesSource41Zombie(d->kind)?ResolveDamage41(z,damage,fix,report,resolved,false):ResolveNativeSourceBaseDamage315(z,damage,fix,resolved,report)))return false;
    return !visual||EnsureNativeSourceAnimated317(z->mBoard,birth.variant,1,error);
}
bool CanApplyNativeSourceCharred315(Zombie* z,int damage,std::string* error,int report,bool fix)
{
    if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==250&&FusionUsesSource41Zombie(250)&&IsNativeSourcePortalBalloon250Fake41(z))return true;
    if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==54&&FusionUsesSource41Zombie(54))return CanApplyNativeSourceTypedDamage41(z,12,damage,report,fix);
    if(NativeSnowBroad41CharredNoPicture(z)||NativeNutExtra41CharredNoPicture(z))return CanApplyNativeSourceTypedDamage41(z,12,damage,report,fix);
    const auto* d=GetNativeSourceZombieData(z);
    if(d&&FusionUsesSource41Zombie(d->kind)&&
       (SourceLegionKind41(d->kind)||SourceMaxDamage14Npc41(d->kind)||d->kind==219||SourcePaperCharredRedirect41(z)))
        return CanApplyNativeSourceTypedDamage41(z,10,damage,report,fix);
    return CanApplyNativeSourceType12Picture315(z,damage,error,report,fix);
}
bool ApplyNativeSourceCharred315(Zombie* z,int damage,int report,bool fix)
{
    if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==250&&FusionUsesSource41Zombie(250)&&IsNativeSourcePortalBalloon250Fake41(z))return true;
    if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==54&&FusionUsesSource41Zombie(54))return ApplyNativeSourceTypedDamage41(z,12,damage,report,fix);
    if(NativeSnowBroad41CharredNoPicture(z)||NativeNutExtra41CharredNoPicture(z))return ApplyNativeSourceTypedDamage41(z,12,damage,report,fix);
    const auto* maxSource=GetNativeSourceZombieData(z);
    // Source68C520 virtual Charred defaults to10; Type14 is retained by callers
    // using the typed API directly. It never substitutes a burned picture.
    if(maxSource&&FusionUsesSource41Zombie(maxSource->kind)&&(SourceLegionKind41(maxSource->kind)||SourceMaxDamage14Npc41(maxSource->kind)||maxSource->kind==219))
        return ApplyNativeSourceTypedDamage41(z,10,damage,report,fix);
    if(SourcePaperCharredRedirect41(z))return ApplyNativeSourceTypedDamage41(z,10,damage,report,fix);
    if(GetNativeSourceZombieData(z)&&GetNativeSourceZombieData(z)->kind==222)return ApplyNativeSourceTypedDamage313(z,10,damage,fix,report);
    if(!CanApplyNativeSourceCharred315(z,damage,nullptr,report,fix))return false;
    if(FusionBoss361Kind(GetNativeSourceZombieData(z)->kind))return ApplyNativeSourceTypedDamage313(z,4,damage,fix,report);
    if(ApplyNativeExtended347Charred(z,damage,fix))return true;
    if(UsesNativeHeavyCharred313B(z))return ApplyNativeHeavyCharred313B(z,damage,fix);
    const auto* d=GetNativeSourceZombieData(z);
    if(SourceCharred315Direct(d->health,z->mHelmHealth,damage,kFusionZombieSourcePreset))return Terminal(z);
    return ApplyNativeSourceTypedDamage313(z,12,damage,fix,report);
}
bool ApplyNativeSourceTypedDamage313(Zombie* z,int sourceType,int raw,bool fix,int sourceReportType)
{
    if(!Authority(z)||raw<0||!SourceTypedDamage315Supported(sourceType))return false;
    if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==247&&FusionUsesSource41Zombie(247))return ApplyNativeVoodoo24741(z,sourceType,raw,sourceReportType,fix);
    if(NativeLegionFake41(z)){z->mJustGotShotCounter=20;return RetireNativeSourceZombie313(z,0);}
    if(SourceLegionKind41(GetNativeSourceZombieData(z)->kind)&&FusionUsesSource41Zombie(GetNativeSourceZombieData(z)->kind))fix=false;
    if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==250&&FusionUsesSource41Zombie(250)&&IsNativeSourcePortalBalloon250Fake41(z))return true;
    if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==54&&FusionUsesSource41Zombie(54))return ApplyNativeTrainingDummy54Damage(z,sourceType,raw,sourceReportType,fix);
    if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==132&&FusionUsesSource41Zombie(132)){
        if(!z->mMindControlled){z->mJustGotShotCounter=20;return true;}
    }
    bool swordImmune=false;if(!NativeSword244DamageInput41(z,sourceType,fix,swordImmune))return false;if(swordImmune)return true;
    if(GetNativeSourceZombieData(z)->kind==230&&FusionUsesSource41Zombie(230)){if(GetNativeFusionZombieStatus(z)==43)return true;fix=false;}
    int ownRaw=raw;bool insteadOwnerRetired=false;
    if(FusionUsesSource41Zombie(GetNativeSourceZombieData(z)->kind)&&!ApplyNativeSourceInstead41(z,raw,ownRaw,insteadOwnerRetired))return false;
    if(insteadOwnerRetired)return true;raw=ownRaw;
    if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==241&&FusionUsesSource41Zombie(241)){int transformed=0;bool immune=false;if(!NativeGarg41RawDamage(z,raw,fix,transformed,immune))return false;if(immune)return true;}
    bool bossImmune=false;if(!SourceBossDamageGate41(z,bossImmune))return false;if(bossImmune)return true;
    if(GetNativeSourceZombieData(z)->kind==259&&!ApplyNativeSourceEndoflame259Recoil(z,raw))return false;
    if((GetNativeSourceZombieData(z)->kind==62||GetNativeSourceZombieData(z)->kind==67)&&FusionUsesSource41Zombie(GetNativeSourceZombieData(z)->kind)&&RandRangeInt(0,2)==0)return true; // Actual MiniSnowMonster/MiniSandMonster.TakeDamage one-in-three dodge.
    sourceType=SourceProtectedPaperType41(z,sourceType);
    if(sourceType==12&&!NativeSnowBroad41CharredNoPicture(z)&&!NativeNutExtra41CharredNoPicture(z)&&!CanApplyNativeSourceType12Picture315(z,raw,nullptr,sourceReportType,fix))return false;
    if(GetNativeSourceZombieData(z)->kind==261&&FusionUsesSource41Zombie(261))fix=false;
    int filtered=raw;
    if(GetNativeSourceZombieData(z)->kind==235&&FusionUsesSource41Zombie(235)&&!NativeRemaining6RawDamage41(z,raw,filtered))return false;
    if(FilterNativeJackbox309Damage(z,raw,filtered)&&filtered==0)return true;
    if(GetNativeSourceZombieData(z)->kind==222&&!FusionUsesSource41Zombie(222))filtered=(std::min)(5000,filtered);
    int remaining=0;
    const auto* typedSource=GetNativeSourceZombieData(z);
    const bool sourceMax=typedSource&&FusionUsesSource41Zombie(typedSource->kind)&&(SourceMaxDamage14Npc41(typedSource->kind)||typedSource->kind==219);
    if(sourceMax)
    {
        const auto* state=GetNativeExtendedZombie313(z);
        // UltimateKirov.GetDamage6FAE00 returns1 immediately in25, before RNG.
        if(typedSource->kind==221&&state&&state->sourceStatus==25)remaining=1;
        else if(!ResolveNativeSourceBaseDamage315(z,filtered,fix,remaining,sourceReportType))return false;
        // Source68C660 caps ONLY damageType14 AFTER the full base calculator.
        if(sourceType==14&&typedSource->kind!=219)remaining=(std::min)(remaining,5000);
    }
    else if(typedSource&&FusionExtendedZombie347Kind(typedSource->kind))
    {if(!ResolveNativeExtended347Damage(z,filtered,fix,remaining,sourceReportType))return false;}
    else if(!ResolveNativeSourceBaseDamage315(z,filtered,fix,remaining,sourceReportType))return false;
    remaining=ResolveNativeHeavyDamage313B(z,remaining);
    if(const auto* d=GetNativeSourceZombieData(z);d&&!sourceMax&&FindFusionExtendedZombie313Profile(d->kind))
        if(!TryCapFusionExtendedZombie313Damage(d->kind,remaining,remaining))return false;
    // Paper203 inherits Elite.TakeDamage/BodyTakeDamage exactly. Use this same
    // typed315 pipeline and its real Heavy armor/body callbacks, so Type14 and
    // strict-before-shield Type11 do not fall through the older Gold planner.
    const bool sourcePaper203=typedSource&&typedSource->kind==203&&FusionUsesSource41Zombie(203);
    if(remaining==0)return true; // Actual GetDamage==0 returns before OnTakeDamage/ApplyDamage/event.
    // SourceTakeDamage712250 calls OnTakeDamage70E810 after GetDamage,
    // before virtual ApplyDamage/armor. This counter is an accepted source effect.
    {auto* app=z->mApp;auto* board=z->mBoard;const uint32_t uid=board->mZombies.DataArrayGetID(z);
     const uint64_t serial=GetNativeContextLifetimeSerial41(board);const auto epoch=GetNativeContext(board)->epoch;
     NativeSourceFireFly41TakingDamage(z);
     if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial)return true;
     const auto*c=GetNativeContext(board);if(!c||c->epoch!=epoch)return true;
     z=board->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead)return true;}
    SourceZombieDamageEvent315Scope damageEvent(z,sourceReportType,int64_t(remaining),sourceType);
    if(!sourcePaper203&&ApplyNativeHeavyTakeDamage313B(z,remaining,sourceType))return true;
    auto* app=z->mApp;auto* board=z->mBoard;const uint32_t uid=board->mZombies.DataArrayGetID(z);
    const uint64_t lifetime=GetNativeContextLifetimeSerial41(board);const uint32_t epoch=GetNativeContext(board)->epoch;
    const auto live=[&]() -> Zombie* {if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=lifetime)return nullptr;
        const auto* c=GetNativeContext(board);return c&&c->epoch==epoch?board->mZombies.DataArrayTryToGet(uid):nullptr;};
    // Actual source case11 tests resolved GetDamage against body+FIRST armor
    // before touching second armor. Die2 is the canonical virtual lifecycle;
    // it does not create a Charred picture or substitute a native damage flag.
    if(sourceType==11&&SourceType11Crush315(GetNativeSourceZombieData(z)->health,z->mHelmHealth,remaining))
        return RetireNativeSourceZombie313(z,2);
    bool ice2Cold=false;
    if(sourceType==2)
    {
        bool second=z->mShieldType!=SHIELDTYPE_NONE;
        if(FusionUsesSource41Zombie(typedSource->kind))
        {FusionSource41ArmorFacts f;if(!QueryNativeSource41ArmorFacts(z,f))return false;second=f.secondPresent;}
        ice2Cold=!second; // Source702FB0 case2 tests the object BEFORE damage, not shield overflow.
    }
    if(ice2Cold||(SourceTypedDamage315ColdBeforeArmor(sourceType)&&((typedSource->kind==240&&FusionUsesSource41Zombie(240)?remaining:raw)!=0||sourceType==5)))
    {
        if(FusionUsesSource41Zombie(typedSource->kind))
        {if(!ApplyNativeColdSlowFor41(z,kFusionColdSlowTicks,0,true))return false;}
        else ApplyNativeColdSlow(z);
        z=live();if(!z||z->mDead)return true;
    }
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
    if(sourceType==12&&!NativeSnowBroad41CharredNoPicture(z)&&!NativeNutExtra41CharredNoPicture(z)&&SourceType12Charred315(d->health,remaining))return Terminal(z);
    z->TakeBodyDamage(remaining,0U);return true;
}
bool CanApplyNativeJackbox309Charred(Zombie* z,int damage,std::string* error)
{return CanApplyNativeSourceCharred315(z,damage,error);}
bool ApplyNativeJackbox309Charred(Zombie* z,int damage)
{return ApplyNativeSourceCharred315(z,damage);}
}
