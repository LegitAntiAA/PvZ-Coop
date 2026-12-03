#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionSourceNightWalker41Rules.h"
namespace LawnFusion {
inline bool SourceTumble41Kind(uint16_t k){return k==41||k==1465||k==1466||k==1468||k==1475;}
struct SourcePlantwalker41State {
 bool ready=false,startMove=false,signalUsed=false,iceFrozen=false;
 uint8_t towards=1;float rollSpeed=1,worldX=0,worldY=0;
 bool dying=false;int32_t column=0; // Actual NightWalker isDying636 and dynamic Column268.
};
inline bool SourcePlantwalker41Fresh(const SourcePlantwalker41State&s)
{return !s.ready&&!s.startMove&&!s.signalUsed&&!s.iceFrozen&&s.towards==1&&s.rollSpeed==1&&!s.worldX&&!s.worldY&&!s.dying&&!s.column;}
inline bool SourcePlantwalker41Valid(uint16_t k,const SourcePlantwalker41State&s)
{return (SourceTumble41Kind(k)||k==4000||k==4001)&&s.ready&&s.towards<=1&&(s.rollSpeed==1.f||s.rollSpeed==.2f)&&
 std::isfinite(s.worldX)&&std::isfinite(s.worldY)&&std::abs(s.worldX)<16384&&std::abs(s.worldY)<16384&&
 ((k==1465||k==1466)||!s.signalUsed)&&(k==1468||!s.iceFrozen)&&
 ((k==4000||k==4001)?(s.rollSpeed==1&&s.column>=-1024&&s.column<=1024&&(k==4000||!s.dying)):!s.dying&&!s.column);}
bool ReadNativeSourcePlantwalker41Graph(const Plant*,FusionSourceGraph313Parameters&);
bool MoveNativeSourcePlantwalker41Root(Plant*,const SourceAttackTimeline41&,const SourceAttackTimeline41&,float);
inline bool SourcePlantwalker41ExternalFade(SourceAttackPhase41 from,SourceAttackPhase41 to,float seconds)
{return from==SourceAttackPhase41::ShooterEmpty&&to==SourceAttackPhase41::GatlingShooting&&seconds==.2f;}
inline const SourcePlantGraph41Profile& SourcePlantwalker41Profile(){
 static constexpr FusionSourceGraph313Condition attack[]={{FusionSourceGraph313Param::Attacking,1,0}},walk[]={{FusionSourceGraph313Param::Attacking,2,0}};
 static constexpr FusionSourceGraph313Edge toAttack[]={{1,0,0,1,false,true,true,attack,1}},toWalk[]={{2,0,0,.94116807f,false,true,true,walk,1}};
 static constexpr FusionSourceGraph313Marker marker[]={{.5f,FusionSourceGraph313Event::PlantAnimAttack41,0}};
 static constexpr FusionSourceGraph313State states[]={
  {"idle","idle",2,1,true,0,false,nullptr,0,nullptr,0,-1},
  {"roll","rolling",1,4,true,1,false,toWalk,1,marker,1,-1},
  {"walk","walk",1,1,true,5,false,toAttack,1,nullptr,0,-1}};
 static constexpr uint8_t indices[]={0,1,2};static constexpr FusionSourceGraph313Layer layer={0,indices,3,nullptr,0,false};
 static constexpr FusionSourceGraph313 graph={41,states,3,&layer,1};
 static constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
 static const SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourcePlantwalker41Graph,nullptr,nullptr,nullptr,MoveNativeSourcePlantwalker41Root,SourcePlantwalker41ExternalFade};return profile;
}
inline bool SourcePlantwalker41AttackValid(const SourcePlantAttack41State&s,uint32_t events){return s.policy==SourcePlantAttack41Policy::DamageOnly&&SourceShooterParent41Fresh(s.parent)&&!s.timeline.shootQueued&&SourcePlantGraph41TimelineValid(SourcePlantwalker41Profile(),s.timeline,events,false);}
// Exact authored walk ROOT curve, before its actual .2 root scale and facing.
inline double SourceTumble41WalkAt(uint32_t loop,float seconds){const double t=seconds,t2=t*t,t3=t2*t;return double(loop)*15.900001+(t3-2*t2+t)*15.900001+(-2*t3+3*t2)*15.900001+(t3-t2)*15.899997;}
}
