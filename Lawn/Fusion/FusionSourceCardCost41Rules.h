#pragma once
#include <bit>
#include <cstdint>
namespace LawnFusion {
inline constexpr uint8_t SourceCardSnowCost41=1,SourceCardNightCost41=2;
inline bool SourceCardCostFlags41Valid(uint8_t flags){return !(flags&~uint8_t(3));}
inline int32_t SourceCardCostAdd41(int32_t value,int32_t delta)
{return std::bit_cast<int32_t>(uint32_t(value)+uint32_t(delta));}
// CardUI.MushroomExtraCost43E030 / Start43EC50 exact raw PlantType set.
inline bool SourceCardNightExtra41Kind(uint16_t kind)
{return (kind>=6&&kind<=11)||kind==19||kind==25||(kind>=42&&kind<=44)||(kind>=358&&kind<=360)||kind==362;}
inline void SourceCoffeeCardCost211_41(int32_t&cost,uint8_t&flags,bool extra)
{
 if(flags&SourceCardSnowCost41){flags&=~SourceCardSnowCost41;cost=SourceCardCostAdd41(cost,-75);if(extra)cost=SourceCardCostAdd41(cost,-75);}
 if(flags&SourceCardNightCost41){flags&=~SourceCardNightCost41;cost=SourceCardCostAdd41(cost,-75);if(extra)cost=SourceCardCostAdd41(cost,-75);}
}
}
