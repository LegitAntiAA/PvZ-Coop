#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion { namespace UltimateMelon964Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
static const FusionSourceGraph313Condition charge[]={{P::PlantCannonCharge41,1,0}},shoot[]={{P::Shoot,1,0}};
static const FusionSourceGraph313Edge unready[]={{2,.25f,0,.875f,false,true,true,charge,1}},firing[]={{0,.25f,0,.93333334f,true,true,true,nullptr,0}},ready[]={{1,.25f,0,.875f,false,true,true,shoot,1}};
static const FusionSourceGraph313Marker shots[]={{1.5666667f,E::PlantAnimShoot41,0},{2.0333333f,E::PlantAnimShoot41,0},{2.3f,E::PlantAnimShoot41,0},{2.5666666f,E::PlantAnimShoot41,0}};
static const FusionSourceGraph313State states[]={
 {"idle2","idle2",2,1,true,1,false,unready,1,nullptr,0,-1},
 {"shooting","shooting",3.75f,1,false,1,false,firing,1,shots,4,-1},
 {"idle","idle",2,1,true,1,false,ready,1,nullptr,0,-1}};
static const uint8_t indices[]={0,1,2};static const FusionSourceGraph313Layer layer={0,indices,3,nullptr,0,false};
static const FusionSourceGraph313 graph={964,states,3,&layer,1};
static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShoot2};
static const SourcePlantGraph41Profile profile=[](){SourcePlantGraph41Profile p{&graph,phases};p.secondaryParameter=P::PlantCannonCharge41;return p;}();
}
inline bool SourceUltimateMelon964Attack41Valid(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&SourceShooterParent41Fresh(s.parent)&&!s.interval&&!s.countdown&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(UltimateMelon964Graph41::profile,s.timeline,events,true):events==0);}
}
