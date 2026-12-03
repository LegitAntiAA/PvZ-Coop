#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionWorldActors269Rules.h"
#include <array>
namespace LawnFusion {
// Three actual BigSpikeRock.SpikeState records; the instance has no scripts or
// colliders and is created at most once per slot, so parent generation+slot
// identifies it. Cached position and Transform.localPosition are independent.
struct SourceBigSpike1487State41 {
 FusionWorld269Reference target{};
 float x=0,y=0,localX=0,localY=0,recover=0,elapsed=0;
 uint8_t row=0;bool created=false,attacking=false,hit=false;
 bool operator==(const SourceBigSpike1487State41&)const=default;
};
using SourceBigSpikes1487_41=std::array<SourceBigSpike1487State41,3>;
inline bool SourceBigSpikes1487Valid41(const SourceBigSpikes1487_41&spikes){
 for(const auto&s:spikes){
  if(bool(s.target.id)!=bool(s.target.token)||s.row>=6||!std::isfinite(s.x)||!std::isfinite(s.y)||!std::isfinite(s.localX)||!std::isfinite(s.localY)||
     !std::isfinite(s.recover)||s.recover<0||s.recover>30||!std::isfinite(s.elapsed)||s.elapsed<0||s.elapsed>.411f||
     (s.attacking&&(!s.created||!s.target.id))||(!s.attacking&&s.target.id)||(!s.created&&s!=SourceBigSpike1487State41{}))return false;
 }return true;
}
namespace SourceBigSpike1487Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition attack[]={{P::PlantAttack41,1,0}};
inline constexpr FusionSourceGraph313Edge enter[]={{1,.02f,0,.75f,false,true,true,attack,1}},leave[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker[]={{.18333334f,E::PlantAnimAttack41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,enter,1,nullptr,0,-1},
 {"shoot","shoot",.6666667f,1,false,1,false,leave,1,marker,1,-1}};
inline constexpr uint8_t indices[]={0,1};inline constexpr FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={1487,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline const SourcePlantGraph41Profile profile=[](){SourcePlantGraph41Profile p{&graph,phases};p.primaryParameter=P::PlantAttack41;return p;}();
}
inline bool SourceBigSpike1487AttackValid41(const SourcePlantAttack41State&s,uint32_t events){
 return s.policy==SourcePlantAttack41Policy::PlainPlant&&s.interval==1&&SourceShooterParent41Fresh(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&
  !s.timeline.shoot2Queued&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceBigSpike1487Graph41::profile,s.timeline,events,false):!events);
}
}
