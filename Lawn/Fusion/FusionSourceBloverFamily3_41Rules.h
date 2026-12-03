#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include <bit>
#include <limits>
namespace LawnFusion {
inline bool SourceBloverFamily3Kind41(uint16_t kind){return kind==1084||kind==920||kind==998;}
inline bool SourceStarBloverStorage41(uint16_t kind){return kind==1084||kind==920;}
inline const SourcePlantGraph41Profile& SourceBloverFamily3Profile41(uint16_t kind)
{
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition blow[]={{P::PlantBlow41,1,0}},shoot[]={{P::Shoot,1,0}};
 static const FusionSourceGraph313Edge enter[]={{1,.25f,0,.75f,false,true,true,blow,1}},loop[]={{2,0,0,1,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker marker[]={{.38333333f,E::PlantAnimBlow41,0}};
 static const FusionSourceGraph313State states[]={
  {"idle","idle",2.1333334f,1,true,1,false,enter,1,nullptr,0,-1},
  {"blow","blow",1.2666667f,1,false,1,false,loop,1,marker,1,-1},
  {"blowloop","blowloop",.31666666f,.3f,true,1,false,nullptr,0,nullptr,0,-1}};
 static const uint8_t indices[]={0,1,2};static const FusionSourceGraph313Layer layer={0,indices,3,nullptr,0,false};
 static const FusionSourceGraph313 graph1084={1084,states,3,&layer,1},graph920={920,states,3,&layer,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
 static const SourcePlantGraph41Profile star=[](){SourcePlantGraph41Profile p{&graph1084,phases};p.primaryParameter=P::PlantBlow41;return p;}();
 static const SourcePlantGraph41Profile ultimate=[](){SourcePlantGraph41Profile p{&graph920,phases};p.primaryParameter=P::PlantBlow41;return p;}();
 static const FusionSourceGraph313Edge hurricaneEnter[]={{1,.25f,0,.75f,false,true,true,shoot,1}},hurricaneExit[]={{0,0,0,1,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker hurricaneEvents[]={{.5f,E::PlantAnimStartBlow41,0},{1.f,E::PlantAnimEndBlow41,0}};
 static const FusionSourceGraph313State hurricaneStates[]={
  {"idle","idle",2.1333334f,.7f,true,1,false,hurricaneEnter,1,nullptr,0,-1},
  {"blow","blow",1.2f,1,false,1,false,hurricaneExit,1,hurricaneEvents,2,-1}};
 static const uint8_t hi[]={0,1};static const FusionSourceGraph313Layer hl={0,hi,2,nullptr,0,false};
 static const FusionSourceGraph313 hg={998,hurricaneStates,2,&hl,1};static const SourcePlantGraph41Profile hurricane{&hg,phases};
 return kind==998?hurricane:kind==920?ultimate:star;
}
inline bool SourceBloverFamily3Attack41Valid(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events)
{
 if(!SourceBloverFamily3Kind41(kind)||s.baseDamage!=0)return false;
 if(kind==998){if(s.policy!=SourcePlantAttack41Policy::Shooter||s.interval!=3||!SourceShooterParent41StateValid(s.parent))return false;}
 else if(s.shootSpeedWritten||s.shootSpeed||s.selfSpeedPresent||s.selfSpeed||s.policy!=SourcePlantAttack41Policy::DamageOnly||s.interval||s.countdown||!SourceShooterParent41Fresh(s.parent))return false;
 return s.timeline.ready?SourcePlantGraph41TimelineValid(SourceBloverFamily3Profile41(kind),s.timeline,events,false):events==0;
}
inline bool SourceHurricaneHeavy41(uint16_t kind)
{constexpr uint16_t kinds[]={14,16,18,26,31,35,36,38,39,43,53,76,88,112,121,122,123,124,200,201,205,206,216,221,222,223,233,236,237,240,241,245,254,310,311,312,313,314,321,322,323,327,328,329,333,334,335,336,337,338};for(auto k:kinds)if(k==kind)return true;return false;}
inline int SourceBloverFamily3ScaleRaw41(int raw,float factor)
{const float value=float(raw)*factor;return !std::isfinite(value)||double(value)>=2147483648.||double(value)<-2147483648.?INT32_MIN:int(value);}
}
