#pragma once
#include <cstdint>
class Board;class LawnApp;class Plant;class Zombie;class Projectile;
namespace LawnFusion {
struct NativeProjectileData;struct SourceAttackTimelinePose41;
bool InitializeNativeSourceCabbageFume1369_41(Plant*);
bool UpdateNativeSourceCabbageFume1369_41(Plant*);
bool GetNativeSourceCabbageFume1369Pose41(const Plant*,SourceAttackTimelinePose41&);
bool NativeSourceCabbageFume1369HitBlocked41(const Projectile*,const Zombie*);
void CaptureNativeSourceCabbageFume1369Target41(Board*,NativeProjectileData&);
// Source CheckZombie callback scope: after virtual HitZombie, only an actually
// retired friendly way8 object calls the genuine same-kind OnThrowHit writer.
class NativeSourceThrowHit1369Scope41 {
 Board*b=nullptr;LawnApp*app=nullptr;uint64_t serial=0;uint32_t epoch=0,uid=0;uint16_t net=0,kind=0;
 int raw=0,maxHits=1,row=0;bool outer=false;
public:
 NativeSourceThrowHit1369Scope41(Projectile*,Zombie*);
 ~NativeSourceThrowHit1369Scope41();
 NativeSourceThrowHit1369Scope41(const NativeSourceThrowHit1369Scope41&)=delete;
 NativeSourceThrowHit1369Scope41&operator=(const NativeSourceThrowHit1369Scope41&)=delete;
};
// Actual CreateBullet.SetBullet defaults/InitData first, copied raw afterward.
// This Board-based entry is independent of the dead emitter/Plant ancestry.
Projectile* CreateNativeSourceSetBulletChild41(Board*,int row,float x,float y,uint16_t actualKind,int copiedRaw);
}
