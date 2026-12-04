#pragma once
#include "FusionPlantAttack41Timeline.h"
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include <cstdint>
namespace LawnFusion {
namespace SourceIFVBlover961Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition blow[]={{P::PlantBlow41,1,0}};
inline constexpr FusionSourceGraph313Edge idle[]={{1,.25f,0,.75f,false,true,true,blow,1}};
inline constexpr FusionSourceGraph313Edge done[]={{2,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker[]={{.38333333f,E::PlantAnimBlow41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2.1333334f,1,true,1,false,idle,1,nullptr,0,-1},
 {"blow","blow",1.25f,1,false,1,false,done,1,marker,1,-1},
 {"blowloop","blowloop",.31666666f,.3f,true,1,false,nullptr,0,nullptr,0,-1}};
inline constexpr uint8_t indices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer layer={0,indices,3,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={961,states,3,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,false,FusionSourceGraph313Param::Shoot2,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,P::PlantBlow41};
}
namespace SourceIFVWingman961Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition yes[]={{P::Shooting,1,0}},no[]={{P::Shooting,2,0}};
inline constexpr FusionSourceGraph313Edge start[]={{1,.25f,0,.75f,false,true,true,yes,1}};
inline constexpr FusionSourceGraph313Edge ready[]={{2,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge stop[]={{0,.25f,0,.75f,false,true,true,no,1}};
inline constexpr FusionSourceGraph313Marker first[]={{.5f,E::PlantAnimShoot41,0}},repeat[]={{.083333336f,E::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,0,false,start,1,nullptr,0,-1},
 {"shoot","shoot",.5833333f,1,false,0,false,ready,1,first,1,-1},
 {"shoot_loop","shoot_loop",.16666667f,1,true,1,false,stop,1,repeat,1,-1}};
inline constexpr uint8_t indices[]={0,1,2};inline constexpr FusionSourceGraph313Layer layer={0,indices,3,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={961,states,3,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,true};
}
struct SourceIFVWingman961_41State {
 bool ready=false,nearTarget=false,hasTarget=false,shooting=false;
 uint8_t column=0,row=0;float speed=0;
 SourceAttackTimeline41 timeline;uint32_t events=0;
};
inline bool SourceIFVWingman961Fresh41(const SourceIFVWingman961_41State&s)
{return !s.ready&&!s.nearTarget&&!s.hasTarget&&!s.shooting&&!s.column&&!s.row&&!s.speed&&!s.events&&!s.timeline.ready&&SourceAttackTimeline41Valid(SourcePlantAttack41Policy::Unbound,s.timeline);}
inline bool SourceIFVWingman961Valid41(const SourceIFVWingman961_41State&s)
{return s.ready&&s.hasTarget&&s.column<10&&s.row<6&&std::isfinite(s.speed)&&s.speed>=.95f&&s.speed<=1.05f&&
 !s.timeline.shootQueued&&!s.timeline.shoot2Queued&&SourcePlantGraph41TimelineValid(SourceIFVWingman961Graph41::profile,s.timeline,s.events,false);}
inline bool SourceIFVBlover961AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&s.baseDamage==80&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceIFVBlover961Graph41::profile,s.timeline,events,false):!events);}
}
