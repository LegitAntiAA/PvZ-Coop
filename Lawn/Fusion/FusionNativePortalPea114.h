#pragma once
#include <cstdint>
class Board;class Projectile;class Plant;
namespace LawnFusion {
bool IsNativeSourcePortalPea114(const Projectile*);
bool CanCreateNativeSourcePortalPea114(Board*,int row,int raw,uint8_t way,bool enemy,int report=-1);
Projectile* CreateNativeSourcePortalPea114(Board*,int row,float x,float y,int raw,uint8_t way,bool enemy,int report=-1,const Plant* actualEmitter=nullptr);
bool IsNativeSourceHorseIron11(const Projectile*);
bool CanCreateNativeSourceHorseIron11(Board*,int row,int raw,uint8_t way,bool enemy);
Projectile* CreateNativeSourceHorseIron11(Board*,int row,float x,float y,int raw,uint8_t way,bool enemy);
bool UpdateNativeSourceNpcStraightPea41(Projectile*);
}
