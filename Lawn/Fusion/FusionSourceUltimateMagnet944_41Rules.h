#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include <vector>
#include <cstdint>
#include <cmath>
namespace LawnFusion {
struct SourceUltimateMagnet944Ref41 {uint16_t id=0;uint32_t token=0;bool operator==(const SourceUltimateMagnet944Ref41&)const=default;};
struct SourceUltimateMagnet944Plant41 {bool ready=false;std::vector<SourceUltimateMagnet944Ref41> buckets,bullets;};
// Bucket.ultimag plus its real AttrackedBucket record. Mode 1 belongs to
// buckets, mode 2 to bullets; neither changes the native Coin's identity.
struct SourceUltimateMagnet944Item41 {uint8_t mode=0;float angle=0,existTimer=0,targetX=0,targetY=0;int32_t damage=0;bool startPending=false;};
inline bool SourceUltimateMagnet944ItemValid41(const SourceUltimateMagnet944Item41&s)
{
 if(!std::isfinite(s.angle)||!std::isfinite(s.existTimer)||!std::isfinite(s.targetX)||!std::isfinite(s.targetY)||s.mode>2)return false;
 if(!s.mode)return !s.angle&&!s.existTimer&&!s.targetX&&!s.targetY&&!s.damage&&!s.startPending;
 return s.existTimer>=0&&(!s.startPending||s.mode==1)&&(s.mode==2||(!s.targetX&&!s.targetY&&!s.damage));
}
inline bool SourceUltimateMagnet944PlantValid41(uint16_t kind,bool source,const SourceUltimateMagnet944Plant41&s)
{
 if(kind!=944||!source)return !s.ready&&s.buckets.empty()&&s.bullets.empty();
 if(!s.ready)return false;
 for(const auto*v:{&s.buckets,&s.bullets})for(const auto&r:*v)if(!r.id||!r.token)return false;
 return true;
}
inline const SourcePlantGraph41Profile& SourceUltimateMagnet944Profile41()
{
 using P=FusionSourceGraph313Param;
 static const FusionSourceGraph313Condition yes[]={{P::PlantMagnetOrbit94441,1,0}},no[]={{P::PlantMagnetOrbit94441,2,0}};
 static const FusionSourceGraph313Edge enter[]={{2,.048714638f,0,.87500006f,false,true,true,yes,1}};
 static const FusionSourceGraph313Edge finish[]={{1,0,0,1,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Edge stop[]={{0,.21662372f,0,.6455248f,false,true,true,no,1}};
 static const FusionSourceGraph313State states[]={
  {"idle","idle",2,1,true,1,false,enter,1,nullptr,0,-1},
  {"loop","loop",.18333334f,.3f,true,1,false,stop,1,nullptr,0,-1},
  {"attrack","attrack",.68333334f,.3f,false,1,false,finish,1,nullptr,0,-1}};
 static const uint8_t indices[]={0,1,2};static const FusionSourceGraph313Layer layer={0,indices,3,nullptr,0,false};
 static const FusionSourceGraph313 graph={944,states,3,&layer,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::ShooterShoot};
 static const SourcePlantGraph41Profile profile={&graph,phases};return profile;
}
inline bool SourceUltimateMagnet944AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&s.baseDamage==300&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&
 !s.timeline.shootQueued&&!s.timeline.shoot2Queued&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceUltimateMagnet944Profile41(),s.timeline,events,false):!events);}
}
