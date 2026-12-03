#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include "FusionAttributeClock41Rules.h"
#include <cmath>
#include <vector>
#include <utility>
namespace LawnFusion {
inline bool SourceElementWallNut41Kind(uint16_t k){return k==997||k==1293;}
inline bool SourceHugeNut997Obsidian41(int k)
{switch(k){case 1173:case 906:case 931:case 240:case 913:case 977:case 997:case 946:case 927:case 925:case 990:return true;default:return false;}}
struct SourceSeaNut1293_41State {float scaleRatio=1,axisX=0,axisY=0;bool operator==(const SourceSeaNut1293_41State&)const=default;};
struct SourceSeaNut1293Contacts41 {uint32_t token=0,epoch=0;uint64_t lifetime=0;std::vector<std::pair<uint32_t,uint32_t>> victims;};
inline bool SourceSeaNut1293Fields41(uint16_t k,bool source,const SourceSeaNut1293_41State&s)
{return source&&k==1293?std::isfinite(s.scaleRatio)&&s.scaleRatio>=1&&s.scaleRatio<=1.6f&&std::isfinite(s.axisX)&&std::isfinite(s.axisY)&&std::abs(s.axisX)<1000000&&std::abs(s.axisY)<1000000:s==SourceSeaNut1293_41State{};}
inline bool SourceSeaNut1293ContactStatus41(int s){return s!=7&&(s<20||s>24)&&s!=44;}
bool ReadNativeSourceElementWallNut41Parameters(const Plant*,FusionSourceGraph313Parameters&);
bool MoveNativeSourceSeaNut1293Root41(Plant*,const SourceAttackTimeline41&,const SourceAttackTimeline41&,float);
inline const SourcePlantGraph41Profile* FindSourceElementWallNut41Profile(uint16_t k)
{
 if(!SourceElementWallNut41Kind(k))return nullptr;using P=FusionSourceGraph313Param;
 static const FusionSourceGraph313Condition round[]={{P::PlantRound41,1,0}};
 static const FusionSourceGraph313Edge enter[]={{1,.02f,0,.875f,false,true,true,round,1}};
 static const FusionSourceGraph313State huge[]={{"idle","idle",1,1,true,1,false,nullptr,0,nullptr,0,-1}};
 static const FusionSourceGraph313State sea[]={
  {"idle","idle",2,1,true,1,false,enter,1,nullptr,0,-1},
  {"round","round",1,1,true,1,false,nullptr,0,nullptr,0,-1}};
 static const uint8_t indices[]={0,1};static const FusionSourceGraph313Layer a={0,indices,1,nullptr,0,false},b={0,indices,2,nullptr,0,false};
 static const FusionSourceGraph313 ga={997,huge,1,&a,1},gb={1293,sea,2,&b,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
 static const SourcePlantGraph41Profile pa=[](){SourcePlantGraph41Profile p{&ga,phases};p.readParameters=ReadNativeSourceElementWallNut41Parameters;return p;}();
 static const SourcePlantGraph41Profile pb=[](){SourcePlantGraph41Profile p{&gb,phases};p.readParameters=ReadNativeSourceElementWallNut41Parameters;p.applyRootMotion=MoveNativeSourceSeaNut1293Root41;p.primaryParameter=P::PlantRound41;return p;}();
 return k==997?&pa:&pb;
}
inline bool SourceElementWallNutAttack41Valid(uint16_t k,const SourcePlantAttack41State&s,uint32_t events)
{
 const auto*p=FindSourceElementWallNut41Profile(k);
 return p&&s.policy==SourcePlantAttack41Policy::DamageOnly&&SourceShooterParent41Fresh(s.parent)&&!s.timeline.shoot2Queued&&
  (k!=997||!s.timeline.shootQueued)&&(!s.timeline.ready?events==0:SourcePlantGraph41TimelineValid(*p,s.timeline,events,false));
}
inline bool SourceElementWallNutClock41Valid(uint16_t k,const SourceAttributeClock41&c,int count)
{const float maximum=k==997?15.f:10.f;return SourceAttributeClock41Valid(c)&&c.maximum==-1&&!c.completionPending&&
 (k==997||count>=0)&&c.remaining>=0&&c.remaining<=maximum&&c.last>=0&&c.last<=maximum&&(c.ready||(!c.remaining&&!c.last&&!c.revision));}
inline double SourceSeaNut1293RootAt41(uint32_t loop,float seconds)
{const double t=seconds,t2=t*t,t3=t2*t;return double(loop)*(10.52-(-2.69))+(t3-2*t2+t)*13.210001+(-2*t3+3*t2)*(10.52-(-2.69))+(t3-t2)*13.210005;}
}
