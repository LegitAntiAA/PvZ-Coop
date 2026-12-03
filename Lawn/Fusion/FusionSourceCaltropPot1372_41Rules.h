#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionAttributeClock41Rules.h"
namespace LawnFusion {namespace SourceCaltropPot1372Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition attack[]={{P::PlantAttack41,1,0}};
inline constexpr FusionSourceGraph313Edge enter[]={{1,.25f,0,.875f,false,true,true,attack,1}},leave[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker[]={{.33333334f,E::PlantAnimAttack41,0}};
inline constexpr FusionSourceGraph313State states[]={{"idle","idle",2,1,true,1,false,enter,1,nullptr,0,-1},{"attack","attack",.6666667f,1,false,0,false,leave,1,marker,1,-1}};
inline constexpr uint8_t indices[]={0,1};inline constexpr FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={1372,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline const SourcePlantGraph41Profile profile=[](){SourcePlantGraph41Profile p{&graph,phases};p.primaryParameter=P::PlantAttack41;return p;}();
}
inline bool SourceCaltropPot1372AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::PlainPlant&&s.interval==1.f&&SourceShooterParent41Fresh(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&(!s.timeline.ready?!events:SourcePlantGraph41TimelineValid(SourceCaltropPot1372Graph41::profile,s.timeline,events,false));}
inline bool SourceCaltropPot1372ClockValid41(const SourceAttributeClock41&c)
{return SourceAttributeClock41Valid(c)&&c.maximum==-1&&!c.completionPending&&c.remaining>=0&&c.remaining<=.5f&&c.last>=0&&c.last<=.5f;}
}
