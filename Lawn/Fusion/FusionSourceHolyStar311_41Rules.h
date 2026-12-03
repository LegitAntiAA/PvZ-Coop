#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include "FusionNativeHolyStar311_41.h"
#include "FusionAttributeClock41Rules.h"
#include <bit>
#include <limits>
namespace LawnFusion {
struct SourceHolyStar311Layer41 {SourceAttackTimeline41 timeline;uint32_t events=0;};
inline bool SourceHolyStar311LayerFresh41(const SourceHolyStar311Layer41&s)
{const auto&t=s.timeline;return !t.ready&&t.phase==SourceAttackPhase41::Idle&&!t.loops&&!t.seconds&&!t.shootQueued&&!t.nearZombie&&!t.shotConsumed&&!t.shoot2Queued&&!t.blending&&t.outgoing==SourceAttackPhase41::Idle&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration&&!s.events;}
inline const SourcePlantGraph41Profile& SourceHolyStar311Profile41(bool skill=false)
{
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}},skillTrigger[]={{P::PlantHolySkill311_41,1,0}};
 static const FusionSourceGraph313Edge shootAny[]={{1,0,0,.75f,false,true,true,shoot,1}},skillAny[]={{1,0,0,1,false,true,true,skillTrigger,1}},back[]={{0,0,0,1,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker shots[]={{.41666666f,E::PlantAnimShoot41,0}},explosion[]={{4.f,E::PlantHolyExplode311_41,0}};
 static const FusionSourceGraph313State mainStates[]={
  {"New State","",1,1,false,0,true,nullptr,0,nullptr,0,-1},
  {"shoot","shoot",.6666667f,2,false,1,false,back,1,shots,1,-1}};
 static const FusionSourceGraph313State skillStates[]={
  {"New State","",1,1,false,0,true,nullptr,0,nullptr,0,-1},
  {"skill","skill",5.f,1,false,0,false,back,1,explosion,1,-1}};
 static const uint8_t indices[]={0,1};
 static const FusionSourceGraph313Layer mainLayer={0,indices,2,shootAny,1,true},skillLayer={0,indices,2,skillAny,1,false};
 static const FusionSourceGraph313 mainGraph={311,mainStates,2,&mainLayer,1},skillGraph={311,skillStates,2,&skillLayer,1};
 static const SourceAttackPhase41 mainPhases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot},skillPhases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::GatlingShooting};
 static const SourcePlantGraph41Profile main=[](){SourcePlantGraph41Profile p{&mainGraph,mainPhases,true};p.secondaryParameter=P::PlantHolySkill311_41;return p;}();
 static const SourcePlantGraph41Profile side=[](){SourcePlantGraph41Profile p{&skillGraph,skillPhases};p.secondaryParameter=P::PlantHolySkill311_41;p.readState=ReadNativeSourceHolyStar311Skill41;p.writeState=WriteNativeSourceHolyStar311Skill41;p.readParameters=ReadNativeSourceHolyStar311Parameters41;return p;}();
 return skill?side:main;
}
inline bool SourceHolyStar311LayerValid41(uint16_t kind,bool source,const SourceHolyStar311Layer41&s)
{if(!source||kind!=311||!s.timeline.ready)return SourceHolyStar311LayerFresh41(s);return !s.timeline.shootQueued&&!s.timeline.shoot2Queued&&SourcePlantGraph41TimelineValid(SourceHolyStar311Profile41(true),s.timeline,s.events,false);}
inline bool SourceHolyStar311AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::Shooter&&s.baseDamage==300&&s.interval==1.f&&SourceShooterParent41StateValid(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceHolyStar311Profile41(),s.timeline,events,true):events==0);}
inline bool SourceHolyStar311ClockValid41(const SourceAttributeClock41&s)
{return SourceAttributeClock41Valid(s)&&s.maximum==-1&&!s.completionPending&&s.remaining>=0&&s.remaining<=6&&s.last>=0&&s.last<=6;}
inline int SourceHolyStar311Scale41(int raw)
{const float value=float(raw)*.3f;return !std::isfinite(value)||double(value)>=2147483648.||double(value)<-2147483648.?INT32_MIN:int(value);}
}
