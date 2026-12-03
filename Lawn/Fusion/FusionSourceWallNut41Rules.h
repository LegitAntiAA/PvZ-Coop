#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionAttributeClock41Rules.h"
#include "FusionShooterParent41Rules.h"
namespace LawnFusion {
inline bool SourceWallNut41Kind(uint16_t k){return k==307||k==905||k==963||k==968||k==969||k==1151||k==1279||k==945;}
inline bool SourceWallNut41SpeedKind(uint16_t k){return k==5008||SourceWallNut41Kind(k)||k==1256||k==1261||k==1262||k==1215||k==1250||k==997||k==1293;}
inline bool SourceWallNut41TargetKind(uint16_t k){return k==905||k==963||k==968||k==969;}
inline bool SourceWallNut41JalaKind(uint16_t k){return k==968||k==969;}
bool ReadNativeSourceWallNut41Parameters(const Plant*,FusionSourceGraph313Parameters&);
inline const SourcePlantGraph41Profile* FindSourceWallNut41Profile(uint16_t kind)
{
 if(!SourceWallNut41Kind(kind))return nullptr;
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition under[]={{P::PlantUnderAttack41,1,0}},away[]={{P::PlantNotUnderAttack41,1,0}};
 static const FusionSourceGraph313Edge idle[]={{1,.25f,0,.75f,true,true,true,under,1}};
 static const FusionSourceGraph313Edge empty[]={{0,.25f,0,.75f,true,true,true,away,1}};
 static const FusionSourceGraph313Edge entered[]={{0,0,0,1,true,true,true,nullptr,0}};
 static const FusionSourceGraph313State sun[]={
  {"idle","idle",1,1,true,1,false,idle,1,nullptr,0,-1},
  {"New State","nothing",.33333334f,1,true,0,false,empty,1,nullptr,0,-1},
  {"enter","enter",2,1,false,0,false,entered,1,nullptr,0,int16_t(E::PlantDefaultStatus41)}};
 static const FusionSourceGraph313State jala[]={{"idle","idle",1,1,true,1,false,nullptr,0,nullptr,0,-1}};
 static const uint8_t indices[]={0,1,2};
 static const FusionSourceGraph313Layer layer307={0,indices,3,nullptr,0,false},layer905={0,indices,2,nullptr,0,false},layerJala={0,indices,1,nullptr,0,false};
 static const FusionSourceGraph313 graph307={307,sun,3,&layer307,1},graph905={905,sun,2,&layer905,1},graph968={968,jala,1,&layerJala,1},graph969={969,jala,1,&layerJala,1};
 static const FusionSourceGraph313 graph1279={1279,jala,1,&layerJala,1};
 static const FusionSourceGraph313 graph945={945,jala,1,&layerJala,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
 static const SourcePlantGraph41Profile a=[](){SourcePlantGraph41Profile p{&graph307,phases};p.readParameters=ReadNativeSourceWallNut41Parameters;return p;}();
 static const SourcePlantGraph41Profile b=[](){SourcePlantGraph41Profile p{&graph905,phases};p.readParameters=ReadNativeSourceWallNut41Parameters;return p;}();
 static const SourcePlantGraph41Profile c=[](){SourcePlantGraph41Profile p{&graph968,phases};p.readParameters=ReadNativeSourceWallNut41Parameters;return p;}();
 static const SourcePlantGraph41Profile d=[](){SourcePlantGraph41Profile p{&graph969,phases};p.readParameters=ReadNativeSourceWallNut41Parameters;return p;}();
 static const SourcePlantGraph41Profile magnet=[](){SourcePlantGraph41Profile p{&graph1279,phases};p.readParameters=ReadNativeSourceWallNut41Parameters;return p;}();
 static const SourcePlantGraph41Profile portal=[](){SourcePlantGraph41Profile p{&graph945,phases};p.readParameters=ReadNativeSourceWallNut41Parameters;return p;}();
 return kind==945?&portal:kind==1279?&magnet:kind==307?&a:(kind==905||kind==963||kind==1151)?&b:kind==968?&c:&d;
}
inline bool SourceWallNut41AttackValid(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events)
{
 const auto*p=FindSourceWallNut41Profile(kind);
 return p&&s.policy==SourcePlantAttack41Policy::DamageOnly&&SourceShooterParent41Fresh(s.parent)&&
  !s.timeline.shootQueued&&!s.timeline.shoot2Queued&&!s.timeline.blending&&
  (!s.timeline.ready||s.timeline.phase==SourceAttackPhase41::ShooterEmpty||
   (kind==307&&s.timeline.phase==SourceAttackPhase41::GatlingShooting))&&
  (s.timeline.ready?SourcePlantGraph41TimelineValid(*p,s.timeline,events,false):events==0);
}
inline uint8_t SourceWallNut41Crack(int health,int maximum,uint8_t prior)
{
 const int lower=maximum/3,upper=int(int64_t(maximum)*2/3);
 return health>upper?0:health>lower&&health<upper?1:health<lower?2:prior;
}
inline bool SourceWallNut41ClockValid(uint16_t kind,const SourceAttributeClock41&c,int count)
{
 if(!SourceAttributeClock41Valid(c)||c.maximum!=-1||c.completionPending)return false;
 if(kind==945)return (!c.ready?(!c.remaining&&!c.last&&!c.revision):c.remaining>=0&&c.remaining<=10&&c.last>=0&&c.last<=10&&!c.revision)&&count==0;
 if(!SourceWallNut41JalaKind(kind))return !c.ready&&!c.remaining&&!c.last&&!c.revision&&
  (kind==963?(count>=0&&count<=100):count==0);
 if(kind==969?(count<0||count>=100||(count&1)):count!=0)return false;
 return c.remaining>=0&&c.remaining<=3&&c.last>=0&&c.last<=3&&(c.ready||(!c.remaining&&!c.last&&!c.revision&&!count));
}
}
