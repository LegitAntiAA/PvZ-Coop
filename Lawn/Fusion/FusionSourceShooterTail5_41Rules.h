#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionSourceShield43_1470_41Rules.h"
namespace LawnFusion {
namespace SourceShooterTail5_41 {
inline constexpr FusionSourceGraph313Condition g43shoot[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge g43e0[]={{2,.25f,0,.875f,false,true,true,g43shoot,1}};
inline constexpr FusionSourceGraph313Edge g43e1[]={{0,.18090653f,0,.875f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge g43e2[]={{0,.09004289f,0,.8799427f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g43m1[]={{.25f,FusionSourceGraph313Event::PlantAnimShield41,0}};
inline constexpr FusionSourceGraph313Marker g43m2[]={{.25f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State g43states[]={
 {"idle","idle",2,1,true,1,false,g43e0,1,nullptr,0,-1},
 {"shield","shield",.75f,1,false,1,false,g43e1,1,g43m1,1,-1},
 {"shoot","shoot",.75f,1,false,1,false,g43e2,1,g43m2,1,-1}
};
inline constexpr uint8_t g43indices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer g43layers[]={{0,g43indices,3,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g43={43,g43states,3,g43layers,1};
inline constexpr SourceAttackPhase41 g43phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile g43profile={&g43,g43phases};
inline constexpr FusionSourceGraph313Condition g1420shoot[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge g1420e0[]={{1,.25f,0,.75f,false,true,true,g1420shoot,1}};
inline constexpr FusionSourceGraph313Edge g1420e1[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1420m1[]={{.5f,FusionSourceGraph313Event::PlantAnimStartBlow41,0},{1,FusionSourceGraph313Event::PlantAnimEndBlow41,0}};
inline constexpr FusionSourceGraph313State g1420states[]={
 {"idle","idle",2.1333334f,.7f,true,1,false,g1420e0,1,nullptr,0,-1},
 {"blow","blow",1.2f,1,false,1,false,g1420e1,1,g1420m1,2,-1}
};
inline constexpr uint8_t g1420indices[]={0,1};
inline constexpr FusionSourceGraph313Layer g1420layers[]={{0,g1420indices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g1420={1420,g1420states,2,g1420layers,1};
inline constexpr SourceAttackPhase41 g1420phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile g1420profile={&g1420,g1420phases};
}
inline bool SourceShooterTail5Kind41(uint16_t kind){return SourceShield43Family41(kind)||kind==1420;}
inline const SourcePlantGraph41Profile*FindSourceShooterTail5Profile41(uint16_t kind)
{using namespace SourceShooterTail5_41;return SourceShield43Family41(kind)?&g43profile:kind==1420?&g1420profile:nullptr;}
inline bool SourceShooterTail5AttackValid41(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events)
{
 const auto*p=FindSourceShooterTail5Profile41(kind);return p&&s.policy==SourcePlantAttack41Policy::Shooter&&
 s.interval==(SourceShield43Family41(kind)?1.5f:3.f)&&!s.selfSpeedPresent&&!s.selfSpeed&&!s.shootSpeedWritten&&!s.shootSpeed&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(*p,s.timeline,events,false):!events);
}
inline int SourceShield43IncomingDamage41(int raw){return int((float(raw)*5.f)*.01f);}
// Exact source TypeConfiguration categories0/15/13/14. Native carrier names
// never decide heavy-body resistance in HurricaneBlover.BlowUpdate539430.
inline bool SourceHurricane1420Heavy41(uint16_t kind)
{
 constexpr uint16_t ids[]={14,16,18,26,31,35,36,38,39,43,44,46,53,76,88,112,121,122,123,124,200,201,205,206,212,216,218,219,220,221,222,223,224,228,229,230,231,233,234,235,236,237,240,241,243,244,245,249,254,259,260,261,310,311,312,313,314,321,322,323,327,328,329,333,334,335,336,337,338,339};
 for(auto id:ids)if(id==kind)return true;return false;
}
}
