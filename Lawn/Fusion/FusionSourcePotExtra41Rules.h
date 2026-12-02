#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion {
// IcePot.Update5416A0: its own field+278, not the Attribute countdown.
struct SourcePotExtra41State { float iceElapsed=0; uint16_t bloverDelayTicks=0; bool hypnoAlternate=false; };
inline bool SourcePotExtra41Kind(uint16_t kind){return kind==1287||kind==1437||kind==1380;}
inline bool SourcePotExtra41StateValid(uint16_t kind,bool source,const SourcePotExtra41State& s)
{
 return std::isfinite(s.iceElapsed)&&s.iceElapsed>=0&&s.iceElapsed<=10&&
  ((source&&kind==1287)||s.iceElapsed==0)&&s.bloverDelayTicks<=100&&
  ((source&&kind==1437)||s.bloverDelayTicks==0)&&((source&&kind==1380)||!s.hypnoAlternate);
}
inline uint16_t SourceIcePot41Replacement(uint16_t kind)
{
 switch(kind){case 1057:return 13;case 1283:return 3;case 1289:return 24;case 1422:return 4;default:return 0xffff;}
}
// Called once PER MATCHING RECEIVER in source list order. Strict >10; no carry.
inline bool StepSourceIcePot41(SourcePotExtra41State& s,float delta)
{
 s.iceElapsed+=delta;if(s.iceElapsed<=10.f)return false;s.iceElapsed=0;return true;
}
}
