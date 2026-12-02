#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include <bit>
namespace LawnFusion {
inline bool SourceWallNutWeapon41Kind(uint16_t k){return k==1256||k==1261||k==1262;}
inline bool SourceMelonNut41Kind(uint16_t k){return k==1261||k==1262;}
inline bool SourceCactusNut1256Balloon41(uint16_t k){return k==25||k==29||k==119||k==250;}
inline int SourceMelonNut41Bank(uint16_t kind,int current,int incoming,int maximum)
{
 const uint32_t factor=incoming<=100?1:incoming<=500?2:incoming<=1000?3:4;
 if(kind==1262){const int32_t scaled=std::bit_cast<int32_t>(uint32_t(incoming)*factor);
  return (std::min)(maximum,std::bit_cast<int32_t>(uint32_t(current)+uint32_t(scaled)));}
 // MelonNut sign-extends the original I32 before its I64 tier multiplication.
 return int((std::max)(0.,(std::min)(double(maximum),double(current)+double(int64_t(incoming)*factor)*1.5)));
}
bool ReadNativeSourceWallNutWeapon41Parameters(const Plant*,FusionSourceGraph313Parameters&);
inline const SourcePlantGraph41Profile* FindSourceWallNutWeapon41Profile(uint16_t kind)
{
 if(!SourceWallNutWeapon41Kind(kind))return nullptr;
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition rise[]={{P::PlantCactusRise41,1,0}},lower[]={{P::PlantCactusRise41,2,0}},shoot[]={{P::Shoot,1,0}};
 static const FusionSourceGraph313Edge cactusEdges[][1]={{{1,.1f,0,.875f,false,true,true,rise,1}},{{2,.25f,0,.57142854f,true,true,true,nullptr,0}},{{3,.1f,0,.875f,false,true,true,lower,1}},{{0,.25f,0,.75f,true,true,true,nullptr,0}}};
 static const FusionSourceGraph313State cactus[]={
  {"idle","idle",2,1,true,1,false,cactusEdges[0],1,nullptr,0,-1},
  {"rise","rise",.5833333f,1,false,0,false,cactusEdges[1],1,nullptr,0,-1},
  {"idle2","idle2",2,1,true,0,false,cactusEdges[2],1,nullptr,0,-1},
  {"unrise","unrise",.5f,1,false,0,false,cactusEdges[3],1,nullptr,0,-1}};
 static const FusionSourceGraph313Edge start[]={{1,0,0,.75f,false,true,true,shoot,1}},end[]={{0,0,0,1,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker marker[]={{.41666666f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313State melon[]={
  {"idle","idle",1,1,true,1,false,start,1,nullptr,0,-1},
  {"shoot","shoot",.75f,1,true,0,false,end,1,marker,1,int16_t(E::PlantDefaultStatus41)}}; // Actual Speed2 default1; ordinary code has no writer.
 static const uint8_t indices[]={0,1,2,3};static const FusionSourceGraph313Layer cactusLayer={0,indices,4,nullptr,0,false},melonLayer={0,indices,2,nullptr,0,false};
 static const FusionSourceGraph313 cactusGraph={1256,cactus,4,&cactusLayer,1},melonGraph={1261,melon,2,&melonLayer,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2};
 static const SourcePlantGraph41Profile a=[](){SourcePlantGraph41Profile p{&cactusGraph,phases};p.shootIsBool=true;p.readParameters=ReadNativeSourceWallNutWeapon41Parameters;return p;}();
 static const SourcePlantGraph41Profile b=[](){SourcePlantGraph41Profile p{&melonGraph,phases};p.readParameters=ReadNativeSourceWallNutWeapon41Parameters;return p;}();
 return kind==1256?&a:&b;
}
inline bool SourceWallNutWeapon41AttackValid(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events)
{
 const auto*p=FindSourceWallNutWeapon41Profile(kind);
 return p&&s.policy==SourcePlantAttack41Policy::DamageOnly&&SourceShooterParent41Fresh(s.parent)&&!s.timeline.shoot2Queued&&
  (s.timeline.ready?SourcePlantGraph41TimelineValid(*p,s.timeline,events,false):events==0);
}
}
