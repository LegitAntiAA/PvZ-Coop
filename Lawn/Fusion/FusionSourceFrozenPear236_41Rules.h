#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionAttributeClock41Rules.h"
namespace LawnFusion {namespace SourceFrozenPear236Graph41 {
inline constexpr FusionSourceGraph313Condition shoot[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge enter[]={{1,.25f,0,.875f,false,true,true,shoot,1}},leave[]={{0,.051842213f,0,.9740789f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker[]={{1.1666666f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states[]={{"idle","idle",2,1,true,0,false,enter,1,nullptr,0,-1},{"shoot","shoot",2,1,false,0,false,leave,1,marker,1,-1}};
inline constexpr uint8_t indices[]={0,1};inline constexpr FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={236,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases};
}
inline bool SourceFrozenPear236AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceFrozenPear236Graph41::profile,s.timeline,events,false):!events);}
inline bool SourceFrozenPear236ClockValid41(const SourceAttributeClock41&c)
{return SourceAttributeClock41Valid(c)&&c.maximum==-1&&!c.completionPending&&c.remaining>=0&&c.remaining<=3&&c.last>=0&&c.last<=3;}
}
