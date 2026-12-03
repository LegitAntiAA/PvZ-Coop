#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {namespace SourceSunStar1307Graph41 {
inline constexpr FusionSourceGraph313Condition shoot[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge any[]={{1,.25f,0,.75f,false,true,true,shoot,1}},leave[]={{0,0,.02f,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker[]={{.41666666f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states[]={{"idle","idle",2,1,true,1,false,nullptr,0,nullptr,0,-1},{"shoot","shoot",.6666667f,2,false,1,false,leave,1,marker,1,int16_t(FusionSourceGraph313Event::PlantDefaultStatus41)}};
inline constexpr uint8_t indices[]={0,1};inline constexpr FusionSourceGraph313Layer layer={0,indices,2,any,1,false};
inline constexpr FusionSourceGraph313 graph={1307,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases};
}
inline bool SourceSunStar1307AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceSunStar1307Graph41::profile,s.timeline,events,false):!events);}
}
