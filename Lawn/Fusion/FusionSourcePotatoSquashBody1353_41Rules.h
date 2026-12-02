#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
namespace SourcePotatoSquashBody1353Graph41 {
// First real Animator layer. The independent single-state flash layer uses
// the existing idleSeconds cursor and its serialized .97 additive weight.
inline constexpr FusionSourceGraph313Condition rise[]={{FusionSourceGraph313Param::PlantRise41,1,0}};
inline constexpr FusionSourceGraph313Condition unrise[]={{FusionSourceGraph313Param::Shoot2,1,0}};
inline constexpr FusionSourceGraph313Edge lower[]={{2,.1f,0,.875f,false,true,true,unrise,1}};
inline constexpr FusionSourceGraph313Edge afterRise[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge grow[]={{1,.25f,0,.75f,false,true,true,rise,1}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle2","idle2",2,1,true,0,false,lower,1,nullptr,0,-1},
 {"rise","rise",.5f,1,false,0,false,afterRise,1,nullptr,0,-1},
 {"idle","idle",.16666667f,1,true,0,false,grow,1,nullptr,0,-1}};
inline constexpr uint8_t indices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer layers[]={{0,indices,3,nullptr,0,false}};
inline constexpr FusionSourceGraph313 graph={1353,states,3,layers,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile profile=[] {SourcePlantGraph41Profile p{&graph,phases,false,"idle2",1};p.primaryParameter=FusionSourceGraph313Param::PlantRise41;return p;}();
}
inline bool SourcePotatoSquashBody1353AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourcePotatoSquashBody1353Graph41::profile,s.timeline,events,true):events==0);}
}
