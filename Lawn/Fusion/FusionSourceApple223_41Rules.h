#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
namespace LawnFusion {
inline const SourcePlantGraph41Profile& SourceApple223Graph41(){
 static const FusionSourceGraph313State states[]={{"idle","idle",1.f,1.f,true,1,false,nullptr,0,nullptr,0,-1}};
 static const uint8_t ids[]={0};static const FusionSourceGraph313Layer layer={0,ids,1,nullptr,0,false};
 static const FusionSourceGraph313 graph={223,states,1,&layer,1};static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty};
 static const SourcePlantGraph41Profile profile{&graph,phases};return profile;
}
inline bool SourceApple223AttackValid41(const SourcePlantAttack41State&s,uint32_t events){return s.policy==SourcePlantAttack41Policy::DamageOnly&&SourceShooterParent41Fresh(s.parent)&&!s.timeline.shootQueued&&!s.timeline.shoot2Queued&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceApple223Graph41(),s.timeline,events,false):events==0);}
}
