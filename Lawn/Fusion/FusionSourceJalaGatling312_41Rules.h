#pragma once
#include "FusionSourcePlantGraph41.h"
#include <cmath>
namespace LawnFusion {
struct SourceJalaGatling312_41State {bool dragon=false;float backAlpha=0;SourceAttackTimeline41 secondary;uint32_t secondaryEvents=0;};
inline bool SourceJalaGatling312Fresh41(const SourceJalaGatling312_41State&s)
{
 const auto&t=s.secondary;return !s.dragon&&!s.backAlpha&&!t.ready&&t.phase==SourceAttackPhase41::Idle&&!t.loops&&!t.seconds&&!t.shootQueued&&!t.nearZombie&&!t.shotConsumed&&!t.shoot2Queued&&
 !t.blending&&t.outgoing==SourceAttackPhase41::Idle&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration&&!s.secondaryEvents;
}
bool ReadNativeSourceJala312SideInput41(const Plant*,FusionSourceGraph313Parameters&);
bool ReadNativeSourceJala312SideState41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceJala312SideState41(Plant*,const SourceAttackTimeline41&,uint32_t);
namespace SourceJala312_41 {
inline constexpr FusionSourceGraph313Edge enter[]={{1,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"enter","enter",2.8f,1,false,1,false,enter,1,nullptr,0,-1},
 {"idle","idle",2.4f,1.3f,true,1,false,nullptr,0,nullptr,0,-1}
};
inline constexpr uint8_t indices[]={0,1};
inline constexpr FusionSourceGraph313Layer layers[]={{0,indices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 graph={312,states,2,layers,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases};
inline constexpr FusionSourceGraph313Condition condition[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge any[]={{1,0,0,.75f,false,true,true,condition,1}};
inline constexpr FusionSourceGraph313Edge shotExit[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker[]={{.16666667f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State sideStates[]={
 {"neutral","neutral",.4f,1,true,0,false,nullptr,0,nullptr,0,-1},
 {"shoot","shoot",.4f,1,false,1,false,shotExit,1,marker,1,-1}
};
inline constexpr FusionSourceGraph313Layer sideLayers[]={{0,indices,2,any,1,true}};
inline constexpr FusionSourceGraph313 sideGraph={312,sideStates,2,sideLayers,1};
inline constexpr SourcePlantGraph41Profile sideProfile={&sideGraph,phases,true,"idle",1,false,FusionSourceGraph313Param::Shoot2,
 ReadNativeSourceJala312SideInput41,nullptr,ReadNativeSourceJala312SideState41,WriteNativeSourceJala312SideState41};
}
inline bool SourceJalaGatling312AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==.33f&&!s.selfSpeedPresent&&!s.selfSpeed&&!s.shootSpeedWritten&&!s.shootSpeed&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceJala312_41::profile,s.timeline,events,false):!events);}
inline bool SourceJalaGatling312SideValid41(const SourceJalaGatling312_41State&s)
{const auto&t=s.secondary;return std::isfinite(s.backAlpha)&&s.backAlpha>=0&&s.backAlpha<=1&&!t.shootQueued&&!t.shoot2Queued&&!t.nearZombie&&!t.shotConsumed&&t.ready&&SourcePlantGraph41TimelineValid(SourceJala312_41::sideProfile,t,s.secondaryEvents,false);}
}
