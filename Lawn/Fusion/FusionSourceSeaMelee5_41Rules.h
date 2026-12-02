#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionSourceSea960_41Rules.h"
#include "FusionSourceSwordShield1467_41Rules.h"
namespace LawnFusion {
bool ReadNativeSea960Shoot2State41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSea960Shoot2State41(Plant*,const SourceAttackTimeline41&,uint32_t);
bool ReadNativeSea960KnockState41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSea960KnockState41(Plant*,const SourceAttackTimeline41&,uint32_t);
bool ReadNativeSea960Shoot2Input41(const Plant*,FusionSourceGraph313Parameters&);
bool ReadNativeSea960KnockInput41(const Plant*,FusionSourceGraph313Parameters&);
bool ConsumeNativeSea960KnockInput41(Plant*,FusionSourceGraph313TriggerMask);
namespace SourceSeaMelee5_41 {
inline constexpr FusionSourceGraph313Condition g42e0c0[]={{FusionSourceGraph313Param::Shoot,1,0.f}};
inline constexpr FusionSourceGraph313Condition g42e0c1[]={{FusionSourceGraph313Param::Shoot2,1,0.f}};
inline constexpr FusionSourceGraph313Edge g42e0[]={{1,0.1f,0,0.875f,false,true,true,g42e0c0,1},{2,0.1f,0,0.875f,false,true,true,g42e0c1,1}};
inline constexpr FusionSourceGraph313Edge g42e1[]={{0,0.f,0,1.f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g42m1[]={{0.65f,FusionSourceGraph313Event::PlantShoot1_41,0}};
inline constexpr FusionSourceGraph313Edge g42e2[]={{0,0.f,0,1.f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g42m2[]={{0.9f,FusionSourceGraph313Event::PlantShoot2_41,0}};
inline constexpr FusionSourceGraph313State g42states[]={
{"idle","idle",2.f,1.f,true,1,false,g42e0,2,nullptr,0,-1},
{"attack","attack",1.1666666f,1.f,false,1,false,g42e1,1,g42m1,1,-1},
{"attack2","attack2",1.6666666f,1.f,false,1,false,g42e2,1,g42m2,1,-1},
};
inline constexpr uint8_t g42indices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer g42layers[]={{0,g42indices,3,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g42={42,g42states,3,g42layers,1};
inline constexpr SourceAttackPhase41 g42phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile g42profile={&g42,g42phases,false,"idle",1.f,false};
inline constexpr FusionSourceGraph313Condition g235e0c0[]={{FusionSourceGraph313Param::Shoot,1,0.f}};
inline constexpr FusionSourceGraph313Edge g235e0[]={{1,0.25f,0,0.75f,false,true,true,g235e0c0,1}};
inline constexpr FusionSourceGraph313Edge g235e1[]={{0,0.019665837f,0,0.9821219f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g235m1[]={{0.53333336f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Edge g235e2[]={{0,0.032904863f,0,0.9700864f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g235m2[]={{0.53333336f,FusionSourceGraph313Event::PlantAnimSuperShoot41,0}};
inline constexpr FusionSourceGraph313Condition g235anyc0[]={{FusionSourceGraph313Param::PlantSuper41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g235any[]={{2,0.25f,0,0.75f,false,true,true,g235anyc0,1}};
inline constexpr FusionSourceGraph313State g235states[]={
{"idle","idle",1.f,1.f,true,1,false,g235e0,1,nullptr,0,-1},
{"shoot","shoot",1.1f,1.f,false,1,false,g235e1,1,g235m1,1,-1},
{"supershoot","supershoot",1.1f,1.f,false,1,false,g235e2,1,g235m2,1,-1},
};
inline constexpr uint8_t g235indices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer g235layers[]={{0,g235indices,3,g235any,1,false}};
inline constexpr FusionSourceGraph313 g235={235,g235states,3,g235layers,1};
inline constexpr SourceAttackPhase41 g235phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile g235profile={&g235,g235phases,false,"idle",1.f,false,FusionSourceGraph313Param::PlantSuper41};

inline constexpr FusionSourceGraph313Condition g960e0c0[]={{FusionSourceGraph313Param::Shoot,1,0.f}};
inline constexpr FusionSourceGraph313Edge g960e0[]={{1,0.f,0,0.875f,false,true,true,g960e0c0,1}};
inline constexpr FusionSourceGraph313Edge g960e1[]={{0,0.f,0,1.f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g960m1[]={{0.25f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State g960states[]={
{"idle","idle",2.f,1.f,true,1,false,g960e0,1,nullptr,0,-1},
{"shoot","shoot",0.41666666f,1.f,false,1,false,g960e1,1,g960m1,1,-1},
};
inline constexpr uint8_t g960indices[]={0,1};
inline constexpr FusionSourceGraph313Layer g960layers[]={{0,g960indices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g960={960,g960states,2,g960layers,1};
inline constexpr SourceAttackPhase41 g960phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile g960profile={&g960,g960phases,false,"idle",1.f,false};
// Own shoot2 additive layer: null default, AnyState->shoot2, no exit.
// AnyState has no source-state exit clock; its serialized exitTime is ignored
// by Mecanim. Do not invent a null clip or a second main clock.
inline constexpr FusionSourceGraph313Condition g960sCondition[]={{FusionSourceGraph313Param::Shoot2,1,0}};
inline constexpr FusionSourceGraph313Edge g960sAny[]={{1,.056617588f,0,.8599998f,false,true,true,g960sCondition,1}};
inline constexpr FusionSourceGraph313Marker g960sMarkers[]={{.25f,FusionSourceGraph313Event::PlantAnimShoot2_41,0}};
inline constexpr FusionSourceGraph313State g960sStates[]={
 {"New State",nullptr,0,1,false,0,true,nullptr,0,nullptr,0,-1},
 {"shoot2","shoot2",.33333334f,1,false,1,false,nullptr,0,g960sMarkers,1,-1}};
inline constexpr uint8_t g960sIds[]={0,1};
inline constexpr FusionSourceGraph313Layer g960sLayer={0,g960sIds,2,g960sAny,1,true};
inline constexpr FusionSourceGraph313 g960s={960,g960sStates,2,&g960sLayer,1};
inline constexpr SourcePlantGraph41Profile g960sProfile={&g960s,g960phases,true,"idle",1,false,FusionSourceGraph313Param::Shoot2,ReadNativeSea960Shoot2Input41,nullptr,ReadNativeSea960Shoot2State41,WriteNativeSea960Shoot2State41};
inline constexpr FusionSourceGraph313Condition g960kCondition[]={{FusionSourceGraph313Param::PlantKnockback41,1,0}};
inline constexpr FusionSourceGraph313Edge g960kAny[]={{1,0,0,.75f,false,true,true,g960kCondition,1}};
inline constexpr FusionSourceGraph313Edge g960kExit[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g960kMarkers[]={{.13333334f,FusionSourceGraph313Event::PlantAnimKnockBack41,0}};
inline constexpr FusionSourceGraph313State g960kStates[]={
 {"New State",nullptr,0,1,false,0,true,nullptr,0,nullptr,0,-1},
 {"knockback","knockback",.5f,1,false,1,false,g960kExit,1,g960kMarkers,1,-1}};
inline constexpr uint8_t g960kIds[]={0,1};
inline constexpr FusionSourceGraph313Layer g960kLayer={0,g960kIds,2,g960kAny,1,false};
inline constexpr FusionSourceGraph313 g960k={960,g960kStates,2,&g960kLayer,1};
inline constexpr SourcePlantGraph41Profile g960kProfile={&g960k,g960phases,false,"idle",1,false,FusionSourceGraph313Param::PlantKnockback41,ReadNativeSea960KnockInput41,ConsumeNativeSea960KnockInput41,ReadNativeSea960KnockState41,WriteNativeSea960KnockState41};
}
inline bool SourceSea960_41ExactValid(const SourceSea960_41State&s)
{return SourceSea960_41FieldsValid(s)&&SourcePlantGraph41TimelineValid(SourceSeaMelee5_41::g960sProfile,s.shoot2,s.shoot2Events,false)&&SourcePlantGraph41TimelineValid(SourceSeaMelee5_41::g960kProfile,s.knockback,s.knockbackEvents,false);}
inline const SourcePlantGraph41Profile*FindSourceSeaMelee5_41Profile(uint16_t kind)
{using namespace SourceSeaMelee5_41;switch(kind){case 42:case 1469:return &g42profile;case 1467:return &SourceSwordShield1467Profile41();case 235:return &g235profile;case 960:return &g960profile;default:return nullptr;}}
inline bool SourceSeaMelee5Attack41Valid(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events)
{
 const auto*p=FindSourceSeaMelee5_41Profile(kind);
 return p&&s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==(kind==235?3.f:1.5f)&&
  !s.selfSpeedPresent&&!s.selfSpeed&&!s.shootSpeedWritten&&!s.shootSpeed&&
  (s.timeline.ready?SourcePlantGraph41TimelineValid(*p,s.timeline,events,kind!=1467):!events);
}

}
