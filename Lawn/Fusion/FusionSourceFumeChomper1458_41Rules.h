#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {namespace FumeChomper1458Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
static const FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}},bite[]={{P::PlantBite41,1,0}};
static const FusionSourceGraph313Edge idle[]={{1,.25f,0,.75f,false,true,true,shoot,1},{2,.25f,0,.875f,false,true,true,bite,1}},shot[]={{0,.25f,0,.75f,true,true,true,nullptr,0},{2,.05f,0,.75f,false,true,true,bite,1}},chomp[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker shots[]={{.35f,E::PlantAnimShoot41,0}},bites[]={{.55f,E::PlantChompBite41,0}};
static const FusionSourceGraph313State states[]={{"idle","idle",2,1,true,1,false,idle,2,nullptr,0,-1},{"shoot","shoot",1,1,false,1,false,shot,2,shots,1,-1},{"chomp","chomp",.75f,1,false,1,false,chomp,1,bites,1,-1}};
static const uint8_t indices[]={0,1,2};static const FusionSourceGraph313Layer layer={0,indices,3,nullptr,0,false};static const FusionSourceGraph313 graph={1458,states,3,&layer,1};
static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
static const SourcePlantGraph41Profile profile=[](){SourcePlantGraph41Profile p{&graph,phases};p.secondaryParameter=P::PlantBite41;return p;}();
}
inline bool SourceFumeChomper1458AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::PlainPlant&&s.interval==1.5f&&SourceShooterParent41Fresh(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&(!s.timeline.ready?!events:SourcePlantGraph41TimelineValid(FumeChomper1458Graph41::profile,s.timeline,events,true));}
}
