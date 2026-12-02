#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
bool ReadNativeSourceSeaCactus1076Graph41(const Plant*,FusionSourceGraph313Parameters&);
bool ConsumeNativeSourceSeaCactus1076Graph41(Plant*,FusionSourceGraph313TriggerMask);
namespace SourceShooterGrowth3_41 {
inline constexpr FusionSourceGraph313Edge g252e0[]={{1,0.f,0,0.8304291f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Condition g252e1c0[]={{FusionSourceGraph313Param::Shoot,1,0.f}};
inline constexpr FusionSourceGraph313Edge g252e1[]={{2,0.12959635f,0,0.9202485f,false,true,true,g252e1c0,1}};
inline constexpr FusionSourceGraph313Edge g252e2[]={{1,0.12197304f,0,0.928559f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g252m2[]={{1.f,FusionSourceGraph313Event::PlantAnimShoot41,0},{2.75f,FusionSourceGraph313Event::PlantAnimShoot2_41,0}};
inline constexpr FusionSourceGraph313State g252states[]={
{"enter","enter",12.433333f,4.f,false,1,false,g252e0,1,nullptr,0,-1},
{"idle","idle",3.25f,2.f,true,1,false,g252e1,1,nullptr,0,-1},
{"shoot","shoot",3.6666665f,3.f,false,1,false,g252e2,1,g252m2,2,-1},
};
inline constexpr uint8_t g252indices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer g252layers[]={{0,g252indices,3,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g252={252,g252states,3,g252layers,1};
inline constexpr SourceAttackPhase41 g252phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile g252profile={&g252,g252phases,false,"idle",1.f,false};
inline constexpr FusionSourceGraph313Edge g996e1[]={{0,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g996m1[]={{0.3f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Condition g996anyc0[]={{FusionSourceGraph313Param::Shoot,1,0.f}};
inline constexpr FusionSourceGraph313Edge g996any[]={{1,0.25f,0,0.75f,false,true,true,g996anyc0,1}};
inline constexpr FusionSourceGraph313State g996states[]={
{"idle","idle",2.f,1.f,true,1,false,nullptr,0,nullptr,0,-1},
{"shoot","shoot",0.5f,1.f,false,1,false,g996e1,1,g996m1,1,-1},
};
inline constexpr uint8_t g996indices[]={0,1};
inline constexpr FusionSourceGraph313Layer g996layers[]={{0,g996indices,2,g996any,1,false}};
inline constexpr FusionSourceGraph313 g996={996,g996states,2,g996layers,1};
inline constexpr SourceAttackPhase41 g996phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile g996profile={&g996,g996phases,false,"idle",1.f,false};
inline constexpr FusionSourceGraph313Condition g1076e0c0[]={{FusionSourceGraph313Param::Shoot,1,0.f}};
inline constexpr FusionSourceGraph313Condition g1076e0c1[]={{FusionSourceGraph313Param::Shoot2,1,0.f}};
inline constexpr FusionSourceGraph313Condition g1076e0c2[]={{FusionSourceGraph313Param::PlantGrow41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1076e0[]={{1,0.25f,0,0.875f,false,true,true,g1076e0c0,1},{2,0.25f,0,0.875f,false,true,true,g1076e0c1,1},{3,0.25f,0,0.875f,false,true,true,g1076e0c2,1}};
inline constexpr FusionSourceGraph313Edge g1076e1[]={{0,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1076m1[]={{0.3f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Edge g1076e2[]={{0,0.32107553f,0,0.67261195f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1076m2[]={{0.3f,FusionSourceGraph313Event::PlantAnimShoot2_41,0}};
inline constexpr FusionSourceGraph313Edge g1076e3[]={{4,0.25f,0,0.7457627f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Condition g1076e4c0[]={{FusionSourceGraph313Param::Shoot,1,0.f}};
inline constexpr FusionSourceGraph313Condition g1076e4c1[]={{FusionSourceGraph313Param::Shoot2,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1076e4[]={{5,0.25f,0,0.875f,false,true,true,g1076e4c0,1},{6,0.25f,0,0.875f,false,true,true,g1076e4c1,1}};
inline constexpr FusionSourceGraph313Edge g1076e5[]={{4,0.08680713f,0,0.95484865f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1076m5[]={{0.3f,FusionSourceGraph313Event::PlantAnimShoot41,0},{0.5f,FusionSourceGraph313Event::PlantAnimShoot41,0},{0.7f,FusionSourceGraph313Event::PlantAnimShoot41,0},{0.9f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Edge g1076e6[]={{4,0.1415832f,0,0.9462861f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1076m6[]={{0.3f,FusionSourceGraph313Event::PlantAnimShoot2_41,0},{0.5f,FusionSourceGraph313Event::PlantAnimShoot2_41,0},{0.7f,FusionSourceGraph313Event::PlantAnimShoot2_41,0},{0.9f,FusionSourceGraph313Event::PlantAnimShoot2_41,0}};
inline constexpr FusionSourceGraph313State g1076states[]={
{"idle","idle",2.f,1.f,true,1,false,g1076e0,3,nullptr,0,-1},
{"shoot","shoot",0.5f,1.f,false,1,false,g1076e1,1,g1076m1,1,-1},
{"shoot2","shoot2",0.5f,1.f,false,1,false,g1076e2,1,g1076m2,1,-1},
{"grow","grow",1.f,1.f,false,0,false,g1076e3,1,nullptr,0,-1},
{"idle2","idle2",2.f,1.f,true,0,false,g1076e4,2,nullptr,0,-1},
{"shoot_grown","shoot_grown",1.1f,1.f,false,0,false,g1076e5,1,g1076m5,4,-1},
{"shoot2_grown","shoot2_grown",1.1f,1.f,false,0,false,g1076e6,1,g1076m6,4,-1},
};
inline constexpr uint8_t g1076indices[]={0,1,2,3,4,5,6};
inline constexpr FusionSourceGraph313Layer g1076layers[]={{0,g1076indices,7,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g1076={1076,g1076states,7,g1076layers,1};
inline constexpr SourceAttackPhase41 g1076phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2,SourceAttackPhase41::ShooterGrowIdle,SourceAttackPhase41::ShooterGrowShoot,SourceAttackPhase41::ShooterGrowShoot2};
inline constexpr SourcePlantGraph41Profile g1076profile={&g1076,g1076phases,false,"idle",1.f,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourceSeaCactus1076Graph41,ConsumeNativeSourceSeaCactus1076Graph41};
}
inline const SourcePlantGraph41Profile*FindSourceShooterGrowth3_41Profile(uint16_t kind)
{using namespace SourceShooterGrowth3_41;switch(kind){case 252:return &g252profile;case 996:return &g996profile;case 1076:return &g1076profile;default:return nullptr;}}
inline bool SourceShooterGrowth3_41Kind(uint16_t kind){return kind==252||kind==996||kind==1076;}
inline bool SourceShooterGrowth3ProjectileOrigin41(int from,uint16_t kind)
{return from==1175&&kind==9||from==252&&kind==20||from==996&&kind==180||from==1076&&(kind==9||kind==37);}
// Each source growth adds .002 to the prefab localScale .25, in float order.
inline float SourceFireSea996RootScale41(int count){float value=.25f;for(int i=0;i<count&&i<100;++i)value+=.002f;return value;}
inline bool SourceShooterGrowth3SearchStatus41(uint16_t kind,int status,bool controlled)
{if(controlled)return false;switch(status){case 1:case 3:case 7:case 9:case 12:case 20:case 21:case 22:case 23:case 24:case 44:return false;case 13:return kind==252;default:return true;}}
// TypeMgr.IsAirZombie -> TypeConfiguration.GetZombies(6), exact current data assets.
inline bool SourceShooterAirCategory41(uint16_t kind)
{constexpr uint16_t ids[]={25,26,29,53,119,205,206,236,245,250,327,328,329};for(auto id:ids)if(id==kind)return true;return false;}
inline bool SourceShooterPumpkinCategory41(uint16_t kind)
{constexpr uint16_t ids[]={24,911,922,935,967,1087,1088,1089,1091,1092,1097,1098,1099,1110,1164,1169,1190,1200,1202,1205,1288,1289,1299,1318,1323,1324,1327,1334,1349,1350,1352,1371,1407,1413,1435,1436,1444,1464,3502};for(auto id:ids)if(id==kind)return true;return false;}
}
