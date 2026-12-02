#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
namespace SourceShooterGraphLeaf41 {
inline constexpr FusionSourceGraph313Condition g242e0c0[]={{FusionSourceGraph313Param::Shoot,1,0.f}};
inline constexpr FusionSourceGraph313Edge g242e0[]={{1,0.25f,0,0.9375f,false,true,true,g242e0c0,1}};
inline constexpr FusionSourceGraph313Edge g242e1[]={{0,0.06630176f,0,0.93369824f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g242m1[]={{0.5f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Condition g242anyc0[]={{FusionSourceGraph313Param::Die,1,0.f}};
inline constexpr FusionSourceGraph313Edge g242any[]={{2,0.25f,0,0.75f,false,true,true,g242anyc0,1}};
inline constexpr FusionSourceGraph313State g242states[]={
{"idle","idle",4.f,1.f,true,1,false,g242e0,1,nullptr,0,-1},
{"shoot","shoot",0.8333333f,0.6f,false,1,false,g242e1,1,g242m1,1,-1},
{"die","die",1.f,1.f,false,1,false,nullptr,0,nullptr,0,-1},
};
inline constexpr uint8_t g242indices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer g242layers[]={{0,g242indices,3,g242any,1,false}};
inline constexpr FusionSourceGraph313 g242={242,g242states,3,g242layers,1};
inline constexpr SourceAttackPhase41 g242phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile g242profile={&g242,g242phases,false,"idle",1.f,false};
inline constexpr FusionSourceGraph313Condition g301e0c0[]={{FusionSourceGraph313Param::Shooting,1,0.f}};
inline constexpr FusionSourceGraph313Edge g301e0[]={{1,0.25f,0,0.875f,false,true,true,g301e0c0,1}};
inline constexpr FusionSourceGraph313Condition g301e1c0[]={{FusionSourceGraph313Param::Shooting,2,0.f}};
inline constexpr FusionSourceGraph313Edge g301e1[]={{0,0.25f,0,0.75f,false,true,true,g301e1c0,1},{2,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Condition g301e2c0[]={{FusionSourceGraph313Param::Shooting,2,0.f}};
inline constexpr FusionSourceGraph313Edge g301e2[]={{0,0.25f,0,0.86956525f,false,true,true,g301e2c0,1}};
inline constexpr FusionSourceGraph313Marker g301m2[]={{0.083333336f,FusionSourceGraph313Event::PlantAnimShoot41,0},{0.16666667f,FusionSourceGraph313Event::PlantAnimShoot41,0},{0.25f,FusionSourceGraph313Event::PlantAnimShoot41,0},{0.33333334f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State g301states[]={
{"idle",nullptr,0,1.4f,false,1,true,g301e0,1,nullptr,0,-1},
{"preshoot","preshoot",2.5f,1.f,false,1,false,g301e1,2,nullptr,0,-1},
{"shooting","shooting",0.33333334f,1.f,true,1,false,g301e2,1,g301m2,4,-1},
};
inline constexpr uint8_t g301indices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer g301layers[]={{0,g301indices,3,nullptr,0,true}};
inline constexpr FusionSourceGraph313 g301={301,g301states,3,g301layers,1};
inline constexpr SourceAttackPhase41 g301phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile g301profile={&g301,g301phases,true,"idle",1.4f,true};
inline constexpr FusionSourceGraph313Condition g306e0c0[]={{FusionSourceGraph313Param::Shooting,1,0.f}};
inline constexpr FusionSourceGraph313Edge g306e0[]={{1,0.15f,0,0.875f,false,true,true,g306e0c0,1}};
inline constexpr FusionSourceGraph313Edge g306e1[]={{2,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g306m1[]={{0.35f,FusionSourceGraph313Event::PlantEnableParticle41,0}};
inline constexpr FusionSourceGraph313Condition g306e2c0[]={{FusionSourceGraph313Param::Shooting,2,0.f}};
inline constexpr FusionSourceGraph313Edge g306e2[]={{3,0.25f,0,0.75f,false,true,true,g306e2c0,1}};
inline constexpr FusionSourceGraph313Marker g306m2[]={{0.1f,FusionSourceGraph313Event::PlantAttackZombie41,0},{0.28333333f,FusionSourceGraph313Event::PlantAttack2_41,0},{0.46666667f,FusionSourceGraph313Event::PlantAttack3_41,0}};
inline constexpr FusionSourceGraph313Edge g306e3[]={{0,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g306m3[]={{0.f,FusionSourceGraph313Event::PlantDisableParticle41,0}};
inline constexpr FusionSourceGraph313State g306states[]={
{"idle","idle",2.f,1.f,true,1,false,g306e0,1,nullptr,0,-1},
{"startshoot","startshoot",0.35f,1.f,false,1,false,g306e1,1,g306m1,1,-1},
{"shooting","shooting",0.56666666f,1.f,true,1,false,g306e2,1,g306m2,3,-1},
{"endshoot","endshoot",0.1f,1.f,false,1,false,g306e3,1,g306m3,1,-1},
};
inline constexpr uint8_t g306indices[]={0,1,2,3};
inline constexpr FusionSourceGraph313Layer g306layers[]={{0,g306indices,4,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g306={306,g306states,4,g306layers,1};
inline constexpr SourceAttackPhase41 g306phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2};
inline constexpr SourcePlantGraph41Profile g306profile={&g306,g306phases,false,"idle",1.f,true};
}
inline const SourcePlantGraph41Profile*FindSourceShooterGraphLeaf41Profile(uint16_t kind)
{using namespace SourceShooterGraphLeaf41;switch(kind){case 242:return &g242profile;case 301:return &g301profile;case 306:return &g306profile;default:return nullptr;}}
inline bool SourceShooterGraphLeaf41ClockKind(uint16_t kind){return kind==301;}
inline bool SourceShooterGraphLeafProjectileOrigin41(int from,uint16_t kind)
{return from==301&&kind==3||from==242&&kind==8||from==306&&kind==207;}
}
