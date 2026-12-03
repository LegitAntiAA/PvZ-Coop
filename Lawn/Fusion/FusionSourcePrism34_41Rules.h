#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionAttributeClock41Rules.h"
#include "FusionShooterParent41Rules.h"
namespace LawnFusion {
namespace SourcePrism34Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge enter[]={{1,.17111373f,0,.9003673f,false,true,true,shoot,1}};
inline constexpr FusionSourceGraph313Edge leave[]={{0,.014887869f,0,.98159295f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker[]={{.5f,E::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,enter,1,nullptr,0,-1},
 {"shoot","shoot",1,1,false,0,false,leave,1,marker,1,int16_t(E::PlantDefaultStatus41)}};
inline constexpr uint8_t indices[]={0,1};
inline constexpr FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={34,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases};
}
inline bool SourcePrism34AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{
 return s.policy==SourcePlantAttack41Policy::PlainPlant&&s.interval==1.5f&&SourceShooterParent41Fresh(s.parent)&&
  !s.timeline.shoot2Queued&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourcePrism34Graph41::profile,s.timeline,events,false):!events);
}
inline bool SourcePrism34ClockValid41(const SourceAttributeClock41&c,int32_t count)
{
 return SourceAttributeClock41Valid(c)&&c.ready&&c.remaining>=0&&c.remaining<=1.5f&&c.last>=0&&c.last<=1.5f&&
  c.maximum==-1&&!c.completionPending&&!c.revision&&!count;
}
}
