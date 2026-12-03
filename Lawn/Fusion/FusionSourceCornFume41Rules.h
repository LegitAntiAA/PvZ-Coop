#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
inline bool SourceCornFume41Kind(uint16_t kind){return kind==1346||kind==991;}
namespace SourceCornFume41Graph {
inline constexpr FusionSourceGraph313Condition shoot[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge enter[]={{1,.25f,0,.75f,false,true,true,shoot,1}},leave[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker[]={{.25f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,enter,1,nullptr,0,-1},
 {"shoot","shoot",.5f,1,false,1,false,leave,1,marker,1,-1}};
inline constexpr uint8_t indices[]={0,1};inline constexpr FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={1346,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline const SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,false};
}
inline bool SourceCornFume41AttackValid(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&(s.baseDamage==40||s.baseDamage==300)&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceCornFume41Graph::profile,s.timeline,events,false):!events);}
}
