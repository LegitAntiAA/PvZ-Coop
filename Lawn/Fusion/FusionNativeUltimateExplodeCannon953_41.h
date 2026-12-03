#pragma once
#include <cstdint>
class Board;class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceUltimateExplodeCannon953_41(const Plant*);
bool InitializeNativeSourceUltimateExplodeCannon953_41(Plant*);
bool UpdateNativeSourceUltimateExplodeCannon953_41(Plant*);
bool NativeSourceUltimateExplodeCannon953AfterMix41(Plant*,uint16_t oldKind);
bool CanAimNativeSourceUltimateExplodeCannon953_41(const Plant*);
bool AimNativeSourceUltimateExplodeCannon953_41(Plant*,int x,int y);
bool GetNativeSourceUltimateExplodeCannon953Pose41(const Plant*,SourceAttackTimelinePose41&);
bool ApplyNativeSourceUltimateExplode166Impact41(Projectile*);
Projectile* CreateNativeSourceCannonExplodeSplat41(Board*,int row,float x,float y,int raw,int report);
bool UpdateNativeSourceCannonExplodeSplat41(Projectile*);
}
