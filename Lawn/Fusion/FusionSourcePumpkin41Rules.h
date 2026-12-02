#pragma once
#include "FusionAttributeClock41Rules.h"
namespace LawnFusion {
inline bool SourcePumpkin41Kind(uint16_t k){return k==1349||k==1464;}
inline bool SourcePumpkin41ClockKind(uint16_t k){return k==1349;}
inline bool SourcePumpkin41ClockValid(uint16_t kind,const SourceAttributeClock41& c)
{
 return kind==1349&&c.ready&&SourceAttributeClock41Valid(c)&&c.remaining>=0&&c.remaining<=3&&
  c.last>=0&&c.last<=3&&c.maximum==-1&&!c.completionPending&&!c.revision;
}
inline uint8_t SourcePumpkinCrack41(int health,int maximum)
{
 // Actual Lawnf.GetCrackStatus8847D0 calls ValueBetweenB16D90:
 // lower < value && value <= upper, using float casts/operations.
 const float value=float(health),full=float(maximum),high=(full+full)/3.f;
 return value>high?0:value>full/3.f&&value<=high?1:2;
}
inline int SourcePuffPumpkinDamage41(int damage,int health,int maximum)
{return SourcePumpkinCrack41(health,maximum)<=1?damage/2:damage;}
}
