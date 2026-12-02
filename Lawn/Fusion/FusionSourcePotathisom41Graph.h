#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
bool ReadNativeSourceMine1364Flash41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceMine1364Flash41(Plant*,const SourceAttackTimeline41&,uint32_t);
namespace SourceMine1364Graph41 {
inline constexpr FusionSourceGraph313Edge maine1[]={{0,0.0f,0.0f,1.0f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Condition maine2c0[]={{FusionSourceGraph313Param::PlantRise41,1,0.0f}};
inline constexpr FusionSourceGraph313Edge maine2[]={{1,0.0f,0.0f,0.0f,false,true,true,maine2c0,1}};
inline constexpr FusionSourceGraph313State mainStates[]={{"idle","idle",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},
{"rise","rise",0.33333334f,1.0f,false,1,false,maine1,1,nullptr,0,-1},
{"unrised","unrised",0.083333336f,1.0f,true,1,false,maine2,1,nullptr,0,-1}};
inline constexpr uint8_t mainIndices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer mainLayers[]={{0,mainIndices,3,nullptr,0,false}};
inline constexpr FusionSourceGraph313 mainGraph={1364,mainStates,3,mainLayers,1};
inline constexpr SourceAttackPhase41 mainPhases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile mainProfile=[] {SourcePlantGraph41Profile p{&mainGraph,mainPhases,false,"idle",1};p.primaryParameter=FusionSourceGraph313Param::PlantRise41;return p;}();
inline constexpr FusionSourceGraph313State flashStates[]={{"New State",nullptr,0.0f,1.0f,false,0,true,nullptr,0,nullptr,0,-1},
{"flash","flash",0.18333334f,1.0f,false,1,false,nullptr,0,nullptr,0,-1}};
inline constexpr uint8_t flashIndices[]={0,1};
inline constexpr FusionSourceGraph313Layer flashLayers[]={{0,flashIndices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 flashGraph={1364,flashStates,2,flashLayers,1};
inline constexpr SourceAttackPhase41 flashPhases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile flashProfile={&flashGraph,flashPhases,true,"idle",1,false,FusionSourceGraph313Param::Shoot2,nullptr,nullptr,ReadNativeSourceMine1364Flash41,WriteNativeSourceMine1364Flash41};
}
}
