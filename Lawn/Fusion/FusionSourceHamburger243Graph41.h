#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionSourceHamburger243_41Rules.h"
namespace LawnFusion {
bool ReadNativeSourceHamburger243Graph41(const Plant*,FusionSourceGraph313Parameters&);
inline constexpr FusionSourceGraph313Condition hamburger243c0[]={{FusionSourceGraph313Param::PlantStage24341,3,0.0f}};
inline constexpr FusionSourceGraph313Condition hamburger243c1[]={{FusionSourceGraph313Param::Shoot,1,0.0f}};
inline constexpr FusionSourceGraph313Condition hamburger243c2[]={{FusionSourceGraph313Param::PlantStage24341,3,2.0f}};
inline constexpr FusionSourceGraph313Condition hamburger243c3[]={{FusionSourceGraph313Param::Shoot,1,0.0f}};
inline constexpr FusionSourceGraph313Condition hamburger243c4[]={{FusionSourceGraph313Param::PlantStage24341,3,1.0f}};
inline constexpr FusionSourceGraph313Condition hamburger243c5[]={{FusionSourceGraph313Param::Shoot,1,0.0f}};
inline constexpr FusionSourceGraph313Condition hamburger243c6[]={{FusionSourceGraph313Param::Shoot,1,0.0f}};
inline constexpr FusionSourceGraph313Condition hamburger243c8[]={{FusionSourceGraph313Param::PlantStage24341,7,1.0f}};
inline constexpr FusionSourceGraph313Condition hamburger243c9[]={{FusionSourceGraph313Param::PlantStage24341,6,1.0f}};
inline constexpr FusionSourceGraph313Condition hamburger243c10[]={{FusionSourceGraph313Param::PlantStage24341,7,3.0f}};
inline constexpr FusionSourceGraph313Condition hamburger243c11[]={{FusionSourceGraph313Param::PlantStage24341,6,3.0f}};
inline constexpr FusionSourceGraph313Condition hamburger243c12[]={{FusionSourceGraph313Param::PlantStage24341,7,2.0f}};
inline constexpr FusionSourceGraph313Condition hamburger243c13[]={{FusionSourceGraph313Param::PlantStage24341,6,2.0f}};
inline constexpr FusionSourceGraph313Edge hamburger243e0[]={
 {2,0.25f,0.f,0.875f,false,true,true,hamburger243c0,1},
 {5,0.25f,0.f,0.875f,true,true,true,hamburger243c1,1},
};
inline constexpr FusionSourceGraph313Edge hamburger243e1[]={
 {3,0.25f,0.f,0.875f,false,true,true,hamburger243c2,1},
 {6,0.25f,0.f,0.875f,true,true,true,hamburger243c3,1},
};
inline constexpr FusionSourceGraph313Edge hamburger243e2[]={
 {1,0.25f,0.f,0.875f,false,true,true,hamburger243c4,1},
 {7,0.25f,0.f,0.875f,true,true,true,hamburger243c5,1},
};
inline constexpr FusionSourceGraph313Edge hamburger243e3[]={
 {4,0.25f,0.f,0.875f,false,true,true,hamburger243c6,1},
};
inline constexpr FusionSourceGraph313Edge hamburger243e4[]={
 {3,0.25f,0.f,0.75f,true,true,true,nullptr,0},
};
inline constexpr FusionSourceGraph313Marker hamburger243m4[]={
 {0.45f,FusionSourceGraph313Event::PlantAnimShoot41,0},
 {0.5f,FusionSourceGraph313Event::PlantAnimShoot41,0},
 {0.55f,FusionSourceGraph313Event::PlantAnimShoot2_41,0},
 {0.6f,FusionSourceGraph313Event::PlantAnimShoot2_41,0},
 {0.65f,FusionSourceGraph313Event::PlantAnimShoot3_41,0},
 {0.7f,FusionSourceGraph313Event::PlantAnimShoot3_41,0},
 {0.75f,FusionSourceGraph313Event::PlantAnimShoot4_41,0},
 {0.8f,FusionSourceGraph313Event::PlantAnimShoot4_41,0},
};
inline constexpr FusionSourceGraph313Edge hamburger243e5[]={
 {0,0.25f,0.f,0.75f,true,true,true,hamburger243c8,1},
 {2,0.25f,0.f,0.75f,false,true,true,hamburger243c9,1},
};
inline constexpr FusionSourceGraph313Marker hamburger243m5[]={
 {0.45f,FusionSourceGraph313Event::PlantAnimShoot41,0},
 {0.5f,FusionSourceGraph313Event::PlantAnimShoot41,0},
 {0.55f,FusionSourceGraph313Event::PlantAnimShoot2_41,0},
 {0.6f,FusionSourceGraph313Event::PlantAnimShoot2_41,0},
 {0.65f,FusionSourceGraph313Event::PlantAnimShoot3_41,0},
 {0.7f,FusionSourceGraph313Event::PlantAnimShoot3_41,0},
 {0.75f,FusionSourceGraph313Event::PlantAnimShoot4_41,0},
 {0.8f,FusionSourceGraph313Event::PlantAnimShoot4_41,0},
};
inline constexpr FusionSourceGraph313Edge hamburger243e6[]={
 {1,0.25f,0.f,0.75f,true,true,true,hamburger243c10,1},
 {3,0.25f,0.f,0.75f,false,true,true,hamburger243c11,1},
};
inline constexpr FusionSourceGraph313Marker hamburger243m6[]={
 {0.45f,FusionSourceGraph313Event::PlantAnimShoot41,0},
 {0.5f,FusionSourceGraph313Event::PlantAnimShoot41,0},
 {0.55f,FusionSourceGraph313Event::PlantAnimShoot2_41,0},
 {0.6f,FusionSourceGraph313Event::PlantAnimShoot2_41,0},
 {0.65f,FusionSourceGraph313Event::PlantAnimShoot3_41,0},
 {0.7f,FusionSourceGraph313Event::PlantAnimShoot3_41,0},
 {0.75f,FusionSourceGraph313Event::PlantAnimShoot4_41,0},
 {0.8f,FusionSourceGraph313Event::PlantAnimShoot4_41,0},
};
inline constexpr FusionSourceGraph313Edge hamburger243e7[]={
 {2,0.25f,0.f,0.75f,true,true,true,hamburger243c12,1},
 {1,0.25f,0.f,0.75f,false,true,true,hamburger243c13,1},
};
inline constexpr FusionSourceGraph313Marker hamburger243m7[]={
 {0.45f,FusionSourceGraph313Event::PlantAnimShoot41,0},
 {0.5f,FusionSourceGraph313Event::PlantAnimShoot41,0},
 {0.55f,FusionSourceGraph313Event::PlantAnimShoot2_41,0},
 {0.6f,FusionSourceGraph313Event::PlantAnimShoot2_41,0},
 {0.65f,FusionSourceGraph313Event::PlantAnimShoot3_41,0},
 {0.7f,FusionSourceGraph313Event::PlantAnimShoot3_41,0},
 {0.75f,FusionSourceGraph313Event::PlantAnimShoot4_41,0},
 {0.8f,FusionSourceGraph313Event::PlantAnimShoot4_41,0},
};
inline constexpr FusionSourceGraph313State hamburger243states[]={
 {"idle4","idle4",2.0f,1.f,true,1,false,hamburger243e0,2,nullptr,0,-1},
 {"idle2","idle2",2.0f,1.f,true,1,false,hamburger243e1,2,nullptr,0,-1},
 {"idle3","idle3",2.0f,1.f,true,1,false,hamburger243e2,2,nullptr,0,-1},
 {"idle","idle",2.0f,1.f,true,1,false,hamburger243e3,1,nullptr,0,-1},
 {"shoot","shoot",1.0f,1.f,false,1,false,hamburger243e4,1,hamburger243m4,8,-1},
 {"shoot4","shoot4",1.0f,1.f,false,1,false,hamburger243e5,2,hamburger243m5,8,-1},
 {"shoot2","shoot2",1.0f,1.f,false,1,false,hamburger243e6,2,hamburger243m6,8,-1},
 {"shoot3","shoot3",1.0f,1.f,false,1,false,hamburger243e7,2,hamburger243m7,8,-1},
};
inline constexpr uint8_t hamburger243indices[]={0,1,2,3,4,5,6,7};
inline constexpr FusionSourceGraph313Layer hamburger243layers[]={{0,hamburger243indices,8,nullptr,0,false}};
inline constexpr FusionSourceGraph313 hamburger243graph={243,hamburger243states,8,hamburger243layers,1};
inline constexpr SourceAttackPhase41 hamburger243phases[]={SourceAttackPhase41::HamburgerIdle4_41,SourceAttackPhase41::HamburgerIdle2_41,SourceAttackPhase41::HamburgerIdle3_41,SourceAttackPhase41::HamburgerIdle41,SourceAttackPhase41::HamburgerShoot41,SourceAttackPhase41::HamburgerShoot4_41,SourceAttackPhase41::HamburgerShoot2_41,SourceAttackPhase41::HamburgerShoot3_41};
inline constexpr SourcePlantGraph41Profile hamburger243profile={&hamburger243graph,hamburger243phases,false,"idle4",1.f,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourceHamburger243Graph41};
inline bool SourceHamburger243AttackValid41(const SourcePlantAttack41State&s,uint32_t events,int32_t stage)
{return s.policy==SourcePlantAttack41Policy::Shooter&&SourceHamburger243Stage41(stage)&&s.interval==SourceHamburger243Interval41(stage)&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(hamburger243profile,s.timeline,events,false):events==0);}
}
