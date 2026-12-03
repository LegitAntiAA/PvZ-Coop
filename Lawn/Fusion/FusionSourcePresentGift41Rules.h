#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include "FusionSourceGiftUtility41Rules.h"
#include "FusionPlantKind41Rules.h"
#include <cmath>
#include <cstdint>
namespace LawnFusion {
inline bool SourcePresentGift41Kind(uint16_t k){return k==256||k==229;}
struct SourcePresent256Fields41 {
 bool buff=false;int32_t minCost=0;bool ulti=false;
 bool operator==(const SourcePresent256Fields41&)const=default;
};
inline bool SourcePresentGiftFields41Valid(uint16_t k,bool source,const SourcePresent256Fields41&s,bool start,float delay)
{
 if(!std::isfinite(delay)||delay<0||delay>2)return false;
 if(!source||!SourcePresentGift41Kind(k))return s==SourcePresent256Fields41{}&&!start&&!delay;
 return k==256?delay==0:s==SourcePresent256Fields41{};
}
inline bool SourcePresentBasic41(uint16_t k)
{for(auto id:sourceGiftBasicPlants41)if(id==k)return true;return false;}
// Lawnf.IsSuperPlant889010, before any native admission/availability policy.
inline bool SourcePresentSuper41(uint16_t k)
{
 constexpr uint16_t ids[]={220,243,249,1005,1013,1026,1046,1052,1066,1104,1110,1126,
  1132,1148,1160,1161,1169,1174,1175,1220,1234,1266,1300,1306,1342,1443,1487};
 for(auto id:ids)if(k==id)return true;return false;
}
namespace SourcePresentGiftGraph41 {
using E=FusionSourceGraph313Event;using P=FusionSourceGraph313Param;
inline constexpr FusionSourceGraph313Marker open[]={{1.25f,E::PlantGiftOpen41,0}},blow[]={{.48333332f,E::PlantAnimBlow41,0}};
inline constexpr FusionSourceGraph313Condition blowing[]={{P::PlantBlow41,1,0}};
inline constexpr FusionSourceGraph313Edge enter[]={{1,.25f,0,.75f,false,true,true,blowing,1}},loop[]={{2,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313State presentStates[]={
 {"idleAlmanac","idleAlmanac",2,1,true,0,false,nullptr,0,nullptr,0,-1},
 {"idle","idle",1.2666667f,1,true,1,false,nullptr,0,open,1,-1}};
inline constexpr FusionSourceGraph313State luckyStates[]={
 {"idle","idle",2.1333334f,1,true,1,false,enter,1,nullptr,0,-1},
 {"blow","blow",.68333334f,1,false,1,false,loop,1,blow,1,-1},
 {"blowloop","blowloop",.31666666f,1,true,1,false,nullptr,0,nullptr,0,-1}};
inline constexpr uint8_t two[]={0,1},three[]={0,1,2};
inline constexpr FusionSourceGraph313Layer presentLayer={0,two,2,nullptr,0,false},luckyLayer={0,three,3,nullptr,0,false};
inline constexpr FusionSourceGraph313 presentGraph={256,presentStates,2,&presentLayer,1},luckyGraph={229,luckyStates,3,&luckyLayer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile presentProfile={&presentGraph,phases};
inline const SourcePlantGraph41Profile luckyProfile=[](){SourcePlantGraph41Profile p{&luckyGraph,phases};p.primaryParameter=P::PlantBlow41;return p;}();
inline const SourcePlantGraph41Profile& Profile(uint16_t k){return k==256?presentProfile:luckyProfile;}
}
inline bool SourcePresentGiftAttack41Valid(uint16_t k,const SourcePlantAttack41State&s,uint32_t events)
{
 return SourcePresentGift41Kind(k)&&s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.baseDamage&&!s.damage&&
  !s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&
  !s.selfSpeedPresent&&!s.selfSpeed&&!s.timeline.shoot2Queued&&
  (s.timeline.ready?SourcePlantGraph41TimelineValid(SourcePresentGiftGraph41::Profile(k),s.timeline,events,false):!events);
}
}
