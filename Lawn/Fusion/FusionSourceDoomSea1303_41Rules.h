#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
namespace SourceDoomSea1303Graph41 {
inline constexpr FusionSourceGraph313Condition eat[]={{FusionSourceGraph313Param::PlantEat41,1,0}};
inline constexpr FusionSourceGraph313Edge idle[]={{1,.25f,0,.75f,false,true,true,eat,1}},eaten[]={{2,.1f,0,.9f,true,true,true,nullptr,0}},fired[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker[]={{.5f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states[]={{"idle","idle",2,1,true,0,false,idle,1,nullptr,0,-1},{"eat","eat",.8333333f,1,false,0,false,eaten,1,nullptr,0,-1},{"shoot","shoot",.8333333f,1,false,0,false,fired,1,marker,1,-1}};
inline constexpr uint8_t indices[]={0,1,2};inline constexpr FusionSourceGraph313Layer layer={0,indices,3,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={1303,states,3,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline const SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,false,FusionSourceGraph313Param::Shoot2,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,FusionSourceGraph313Param::PlantEat41};
}
inline bool SourceDoomSea1303AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&(!s.timeline.ready?!events:SourcePlantGraph41TimelineValid(SourceDoomSea1303Graph41::profile,s.timeline,events,false));}
}
