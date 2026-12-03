#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include "FusionNativeUltimateGatling927_41.h"
namespace LawnFusion {
namespace SourceUltimateGatling927Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition yes[]={{P::Shooting,1,0}},no[]={{P::Shooting,2,0}},big[]={{P::Shoot2,1,0}};
inline constexpr FusionSourceGraph313Edge raise[]={{1,.25f,0,.90625f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313State baseStates[]={
 {"Kaiji","Kaiji",2.6666667f,1,false,1,false,raise,1,nullptr,0,int16_t(E::PlantGatlingRaised927_41)},
 {"idle","idle",2,1,true,1,false,nullptr,0,nullptr,0,-1}};
inline constexpr uint8_t baseIndices[]={0,1};inline constexpr FusionSourceGraph313Layer baseLayer={0,baseIndices,2,nullptr,0,false};
inline constexpr FusionSourceGraph313 baseGraph={927,baseStates,2,&baseLayer,1};
inline constexpr SourceAttackPhase41 basePhases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile baseProfile={&baseGraph,basePhases,false,"idle",1,false,P::Shoot2,nullptr,nullptr,ReadNativeSourceUltimateGatlingBase927_41,WriteNativeSourceUltimateGatlingBase927_41};
inline constexpr FusionSourceGraph313Edge any[]={{3,0,0,1,false,true,true,big,1}},empty[]={{1,.25f,0,.75f,false,true,true,yes,1}};
inline constexpr FusionSourceGraph313Edge shoot[]={{0,.25f,0,.8f,false,true,true,no,1},{2,0,0,.99850166f,true,true,true,yes,1}};
inline constexpr FusionSourceGraph313Edge loop[]={{0,.25f,0,1,false,true,true,no,1}},over[]={{0,.2f,0,.98f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker shots[]={{0.33333334f,E::PlantAnimShoot41,0},{0.5f,E::PlantAnimShoot41,0},{0.6666667f,E::PlantAnimShoot41,0},{0.8333333f,E::PlantAnimShoot41,0},{1.0f,E::PlantAnimShoot41,0},{1.1666666f,E::PlantAnimShoot41,0}},repeats[]={{0.083333336f,E::PlantAnimShoot41,0}},blasts[]={{0.41666666f,E::PlantGatlingStart927_41,0},{0.5f,E::PlantGatlingBlast927_41,0},{0.5833333f,E::PlantGatlingBlast927_41,0},{0.6666667f,E::PlantGatlingBlast927_41,0},{0.75f,E::PlantGatlingBlast927_41,0},{0.8333333f,E::PlantGatlingBlast927_41,0},{0.9166667f,E::PlantGatlingBlast927_41,0},{1.0f,E::PlantGatlingBlast927_41,0},{1.0833334f,E::PlantGatlingEnd927_41,0},{1.1166667f,E::PlantGatlingInterval927_41,0},{1.1666666f,E::PlantGatlingStart927_41,0},{1.25f,E::PlantGatlingBlast927_41,0},{1.3333333f,E::PlantGatlingBlast927_41,0},{1.4166666f,E::PlantGatlingBlast927_41,0},{1.5f,E::PlantGatlingBlast927_41,0},{1.5833333f,E::PlantGatlingBlast927_41,0},{1.6666666f,E::PlantGatlingBlast927_41,0},{1.75f,E::PlantGatlingBlast927_41,0},{1.8333334f,E::PlantGatlingEnd927_41,0},{1.8666667f,E::PlantGatlingInterval927_41,0},{1.9166666f,E::PlantGatlingStart927_41,0},{2.0f,E::PlantGatlingBlast927_41,0},{2.0833333f,E::PlantGatlingBlast927_41,0},{2.1666667f,E::PlantGatlingBlast927_41,0},{2.25f,E::PlantGatlingBlast927_41,0},{2.3333333f,E::PlantGatlingBlast927_41,0},{2.4166667f,E::PlantGatlingBlast927_41,0},{2.5f,E::PlantGatlingBlast927_41,0},{2.5833333f,E::PlantGatlingEnd927_41,0},{2.6166666f,E::PlantGatlingInterval927_41,0},{2.6666667f,E::PlantGatlingStart927_41,0},{2.75f,E::PlantGatlingBlast927_41,0},{2.8333335f,E::PlantGatlingBlast927_41,0},{2.9166667f,E::PlantGatlingBlast927_41,0},{3.0f,E::PlantGatlingBlast927_41,0},{3.0833335f,E::PlantGatlingBlast927_41,0},{3.1666667f,E::PlantGatlingBlast927_41,0},{3.25f,E::PlantGatlingBlast927_41,0},{3.3333335f,E::PlantGatlingEnd927_41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"New State",nullptr,0,1,false,0,true,empty,1,nullptr,0,-1},
 {"shoot","shoot",1.25f,1,false,3,false,shoot,2,shots,uint8_t(std::size(shots)),-1},
 {"shoot_loop","shoot_loop",.16666667f,1,true,3,false,loop,1,repeats,1,-1},
 {"Bigshoot","Bigshoot",3.6666667f,.4f,false,1,false,over,1,blasts,uint8_t(std::size(blasts)),int16_t(E::PlantDefaultStatus41)}};
inline constexpr uint8_t indices[]={0,1,2,3};inline constexpr FusionSourceGraph313Layer layer={0,indices,4,any,1,false};
inline constexpr FusionSourceGraph313 graph={927,states,4,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,true,P::Shoot2,ReadNativeSourceUltimateGatlingParameters927_41};
}
struct SourceUltimateGatling41State {
 bool ready=false,started=false,gun=false;float rate=1;
 SourceAttackTimeline41 raised;uint32_t raisedEvents=0;
};
inline bool SourceUltimateGatling41StateValid(uint16_t kind,bool source,const SourceUltimateGatling41State&s){
 if(!source||kind!=927)return !s.ready&&!s.started&&!s.gun&&s.rate==1&&!s.raised.ready&&!s.raisedEvents;
 return s.ready&&(s.rate==1||s.rate==1.5f||s.rate==2)&&SourcePlantGraph41TimelineValid(SourceUltimateGatling927Graph41::baseProfile,s.raised,s.raisedEvents,false);
}
inline bool SourceUltimateGatling927AttackValid41(const SourcePlantAttack41State&s,uint32_t events){return s.policy==SourcePlantAttack41Policy::Shooter&&s.baseDamage==80&&s.interval==.5f&&SourceShooterParent41StateValid(s.parent)&&!s.selfSpeedPresent&&!s.selfSpeed&&SourcePlantGraph41TimelineValid(SourceUltimateGatling927Graph41::profile,s.timeline,events,true);}
}
