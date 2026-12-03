#pragma once
#include "FusionSourceKelpRemainder41Rules.h"
class Plant;class Zombie;class Projectile;class Board;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceKelpCore41(const Plant*);
bool InitializeNativeSourceKelpCore41(Plant*);
bool UpdateNativeSourceKelpCore41(Plant*);
bool GetNativeSourceKelpCorePose41(const Plant*,SourceAttackTimelinePose41&,SourceAttackTimelinePose41&);
bool GetNativeSourceKelpGrabAnchor41(const Plant*,float&,float&);
bool IsNativeSourceKelpHolding41(const Zombie*);
bool RestoreNativeSourceKelpCoreClock41(Plant*);
bool ReadNativeSourceKelpGrab41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceKelpGrab41(Plant*,const SourceAttackTimeline41&,uint32_t);
Projectile* CreateNativeSourceKelpBullet41(Board*,int row,float x,float y,uint16_t kind,int raw,int report,uint8_t way,const Plant*owner=nullptr);
bool NativeSourcePresentKelp5003Start41(Plant*);
bool NativeSourcePresentKelp5003BeforeShoot41(Plant*);
void NativeSourcePresentKelp5003Fixed41(Plant*);
void NativeSourcePresentKelp5003OwnerRemoving41(Plant*);
void NativeSourcePresentKelp5003ZombieDeath41(Zombie*);
}
