#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionSourceDirectShooterTail8_41State.h"
namespace LawnFusion {
bool ReadNativeSourceTail8MainParameters41(const Plant*,FusionSourceGraph313Parameters&);
bool ReadNativeSourceTail8SideParameters41(const Plant*,FusionSourceGraph313Parameters&);
bool ConsumeNativeSourceTail8Parameters41(Plant*,FusionSourceGraph313TriggerMask);
bool ReadNativeSourceTail8SideState41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceTail8SideState41(Plant*,const SourceAttackTimeline41&,uint32_t);
namespace SourceDirectShooterTail8_41 {
inline constexpr FusionSourceGraph313Edge g1175e0[]={{2,0.25f,0,0.8888889f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge g1175e1[]={{2,0.25f,0,0.9375f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1175m1[]={{0.5f,FusionSourceGraph313Event::PlantAnimGrab41,0}};
inline constexpr FusionSourceGraph313Condition g1175e2c0[]={{FusionSourceGraph313Param::PlantAttack41,1,0.0f}};
inline constexpr FusionSourceGraph313Edge g1175e2[]={{1,0.25f,0,0.9375f,false,true,true,g1175e2c0,1}};
inline constexpr FusionSourceGraph313State g1175states[]={{"Fangzhi","Fangzhi",2.25f,1.0f,false,1,false,g1175e0,1,nullptr,0,-1},
{"Attack","Attack",1.6666666f,2.1f,false,1,false,g1175e1,1,g1175m1,1,int16_t(FusionSourceGraph313Event::PlantDefaultStatus41)},
{"Idle","Idle",4.0f,1.8f,true,1,false,g1175e2,1,nullptr,0,-1}};
inline constexpr uint8_t g1175indices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer g1175layers[]={{0,g1175indices,3,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g1175={1175,g1175states,3,g1175layers,1};
inline constexpr SourceAttackPhase41 g1175phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile g1175profile={&g1175,g1175phases,false,"Fangzhi",1.f,false,FusionSourceGraph313Param::PlantAttack41,ReadNativeSourceTail8MainParameters41,ConsumeNativeSourceTail8Parameters41};
inline constexpr FusionSourceGraph313Marker g1175sm1[]={{0.41666666f,FusionSourceGraph313Event::PlantAnimShoot41,0},{0.6666667f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Condition g1175sanyc0[]={{FusionSourceGraph313Param::Shoot,1,0.0f}};
inline constexpr FusionSourceGraph313Edge g1175sany[]={{1,0.25f,0,0.75f,false,true,true,g1175sanyc0,1}};
inline constexpr FusionSourceGraph313State g1175sstates[]={{"New State",nullptr,0.0f,1.0f,false,0,true,nullptr,0,nullptr,0,-1},
{"shoot","shoot",0.9166667f,1.0f,false,0,false,nullptr,0,g1175sm1,2,-1}};
inline constexpr uint8_t g1175sindices[]={0,1};
inline constexpr FusionSourceGraph313Layer g1175slayers[]={{0,g1175sindices,2,g1175sany,1,true}};
inline constexpr FusionSourceGraph313 g1175s={1175,g1175sstates,2,g1175slayers,1};
inline constexpr SourceAttackPhase41 g1175sphases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile g1175sprofile={&g1175s,g1175sphases,true,"New State",1.f,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourceTail8SideParameters41,ConsumeNativeSourceTail8Parameters41,ReadNativeSourceTail8SideState41,WriteNativeSourceTail8SideState41};
inline constexpr FusionSourceGraph313Condition g1347anyc0[]={{FusionSourceGraph313Param::PlantIdle1_41,1,0.0f}};
inline constexpr FusionSourceGraph313Condition g1347anyc1[]={{FusionSourceGraph313Param::PlantIdle2_41,1,0.0f}};
inline constexpr FusionSourceGraph313Condition g1347anyc2[]={{FusionSourceGraph313Param::PlantIdle3_41,1,0.0f}};
inline constexpr FusionSourceGraph313Edge g1347any[]={{0,0.25f,0,0.75f,false,true,true,g1347anyc0,1},{1,0.25f,0,0.75f,false,true,true,g1347anyc1,1},{2,0.25f,0,0.75f,false,true,true,g1347anyc2,1}};
inline constexpr FusionSourceGraph313State g1347states[]={{"idle","idle",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},
{"idle2","idle2",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},
{"idle3","idle3",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1}};
inline constexpr uint8_t g1347indices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer g1347layers[]={{0,g1347indices,3,g1347any,3,false}};
inline constexpr FusionSourceGraph313 g1347={1347,g1347states,3,g1347layers,1};
inline constexpr SourceAttackPhase41 g1347phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile g1347profile={&g1347,g1347phases,false,"idle",1.f,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourceTail8MainParameters41,ConsumeNativeSourceTail8Parameters41};
inline constexpr FusionSourceGraph313Marker g1347sm1[]={{0.41666666f,FusionSourceGraph313Event::PlantAnimShoot41,0},{0.6666667f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Marker g1347sm2[]={{0.41666666f,FusionSourceGraph313Event::PlantAnimShoot41,0},{0.6666667f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Marker g1347sm3[]={{0.3f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Condition g1347sanyc0[]={{FusionSourceGraph313Param::PlantShoot3_41,1,0.0f}};
inline constexpr FusionSourceGraph313Condition g1347sanyc1[]={{FusionSourceGraph313Param::Shoot2,1,0.0f}};
inline constexpr FusionSourceGraph313Condition g1347sanyc2[]={{FusionSourceGraph313Param::Shoot,1,0.0f}};
inline constexpr FusionSourceGraph313Edge g1347sany[]={{3,0.25f,0,0.75f,false,true,true,g1347sanyc0,1},{1,0.25f,0,0.75f,false,true,true,g1347sanyc1,1},{2,0.25f,0,0.75f,false,true,true,g1347sanyc2,1}};
inline constexpr FusionSourceGraph313State g1347sstates[]={{"New State",nullptr,0.0f,1.0f,false,0,true,nullptr,0,nullptr,0,-1},
{"shoot2","shoot2",0.8333333f,1.0f,false,1,false,nullptr,0,g1347sm1,2,-1},
{"shoot1","shoot1",0.8333333f,1.0f,false,1,false,nullptr,0,g1347sm2,2,-1},
{"shoot3","shoot3",0.5f,1.0f,false,1,false,nullptr,0,g1347sm3,1,-1}};
inline constexpr uint8_t g1347sindices[]={0,1,2,3};
inline constexpr FusionSourceGraph313Layer g1347slayers[]={{0,g1347sindices,4,g1347sany,3,true}};
inline constexpr FusionSourceGraph313 g1347s={1347,g1347sstates,4,g1347slayers,1};
inline constexpr SourceAttackPhase41 g1347sphases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2};
inline constexpr SourcePlantGraph41Profile g1347sprofile={&g1347s,g1347sphases,true,"New State",1.f,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourceTail8SideParameters41,ConsumeNativeSourceTail8Parameters41,ReadNativeSourceTail8SideState41,WriteNativeSourceTail8SideState41};
}
inline bool SourceDirectShooterTail8Kind41(uint16_t kind){return kind==1175||kind==1347;}
inline const SourcePlantGraph41Profile*FindSourceDirectShooterTail8Profile41(uint16_t kind)
{using namespace SourceDirectShooterTail8_41;return kind==1175?&g1175profile:kind==1347?&g1347profile:nullptr;}
inline const SourcePlantGraph41Profile*FindSourceDirectShooterTail8SideProfile41(uint16_t kind)
{using namespace SourceDirectShooterTail8_41;return kind==1175?&g1175sprofile:kind==1347?&g1347sprofile:nullptr;}
inline bool SourceDirectShooterTail8AttackValid41(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events)
{const auto*p=FindSourceDirectShooterTail8Profile41(kind);return p&&s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==1.5f&&
 !s.selfSpeedPresent&&!s.selfSpeed&&!s.shootSpeedWritten&&!s.shootSpeed&&(s.timeline.ready?SourcePlantGraph41TimelineValid(*p,s.timeline,events,true):!events);}
inline bool SourceDirectShooterTail8SideValid41(uint16_t kind,const SourceDirectShooterTail8_41State&s)
{const auto*p=FindSourceDirectShooterTail8SideProfile41(kind);return p&&SourceDirectShooterTail8FieldsValid41(kind,true,s)&&
 s.secondary.ready&&SourcePlantGraph41TimelineValid(*p,s.secondary,s.secondaryEvents,false);}
}
