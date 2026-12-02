#pragma once
#include "FusionAttributeClock41Rules.h"
#include "FusionPlantDamage41Rules.h"
#include "FusionSourceRandomRoster41.h"
#include <cmath>
#include <cstdint>
namespace LawnFusion {
inline bool SourceHypnoPumpkin41Kind(uint16_t kind){return kind==1205||kind==967;}
inline bool SourceHypnoPumpkin41Boss(uint16_t kind)
{const auto* fact=FindSourceRandomNpc41Fact(kind);return fact&&(fact->flags&4);}
inline bool SourceHypnoPumpkin41ClockValid(const SourceAttributeClock41& c)
{return c.ready&&SourceAttributeClock41Valid(c)&&c.remaining>=0&&c.remaining<=1&&c.last>=0&&c.last<=1&&c.maximum==-1&&!c.completionPending&&!c.revision;}
inline uint8_t SourceHypnoPumpkin41Crack(int health,int maximum,uint8_t previous)
{
 // Actual HypnoPumpkin.ReplaceSprite: signed unchecked double, then I32 /3.
 const uint32_t twice=uint32_t(maximum)*2u;
 const int32_t signedTwice=twice<=0x7fffffffu?int32_t(twice):int32_t(int64_t(twice)-0x100000000LL);
 const int lower=maximum/3,upper=signedTwice/3;
 if(health>upper)return 0;
 if(health>lower&&health<upper)return 1;
 if(health<lower)return 2;
 return previous; // Neither equality writes any of the real GameObjects.
}
inline int32_t SourceHypnoPumpkin41Energy(int32_t count,int32_t value)
{
 const uint32_t raw=uint32_t(count)+uint32_t(value);
 return raw&0x80000000u?0:int32_t(raw); // Source unchecked Add, then negative clamp.
}
inline float SourceHypnoPumpkin41Adder(uint8_t status)
{return status==4?.6f:status==5?1.2f:0.f;} // Ordinary world excludes TravelUltimate19/status6.
inline float SourceHypnoPumpkin41Reset(uint8_t status)
{return status==4?15.f:status==5?10.f:0.f;}
inline bool SourceHypnoPumpkin41StateValid(uint16_t kind,int32_t count,uint8_t mode,float hypnoTimer)
{
 if(kind==1205)return count==0&&mode==0&&hypnoTimer==0;
 return kind==967&&count>=0&&mode==(count<50?4:5)&&std::isfinite(hypnoTimer)&&hypnoTimer>0&&hypnoTimer<=15;
}
}
