#pragma once
#include <cstdint>
class Board;class Projectile;
namespace LawnFusion {
bool IsNativeSourcePortalPea114(const Projectile*);
bool CanCreateNativeSourcePortalPea114(Board*,int row,int raw,uint8_t way,bool enemy,int report=-1);
Projectile* CreateNativeSourcePortalPea114(Board*,int row,float x,float y,int raw,uint8_t way,bool enemy,int report=-1);
bool UpdateNativeSourcePortalPea114(Projectile*);
}
