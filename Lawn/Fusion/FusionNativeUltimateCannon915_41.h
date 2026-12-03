#pragma once
#include <cstdint>
class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool ApplyNativeSourceUltimateCannon84Impact41(Projectile*);
bool IsNativeSourceUltimateCannon915_41(const Plant*);
bool InitializeNativeSourceUltimateCannon915_41(Plant*);
bool UpdateNativeSourceUltimateCannon915_41(Plant*);
bool NativeSourceUltimateCannon915AfterMix41(Plant*,uint16_t oldKind);
bool CanAimNativeSourceUltimateCannon915_41(const Plant*);
bool AimNativeSourceUltimateCannon915_41(Plant*,int x,int y);
bool GetNativeSourceUltimateCannon915Pose41(const Plant*,SourceAttackTimelinePose41&,bool side=false);
}
