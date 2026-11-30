#ifndef LAWN_FUSION_NATIVE_PLANT_DAMAGE_H
#define LAWN_FUSION_NATIVE_PLANT_DAMAGE_H
#include <cstdint>
class Plant;
class Board;
namespace LawnFusion
{
// Source damage types stay distinct from native weapon flags and removal reasons.
void ApplyNativeSourcePlantDamage(Plant* plant,int damage,int sourceType);
bool AdjustNativeSourcePlantDamage(Plant* plant,int& damage,int sourceType);
bool NativeSourcePlantColliderEnabled(const Plant* plant);
bool NativeSourcePlantDamage41WorldSupported(const Board*);
bool NativeSourcePlantHasGetDamageOverride41(uint16_t kind);
inline int SourceCaltropNutDamageInput41(int damage,bool sameCell1372)
{return sameCell1372?damage/2:damage;}
// Only actual PlantTimer RecoverLess0/MoreDamage1 are admitted writers.
// Can binds the ordinary source world before the triggering action. Setter
// preserves an accepted same-board continuation after native victory callbacks.
bool CanSetNativeSourcePlantTimer41(const Plant*,uint8_t slot);
bool SetNativeSourcePlantTimer41(Plant*,uint8_t slot,float seconds);
bool NativeSourcePlantRecoveryAllowed41(const Plant*);
void UpdateNativePlantDamage41Timers(Plant*);
}
#endif
