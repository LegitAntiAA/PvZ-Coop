#pragma once
#include "FusionPlantAttack41Rules.h"
#include <algorithm>
#include <cmath>
namespace LawnFusion {
// Root reservations: E1 owns policy4/phases7..10. These are plain Plant
// shooting and the two real Pumpkin controller states, without Shooter fields.
inline constexpr auto kSourcePlainPlant41Policy=SourcePlantAttack41Policy::PlainPlant;
inline constexpr auto kSourcePumpkinIdle41=SourceAttackPhase41::PumpkinIdle;
inline constexpr auto kSourcePumpkinAction41=SourceAttackPhase41::PumpkinAction;
inline bool SourcePumpkinAttack41Kind(uint16_t k){return k==1327||k==1350;}
inline bool SourcePumpkinPhase41(SourceAttackPhase41 p){return p==kSourcePumpkinIdle41||p==kSourcePumpkinAction41;}
inline float SourcePumpkinActionDuration41(uint16_t k){return k==1327?1.6666666f:.75f;}
inline float SourcePumpkinMarker41(uint16_t k,unsigned i)
{
 constexpr float fume[]={.33333334f,.43333334f,.53333336f,.6333333f};
 return k==1327?(i?2.f:.5f):i<4?fume[i]:2.f;
}
inline bool SourcePumpkinTimeline41Structural(SourcePlantAttack41Policy p,const SourceAttackTimeline41&t)
{
 if(!t.ready||!SourcePumpkinPhase41(t.phase)||(p!=SourcePlantAttack41Policy::DamageOnly&&p!=kSourcePlainPlant41Policy)||
    t.nearZombie||t.shotConsumed||t.shoot2Queued||!std::isfinite(t.seconds)||t.seconds<0||t.seconds>2)return false;
 if(!t.blending)return t.outgoing==SourceAttackPhase41::Idle&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration;
 return SourcePumpkinPhase41(t.outgoing)&&t.outgoing!=t.phase&&std::isfinite(t.outgoingSeconds)&&t.outgoingSeconds>=0&&t.outgoingSeconds<=2&&
  std::isfinite(t.fadeElapsed)&&t.fadeElapsed>=0&&t.fadeElapsed<.25f&&t.fadeDuration==.25f;
}
inline bool SourcePumpkinTimeline41Valid(uint16_t k,const SourceAttackTimeline41&t,uint32_t marker)
{
 if(!SourcePumpkinAttack41Kind(k)||!SourcePumpkinTimeline41Structural(k==1350?kSourcePlainPlant41Policy:SourcePlantAttack41Policy::DamageOnly,t))return false;
 const float duration=SourcePumpkinActionDuration41(k);
 const auto cursor=[&](SourceAttackPhase41 p,uint32_t loops,float seconds){return p==kSourcePumpkinIdle41?seconds<2.f:!loops&&seconds<=duration;};
 if(!cursor(t.phase,t.loops,t.seconds)||(t.blending&&!cursor(t.outgoing,t.outgoingLoops,t.outgoingSeconds)))return false;
 const bool action=t.phase==kSourcePumpkinAction41||(t.blending&&t.outgoing==kSourcePumpkinAction41);
 if(!action)return !marker;
 const float seconds=t.phase==kSourcePumpkinAction41?t.seconds:t.outgoingSeconds;
 unsigned reached=0;const unsigned count=k==1327?1:4;
 while(reached<count&&seconds>=SourcePumpkinMarker41(k,reached))++reached;
 return marker==reached;
}
inline void SourcePumpkinClearFade41(SourceAttackTimeline41&t)
{t.blending=false;t.outgoing=SourceAttackPhase41::Idle;t.outgoingLoops=0;t.outgoingSeconds=t.fadeElapsed=t.fadeDuration=0;}
inline void SourcePumpkinEnter41(SourceAttackTimeline41&t,SourceAttackPhase41 phase,uint32_t& marker)
{
 t.blending=true;t.outgoing=t.phase;t.outgoingLoops=t.loops;t.outgoingSeconds=t.seconds;t.fadeElapsed=0;t.fadeDuration=.25f;
 t.phase=phase;t.loops=0;t.seconds=0;
 if(phase==kSourcePumpkinAction41){t.shootQueued=false;marker=0;}
}
// One exact event/fade/exit boundary. Caller commits before a genuine callback
// and rebinds its full owner before spending the rest of the same native tick.
inline bool TryStepSourcePumpkinTimeline41(uint16_t kind,SourceAttackTimeline41&t,uint32_t&marker,float speed,float dt,float&advanced,int&event)
{
 event=-1;advanced=0;
 if(!SourcePumpkinTimeline41Valid(kind,t,marker)||!std::isfinite(speed)||speed<=0||!std::isfinite(dt)||dt<0)return false;
 const float duration=SourcePumpkinActionDuration41(kind),exit=duration*.75f;
 if(!t.blending){
  if(t.phase==kSourcePumpkinIdle41&&t.shootQueued)SourcePumpkinEnter41(t,kSourcePumpkinAction41,marker);
  else if(t.phase==kSourcePumpkinAction41&&t.seconds>=exit)SourcePumpkinEnter41(t,kSourcePumpkinIdle41,marker);
 }
 const auto rate=[&](SourceAttackPhase41 phase){return kind==1327&&phase==kSourcePumpkinAction41?1.f:speed;};
 float take=dt;enum Boundary{None,Marker,Fade,Exit};Boundary edge=None;float mark=0;
 const auto limit=[&](float seconds,Boundary candidate,float value){if(seconds>=0&&seconds<=take){take=seconds;edge=candidate;mark=value;}};
 const bool currentAction=t.phase==kSourcePumpkinAction41;
 const bool outgoingAction=t.blending&&t.outgoing==kSourcePumpkinAction41;
 const unsigned count=kind==1327?1:4;
 if((currentAction||outgoingAction)&&marker<count){
  const float at=currentAction?t.seconds:t.outgoingSeconds;
  limit((SourcePumpkinMarker41(kind,marker)-at)/rate(kSourcePumpkinAction41),Marker,SourcePumpkinMarker41(kind,marker));
 }
 if(t.blending)limit(.25f-t.fadeElapsed,Fade,0);
 else if(currentAction)limit((exit-t.seconds)/rate(t.phase),Exit,exit);
 const auto advance=[&](SourceAttackPhase41 phase,uint32_t&loops,float&seconds){
  seconds+=take*rate(phase);
  if(phase==kSourcePumpkinIdle41&&seconds>=2.f){const float whole=std::floor(seconds/2.f);loops+=uint32_t(whole);seconds=std::fmod(seconds,2.f);}
  else if(phase==kSourcePumpkinAction41)seconds=(std::min)(seconds,duration);
 };
 advance(t.phase,t.loops,t.seconds);if(t.blending){advance(t.outgoing,t.outgoingLoops,t.outgoingSeconds);t.fadeElapsed+=take;}
 if(edge==Marker){if(currentAction)t.seconds=mark;else t.outgoingSeconds=mark;}
 else if(edge==Exit)t.seconds=mark;
 // A fade boundary can coincide with a marker after a real speed change.
 // Dispatch that marker before retiring the outgoing clip.
 if((currentAction||outgoingAction)&&marker<count&&(currentAction?t.seconds:t.outgoingSeconds)>=SourcePumpkinMarker41(kind,marker))event=int(marker++);
 if(edge==Fade){SourcePumpkinClearFade41(t);if(t.phase==kSourcePumpkinIdle41)marker=0;}
 advanced=take;return SourcePumpkinTimeline41Valid(kind,t,marker);
}
inline bool SourcePumpkinStomachActive41(uint8_t hiddenHead,int available,unsigned index)
{
 const unsigned first=(unsigned(hiddenHead)+3u-unsigned(available))%3u;
 return (index+3u-first)%3u<unsigned(available);
}
inline bool SourcePumpkinSupplyTimer41Valid(uint16_t kind,bool source,float seconds)
{return std::isfinite(seconds)&&(source&&kind==1327?seconds>=0&&seconds<=40:seconds==0);}
inline bool SourcePumpkinChomperClass41(uint16_t k)
{
 // Actual current4.1 inheritance: both receiver lambdas use p is Chomper.
 switch(k){case 5:case 903:case 921:case 951:case 1011:case 1012:case 1013:case 1014:case 1015:case 1016:case 1174:case 1192:case 1241:case 1335:case 1456:case 1458:case 1462:case 1486:return true;default:return false;}
}
inline bool SourcePumpkinFumeTarget41(int status,bool controlled)
{
 if(status<0||controlled)return false;
 // Plant.SearchUniqueZombie4D2790 default1350 branch rejects7/10
 // after TypeMgr.IsTangkelp=false. It does not test beforeDying/HP.
 switch(status){case 1:case 3:case 7:case 9:case 10:case 12:case 16:case 20:case 21:case 22:case 23:case 24:case 44:return false;default:return true;}
}
}
