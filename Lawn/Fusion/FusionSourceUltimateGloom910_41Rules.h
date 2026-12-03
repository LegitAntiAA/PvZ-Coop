#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
namespace LawnFusion {
// Actual Plant.AttackLandZombie4CB3B0 differs from Lawnf.InLandStatus for13/22.
inline bool SourceGloom910AttackLandStatus41(int status)
{switch(status){case 3:case 7:case 9:case 10:case 12:case 16:case 20:case 21:case 22:case 23:case 24:case 44:return false;default:return true;}}
namespace SourceUltimateGloom910Graph41 {
inline constexpr FusionSourceGraph313Condition shot[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge idle[]={{1,.020992398f,0,.9408396f,false,true,true,shot,1}},attack[]={{0,.034944773f,0,.9787363f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marks[]={{.6f,FusionSourceGraph313Event::PlantAnimShoot41,0},{.8666667f,FusionSourceGraph313Event::PlantAnimShoot41,0},{1.1333333f,FusionSourceGraph313Event::PlantAnimShoot41,0},{1.4f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states[]={{"idle","idle",2,1,true,1,false,idle,1,nullptr,0,-1},{"attack","attack_ice",2.0166667f,1.3f,false,1,false,attack,1,marks,4,-1}};
inline constexpr uint8_t indices[]={0,1};inline constexpr FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={910,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,false};
}
inline bool SourceUltimateGloom910AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::Shooter&&s.baseDamage==100&&(s.interval==1.9f||s.interval==2)&&SourceShooterParent41StateValid(s.parent)&&!s.selfSpeedPresent&&!s.selfSpeed&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceUltimateGloom910Graph41::profile,s.timeline,events,false):!events);}
}
