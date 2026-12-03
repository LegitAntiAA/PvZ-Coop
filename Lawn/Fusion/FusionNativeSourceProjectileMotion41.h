#pragma once
#include <cstdint>
class Projectile;class Zombie;class Plant;
namespace LawnFusion {
struct FusionWorld269Reference;
bool MoveNativeSourceRuntimePhysical41(Projectile*);
bool ApplyNativeSourceRuntimePhysicalImpact41(Projectile*,Zombie*);
bool NativeSourceCurrentMovementCanHit41(const Projectile*,Zombie*);
bool CanAttractNativeSourceBullet41(const Projectile*);
bool AttractNativeSourceBullet41(Projectile*,uint16_t auxId,uint32_t auxToken,int actualReport);
bool RedirectNativeSourceBulletByGold41(Projectile*,int actualRow);
bool TryReadNativeSourceBulletTeam41(const Projectile*,int& actualTeam);
Projectile* ResolveNativeSourceProjectileBlackHole41(const Projectile*);
}
