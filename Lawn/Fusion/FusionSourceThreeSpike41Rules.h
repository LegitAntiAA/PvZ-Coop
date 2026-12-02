#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
namespace LawnFusion {
inline const SourcePlantGraph41Profile& SourceThreeSpikeGraph41()
{
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition attack[]={{P::PlantAttack41,1,0}},shoot[]={{P::Shoot,1,0}};
 // Serialized idle transitions test attack before shoot. Both triggers persist
 // while another uninterruptible source transition or animation owns the state.
 static const FusionSourceGraph313Edge idleEdges[]={
  {1,.25f,0,.75f,false,true,true,attack,1},{2,.25f,0,.875f,false,true,true,shoot,1}};
 static const FusionSourceGraph313Edge returnIdle[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker attackEvents[]={{.5f,E::PlantAnimAttack41,0}},shootEvents[]={{.5f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313State states[]={
  {"idle","idle",1,1,true,1,false,idleEdges,2,nullptr,0,-1},
  {"attack","attack",1,1,false,1,false,returnIdle,1,attackEvents,1,-1},
  {"summon","summon",1,1,false,0,false,returnIdle,1,shootEvents,1,-1}};
 static const uint8_t ids[]={0,1,2};static const FusionSourceGraph313Layer layer={0,ids,3,nullptr,0,false};
 static const FusionSourceGraph313 graph={1064,states,3,&layer,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
 static const SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,false,P::PlantAttack41};return profile;
}
inline bool SourceThreeSpikeAttack41Valid(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&SourceShooterParent41Fresh(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&
 (!s.timeline.ready?!events:SourcePlantGraph41TimelineValid(SourceThreeSpikeGraph41(),s.timeline,events,true));}
}
