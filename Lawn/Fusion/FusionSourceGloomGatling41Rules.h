#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
inline const SourcePlantGraph41Profile& SourceGloomGatling41Profile()
{
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}};
 static const FusionSourceGraph313Edge enter[]={{1,.1f,0,.75f,false,true,true,shoot,1}},exit[]={{0,.1f,0,.95f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker markers[]={{.6f,E::PlantAnimShoot41,0},{.8666667f,E::PlantAnimShoot41,0},
  {1.1333333f,E::PlantAnimShoot41,0},{1.4f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313State states[]={
  {"idle","idle",2,1,true,1,false,enter,1,nullptr,0,-1},
  {"shoot","shoot",2.0166667f,1,false,1,false,exit,1,markers,4,-1}};
 static const uint8_t ids[]={0,1};static const FusionSourceGraph313Layer layer={0,ids,2,nullptr,0,false};
 static const FusionSourceGraph313 graph={1484,states,2,&layer,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
 static const SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1};return profile;
}
inline bool SourceGloomGatling41AttackValid(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::Shooter&&(!s.timeline.ready?!events:SourcePlantGraph41TimelineValid(SourceGloomGatling41Profile(),s.timeline,events,false));}
}
