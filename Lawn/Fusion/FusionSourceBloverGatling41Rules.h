#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionSourceGatling41Rules.h"
namespace LawnFusion {
inline bool SourceGatlingBaby1471HostKind41(uint16_t kind)
{switch(kind){case 985:case 1165:case 1168:case 1271:case 1292:case 1300:case 1331:case 1407:case 1423:case 1432:case 1445:return true;default:return false;}}
bool ReadNativeSourceBloverGatling41Parameters(const Plant*,FusionSourceGraph313Parameters&);
inline const SourcePlantGraph41Profile& SourceBloverGatling41Profile()
{
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}},rage[]={{P::Shooting,1,0}},stop[]={{P::Shooting,2,0}};
 static const FusionSourceGraph313Edge empty[]={{1,0,0,.75f,false,true,true,shoot,1},{2,0,0,1,false,true,true,rage,1}};
 static const FusionSourceGraph313Edge shooting[]={{0,0,0,1,false,true,true,stop,1}};
 static const FusionSourceGraph313Edge normal[]={{0,0,0,1,true,true,true,nullptr,0},{2,0,0,.78571427f,false,true,true,rage,1}};
 static const FusionSourceGraph313Marker markers[]={{.25f,E::PlantAnimShoot41,0},{.41666666f,E::PlantAnimShoot41,0},
  {.5833333f,E::PlantAnimShoot41,0},{.75f,E::PlantAnimShoot41,0},{.9166667f,E::PlantAnimShoot41,0},{1.0833334f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313State states[]={
  {"New State","New State",0,1,false,0,true,empty,2,nullptr,0,-1},
  {"shoot","shoot",1.1666666f,1,false,1,false,normal,2,markers,6,-1},
  {"shooting","shooting",.8333333f,1,true,1,false,shooting,1,nullptr,0,-1}};
 static const uint8_t ids[]={0,1,2};static const FusionSourceGraph313Layer layer={0,ids,3,nullptr,0,true};
 static const FusionSourceGraph313 graph={1471,states,3,&layer,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
 static const auto profile=[](){SourcePlantGraph41Profile p;p.graph=&graph;p.phases=phases;p.additive=true;p.baseIdle="idle";p.readParameters=ReadNativeSourceBloverGatling41Parameters;return p;}();return profile;
}
inline bool SourceBloverGatling41AttackValid(const SourcePlantAttack41State&s,uint32_t events,uint8_t mode,uint16_t keep)
{return s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==3.f&&mode<=1&&keep<=1&&
 !s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&
 (!s.timeline.ready?!events:SourcePlantGraph41TimelineValid(SourceBloverGatling41Profile(),s.timeline,events,false));}
}
