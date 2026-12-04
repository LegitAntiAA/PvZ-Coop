#pragma once
#include "FusionSourceIFVIronPuff942_41Rules.h"
class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceIFVIronPuff942_41(const Plant*);
bool InitializeNativeSourceIFVIronPuff942_41(Plant*);
bool UpdateNativeSourceIFVIronPuff942_41(Plant*);
bool InvokeNativeSourceIFVIronPuff942Shoot41(Plant*,unsigned channel,bool animation,Projectile*&);
bool GetNativeSourceIFVIronPuff942Pose41(const Plant*,unsigned layer,SourceAttackTimelinePose41&);
Projectile* CreateNativeSourceIFVIronPuff942Pea90_41(Plant*,float x,float y,int raw);
}
