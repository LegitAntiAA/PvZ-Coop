#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
bool ReadNativeSourcePeaMine1007SideInput41(const Plant*,FusionSourceGraph313Parameters&);
bool ConsumeNativeSourcePeaMine1007Inputs41(Plant*,FusionSourceGraph313TriggerMask);
bool ReadNativeSourcePeaMine1007SideState41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourcePeaMine1007SideState41(Plant*,const SourceAttackTimeline41&,uint32_t);
namespace SourcePeaMine1007Graph41 {
inline constexpr FusionSourceGraph313Condition maine0c0[]={{FusionSourceGraph313Param::PlantRise41,1,0.0f}};
inline constexpr FusionSourceGraph313Edge maine0[]={{1,0.25f,0,0.75f,false,true,true,maine0c0,1}};
inline constexpr FusionSourceGraph313Edge maine1[]={{2,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker mainm1[]={{0.0f,FusionSourceGraph313Event::PlantStartRise41,0},{0.8333333f,FusionSourceGraph313Event::PlantRiseOver41,0}};
inline constexpr FusionSourceGraph313Condition maine2c0[]={{FusionSourceGraph313Param::PlantMashed41,1,0.0f}};
inline constexpr FusionSourceGraph313Edge maine2[]={{3,0.0f,0,0.75f,false,true,true,maine2c0,1}};
inline constexpr FusionSourceGraph313Marker mainm3[]={{0.0f,FusionSourceGraph313Event::PlantAnimMeshed41,0}};
inline constexpr FusionSourceGraph313State mainStates[]={{"idle","idle",0.083333336f,1.0f,false,0,false,maine0,1,nullptr,0,-1},
{"rise","rise",0.8333333f,1.0f,false,0,false,maine1,1,mainm1,2,-1},
{"armed","armed",2.0f,1.0f,true,1,false,maine2,1,nullptr,0,-1},
{"mashed","mashed",1.0f,1.0f,false,0,false,nullptr,0,mainm3,1,-1}};
inline constexpr uint8_t mainIndices[]={0,1,2,3};
inline constexpr FusionSourceGraph313Layer mainLayers[]={{0,mainIndices,4,nullptr,0,false}};
inline constexpr FusionSourceGraph313 mainGraph={1007,mainStates,4,mainLayers,1};
inline constexpr SourceAttackPhase41 mainPhases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2};
inline constexpr SourcePlantGraph41Profile mainProfile=[] {SourcePlantGraph41Profile p{&mainGraph,mainPhases,false,"idle",1.f,false,FusionSourceGraph313Param::Shoot,nullptr,ConsumeNativeSourcePeaMine1007Inputs41};p.primaryParameter=FusionSourceGraph313Param::PlantRise41;return p;}();
inline constexpr FusionSourceGraph313Marker sidem1[]={{0.6666667f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Condition sideanyc0[]={{FusionSourceGraph313Param::Shoot,1,0.0f}};
inline constexpr FusionSourceGraph313Edge sideany[]={{1,0.25f,0,0.75f,false,true,true,sideanyc0,1}};
inline constexpr FusionSourceGraph313State sideStates[]={{"New State",nullptr,0.0f,1.0f,false,0,true,nullptr,0,nullptr,0,-1},
{"shoot","shoot",1.0f,2.0f,false,0,false,nullptr,0,sidem1,1,-1}};
inline constexpr uint8_t sideIndices[]={0,1};
inline constexpr FusionSourceGraph313Layer sideLayers[]={{0,sideIndices,2,sideany,1,true}};
inline constexpr FusionSourceGraph313 sideGraph={1007,sideStates,2,sideLayers,1};
inline constexpr SourceAttackPhase41 sidePhases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile sideProfile={&sideGraph,sidePhases,true,"idle",1.f,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourcePeaMine1007SideInput41,ConsumeNativeSourcePeaMine1007Inputs41,ReadNativeSourcePeaMine1007SideState41,WriteNativeSourcePeaMine1007SideState41};
}
}
