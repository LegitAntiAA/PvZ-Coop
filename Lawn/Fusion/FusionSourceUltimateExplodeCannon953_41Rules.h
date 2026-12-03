#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
namespace UltimateExplodeCannon953Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
static const FusionSourceGraph313Condition charge[]={{P::PlantCannonCharge41,1,0}},shoot[]={{P::Shoot,1,0}},super[]={{P::Shoot2,1,0}};
static const FusionSourceGraph313Edge idleEdges[]={{1,.25f,0,.9408389f,false,true,true,charge,1}},chargeEdges[]={{3,.25f,0,.75f,true,true,true,nullptr,0}},shootEdges[]={{0,.25f,0,.75f,true,true,true,nullptr,0}},readyEdges[]={{2,.25f,0,.75f,false,true,true,shoot,1},{4,.25f,0,.875f,false,true,true,super,1}};
static const FusionSourceGraph313Marker charged[]={{1.3f,E::PlantCannonShoop41,0}},fired[]={{1.2833333f,E::PlantCannonShootSound41,0},{1.7333333f,E::PlantAnimShoot41,0}},superFired[]={{1.2833333f,E::PlantCannonShootSound41,0},{1.7333333f,E::PlantAnimShoot2_41,0}};
static const FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,idleEdges,1,nullptr,0,-1},
 {"charge","charge",2,1.2f,false,1,false,chargeEdges,1,charged,1,-1},
 {"shooting","shooting",3,1,false,1,false,shootEdges,1,fired,2,-1},
 {"idle2","idle2",2,1,true,1,false,readyEdges,2,nullptr,0,-1},
 {"shoot2","shooting2",3,1,false,1,false,shootEdges,1,superFired,2,-1}};
static const uint8_t indices[]={0,1,2,3,4};static const FusionSourceGraph313Layer layer={0,indices,5,nullptr,0,false};
static const FusionSourceGraph313 graph={953,states,5,&layer,1};
static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2,SourceAttackPhase41::ShooterGrowIdle};
static const SourcePlantGraph41Profile profile=[](){SourcePlantGraph41Profile p{&graph,phases};p.secondaryParameter=P::PlantCannonCharge41;return p;}();
}
inline bool SourceUltimateExplodeCannon953Attack41Valid(const SourcePlantAttack41State&s,uint32_t events)
{
 if(s.policy!=SourcePlantAttack41Policy::DamageOnly||s.interval||s.countdown||!SourceShooterParent41Fresh(s.parent)||s.shootSpeedWritten||s.shootSpeed||s.selfSpeedPresent||s.selfSpeed)return false;
 // No ordinary writer for shoot2/subshoot: the sole Mouse writer requires
 // held969 AND TravelAdvanced3005. Preserve their own model, hold that branch.
 if(s.timeline.ready&&(s.timeline.phase==SourceAttackPhase41::ShooterGrowIdle||s.timeline.blending&&s.timeline.outgoing==SourceAttackPhase41::ShooterGrowIdle))return false;
 return s.timeline.ready?SourcePlantGraph41TimelineValid(UltimateExplodeCannon953Graph41::profile,s.timeline,events,true):events==0;
}
}
