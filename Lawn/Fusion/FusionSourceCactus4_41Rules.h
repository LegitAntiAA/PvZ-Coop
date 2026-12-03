#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionSourceCactus4_41State.h"
namespace LawnFusion {
bool ReadNativeSourceCactus4Graph41(const Plant*,FusionSourceGraph313Parameters&);
bool ConsumeNativeSourceCactus4Graph41(Plant*,FusionSourceGraph313TriggerMask);
namespace SourceCactus4_41 {
inline constexpr FusionSourceGraph313Condition g21e0c0[]={{FusionSourceGraph313Param::Shoot,1,0.f},{FusionSourceGraph313Param::PlantCactusRise41,2,0.f}};
inline constexpr FusionSourceGraph313Condition g21e0c1[]={{FusionSourceGraph313Param::PlantCactusRise41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g21e0[]={{1,0.25f,0,0.75f,false,true,true,g21e0c0,2},{2,0.25f,0,0.75f,false,true,true,g21e0c1,1}};
inline constexpr FusionSourceGraph313Edge g21e1[]={{0,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g21m1[]={{0.31666666f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Edge g21e2[]={{5,0.25f,0,0.625f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge g21e3[]={{0,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge g21e4[]={{5,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g21m4[]={{0.26666668f,FusionSourceGraph313Event::PlantAnimShoot2_41,0}};
inline constexpr FusionSourceGraph313Condition g21e5c0[]={{FusionSourceGraph313Param::PlantCactusRise41,2,0.f}};
inline constexpr FusionSourceGraph313Condition g21e5c1[]={{FusionSourceGraph313Param::Shoot2,1,0.f},{FusionSourceGraph313Param::PlantCactusRise41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g21e5[]={{3,0.25f,0,0.75f,false,true,true,g21e5c0,1},{4,0.25f,0,0.75f,false,true,true,g21e5c1,2}};
inline constexpr FusionSourceGraph313State g21states[]={
{"idle","idle",1.5f,1.f,true,1,false,g21e0,2,nullptr,0,-1},
{"shoot1","shoot1",0.5f,1.f,false,1,false,g21e1,1,g21m1,1,-1},
{"rise","rise",0.6666667f,1.f,false,1,false,g21e2,1,nullptr,0,-1},
{"lower","lower",0.68333334f,1.f,false,1,false,g21e3,1,nullptr,0,-1},
{"shoot2","shoot2",0.51666665f,1.f,false,1,false,g21e4,1,g21m4,1,-1},
{"idle2","idle2",2.0166667f,1.f,true,1,false,g21e5,2,nullptr,0,-1},
};
inline constexpr uint8_t g21indices[]={0,1,2,3,4,5};
inline constexpr FusionSourceGraph313Layer g21layers[]={{0,g21indices,6,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g21={21,g21states,6,g21layers,1};
inline constexpr SourceAttackPhase41 g21phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2,SourceAttackPhase41::ShooterGrowIdle,SourceAttackPhase41::ShooterGrowShoot};
inline constexpr SourcePlantGraph41Profile g21profile={&g21,g21phases,false,"idle",1.f,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourceCactus4Graph41,ConsumeNativeSourceCactus4Graph41};
inline constexpr FusionSourceGraph313Condition g933e0c0[]={{FusionSourceGraph313Param::Shoot,1,0.f},{FusionSourceGraph313Param::PlantCactusRise41,2,0.f}};
inline constexpr FusionSourceGraph313Condition g933e0c1[]={{FusionSourceGraph313Param::PlantCactusRise41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g933e0[]={{1,0.25f,0,0.75f,false,true,true,g933e0c0,2},{2,0.25f,0,0.75f,false,true,true,g933e0c1,1}};
inline constexpr FusionSourceGraph313Edge g933e1[]={{0,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g933m1[]={{0.31666666f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Edge g933e2[]={{5,0.25f,0,0.625f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge g933e3[]={{0,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge g933e4[]={{5,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g933m4[]={{0.26666668f,FusionSourceGraph313Event::PlantAnimShoot2_41,0}};
inline constexpr FusionSourceGraph313Condition g933e5c0[]={{FusionSourceGraph313Param::PlantCactusRise41,2,0.f}};
inline constexpr FusionSourceGraph313Condition g933e5c1[]={{FusionSourceGraph313Param::Shoot2,1,0.f},{FusionSourceGraph313Param::PlantCactusRise41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g933e5[]={{3,0.25f,0,0.75f,false,true,true,g933e5c0,1},{4,0.25f,0,0.75f,false,true,true,g933e5c1,2}};
inline constexpr FusionSourceGraph313Edge g933e6[]={{0,0.021311998f,0,0.98754597f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g933m6[]={{0.41666666f,FusionSourceGraph313Event::PlantStartShooting41,0},{1.5f,FusionSourceGraph313Event::PlantEndShooting41,0}};
inline constexpr FusionSourceGraph313Condition g933anyc0[]={{FusionSourceGraph313Param::PlantSuper41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g933any[]={{6,0.25f,0,0.75f,false,true,true,g933anyc0,1}};
inline constexpr FusionSourceGraph313State g933states[]={
{"idle","idle",1.5f,1.f,true,1,false,g933e0,2,nullptr,0,-1},
{"shoot1","shoot1",0.5f,1.f,false,1,false,g933e1,1,g933m1,1,-1},
{"rise","rise",0.6666667f,1.f,false,1,false,g933e2,1,nullptr,0,-1},
{"lower","lower",0.6666667f,1.f,false,1,false,g933e3,1,nullptr,0,-1},
{"shoot2","shoot2",0.5f,1.f,false,1,false,g933e4,1,g933m4,1,-1},
{"idle2","idle2",2.f,1.f,true,1,false,g933e5,2,nullptr,0,-1},
{"superskill","superskill",1.8333334f,0.6f,false,0,false,g933e6,1,g933m6,2,-1},
};
inline constexpr uint8_t g933indices[]={0,1,2,3,4,5,6};
inline constexpr FusionSourceGraph313Layer g933layers[]={{0,g933indices,7,g933any,1,false}};
inline constexpr FusionSourceGraph313 g933={933,g933states,7,g933layers,1};
inline constexpr SourceAttackPhase41 g933phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2,SourceAttackPhase41::ShooterGrowIdle,SourceAttackPhase41::ShooterGrowShoot,SourceAttackPhase41::ShooterGrowShoot2};
inline constexpr SourcePlantGraph41Profile g933profile={&g933,g933phases,false,"idle",1.f,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourceCactus4Graph41,ConsumeNativeSourceCactus4Graph41};
inline constexpr FusionSourceGraph313Condition g1079e0c0[]={{FusionSourceGraph313Param::Shoot,1,0.f},{FusionSourceGraph313Param::PlantCactusRise41,2,0.f}};
inline constexpr FusionSourceGraph313Condition g1079e0c1[]={{FusionSourceGraph313Param::PlantCactusRise41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1079e0[]={{1,0.25f,0,0.75f,false,true,true,g1079e0c0,2},{2,0.25f,0,0.75f,false,true,true,g1079e0c1,1}};
inline constexpr FusionSourceGraph313Edge g1079e1[]={{0,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1079m1[]={{0.31666666f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Edge g1079e2[]={{5,0.25f,0,0.625f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge g1079e3[]={{0,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge g1079e4[]={{5,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1079m4[]={{0.26666668f,FusionSourceGraph313Event::PlantAnimShoot2_41,0},{0.5f,FusionSourceGraph313Event::PlantAnimShoot2_41,0}};
inline constexpr FusionSourceGraph313Condition g1079e5c0[]={{FusionSourceGraph313Param::PlantCactusRise41,2,0.f}};
inline constexpr FusionSourceGraph313Condition g1079e5c1[]={{FusionSourceGraph313Param::Shoot2,1,0.f},{FusionSourceGraph313Param::PlantCactusRise41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1079e5[]={{3,0.25f,0,0.75f,false,true,true,g1079e5c0,1},{4,0.25f,0,0.75f,false,true,true,g1079e5c1,2}};
inline constexpr FusionSourceGraph313State g1079states[]={
{"idle","idle",1.5f,1.f,true,1,false,g1079e0,2,nullptr,0,-1},
{"shoot1","shoot1",0.5f,1.f,false,1,false,g1079e1,1,g1079m1,1,-1},
{"rise","rise",0.6666667f,1.f,false,1,false,g1079e2,1,nullptr,0,-1},
{"lower","lower",0.68333334f,1.f,false,1,false,g1079e3,1,nullptr,0,-1},
{"shoot2","shoot2",0.71666664f,0.9f,false,1,false,g1079e4,1,g1079m4,2,-1},
{"idle2","idle2",2.0166667f,1.f,true,1,false,g1079e5,2,nullptr,0,-1},
};
inline constexpr uint8_t g1079indices[]={0,1,2,3,4,5};
inline constexpr FusionSourceGraph313Layer g1079layers[]={{0,g1079indices,6,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g1079={1079,g1079states,6,g1079layers,1};
inline constexpr SourceAttackPhase41 g1079phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2,SourceAttackPhase41::ShooterGrowIdle,SourceAttackPhase41::ShooterGrowShoot};
inline constexpr SourcePlantGraph41Profile g1079profile={&g1079,g1079phases,false,"idle",1.f,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourceCactus4Graph41,ConsumeNativeSourceCactus4Graph41};
inline constexpr FusionSourceGraph313Condition g1103e0c0[]={{FusionSourceGraph313Param::Shoot,1,0.f},{FusionSourceGraph313Param::PlantCactusRise41,2,0.f}};
inline constexpr FusionSourceGraph313Condition g1103e0c1[]={{FusionSourceGraph313Param::PlantCactusRise41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1103e0[]={{1,0.25f,0,0.75f,false,true,true,g1103e0c0,2},{2,0.25f,0,0.75f,false,true,true,g1103e0c1,1}};
inline constexpr FusionSourceGraph313Edge g1103e1[]={{0,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1103m1[]={{0.31666666f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Edge g1103e2[]={{5,0.25f,0,0.625f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge g1103e3[]={{0,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge g1103e4[]={{5,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1103m4[]={{0.26666668f,FusionSourceGraph313Event::PlantAnimShoot2_41,0}};
inline constexpr FusionSourceGraph313Condition g1103e5c0[]={{FusionSourceGraph313Param::PlantCactusRise41,2,0.f}};
inline constexpr FusionSourceGraph313Condition g1103e5c1[]={{FusionSourceGraph313Param::Shoot2,1,0.f},{FusionSourceGraph313Param::PlantCactusRise41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1103e5[]={{3,0.25f,0,0.75f,false,true,true,g1103e5c0,1},{4,0.25f,0,0.75f,false,true,true,g1103e5c1,2}};
inline constexpr FusionSourceGraph313State g1103states[]={
{"idle","idle",1.5f,1.f,true,1,false,g1103e0,2,nullptr,0,-1},
{"shoot1","shoot1",0.5f,1.f,false,1,false,g1103e1,1,g1103m1,1,-1},
{"rise","rise",0.6666667f,1.f,false,1,false,g1103e2,1,nullptr,0,-1},
{"lower","lower",0.68333334f,1.f,false,1,false,g1103e3,1,nullptr,0,-1},
{"shoot2","shoot2",0.51666665f,1.f,false,1,false,g1103e4,1,g1103m4,1,-1},
{"idle2","idle2",2.0166667f,1.f,true,1,false,g1103e5,2,nullptr,0,-1},
};
inline constexpr uint8_t g1103indices[]={0,1,2,3,4,5};
inline constexpr FusionSourceGraph313Layer g1103layers[]={{0,g1103indices,6,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g1103={1103,g1103states,6,g1103layers,1};
inline constexpr SourceAttackPhase41 g1103phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2,SourceAttackPhase41::ShooterGrowIdle,SourceAttackPhase41::ShooterGrowShoot};
inline constexpr SourcePlantGraph41Profile g1103profile={&g1103,g1103phases,false,"idle",1.f,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourceCactus4Graph41,ConsumeNativeSourceCactus4Graph41};
inline constexpr FusionSourceGraph313Condition g1191e0c0[]={{FusionSourceGraph313Param::Shoot,1,0.f},{FusionSourceGraph313Param::PlantCactusRise41,2,0.f}};
inline constexpr FusionSourceGraph313Condition g1191e0c1[]={{FusionSourceGraph313Param::PlantCactusRise41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1191e0[]={{1,0.25f,0,0.75f,false,true,true,g1191e0c0,2},{2,0.25f,0,0.75f,false,true,true,g1191e0c1,1}};
inline constexpr FusionSourceGraph313Edge g1191e1[]={{0,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1191m1[]={{0.31666666f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Edge g1191e2[]={{5,0.25f,0,0.625f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge g1191e3[]={{0,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge g1191e4[]={{5,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1191m4[]={{0.26666668f,FusionSourceGraph313Event::PlantAnimShoot2_41,0}};
inline constexpr FusionSourceGraph313Condition g1191e5c0[]={{FusionSourceGraph313Param::PlantCactusRise41,2,0.f}};
inline constexpr FusionSourceGraph313Condition g1191e5c1[]={{FusionSourceGraph313Param::Shoot2,1,0.f},{FusionSourceGraph313Param::PlantCactusRise41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1191e5[]={{3,0.25f,0,0.75f,false,true,true,g1191e5c0,1},{4,0.25f,0,0.75f,false,true,true,g1191e5c1,2}};
inline constexpr FusionSourceGraph313Edge g1191e6[]={{0,0.25f,0,0.8636364f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1191m6[]={{0.41666666f,FusionSourceGraph313Event::PlantStartShooting41,0},{1.5f,FusionSourceGraph313Event::PlantEndShooting41,0}};
inline constexpr FusionSourceGraph313Condition g1191anyc0[]={{FusionSourceGraph313Param::PlantSuper41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1191any[]={{6,0.25f,0,0.75f,false,true,true,g1191anyc0,1}};
inline constexpr FusionSourceGraph313State g1191states[]={
{"idle","idle",1.5f,1.f,true,1,false,g1191e0,2,nullptr,0,-1},
{"shoot1","shoot1",0.5f,1.f,false,1,false,g1191e1,1,g1191m1,1,-1},
{"rise","rise",0.6666667f,1.f,false,1,false,g1191e2,1,nullptr,0,-1},
{"lower","lower",0.68333334f,1.f,false,1,false,g1191e3,1,nullptr,0,-1},
{"shoot2","shoot2",0.51666665f,1.f,false,1,false,g1191e4,1,g1191m4,1,-1},
{"idle2","idle2",2.0166667f,1.f,true,1,false,g1191e5,2,nullptr,0,-1},
{"superskill","superskill",1.8333334f,0.6f,false,1,false,g1191e6,1,g1191m6,2,-1},
};
inline constexpr uint8_t g1191indices[]={0,1,2,3,4,5,6};
inline constexpr FusionSourceGraph313Layer g1191layers[]={{0,g1191indices,7,g1191any,1,false}};
inline constexpr FusionSourceGraph313 g1191={1191,g1191states,7,g1191layers,1};
inline constexpr SourceAttackPhase41 g1191phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2,SourceAttackPhase41::ShooterGrowIdle,SourceAttackPhase41::ShooterGrowShoot,SourceAttackPhase41::ShooterGrowShoot2};
inline constexpr SourcePlantGraph41Profile g1191profile={&g1191,g1191phases,false,"idle",1.f,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourceCactus4Graph41,ConsumeNativeSourceCactus4Graph41};
}
inline const SourcePlantGraph41Profile*FindSourceCactus4_41Profile(uint16_t kind)
{using namespace SourceCactus4_41;switch(kind){case 21:return &g21profile;case 933:return &g933profile;case 1079:return &g1079profile;case 1103:return &g1103profile;case 1191:return &g1191profile;default:return nullptr;}}
inline bool SourceCactus4SearchStatus41(int status)
{switch(status){case 1:case 3:case 7:case 9:case 12:case 13:case 20:case 21:case 22:case 23:case 24:case 44:return false;default:return true;}}
inline bool SourceCactus4Attack41Valid(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events)
{
 const auto*p=FindSourceCactus4_41Profile(kind);return p&&s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==1.5f&&
  !s.selfSpeedPresent&&!s.selfSpeed&&!s.shootSpeedWritten&&!s.shootSpeed&&
  (!s.timeline.ready?!events:SourcePlantGraph41TimelineValid(*p,s.timeline,events,true));
}

}
