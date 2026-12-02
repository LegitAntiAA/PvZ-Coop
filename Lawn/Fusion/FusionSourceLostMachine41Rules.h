#pragma once
#include <algorithm>
#include <cstdint>
#include <limits>
namespace LawnFusion {
constexpr bool FusionLostMachine41Kind(uint16_t kind)
{return kind==92||kind==93||kind==94||kind==99;}
constexpr bool FusionLostMachine41SignalKind(uint16_t kind)
{return kind==93||kind==94||kind==99;}
inline int SourceLostMachineIceHealth41(int maximum,bool existingArmor)
{
 //6A6560: signed LONG product, /1000 toward zero, then ToInt upper saturation.
 return int((std::min)(int64_t((std::numeric_limits<int>::max)()),int64_t(maximum)*(existingArmor?1100:370)/1000));
}
inline uint8_t SourceLostMachineCrack41(int hp,int full)
{
 const float health=float(hp),maximum=float(full);
 return health>(maximum+maximum)/3.f?0:health>maximum/3.f?1:2;
}
}
