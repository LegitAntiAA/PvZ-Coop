#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionSourceGatling41Rules.h"
namespace LawnFusion {
bool ReadNativeSourcePeaMineGatling41Parameters(const Plant*,FusionSourceGraph313Parameters&);
inline const SourcePlantGraph41Profile& SourcePeaMineGatling41Profile()
{
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}},rage[]={{P::Shooting,1,0}};
 static const FusionSourceGraph313Edge empty[]={{1,0,0,1,false,true,true,shoot,1},{1,0,0,.75f,false,true,true,rage,1}};
 static const FusionSourceGraph313Edge finish[]={{0,0,0,1,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker markers[]={{.23333333f,E::PlantAnimShoot41,0},{.36666667f,E::PlantAnimShoot41,0},
  {.51666665f,E::PlantAnimShoot41,0},{.65f,E::PlantAnimShoot41,0},{.78333336f,E::PlantAnimShoot41,0},{.9166667f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313State states[]={
  {"New State","New State",0,1,false,0,true,empty,2,nullptr,0,-1},
  {"shoot","shoot",1.0166667f,1,false,1,false,finish,1,markers,6,-1}};
 static const uint8_t ids[]={0,1};static const FusionSourceGraph313Layer layer={0,ids,2,nullptr,0,true};
 static const FusionSourceGraph313 graph={1432,states,2,&layer,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
 static const auto profile=[](){SourcePlantGraph41Profile p;p.graph=&graph;p.phases=phases;p.additive=true;p.baseIdle="idle";p.readParameters=ReadNativeSourcePeaMineGatling41Parameters;return p;}();return profile;
}
inline bool SourcePeaMineGatling41AttackValid(const SourcePlantAttack41State&s,uint32_t events,uint16_t keep)
{return s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==1.5f&&keep<=1&&
 !s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&
 (!s.timeline.ready?!events:SourcePlantGraph41TimelineValid(SourcePeaMineGatling41Profile(),s.timeline,events,false));}
}
