#pragma once
#include <cstdint>
class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceUltimateMelon964_41(const Plant*);
bool InitializeNativeSourceUltimateMelon964_41(Plant*);
bool UpdateNativeSourceUltimateMelon964_41(Plant*);
bool NativeSourceUltimateMelon964AfterMix41(Plant*,uint16_t oldKind);
bool CanAimNativeSourceUltimateMelon964_41(const Plant*);
bool AimNativeSourceUltimateMelon964_41(Plant*,int x,int y);
bool GetNativeSourceUltimateMelon964Pose41(const Plant*,SourceAttackTimelinePose41&);
}
