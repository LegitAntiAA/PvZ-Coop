#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
namespace LawnFusion {
namespace SourceUltimateFume904Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition yes[]={{P::Shooting,1,0}},no[]={{P::Shooting,2,0}};
inline constexpr FusionSourceGraph313Edge idle[]={{1,.25f,0,.875f,false,true,true,yes,1}},start[]={{2,.25f,0,.75f,true,true,true,nullptr,0}},shoot[]={{3,.25f,0,.75f,false,true,true,no,1}},end[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
// AttackZombie2 has an actual TravelUltimate4-only body. The ordinary marker
// invokes AttackZombie once per loop; raw Enable/DisableParticle are cosmetic.
inline constexpr FusionSourceGraph313Marker hit[]={{.3f,E::PlantAnimAttack41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,idle,1,nullptr,0,-1},
 {"startshoot","startshoot",.35f,1,false,1,false,start,1,nullptr,0,-1},
 {"shooting","shooting",.56666666f,1,true,1,false,shoot,1,hit,1,-1},
 {"endshoot","endshoot",.1f,1,false,1,false,end,1,nullptr,0,-1}};
inline constexpr uint8_t indices[]={0,1,2,3};inline constexpr FusionSourceGraph313Layer layer={0,indices,4,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={904,states,4,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,true};
}
inline bool SourceUltimateFume904AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::Shooter&&s.baseDamage==100&&s.interval==.5f&&SourceShooterParent41StateValid(s.parent)&&!s.selfSpeedPresent&&!s.selfSpeed&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceUltimateFume904Graph41::profile,s.timeline,events,false):!events);}
}
