#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
struct SourceSpring940_41State {bool chargeQueued=false;float aimX=0,aimY=0;};
inline bool SourceSpring940Fresh41(const SourceSpring940_41State&s){return !s.chargeQueued&&!s.aimX&&!s.aimY;}
inline bool SourceSpring940FieldsValid41(const SourceSpring940_41State&s){return std::isfinite(s.aimX)&&std::isfinite(s.aimY)&&std::abs(s.aimX)<=8192&&std::abs(s.aimY)<=8192;}
bool ReadNativeSourceSpring940Parameters41(const Plant*,FusionSourceGraph313Parameters&);
bool ConsumeNativeSourceSpring940Parameters41(Plant*,FusionSourceGraph313TriggerMask);
namespace SourceSpring940Graph41 {
inline constexpr FusionSourceGraph313Condition charge[]={{FusionSourceGraph313Param::PlantSpringCharge41,1,0}},shoot[]={{FusionSourceGraph313Param::Shoot,1,0}},manual[]={{FusionSourceGraph313Param::Shoot2,1,0}};
inline constexpr FusionSourceGraph313Edge idle[]={{1,.25f,0,.75f,false,true,true,charge,1}},wait[]={{2,0,0,.99647886f,true,true,true,nullptr,0}},charged[]={{3,.036842227f,0,.9329323f,false,true,true,shoot,1},{4,.076563835f,0,.76182526f,false,true,true,manual,1}},fired[]={{0,0,0,.9860901f,true,true,true,nullptr,0}},manuallyFired[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker shot[]={{.41666666f,FusionSourceGraph313Event::PlantAnimShoot41,0}},manualShot[]={{.41666666f,FusionSourceGraph313Event::PlantAnimShootByMouse41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,idle,1,nullptr,0,-1},
 {"wait","wait",.5f,1,false,1,false,wait,1,nullptr,0,-1},
 {"idle2","idle2",1,3,true,1,false,charged,2,nullptr,0,-1},
 {"shoot","shoot",1,1,false,1,false,fired,1,shot,1,int16_t(FusionSourceGraph313Event::PlantDefaultStatus41)},
 {"shoot2","shoot2",1,1,false,1,false,manuallyFired,1,manualShot,1,int16_t(FusionSourceGraph313Event::PlantDefaultStatus41)}};
inline constexpr uint8_t indices[]={0,1,2,3,4};inline constexpr FusionSourceGraph313Layer layer={0,indices,5,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={940,states,5,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2,SourceAttackPhase41::ShooterGrowIdle};
inline const SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourceSpring940Parameters41,ConsumeNativeSourceSpring940Parameters41};
}
inline bool SourceSpring940AttackValid41(const SourcePlantAttack41State&s,uint32_t events){return s.policy==SourcePlantAttack41Policy::Shooter&&s.baseDamage==300&&s.interval==6&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceSpring940Graph41::profile,s.timeline,events,true):!events);}
}
