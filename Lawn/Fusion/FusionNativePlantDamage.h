#ifndef LAWN_FUSION_NATIVE_PLANT_DAMAGE_H
#define LAWN_FUSION_NATIVE_PLANT_DAMAGE_H
class Plant;
class Board;
namespace LawnFusion
{
// Source damage types stay distinct from native weapon flags and removal reasons.
void ApplyNativeSourcePlantDamage(Plant* plant,int damage,int sourceType);
bool AdjustNativeSourcePlantDamage(Plant* plant,int& damage,int sourceType);
bool NativeSourcePlantColliderEnabled(const Plant* plant);
bool NativeSourcePlantDamage41WorldSupported(const Board*);
void UpdateNativePlantDamage41Timers(Plant*);
}
#endif
