#pragma once
#include "FusionNativeUltimateFurnace5004_41.h"
class Plant;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceSuperFurnace1234_41(const Plant*);
bool InitializeNativeSourceSuperFurnace1234_41(Plant*);
bool StartNativeSourceSuperFurnace1234_41(Plant*);
bool UpdateNativeSourceSuperFurnace1234_41(Plant*);
void NativeSourceSuperFurnace1234Moved41(Plant*);
bool GetNativeSourceSuperFurnace1234Pose41(const Plant*,SourceAttackTimelinePose41&);
}
