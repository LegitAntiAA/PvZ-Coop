#pragma once
#include "FusionPlantAttack41Timeline.h"
class Plant;class Projectile;class Zombie;class Board;
namespace LawnFusion {
struct SourceDelayedAction41;
bool IsNativeSourceUltimateChomper41(const Plant*);
bool InitializeNativeSourceUltimateChomper41(Plant*);
bool UpdateNativeSourceUltimateChomper41(Plant*);
void NativeSourceUltimateChomper41HealthChanged(Plant*);
void NativeSourceUltimateChomper41AfterDamage(Plant*);
float NativeSourceUltimateChomper41Recovery(const Plant*,float);
bool GetNativeSourceUltimateChomper41Pose(const Plant*,SourceAttackTimelinePose41&);
void ResumeNativeSourceUltimateChomper41(Board*,const SourceDelayedAction41&);
bool IsNativeSourceUltimateChomperProjectile41(const Projectile*);
bool UpdateNativeSourceUltimateChomperProjectile41(Projectile*);
bool HitNativeSourceUltimateChomperProjectile41(Projectile*,Zombie*);
}
