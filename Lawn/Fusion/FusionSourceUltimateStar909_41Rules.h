#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include "FusionNativeUltimateStar909_41.h"
#include <bit>
#include <limits>
namespace LawnFusion {
struct SourceUltimateStar909Layer41 {SourceAttackTimeline41 timeline;uint32_t events=0;};
inline bool SourceUltimateStar909LayerFresh41(const SourceUltimateStar909Layer41&s)
{const auto&t=s.timeline;return !t.ready&&t.phase==SourceAttackPhase41::Idle&&!t.loops&&!t.seconds&&!t.shootQueued&&!t.nearZombie&&!t.shotConsumed&&!t.shoot2Queued&&!t.blending&&t.outgoing==SourceAttackPhase41::Idle&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration&&!s.events;}
inline bool SourceUltimateStar909Kind41(uint16_t kind){return kind==909;}
inline const SourcePlantGraph41Profile& SourceUltimateStar909Profile41(bool summon=false)
{
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}};
 static const FusionSourceGraph313Edge any[]={{1,0,0,.75f,false,true,true,shoot,1}};
 static const FusionSourceGraph313Marker events[]={{.41666666f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313State states[]={
  {"New State","",1,1,false,0,true,nullptr,0,nullptr,0,-1},
  {"shoot","shoot",.6666667f,2,false,1,false,nullptr,0,events,1,-1}};
 static const uint8_t indices[]={0,1};
 static const FusionSourceGraph313Layer layer={0,indices,2,any,1,true};
 static const FusionSourceGraph313 graph={909,states,2,&layer,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
 static const SourcePlantGraph41Profile profile=[](){SourcePlantGraph41Profile p{&graph,phases,true};p.secondaryParameter=P::PlantSummon41;return p;}();
 static const FusionSourceGraph313Condition condition[]={{P::PlantSummon41,1,0}};
 static const FusionSourceGraph313Edge summonAny[]={{1,0,0,.84917367f,false,true,true,condition,1}},summonExit[]={{0,.25f,0,.875f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313State summonStates[]={
  {"New State","",1,1,false,0,true,nullptr,0,nullptr,0,-1},
  {"summon","summon",2.0166667f,.8f,false,0,false,summonExit,1,nullptr,0,-1}};
 static const FusionSourceGraph313Layer summonLayer={0,indices,2,summonAny,1,false};
 static const FusionSourceGraph313 summonGraph={909,summonStates,2,&summonLayer,1};
 static const SourceAttackPhase41 summonPhases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::GatlingShoot2};
 static const SourcePlantGraph41Profile summonProfile=[](){SourcePlantGraph41Profile p{&summonGraph,summonPhases};p.secondaryParameter=P::PlantSummon41;p.readState=ReadNativeSourceUltimateStar909Summon41;p.writeState=WriteNativeSourceUltimateStar909Summon41;p.readParameters=ReadNativeSourceUltimateStar909Parameters41;return p;}();
 return summon?summonProfile:profile;
}
inline bool SourceUltimateStar909LayerValid41(uint16_t kind,bool source,const SourceUltimateStar909Layer41&s)
{if(!source||kind!=909||!s.timeline.ready)return SourceUltimateStar909LayerFresh41(s);return !s.timeline.shootQueued&&!s.timeline.shoot2Queued&&SourcePlantGraph41TimelineValid(SourceUltimateStar909Profile41(true),s.timeline,s.events,false);}
inline bool SourceUltimateStar909Attack41Valid(const SourcePlantAttack41State&s,uint32_t events)
{
 return s.policy==SourcePlantAttack41Policy::Shooter&&s.baseDamage==30&&s.interval==1.f&&
  SourceShooterParent41StateValid(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&
  (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceUltimateStar909Profile41(),s.timeline,events,true):events==0);
}
inline int SourceUltimateStar909Raw41(int attack,int light,int magnet)
{
 float raw=float(attack);if(light>0)raw+=float(std::bit_cast<int32_t>(uint32_t(light)*20u));
 raw*=float(magnet)*.05f+1.f;const int cap=std::bit_cast<int32_t>(uint32_t(attack)*10u);if(float(cap)<raw)raw=float(cap);
 return !std::isfinite(raw)||double(raw)>=2147483648.||double(raw)<-2147483648.?INT32_MIN:int(raw);
}
}
