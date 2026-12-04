#include "FusionColdRules.h"
#include "FusionZombieControl41.h"
#include "FusionBasePlantRules.h"
#include <limits>
#include <algorithm>
#include <cmath>

namespace LawnFusion
{
namespace
{
constexpr FusionColdProjectileProfile profiles[] = {{15,10,1,false},{18,5,3,true},{21,10,1,false},{24,5,3,true},{97,20,1,false,2},{101,10,1,false}};
constexpr FusionColdContactProfile contactProfiles[]={{1036,-.0028865205,.227090355,.48337584,.557946645,400}};
bool SourceTicks41(int ticks,float factor,int limit,int& out)
{
    const double scaled=double(ticks)*factor;
    if(!std::isfinite(factor)||(factor!=1.f&&factor!=.5f)||!std::isfinite(scaled)||scaled<=0||scaled>limit)return false;
    out=int(std::ceil(scaled-1e-5));return true;
}
bool Valid(const FusionColdState& state,FusionColdSimulation simulation=FusionColdSimulation::Reference231)
{
    return FusionColdStateValid(state.level,state.threshold,state.chilledTicks,state.frozenTicks,simulation);
}
}
const FusionColdProjectileProfile* FindFusionColdProjectileProfile(uint16_t kind)
{
    for (const auto& profile : profiles) if (profile.kind == kind) return &profile;
    return nullptr;
}
const FusionColdContactProfile* FindFusionColdContactProfile(uint16_t kind)
{
    for (const auto& profile:contactProfiles) if (profile.kind==kind) return &profile;
    return nullptr;
}
bool FusionColdContactCanTrigger(uint16_t kind,int status,bool sameRow,bool mindControlled,bool beforeDying,int frozen)
{
    return FindFusionColdContactProfile(kind) && sameRow && frozen==0 &&
        FusionPlantSearchUniqueZombieAllowed(status,mindControlled,beforeDying);
}
bool FusionColdBurstCanDamage(int status,bool controlled,int rowDelta,int maximumRowDelta)
{
    if (controlled || maximumRowDelta<0 || rowDelta < -maximumRowDelta || rowDelta>maximumRowDelta || status<0) return false;
    switch (status)
    {
    case 1: case 7: case 10: case 12: case 16: case 20: case 21: case 22: case 23: case 24: return false;
    default: return true;
    }
}
FusionColdPolicy GetFusionColdPolicy41(uint16_t kind)
{return GetFusionColdPolicy41(kind,-1,false);}
FusionColdPolicy GetFusionColdPolicy41(uint16_t kind,int status,bool beforeDying)
{
    const auto cold=FusionZombieControlPolicy41(kind,FusionControlOperation41::SetCold);
    const auto freeze=FusionZombieControlPolicy41(kind,FusionControlOperation41::SetFreeze);
    FusionColdPolicy p{FusionColdSimulation::Source41,cold==FusionControlVirtual41::PositiveLevel,
        freeze==FusionControlVirtual41::PositiveLevel,cold!=FusionControlVirtual41::Held,
        freeze!=FusionControlVirtual41::Held,cold==FusionControlVirtual41::Empty,freeze==FusionControlVirtual41::Empty};
    // Effective4.1 virtual methods, grouped by the real shared RVA.
    // These finite receiver families used to retain a Held marker in the raw
    // multi-operation table. Their concrete Cold/Freeze methods are now bound;
    // no other operation or actor admission is changed here.
    switch(kind){
    case 28:case 43:case 44:case 46:case 97:case 98:case 203:case 212:
    case 216:case 333:case 334:case 335:p.coldImplemented=true;break;
    }
    switch(kind){
    case 15:case 24:case 25:case 26:case 28:case 29:case 30:case 32:case 34:case 37:
    case 43:case 44:case 46:case 97:case 98:case 119:case 203:case 205:case 206:
    case 209:case 212:case 213:case 216:case 221:case 235:case 242:case 255:
    case 300:case 301:case 302:case 324:case 325:case 326:case 333:case 334:case 335:
        p.freezeImplemented=true;break;
    }
    if(kind==216||kind>=333&&kind<=335)p.coldForwardsFromFreeze=true; //684EE0.
    if(kind==97||kind==98){ //6B9180/6B91A0: !=0, distinct from Snow's >0.
        p.coldRequiresPositiveLevel=p.freezeRequiresPositiveLevel=false;
        p.coldRequiresNonzeroLevel=p.freezeRequiresNonzeroLevel=true;
    }
    if(kind==43||kind==212)p.coldDurationFactor=p.freezeDurationFactor=.5f; //6C37A0/6C37C0.
    if(status<0)return p; // Static capability callers have not bound a native pose/status.
    if(kind==28&&status==12)p.coldNoop=p.freezeNoop=true; //6A9090/6A90B0.
    if((kind==44||kind==46)&&status!=0)p.coldNoop=true; //72D770.
    if((kind==44||kind==46||kind==221)&&status!=0)p.freezeNoop=true; //6FAE90.
    if((kind==15||kind==203||kind==223||kind==242||kind>=300&&kind<=302)&&status==5)p.freezeNoop=true; //689190/6ABA40.
    if(kind==213&&status==16)p.freezeNoop=true; //6AAB60.
    if(kind==25||kind==29||kind==119||kind==250){ //674F80.
        if(status==10)p.freezeRoute=FusionColdFreezeRoute41::ColdPlusTenSeconds;
    }else if(kind==37||kind==235){ //697050.
        if(status!=0)p.freezeRoute=FusionColdFreezeRoute41::ColdPlusTenSeconds;
    }else if(kind==26||kind==205||kind==206)p.freezeRoute=FusionColdFreezeRoute41::ColdPlusTenSeconds; //6A0E40.
    else if(kind==32||kind==34||kind==209||kind>=324&&kind<=326){ //69A6D0.
        if(status!=0||beforeDying)p.freezeRoute=FusionColdFreezeRoute41::ColdFifteenSeconds;
    }
    // Only a call reaching base Zombie.SetFreeze7108D0 has these guards.
    // Overrides above may deliberately route status1/12/13 straight to Cold.
    if(p.freezeRoute==FusionColdFreezeRoute41::Freeze){
        if(status==1||status==12||status==13)p.freezeNoop=true;
        else if(status==3||status==9||status==10||status==16)p.freezeRoute=FusionColdFreezeRoute41::ColdTenSeconds;
    }
    return p;
}
FusionColdPolicy BindFusionColdWorld41(FusionColdPolicy policy,bool aura222,bool ultiEmbered,bool star17First)
{
    if(policy.simulation!=FusionColdSimulation::Source41)return policy;
    if(aura222){policy.coldNoop=true;if(policy.freezeRoute==FusionColdFreezeRoute41::Freeze)policy.freezeNoop=true;}
    policy.freezeUltiEmbered=ultiEmbered;policy.freezeStar17First=star17First;return policy;
}
bool FusionColdAura222Touches41(int row,float x,float y,int auraRow,float ax,float ay)
{
    if(row<0||auraRow<0||int64_t(row)-auraRow>2||int64_t(auraRow)-row>2||
       !std::isfinite(x)||!std::isfinite(y)||!std::isfinite(ax)||!std::isfinite(ay))return false;
    const float dx=x-ax,dy=y-ay;return std::sqrt(dx*dx+dy*dy)<4.f;
}
bool FusionColdVirtualCallAllowed(const FusionColdPolicy& policy,bool freeze,int sourceControlLevel)
{
    if(policy.simulation==FusionColdSimulation::Reference231)return true;
    if(policy.simulation!=FusionColdSimulation::Source41)return false;
    return (freeze?policy.freezeImplemented:policy.coldImplemented)&&
        !(freeze?policy.freezeNoop:policy.coldNoop)&&
        (!(freeze?policy.freezeRequiresPositiveLevel:policy.coldRequiresPositiveLevel)||sourceControlLevel>0)&&
        (!(freeze?policy.freezeRequiresNonzeroLevel:policy.coldRequiresNonzeroLevel)||sourceControlLevel!=0);
}
bool FusionColdStateValid(int level,int threshold,int chilled,int frozen,FusionColdSimulation simulation)
{
    const int cap=simulation==FusionColdSimulation::Source41?1000:400;
    if(simulation!=FusionColdSimulation::Reference231&&simulation!=FusionColdSimulation::Source41)return false;
    // Source4.1 AddfreezeLevel advances100 at a time, including rejected virtual
    // Freeze calls; a frozen actor continues accumulating level without reset.
    return level>=0&&threshold>=100&&threshold<=cap&&threshold%100==0&&
        chilled>=0&&chilled<=FusionColdSlowLimit(simulation)&&frozen>=0&&frozen<=FusionColdFreezeLimit(simulation);
}
namespace {
bool SetCold41(const FusionColdState& before,FusionColdState& after,
    const FusionColdPolicy& policy,int sourceControlLevel,int ticks,bool fromFreeze)
{
    if(!Valid(before,policy.simulation)||ticks<=0||ticks>(fromFreeze?FusionColdSlowLimit(policy.simulation):FusionColdSlowRequestLimit(policy.simulation))||
        (policy.simulation==FusionColdSimulation::Source41&&!policy.coldImplemented))return false;
    auto next=before;
    if(FusionColdVirtualCallAllowed(policy,false,sourceControlLevel)){
        int actual=ticks;
        if(policy.simulation==FusionColdSimulation::Source41&&!SourceTicks41(ticks,policy.coldDurationFactor,FusionColdSlowLimit(policy.simulation),actual))return false;
        next.chilledTicks=policy.simulation==FusionColdSimulation::Source41?(std::max)(before.chilledTicks,actual):actual;
    }
    after=next;
    return true;
}
 }
bool TrySetFusionColdSlow(const FusionColdState& before,FusionColdState& after,
    const FusionColdPolicy& policy,int sourceControlLevel,int ticks)
{return SetCold41(before,after,policy,sourceControlLevel,ticks,false);}
bool TrySetFusionColdFreeze(const FusionColdState& before,int ticks,FusionColdState& after,
    const FusionColdPolicy& policy,int sourceControlLevel)
{
    if(!Valid(before,policy.simulation)||ticks<=0||ticks>FusionColdFreezeRequestLimit(policy.simulation)||
        (policy.simulation==FusionColdSimulation::Source41&&!policy.freezeImplemented))return false;
    auto next=before;
    if(FusionColdVirtualCallAllowed(policy,true,sourceControlLevel))
    {
        if(policy.simulation==FusionColdSimulation::Source41)
        {
            if(policy.freezeDurationFactor!=1.f&&policy.freezeDurationFactor!=.5f)return false;
            float projected=float(ticks)*policy.freezeDurationFactor;
            if(policy.freezeRoute==FusionColdFreezeRoute41::Freeze){
                // TravelAdvanced1011 is proven absent in the supported world.
                if(policy.freezeUltiEmbered)projected*=1.25f;
                if(policy.freezeStar17First)projected*=1.1f;
            }
            if(!std::isfinite(projected)||projected<=0||projected>FusionColdFreezeLimit(policy.simulation))return false;
            const int actual=int(std::ceil(double(projected)-1e-5));
            if(policy.freezeRoute!=FusionColdFreezeRoute41::Freeze){
                int coldTicks=0;
                switch(policy.freezeRoute){
                case FusionColdFreezeRoute41::ColdPlusTenSeconds:coldTicks=actual+kFusionColdSlowTicks;break;
                case FusionColdFreezeRoute41::ColdTenSeconds:coldTicks=kFusionColdSlowTicks;break;
                case FusionColdFreezeRoute41::ColdFifteenSeconds:coldTicks=1500;break;
                default:return false;
                }
                // The override calls virtual SetCold(level0,fromFreeze=true).
                return SetCold41(before,after,policy,0,coldTicks,true);
            }
            next.frozenTicks=(std::max)(before.frozenTicks,actual);
            // Base Freeze calls the independent virtual Cold override, also
            // on refresh. Its duration may be transformed/suppressed separately.
            if(!SetCold41(next,next,policy,0,kFusionColdSlowTicks+actual,true))return false;
        }
        else if(before.frozenTicks==0)
        {
            next.frozenTicks=ticks;
            next.chilledTicks=kFusionColdSlowTicks+ticks;
        }
        else if(ticks>next.frozenTicks)next.frozenTicks=ticks;
    }
    after=next;
    return true;
}
bool TryAddFusionColdLevels(const FusionColdState& before,int amount,FusionColdState& after,
    const FusionColdPolicy& policy,int sourceForce)
{
    if(!Valid(before,policy.simulation)||amount<=0||before.level>(std::numeric_limits<int>::max)()-amount)return false;
    auto next=before;
    next.level+=amount;
    // Source4.1 +0x114 is freezeSpeed (1 unfrozen, 0 frozen), not a timer.
    // Its !=0 test maps to the native remaining-freeze counter being zero.
    if(next.frozenTicks==0&&next.level>=next.threshold)
    {
        next.level=0;
        const int cap=policy.simulation==FusionColdSimulation::Source41?1000:400;
        if(next.threshold<cap)next.threshold+=100;
        if(!TrySetFusionColdFreeze(next,kFusionColdFreezeTicks,next,policy,sourceForce))return false;
    }
    after=next;
    return true;
}
bool TryGetFusionColdHitDamage(uint16_t kind,int baseDamage,bool actuallyFrozen,int& damage)
{
    const auto* profile=FindFusionColdProjectileProfile(kind);
    if(!profile||baseDamage<=0)return false;
    const int multiplier=profile->baseDamageMultiplier*(actuallyFrozen?4:1);
    if(baseDamage>(std::numeric_limits<int>::max)()/multiplier)return false;
    damage=baseDamage*multiplier;
    return true;
}
bool TryPrepareFusionColdHit(uint16_t kind,const FusionColdState& before,
    int baseDamage,FusionColdState& after,int& damage,const FusionColdPolicy& policy,int sourceForce)
{
    const auto* profile=FindFusionColdProjectileProfile(kind);
    FusionColdState next;
    int resolved=0;
    if(!profile||!TryAddFusionColdLevels(before,profile->levelPerHit,next,policy,sourceForce)||
        !TryGetFusionColdHitDamage(kind,baseDamage,next.frozenTicks>0,resolved))return false;
    after=next;
    damage=resolved;
    return true;
}
bool FusionColdDeliveryAppliesAfterShield(FusionColdDamageDelivery delivery, bool shieldPassed)
{
    switch (delivery)
    {
    case FusionColdDamageDelivery::Ice: return shieldPassed;
    case FusionColdDamageDelivery::IceAll:
    case FusionColdDamageDelivery::IceShieldless: return true;
    default: return false;
    }
}
bool FusionColdAppliesAfterShield(uint16_t kind, bool shieldPassed)
{
    // WinterMelon applies IceAll through shields, while its accumulation is
    // ordered separately by the primary/splash hit. It is not a Pea profile.
    if (kind == 60) return true;
    const auto* profile = FindFusionColdProjectileProfile(kind);
    return profile && (profile->coldThroughShield || shieldPassed);
}
bool TryEndFusionColdFreeze(const FusionColdState& before, FusionColdState& after,FusionColdSimulation simulation)
{
    if (!Valid(before,simulation)) return false;
    after = before;
    after.frozenTicks = 0;
    after.level = 0;
    return true;
}
bool TryGetFusionColdMuzzle(uint16_t kind, float& x, float& y)
{
    struct Muzzle { uint16_t kind; float x,y; };
    // ART109: actual prefab matrices plus callback's +.3sourceX, relativeShadow.
    constexpr Muzzle muzzles[] = {{1034,.667999977f,.66355f},{1105,.667999977f,.66355f},
        {1106,.6840998597f,.707249862f},{1035,.4695f,.0885f},{908,.48802f,.09911f}};
    for (const auto& muzzle : muzzles)
        if (muzzle.kind == kind) { x=muzzle.x; y=muzzle.y; return true; }
    return false;
}
}
