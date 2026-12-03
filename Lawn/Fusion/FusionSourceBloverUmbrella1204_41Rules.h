#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
inline const SourcePlantGraph41Profile& SourceBloverUmbrella1204Profile41()
{
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition block[]={{P::PlantBlock41,1,0}};
 static const FusionSourceGraph313Edge enter[]={{1,.05125314f,0,.94874686f,false,true,true,block,1}},exit[]={{0,.07163745f,0,.92836255f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313State states[]={
  {"idle","idle",2,1,true,0,false,enter,1,nullptr,0,-1},
  {"block","block",.5f,1,false,0,false,exit,1,nullptr,0,int16_t(E::PlantDefaultStatus41)}};
 static const uint8_t indices[]={0,1};static const FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
 static const FusionSourceGraph313 graph={1204,states,2,&layer,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
 static const SourcePlantGraph41Profile profile=[](){SourcePlantGraph41Profile p{&graph,phases};p.primaryParameter=P::PlantBlock41;return p;}();
 return profile;
}
inline bool SourceBloverUmbrella1204AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{
 return s.policy==SourcePlantAttack41Policy::DamageOnly&&s.baseDamage==0&&s.interval==0&&s.countdown==0&&
  SourceShooterParent41Fresh(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&
  (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceBloverUmbrella1204Profile41(),s.timeline,events,false):events==0);
}
}
