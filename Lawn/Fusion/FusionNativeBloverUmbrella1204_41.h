#pragma once
class Plant;class Projectile;class Zombie;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceBloverUmbrella1204_41(const Plant*);
bool InitializeNativeSourceBloverUmbrella1204_41(Plant*);
bool UpdateNativeSourceBloverUmbrella1204_41(Plant*);
bool GetNativeSourceBloverUmbrella1204Pose41(const Plant*,SourceAttackTimelinePose41&);
// Actual Bullet.Blocked: MoveWay8 only, never101/143. Candidate is same cell.
bool NativeSourceBloverUmbrella1204Shot41(const Projectile*);
bool CanBlockNativeSourceBloverUmbrella1204_41(const Projectile*,const Plant* attacked,const Plant* umbrella);
bool BlockNativeSourceBloverUmbrella1204_41(Plant*,Projectile*);
// Caller performs actual virtual BungiZombie.Blocked -> ChangeStatus24.
bool BlockBungiNativeSourceBloverUmbrella1204_41(Plant*,Zombie*);
}
