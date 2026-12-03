#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionWorldActors269Rules.h"
namespace LawnFusion {
inline bool SourcePeaPult41Kind(uint16_t k){return k==1496||k==1499;}
inline bool SourcePeaPultCarry41Kind(uint16_t k){return k==26||k==32||SourcePeaPult41Kind(k);}
struct SourcePeaPult41State {bool attackInProgress=false,bouncing=false,headThrown=false;int32_t airborneShots=0;};
inline bool SourcePeaPult41Fresh(const SourcePeaPult41State&s){return !s.attackInProgress&&!s.bouncing&&!s.headThrown&&!s.airborneShots;}
inline bool SourcePeaPult41FieldsValid(uint16_t k,bool source,const SourcePeaPult41State&s)
{return source&&SourcePeaPult41Kind(k)?s.airborneShots>=0&&s.airborneShots<=4:SourcePeaPult41Fresh(s);}
struct SourcePeaPultCarry41 {int32_t level=0,lilyKind=-1;bool imitatless=false,dieMeansLose=false,uncrashable=false;};
inline bool SourcePeaPultCarryFresh41(const SourcePeaPultCarry41&s){return !s.level&&s.lilyKind==-1&&!s.imitatless&&!s.dieMeansLose&&!s.uncrashable;}
struct SourcePeaPultReceiver267_41 {FusionWorld269Reference plant;float x=0,y=0,remaining=0;bool active=false;};
inline bool SourcePeaPultReceiverFresh267_41(const SourcePeaPultReceiver267_41&s){return !s.plant.id&&!s.plant.token&&!s.x&&!s.y&&!s.remaining&&!s.active;}
inline bool SourcePeaPultReceiverValid267_41(bool source,uint16_t k,const SourcePeaPultReceiver267_41&s)
{return source&&k==267?bool(s.plant.id)==bool(s.plant.token)&&std::isfinite(s.x)&&std::isfinite(s.y)&&std::abs(s.x)<16384&&std::abs(s.y)<16384&&std::isfinite(s.remaining)&&s.remaining>=0&&s.remaining<=1.5f&&(!s.active||s.plant.id):SourcePeaPultReceiverFresh267_41(s);}
bool ReadNativeSourcePeaPult41Graph(const Plant*,FusionSourceGraph313Parameters&);
namespace SourcePeaPult41Graph {
inline constexpr FusionSourceGraph313Condition shoot[]={{FusionSourceGraph313Param::Shoot,1,0}},head[]={{FusionSourceGraph313Param::PlantThrowHead41,1,0}};
inline constexpr FusionSourceGraph313Edge idleEdges[]={{1,0,0,.9f,false,true,true,shoot,1},{2,0,0,.9f,false,true,true,head,1}},exit[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker shootEvents[]={{.22f,FusionSourceGraph313Event::PlantAnimShoot41,0},{.34f,FusionSourceGraph313Event::PlantAnimFirePea41,0},{.46f,FusionSourceGraph313Event::PlantAnimFirePea41,0},{.58f,FusionSourceGraph313Event::PlantAnimFirePea41,0},{.7f,FusionSourceGraph313Event::PlantAnimFirePea41,0},{1.18f,FusionSourceGraph313Event::PlantAnimBounceOver41,0}};
inline constexpr FusionSourceGraph313Marker headEvents[]={{.24f,FusionSourceGraph313Event::PlantAnimThrowHead41,0}};
inline constexpr FusionSourceGraph313State states[]={{"idle","idle",2,1,true,1,false,idleEdges,2,nullptr,0,-1},{"shoot","shoot",1.2f,1,false,1,false,exit,1,shootEvents,6,-1},{"throwHead","throwHead",1.1f,1,false,1,false,exit,1,headEvents,1,-1}};
inline constexpr uint8_t indices[]={0,1,2};inline constexpr FusionSourceGraph313Layer layer={0,indices,3,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={1496,states,3,&layer,1},graph1499={1499,states,3,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline const SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,false,FusionSourceGraph313Param::PlantThrowHead41,ReadNativeSourcePeaPult41Graph},profile1499={&graph1499,phases,false,"idle",1,false,FusionSourceGraph313Param::PlantThrowHead41,ReadNativeSourcePeaPult41Graph};
}
inline const SourcePlantGraph41Profile*FindSourcePeaPult41Profile(uint16_t k){return k==1496?&SourcePeaPult41Graph::profile:k==1499?&SourcePeaPult41Graph::profile1499:nullptr;}
inline bool SourcePeaPult41AttackValid(uint16_t k,const SourcePlantAttack41State&s,uint32_t events)
{return SourcePeaPult41Kind(k)&&s.policy==SourcePlantAttack41Policy::Shooter&&(s.interval==1.5f||(k==1499&&s.interval==1.f))&&(!s.timeline.ready?!events:SourcePlantGraph41TimelineValid(*FindSourcePeaPult41Profile(k),s.timeline,events,true));}
}
