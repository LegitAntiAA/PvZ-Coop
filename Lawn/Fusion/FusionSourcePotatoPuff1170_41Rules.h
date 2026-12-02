#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionAttributeClock41Rules.h"
namespace LawnFusion {
namespace SourcePotatoPuff1170Graph41 {
inline constexpr FusionSourceGraph313Condition condition[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge shoot[]={{1,.25f,0,.75f,false,true,true,condition,1}};
inline constexpr FusionSourceGraph313Edge idle[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker[]={{.38333333f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,shoot,1,nullptr,0,-1},
 {"shoot","shoot",.5f,1,false,1,false,idle,1,marker,1,-1}};
inline constexpr uint8_t indices[]={0,1};
inline constexpr FusionSourceGraph313Layer layers[]={{0,indices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 graph={1170,states,2,layers,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1};
}
inline bool SourcePotatoPuff1170AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==2.f&&
 !s.selfSpeedPresent&&!s.selfSpeed&&!s.shootSpeedWritten&&!s.shootSpeed&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(SourcePotatoPuff1170Graph41::profile,s.timeline,events,false):events==0);}
inline bool SourcePotatoPuff1170ClockValid41(const SourceAttributeClock41&c)
{return c.ready&&SourceAttributeClock41Valid(c)&&c.remaining>=0&&c.remaining<=21.f&&
 c.last>=0&&c.last<=21.f&&c.maximum==-1.f&&!c.completionPending&&!c.revision;}
}
