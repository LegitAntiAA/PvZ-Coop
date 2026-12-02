#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
bool ReadNativeSourceCornUmbrellaSide41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceCornUmbrellaSide41(Plant*,const SourceAttackTimeline41&,uint32_t);
struct SourceSmallUmbrellaBox1301_41 {float x,y,width,height;};
inline constexpr SourceSmallUmbrellaBox1301_41 kSourceSmallUmbrella1301Boxes41[]={{0.096879125f,2.1898398f,4.7069025f,5.3796797f},{0.5953563f,-0.31903005f,1.3618704f,5.8209014f}};
namespace SourceCornUmbrella41 {
inline constexpr FusionSourceGraph313Condition g975e0c0[]={{FusionSourceGraph313Param::PlantBlock41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g975e0[]={{1,0.04249978f,0.f,0.97911483f,false,true,true,g975e0c0,1}};
inline constexpr FusionSourceGraph313Edge g975e1[]={{0,0.050937593f,0.f,0.9490624f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g975m1[]={{0.f,FusionSourceGraph313Event::PlantBlockStart41,0},{0.75f,FusionSourceGraph313Event::PlantBlockOver41,0},{0.75f,FusionSourceGraph313Event::PlantAllBlockOver41,0}};
inline constexpr FusionSourceGraph313State g975states[]={
{"idle","idle",2.0f,1.f,true,1,false,g975e0,1,nullptr,0,-1},
{"block","block",1.0f,1.2f,false,1,false,g975e1,1,g975m1,3,-1},
};
inline constexpr uint8_t g975indices[]={0,1};
inline constexpr FusionSourceGraph313Layer g975layers[]={{0,g975indices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g975={975,g975states,2,g975layers,1};
inline constexpr SourceAttackPhase41 g975phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile g975profile={&g975,g975phases,false,"idle",1.f,false,FusionSourceGraph313Param::Shoot,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,FusionSourceGraph313Param::PlantBlock41};
inline constexpr FusionSourceGraph313Condition g975se0c0[]={{FusionSourceGraph313Param::Shoot,1,0.f}};
inline constexpr FusionSourceGraph313Edge g975se0[]={{1,0.f,0.055263117f,0.8359649f,false,true,true,g975se0c0,1}};
inline constexpr FusionSourceGraph313Edge g975se1[]={{0,0.f,0.f,1.f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g975sm1[]={{0.16666667f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State g975sstates[]={
{"New State",nullptr,0.f,1.f,false,0,true,g975se0,1,nullptr,0,-1},
{"shoot","shoot",0.33333334f,1.f,false,1,false,g975se1,1,g975sm1,1,-1},
};
inline constexpr uint8_t g975sindices[]={0,1};
inline constexpr FusionSourceGraph313Layer g975slayers[]={{0,g975sindices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g975s={975,g975sstates,2,g975slayers,1};
inline constexpr SourceAttackPhase41 g975sphases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile g975sprofile={&g975s,g975sphases,false,"idle",1.f,false,FusionSourceGraph313Param::Shoot,nullptr,nullptr,ReadNativeSourceCornUmbrellaSide41,WriteNativeSourceCornUmbrellaSide41,nullptr,nullptr,FusionSourceGraph313Param::PlantBlock41};
inline constexpr FusionSourceGraph313Condition g1207e0c0[]={{FusionSourceGraph313Param::PlantBlock41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1207e0[]={{1,0.04249978f,0.f,0.97911483f,false,true,true,g1207e0c0,1}};
inline constexpr FusionSourceGraph313Edge g1207e1[]={{0,0.050937593f,0.f,0.9490624f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1207m1[]={{0.f,FusionSourceGraph313Event::PlantBlockStart41,0},{0.75f,FusionSourceGraph313Event::PlantBlockOver41,0},{0.75f,FusionSourceGraph313Event::PlantAllBlockOver41,0}};
inline constexpr FusionSourceGraph313State g1207states[]={
{"idle","idle",2.0f,1.f,true,1,false,g1207e0,1,nullptr,0,-1},
{"block","block",1.0f,1.2f,false,1,false,g1207e1,1,g1207m1,3,-1},
};
inline constexpr uint8_t g1207indices[]={0,1};
inline constexpr FusionSourceGraph313Layer g1207layers[]={{0,g1207indices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g1207={1207,g1207states,2,g1207layers,1};
inline constexpr SourceAttackPhase41 g1207phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile g1207profile={&g1207,g1207phases,false,"idle",1.f,false,FusionSourceGraph313Param::Shoot,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,FusionSourceGraph313Param::PlantBlock41};
inline constexpr FusionSourceGraph313Condition g1301e0c0[]={{FusionSourceGraph313Param::PlantBlock41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1301e0[]={{1,0.f,0.f,0.75f,false,true,true,g1301e0c0,1}};
inline constexpr FusionSourceGraph313Edge g1301e1[]={{0,0.f,0.f,1.f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1301m1[]={{0.16666667f,FusionSourceGraph313Event::PlantSmallAnimBlock41,0}};
inline constexpr FusionSourceGraph313State g1301states[]={
{"idle","idle",2.0f,1.f,true,0,false,g1301e0,1,nullptr,0,-1},
{"block","block",0.5f,1.f,false,0,false,g1301e1,1,g1301m1,1,-1},
};
inline constexpr uint8_t g1301indices[]={0,1};
inline constexpr FusionSourceGraph313Layer g1301layers[]={{0,g1301indices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g1301={1301,g1301states,2,g1301layers,1};
inline constexpr SourceAttackPhase41 g1301phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile g1301profile={&g1301,g1301phases,false,"idle",1.f,false,FusionSourceGraph313Param::Shoot,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,FusionSourceGraph313Param::PlantBlock41};
inline constexpr FusionSourceGraph313Condition g1453e0c0[]={{FusionSourceGraph313Param::Shoot,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1453e0[]={{1,0.1715517f,0.f,0.91422415f,false,true,true,g1453e0c0,1}};
inline constexpr FusionSourceGraph313Edge g1453e1[]={{0,0.25000012f,0.f,0.8038794f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1453m1[]={{0.35f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State g1453states[]={
{"idle","idle",2.0f,1.f,true,1,false,g1453e0,1,nullptr,0,-1},
{"shoot","shoot",1.0f,1.f,false,1,false,g1453e1,1,g1453m1,1,-1},
};
inline constexpr uint8_t g1453indices[]={0,1};
inline constexpr FusionSourceGraph313Layer g1453layers[]={{0,g1453indices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g1453={1453,g1453states,2,g1453layers,1};
inline constexpr SourceAttackPhase41 g1453phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile g1453profile={&g1453,g1453phases,false,"idle",1.f,false,FusionSourceGraph313Param::PlantBlock41,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,FusionSourceGraph313Param::Shoot};
inline constexpr FusionSourceGraph313Condition g1453se0c0[]={{FusionSourceGraph313Param::PlantBlock41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1453se0[]={{1,0.f,0.f,0.75f,false,true,true,g1453se0c0,1}};
inline constexpr FusionSourceGraph313Edge g1453se1[]={{0,0.f,0.f,1.f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1453sm1[]={{0.f,FusionSourceGraph313Event::PlantBlockStart41,0},{0.75f,FusionSourceGraph313Event::PlantBlockOver41,0},{0.75f,FusionSourceGraph313Event::PlantAllBlockOver41,0}};
inline constexpr FusionSourceGraph313State g1453sstates[]={
{"New State",nullptr,0.f,1.f,false,0,true,g1453se0,1,nullptr,0,-1},
{"block","block",1.0f,1.f,false,1,false,g1453se1,1,g1453sm1,3,-1},
};
inline constexpr uint8_t g1453sindices[]={0,1};
inline constexpr FusionSourceGraph313Layer g1453slayers[]={{0,g1453sindices,2,nullptr,0,true}};
inline constexpr FusionSourceGraph313 g1453s={1453,g1453sstates,2,g1453slayers,1};
inline constexpr SourceAttackPhase41 g1453sphases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile g1453sprofile={&g1453s,g1453sphases,true,"idle",1.f,false,FusionSourceGraph313Param::PlantBlock41,nullptr,nullptr,ReadNativeSourceCornUmbrellaSide41,WriteNativeSourceCornUmbrellaSide41,nullptr,nullptr,FusionSourceGraph313Param::Shoot};
inline constexpr FusionSourceGraph313Condition g1455e0c0[]={{FusionSourceGraph313Param::PlantBlock41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1455e0[]={{1,0.04249978f,0.f,0.97911483f,false,true,true,g1455e0c0,1}};
inline constexpr FusionSourceGraph313Edge g1455e1[]={{0,0.050937593f,0.f,0.9490624f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1455m1[]={{0.f,FusionSourceGraph313Event::PlantBlockStart41,0},{0.75f,FusionSourceGraph313Event::PlantBlockOver41,0},{0.75f,FusionSourceGraph313Event::PlantAllBlockOver41,0}};
inline constexpr FusionSourceGraph313State g1455states[]={
{"idle","idle",2.0f,1.f,true,1,false,g1455e0,1,nullptr,0,-1},
{"block","block",1.0f,1.2f,false,1,false,g1455e1,1,g1455m1,3,-1},
};
inline constexpr uint8_t g1455indices[]={0,1};
inline constexpr FusionSourceGraph313Layer g1455layers[]={{0,g1455indices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g1455={1455,g1455states,2,g1455layers,1};
inline constexpr SourceAttackPhase41 g1455phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile g1455profile={&g1455,g1455phases,false,"idle",1.f,false,FusionSourceGraph313Param::Shoot,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,FusionSourceGraph313Param::PlantBlock41};
}
inline bool SourceCornUmbrella41Kind(uint16_t kind){return kind==975||kind==1207||kind==1301||kind==1453||kind==1455;}
inline bool SourceCornUmbrella41SecondLayerKind(uint16_t kind){return kind==975||kind==1453;}
inline const SourcePlantGraph41Profile*FindSourceCornUmbrella41Profile(uint16_t kind,bool side=false){using namespace SourceCornUmbrella41;if(side)return kind==975?&g975sprofile:kind==1453?&g1453sprofile:nullptr;switch(kind){case 975:return &g975profile;case 1207:return &g1207profile;case 1301:return &g1301profile;case 1453:return &g1453profile;case 1455:return &g1455profile;default:return nullptr;}}

struct SourceCornUmbrellaLayer41State {SourceAttackTimeline41 timeline;uint32_t events=0;};
inline bool SourceCornUmbrellaLayer41Fresh(const SourceCornUmbrellaLayer41State&s)
{const auto&t=s.timeline;return !t.ready&&t.phase==SourceAttackPhase41::Idle&&!t.loops&&!t.seconds&&!t.shootQueued&&!t.nearZombie&&!t.shotConsumed&&!t.shoot2Queued&&!t.blending&&t.outgoing==SourceAttackPhase41::Idle&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration&&!s.events;}
inline bool SourceCornUmbrellaLayer41Valid(uint16_t kind,bool source,const SourceCornUmbrellaLayer41State&s)
{if(!source||!SourceCornUmbrella41SecondLayerKind(kind))return SourceCornUmbrellaLayer41Fresh(s);if(!s.timeline.ready)return SourceCornUmbrellaLayer41Fresh(s);const auto*p=FindSourceCornUmbrella41Profile(kind,true);return !s.timeline.shootQueued&&!s.timeline.shoot2Queued&&SourcePlantGraph41TimelineValid(*p,s.timeline,s.events,false);}
inline bool SourceCornUmbrellaAttack41Valid(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events)
{const auto*p=FindSourceCornUmbrella41Profile(kind);return p&&s.policy==(kind==975?SourcePlantAttack41Policy::PlainPlant:SourcePlantAttack41Policy::DamageOnly)&&s.interval==(kind==975?.5f:0.f)&&SourceShooterParent41Fresh(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&(s.timeline.ready?SourcePlantGraph41TimelineValid(*p,s.timeline,events,SourceCornUmbrella41SecondLayerKind(kind)):!events);}
}
