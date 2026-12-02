#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
inline const SourcePlantGraph41Profile& SourceNecroflame228Profile41() {
 static constexpr FusionSourceGraph313Edge end[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
 static constexpr FusionSourceGraph313State states[]={
  {"idle","idle",1.5f,1.f,true,1,false,nullptr,0,nullptr,0,-1},
  {"enter","enter",1.f,1.f,false,1,false,end,1,nullptr,0,-1}};
 static constexpr uint8_t indices[]={0,1};
 static constexpr FusionSourceGraph313Layer layers[]={{0,indices,2,nullptr,0,false}};
 static constexpr FusionSourceGraph313 graph={228,states,2,layers,1};
 static constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
 static const SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1.f,false};return profile;
}
inline bool SourceNecroflame228AttackValid41(const SourcePlantAttack41State&s,uint32_t events) {
 return s.policy==SourcePlantAttack41Policy::DamageOnly&&SourceShooterParent41Fresh(s.parent)&&
  !s.timeline.shootQueued&&!s.timeline.shoot2Queued&&
  (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceNecroflame228Profile41(),s.timeline,events,false):!events);
}
}
