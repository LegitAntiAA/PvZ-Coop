#pragma once
#include "FusionFrozenPlant41Rules.h"
class Board;class Plant;class GridItem;class Projectile;
namespace LawnFusion {
bool CanFreezeNativeSourcePlant41(const Plant*,bool fire=false);
GridItem* FreezeNativeSourcePlant41(Plant*,bool fire=false);
GridItem* CreateNativeSourceFrozenPlant41(Board*,int column,int row,uint16_t kind,bool fire=false);
bool HasNativeFrozenPlant41(const Board*,int column,int row);
bool DamageNativeFrozenPlant41(GridItem*,int raw,bool hostileMaker);
bool ThawNativeFrozenPlant41(GridItem*,uint8_t team);
bool HitNativeFrozenPlant41(GridItem*,Projectile*);
bool CheckNativeFrozenPlant41Collision(Projectile*);
void UpdateNativeFrozenPlant41(GridItem*);
}
