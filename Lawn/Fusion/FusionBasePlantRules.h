#ifndef LAWN_FUSION_BASE_PLANT_RULES_H
#define LAWN_FUSION_BASE_PLANT_RULES_H

#include <cstdint>

namespace LawnFusion
{
struct FusionShooterTimingProfile;
// Exact ordinary BucketPlant root cohort; source admission stays at the caller.
inline bool FusionSource41BucketPlant(uint16_t kind)
{return (kind>=212&&kind<=216)||kind==224||kind==225;}
struct FusionFumeProfile
{
    uint16_t kind;
    int coldLevelsAfterDamage;
    bool hypnotize;
};
inline bool SourceDerivedFume41Kind(uint16_t k){return k==1498||k==1193||k==1291||k==1362||k==1393||k==1395||k==1428||k==1492;}
const FusionShooterTimingProfile* FindSourceDerivedFume41Timing(uint16_t kind,bool alternate=false);
const FusionFumeProfile* FindFusionFumeProfile(uint16_t kind);
// Exact shared SmallPuff class cohort; caller owns source41 admission.
bool FusionSource41SmallPuffPlant(uint16_t kind);
bool FusionSource41SmallPuffWaterPlant(uint16_t kind);
// Existing6/7 keep their original registered rows/precision. New audited Fume
// rows are shared with the global timing lookup by Root's family delegation.
const FusionShooterTimingProfile* FindFusionBaseTimingProfile(uint16_t kind);
bool TryGetFusionHypnoFumeThreshold(float health,int maximumHealth,int firstArmor,int maximumFirstArmor,
    uint8_t colorMask,float& threshold);
constexpr int kFusionChomperDigestTicks = 3000;
constexpr float kFusionPuffPixelsPerTick = 3.2f;
constexpr double kFusionBasePixelsX = 72.0 / 1.35;
constexpr double kFusionBasePixelsY = 100.0 / 1.67;

// Explicit source4.1 per-hit behavior; default false preserves231 callers.
enum class FusionFumeMultiplier41 { One,FirstArmorObjectTriple,IronDouble };
bool TryGetFusionFumeEffect41(uint16_t kind,uint16_t& sourceFx);
struct FusionFumeHitPolicy41 {
    int damageType=1,coldLevelsAfterDamage=0;
    bool addPoisonAfterDamage=false;
    FusionFumeMultiplier41 multiplier=FusionFumeMultiplier41::One;
};
bool TryGetFusionFumeHitPolicy41(uint16_t kind,FusionFumeHitPolicy41& out,bool source41=false);
bool FusionZombieWithIron41(uint16_t kind,int firstArmorType,int secondArmorType);
bool TryGetFusionFumeDamage41(const FusionFumeHitPolicy41&,int raw,uint16_t zombieKind,
    int firstArmorType,int secondArmorType,bool firstArmorObject,int& out);
// Scoped to kinds using the ordinary Plant.SearchUniqueZombie path and a
// false KelpPlants category; source-only44 and beforeDying semantics stay explicit.
bool FusionFumeOrdinaryTarget41(int status,bool sameRow,bool mindControlled,double deltaX,double range,bool acquisition=false);

struct FusionChomperTiming
{
    int bite = 0, chew = 0, biteEnd = 0, swallow = 0;
};
bool TryGetFusionChomperTiming(float speed, FusionChomperTiming& result);
bool TryGetFusionBaseShotCounter(uint16_t kind, float speed, int& counter);
float FusionBaseShootDuration(uint16_t kind, float speed);
// Acquisition uses source Shadow points and strict bounds; Fume's event uses
// inclusive bounds. These are independent of a native zombie's body rectangle.
bool FusionBaseCanAcquire(uint16_t kind, int sourceStatus, bool sameRow,
    bool mindControlled, bool beforeDying, double deltaX);
bool FusionPlantSearchUniqueZombieAllowed(int sourceStatus, bool mindControlled, bool beforeDying);
bool FusionFumeCanHit(int sourceStatus, bool sameRow,
    bool mindControlled, bool beforeDying, double deltaX);
bool FusionChomperCanAcquire(int sourceStatus, bool sameRow,
    bool mindControlled, bool beforeDying);

struct FusionBaseRect { double x = 0, y = 0, width = 0, height = 0; };
bool TryMakeFusionChomperRect(double shadowX, double shadowY, FusionBaseRect& result);
bool TryMakeFusionPuffRect(double centerX, double centerY, FusionBaseRect& result);
bool FusionPuffLifetimeExpired(int ageTicks);
}
#endif
