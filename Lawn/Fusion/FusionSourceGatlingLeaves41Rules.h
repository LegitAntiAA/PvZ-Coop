#pragma once
#include "FusionSourcePlantGraph41.h"
#include <limits>
namespace LawnFusion {
inline bool SourceGatlingLeaf41Kind(uint16_t kind){return kind==1445;}
inline const SourcePlantGraph41Profile* FindSourceGatlingLeaf41Profile(uint16_t kind)
{
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}};
 static const FusionSourceGraph313Edge idleEdges[]={{1,.25f,0,.75f,false,true,true,shoot,1}};
 static const FusionSourceGraph313Edge shootEdges[]={{0,.22097707f,0,.86792916f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker markers[]={{.35f,E::PlantStartShooting41,0},
  {.41666666f,E::PlantAnimShoot2_41,0},{.5833333f,E::PlantAnimShoot2_41,0},{.75f,E::PlantAnimShoot2_41,0},
  {.9166667f,E::PlantAnimShoot2_41,0},{1.0833334f,E::PlantAnimShoot2_41,0},{1.25f,E::PlantAnimShoot2_41,0},
  {1.3166667f,E::PlantEndShooting41,0}};
 static const FusionSourceGraph313State states[]={
  {"idle","idle",2,1,true,1,false,idleEdges,1,nullptr,0,-1},
  {"shoot","shoot",1.4833333f,1,false,1,false,shootEdges,1,markers,8,-1}};
 static const uint8_t ids[]={0,1};static const FusionSourceGraph313Layer layer={0,ids,2,nullptr,0,false};
 static const FusionSourceGraph313 graph={1445,states,2,&layer,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
 static const SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1};
 return kind==1445?&profile:nullptr;
}
inline bool SourceGatlingLeaf41AttackValid(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events,uint8_t mode,uint32_t bag)
{
 const auto*p=FindSourceGatlingLeaf41Profile(kind);
 return p&&s.policy==SourcePlantAttack41Policy::Shooter&&mode<=1&&bag<=1&&(!mode||bag)&&
  (!s.timeline.ready?!events&&!mode&&!bag:SourcePlantGraph41TimelineValid(*p,s.timeline,events,false));
}
enum class SourcePeaFume41Growth:uint8_t {FlatOne,PercentOne,PercentFour};
inline bool TrySourcePeaFume41Growth(int32_t damage,SourcePeaFume41Growth mode,int32_t&delta)
{
 if(damage<0)return false;delta=1;
 if(mode!=SourcePeaFume41Growth::FlatOne){const float percent=mode==SourcePeaFume41Growth::PercentFour?4.f:1.f;
  const float product=float(float(damage)*percent);delta=(std::max)(1,int32_t(float(product*.01f)));}
 // Source unchecked I32 overflow is outside the current nonnegative damage
 // receiver domain. Preserve its boundary, without saturation or wrapping HP.
 return int64_t(damage)+delta<=(std::numeric_limits<int32_t>::max)();
}
}
