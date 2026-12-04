#include "../../ConstEnums.h"
#include "FusionNativeLunarEssence247_41.h"
#pragma once
#include <cstdint>
#include "FusionSourceBulletHitLand41Rules.h"
#include "FusionSourceCannonPosition41Rules.h"
#include "FusionNativeSetCoin41.h"
#include "FusionNativeUltimateChomper41.h"
#include "FusionNativeSpruce41.h"
#include "FusionNativeCornUmbrella41.h"
#include "FusionNativeCannon268.h"
class Board;class Projectile;class Zombie;class Plant;
namespace LawnFusion {
struct FusionWorld269Reference;
struct NativeProjectileData;
// Host Source allocation: no legacy presentation/RNG, real nonzero network ID.
Projectile* AllocateNativeSourceBulletCarrier41(Board*,int x,int y,int order,int row,ProjectileType actualType);
// Actual Bullet.cannonPos+B8, in source coordinates. Independent of current way,
// native shadow and native integer Cob target. Data overload is for pre-Attach.
bool GetNativeSourceCannonPos41(const Projectile*,float& x,float& y);
bool GetNativeSourceCannonPosWorld41(const Projectile*,float& x,float& y);
bool SetNativeSourceCannonPos41(NativeProjectileData&,float x,float y);
bool SetNativeSourceCannonPos41(Projectile*,float x,float y);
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
// Real Source virtual HitLand(slot18), distinct from a native generic impact.
// Capability is finite and fails honestly until the exact class body is bound.
bool CanInvokeNativeSourceBulletHitLand41(const Projectile*);
bool InvokeNativeSourceBulletHitLand41(Projectile*);

}
