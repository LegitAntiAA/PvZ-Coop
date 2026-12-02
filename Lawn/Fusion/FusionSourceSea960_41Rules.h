#pragma once
#include "FusionPlantAttack41Rules.h"
#include <cmath>
#include <cstdint>
namespace LawnFusion {
// Three real source Animator layers: base uses sourceAttack41.timeline;
// shoot2 and knockback have separate canonical clip cursors and event cursors.
struct SourceSea960_41State {
 bool ready=false;uint8_t status=0;bool knockbackQueued=false;
 bool stemWritten=false;float stemLocalX=0,stemLocalY=0;uint8_t stemSortingRow=0;
 SourceAttackTimeline41 shoot2,knockback;uint32_t shoot2Events=0,knockbackEvents=0;
};
inline bool SourceSea960_41TimelineFresh(const SourceAttackTimeline41&t)
{return !t.ready&&t.phase==SourceAttackPhase41::Idle&&!t.loops&&!t.seconds&&!t.shootQueued&&!t.nearZombie&&!t.shotConsumed&&!t.shoot2Queued&&!t.blending&&t.outgoing==SourceAttackPhase41::Idle&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration;}
inline bool SourceSea960_41Fresh(const SourceSea960_41State&s)
{return !s.ready&&!s.status&&!s.knockbackQueued&&!s.stemWritten&&!s.stemLocalX&&!s.stemLocalY&&!s.stemSortingRow&&SourceSea960_41TimelineFresh(s.shoot2)&&SourceSea960_41TimelineFresh(s.knockback)&&!s.shoot2Events&&!s.knockbackEvents;}
inline bool SourceSea960_41FieldsValid(const SourceSea960_41State&s)
{return s.ready&&s.status<=3&&std::isfinite(s.stemLocalX)&&std::isfinite(s.stemLocalY)&&s.stemSortingRow<=5&&
 (s.stemWritten||(!s.stemLocalX&&!s.stemLocalY&&!s.stemSortingRow))&&
 !s.shoot2.shootQueued&&!s.shoot2.shoot2Queued&&!s.knockback.shootQueued&&!s.knockback.shoot2Queued;}
}
