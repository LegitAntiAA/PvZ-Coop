#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionAttributeClock41Rules.h"
#include "FusionShooterParent41Rules.h"
namespace LawnFusion {
namespace SourceDiamondImitater227Graph41 {
using E=FusionSourceGraph313Event;using P=FusionSourceGraph313Param;
inline constexpr FusionSourceGraph313Marker explode[]={{1.5f,E::PlantImitaterExplode41,0}};
inline constexpr FusionSourceGraph313Condition trigger[]={{P::PlantExplode41,1,0}};
inline constexpr FusionSourceGraph313Edge enter[]={{1,0,0,.75f,false,true,true,trigger,1}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2.f,1,true,1,false,enter,1,nullptr,0,-1},
 {"explode","explode",1.5166667f,1,false,1,false,nullptr,0,explode,1,-1}};
inline constexpr uint8_t indices[]={0,1};
inline constexpr FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={227,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline const SourcePlantGraph41Profile profile=[](){SourcePlantGraph41Profile p{&graph,phases};p.primaryParameter=P::PlantExplode41;return p;}();
}
inline bool SourceDiamondImitater227Attack41Valid(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.baseDamage&&!s.damage&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&!s.timeline.shoot2Queued&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceDiamondImitater227Graph41::profile,s.timeline,events,false):!events);}
inline bool SourceDiamondImitater227Clock41Valid(const SourceAttributeClock41&c)
{return SourceAttributeClock41Valid(c)&&c.maximum==-1&&!c.revision&&!c.completionPending&&c.remaining>=0&&c.remaining<=1.5f&&c.last>=0&&c.last<=1.5f;}
}
