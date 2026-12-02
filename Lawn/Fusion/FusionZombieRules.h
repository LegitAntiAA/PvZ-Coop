#ifndef LAWN_FUSION_ZOMBIE_RULES_H
#define LAWN_FUSION_ZOMBIE_RULES_H

#include <array>
#include <cstdint>

namespace LawnFusion
{
enum class MiasmaSourceLayer41:uint8_t {Zombie=0,Plant=1};
inline bool MiasmaSourceLayerValid41(MiasmaSourceLayer41 value)
{return value==MiasmaSourceLayer41::Zombie||value==MiasmaSourceLayer41::Plant;}
constexpr int kFusionZombieSourcePreset = 2;
constexpr float kFusionZombieMinimumOriginSpeed = .9f;
constexpr float kFusionZombieMaximumOriginSpeed = 1.8f;
constexpr float kFusionZombieWalk2Threshold = 1.35f;
constexpr float kFusionZombieAttackClipSeconds = 1.35f;
constexpr std::array<float,2> kFusionZombieAttackEvents = {.33333334f,1.1f};

struct FusionZombieProfile
{
    uint16_t kind;
    int maxHealth, firstArmor, secondArmor, biteDamage;
    bool nativeLocomotion=false,waterOnly=false,noAttack=false;
};
struct FusionZombieSpawn
{
    uint16_t kind = 0;
    int maxHealth = 0, firstArmor = 0, secondArmor = 0, biteDamage = 0;
    float originSpeed = 0;
    bool walk2 = false;
    bool operator==(const FusionZombieSpawn&) const = default;
};
// Source4.1 SnowNormalZombie family. Profiles are facts; carrier/admission is
// separately gated by the Root-owned complete4.1 cohort decision.
bool IsFusionSnowZombie41Kind(uint16_t kind);
bool FusionSourceBasic41Kind(uint16_t kind);
bool FusionSourceFootballClock41(uint16_t kind);
bool FusionSourceBlackFootball41Kind(uint16_t kind);
// Actual108-derived rapid shooter225 and BlackFootball306 share the same head clock.
bool FusionSourceRapidFootball41Kind(uint16_t kind);
bool FusionSourceIceZombie41Kind(uint16_t kind);
bool FusionSourceTimedBlast41Kind(uint16_t kind);
bool FusionSourceElephant41Kind(uint16_t kind);
bool FusionSourcePickaxe41Kind(uint16_t kind);
bool FusionSnowZombie41AppearanceValid(uint16_t kind,uint8_t appearance);
bool TryEncodeFusionSnowZombie41Appearance(uint16_t kind,uint8_t stage,bool outerHidden,uint8_t& appearance);
bool TryDecodeFusionSnowZombie41Appearance(uint16_t kind,uint8_t appearance,uint8_t& stage,bool& outerHidden);
struct FusionSnowArmorStep41
{
    int health=0,excess=0;
    uint8_t appearance=0;
    bool broken=false,fall=false;
};
bool TryStepFusionSnowZombie41Armor(uint16_t kind,int health,int maximum,int damage,
    uint8_t appearance,FusionSnowArmorStep41& output);
const FusionZombieProfile* FindFusionZombieProfile(uint16_t kind);
// Actual implemented native carrier registry, shared by pure readiness and the
// real typed factory. A staged profile without a carrier is not admission.
int GetNativeSourceZombieCarrier(uint16_t kind);
// Profiles include staged source families. Native creation must also pass its
// complete-family capability/resource/wire gate; a profile is not admission.
// The caller supplies one source RNG sample. No RNG or co-op scaling occurs here.
bool TryPrepareFusionZombieSpawn(uint16_t kind, int sourcePreset, float originSpeedDraw, FusionZombieSpawn& output);
bool TryGetFusionZombieStatusSpeedFactor(uint16_t kind, bool chilled, bool frozen, bool buttered,
    bool garlicWaiting, float& output);

// Positions come from the existing authoritative attack/attack2 animation.
// An end position at clipDuration and next-loop zero describe the same instant.
struct FusionZombieClipPosition { uint32_t loop = 0; float seconds = 0; };
// Counts callbacks in (previous,current]; repeated/paused spans emit none.
// The caller retains target/phase authority; this query owns no animation clock.
bool TryCountFusionZombieAttackEvents(uint16_t kind, FusionZombieClipPosition previous,
    FusionZombieClipPosition current, uint32_t& output);

struct FusionZombieHealthStep
{
    float health = 0;
    int integerHealthProjection = 0;
    bool deathDue = false;
    bool operator==(const FusionZombieHealthStep&) const = default;
};
// Zombie.FixedUpdate4.1 removes max(1,maxHP/270) per50Hz callback, then
// invokes Die in that SAME callback when HP<1. The authoritative native100Hz
// board-tick span is (previousNativeTick,currentNativeTick]; even completed
// ticks are source callbacks. No actor-local accumulator or clock is retained.
// Stop at the first death callback. Ordinary Zombie.Update0x180713FA0 also
// checks HP<1 every active update, including spans with no fixed callback.
// The caller owns the real death/lifecycle; deathDue includes either check.
bool TryStepFusionZombieHealth(uint16_t kind, float health, int maximumHealth, bool headless,
    int64_t previousNativeTick, int64_t currentNativeTick, FusionZombieHealthStep& output);
// Source BodyTakeDamage subtracts integer damage from the retained float HP.
// This is body arithmetic only, not armor, limb callbacks or a death transition.
bool TryApplyFusionZombieBodyDamage(uint16_t kind, float health, int damage, float& remainingHealth, int& integerHealthProjection);
// BodyTakeDamage0x180380280: arm compares HP < float(unchecked(max*2))/3f;
// head compares HP < float(max)/3f. Equality retains the corresponding part.
// Positive I32 max is required; source's unchecked doubling wraps deliberately.
// Unknown kinds/invalid max leave both outputs unchanged.
bool TryGetFusionZombieLimbThresholds(uint16_t kind, int maximumHealth, float& arm, float& head);

// BeSmall halves float HP while flooring the independent integer maximum.
// Repeated admitted halves can therefore retain a fraction above that maximum.
bool FusionZombieHealthFitsMaximum(float health, int maximumHealth, bool sourceOverheal=false);
struct FusionZombieShrinkHealth
{
    float health=0;
    int maximumHealth=0, livenessHealth=0;
    bool operator==(const FusionZombieShrinkHealth&) const = default;
};
// Transactional health part of source BeSmall0x18037FDD0. Only positive body
// health is halved; otherwise HP/max remain unchanged for pending source death.
bool TryShrinkFusionZombieHealth(uint16_t kind, float health, int maximumHealth, FusionZombieShrinkHealth& output);
}

#endif
