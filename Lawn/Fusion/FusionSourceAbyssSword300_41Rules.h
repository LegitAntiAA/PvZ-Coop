#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include <vector>
namespace LawnFusion {
// Host-only physical enter/stay contacts; the existing native tick is only a
// discontinuity witness (held/unlisted objects do not receive physics).
struct SourceAbyssSword300Contact41 {uint32_t epoch=0;int tick=INT32_MIN;std::vector<uint32_t> zombies;};
inline bool SourceAbyssSword300Ground41(int s)
{return s>=0&&s!=3&&s!=7&&s!=9&&s!=10&&s!=12&&s!=16&&s!=20&&s!=21&&s!=23&&s!=24&&s!=44;}

struct SourceBigSword300State41 {float moveSpeed=0,existTimer=0;uint8_t phase=0;float remaining=0;};
inline bool SourceBigSword300Fresh41(const SourceBigSword300State41&s)
{return !s.moveSpeed&&!s.existTimer&&!s.phase&&!s.remaining;}
inline bool SourceBigSword300Valid41(const SourceBigSword300State41&s,bool land)
{return std::isfinite(s.moveSpeed)&&s.moveSpeed>=20&&std::isfinite(s.existTimer)&&s.existTimer>=0&&s.existTimer<=10&&std::isfinite(s.remaining)&&
 (!land?(!s.phase&&!s.remaining):((s.phase==1||s.phase==2)&&s.remaining>=-.01f&&s.remaining<=(s.phase==1?1.f:.5f)));}
namespace SourceAbyss300Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition condition[]={{P::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge enter[]={{1,0,0,1,true,true,true,condition,1}},exit[]={{0,0,0,1.0045453f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker markers[]={
 {1.8333334f,E::PlantAbyssSetStatus300_41,21},{3.f,E::PlantAbyssSetStatus300_41,0},
 {3.5f,E::PlantAbyssSetSwords300_41,0},{3.6666667f,E::PlantAbyssSetSwords300_41,0},{3.8333333f,E::PlantAbyssSetSwords300_41,0},
 {4.f,E::PlantAbyssSetSwords300_41,0},{4.1666665f,E::PlantAbyssSetSwords300_41,0},{4.3333335f,E::PlantAbyssSetSwords300_41,0},
 {4.5f,E::PlantAbyssSetSwords300_41,0},{4.6666665f,E::PlantAbyssSetSwords300_41,0},{4.8333335f,E::PlantAbyssSetSwords300_41,0},
 {5.f,E::PlantAbyssSetSwords300_41,0},{5.1666665f,E::PlantAbyssSetSwords300_41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"New State","",1,1,false,0,true,enter,1,nullptr,0,-1},
 {"shoot","shoot",5.6666665f,1,false,1,false,exit,1,markers,13,-1}};
inline constexpr uint8_t indices[]={0,1};inline constexpr FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={300,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,true};
}
inline bool SourceAbyssSword300AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::Shooter&&s.baseDamage==1800&&s.interval==6&&SourceShooterParent41StateValid(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceAbyss300Graph41::profile,s.timeline,events,false):!events);}
}
