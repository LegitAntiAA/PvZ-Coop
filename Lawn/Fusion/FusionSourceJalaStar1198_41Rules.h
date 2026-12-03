#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
namespace SourceJalaStar1198Graph41 {
inline constexpr FusionSourceGraph313Condition shake[]={{FusionSourceGraph313Param::Shake,1,0}};
inline constexpr FusionSourceGraph313Edge any[]={{1,.016080499f,0,.75f,false,true,true,shake,1}};
inline constexpr FusionSourceGraph313State states[]={{"idle","idle",2,1,true,1,false,nullptr,0,nullptr,0,-1},{"shake","shake",.13333334f,1,true,1,false,nullptr,0,nullptr,0,-1}};
inline constexpr uint8_t indices[]={0,1};inline constexpr FusionSourceGraph313Layer layer={0,indices,2,any,1,false};
inline constexpr FusionSourceGraph313 graph={1198,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline const SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,false,FusionSourceGraph313Param::Shoot2,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,FusionSourceGraph313Param::Shake};
}
inline bool SourceJalaStar1198AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&(!s.timeline.ready?!events:SourcePlantGraph41TimelineValid(SourceJalaStar1198Graph41::profile,s.timeline,events,false));}
}
