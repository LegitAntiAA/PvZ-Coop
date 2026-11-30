#pragma once
#include <cmath>
#include <cstdint>
#include <span>
namespace LawnFusion {
struct SourceFumeRain41State {float startX=0,cloudY=0;int32_t damage=0;uint8_t wave=0,wait=15;};
inline bool SourceFumeRain41StateValid(uint16_t kind,bool source,std::span<const SourceFumeRain41State> waves)
{
 if(waves.size()>65535||((kind!=1492||!source)&&!waves.empty()))return false;
 for(const auto&s:waves)if(!std::isfinite(s.startX)||!std::isfinite(s.cloudY)||s.damage<0||s.wave>=3||!s.wait||s.wait>15)return false;
 return true;
}
}
