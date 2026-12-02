#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionSourceBigSniper946_41Rules.h"
namespace LawnFusion {
bool ReadNativeSourcePuff1290Graph41(const Plant*,FusionSourceGraph313Parameters&);
bool ReadNativeSourceSniperSideInput41(const Plant*,FusionSourceGraph313Parameters&);
bool ReadNativeSourceSniperSideState41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceSniperSideState41(Plant*,const SourceAttackTimeline41&,uint32_t);
namespace SourceSniperLeaves41 {
inline constexpr FusionSourceGraph313Condition g309e0c0[]={{FusionSourceGraph313Param::Shoot,1,0.f}};
inline constexpr FusionSourceGraph313Edge g309e0[]={{1,0.02f,0,0.75f,false,true,true,g309e0c0,1}};
inline constexpr FusionSourceGraph313Edge g309e1[]={{0,0.f,0,1.f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g309m1[]={{0.083333336f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State g309states[]={
{"idle","idle",2.f,1.f,true,1,false,g309e0,1,nullptr,0,-1},
{"shoot1","shoot1",0.6666667f,1.f,false,1,false,g309e1,1,g309m1,1,-1},
};
inline constexpr uint8_t g309indices[]={0,1};
inline constexpr FusionSourceGraph313Layer g309layers[]={{0,g309indices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g309={309,g309states,2,g309layers,1};
inline constexpr SourceAttackPhase41 g309phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile g309profile={&g309,g309phases,false,"idle",1.f,false};
inline constexpr FusionSourceGraph313Condition g309se0c0[]={{FusionSourceGraph313Param::Shoot2,1,0.f}};
inline constexpr FusionSourceGraph313Edge g309se0[]={{1,0.f,0,1.f,false,true,true,g309se0c0,1}};
inline constexpr FusionSourceGraph313Edge g309se1[]={{0,0.f,0,1.f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g309sm1[]={{0.25f,FusionSourceGraph313Event::PlantAnimShoot2_41,0},{0.41666666f,FusionSourceGraph313Event::PlantAnimShoot2_41,0},{0.5833333f,FusionSourceGraph313Event::PlantAnimShoot2_41,0},{0.75f,FusionSourceGraph313Event::PlantAnimShoot2_41,0},{0.9166667f,FusionSourceGraph313Event::PlantAnimShoot2_41,0},{1.0833334f,FusionSourceGraph313Event::PlantAnimShoot2_41,0}};
inline constexpr FusionSourceGraph313State g309sstates[]={
{"New State",nullptr,0,1.f,false,0,true,g309se0,1,nullptr,0,-1},
{"shoot2","shoot2",1.25f,1.f,false,1,false,g309se1,1,g309sm1,6,-1},
};
inline constexpr uint8_t g309sindices[]={0,1};
inline constexpr FusionSourceGraph313Layer g309slayers[]={{0,g309sindices,2,nullptr,0,true}};
inline constexpr FusionSourceGraph313 g309s={309,g309sstates,2,g309slayers,1};
inline constexpr SourceAttackPhase41 g309sphases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile g309sprofile={&g309s,g309sphases,true,"idle",1.f,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourceSniperSideInput41,nullptr,ReadNativeSourceSniperSideState41,WriteNativeSourceSniperSideState41};
inline constexpr FusionSourceGraph313Condition g1272e0c0[]={{FusionSourceGraph313Param::Shoot,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1272e0[]={{1,0.f,0,1.f,false,true,true,g1272e0c0,1}};
inline constexpr FusionSourceGraph313Edge g1272e1[]={{0,0.f,0,1.f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1272m1[]={{0.25f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State g1272states[]={
{"Nothing",nullptr,0,1.f,false,0,true,g1272e0,1,nullptr,0,-1},
{"shoot","shoot",0.33333334f,1.3f,false,1,false,g1272e1,1,g1272m1,1,-1},
};
inline constexpr uint8_t g1272indices[]={0,1};
inline constexpr FusionSourceGraph313Layer g1272layers[]={{0,g1272indices,2,nullptr,0,true}};
inline constexpr FusionSourceGraph313 g1272={1272,g1272states,2,g1272layers,1};
inline constexpr SourceAttackPhase41 g1272phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile g1272profile={&g1272,g1272phases,true,"idle",1.3f,false};
inline constexpr FusionSourceGraph313Condition g1290e0c0[]={{FusionSourceGraph313Param::Shoot,1,0.f}};
inline constexpr FusionSourceGraph313Condition g1290e0c1[]={{FusionSourceGraph313Param::PlantGather41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1290e0[]={{1,0.15842283f,0,0.7957885f,false,true,true,g1290e0c0,1},{2,0.25f,0,0.875f,false,true,true,g1290e0c1,1}};
inline constexpr FusionSourceGraph313Edge g1290e1[]={{0,0.f,0,0.9688173f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1290m1[]={{0.33333334f,FusionSourceGraph313Event::PlantAnimShoot41,0},{0.41666666f,FusionSourceGraph313Event::PlantAnimShoot41,0},{0.5f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Edge g1290e2[]={{3,0.021684766f,0,0.97831523f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Condition g1290e3c0[]={{FusionSourceGraph313Param::PlantGather41,2,0.f}};
inline constexpr FusionSourceGraph313Condition g1290e3c1[]={{FusionSourceGraph313Param::Shoot,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1290e3[]={{4,0.0640682f,0,0.75f,false,true,true,g1290e3c0,1},{5,0.109856606f,0,0.7500001f,false,true,true,g1290e3c1,1}};
inline constexpr FusionSourceGraph313Edge g1290e4[]={{0,0.04614705f,0,0.95385295f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge g1290e5[]={{3,0.045699f,0,0.908602f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1290m5[]={{0.33333334f,FusionSourceGraph313Event::PlantAnimShoot2_41,0}};
inline constexpr FusionSourceGraph313State g1290states[]={
{"idle","idle",2.f,1.f,true,1,false,g1290e0,2,nullptr,0,-1},
{"shoot","shoot",0.6666667f,1.f,false,1,false,g1290e1,1,g1290m1,3,-1},
{"gather","gather",1.f,1.f,false,0,false,g1290e2,1,nullptr,0,-1},
{"idle_gather","idle_gather",2.f,1.f,true,0,false,g1290e3,2,nullptr,0,-1},
{"disgather","disgather",1.f,1.f,false,0,false,g1290e4,1,nullptr,0,-1},
{"shoot_gather","shoot_gather",0.5f,1.f,false,0,false,g1290e5,1,g1290m5,1,-1},
};
inline constexpr uint8_t g1290indices[]={0,1,2,3,4,5};
inline constexpr FusionSourceGraph313Layer g1290layers[]={{0,g1290indices,6,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g1290={1290,g1290states,6,g1290layers,1};
inline constexpr SourceAttackPhase41 g1290phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::PuffGather,SourceAttackPhase41::PuffGatherIdle,SourceAttackPhase41::PuffDisgather,SourceAttackPhase41::GatlingShoot2};
inline constexpr SourcePlantGraph41Profile g1290profile={&g1290,g1290phases,false,"idle",1.f,false,FusionSourceGraph313Param::PlantGather41,ReadNativeSourcePuff1290Graph41};
}
inline const SourcePlantGraph41Profile*FindSourceSniperLeaves41Profile(uint16_t kind)
{using namespace SourceSniperLeaves41;return kind==946?&g946profile:kind==309?&g309profile:kind==1272?&g1272profile:kind==1290?&g1290profile:nullptr;}
inline bool SourceSniperLeaves309SecondaryValid41(const SourceAttackTimeline41&t,uint32_t events)
{return t.ready&&SourcePlantGraph41TimelineValid(SourceSniperLeaves41::g309sprofile,t,events,false);}
inline bool SourceSniperLeaves946SecondaryValid41(const SourceAttackTimeline41&t,uint32_t events)
{return t.ready&&SourcePlantGraph41TimelineValid(SourceSniperLeaves41::g946sprofile,t,events,false);}
inline bool SourceSniperLeaves41AttackValid(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events)
{
 const auto*p=FindSourceSniperLeaves41Profile(kind);
 return p&&s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==(kind==1272?.3f:kind==309?1.5f:3.f)&&!s.selfSpeedPresent&&!s.selfSpeed&&
  !s.shootSpeedWritten&&!s.shootSpeed&&(s.timeline.ready?SourcePlantGraph41TimelineValid(*p,s.timeline,events,kind==1290||kind==309||kind==946):!events);
}
}
