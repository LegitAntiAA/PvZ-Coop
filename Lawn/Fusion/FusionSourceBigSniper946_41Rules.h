#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
// Host representation of actual List<LineRenderer> references read by
// RestShoots. KillLine clears this list synchronously before cosmetic fading.
struct SourceBigSniper946LineList41 {
 uint32_t token=0,epoch=0;uint64_t lifetimeSerial=0;uint16_t netId=0;
 uint8_t count=0;float startX=0,startY=0;
};
// Actual982 GetDamageAmplification. The real Lantern packet owns this
// receiver and must join before946 admission.
bool GetNativeSourceGoldPlantern982Amplification41(const Plant*,float&);
bool ReadNativeSourcePuff1290Graph41(const Plant*,FusionSourceGraph313Parameters&);
bool ReadNativeSourceSniperSideInput41(const Plant*,FusionSourceGraph313Parameters&);
bool ReadNativeSourceSniperSideState41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceSniperSideState41(Plant*,const SourceAttackTimeline41&,uint32_t);
namespace SourceSniperLeaves41 {
inline constexpr FusionSourceGraph313Edge g946e0[]={{1,0.25f,0,0.90625f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313State g946states[]={
{"Kaiji","Kaiji",2.6666667f,1.f,false,1,false,g946e0,1,nullptr,0,-1},
{"idle2","idle",2.f,1.f,true,1,false,nullptr,0,nullptr,0,-1},
};
inline constexpr uint8_t g946indices[]={0,1};
inline constexpr FusionSourceGraph313Layer g946layers[]={{0,g946indices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g946={946,g946states,2,g946layers,1};
inline constexpr SourceAttackPhase41 g946phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile g946profile={&g946,g946phases,false,"idle",1.f,false};
inline constexpr FusionSourceGraph313Condition g946se0c0[]={{FusionSourceGraph313Param::Shoot,1,0.f}};
inline constexpr FusionSourceGraph313Condition g946se0c1[]={{FusionSourceGraph313Param::Shoot2,1,0.f}};
inline constexpr FusionSourceGraph313Edge g946se0[]={{1,0.f,0,0.75f,false,true,true,g946se0c0,1},{3,0.f,0,0.75f,false,true,true,g946se0c1,1}};
inline constexpr FusionSourceGraph313Condition g946se1c1[]={{FusionSourceGraph313Param::Shoot2,1,0.f}};
inline constexpr FusionSourceGraph313Edge g946se1[]={{0,0.f,0,1.f,true,true,true,nullptr,0},{3,0.25f,0,0.75f,true,true,true,g946se1c1,1}};
inline constexpr FusionSourceGraph313Marker g946sm1[]={{0.46666667f,FusionSourceGraph313Event::PlantAnimShoot41,0},{0.56666666f,FusionSourceGraph313Event::PlantRestShoots946_41,0},{0.6666667f,FusionSourceGraph313Event::PlantRestShoots946_41,0},{0.76666665f,FusionSourceGraph313Event::PlantRestShoots946_41,0},{0.8666667f,FusionSourceGraph313Event::PlantRestShoots946_41,0},{0.8666667f,FusionSourceGraph313Event::PlantFadeLine946_41,0}};
inline constexpr FusionSourceGraph313Marker g946sm2[]={{0.05f,FusionSourceGraph313Event::PlantRestShoots946_41,0},{0.15f,FusionSourceGraph313Event::PlantRestShoots946_41,0},{0.25f,FusionSourceGraph313Event::PlantRestShoots946_41,0}};
inline constexpr FusionSourceGraph313Edge g946se3[]={{2,0.f,0,1.f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g946sm3[]={{0.41666666f,FusionSourceGraph313Event::PlantAnimShoot2Start946_41,0},{4.4166665f,FusionSourceGraph313Event::PlantAnimShoot2ing946_41,0}};
inline constexpr FusionSourceGraph313State g946sstates[]={
{"New State",nullptr,0,1.f,false,0,true,g946se0,2,nullptr,0,-1},
{"shoot","shoot",1.f,1.f,false,1,false,g946se1,2,g946sm1,6,-1},
{"shooting","shooting",0.3f,1.f,true,1,false,nullptr,0,g946sm2,3,-1},
{"shoot2","shoot2",4.4166665f,1.f,false,1,false,g946se3,1,g946sm3,2,-1},
};
inline constexpr uint8_t g946sindices[]={0,1,2,3};
inline constexpr FusionSourceGraph313Layer g946slayers[]={{0,g946sindices,4,nullptr,0,true}};
inline constexpr FusionSourceGraph313 g946s={946,g946sstates,4,g946slayers,1};
inline constexpr SourceAttackPhase41 g946sphases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2};
inline constexpr SourcePlantGraph41Profile g946sprofile={&g946s,g946sphases,true,"idle",1.f,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourceSniperSideInput41,nullptr,ReadNativeSourceSniperSideState41,WriteNativeSourceSniperSideState41};
}
}
