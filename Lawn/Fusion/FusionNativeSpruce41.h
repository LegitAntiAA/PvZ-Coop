#pragma once
#include "FusionSourceSpruce41Rules.h"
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
bool UpdateNativeSourceSpruce41Projectile(Projectile*);
bool ApplyNativeSourceSpruce41Impact(Projectile*,Zombie*);
bool ApplyNativeSourceSpruce41PlantImpact(Projectile*,Plant*);
bool ApplyNativeSourceSpruce41KeepHit(Projectile*,Zombie*);
void InfluenceNativeSourceSpruce41ByIce(Plant*);
bool ChargeNativeSourceLotus41(Plant*);
void EmitNativeSourceThornsRing41(Board*,int raw,int report,int row,float x,float y,uint16_t parentId,uint32_t parentToken);
bool TriggerNativeSourceThornsSpruce41(Plant*,const Projectile*);
// Called from accepted source SetCold entry; bool is source fromFreeze,
// NOT the unrelated allowControlled argument of ApplyNativeColdSlowFor41.
void NativeSourceSpruce41ColdStarting(Zombie*,bool fromFreeze,int sourceControlLevel=0);
}
