#pragma once
#include <cstdint>
class Plant;class Zombie;
namespace LawnFusion {
struct NativeSnapshotFrame;
bool InitializeNativeSourcePlantwalker41(Plant*);
bool UpdateNativeSourcePlantwalker41(Plant*);
bool NativeSourcePlantwalker41Moving(const Plant*);
bool NativeSourcePlantwalker41Ground(const Plant*,float&,float&);
bool GetNativeSourcePlantwalker41Pose(const Plant*,const char*&,float&,const char*&,float&,float&);
void NativeSourcePlantwalker41Moved(Plant*);
void InfluenceNativeSourcePlantwalker41ByIce(Plant*);
bool NativeSourcePlantwalker41Crashed(Plant*,Zombie*);
bool NativeSourcePlantwalker41DamageMaker(Plant*,Zombie*);
void ProjectNativeSourcePlantwalker41Frame(NativeSnapshotFrame&);
void AdoptNativeSourcePlantwalker41Position(Plant*);
}
