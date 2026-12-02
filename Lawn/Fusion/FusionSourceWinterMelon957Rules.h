#pragma once
#include "FusionShooterParent41Rules.h"
#include <cmath>
#include <cstdint>
namespace LawnFusion {
// Actual957 Animator states, with the shared real Shooter parent receiver.
enum class SourceWinterMelon957Phase:uint8_t {Idle,Preshoot,Shooting,Summon};
struct SourceWinterMelon957State {
 bool ready=false,shooting=false,summoning=false,summonQueued=false;
 SourceWinterMelon957Phase phase=SourceWinterMelon957Phase::Idle;
 float seconds=0,countdown=0;
 bool blending=false;
 SourceWinterMelon957Phase outgoing=SourceWinterMelon957Phase::Idle;
 float outgoingSeconds=0,fadeElapsed=0,fadeDuration=0;
 SourceShooterParent41State parent;
};
inline float SourceWinterMelon957Duration(SourceWinterMelon957Phase p)
{return p==SourceWinterMelon957Phase::Preshoot?.6666667f:p==SourceWinterMelon957Phase::Summon?6.f:2.f;}
inline bool SourceWinterMelon957Valid(const SourceWinterMelon957State&s)
{
 if(uint8_t(s.phase)>3||uint8_t(s.outgoing)>3||!std::isfinite(s.seconds)||!std::isfinite(s.countdown)||
  !std::isfinite(s.outgoingSeconds)||!std::isfinite(s.fadeElapsed)||!std::isfinite(s.fadeDuration)||!SourceShooterParent41StateValid(s.parent))return false;
 if(!s.ready)return !s.shooting&&!s.summoning&&!s.summonQueued&&s.phase==SourceWinterMelon957Phase::Idle&&!s.seconds&&!s.countdown&&!s.blending&&
  s.outgoing==SourceWinterMelon957Phase::Idle&&!s.outgoingSeconds&&!s.fadeElapsed&&!s.fadeDuration&&SourceShooterParent41Fresh(s.parent);
 if(s.seconds<0||s.seconds>SourceWinterMelon957Duration(s.phase)||s.countdown<0||s.countdown>.525001f||
  (s.summonQueued&&!s.summoning))return false;
 if(!s.blending)return s.outgoing==SourceWinterMelon957Phase::Idle&&!s.outgoingSeconds&&!s.fadeElapsed&&!s.fadeDuration;
 return s.outgoingSeconds>=0&&s.outgoingSeconds<=SourceWinterMelon957Duration(s.outgoing)&&s.fadeElapsed>=0&&
  (s.fadeDuration==.25f||s.fadeDuration==.02f)&&s.fadeElapsed<=s.fadeDuration;
}
inline bool SourceWinterMelon957Fresh(const SourceWinterMelon957State&s)
{return !s.ready&&SourceWinterMelon957Valid(s);}
}
