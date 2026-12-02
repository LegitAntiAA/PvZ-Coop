#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
inline int SourceSwordShield1467Damage41(int damage)
{return int(float(float(damage)*10.f)*.01f);}
inline const SourcePlantGraph41Profile& SourceSwordShield1467Profile41()
{
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}};
 static const FusionSourceGraph313Edge enter[]={{1,.1f,0,.75f,false,true,true,shoot,1}};
 static const FusionSourceGraph313Edge finish[]={{0,0,0,1,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker marker[]={{.25f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313State states[]={
  {"idle","idle",2,1,true,1,false,enter,1,nullptr,0,-1},
  {"attack","attack",.5f,1,false,1,false,finish,1,marker,1,-1}};
 static const uint8_t ids[]={0,1};static const FusionSourceGraph313Layer layer={0,ids,2,nullptr,0,false};
 static const FusionSourceGraph313 graph={1467,states,2,&layer,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
 static const SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1};return profile;
}
}
