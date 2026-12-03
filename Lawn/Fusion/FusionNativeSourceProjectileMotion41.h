#pragma once
#include <cstdint>
class Projectile;class Zombie;class Plant;
namespace LawnFusion {
struct FusionWorld269Reference;
bool NativeSourceProjectileUsesRuntimePhysical41(const Projectile*);
bool MoveNativeSourceRuntimePhysical41(Projectile*);
bool ApplyNativeSourceRuntimePhysicalImpact41(Projectile*,Zombie*);
bool NativeSourceCurrentMovementCanHit41(const Projectile*,Zombie*);
bool CanAttractNativeSourceBullet41(const Projectile*);
bool AttractNativeSourceBullet41(Projectile*,uint16_t auxId,uint32_t auxToken,int actualReport);
bool RedirectNativeSourceBulletByGold41(Projectile*,int actualRow);
// Actual SetMovingWay5 for the Source capture domain (current0/2). Keeps the
// class/raw/report/parent/rotation/velocity; the caller owns its speed0 writer.
bool CanSetNativeSourceBulletFree41(const Projectile*);
bool SetNativeSourceBulletFree41(Projectile*);
// Actual Bullet.angle130, distinct from Transform rotation.
bool GetNativeSourceBulletAngle41(const Projectile*,float&);
bool SetNativeSourceBulletAngle41(Projectile*,float);
// Pudding56ED70: real way6/7 ->0, otherwise6; acceleration=zero.
bool RedirectNativeSourceBulletByPudding41(Projectile*,int actualRow,uint16_t torchId,uint32_t torchToken);
bool TryReadNativeSourceBulletTeam41(const Projectile*,int& actualTeam);
Projectile* ResolveNativeSourceProjectileBlackHole41(const Projectile*);
}
