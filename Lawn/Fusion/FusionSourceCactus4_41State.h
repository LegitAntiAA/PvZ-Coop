#pragma once
#include <cstdint>
namespace LawnFusion {
inline bool SourceCactus4Kind41(uint16_t kind){return kind==21||kind==933||kind==1079||kind==1103||kind==1191;}
inline bool SourceUltimateCactus4Kind41(uint16_t kind){return kind==933||kind==1191;}
struct SourceCactus4_41State {
 bool rise=false,lanternGlow=false,superQueued=false;
 uint8_t doomFalseRemaining=20;
 int32_t killCount=0; // Actual Plant.killCount(+0x130), independent of attributeCount.
};
inline bool SourceCactus4_41Fresh(const SourceCactus4_41State&s)
{return !s.rise&&!s.lanternGlow&&!s.superQueued&&s.doomFalseRemaining==20&&!s.killCount;}
inline bool SourceCactus4_41FieldsValid(uint16_t kind,bool source,const SourceCactus4_41State&s)
{
 if(!source||!SourceCactus4Kind41(kind))return SourceCactus4_41Fresh(s);
 if(kind!=1079&&s.lanternGlow)return false;
 if(!SourceUltimateCactus4Kind41(kind)&&(s.superQueued||s.killCount))return false;
 return kind==1191?s.doomFalseRemaining<=20:s.doomFalseRemaining==20;
}
inline bool SourceCactus4ProjectileOrigin41(int from,uint16_t kind)
{return from==21&&kind==37||from==1103&&kind==47||from==1079&&(kind==38||kind==106)||(from==933||from==904)&&kind==100||from==1191&&kind==102;}
}
