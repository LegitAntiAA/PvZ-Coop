#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
// Current Transform projection; actual startJump is exactly the permanent Play(jump) state.
struct SourcePuffChomper1459_41State {float worldX=0,worldY=0;bool operator==(const SourcePuffChomper1459_41State&)const=default;};
inline bool SourcePuffChomper1459Fields41(uint16_t kind,bool source,const SourcePuffChomper1459_41State&s)
{return source&&kind==1459?std::isfinite(s.worldX)&&std::isfinite(s.worldY)&&std::abs(s.worldX)<1000000&&std::abs(s.worldY)<1000000:s==SourcePuffChomper1459_41State{};}
namespace PuffChomper1459Graph41 {
using E=FusionSourceGraph313Event;
static const FusionSourceGraph313Marker jump[]={{.5f,E::PlantPuffJumpStart1459_41,0},{1.f,E::PlantPuffJumpEnd1459_41,0}};
static const FusionSourceGraph313State states[]={{"idle","idle",2,1,true,1,false,nullptr,0,nullptr,0,-1},{"jump","jump",1.1333333f,1,true,1,false,nullptr,0,jump,2,-1}};
static const uint8_t indices[]={0,1};static const FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
static const FusionSourceGraph313 graph={1459,states,2,&layer,1};
static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
static const SourcePlantGraph41Profile profile={&graph,phases};
}
inline bool SourcePuffChomper1459AttackValid41(const SourcePlantAttack41State&s,uint32_t events,uint8_t status)
{
 if(s.policy!=SourcePlantAttack41Policy::DamageOnly||s.interval||s.countdown||!SourceShooterParent41Fresh(s.parent)||s.shootSpeedWritten||s.shootSpeed||s.selfSpeedPresent||s.selfSpeed||s.timeline.shootQueued||s.timeline.shoot2Queued)return false;
 if(!s.timeline.ready)return !events&&!status;
 const auto&t=s.timeline;if(t.blending||!SourcePlantGraph41TimelineValid(PuffChomper1459Graph41::profile,t,events,false))return false;
 return status==(t.phase==SourceAttackPhase41::ShooterShoot&&t.seconds>=.5f&&t.seconds<1.f?25:0);
}
}
