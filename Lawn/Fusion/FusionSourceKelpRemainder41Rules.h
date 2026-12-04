#pragma once
#include "FusionShooterParent41Rules.h"
#include "FusionSourcePlantGraph41.h"
#include "FusionNativeBase41Bridge.h"
#include <cmath>
namespace LawnFusion {
inline bool SourceKelpCore41Kind(uint16_t k){return k==1050||k==941||k==1066;}
inline constexpr float SourceKelpCore41Interval(uint16_t k){return k==1066?3.f:k==941?5.f:0.f;}
// Actual independent Animator grab layer and Moving IEnumerator local28.
// Position is the real mutable Grab Transform, expressed in native Board axes.
struct SourceKelpGrab41State {SourceAttackTimeline41 timeline;uint32_t events=0;float movingElapsed=-1,grabX=0,grabY=0;};
inline bool SourceKelpGrab41Fresh(const SourceKelpGrab41State&s){const auto&t=s.timeline;return !t.ready&&t.phase==SourceAttackPhase41::Idle&&!t.loops&&!t.seconds&&!t.shootQueued&&!t.nearZombie&&!t.shotConsumed&&!t.shoot2Queued&&!t.blending&&t.outgoing==SourceAttackPhase41::Idle&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration&&!s.events&&s.movingElapsed==-1&&!s.grabX&&!s.grabY;}
bool ReadNativeSourceKelpGrab41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceKelpGrab41(Plant*,const SourceAttackTimeline41&,uint32_t);
namespace SourceKelpGraphs41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition down[]={{P::PlantDown41,1,0}},grab[]={{P::PlantKelpGrab41,1,0}},shoot[]={{P::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge searchEnter[]={{1,.25f,0,.87603307f,false,true,true,down,1}},searchExit[]={{0,.25f,0,.8828125f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge grabEnter[]={{1,.25f,0,.75f,false,true,true,grab,1}},grabExit[]={{0,.25f,0,.75409836f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge shootEnter[]={{1,.25f,0,.75f,false,true,true,shoot,1}},shootExit[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge presentEnter[]={{1,0,0,1,false,true,true,shoot,1}},presentExit[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker squashMarker[]={{.5833333f,E::PlantKelpAnimSquash41,0}},grabMarker[]={{.33333334f,E::PlantKelpGrab41,0}},shootMarker[]={{.5f,E::PlantAnimShoot41,0}},presentMarker[]={{.25f,E::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State searchStates[]={{"idle","idle",2.0166667f,1,true,1,false,searchEnter,1,nullptr,0,-1},{"searchzombie","searchzombie",2.15f,1,false,1,false,searchExit,1,squashMarker,1,-1}};
inline constexpr FusionSourceGraph313State grabStates[]={{"New State",nullptr,0,1,false,0,true,grabEnter,1,nullptr,0,-1},{"grab","grab",1.0166667f,1,false,1,false,grabExit,1,grabMarker,1,-1}};
inline constexpr FusionSourceGraph313State shootStates[]={{"New State",nullptr,0,1,false,0,true,shootEnter,1,nullptr,0,-1},{"shoot","shoot",1,1,false,1,false,shootExit,1,shootMarker,1,-1}};
inline constexpr FusionSourceGraph313State presentStates[]={{"New State",nullptr,0,1,false,0,true,presentEnter,1,nullptr,0,-1},{"shoot","shoot",.5f,1,false,1,false,presentExit,1,presentMarker,1,-1}};
inline constexpr uint8_t indices[]={0,1};inline constexpr FusionSourceGraph313Layer baseLayer={0,indices,2,nullptr,0,false},additiveLayer={0,indices,2,nullptr,0,true};
inline constexpr FusionSourceGraph313 searchGraph={1050,searchStates,2,&baseLayer,1},grabGraph={1050,grabStates,2,&additiveLayer,1},shootGraph={941,shootStates,2,&additiveLayer,1},presentGraph={5003,presentStates,2,&additiveLayer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile searchProfile={&searchGraph,phases,false,"idle",1,false,P::Shoot2,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,P::PlantDown41};
inline constexpr SourcePlantGraph41Profile grabProfile={&grabGraph,phases,true,"idle",1,false,P::Shoot2,nullptr,nullptr,ReadNativeSourceKelpGrab41,WriteNativeSourceKelpGrab41,nullptr,nullptr,P::PlantKelpGrab41};
inline constexpr SourcePlantGraph41Profile shootProfile={&shootGraph,phases,true,"idle",1,false},presentProfile={&presentGraph,phases,true,"idle",1,false};
inline const SourcePlantGraph41Profile&Main(uint16_t k){return k==1050?searchProfile:shootProfile;}
}
inline bool SourceKelpGrab41Shape(const SourceKelpGrab41State&s){return SourceKelpGrab41Fresh(s)||
 (std::isfinite(s.movingElapsed)&&(s.movingElapsed==-1||(s.movingElapsed>=0&&s.movingElapsed<=.511f))&&std::isfinite(s.grabX)&&std::isfinite(s.grabY)&&std::abs(s.grabX)<=4096&&std::abs(s.grabY)<=4096&&SourcePlantGraph41TimelineValid(SourceKelpGraphs41::grabProfile,s.timeline,s.events,false));}
inline bool SourceKelpGrab41Fields(uint16_t k,bool source,const SourceKelpGrab41State&s){return source&&SourceKelpCore41Kind(k)?SourceKelpGrab41Shape(s):SourceKelpGrab41Fresh(s);}
inline bool SourceKelpCore41AttackValid(uint16_t k,const SourcePlantAttack41State&s,uint32_t events){return SourceKelpCore41Kind(k)&&s.baseDamage==(k==1050?600:40)&&s.policy==(k==1050?SourcePlantAttack41Policy::DamageOnly:SourcePlantAttack41Policy::PlainPlant)&&s.interval==SourceKelpCore41Interval(k)&&
 SourceShooterParent41Fresh(s.parent)&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceKelpGraphs41::Main(k),s.timeline,events,false):!events);}
// One actual Zombie.onDeath field, not a global event subscription. Host only.
struct SourcePresentKelp5003Death41 {NativePlant41Key owner;uint16_t ownerNet=0,zombieNet=0;uint32_t zombieToken=0;int32_t retainedRaw=0;bool retained=false;};
}
