#pragma once
#include "FusionPlantAttack41Rules.h"
#include "FusionAttributeClock41Rules.h"
#include <algorithm>
#include <cmath>
namespace LawnFusion {
inline constexpr auto kSourcePeaPumpkinEmpty41=SourceAttackPhase41::PeaPumpkinEmpty;
inline constexpr auto kSourcePeaPumpkinShoot41=SourceAttackPhase41::PeaPumpkinShoot;
inline bool SourcePeaPumpkinPhase41(SourceAttackPhase41 p)
{return p==kSourcePeaPumpkinEmpty41||p==kSourcePeaPumpkinShoot41;}
struct SourcePeaPumpkinRecipient41 {uint16_t kind;int count;};
// Actual PeaPumpkin..cctor566110 dictionary, in source insertion order.
inline constexpr SourcePeaPumpkinRecipient41 kSourcePeaPumpkinRecipients41[]={
 {0,1},{1030,2},{1090,3},{1032,4},{1168,6},{1471,6},{1412,1},
 {1319,1},{1320,2},{1321,3},{1322,4},{1385,1},{1386,2},{1387,3},{1388,4},
 {1001,1},{1008,2},{1108,3},{1017,4},{1005,1},{901,4},{301,6},{1331,6},
 {1034,1},{1105,2},{1107,3},{1106,4},{1165,6},{1267,1},{1268,2},{1269,3},
 {1270,4},{1292,6},{1194,1},{907,4},{971,4},{1020,1},{1208,1},{1306,4},
 {985,6},{1443,1},{5001,1}};
inline int SourcePeaPumpkinCount41(uint16_t kind)
{for(const auto&e:kSourcePeaPumpkinRecipients41)if(e.kind==kind)return e.count;return 0;}
inline bool SourcePeaPumpkinTimeline41Structural(SourcePlantAttack41Policy p,const SourceAttackTimeline41&t)
{
 if(p!=SourcePlantAttack41Policy::DamageOnly||!t.ready||!SourcePeaPumpkinPhase41(t.phase)||t.loops||
    t.nearZombie||t.shotConsumed||t.shoot2Queued||!std::isfinite(t.seconds)||t.seconds<0||
    (t.phase==kSourcePeaPumpkinEmpty41?t.seconds!=0:t.seconds>.41666666f))return false;
 if(!t.blending)return t.outgoing==SourceAttackPhase41::Idle&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration;
 if(t.phase!=kSourcePeaPumpkinShoot41||!SourcePeaPumpkinPhase41(t.outgoing)||t.outgoingLoops||
    !std::isfinite(t.outgoingSeconds)||!std::isfinite(t.fadeElapsed)||t.fadeElapsed<0||
    t.fadeElapsed>=.03813559f||t.fadeDuration!=.03813559f)return false;
 // A self restart comes from AnimShoot's completed marker, or the next >=3s
 // AttributeEvent. Null-motion New State has no clip or independent clock.
 return t.outgoing==kSourcePeaPumpkinEmpty41?t.outgoingSeconds==0:
  t.outgoingSeconds>=.25f&&t.outgoingSeconds<=.41666666f;
}
inline bool SourcePeaPumpkinTimeline41Valid(const SourceAttackTimeline41&t,uint32_t marker)
{return SourcePeaPumpkinTimeline41Structural(SourcePlantAttack41Policy::DamageOnly,t)&&
 marker==(t.phase==kSourcePeaPumpkinShoot41&&t.seconds>=.25f?1u:0u);}
inline bool SourcePeaPumpkinClock41Valid(const SourceAttributeClock41& c)
{
 // Actual whitelist maximum initialized interval3; property sets2*interval,
 // then min countdown3. Current Doom mutable intervals never exceed1.5.
 return c.ready&&SourceAttributeClock41Valid(c)&&c.remaining>=0&&c.remaining<=6&&c.last>=0&&c.last<=6&&
  c.maximum==-1&&!c.completionPending&&!c.revision;
}
inline void SourcePeaPumpkinClearFade41(SourceAttackTimeline41&t)
{t.blending=false;t.outgoing=SourceAttackPhase41::Idle;t.outgoingLoops=0;t.outgoingSeconds=t.fadeElapsed=t.fadeDuration=0;}
// One native tick's pre-existing trigger is consumed at most once. Triggers
// written by the real callback are visible to the next Animator update.
inline bool TryStepSourcePeaPumpkinTimeline41(SourceAttackTimeline41&t,uint32_t&marker,float speed,float dt,
 bool& priorTrigger,float&advanced,bool&event)
{
 advanced=0;event=false;
 if(!SourcePeaPumpkinTimeline41Valid(t,marker)||!std::isfinite(speed)||speed<=0||!std::isfinite(dt)||dt<0)return false;
 if(priorTrigger&&t.shootQueued&&!t.blending){
  t.blending=true;t.outgoing=t.phase;t.outgoingSeconds=t.seconds;t.outgoingLoops=0;t.fadeElapsed=0;t.fadeDuration=.03813559f;
  t.phase=kSourcePeaPumpkinShoot41;t.seconds=0;t.shootQueued=false;marker=0;priorTrigger=false;
 }
 float take=dt;enum Boundary{None,Marker,Fade};Boundary edge=None;
 const float rate=2.f*speed;
 const auto limit=[&](float seconds,Boundary candidate){if(seconds>=0&&seconds<=take){take=seconds;edge=candidate;}};
 if(t.phase==kSourcePeaPumpkinShoot41&&!marker)limit((.25f-t.seconds)/rate,Marker);
 if(t.blending)limit(.03813559f-t.fadeElapsed,Fade);
 if(t.phase==kSourcePeaPumpkinShoot41)t.seconds=(std::min)(.41666666f,t.seconds+take*rate);
 if(t.blending){
  if(t.outgoing==kSourcePeaPumpkinShoot41)t.outgoingSeconds=(std::min)(.41666666f,t.outgoingSeconds+take*rate);
  t.fadeElapsed+=take;
 }
 if(edge==Marker)t.seconds=.25f;
 if(t.phase==kSourcePeaPumpkinShoot41&&!marker&&t.seconds>=.25f){marker=1;event=true;}
 if(edge==Fade)SourcePeaPumpkinClearFade41(t);
 advanced=take;return SourcePeaPumpkinTimeline41Valid(t,marker);
}
}
