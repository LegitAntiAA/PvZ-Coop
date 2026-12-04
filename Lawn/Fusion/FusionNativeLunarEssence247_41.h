#pragma once
#include <cstdint>
class Board;class Projectile;class Zombie;
namespace LawnFusion {
bool IsNativeSourceLunarEssence247_41(const Projectile*);
Projectile* CreateNativeSourceLunarEssence247_41(Board*,int row,float x,float y,int raw,uint8_t actualWay=8);
bool CanInvokeNativeSourceLunarEssence247Land41(const Projectile*);
bool InvokeNativeSourceLunarEssence247Land41(Projectile*);
bool ImpactNativeSourceLunarEssence247_41(Projectile*,Zombie*);
bool MoveNativeSourceLunarEssence247_41(Projectile*);
}
