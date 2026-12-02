#pragma once
#include "FusionShooterParent41Rules.h"
#include <cmath>
namespace LawnFusion {
// ProtalPea has one looping idle layer and one additive, nonlooping shoot
// state. Its AnyState trigger can re-enter shoot after the fixed .25s fade.
struct SourcePortalPea41State {
 bool ready=false,queued=false,shooting=false,outgoingShooting=false;
 float seconds=0,outgoingSeconds=0,fadeRemaining=0,countdown=0;
 SourceShooterParent41State parent;
};
inline bool SourcePortalPea41Valid(const SourcePortalPea41State&s)
{
 if(!SourceShooterParent41StateValid(s.parent)||!std::isfinite(s.seconds)||!std::isfinite(s.outgoingSeconds)||
    !std::isfinite(s.fadeRemaining)||!std::isfinite(s.countdown))return false;
 if(!s.ready)return !s.queued&&!s.shooting&&!s.outgoingShooting&&!s.seconds&&!s.outgoingSeconds&&!s.fadeRemaining&&!s.countdown&&SourceShooterParent41Fresh(s.parent);
 return s.seconds>=0&&s.seconds<=1&&s.outgoingSeconds>=0&&s.outgoingSeconds<=1&&s.fadeRemaining>=0&&s.fadeRemaining<=.25f&&s.countdown>=0&&s.countdown<=1.050001f&&
  (s.shooting||(!s.seconds&&!s.fadeRemaining))&&(s.fadeRemaining>0||(!s.outgoingShooting&&!s.outgoingSeconds))&&(s.outgoingShooting||!s.outgoingSeconds);
}
}
