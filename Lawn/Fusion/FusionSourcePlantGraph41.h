#pragma once
#include "FusionShooterParent41Rules.h"
#include "FusionPlantAttack41Rules.h"
#include "FusionSourceGraph313.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
class Plant;
namespace LawnFusion {
struct NativePlant41Key;
struct SourcePlantGraph41Profile {
 const FusionSourceGraph313* graph=nullptr;
 const SourceAttackPhase41* phases=nullptr;
 bool additive=false;const char* baseIdle="idle";float baseIdleSpeed=1;
 bool shootIsBool=false; // Actual persistent Animator.Shooting, e.g. Source301.
 FusionSourceGraph313Param secondaryParameter=FusionSourceGraph313Param::Shoot2;
 bool(*readParameters)(const Plant*,FusionSourceGraph313Parameters&)=nullptr;
 // Canonical parameter flags only, no factories or gameplay callbacks.
 bool(*consumeParameters)(Plant*,FusionSourceGraph313TriggerMask consumed)=nullptr;
 // Optional genuine independent Animator layers, each with its own cursor.
 bool(*readState)(const Plant*,SourceAttackTimeline41&,uint32_t&)=nullptr;
 bool(*writeState)(Plant*,const SourceAttackTimeline41&,uint32_t)=nullptr;
 // Authoritative root motion is spent on the same segment before gameplay markers.
 bool(*applyRootMotion)(Plant*,const SourceAttackTimeline41&,const SourceAttackTimeline41&,float)=nullptr;
 // Actual direct Animator.CrossFade pairs absent from serialized controller edges.
 bool(*externalFade)(SourceAttackPhase41 from,SourceAttackPhase41 to,float seconds)=nullptr;
 FusionSourceGraph313Param primaryParameter=FusionSourceGraph313Param::Shoot; // Tail: real Block/Attack/etc queue without changing existing aggregates.
};
inline int SourcePlantGraph41Index(const SourcePlantGraph41Profile&p,SourceAttackPhase41 phase)
{for(unsigned i=0;i<p.graph->stateCount;++i)if(p.phases[i]==phase)return int(i);return -1;}
inline uint32_t SourcePlantGraph41Reached(const FusionSourceGraph313State&s,float seconds)
{uint32_t count=0;while(count<s.markerCount&&seconds>=s.markers[count].seconds)++count;return count;}
inline bool SourcePlantGraph41TimelineStructural(SourcePlantAttack41Policy policy,const SourceAttackTimeline41&t)
{
 const auto phase=unsigned(t.phase),outgoing=unsigned(t.outgoing);
 const auto valid=[](unsigned value){return value>=17&&value<=38;};
 if((policy!=SourcePlantAttack41Policy::Shooter&&policy!=SourcePlantAttack41Policy::DamageOnly&&policy!=SourcePlantAttack41Policy::PlainPlant)||!t.ready||!valid(phase)||t.nearZombie||t.shotConsumed||
    !std::isfinite(t.seconds)||t.seconds<0)return false;
 if(!t.blending)return outgoing==0&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration;
 return valid(outgoing)&&std::isfinite(t.outgoingSeconds)&&t.outgoingSeconds>=0&&
  std::isfinite(t.fadeElapsed)&&std::isfinite(t.fadeDuration)&&t.fadeElapsed>=0&&t.fadeElapsed<t.fadeDuration&&
  t.fadeDuration>0&&t.fadeDuration<=.5f*1.3333334f;
}
inline bool SourcePlantGraph41TimelineValid(const SourcePlantGraph41Profile&p,const SourceAttackTimeline41&t,uint32_t events,bool secondTrigger)
{
 if(!p.graph||!p.phases||!SourcePlantGraph41TimelineStructural(SourcePlantAttack41Policy::Shooter,t)||
    events>0xffff||(!secondTrigger&&t.shoot2Queued))return false;
 const int state=SourcePlantGraph41Index(p,t.phase);if(state<0)return false;
 const auto&current=p.graph->states[state];
 if(!FusionSourceGraph313CursorValid(current,{t.loops,t.seconds})||(events&255)!=SourcePlantGraph41Reached(current,t.seconds))return false;
 if(!t.blending)return !(events>>8);
 const int outgoing=SourcePlantGraph41Index(p,t.outgoing);if(outgoing<0)return false;
 const auto&previous=p.graph->states[outgoing];
 if(!FusionSourceGraph313CursorValid(previous,{t.outgoingLoops,t.outgoingSeconds})||
    (events>>8)!=SourcePlantGraph41Reached(previous,t.outgoingSeconds))return false;
 const auto matches=[&](const FusionSourceGraph313Edge*edges,unsigned count){
  for(unsigned i=0;i<count;++i)if(edges[i].target==state&&edges[i].fixedDuration&&edges[i].duration==t.fadeDuration)return true;
  return false;
 };
 return matches(previous.edges,previous.edgeCount)||matches(p.graph->layers[0].any,p.graph->layers[0].anyCount)||
  (p.externalFade&&p.externalFade(t.outgoing,t.phase,t.fadeDuration));
}
inline FusionSourceGraph313View SourcePlantGraph41View(const SourcePlantGraph41Profile&p,const SourceAttackTimeline41&t)
{
 const auto state=uint8_t(SourcePlantGraph41Index(p,t.phase));
 return {state,t.blending?uint8_t(SourcePlantGraph41Index(p,t.outgoing)):state,
  t.outgoingSeconds,t.fadeElapsed,t.fadeDuration,false};
}
inline FusionSourceGraph313Parameters SourcePlantGraph41Input(const SourcePlantGraph41Profile&p,const SourceAttackTimeline41&t,float speed)
{
 FusionSourceGraph313Parameters input;input.speed=speed;
 if(p.shootIsBool)input.shooting=t.shootQueued;
 else if(t.shootQueued)input.triggers|=FusionSourceGraph313Trigger(p.primaryParameter);
 if(t.shoot2Queued)input.triggers|=FusionSourceGraph313Trigger(p.secondaryParameter);
 return input;
}
inline void SourcePlantGraph41ClearFade(SourceAttackTimeline41&t,uint32_t&events)
{t.blending=false;t.outgoing=SourceAttackPhase41::Idle;t.outgoingLoops=0;t.outgoingSeconds=t.fadeElapsed=t.fadeDuration=0;events&=255;}
inline bool ReadNativeSourcePlantGraph41Input(const Plant*p,const SourcePlantGraph41Profile&profile,
 const SourceAttackTimeline41&t,float speed,FusionSourceGraph313Parameters&out)
{
 out=SourcePlantGraph41Input(profile,t,speed);
 return !profile.readParameters||profile.readParameters(p,out);
}
inline bool SourcePlantGraph41Enter(const SourcePlantGraph41Profile&p,SourceAttackTimeline41&t,uint32_t&events,
 const FusionSourceGraph313Edge&edge,FusionSourceGraph313TriggerMask consumed)
{
 if(edge.target>=p.graph->stateCount||!edge.fixedDuration||!std::isfinite(edge.offset)||edge.offset<0||edge.offset>=1)return false;
 const auto old=events&255;
 if(edge.duration>0){t.blending=true;t.outgoing=t.phase;t.outgoingLoops=t.loops;t.outgoingSeconds=t.seconds;
  t.fadeElapsed=0;t.fadeDuration=edge.duration;events=old<<8;}
 else {SourcePlantGraph41ClearFade(t,events);events=0;}
 t.phase=p.phases[edge.target];t.loops=0;t.seconds=edge.offset*p.graph->states[edge.target].duration;
 events=(events&0xff00)|SourcePlantGraph41Reached(p.graph->states[edge.target],t.seconds);
 if(!p.shootIsBool&&(consumed&FusionSourceGraph313Trigger(p.primaryParameter)))t.shootQueued=false;
 if(consumed&FusionSourceGraph313Trigger(p.secondaryParameter))t.shoot2Queued=false;
 return true;
}
bool ReadNativeSourcePlantGraph41State(const Plant*,const SourcePlantGraph41Profile&,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourcePlantGraph41State(Plant*,const SourcePlantGraph41Profile&,const SourceAttackTimeline41&,uint32_t);
using SourcePlantGraphEventCallback41=bool(*)(Plant*,FusionSourceGraph313Event,int32_t);
// The caller converts an actual normalized CrossFade to source seconds using
// its actual outgoing duration. Direct Play uses zero fade through this core.
bool CrossFadeNativeSourcePlantGraph41(const NativePlant41Key&,const SourcePlantGraph41Profile&,
 SourceAttackPhase41 target,float durationSeconds,SourcePlantGraphEventCallback41);
inline bool PlayNativeSourcePlantGraph41(const NativePlant41Key&key,const SourcePlantGraph41Profile&p,
 SourceAttackPhase41 target,SourcePlantGraphEventCallback41 callback)
{return CrossFadeNativeSourcePlantGraph41(key,p,target,0.f,callback);}

// Commits clocks/fades/event cursors before callbacks, then rebinds the full
// owner key. No Plant pointer, metadata/vector reference or trigger copy spans
// gameplay. Source callbacks may append new triggers without losing them.
bool AdvanceNativeSourcePlantGraph41(const NativePlant41Key&,const SourcePlantGraph41Profile&,
 float elapsed,bool secondTrigger,SourcePlantGraphEventCallback41);
// Capture shared triggers before all layers; consume their union after all.
bool AdvanceNativeSourcePlantGraphs41(const NativePlant41Key&,const SourcePlantGraph41Profile*const*,
 unsigned count,float elapsed,const bool*secondTriggers,SourcePlantGraphEventCallback41);
}
