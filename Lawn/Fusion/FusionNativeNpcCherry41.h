#pragma once
#include <cstdint>
class Board;
class Projectile;
namespace LawnFusion {
bool CanCreateNativeSourceNpcCherry41(Board*,int row,uint16_t kind,uint8_t way,int raw);
Projectile* CreateNativeSourceNpcCherry41(Board*,int row,float x,float y,uint16_t kind,uint8_t way,int raw);
bool IsNativeSourceNpcCherryClass41(const Projectile*);
bool UpdateNativeSourceNpcCherryClass41(Projectile*);
}
