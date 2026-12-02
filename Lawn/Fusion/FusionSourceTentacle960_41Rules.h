#pragma once
#include "FusionWorldActors269Rules.h"
#include <cmath>
#include <cstdint>
namespace LawnFusion {
// Actual Tentacle fields. waterPosition/row, damage, status and plant are the
// existing AUX targetXY/rawRow/parentDamage/type/parent carriers. count1 and
// readonly speed6 are source constants. The animation anchor uses real AUX age.
struct SourceTentacle960_41State {
 bool ready=false;
 FusionWorld269Reference targetZombie;
 bool grab=false,eat=false;
 float timer=0;
 int32_t grabAnchorAge=-1;
 uint8_t eventMask=0;
};
inline bool SourceTentacle960_41Fresh(const SourceTentacle960_41State&s)
{return !s.ready&&!s.targetZombie.id&&!s.targetZombie.token&&!s.grab&&!s.eat&&s.timer==0&&s.grabAnchorAge==-1&&!s.eventMask;}
inline bool SourceTentacle960_41Valid(const SourceTentacle960_41State&s)
{
 if(!s.ready||!FusionWorld269ReferenceValid(s.targetZombie)||!std::isfinite(s.timer)||s.timer<0||s.timer>15.02f||s.grabAnchorAge< -1||s.eventMask>1)return false;
 // Losing a target leaves grab/Animator untouched until the next null-target
 // update. idle2 remains active; another grab trigger has no transition there.
 return s.grabAnchorAge>=0||!s.eventMask;
}
}
