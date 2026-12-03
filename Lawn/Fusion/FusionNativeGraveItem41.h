#pragma once
#include "FusionSourceGraveItem41Rules.h"
#include <string>
class Board;class GridItem;
namespace Sexy {class Graphics;}
namespace LawnFusion {
bool InitializeNativeSourceNightGraves41(Board*,std::string* error=nullptr);
bool StepNativeSourceNightGraves41(Board*);
bool NativeSourceGraveItemWave41(Board*,int wave,bool final);
bool SummonNativeSourceGraveItem41(GridItem*);
bool SupplyNativeSourceGraveItem41(Board*);
GridItem* CreateNativeSourceGraveItem41(Board*,int col,int row);
bool DamageNativeSourceGraveItem41(GridItem*,int raw);
void UpdateNativeSourceGraveItem41(GridItem*);
void NativeSourceGraveItemRemoving41(GridItem*);
bool EnsureNativeSourceGraveItemVisuals41(Board*,std::string* error=nullptr);
bool DrawNativeSourceGraveItem41(GridItem*,Sexy::Graphics*);
}
