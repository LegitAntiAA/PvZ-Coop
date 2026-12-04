#pragma once
#include <array>
#include <cmath>
#include <cstdint>
namespace LawnFusion {
inline bool SourceCannonPosition41Kind(uint16_t kind)
{switch(kind){case 65:case 68:case 69:case 73:case 83:case 84:case 166:case 187:case 192:return true;default:return false;}}
inline bool SourceCannonPosition41Valid(bool source41,uint16_t kind,const std::array<float,2>&position)
{return std::isfinite(position[0])&&std::isfinite(position[1])&&((source41&&SourceCannonPosition41Kind(kind))||(position[0]==0&&position[1]==0));}
}
