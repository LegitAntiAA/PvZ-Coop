#pragma once
#include "FusionSourceSpruce41Rules.h"
#include <string>
class Plant;class Projectile;class Zombie;class Board;
namespace LawnFusion {
bool IsNativeSourceSpruce41(const Plant*);
SourceSpruce41State* EditNativeSourceSpruce41(Plant*);
bool InitializeNativeSourceSpruce41(Plant*);
bool UpdateNativeSourceSpruce41(Plant*);
bool DispatchNativeSourceSpruce41(Plant*);
bool CreateNativeSourceSpruce41Shot(Plant*,Projectile*);
bool GetNativeSourceSpruce41Pose(const Plant*,const char*&,float&);
bool IsNativeSourceSpruce41Projectile(const Projectile*);
// Real source101 factory, used by SnowShield50 and later source NPC callers.
bool CanCreateNativeSourceSnowBall41(Board*,int row,int raw,uint8_t way,bool enemy,std::string*error=nullptr,bool shootByZombie=false);
Projectile* CreateNativeSourceSnowBall41(Board*,int row,float x,float y,int raw,uint8_t way,bool enemy,bool shootByZombie=false);
// Same actual101/224 class, parent-free SetBullet defaults; explicit real report.
Projectile* CreateNativeSourceSnowBallClass41(Board*,int row,float x,float y,uint16_t kind,int raw,bool enemy,int report=-1);
bool IsNativeSourceSnowBall41Projectile(const Projectile*);
bool ApplyNativeSourceSnowBall41Impact(Projectile*,Zombie*);
bool ApplyNativeSourceSnowBall41PlantImpact(Projectile*,Plant*);
bool UpdateNativeSourceSnowBall41Projectile(Projectile*);
bool UpdateNativeSourceSpruce41Projectile(Projectile*);
bool ApplyNativeSourceSpruce41Impact(Projectile*,Zombie*);
bool CanInvokeNativeSourceLotus139Land41(const Projectile*);
bool InvokeNativeSourceLotus139Land41(Projectile*);
bool ApplyNativeSourceSpruce41PlantImpact(Projectile*,Plant*);
bool ApplyNativeSourceSpruce41KeepHit(Projectile*,Zombie*);
void InfluenceNativeSourceSpruce41ByIce(Plant*);
bool ChargeNativeSourceLotus41(Plant*);
void EmitNativeSourceThornsRing41(Board*,int raw,int report,int row,float x,float y,uint16_t parentId,uint32_t parentToken);
void EmitNativeSourceThornsBurst41(Board*,int raw,int report,int row,float x,float y,uint16_t parentId,uint32_t parentToken);
bool TriggerNativeSourceThornsSpruce41(Plant*,const Projectile*);
Projectile* EmitNativeSourceThornsShulk1416_41(Plant*,bool hostile,float angle,int raw);
// Called from accepted source SetCold entry; bool is source fromFreeze,
// NOT the unrelated allowControlled argument of ApplyNativeColdSlowFor41.
void NativeSourceSpruce41ColdStarting(Zombie*,bool fromFreeze,int sourceControlLevel=0);
}
