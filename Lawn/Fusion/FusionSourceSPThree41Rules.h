#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
inline bool SourceSPThree41Kind(uint16_t kind){return kind==999||kind==5000;}
inline const SourcePlantGraph41Profile* FindSourceSPThree41Profile(uint16_t kind)
{
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}},shoot2[]={{P::Shoot2,1,0}};
 static const FusionSourceGraph313Edge empty999[]={{1,0,0,1,false,true,true,shoot,1}},exit999[]={{0,0,0,1,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Edge any999[]={{2,.25f,0,.75f,false,true,true,shoot2,1}},any5000[]={{1,.25f,0,.75f,false,true,true,shoot,1}};
 static const FusionSourceGraph313Marker first[]={{.25f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313Marker second[]={{.25f,E::PlantShoot2_41,0},{.31666666f,E::PlantShoot2_41,0},
  {.38333333f,E::PlantShoot2_41,0},{.45f,E::PlantShoot2_41,0},{.51666665f,E::PlantShoot2_41,0},{.5833333f,E::PlantShoot2_41,0}};
 static const FusionSourceGraph313State states999[]={
  {"New State","New State",0,1,false,0,true,empty999,1,nullptr,0,-1},
  {"shoot","shoot",.41666666f,1,false,0,false,exit999,1,first,1,-1},
  {"shoot2","shoot2",.6666667f,1,false,0,false,exit999,1,second,6,-1}};
 static const FusionSourceGraph313State states5000[]={
  {"New State","New State",0,1,false,0,true,nullptr,0,nullptr,0,-1},
  {"shoot","shoot",.41666666f,1,false,1,false,nullptr,0,first,1,-1}};
 static const uint8_t ids[]={0,1,2};
 static const FusionSourceGraph313Layer layer999={0,ids,3,any999,1,true},layer5000={0,ids,2,any5000,1,true};
 static const FusionSourceGraph313 graph999={999,states999,3,&layer999,1},graph5000={5000,states5000,2,&layer5000,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShoot2};
 static const SourcePlantGraph41Profile p999={&graph999,phases,true,"idle",1.3f},p5000={&graph5000,phases,true,"idle",1};
 return kind==999?&p999:kind==5000?&p5000:nullptr;
}
inline bool SourceSPThree41AttackValid(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events)
{const auto*p=FindSourceSPThree41Profile(kind);return p&&s.policy==SourcePlantAttack41Policy::Shooter&&
 (!s.timeline.ready?!events:SourcePlantGraph41TimelineValid(*p,s.timeline,events,kind==999));}
}
