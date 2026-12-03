#pragma once
#include <cstdint>
class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceUltimateStar909_41(const Plant*);
bool InitializeNativeSourceUltimateStar909_41(Plant*);
bool UpdateNativeSourceUltimateStar909_41(Plant*);
bool GetNativeSourceUltimateStar909Pose41(const Plant*,SourceAttackTimelinePose41&);
bool CanInvokeNativeSourceUltimateStar909_41(const Plant*);
bool ShootNativeSourceUltimateStar909_41(Plant*,bool animShoot);
// Actual BulletHelper435240 Air branch, separate from Zombie hit filters.
bool CollideNativeSourceStarAirTargets41(Projectile*);
}
