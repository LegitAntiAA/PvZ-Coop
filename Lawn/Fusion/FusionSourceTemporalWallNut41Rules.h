#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include "FusionAttributeClock41Rules.h"
#include <utility>
#include <vector>
namespace LawnFusion {
inline bool SourceTemporalWallNut41Kind(uint16_t k){return k==1215||k==1250;}
inline bool SourceTemporalWallNutClock41Valid(uint16_t k,const SourceAttributeClock41&c,int count)
{
 if(!SourceAttributeClock41Valid(c)||count||c.maximum!=-1||c.completionPending)return false;
 if(k!=1215)return !c.ready&&!c.remaining&&!c.last&&!c.revision;
 return c.remaining>=0&&c.remaining<=10&&c.last>=0&&c.last<=10&&(c.ready||(!c.remaining&&!c.last&&!c.revision));
}
struct SourcePortalNutHistory41 {uint32_t token=0,epoch=0;uint64_t lifetime=0;float lastSnapshot=0;std::vector<std::pair<float,int>> values;};
bool ReadNativeSourceTemporalWallNut41Parameters(const Plant*,FusionSourceGraph313Parameters&);
inline const SourcePlantGraph41Profile* FindSourceTemporalWallNut41Profile(uint16_t k)
{
 if(!SourceTemporalWallNut41Kind(k))return nullptr;using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition jump[]={{P::PlantJump41,1,0}};
 static const FusionSourceGraph313Edge enter[]={{1,.25f,0,.75f,false,true,true,jump,1}},exit[]={{0,0,0,1,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker markers[]={{.5f,E::PlantStartJump41,0},{1.1666666f,E::PlantAnimCrash41,0}};
 static const FusionSourceGraph313State portal[]={{"idle","idle",1,1,true,1,false,nullptr,0,nullptr,0,-1}};
 static const FusionSourceGraph313State squash[]={
  {"idle","idle",1,1,true,1,false,enter,1,nullptr,0,-1},
  {"jump","jump",1.6666666f,1,false,1,false,exit,1,markers,2,int16_t(E::PlantDefaultStatus41)}};
 static const uint8_t indices[]={0,1};static const FusionSourceGraph313Layer a={0,indices,1,nullptr,0,false},b={0,indices,2,nullptr,0,false};
 static const FusionSourceGraph313 pa={1215,portal,1,&a,1},sq={1250,squash,2,&b,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
 static const SourcePlantGraph41Profile x=[](){SourcePlantGraph41Profile p{&pa,phases};p.readParameters=ReadNativeSourceTemporalWallNut41Parameters;return p;}();
 static const SourcePlantGraph41Profile y=[](){SourcePlantGraph41Profile p{&sq,phases};p.readParameters=ReadNativeSourceTemporalWallNut41Parameters;p.primaryParameter=P::PlantJump41;return p;}();
 return k==1215?&x:&y;
}
inline bool SourceTemporalWallNut41AttackValid(uint16_t k,const SourcePlantAttack41State&s,uint32_t events)
{
 const auto*p=FindSourceTemporalWallNut41Profile(k);
 return p&&s.policy==SourcePlantAttack41Policy::DamageOnly&&SourceShooterParent41Fresh(s.parent)&&!s.timeline.shoot2Queued&&
  (k!=1215||(!s.timeline.shootQueued&&!s.timeline.blending))&&
  (s.timeline.ready?SourcePlantGraph41TimelineValid(*p,s.timeline,events,false):events==0);
}
}
