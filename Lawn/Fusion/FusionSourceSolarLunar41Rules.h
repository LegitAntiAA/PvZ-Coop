#pragma once
#include "FusionSourcePlantGraph41.h"
#include <cmath>
#include <cstdint>
namespace LawnFusion {
inline bool SourceSolarLunar41Kind(uint16_t k){return k==934||k==955||k==302;}
// Actual Solar20/24/30/34/40 and Lunar30/34/38. The discriminant is the
// existing AUX type: Solar0, white Lunar1, red Lunar2. No owner-bound lifetime.
struct SourceSolarLunar41State {
 bool ready=false;int32_t damage=0;float life=0,timer=0,timer2=0;bool arrived=false;
};
inline bool SourceSolarLunar41Fresh(const SourceSolarLunar41State&s)
{return !s.ready&&!s.damage&&!s.life&&!s.timer&&!s.timer2&&!s.arrived;}
inline bool SourceSolarLunar41Valid(const SourceSolarLunar41State&s,uint8_t type)
{
 if(!s.ready||type>2||!std::isfinite(s.life)||s.life<-.011f||!std::isfinite(s.timer)||!std::isfinite(s.timer2))return false;
 if(type==0)return s.damage>=0&&s.damage<=40960&&s.damage%40==0&&s.timer>=-.011f&&s.timer<=.5f&&s.timer2>=-.011f&&s.timer2<=9.f;
 return !s.damage&&!s.arrived&&s.life<=30.f&&s.timer>=0&&s.timer<=1.f&&s.timer2>=0&&s.timer2<=10.f&&(type==1?s.timer2==3.f:s.timer==0);
}
namespace SourceSolarLunarGraph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}},super[]={{P::PlantSuper41,1,0}};
inline constexpr FusionSourceGraph313Edge any[]={{2,.25f,0,.75f,false,true,true,super,1}};
inline constexpr FusionSourceGraph313Edge start934[]={{1,.25f,0,.75f,false,true,true,shoot,1}},start955[]={{1,0,0,.75f,false,true,true,shoot,1}};
inline constexpr FusionSourceGraph313Edge exit934[]={{0,.25f,0,.8125f,true,true,true,nullptr,0}},superExit934[]={{0,.25f,0,.85f,true,true,true,nullptr,0}},exit955[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker shots934[]={{.33333334f,E::PlantAnimShoot41,0},{.5f,E::PlantAnimShoot41,0},{.6666667f,E::PlantAnimShoot41,0},{.8333333f,E::PlantAnimShoot41,0},{1.f,E::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Marker shots955[]={{.25f,E::PlantAnimShoot41,0},{.41666666f,E::PlantAnimShoot41,0},{.5833333f,E::PlantAnimShoot41,0},{.75f,E::PlantAnimShoot41,0},{.9166667f,E::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Marker supers[]={{.33333334f,E::PlantSolarSuperStart41,0},{1.3333334f,E::PlantSolarSuperEnd41,0}};
inline constexpr FusionSourceGraph313State states934[]={
 {"New State",nullptr,0,1,false,0,true,start934,1,nullptr,0,-1},
 {"shoot","shoot",1.3333334f,1.3f,false,1,false,exit934,1,shots934,5,-1},
 {"super","super",1.6666666f,1,false,0,false,superExit934,1,supers,2,-1}};
inline constexpr FusionSourceGraph313State states955[]={
 {"New State",nullptr,0,1,false,0,true,start955,1,nullptr,0,-1},
 {"shoot","shoot",1.0833334f,1.3f,false,1,false,exit955,1,shots955,5,-1},
 {"super","super",1.6666666f,1,false,0,false,exit955,1,supers,2,-1}};
inline constexpr uint8_t indices[]={0,1,2};inline constexpr FusionSourceGraph313Layer layer={0,indices,3,any,1,true};
inline constexpr FusionSourceGraph313 graph934={934,states934,3,&layer,1},graph955={955,states955,3,&layer,1},graph302={302,states955,3,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile profile934={&graph934,phases,true,"idle",1,false,P::PlantSuper41},profile955={&graph955,phases,true,"idle",1,false,P::PlantSuper41},profile302={&graph302,phases,true,"idle",1,false,P::PlantSuper41};
inline const SourcePlantGraph41Profile&Profile(uint16_t k){return k==934?profile934:k==955?profile955:profile302;}
}
inline bool SourceSolarLunarAttackValid41(uint16_t k,const SourcePlantAttack41State&s,uint32_t events)
{return SourceSolarLunar41Kind(k)&&s.policy==SourcePlantAttack41Policy::Shooter&&(s.interval==2.f||s.interval==1.5f)&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceSolarLunarGraph41::Profile(k),s.timeline,events,true):!events);}
}
