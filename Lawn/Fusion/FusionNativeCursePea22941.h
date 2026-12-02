#pragma once
#include <cstdint>
class Board;class Projectile;class Plant;class Zombie;
namespace LawnFusion {
bool IsNativeSourceCursePea22941(const Projectile*);
bool CanCreateNativeSourceCursePea22941(Board*,int row,int raw,uint8_t way,bool enemy,bool shootByZombie);
Projectile* CreateNativeSourceCursePea22941(Board*,int row,float x,float y,int raw,uint8_t way,bool enemy,bool shootByZombie);
bool ApplyNativeSourceCursePea229Plant41(Projectile*,Plant*);
bool ApplyNativeSourceCursePea229Zombie41(Projectile*,Zombie*);
bool StepNativeSourceCursePea229Land41(Projectile*,bool& landed);
}
