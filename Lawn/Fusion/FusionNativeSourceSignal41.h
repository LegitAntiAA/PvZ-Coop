#pragma once
#include <cstdint>
class Zombie;
namespace LawnFusion {
constexpr bool NativeSourceSignalRecipient41(uint16_t kind,bool red)
{return red?(kind==94||kind==95||kind==99):(kind==93||kind==96);}
bool CanApplyNativeSourceSignalBreakdown41(Zombie*,int column,int row,bool red);
bool ApplyNativeSourceSignalBreakdown41(Zombie*,int column,int row,bool red);
}
