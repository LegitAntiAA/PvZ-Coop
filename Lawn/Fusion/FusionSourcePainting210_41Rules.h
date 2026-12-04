#pragma once
#include "FusionShooterParent41Rules.h"
#include "FusionSourcePlantGraph41.h"
#include "FusionWorldActors269Rules.h"
#include <array>
#include <map>
#include <memory>
#include <vector>
#include <cmath>
namespace LawnFusion {
using SourcePaintingHash210_41=std::array<uint8_t,32>;
inline bool SourcePaintingHashEmpty210_41(const SourcePaintingHash210_41&h){for(auto b:h)if(b)return false;return true;}
struct SourcePaintingBlob210_41 {SourcePaintingHash210_41 hash{};std::vector<uint32_t>pixels;std::vector<uint8_t>encoded;};
// One board/epoch byte registry, shared by renderer, authoritative command
// receiver and reliable transport. Plant snapshots contain only its content ref.
struct SourcePaintingRegistry210_41 {uint32_t epoch=0;std::map<SourcePaintingHash210_41,std::shared_ptr<const SourcePaintingBlob210_41>>images;};
struct SourceAbstractPlant210_41 {
 bool present=false,applied=false;SourcePaintingHash210_41 image{};int32_t revision=0;
 std::array<float,6>local{}; // Actual newly-parented drawing Transform, relative to Plant root.
};
inline bool SourceAbstractPlantFresh210_41(const SourceAbstractPlant210_41&s){if(s.present||s.applied||s.revision||!SourcePaintingHashEmpty210_41(s.image))return false;for(auto f:s.local)if(f!=0)return false;return true;}
inline bool SourceAbstractPlantShape210_41(const SourceAbstractPlant210_41&s){if(!s.present)return SourceAbstractPlantFresh210_41(s);for(auto f:s.local)if(!std::isfinite(f)||std::abs(f)>1000000)return false;return s.applied?!SourcePaintingHashEmpty210_41(s.image):SourcePaintingHashEmpty210_41(s.image);}
inline bool SourceAbstractPlantFields210_41(bool source,const SourceAbstractPlant210_41&s){return source?SourceAbstractPlantShape210_41(s):SourceAbstractPlantFresh210_41(s);}
struct SourcePaintingOpen210_41 {FusionWorld269Reference target;uint8_t drawer=255;uint32_t openingSequence=0;bool previousPause=false;};
inline bool SourcePaintingOpenShape210_41(const SourcePaintingOpen210_41&s){if(!s.target.id)return !s.target.token&&s.drawer==255&&!s.openingSequence&&!s.previousPause;return s.target.token&&s.drawer<4&&s.openingSequence;}
struct SourcePaintingLayers210_41 {SourceAttackTimeline41 face,pen;};
inline bool SourcePaintingCursorFresh210_41(const SourceAttackTimeline41&t){return !t.ready&&t.phase==SourceAttackPhase41::Idle&&!t.loops&&!t.seconds&&!t.shootQueued&&!t.nearZombie&&!t.shotConsumed&&!t.shoot2Queued&&!t.blending&&t.outgoing==SourceAttackPhase41::Idle&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration;}
inline bool SourcePaintingLayersFresh210_41(const SourcePaintingLayers210_41&s){return SourcePaintingCursorFresh210_41(s.face)&&SourcePaintingCursorFresh210_41(s.pen);}
// Actual async SetAbstractPlant/d__21. These target-owned one-shot continuations
// spend the existing unscaled App update boundary, including paused menus.
// They carry no extra simulation timer and clients do not execute them.
struct SourcePaintingYield210_41 {uint32_t fullUid=0,token=0;int32_t revision=0,startingAppUpdate=0;SourcePaintingHash210_41 image{};};
bool ReadNativePaintingFace210_41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativePaintingFace210_41(Plant*,const SourceAttackTimeline41&,uint32_t);
bool ReadNativePaintingPen210_41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativePaintingPen210_41(Plant*,const SourceAttackTimeline41&,uint32_t);
namespace SourcePaintingGraphs210_41 {
using P=FusionSourceGraph313Param;using S=FusionSourceGraph313State;using E=FusionSourceGraph313Edge;
inline constexpr SourceAttackPhase41 basePhase[]={SourceAttackPhase41::ShooterEmpty},sidePhases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr uint8_t one[]={0},two[]={0,1};
inline constexpr S baseState={"idle","idle",2.f,1,true,1,false,nullptr,0,nullptr,0,-1};
inline constexpr FusionSourceGraph313Layer baseLayer={0,one,1,nullptr,0,false};
inline constexpr FusionSourceGraph313 baseGraph={210,&baseState,1,&baseLayer,1};
inline constexpr SourcePlantGraph41Profile base={&baseGraph,basePhase,false,"idle",1};
inline constexpr FusionSourceGraph313Condition blinkCondition={P::PlantBlink210_41,1,0},summonCondition={P::PlantSummon41,1,0};
inline constexpr E faceAny={1,0,0,.75f,false,true,true,&blinkCondition,1},faceExit={0,0,0,1,true,true,true,nullptr,0};
inline constexpr S faceStates[]={
 {"Rest","Rest",.016666668f,1,true,0,false,nullptr,0,nullptr,0,-1},
 {"Blink","Blink",.3166667f,1,false,0,false,&faceExit,1,nullptr,0,-1}};
inline constexpr FusionSourceGraph313Layer faceLayer={0,two,2,&faceAny,1,false};
inline constexpr FusionSourceGraph313 faceGraph={210,faceStates,2,&faceLayer,1};
inline constexpr E penAny={1,0,0,.75f,false,true,true,&summonCondition,1},penExit={0,.08f,0,1,true,true,true,nullptr,0};
inline constexpr S penStates[]={
 {"Rest","Rest",2.f,1,true,1,false,nullptr,0,nullptr,0,-1},
 {"Summon","Summon",.8333333f,1,false,0,false,&penExit,1,nullptr,0,-1}};
inline constexpr FusionSourceGraph313Layer penLayer={0,two,2,&penAny,1,false};
inline constexpr FusionSourceGraph313 penGraph={210,penStates,2,&penLayer,1};
inline const SourcePlantGraph41Profile face=[](){SourcePlantGraph41Profile p{&faceGraph,sidePhases,false,"Rest",1};p.readState=ReadNativePaintingFace210_41;p.writeState=WriteNativePaintingFace210_41;p.primaryParameter=P::PlantBlink210_41;return p;}();
inline const SourcePlantGraph41Profile pen=[](){SourcePlantGraph41Profile p{&penGraph,sidePhases,false,"Rest",1};p.readState=ReadNativePaintingPen210_41;p.writeState=WriteNativePaintingPen210_41;p.primaryParameter=P::PlantSummon41;return p;}();
}
inline bool SourcePaintingSideShape210_41(const SourcePlantGraph41Profile&p,const SourceAttackTimeline41&t){return !t.nearZombie&&!t.shotConsumed&&!t.shoot2Queued&&(t.ready?SourcePlantGraph41TimelineValid(p,t,0,false):SourcePaintingCursorFresh210_41(t));}
inline bool SourcePaintingLayersShape210_41(const SourcePaintingLayers210_41&s){return SourcePaintingSideShape210_41(SourcePaintingGraphs210_41::face,s.face)&&SourcePaintingSideShape210_41(SourcePaintingGraphs210_41::pen,s.pen)&&s.face.ready==s.pen.ready;}
inline bool SourcePaintingLayersFields210_41(uint16_t kind,bool source,const SourcePaintingLayers210_41&s){return kind==210&&source?SourcePaintingLayersShape210_41(s):SourcePaintingLayersFresh210_41(s);}

inline bool SourcePaintingAttack210_41(const SourcePlantAttack41State&s,uint32_t events){return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&!events&&(!s.timeline.ready||SourcePlantGraph41TimelineValid(SourcePaintingGraphs210_41::base,s.timeline,0,false));}

}
