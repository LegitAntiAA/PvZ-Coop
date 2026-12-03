#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include "FusionSourceIronStrike41Rules.h"
namespace LawnFusion {
namespace PuffSquash1370Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition jump[]={{P::PlantJump41,1,0}},pop[]={{P::Pop,1,0}};
inline constexpr FusionSourceGraph313Edge idle[]={{2,.0041666627f,0,.99583334f,false,true,true,jump,1}},crash[]={{0,.0496732f,0,.8778151f,true,true,true,nullptr,0}},rising[]={{1,.046324223f,0,.625f,false,true,true,pop,1}};
inline constexpr FusionSourceGraph313Marker m1[]={{.16666667f,E::LittleSquashAnimCrash41,0}},m2[]={{.33333334f,E::LittleSquashAnimJump41,0}};
inline constexpr FusionSourceGraph313State states[]={{"idle","idle",2,1,true,1,false,idle,1,nullptr,0,-1},{"jumppop","jumppop",.5833333f,1.8f,false,1,false,crash,1,m1,1,-1},{"jump","jump",.6666667f,1,false,1,false,rising,1,m2,1,-1}};
inline constexpr uint8_t ids[]={0,1,2};inline constexpr FusionSourceGraph313Layer layer={0,ids,3,nullptr,0,false};inline constexpr FusionSourceGraph313 graph={1370,states,3,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41(17),SourceAttackPhase41(18),SourceAttackPhase41(19)};
bool Input(const Plant*,FusionSourceGraph313Parameters&);
inline const SourcePlantGraph41Profile profile=[] {SourcePlantGraph41Profile p{&graph,phases,false,"idle",1,false,P::Pop,Input};p.primaryParameter=P::PlantJump41;return p;}();
}
struct SourcePuffSquash1370State41 {
 bool ready=false,back=false,colliderEnabled=false;uint8_t status=0;
 float timer=0,moveSpeed=0;SourceIronVector41 root,target,origin;
};
inline bool SourcePuffSquash1370Fresh41(const SourcePuffSquash1370State41&s)
{if(s.ready||s.back||s.colliderEnabled||s.status||s.timer||s.moveSpeed)return false;for(auto v:{s.root,s.target,s.origin})if(v.x||v.y||v.z)return false;return true;}
inline bool SourcePuffSquash1370Valid41(const SourcePuffSquash1370State41&s)
{return s.ready&&s.status<=4&&std::isfinite(s.timer)&&s.timer>=-.011f&&s.timer<=.5f&&std::isfinite(s.moveSpeed)&&SourceIronVector41Finite(s.root)&&SourceIronVector41Finite(s.target)&&SourceIronVector41Finite(s.origin);}
inline bool SourcePuffSquash1370AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&s.baseDamage==300&&SourceShooterParent41Fresh(s.parent)&&(s.timeline.ready?SourcePlantGraph41TimelineValid(PuffSquash1370Graph41::profile,s.timeline,events,true):events==0);}
}
