#pragma once
class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool CreateNativeSourceGoldSquashShadows41(Plant*);
void PruneNativeSourceGoldSquashShadows41(Plant*);
bool UpdateNativeSourceGoldSquashShadow41(Projectile*);
bool GetNativeSourceGoldSquashShadow41Pose(const Projectile*,SourceAttackTimelinePose41&);
}
