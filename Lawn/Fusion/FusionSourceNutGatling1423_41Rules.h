#pragma once
#include "FusionSourcePlantGraph41.h"
class Plant;
namespace LawnFusion {
bool ReadNativeSourceNutGatling1423Parameters41(const Plant*,FusionSourceGraph313Parameters&);
bool ConsumeNativeSourceNutGatling1423Parameters41(Plant*,FusionSourceGraph313TriggerMask);
inline const SourcePlantGraph41Profile& SourceNutGatling1423Profile41()
{
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}},super[]={{P::Shoot2,1,0}};
 // Both transitions belong to New State, in this serialized order. No AnyState.
 static const FusionSourceGraph313Edge empty[]={{1,0,0,1,false,true,true,shoot,1},{2,0,0,1,false,true,true,super,1}};
 static const FusionSourceGraph313Edge end[]={{0,0,0,1,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker normal[]={{.33333334f,E::PlantAnimShoot41,0},{.5f,E::PlantAnimShoot41,0},
  {.6666667f,E::PlantAnimShoot41,0},{.8333333f,E::PlantAnimShoot41,0},{1.f,E::PlantAnimShoot41,0},{1.1666666f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313Marker nuts[]={{.75f,E::PlantAnimShoot2_41,0},{.9166667f,E::PlantAnimShoot2_41,0},
  {1.0833334f,E::PlantAnimShoot2_41,0},{1.25f,E::PlantAnimShoot2_41,0},{1.4166666f,E::PlantAnimShoot2_41,0},{1.5833334f,E::PlantAnimShoot2_41,0}};
 static const FusionSourceGraph313State states[]={
  {"New State","New State",0,1,false,0,true,empty,2,nullptr,0,-1},
  {"shoot","shoot",1.3333334f,1,false,1,false,end,1,normal,6,-1},
  {"superShoot","superShoot",1.8333334f,1,false,1,false,end,1,nuts,6,-1}};
 static const uint8_t ids[]={0,1,2};static const FusionSourceGraph313Layer layer={0,ids,3,nullptr,0,true};
 static const FusionSourceGraph313 graph={1423,states,3,&layer,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShoot2};
 static const auto profile=[](){SourcePlantGraph41Profile p{&graph,phases,true,"idle",1};
  p.readParameters=ReadNativeSourceNutGatling1423Parameters41;p.consumeParameters=ConsumeNativeSourceNutGatling1423Parameters41;return p;}();
 return profile;
}
inline bool SourceNutGatling1423AttackValid41(const SourcePlantAttack41State&s,uint32_t events,uint8_t trigger,uint8_t keep)
{
 return s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==1.5f&&!s.selfSpeedPresent&&!s.selfSpeed&&!s.shootSpeedWritten&&!s.shootSpeed&&
  trigger<=1&&keep<=1&&(!s.timeline.ready?!events:SourcePlantGraph41TimelineValid(SourceNutGatling1423Profile41(),s.timeline,events,false));
}
}
