#pragma once
#include "FusionSourceCattailLour926_41Rules.h"
class Plant;class Projectile;class Zombie;
namespace LawnFusion {
bool SupplyNativeSourceCattailLour926_41(Plant*,bool onion=false);
void RemoveNativeSourceCattailLour926_41(Plant*);
bool UpdateNativeSourceCattailLourFly926_41(Projectile*);
Projectile* CreateNativeSourceCattailLour926Bullet41(Plant*,float x,float y,uint8_t way,bool drone=false);
bool UpdateNativeSourceCattailLour926Projectile41(Projectile*);
bool NativeSourceCattailLour926Projectile41(const Projectile*);
bool ApplyNativeSourceLourCactus91Hit41(Projectile*,Zombie*);
void TickNativeSourceLourCactus91Class41(Projectile*);
}
