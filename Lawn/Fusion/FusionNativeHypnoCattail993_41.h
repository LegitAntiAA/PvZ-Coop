#pragma once
#include "FusionSourceHypnoCattail993_41Rules.h"
class Plant;class Projectile;class Zombie;class Board;
namespace LawnFusion {
bool IsNativeSourceHypnoCattail993_41(const Plant*);
bool InitializeNativeSourceHypnoCattail993_41(Plant*);
bool UpdateNativeSourceHypnoCattail993_41(Plant*);
bool CanAimNativeSourceHypnoCattail993_41(const Plant*);
bool AimNativeSourceHypnoCattail993_41(Plant*,int column,int row);
bool InvokeNativeSourceHypnoCattail993_41(Plant*,bool animShoot,Projectile*&);
bool InvokeNativeSourceHypnoCattail993Shoot2_41(Plant*,Projectile*&);
bool SetNativeSourceHypnoCattailBrightness993_41(Plant*,float);
void NativeSourceHypnoCattail993Death41(Plant*,int reason);
bool ApplyNativeSourceHypnoCattailCardCooldown5_41(Plant*);
// Genuine Bullet_magicTrack_hypno228; keeps real class, report, way3 and null from.
Projectile* CreateNativeSourceHypnoCattail228_41(Plant*,float x,float y,int raw);
bool MoveNativeSourceHypnoCattail228_41(Projectile*);
bool ImpactNativeSourceHypnoCattail228_41(Projectile*,Zombie*);
bool IsNativeSourceHypnoCattail228_41(const Projectile*);
}
