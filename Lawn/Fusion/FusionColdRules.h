#ifndef LAWN_FUSION_COLD_RULES_H
#define LAWN_FUSION_COLD_RULES_H

#include <cstdint>

namespace LawnFusion
{
// Explicit damage delivery for non-projectile source callbacks. The default
// keeps the existing per-projectile policy; these values are not bullet IDs.
enum class FusionColdDamageDelivery : uint8_t { ProjectileProfile=0, Ice=2, IceAll=3, IceShieldless=5 };
bool FusionColdDeliveryAppliesAfterShield(FusionColdDamageDelivery delivery, bool shieldPassed);
constexpr int kFusionColdFreezeTicks = 400;
constexpr int kFusionColdSlowTicks = 1000;
constexpr int kFusionColdFrozenSlowTicks = 1400;
constexpr int kFusionColdMaximumFreezeTicks = 500; // IceDoom's source SetFreeze(5).
constexpr int kFusionColdMaximumSlowTicks = 1500;
constexpr int kFusionIceShroomFuseTicks = 151;
struct FusionColdState
{
    int level = 0, threshold = 100, chilledTicks = 0, frozenTicks = 0;
};
enum class FusionColdSimulation : uint8_t { Reference231=0, Source41=1 };
// IceCherry invokes actual SetFreeze(10), which invokes SetCold(time+10).
// Reference231 retains its established500/1500 validation domain.
constexpr int FusionColdFreezeLimit(FusionColdSimulation s){return s==FusionColdSimulation::Source41?1000:kFusionColdMaximumFreezeTicks;}
constexpr int FusionColdSlowLimit(FusionColdSimulation s){return s==FusionColdSimulation::Source41?2000:kFusionColdMaximumSlowTicks;}
// Per-target virtual callback policy. Levels/force are transient call arguments,
// distinct from the accumulated FusionColdState.level serialized on the actor.
struct FusionColdPolicy
{
    FusionColdSimulation simulation=FusionColdSimulation::Reference231;
    bool coldRequiresPositiveLevel=false,freezeRequiresPositiveLevel=false;
    // Per-operation dispatch only. Appended defaults retain reference callers.
    bool coldImplemented=true,freezeImplemented=true,coldNoop=false,freezeNoop=false;
};
FusionColdPolicy GetFusionColdPolicy41(uint16_t kind);
bool FusionColdVirtualCallAllowed(const FusionColdPolicy& policy,bool freeze,int sourceControlLevel);
struct FusionColdProjectileProfile
{
    uint16_t kind;
    int levelPerHit, maximumHits;
    bool coldThroughShield;
    int baseDamageMultiplier = 1;
};
struct FusionColdContactProfile
{
    uint16_t kind;
    double centerXFromShadow, centerYFromShadow, width, height;
    int freezeTicks;
};
const FusionColdContactProfile* FindFusionColdContactProfile(uint16_t kind);
bool FusionColdContactCanTrigger(uint16_t kind,int sourceStatus,bool sameRow,bool mindControlled,
    bool beforeDying,int frozenTicks);
bool FusionColdBurstCanDamage(int sourceStatus,bool mindControlled,int rowDelta,int maximumRowDelta);
const FusionColdProjectileProfile* FindFusionColdProjectileProfile(uint16_t kind);
bool FusionColdStateValid(int level, int threshold, int chilledTicks, int frozenTicks,
    FusionColdSimulation simulation=FusionColdSimulation::Reference231);
bool TrySetFusionColdFreeze(const FusionColdState& before, int ticks, FusionColdState& after,
    const FusionColdPolicy& policy={},int sourceControlLevel=0);
bool TrySetFusionColdSlow(const FusionColdState& before, FusionColdState& after,
    const FusionColdPolicy& policy={},int sourceControlLevel=0,int ticks=kFusionColdSlowTicks);
bool TryAddFusionColdLevels(const FusionColdState& before, int amount, FusionColdState& after,
    const FusionColdPolicy& policy={},int sourceForce=0);
bool TryGetFusionColdHitDamage(uint16_t projectileKind,int baseDamage,bool actuallyFrozen,int& damage);
bool TryPrepareFusionColdHit(uint16_t projectileKind, const FusionColdState& before,
    int baseDamage, FusionColdState& after, int& damage,const FusionColdPolicy& policy={},int sourceForce=0);
bool FusionColdAppliesAfterShield(uint16_t projectileKind, bool shieldPassed);
bool TryEndFusionColdFreeze(const FusionColdState& before, FusionColdState& after,
    FusionColdSimulation simulation=FusionColdSimulation::Reference231);
bool TryGetFusionColdMuzzle(uint16_t plantKind, float& sourceX, float& sourceY);
}
#endif
