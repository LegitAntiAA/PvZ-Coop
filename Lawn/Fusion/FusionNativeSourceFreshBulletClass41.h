#pragma once
#include <cstddef>
class Plant;class Projectile;
namespace LawnFusion {
// Actual BlackHoleTorch.SetBullet: a fresh SAME source class, way2/defaults,
// followed by its real raw/report/fromPlant/existence-time/torch overrides.
bool CanCreateNativeSourceFreshBulletClass41(const Projectile*,const Plant*,std::size_t count);
Projectile* CreateNativeSourceFreshBulletClass41(Projectile*,Plant*,int newRow,float x,float y,int copiedRaw);
}
