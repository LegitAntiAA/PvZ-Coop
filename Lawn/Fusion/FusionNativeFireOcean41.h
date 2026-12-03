#pragma once
class Board;class Projectile;
namespace LawnFusion {
Projectile* CreateNativeSourceFireOcean41(Board*,int row,float x,float y,int raw,int report,int shootingLevel);
bool UpdateNativeSourceFireOcean41(Projectile*);
}
