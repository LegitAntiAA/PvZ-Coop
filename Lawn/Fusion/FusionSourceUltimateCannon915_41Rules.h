#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
bool ReadNativeSourceCannon915Side41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceCannon915Side41(Plant*,const SourceAttackTimeline41&,uint32_t);
namespace UltimateCannon915Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
static const FusionSourceGraph313Condition charge[]={{P::PlantCannonCharge41,1,0}},shoot[]={{P::Shoot,1,0}},sub[]={{P::PlantCannonSub41,1,0}};
static const FusionSourceGraph313Edge idleEdges[]={{1,.25f,0,.75f,false,true,true,charge,1}},chargeEdges[]={{3,.25f,0,.75f,true,true,true,nullptr,0}},shootEdges[]={{0,.25f,0,.75f,true,true,true,nullptr,0}},readyEdges[]={{2,.25f,0,.75f,false,true,true,shoot,1}};
static const FusionSourceGraph313Marker charged[]={{1.3f,E::PlantCannonShoop41,0}},fired[]={{1.2833333f,E::PlantCannonShootSound41,0},{1.7333333f,E::PlantAnimShoot41,0}};
static const FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,idleEdges,1,nullptr,0,-1},
 {"charge","charge",2,1.2f,false,1,false,chargeEdges,1,charged,1,-1},
 {"shooting","shooting",3,1,false,1,false,shootEdges,1,fired,2,-1},
 {"idle2","idle2",2,1,true,1,false,readyEdges,1,nullptr,0,-1}};
static const uint8_t indices[]={0,1,2,3};static const FusionSourceGraph313Layer layer={0,indices,4,nullptr,0,false};
static const FusionSourceGraph313 graph={915,states,4,&layer,1};
static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2};
static const SourcePlantGraph41Profile profile=[](){SourcePlantGraph41Profile p{&graph,phases};p.secondaryParameter=P::PlantCannonCharge41;return p;}();
static const FusionSourceGraph313Edge subAny[]={{1,.25f,0,.75f,false,true,true,sub,1}},subExit[]={{0,.25f,0,.625f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker kernels[]={{.5f,E::PlantCannonAnimSubShoot41,0},{.8333333f,E::PlantCannonAnimSubShoot41,0}};
static const FusionSourceGraph313State sideStates[]={
 {"New State",nullptr,0,1,false,0,true,nullptr,0,nullptr,0,-1},
 {"subshoot","subshoot",1.1666666f,1,false,0,false,subExit,1,kernels,2,-1}};
static const uint8_t sideIndices[]={0,1};static const FusionSourceGraph313Layer sideLayer={0,sideIndices,2,subAny,1,true};
static const FusionSourceGraph313 sideGraph={915,sideStates,2,&sideLayer,1};
static const SourceAttackPhase41 sidePhases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
static const SourcePlantGraph41Profile sideProfile=[](){SourcePlantGraph41Profile p{&sideGraph,sidePhases};p.primaryParameter=P::PlantCannonSub41;p.readState=ReadNativeSourceCannon915Side41;p.writeState=WriteNativeSourceCannon915Side41;return p;}();
}
struct SourceUltimateCannon915Layer41State {SourceAttackTimeline41 timeline;uint32_t events=0;};
inline bool SourceUltimateCannon915Layer41Fresh(const SourceUltimateCannon915Layer41State&s)
{const auto&t=s.timeline;return !t.ready&&t.phase==SourceAttackPhase41::Idle&&!t.loops&&!t.seconds&&!t.shootQueued&&!t.nearZombie&&!t.shotConsumed&&!t.shoot2Queued&&!t.blending&&t.outgoing==SourceAttackPhase41::Idle&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration&&!s.events;}
inline bool SourceUltimateCannon915Layer41Valid(uint16_t kind,bool source,const SourceUltimateCannon915Layer41State&s)
{if(!source||kind!=915||!s.timeline.ready)return SourceUltimateCannon915Layer41Fresh(s);return !s.timeline.shootQueued&&!s.timeline.shoot2Queued&&SourcePlantGraph41TimelineValid(UltimateCannon915Graph41::sideProfile,s.timeline,s.events,false);}
inline bool SourceUltimateCannon915Attack41Valid(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::PlainPlant&&s.interval==35&&SourceShooterParent41Fresh(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(UltimateCannon915Graph41::profile,s.timeline,events,true):events==0);}
}
