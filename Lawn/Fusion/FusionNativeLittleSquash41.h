#pragma once
class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
Projectile*CreateNativeSourceLittleSquash978_41(Plant*,int capturedMaximum);
bool UpdateNativeSourceLittleSquash41(Projectile*);
bool GetNativeSourceLittleSquash41Pose(const Projectile*,SourceAttackTimelinePose41&);
}
