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
// Additional actual fields of BlackHole_gold. totalTime/existTime have identical
// initial values and Update writers in ordinary worlds, so one clock is canonical.
struct SourceGoldBlackHole141_41State {
 int32_t sourceNutOwnerMax945_41=0; // Actual managed onGetBullet target.maxHealth; retained after Unity destruction.
 int32_t shootLevel=0;bool garlic=false,dying=false;
 float timer=0,existTime=0,rootScale=1,dieSeconds=0;
};
struct NativePortalCornHoleContact41 {
 uint32_t fullUid=0,instanceToken=0;
 uint16_t netId=0;
};
inline constexpr int kSourcePortalCornHole41DieAfterAge=200,kSourcePortalCornHole41DamageAge=250;
inline bool SourcePortalCornHole41Fresh(const SourcePortalCornHole41State&s)
{return !s.ready&&!s.started&&!s.detonated&&!s.damage&&s.report==-1;}
inline bool SourcePortalCornHole41Report(int report)
{return report==-1||report==1210||report==1369||report==1417||report==943;}
inline bool SourcePortalCornHole41Valid(const SourcePortalCornHole41State&s)
{return s.ready?s.damage>=0&&(SourcePortalCornHole41Report(s.report)||s.report==945)&&(!s.detonated||s.started):SourcePortalCornHole41Fresh(s);}
inline bool SourceGoldBlackHole141Fresh41(const SourceGoldBlackHole141_41State&s)
{return !s.sourceNutOwnerMax945_41&&!s.shootLevel&&!s.garlic&&!s.dying&&!s.timer&&!s.existTime&&s.rootScale==1.f&&!s.dieSeconds;}
inline bool SourceGoldBlackHole141Valid41(const SourceGoldBlackHole141_41State&s)
{return s.sourceNutOwnerMax945_41>=0&&s.shootLevel>=0&&std::isfinite(s.timer)&&s.timer>=0&&s.timer<=3.52f&&
 std::isfinite(s.existTime)&&s.existTime>=0&&s.existTime<=8.02f&&std::isfinite(s.rootScale)&&s.rootScale>=1&&
 std::isfinite(s.dieSeconds)&&s.dieSeconds>=0&&s.dieSeconds<=.51f&&(s.dying||!s.dieSeconds);}
inline bool SourceHoleSpeed41Valid(bool source,float speed)
{return std::isfinite(speed)&&speed>=.2f&&speed<=1.f&&(source||speed==1.f);}
inline bool SourcePortalCornHole41SlowStatus(int status)
{switch(status){case 7:case 10:case 12:case 16:case 17:case 20:case 21:case 22:case 23:case 24:case 44:return false;default:return true;}}
// Common actual theSpeed product (Zombie.UpdateSpeed holeSpeed12C) composed
// with existing native source status-speed receivers; Classic keeps factor1.
bool TryGetNativeSourceZombieStatusSpeedFactor41(const Zombie*,uint16_t kind,bool chilled,bool frozen,bool buttered,bool garlicWaiting,float&);
bool UpdateNativeSourcePortalCornHole41(Projectile*);
bool UpdateNativeSourceGoldBlackHole141_41(Projectile*);
void NativeSourcePortalCornHoleRemoving41(Projectile*);
void PruneNativeSourcePortalCornHoleContacts41(Board*);
}
