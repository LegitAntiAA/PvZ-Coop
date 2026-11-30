#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion {
struct SourceUltimateGatling41State {
 bool ready=false,gun=false;
 uint8_t mode=0; // Kaiji, idle, shoot, shoot_loop, Bigshoot.
 float seconds=0,gunWait=0,rate=1;
};
inline bool SourceUltimateGatling41StateValid(uint16_t kind,bool source,const SourceUltimateGatling41State& s)
{
 if(!source||kind!=927)return !s.ready&&!s.gun&&!s.mode&&!s.seconds&&!s.gunWait&&s.rate==1;
 return s.ready&&s.mode<=4&&std::isfinite(s.seconds)&&s.seconds>=0&&s.seconds<4&&
  std::isfinite(s.gunWait)&&s.gunWait>=0&&s.gunWait<=.076f&&(!s.gun||s.mode==4)&&
  (s.rate==1||s.rate==1.5f||s.rate==2);
}
}
