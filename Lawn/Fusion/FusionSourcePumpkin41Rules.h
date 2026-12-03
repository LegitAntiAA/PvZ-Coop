#pragma once
#include "FusionAttributeClock41Rules.h"
#include "FusionSourceHypnoPumpkin41Rules.h"
#include "FusionSourcePumpkinAttack41Rules.h"
#include "FusionSourcePeaPumpkin41Rules.h"
#include "FusionSourcePotBuff41Rules.h"
#include "FusionPlantDamage41Rules.h"
namespace LawnFusion {
inline bool SourcePumpkin41Kind(uint16_t k){return SourceHypnoPumpkin41Kind(k)||k==1202||k==935||k==1318||k==1327||k==1349||k==1350||k==1413||k==1435||k==1436||k==1464;}
inline bool SourcePumpkin41ClockKind(uint16_t k){return SourceHypnoPumpkin41Kind(k)||k==1202||k==1318||k==1327||k==1349||k==1435||k==1436;}
inline bool SourcePumpkin41ClickKind(uint16_t k){return k==1413||k==1436;}
inline bool SourcePumpkin41ClockValid(uint16_t kind,const SourceAttributeClock41& c)
{
 if(SourceHypnoPumpkin41Kind(kind))return SourceHypnoPumpkin41ClockValid(c);
 if(kind==1318)return SourcePeaPumpkinClock41Valid(c);
 const float maximum=kind==1327?1.f:(kind==1349||kind==1202)?3.f:kind==1435?.02f:kind==1436?5.f:-1.f;
 return maximum>=0&&c.ready&&SourceAttributeClock41Valid(c)&&c.remaining>=0&&c.remaining<=maximum&&
  c.last>=0&&c.last<=maximum&&c.maximum==-1&&!c.completionPending&&!c.revision;
}
inline uint8_t SourcePumpkinCrack41(int health,int maximum)
{
 // Actual Lawnf.GetCrackStatus8847D0 calls ValueBetweenB16D90:
 // lower < value && value <= upper, using float casts/operations.
 const float value=float(health),full=float(maximum),high=(full+full)/3.f;
 return value>high?0:value>full/3.f&&value<=high?1:2;
}
inline int SourceJalaPumpkinBiteDamage41(int currentAttack,int32_t count,uint8_t crack)
{
 float raw=(1.f+float(count)/600.f)*float(currentAttack);
 if(crack==1)raw*=.6666666865348816f;else if(crack==2)raw*=.3333333432674408f;
 return PlantDamageSourceInt32(raw);
}
inline int SourceThreePumpkinDamage41(int64_t resolved,int report)
{
 // Actual DamageInfo.damage is I64, converted once to F32 before * .2.
 const float factor=report==14||(report>=0&&SourcePotBuff41CanMix14(uint16_t(report)))?4.f:1.f;
 return PlantDamageSourceInt32((float(resolved)*.2f)*factor);
}
inline int SourcePuffPumpkinDamage41(int damage,int health,int maximum)
{return SourcePumpkinCrack41(health,maximum)<=1?damage/2:damage;}
}
