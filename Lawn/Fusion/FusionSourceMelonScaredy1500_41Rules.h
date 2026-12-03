#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionSourceMelonScaredy1500State41.h"
namespace LawnFusion {
bool ReadNativeSourceMelonScaredy1500Graph41(const Plant*,FusionSourceGraph313Parameters&);
bool ConsumeNativeSourceMelonScaredy1500Graph41(Plant*,FusionSourceGraph313TriggerMask);
namespace SourceMelonScaredy1500_41 {
inline constexpr FusionSourceGraph313Condition g1500e0c0[]={{FusionSourceGraph313Param::PlantNearZombie1500_41,1,0.f}};
inline constexpr FusionSourceGraph313Condition g1500e0c1[]={{FusionSourceGraph313Param::Shoot,1,0.f},{FusionSourceGraph313Param::PlantNearZombie1500_41,2,0.f}};
inline constexpr FusionSourceGraph313Condition g1500e0c2[]={{FusionSourceGraph313Param::PlantChargedShoot1500_41,1,0.f},{FusionSourceGraph313Param::PlantChargeReady1500_41,1,0.f},{FusionSourceGraph313Param::PlantNearZombie1500_41,2,0.f}};
inline constexpr FusionSourceGraph313Edge g1500e0[]={{1,0.25f,0,0.75f,false,true,true,g1500e0c0,1},{2,0.04f,0,0.75f,false,true,true,g1500e0c1,2},{5,0.04f,0,0.9f,false,true,true,g1500e0c2,3}};
inline constexpr FusionSourceGraph313Edge g1500e1[]={{3,0.25f,0,0.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Condition g1500e2c0[]={{FusionSourceGraph313Param::PlantNearZombie1500_41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1500e2[]={{1,0.06f,0,0.9f,false,true,true,g1500e2c0,1},{0,0.04f,0,1.f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1500m2[]={{0.20833333f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Condition g1500e3c0[]={{FusionSourceGraph313Param::PlantNearZombie1500_41,2,0.f}};
inline constexpr FusionSourceGraph313Edge g1500e3[]={{4,0.25f,0,0.75f,false,true,true,g1500e3c0,1}};
inline constexpr FusionSourceGraph313Condition g1500e4c0[]={{FusionSourceGraph313Param::PlantNearZombie1500_41,1,0.f}};
inline constexpr FusionSourceGraph313Condition g1500e4c1[]={{FusionSourceGraph313Param::PlantChargeReady1500_41,1,0.f}};
inline constexpr FusionSourceGraph313Condition g1500e4c2[]={{FusionSourceGraph313Param::PlantChargeReady1500_41,2,0.f}};
inline constexpr FusionSourceGraph313Edge g1500e4[]={{1,0.06f,0,0.9f,false,true,true,g1500e4c0,1},{5,0.04f,0,1.f,true,true,true,g1500e4c1,1},{0,0.04f,0,1.f,true,true,true,g1500e4c2,1}};
inline constexpr FusionSourceGraph313Condition g1500e5c0[]={{FusionSourceGraph313Param::PlantNearZombie1500_41,1,0.f}};
inline constexpr FusionSourceGraph313Edge g1500e5[]={{1,0.06f,0,0.9f,false,true,true,g1500e5c0,1},{0,0.04f,0,1.f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker g1500m5[]={{0.4f,FusionSourceGraph313Event::PlantAnimReleaseCharge41,0}};
inline constexpr FusionSourceGraph313State g1500states[]={
{"idle","idle",1.5f,1.f,true,1,false,g1500e0,3,nullptr,0,-1},
{"scared","scared",1.f,1.f,false,1,false,g1500e1,1,nullptr,0,-1},
{"shoot","shoot",0.5f,1.f,false,4,false,g1500e2,2,g1500m2,1,-1},
{"scaredidle","scaredidle",1.5166667f,1.f,true,1,false,g1500e3,1,nullptr,0,-1},
{"scaredgrow","scaredgrow",1.0166667f,1.f,false,1,false,g1500e4,3,nullptr,0,-1},
{"chargedshoot","chargedshoot",0.8f,1.f,false,1,false,g1500e5,2,g1500m5,1,-1},
};
inline constexpr uint8_t g1500indices[]={0,1,2,3,4,5};
inline constexpr FusionSourceGraph313Layer g1500layers[]={{0,g1500indices,6,nullptr,0,false}};
inline constexpr FusionSourceGraph313 g1500={1500,g1500states,6,g1500layers,1};
inline constexpr SourceAttackPhase41 g1500phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2,SourceAttackPhase41::ShooterGrowIdle,SourceAttackPhase41::ShooterGrowShoot};
inline constexpr SourcePlantGraph41Profile g1500profile={&g1500,g1500phases,false,"idle",1.f,false,FusionSourceGraph313Param::PlantChargedShoot1500_41,ReadNativeSourceMelonScaredy1500Graph41,ConsumeNativeSourceMelonScaredy1500Graph41};
}
inline const SourcePlantGraph41Profile*FindSourceMelonScaredy1500_41Profile(uint16_t kind)
{using namespace SourceMelonScaredy1500_41;switch(kind){case 1500:return &g1500profile;default:return nullptr;}}
inline bool SourceMelonScaredy1500AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{
 return s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==3.f&&s.selfSpeed>=0&&s.selfSpeed<=2&&
  (!s.selfSpeedPresent?s.selfSpeed==0:true)&&(!s.timeline.ready?!events:SourcePlantGraph41TimelineValid(*FindSourceMelonScaredy1500_41Profile(1500),s.timeline,events,true));
}
}
