#pragma once
#include <cstdint>
class Board;class Projectile;
namespace LawnFusion {
// Fresh source SetBullet(kind, way8, from=null), followed by SetDamage(copiedRaw).
// The caller sets the real targetPlant/hitCount and SetSpeed after this birth.
Projectile* CreateNativeSourceSetBulletChild41(Board*,int row,float x,float y,uint16_t actualKind,int copiedRaw);
// Finite true class factories not owned by the shared lobber/kernel module.
// Provided together with the actual1369 receiver; no fallback carrier alias.
Projectile* CreateNativeSourceSetBulletSpecial1369_41(Board*,int row,float x,float y,uint16_t actualKind,int copiedRaw);
}
