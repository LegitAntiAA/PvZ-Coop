#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include <bit>
#include <limits>
namespace LawnFusion {
inline bool SourceUltimateStar909Kind41(uint16_t kind){return kind==909;}
inline const SourcePlantGraph41Profile& SourceUltimateStar909Profile41()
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
 static const SourcePlantGraph41Profile profile{&graph,phases,true};return profile;
}
inline bool SourceUltimateStar909Attack41Valid(const SourcePlantAttack41State&s,uint32_t events)
{
 return s.policy==SourcePlantAttack41Policy::Shooter&&s.baseDamage==30&&s.interval==1.f&&
  SourceShooterParent41StateValid(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&
  (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceUltimateStar909Profile41(),s.timeline,events,false):events==0);
}
inline int SourceUltimateStar909Raw41(int attack,int light,int magnet)
{
 float raw=float(attack);if(light>0)raw+=float(std::bit_cast<int32_t>(uint32_t(light)*20u));
 raw*=float(magnet)*.05f+1.f;const int cap=std::bit_cast<int32_t>(uint32_t(attack)*10u);if(float(cap)<raw)raw=float(cap);
 return !std::isfinite(raw)||double(raw)>=2147483648.||double(raw)<-2147483648.?INT32_MIN:int(raw);
}
}
