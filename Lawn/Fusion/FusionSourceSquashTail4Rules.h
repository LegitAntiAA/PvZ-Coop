#pragma once
#include "FusionSourceSquashTail4Graph41.h"
#include "FusionShooterParent41Rules.h"
namespace LawnFusion {
inline bool SourceSquashTail4Kind41(uint16_t k){return k==1463||k==1502||k==1503;}
struct SourceSquashTail4State41 {
 bool ready=false,jumping=false,moving=false,invincible=false,summoning=false,superQueued=false;
 uint8_t shootRound=0;
 uint32_t targetTick=0;
 float originalTargetX=0,rootX=0,rootY=0,startX=0,startY=0,endX=0,endY=0,elapsed=0,duration=0;
};
inline bool SourceSquashTail4Fresh41(const SourceSquashTail4State41&s)
{return !s.ready&&!s.jumping&&!s.moving&&!s.invincible&&!s.summoning&&!s.superQueued&&!s.shootRound&&!s.targetTick&&!s.originalTargetX&&!s.rootX&&!s.rootY&&!s.startX&&!s.startY&&!s.endX&&!s.endY&&!s.elapsed&&!s.duration;}
inline bool SourceSquashTail4FieldsValid41(uint16_t k,bool source,const SourceSquashTail4State41&s)
{
 if(!source||!SourceSquashTail4Kind41(k)||!s.ready)return SourceSquashTail4Fresh41(s);
 const float f[]={s.originalTargetX,s.rootX,s.rootY,s.startX,s.startY,s.endX,s.endY,s.elapsed,s.duration};for(float v:f)if(!std::isfinite(v))return false;
 return s.shootRound<=30&&s.elapsed>=0&&s.duration>=0&&(!s.moving||s.jumping&&s.duration>0)&&
  (k==1463?!s.summoning&&!s.superQueued:!s.shootRound);
}
inline bool SourceSquashTail4AttackValid41(uint16_t k,const SourcePlantAttack41State&s,uint32_t events)
{return SourceSquashTail4Kind41(k)&&s.policy==SourcePlantAttack41Policy::DamageOnly&&SourceShooterParent41Fresh(s.parent)&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceSquashTail4Profile41(k),s.timeline,events,true):events==0);}
template<class D>inline bool SourceCactusSquashSpike41(const D&d)
{return d.sourceRevision41&&d.kind==37&&d.sourceMovingWay41==8&&d.sourceFromType41==1463&&d.sourceCapturedAttack41&&!d.sourceParentId41&&!d.sourceParentToken41&&!d.sourceBulletStatus41&&!d.sourceRogueStatus41&&!d.specialType&&!d.isZombieBullet&&!d.sourceShootByZombie41;}
}
