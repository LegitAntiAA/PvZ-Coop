#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionSourceGatling41Rules.h"
namespace LawnFusion {
bool ReadNativeSourceThreeGatling1271Parameters41(const Plant*,FusionSourceGraph313Parameters&);
inline const SourcePlantGraph41Profile& SourceThreeGatling1271Middle41()
{
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}},rage[]={{P::Shooting,1,0}},stop[]={{P::Shooting,2,0}};
 static const FusionSourceGraph313Edge any[]={{1,.25f,0,.75f,false,true,true,shoot,1}};
 static const FusionSourceGraph313Edge idle[]={{2,.25f,0,.875f,false,true,true,rage,1}};
 static const FusionSourceGraph313Edge normal[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Edge raging[]={{0,.25f,0,.8636364f,false,true,true,stop,1}};
 static const FusionSourceGraph313Marker markers[]={{.6666667f,E::PlantAnimShoot41,0},{.8666667f,E::PlantAnimShoot41,0},
  {1.0666667f,E::PlantAnimShoot41,0},{1.2666667f,E::PlantAnimShoot41,0},{1.4666667f,E::PlantAnimShoot41,0},{1.6333333f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313State states[]={
  {"head2","head2",2,1.1f,true,1,false,idle,1,nullptr,0,-1},
  {"shoot","shoot",1.8333334f,1.3f,false,1,false,normal,1,markers,6,-1},
  {"shoot 0","shoot 0",1.8333334f,1.1f,false,1,false,raging,1,nullptr,0,-1}};
 static const uint8_t ids[]={0,1,2};static const FusionSourceGraph313Layer layer={0,ids,3,any,1,true};
 static const FusionSourceGraph313 graph={1271,states,3,&layer,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
 static const auto profile=[](){SourcePlantGraph41Profile p;p.graph=&graph;p.phases=phases;p.additive=true;p.baseIdleSpeed=1.3f;p.readParameters=ReadNativeSourceThreeGatling1271Parameters41;return p;}();return profile;
}
// The two SIDE layers have identical clocks, rates, conditions, ordered edges,
// fades and no events. Their distinct actual state names are supplied per layer
// by the pose adapter; this cursor is independent of the middle-head timeline.
inline const SourcePlantGraph41Profile& SourceThreeGatling1271Sides41()
{
 using P=FusionSourceGraph313Param;
 static const FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}},rage[]={{P::Shooting,1,0}};
 static const FusionSourceGraph313Edge any[]={{1,.25f,0,.75f,false,true,true,shoot,1}};
 static const FusionSourceGraph313Edge idle[]={{1,.25f,0,.875f,false,true,true,rage,1}};
 static const FusionSourceGraph313Edge normal[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313State states[]={
  {"head1","head1",2,1.1f,true,1,false,idle,1,nullptr,0,-1},
  {"shoot","shoot",1.8333334f,1.3f,false,1,false,normal,1,nullptr,0,-1}};
 static const uint8_t ids[]={0,1};static const FusionSourceGraph313Layer layer={0,ids,2,any,1,true};
 static const FusionSourceGraph313 graph={1271,states,2,&layer,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
 static const SourcePlantGraph41Profile profile{&graph,phases,true};return profile;
}
inline SourceAttackTimeline41 SourceThreeGatling1271SideCursor41(uint8_t mode,float seconds,float outgoing,float fade)
{
 SourceAttackTimeline41 t;t.ready=true;t.phase=mode&1?SourceAttackPhase41::ShooterShoot:SourceAttackPhase41::ShooterEmpty;t.seconds=seconds;
 if(mode&4){t.blending=true;t.outgoing=mode&2?SourceAttackPhase41::ShooterShoot:SourceAttackPhase41::ShooterEmpty;
  t.outgoingSeconds=outgoing;t.fadeElapsed=fade;t.fadeDuration=.25f;}
 return t;
}
inline bool SourceThreeGatling1271SidesValid41(uint8_t mode,float seconds,float outgoing,float fade)
{
 if(mode!=0&&mode!=1&&mode!=5&&mode!=6&&mode!=7||!std::isfinite(outgoing)||!std::isfinite(fade)||
  (!(mode&4)&&(outgoing!=0||fade!=0)))return false;
 const auto t=SourceThreeGatling1271SideCursor41(mode,seconds,outgoing,fade);
 return SourcePlantGraph41TimelineValid(SourceThreeGatling1271Sides41(),t,0,false)&&
  (t.blending||t.phase!=SourceAttackPhase41::ShooterShoot||t.seconds<=1.8333334f*.75f);
}
inline bool StepSourceThreeGatling1271Sides41(uint8_t&mode,float&seconds,float&outgoing,float&fade,
 float speed,bool shoot,bool shooting,float elapsed)
{
 if(!SourceThreeGatling1271SidesValid41(mode,seconds,outgoing,fade)||!std::isfinite(speed)||speed<=0||
  !std::isfinite(elapsed)||elapsed<0||elapsed>1)return false;
 const auto&p=SourceThreeGatling1271Sides41();const auto&g=*p.graph;
 auto t=SourceThreeGatling1271SideCursor41(mode,seconds,outgoing,fade);uint32_t events=0;
 FusionSourceGraph313Parameters input;input.speed=speed;input.shooting=shooting;if(shoot)input.triggers=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);
 float left=elapsed;
 for(unsigned split=0;left>0&&split<128;++split){
  auto view=SourcePlantGraph41View(p,t);const auto&s=g.states[view.state];const FusionSourceGraph313Cursor before{0,t.seconds},outBefore{0,t.outgoingSeconds};
  const FusionSourceGraph313Edge*edge=nullptr;FusionSourceGraph313TriggerMask consumed=0;
  const auto enter=[&](){if(!SourcePlantGraph41Enter(p,t,events,*edge,consumed))return false;input.triggers&=~consumed;return true;};
  if(!SelectFusionSourceGraph313Edge(g,0,view,before,before,input,false,false,edge,consumed))return false;
  if(edge){if(!enter())return false;continue;}
  float boundary=0;if(!NextFusionSourceGraph313Boundary(g,0,view,before,input,boundary))return false;
  float dt=(std::min)(left,boundary);auto after=before,outAfter=outBefore;const bool blending=t.blending;
  if(blending){dt=(std::min)(dt,t.fadeDuration-t.fadeElapsed);
   const auto&old=g.states[view.outgoing];if(!AdvanceFusionSourceGraph313(old,outBefore,FusionSourceGraph313Multiplier(old,input),dt,outAfter))return false;}
  if(!AdvanceFusionSourceGraph313(s,before,FusionSourceGraph313Multiplier(s,input),dt,after))return false;
  FusionSourceGraph313Cursor exit;const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));
  if(rate>0&&NextFusionSourceGraph313Exit(g,0,view,before,input,exit)&&
   float((double(exit.loop-before.loop)*s.duration+exit.seconds-before.seconds)/rate)==dt)after=exit;
  // Idle has no exit-time edges or markers, so whole idle loops carry no
  // independent source information; retain its exact modulo clip position.
  t.loops=0;t.seconds=after.seconds;
  if(blending){t.outgoingLoops=0;t.outgoingSeconds=outAfter.seconds;t.fadeElapsed+=dt;
   if(t.fadeElapsed>=t.fadeDuration)SourcePlantGraph41ClearFade(t,events);}
  left=(std::max)(0.f,left-dt);view=SourcePlantGraph41View(p,t);
  if(!SelectFusionSourceGraph313Edge(g,0,view,before,after,input,false,false,edge,consumed))return false;
  if(edge&&!enter())return false;if(dt==0&&!edge)return false;
 }
 if(left>0)return false;const uint8_t next=uint8_t(t.phase==SourceAttackPhase41::ShooterShoot?1:0)|
  uint8_t(t.blending?4|(t.outgoing==SourceAttackPhase41::ShooterShoot?2:0):0);
 if(!SourceThreeGatling1271SidesValid41(next,t.seconds,t.outgoingSeconds,t.fadeElapsed))return false;
 mode=next;seconds=t.seconds;outgoing=t.outgoingSeconds;fade=t.fadeElapsed;return true;
}
inline bool SourceThreeGatling1271AttackValid41(const SourcePlantAttack41State&s,uint32_t events,uint8_t mode,
 uint16_t keep,float sides,float outgoing,float fade)
{
 if(s.policy!=SourcePlantAttack41Policy::Shooter||s.interval!=1.5f||keep>1||s.selfSpeedPresent||s.selfSpeed||s.shootSpeedWritten||s.shootSpeed)return false;
 if(!s.timeline.ready)return !events&&!mode&&sides==-1&&!outgoing&&!fade;
 return SourceThreeGatling1271SidesValid41(mode,sides,outgoing,fade)&&
  SourcePlantGraph41TimelineValid(SourceThreeGatling1271Middle41(),s.timeline,events,false)&&
  (s.timeline.blending||s.timeline.phase!=SourceAttackPhase41::ShooterShoot||s.timeline.seconds<=1.8333334f*.75f);
}
}
