#ifndef LAWN_FUSION_POISON_RULES_H
#define LAWN_FUSION_POISON_RULES_H

#include <limits>
#include <cstdint>

namespace LawnFusion
{
constexpr int kFusionPoisonDamageIntervalTicks = 100;
constexpr int kFusionPoisonStackExtensionTicks = 500;
constexpr int kFusionPoisonDefaultDurationTicks = 1000;
// Checked native I32 damage boundary, not a source gameplay stack cap.
constexpr int kFusionPoisonMaximumLevel = (std::numeric_limits<int>::max)()/20;
struct FusionPoisonState
{
    int level = 0;
    int ticks = 0;
    int damageTicks = kFusionPoisonDamageIntervalTicks;
    bool operator==(const FusionPoisonState&) const = default;
};
bool FusionPoisonStateValid(int level,int ticks,int damageTicks);
bool FusionPoisonStateValid(const FusionPoisonState& state);
// Source AddPoisonLevel:0..4 increment without a timer;5 extends5s without
// incrementing;6+ delegates to SetPoison10s, which increments again.
bool TryAddFusionPoisonLevel(const FusionPoisonState& before,FusionPoisonState& after);
bool TrySetFusionPoison(const FusionPoisonState& before,int ticks,FusionPoisonState& after);
// Source MoveUpdate expires duration before Update's damage pulse. Inactive
// time preserves the pulse remainder; reapplication never resets it.
bool TryStepFusionPoison(const FusionPoisonState& before,FusionPoisonState& after,int& damage,bool& pulse);
// Warm clears the level only while a timed poison is active. Both counters
// survive, including a zero-damage pulse during the remaining duration.
bool TryWarmFusionPoison(const FusionPoisonState& before,FusionPoisonState& after);

// Explicit source4.1 EffectType.Poison state. Existing231 APIs stay unchanged.
struct FusionPoison41State {int level=0;float remaining=0,pulse=0;};
struct FusionPoison41Inputs {
    bool addAllowed=true,setAllowed=true,effectAccepted=true;
    bool ultiEmbered=false,forceSetOnAdd=false,embered=false,damageBoost52=false;
    int cap=30; // Source Travel13: ordinary30 / level1=120 / level2=10000000.
};
bool FusionPoison41StateValid(const FusionPoison41State&);
bool TryPromoteFusionPoison41(const FusionPoisonState&,FusionPoison41State&);
bool TryGetFusionPoison41Mirrors(const FusionPoison41State&,int& ticks,int& damageTicks);
bool TrySetFusionPoison41(const FusionPoison41State&,float seconds,const FusionPoison41Inputs&,FusionPoison41State&,bool& effectSet);
bool TryAddFusionPoison41(const FusionPoison41State&,const FusionPoison41Inputs&,FusionPoison41State&,bool& effectSet);
bool TryWarmFusionPoison41(const FusionPoison41State&,FusionPoison41State&,bool& removed);
// Actual Zombie.DamagedByPoison705B10. Applies52 to the multiplier before
// converting float(poisonLevel*20)*multiplier to the source INT32 damage.
bool TryGetFusionPoison41Damage(int level,float multiplier,bool damageBoost52,int& raw);
// A removal callback can still produce a zero-damage pulse in the SAME update.
bool TryStepFusionPoison41(const FusionPoison41State&,float delta,const FusionPoison41Inputs&,FusionPoison41State&,int& damage,bool& pulse);


// Source4.1 current97 virtual policy. Context is explicit, never inferred from
// faction, ground/air status, sprite scale or Jala. Unknown contexts fail closed.
struct FusionPoison41Environment {
    int sourceLevelType=-1; // ordinary Advanture0 only; StarAdvanture10 is held.
    bool travelDebuffsKnown=false,travelDebuff1=false,travelDebuff5000=false;
    bool ultimate13Active=false; // Native bit detects presence, NOT upgrade rank.
    bool ultiEmbered=false,embered=false; // Distinct full-generation source facts.
};
bool TryResolveFusionPoison41Inputs(uint16_t kind,const FusionPoison41Environment&,FusionPoison41Inputs&);
bool FusionPoison41RunsOnStart(const FusionPoison41State& before,bool acceptedEffect);

}
#endif
