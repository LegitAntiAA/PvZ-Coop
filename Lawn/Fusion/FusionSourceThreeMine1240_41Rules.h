#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
// ThreeMine has a genuine independent body Animator layer; the inherited
// ThreePeater shoot cursor remains in sourceAttack41.timeline.
struct SourceThreeMine1240State41 {SourceAttackTimeline41 body;uint32_t events=0;bool invincible=false;};
bool ReadNativeSourceThreeMine1240Body41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceThreeMine1240Body41(Plant*,const SourceAttackTimeline41&,uint32_t);
namespace SourceThreeMine1240Graphs41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition rise[]={{P::PlantRise41,1,0}},down[]={{P::PlantDown41,1,0}},shoot[]={{P::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge e0[]={{2,.25f,0,.75f,false,true,true,rise,1}},e1[]={{3,.25f,0,.75f,false,true,true,down,1}},e2[]={{1,.25f,0,.8333333f,true,true,true,nullptr,0}},e3[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313State bodyStates[]={
 {"idle","idle",2,1,true,1,false,e0,1,nullptr,0,-1},
 {"idle2","idle2",2,1,true,1,false,e1,1,nullptr,0,-1},
 {"rise","rise",2,1,false,1,false,e2,1,nullptr,0,int16_t(E::PlantPotatoRaised41)},
 {"down","down",2,1,false,1,false,e3,1,nullptr,0,int16_t(E::PlantPotatoRising41)}};
inline constexpr uint8_t bodyIndices[]={0,1,2,3};inline constexpr FusionSourceGraph313Layer bodyLayer={0,bodyIndices,4,nullptr,0,false};
inline constexpr FusionSourceGraph313 bodyGraph={1240,bodyStates,4,&bodyLayer,1};
inline constexpr SourceAttackPhase41 bodyPhases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2};
inline const SourcePlantGraph41Profile body=[](){SourcePlantGraph41Profile p{&bodyGraph,bodyPhases,false,"idle",1};p.primaryParameter=P::PlantRise41;p.secondaryParameter=P::PlantDown41;p.readState=ReadNativeSourceThreeMine1240Body41;p.writeState=WriteNativeSourceThreeMine1240Body41;return p;}();
// The "shooting" parameter has writers only in BoardTag.rogueShooting.
// This ordinary graph keeps the reachable null default and shoot state.
inline constexpr FusionSourceGraph313Edge any[]={{1,.25f,0,.75f,false,true,true,shoot,1}};
inline constexpr FusionSourceGraph313Marker marker[]={{.41666666f,E::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State shootStates[]={
 {"New State",nullptr,0,1,false,0,true,nullptr,0,nullptr,0,-1},
 {"shoot","shoot",.6666667f,1,false,1,false,nullptr,0,marker,1,-1}};
inline constexpr uint8_t shootIndices[]={0,1};inline constexpr FusionSourceGraph313Layer shootLayer={0,shootIndices,2,any,1,true};
inline constexpr FusionSourceGraph313 shootGraph={1240,shootStates,2,&shootLayer,1};
inline constexpr SourceAttackPhase41 shootPhases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile shooting={&shootGraph,shootPhases,true,"idle",1};
}
inline bool SourceThreeMine1240Fresh41(const SourceThreeMine1240State41&s){const auto&t=s.body;return !s.invincible&&!s.events&&!t.ready&&t.phase==SourceAttackPhase41::Idle&&!t.loops&&!t.seconds&&!t.shootQueued&&!t.nearZombie&&!t.shotConsumed&&!t.shoot2Queued&&!t.blending&&t.outgoing==SourceAttackPhase41::Idle&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration;}
inline bool SourceThreeMine1240Shape41(const SourceThreeMine1240State41&s){return SourceThreeMine1240Fresh41(s)||SourcePlantGraph41TimelineValid(SourceThreeMine1240Graphs41::body,s.body,s.events,true);}
inline bool SourceThreeMine1240Fields41(uint16_t kind,bool source,const SourceThreeMine1240State41&s){return source&&kind==1240?SourceThreeMine1240Shape41(s):SourceThreeMine1240Fresh41(s);}
inline bool SourceThreeMine1240Attack41Valid(const SourcePlantAttack41State&s,uint32_t events){return s.policy==SourcePlantAttack41Policy::Shooter&&s.baseDamage==30&&s.interval>=.3f&&s.interval<=1.5f&&!s.selfSpeedPresent&&!s.selfSpeed&&!s.shootSpeedWritten&&!s.shootSpeed&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceThreeMine1240Graphs41::shooting,s.timeline,events,false):!events);}
}
