#pragma once
#include <cstdint>
class Board;
class Projectile;
class Zombie;
namespace LawnFusion {
bool CanCreateNativeSourceNpcCherry41(Board*,int row,uint16_t kind,uint8_t way,int raw);
Projectile* CreateNativeSourceNpcCherry41(Board*,int row,float x,float y,uint16_t kind,uint8_t way,int raw);
bool CanCreateNativeSourceChomperCherry13541(Zombie*);
Projectile* CreateNativeSourceChomperCherry13541(Zombie*,float x,float y,int raw,uint8_t way);
bool IsNativeSourceNpcCherryClass41(const Projectile*);
bool UpdateNativeSourceNpcCherryClass41(Projectile*);
bool ApplyNativeSourceNpcCherry1Hit41(Projectile*,Zombie*);
}
