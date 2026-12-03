#pragma once
#include <array>
#include <cmath>
#include <cstdint>
namespace LawnFusion {
struct SourceNpcCard22Profile41 {uint16_t kind;int32_t cost;};
inline constexpr SourceNpcCard22Profile41 sourceNpcCards22_41[]={{0,25},{2,50},{4,100},{9,125},{15,300},{16,400},{35,500}};
inline constexpr uint16_t sourcePlantCards22_41[]={1,10,8,239};
struct SourceNpcCards22View41 {std::array<float,7> elapsed{};bool operator==(const SourceNpcCards22View41&)const=default;};
inline bool SourceNpcCards22Valid41(bool enabled,uint8_t mode,uint16_t level,const SourceNpcCards22View41&s)
{
 if(!enabled||mode!=10||level!=22)return s==SourceNpcCards22View41{};
 for(float t:s.elapsed)if(!std::isfinite(t)||t<0||t>7.5f)return false;return true;
}
}
