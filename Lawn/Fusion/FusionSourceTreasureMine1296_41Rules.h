#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include <cmath>
namespace LawnFusion {
struct SourceTreasureMine1296State41 {float timer=0,flashTimer=0;int32_t restPlant=3;SourceAttackTimeline41 flash;uint32_t flashEvents=0;};
bool ReadNativeSourceTreasure1296Flash41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceTreasure1296Flash41(Plant*,const SourceAttackTimeline41&,uint32_t);
namespace SourceTreasure1296Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition rise[]={{P::PlantRise41,1,0}},flash[]={{P::PlantFlash41,1,0}};
inline constexpr FusionSourceGraph313Edge e0[]={{1,.02f,0,.75f,false,true,true,rise,1}},e1[]={{2,.25f,0,.7f,true,true,true,nullptr,0}},e2[]={{3,.02f,0,1,true,true,true,nullptr,0}},e3[]={{0,.02f,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker[]={{1,E::PlantAnimGive41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",.083333336f,1,false,1,false,e0,1,nullptr,0,-1},
 {"rise","rise",.8333333f,1,false,1,false,e1,1,nullptr,0,-1},
 {"armed","armed",2,1,true,1,false,e2,1,marker,1,-1},
 {"unrise","unrise",.8333333f,1,false,1,false,e3,1,nullptr,0,-1}};
inline constexpr uint8_t indices[]={0,1,2,3};inline constexpr FusionSourceGraph313Layer layer={0,indices,4,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={1296,states,4,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2};
inline const SourcePlantGraph41Profile main=[](){SourcePlantGraph41Profile p{&graph,phases,false,"idle",1};p.primaryParameter=P::PlantRise41;return p;}();
inline constexpr FusionSourceGraph313Edge flashStart[]={{1,.25f,0,.75f,false,true,true,flash,1}},flashEnd[]={{0,.25f,0,0,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313State flashStates[]={{"New State",nullptr,0,1,false,0,true,nullptr,0,nullptr,0,-1},{"flash","flash",.083333336f,1,false,1,false,flashEnd,1,nullptr,0,-1}};
inline constexpr uint8_t flashIndices[]={0,1};inline constexpr FusionSourceGraph313Layer flashLayer={0,flashIndices,2,flashStart,1,true};
inline constexpr FusionSourceGraph313 flashGraph={1296,flashStates,2,&flashLayer,1};
inline constexpr SourceAttackPhase41 flashPhases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline const SourcePlantGraph41Profile flashing=[](){SourcePlantGraph41Profile p{&flashGraph,flashPhases,true,"idle",1};p.primaryParameter=P::PlantFlash41;p.readState=ReadNativeSourceTreasure1296Flash41;p.writeState=WriteNativeSourceTreasure1296Flash41;return p;}();
}
inline bool SourceTreasure1296Fresh41(const SourceTreasureMine1296State41&s){const auto&t=s.flash;return !s.timer&&!s.flashTimer&&s.restPlant==3&&!s.flashEvents&&!t.ready&&t.phase==SourceAttackPhase41::Idle&&!t.loops&&!t.seconds&&!t.shootQueued&&!t.nearZombie&&!t.shotConsumed&&!t.shoot2Queued&&!t.blending&&t.outgoing==SourceAttackPhase41::Idle&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration;}
inline bool SourceTreasure1296Shape41(const SourceTreasureMine1296State41&s){return SourceTreasure1296Fresh41(s)||(std::isfinite(s.timer)&&std::isfinite(s.flashTimer)&&s.timer>=0&&s.timer<=2147483648.f&&s.flashTimer>=0&&s.flashTimer<=2147483648.f&&s.restPlant>=0&&s.restPlant<=3&&SourcePlantGraph41TimelineValid(SourceTreasure1296Graph41::flashing,s.flash,s.flashEvents,false));}
inline bool SourceTreasure1296Fields41(uint16_t kind,bool source,const SourceTreasureMine1296State41&s){return source&&kind==1296?SourceTreasure1296Shape41(s):SourceTreasure1296Fresh41(s);}
inline bool SourceTreasure1296AttackValid41(const SourcePlantAttack41State&s,uint32_t events){return s.policy==SourcePlantAttack41Policy::DamageOnly&&s.baseDamage==1800&&!s.interval&&SourceShooterParent41Fresh(s.parent)&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceTreasure1296Graph41::main,s.timeline,events,false):!events);}
inline bool SourceTreasure1296BitmapValid41(uint64_t cells){return !(cells>>60);}
struct SourceTreasurePoint1296_41 {int column=0,row=0;};
}
