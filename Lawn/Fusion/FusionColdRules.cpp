#include "FusionColdRules.h"
#include "FusionZombieControl41.h"
#include "FusionBasePlantRules.h"
#include <limits>
#include <algorithm>

namespace LawnFusion
{
namespace
{
constexpr FusionColdProjectileProfile profiles[] = {{15,10,1,false},{18,5,3,true},{21,10,1,false},{24,5,3,true},{97,20,1,false,2},{101,10,1,false}};
constexpr FusionColdContactProfile contactProfiles[]={{1036,-.0028865205,.227090355,.48337584,.557946645,400}};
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
{
    const auto cold=FusionZombieControlPolicy41(kind,FusionControlOperation41::SetCold);
    const auto freeze=FusionZombieControlPolicy41(kind,FusionControlOperation41::SetFreeze);
    return {FusionColdSimulation::Source41,cold==FusionControlVirtual41::PositiveLevel,
        freeze==FusionControlVirtual41::PositiveLevel,cold!=FusionControlVirtual41::Held,
        freeze!=FusionControlVirtual41::Held,cold==FusionControlVirtual41::Empty,freeze==FusionControlVirtual41::Empty};
}
bool FusionColdVirtualCallAllowed(const FusionColdPolicy& policy,bool freeze,int sourceControlLevel)
{
    if(policy.simulation==FusionColdSimulation::Reference231)return true;
    if(policy.simulation!=FusionColdSimulation::Source41)return false;
    return (freeze?policy.freezeImplemented:policy.coldImplemented)&&
        !(freeze?policy.freezeNoop:policy.coldNoop)&&
        (!(freeze?policy.freezeRequiresPositiveLevel:policy.coldRequiresPositiveLevel)||sourceControlLevel>0);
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
bool TrySetFusionColdSlow(const FusionColdState& before,FusionColdState& after,
    const FusionColdPolicy& policy,int sourceControlLevel,int ticks)
{
    if(!Valid(before,policy.simulation)||ticks<=0||ticks>FusionColdSlowLimit(policy.simulation)||
        (policy.simulation==FusionColdSimulation::Source41&&!policy.coldImplemented))return false;
    auto next=before;
    if(FusionColdVirtualCallAllowed(policy,false,sourceControlLevel))
        next.chilledTicks=policy.simulation==FusionColdSimulation::Source41?(std::max)(before.chilledTicks,ticks):ticks;
    after=next;
    return true;
}
bool TrySetFusionColdFreeze(const FusionColdState& before,int ticks,FusionColdState& after,
    const FusionColdPolicy& policy,int sourceControlLevel)
{
    if(!Valid(before,policy.simulation)||ticks<=0||ticks>FusionColdFreezeLimit(policy.simulation)||
        (policy.simulation==FusionColdSimulation::Source41&&!policy.freezeImplemented))return false;
    auto next=before;
    if(FusionColdVirtualCallAllowed(policy,true,sourceControlLevel))
    {
        if(policy.simulation==FusionColdSimulation::Source41)
        {
            next.frozenTicks=(std::max)(before.frozenTicks,ticks);
            // Zombie.SetFreeze calls virtual SetCold(time+10,level0,true).
            // That independent callback can reject even an admitted Freeze.
            if(!TrySetFusionColdSlow(next,next,policy,0,kFusionColdSlowTicks+ticks))return false;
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
