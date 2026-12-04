#ifndef LAWN_FUSION_WORLD_ACTORS269_RULES_H
#define LAWN_FUSION_WORLD_ACTORS269_RULES_H
#include <cstdint>
namespace LawnFusion
{
struct FusionShooterTimingProfile;
// Actual Prismflower shoot controller.937 is a separate continuous beam actor.
const FusionShooterTimingProfile* FindFusionWorldActors269Timing(uint16_t kind);
struct NativeWorld269PlantState;
struct NativeWorld269BeamState;
bool NativeWorld269PlantStateValid(uint16_t,const NativeWorld269PlantState&);
bool NativeWorld269BeamStateValid(const NativeWorld269BeamState&);
struct FusionWorld269Reference { uint16_t id=0; uint32_t token=0; bool operator==(const FusionWorld269Reference&) const = default; };
bool FusionWorld269ReferenceValid(FusionWorld269Reference);
bool TryGetFusionPrism269Damage(int baseDamage,int contributors,int& damage);
bool TryGetFusionLaser269Damage(int baseDamage,bool connected,bool advanced47,int status,int& damage);
bool FusionLaser269CanAcquire(int sourceStatus,bool mindControlled,bool alive,int rowDelta,int light,bool connected,bool airPass);
int FusionLaser269Healing(int maximumHealth);
// Source AdjustEnergy subtracts cost. Negative cost is recovery, not spending.
bool TryAdjustFusionLaser269Energy(int before,int maximum,int cost,int& after,bool& depleted);
float FusionPrism269Alpha(int actualNativeAge);
bool FusionPrism269Expired(int actualNativeAge);

// Actual Miasma / Miasma2 share this real AUX owner and source clocks.
struct NativeWorld269Miasma41State {
    uint32_t instanceToken=0;int ageTicks=0;
    float pulseRemaining=1,lifeSeconds=0; // Start copies actual maxTimer1 / big .5, NOT prefab0.
    uint8_t mode=0; // actual normal0, sniper1, sniper+big2.
    float range=1,damageMultiplier=1; // Actual mutable fields; nearest gas grows both by .1f.
    float directionX=0,directionY=0; // Actual normalized randomVector; raw AUX velocity is not serialized.
};
bool NativeWorld269Miasma41StateValid(const NativeWorld269Miasma41State&);
int FusionMiasma41PlantWeight(uint16_t kind);
bool FusionMiasma41StatusAllowed(int status);
bool TryBeginFusionMiasma41Step(const NativeWorld269Miasma41State&,float delta,bool playing,NativeWorld269Miasma41State&,bool& pulse);
// Call only after the collision pass;244's whole-Update return skips this part.
bool TryFinishFusionMiasma41Step(const NativeWorld269Miasma41State&,float delta,bool playing,bool blocked244,NativeWorld269Miasma41State&,bool& retire);

}
#endif
