#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionAttributeClock41Rules.h"
namespace LawnFusion {
inline bool SourceLanternPea41Kind(uint16_t k)
{return k==1373||k==1381||k==1382||k==1383||k==984;}
inline unsigned SourceLanternPea41TargetCount(uint16_t k)
{return k==1381?2:k==1383?4:1;}
inline const char* SourceLanternPea41MuzzlePath(uint16_t k)
{
 if(k==984)return "PeaShooter_Head/PeaShooter_mouth";
 if(k==1382)return "Head/PeaShooter_mouth";
 if(k==1383)return "Head/GatlingPea_mouth \xe6\x8b\xb7\xe8\xb4\x9d";
 return "Head/Shoot";
}
inline bool SourceLanternPea41TargetKind(uint16_t owner,uint16_t target)
{return SourceLanternPea41Kind(owner)&&(target==1382||target==984||owner==984&&(target==949||target==982));}
inline const SourcePlantGraph41Profile* FindSourceLanternPea41Profile(uint16_t k)
{
 if(!SourceLanternPea41Kind(k))return nullptr;
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition yes[]={{P::Shooting,1,0}},no[]={{P::Shooting,2,0}};
 static const FusionSourceGraph313Edge idle[]={{1,.15f,0,.875f,false,true,true,yes,1}};
 static const FusionSourceGraph313Edge shoot[]={{0,.25f,0,.75f,false,true,true,no,1},{2,0,0,.9999998f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Edge shoot984[]={{0,.15f,0,.75f,false,true,true,no,1},{2,0,0,.9999998f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Edge end[]={{0,.15f,0,.6666665f,false,true,true,no,1}},end1383[]={{0,.25f,0,.6666666f,false,true,true,no,1}};
 static const FusionSourceGraph313Marker start[]={{.41666666f,E::PlantStartShooting41,0}},start984[]={{.46666667f,E::PlantStartShooting41,0}};
 static const FusionSourceGraph313State base[]={
  {"idle","idle",2,1.3f,true,1,false,idle,1,nullptr,0,-1},
  {"shoot","shoot",.5833333f,1,false,1,false,shoot,2,start,1,-1},
  {"shooting","shooting",.16666667f,1,true,1,false,end,1,nullptr,0,-1}};
 static const FusionSourceGraph313State gatling[]={base[0],base[1],
  {"shooting","shooting",.16666667f,1,true,0,false,end1383,1,nullptr,0,-1}};
 static const FusionSourceGraph313State ultimate[]={
  {"idle","idle",2,1.3f,true,1,false,idle,1,nullptr,0,-1},
  {"shoot","shoot",.5f,1,false,1,false,shoot984,2,start984,1,-1},
  {"shooting","shooting",.5f,2,true,1,false,end,1,nullptr,0,-1}};
 static const uint8_t ids[]={0,1,2};static const FusionSourceGraph313Layer layer={0,ids,3,nullptr,0,false};
 static const FusionSourceGraph313 graph={1373,base,3,&layer,1},graph1383={1383,gatling,3,&layer,1},graph984={984,ultimate,3,&layer,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
 static const SourcePlantGraph41Profile p={&graph,phases,false,"idle",1.3f,true},p1383={&graph1383,phases,false,"idle",1.3f,true},p984={&graph984,phases,false,"idle",1.3f,true};
 return k==984?&p984:k==1383?&p1383:&p;
}
inline bool SourceLanternPea41AttackValid(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events)
{
 const auto*p=FindSourceLanternPea41Profile(kind);
 return p&&s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==(kind==984?.5f:1.5f)&&
  !s.selfSpeedPresent&&!s.selfSpeed&&!s.shootSpeedWritten&&!s.shootSpeed&&
  (!s.timeline.ready?!events:SourcePlantGraph41TimelineValid(*p,s.timeline,events,false));
}
inline bool SourceLanternPea41AttributeValid(const SourceAttributeClock41&c,int32_t count)
{return SourceAttributeClock41Valid(c)&&c.ready&&c.remaining>=0&&c.remaining<=.5f&&c.last>=0&&c.last<=.5f&&
 c.maximum==-1&&!c.completionPending&&!c.revision&&count>=0&&count<=1000;}
}
