#pragma once
#include "FusionSourceBloverFamily3_41Rules.h"
class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceBloverFamily3_41(const Plant*);
bool InitializeNativeSourceBloverFamily3_41(Plant*);
bool UpdateNativeSourceBloverFamily3_41(Plant*);
bool GetNativeSourceBloverFamily3Pose41(const Plant*,SourceAttackTimelinePose41&);
void NativeSourceBloverFamily3Removing41(Plant*);
}
