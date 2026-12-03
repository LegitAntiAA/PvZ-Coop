#pragma once
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
namespace LawnFusion {
struct SourceStarMission41View {
 int32_t count=0;
 float timer=0,previousSun=0;
 uint8_t result=0,endResult=0,startEndResult=0;
 bool complete=false,end=false;
 bool operator==(const SourceStarMission41View&)const=default;
};
inline bool SourceStarMission41HasTarget(uint16_t level)
{return (level>=1&&level<=6)||(level>=13&&level<=18)||(level>=25&&level<=30);}
inline SourceStarMission41View FreshSourceStarMission41(uint8_t mode,uint16_t level)
{
 SourceStarMission41View m;if(mode!=10)return m;
 if(level==3)m.timer=-1;
 if(level==13||level==14||level==16||level==27||level==28)m.endResult=m.startEndResult=1;
 return m;
}
inline bool SourceStarMission41Valid(uint8_t mode,uint16_t level,const SourceStarMission41View&m)
{
 if(mode!=10||!SourceStarMission41HasTarget(level))return m==SourceStarMission41View{};
 return std::isfinite(m.timer)&&std::isfinite(m.previousSun)&&m.result<=2&&m.endResult<=2&&m.startEndResult<=2&&
  (m.complete==(m.result!=0))&&(level==3||(!m.timer&&!m.previousSun))&&
  ((level==13||level==14||level==16||level==27||level==28)?m.endResult<=1&&m.startEndResult<=1:!m.endResult&&!m.startEndResult);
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
