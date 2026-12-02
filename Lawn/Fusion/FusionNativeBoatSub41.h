#pragma once
#include "FusionSourceGraph313.h"
#include "FusionExtendedZombie347Rules.h"
#include <string>
class Board;class Zombie;
namespace LawnFusion {
bool ApplyNativeBoatSub41Body(Zombie*,int damage);
bool CanPopNativeBoat71_41(Zombie*,std::string*error=nullptr);
bool NativeBoatSub41Death(Zombie*);
bool SetNativeImpOriginalRow41(Zombie*,int row);
bool StartNativeImp37_41(Zombie*);
int NativeImpGravityRowDelta41(const Zombie*);
}
