#ifndef LAWN_FUSION_NATIVE_PLANT_DAMAGE_H
#define LAWN_FUSION_NATIVE_PLANT_DAMAGE_H
#include <cstdint>
class Plant;
class Zombie;
class Board;
namespace LawnFusion
{
// Source damage types stay distinct from native weapon flags and removal reasons.
void ApplyNativeSourcePlantDamage(Plant* plant,int damage,int sourceType);
void ApplyNativeSourcePlantDamage(Plant* plant,int damage,int sourceType,Zombie* actualMaker);
void ApplyNativeSourcePlantBaseDamage41(Plant* plant,int damage,int sourceType);
bool AdjustNativeSourcePlantDamage(Plant* plant,int& damage,int sourceType);
// Only the HP-death continuation; explicit virtual Die/OnEat remain separate.
bool TryNativeSourcePlantFatalHealthRescue41(Plant*);
bool NativeSourcePlantColliderEnabled(const Plant* plant);
bool NativeSourcePlantDamage41WorldSupported(const Board*);
bool NativeSourcePlantHasGetDamageOverride41(uint16_t kind);
bool ApplyNativeSourcePlantRealDamage41(Plant*,int raw);
bool CanAddNativeSourcePlantFragile101_41(const Plant*);
bool AddNativeSourcePlantFragile101_41(Plant*);
inline int SourceCaltropNutDamageInput41(int damage,bool sameCell1372)
{return sameCell1372?damage/2:damage;}
// Actual PlantTimer RecoverLess0/MoreDamage1/InsteadLess7 are admitted writers.
// Can binds the ordinary source world before the triggering action. Setter
// preserves an accepted same-board continuation after native victory callbacks.
bool GrantNativeSourceIronCurtain41(Plant*,float sourceSeconds=6.f);
bool CanSetNativeSourcePlantTimer41(const Plant*,uint8_t slot);
bool SetNativeSourcePlantTimer41(Plant*,uint8_t slot,float seconds);
bool NativeSourcePlantRecoveryAllowed41(const Plant*);
bool NativeSourcePlantInsteadAllowed41(const Plant*);
void UpdateNativePlantDamage41Timers(Plant*);
bool NativeSourcePlantFlashSkillReady41(const Plant*);
bool SetNativeSourcePlantFlashCountDown41(Plant*,float sourceSeconds);
void UpdateNativeSourcePlantFlash41(Plant*);
// Actual Effect103 constructor: percent of mean(max,current), or fixed value,
// added to an existing effect. Runtime update owns lethal virtual Plant.Die0.
bool SetNativeSourcePlantCurse41(Plant*,float value,bool fixedValue=false);
bool HasNativeSourcePlantCurse41(const Plant*);
bool ExplodeNativeSourcePlantCurse41(Plant*);
bool SetNativeSourcePlantWet41(Plant*,float seconds);
bool AddNativeSourcePlantCryo41(Plant*,int amount);
void UpdateNativeSourcePlantWet41(Plant*);
float GetNativeSourceAttackSpeedFactor41(const Plant*);
float GetNativeSourceAttributeSpeedFactor41(const Plant*);
int AdvanceNativeSourceAttackCounter41(Plant*);
bool UpdateNativeSourcePlantCurse41(Plant*);
}
#endif
