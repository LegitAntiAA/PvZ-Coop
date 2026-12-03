#pragma once
#include "FusionStarSubmit41Rules.h"
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
namespace LawnFusion {
struct SourceStarMission41View {
 int32_t count=0,submitCount=0;
 float timer=0,previousSample41=0;
 uint8_t result=0,endResult=0,startEndResult=0;
 bool complete=false,end=false;
 bool operator==(const SourceStarMission41View&)const=default;
};
inline bool SourceStarMission41HasTarget(uint16_t level)
{return (level>=1&&level<=6)||(level>=13&&level<=18)||(level>=25&&level<=30)||(level>=37&&level<=42)||(level>=49&&level<=54)||(level>=61&&level<=66);}
inline uint8_t SourceStarMission41InitialEnd(uint16_t level)
{
 switch(level){case 13:case 14:case 16:case 27:case 28:case 37:case 39:case 42:return 1;
 case 49:case 52:case 53:case 61:case 64:return 2;default:return 0;}
}
inline SourceStarMission41View FreshSourceStarMission41(uint8_t mode,uint16_t level)
{
 SourceStarMission41View m;if(mode!=10)return m;
 if(level==3||level==63)m.timer=-1;
 m.endResult=m.startEndResult=SourceStarMission41InitialEnd(level);
 return m;
}
inline bool SourceStarMission41Valid(uint8_t mode,uint16_t level,const SourceStarMission41View&m)
{
 if(mode!=10||!SourceStarMission41HasTarget(level))return m==SourceStarMission41View{};
 return std::isfinite(m.timer)&&std::isfinite(m.previousSample41)&&m.result<=2&&m.endResult<=2&&m.startEndResult<=2&&
  (FindSourceStarSubmit41(level)||!m.submitCount)&&(m.complete==(m.result!=0))&&(level==3||level==63||(!m.timer&&!m.previousSample41))&&
  (!m.endResult||m.endResult==SourceStarMission41InitialEnd(level))&&(!m.startEndResult||m.startEndResult==SourceStarMission41InitialEnd(level));
}
inline bool SourceStarMissionResults41Valid(uint8_t mode,const std::array<uint64_t,3>&bits)
{
 if(mode!=10)return bits==std::array<uint64_t,3>{};
 if(bits[2]>>16)return false;
 for(uint64_t word:bits)if(word&(word>>1)&UINT64_C(0x5555555555555555))return false;
 return true;
}
inline uint8_t SourceStarMissionResult41(const std::array<uint64_t,3>&bits,int level)
{return level>=1&&level<=72?uint8_t((bits[(level-1)/32]>>(2*((level-1)%32)))&3):0;}
inline void SetSourceStarMissionResult41(std::array<uint64_t,3>&bits,int level,uint8_t result)
{
 if(level<1||level>72||result>2)return;
 const int shift=2*((level-1)%32);auto&word=bits[(level-1)/32];word=(word&~(uint64_t{3}<<shift))|(uint64_t{result}<<shift);
}
}
