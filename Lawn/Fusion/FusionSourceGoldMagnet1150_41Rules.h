#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionAttributeClock41Rules.h"
namespace LawnFusion {namespace SourceGoldMagnet1150Graph41 {
// Canonical primary queue maps the real Animator.attrack trigger.
inline constexpr FusionSourceGraph313Condition attrack[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge enter[]={{1,.49999976f,0,.75f,false,true,true,attrack,1}},leave[]={{0,.02f,0,.98f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker[]={{.8666667f,FusionSourceGraph313Event::PlantAnimSummon41,0},{4.0666666f,FusionSourceGraph313Event::PlantEndShooting41,0}};
inline constexpr FusionSourceGraph313State states[]={{"idle","idle",4,1,true,1,false,enter,1,nullptr,0,-1},{"attrack","attrack",4.4333334f,1,false,1,false,leave,1,marker,2,-1}};
inline constexpr uint8_t indices[]={0,1};inline constexpr FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={1150,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases};
}
inline bool SourceGoldMagnet1150AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceGoldMagnet1150Graph41::profile,s.timeline,events,false):!events);}
inline bool SourceGoldMagnet1150ClockValid41(const SourceAttributeClock41&c)
{return SourceAttributeClock41Valid(c)&&c.maximum==-1&&!c.completionPending&&c.remaining>=0&&c.remaining<=5&&c.last>=0&&c.last<=5;}
}
