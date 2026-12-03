#pragma once
#include "FusionPlantDamage41Rules.h"
#include <algorithm>
namespace LawnFusion {
// Actual UltimateBamboo.storedDamage270 is signed I32 and all writers are unchecked.
inline int32_t SourceUltimateBamboo980Add41(int32_t a,int32_t b)
{return std::bit_cast<int32_t>(uint32_t(a)+uint32_t(b));}
inline int32_t SourceUltimateBamboo980Mul41(int32_t a,int32_t b)
{return std::bit_cast<int32_t>(uint32_t(a)*uint32_t(b));}
inline int32_t SourceUltimateBamboo980Drain41(int32_t maximum,int32_t stored)
{
 int32_t take=PlantDamageSourceInt32(PlantDamageF32(float(maximum)*.01f));
 if(stored>1000000){const float excess=PlantDamageF32(float(stored-1000000)/1000000.f);
  const float root=PlantDamageF32(std::sqrt(excess));
  const float product=PlantDamageF32(PlantDamageF32(root*float(take))*-.2f);
  const int32_t adjusted=SourcePlantDamage41Subtract(take,PlantDamageSourceInt32(product));
  take=(std::max)(take,adjusted);
 }
 return (std::max)(int32_t(1),take); // theStatus25 /3 is TravelUltimate32 only, outside ordinary profile.
}
inline bool SourceUltimateBamboo980Immune41(uint16_t kind)
{switch(kind){case 44:case 46:case 231:case 244:case 247:case 260:case 261:case 339:return true;default:return false;}}
inline int32_t SourceUltimateBamboo980ToInt41(int64_t value)
{return value>=2147483648LL?(std::numeric_limits<int32_t>::max)():std::bit_cast<int32_t>(uint32_t(value));}
}
