#pragma once
#include <cmath>
#include <cstdint>
class Zombie;class Projectile;class Board;
namespace LawnFusion {
// Current ordinary1210 producer: actual BlackHole.main=true, gold/nut/garlic
// false, Bullet.InitData shootingLevel=0. Other producers need their own policy.
struct SourcePortalCornHole41State {
 bool ready=false,started=false,detonated=false;
 int32_t damage=0,report=-1;
};
struct NativePortalCornHoleContact41 {
 uint32_t fullUid=0,instanceToken=0;
 uint16_t netId=0;
};
inline constexpr int kSourcePortalCornHole41DieAfterAge=200,kSourcePortalCornHole41DamageAge=250;
inline bool SourcePortalCornHole41Fresh(const SourcePortalCornHole41State&s)
{return !s.ready&&!s.started&&!s.detonated&&!s.damage&&s.report==-1;}
inline bool SourcePortalCornHole41Valid(const SourcePortalCornHole41State&s)
{return s.ready?s.damage>=0&&s.report==1210&&(!s.detonated||s.started):SourcePortalCornHole41Fresh(s);}
inline bool SourceHoleSpeed41Valid(bool source,float speed)
{return std::isfinite(speed)&&speed>=.33f&&speed<=1.f&&(source||speed==1.f);}
inline bool SourcePortalCornHole41SlowStatus(int status)
{switch(status){case 7:case 10:case 12:case 16:case 17:case 20:case 21:case 22:case 23:case 24:case 44:return false;default:return true;}}
// Common actual theSpeed product (Zombie.UpdateSpeed holeSpeed12C) composed
// with existing native source status-speed receivers; Classic keeps factor1.
bool TryGetNativeSourceZombieStatusSpeedFactor41(const Zombie*,uint16_t kind,bool chilled,bool frozen,bool buttered,bool garlicWaiting,float&);
bool UpdateNativeSourcePortalCornHole41(Projectile*);
void NativeSourcePortalCornHoleRemoving41(Projectile*);
void PruneNativeSourcePortalCornHoleContacts41(Board*);
}
