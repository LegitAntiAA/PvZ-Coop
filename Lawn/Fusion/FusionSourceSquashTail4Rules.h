#pragma once
#include "FusionSourceSquashTail4Graph41.h"
#include "FusionShooterParent41Rules.h"
#include <array>
namespace LawnFusion {
inline bool SourceSquashTail4Kind41(uint16_t k){return k==248||k==1494||k==1463||k==1502||k==1503;}
struct SourceSquashShadowRef41 {uint16_t id=0;uint32_t token=0;};
struct SourceSquashTail4State41 {
 std::array<SourceSquashShadowRef41,3> shadows{};
 bool ironAttackStarted1494_41=false;
 bool ready=false,jumping=false,moving=false,invincible=false,summoning=false,superQueued=false;
 uint8_t shootRound=0;
 uint32_t targetTick=0;
 float originalTargetX=0,rootX=0,rootY=0,startX=0,startY=0,endX=0,endY=0,elapsed=0,duration=0;
 int32_t squalourCount248_41=0;bool squalourHit248_41=false,squalourSkin248_41=false; // Actual248 +29C/+2A0/+298; own prefab skin0.
};
inline bool SourceSquashTail4Fresh41(const SourceSquashTail4State41&s)
{for(const auto&r:s.shadows)if(r.id||r.token)return false;return !s.squalourCount248_41&&!s.squalourHit248_41&&!s.squalourSkin248_41&&!s.ironAttackStarted1494_41&&!s.ready&&!s.jumping&&!s.moving&&!s.invincible&&!s.summoning&&!s.superQueued&&!s.shootRound&&!s.targetTick&&!s.originalTargetX&&!s.rootX&&!s.rootY&&!s.startX&&!s.startY&&!s.endX&&!s.endY&&!s.elapsed&&!s.duration;}
inline bool SourceSquashTail4FieldsValid41(uint16_t k,bool source,const SourceSquashTail4State41&s)
{
 if(!source||!SourceSquashTail4Kind41(k)||!s.ready)return SourceSquashTail4Fresh41(s);
  if(k!=1494&&s.ironAttackStarted1494_41)return false;
 if(k!=248&&(s.squalourCount248_41||s.squalourHit248_41||s.squalourSkin248_41))return false;
 for(size_t i=0;i<s.shadows.size();++i){const auto r=s.shadows[i];if(bool(r.id)!=bool(r.token)||((k==1463||k==248)&&(r.id||r.token)))return false;
  for(size_t j=0;j<i;++j)if(r.id&&r.id==s.shadows[j].id&&r.token==s.shadows[j].token)return false;}
 const float f[]={s.originalTargetX,s.rootX,s.rootY,s.startX,s.startY,s.endX,s.endY,s.elapsed,s.duration};for(float v:f)if(!std::isfinite(v))return false;
 return s.shootRound<=30&&s.elapsed>=0&&s.duration>=0&&(!s.moving||s.jumping&&s.duration>0)&&
  ((k==248||k==1463||k==1494)?!s.summoning&&!s.superQueued:!s.shootRound);
}
inline bool SourceSquashTail4AttackValid41(uint16_t k,const SourcePlantAttack41State&s,uint32_t events)
{return SourceSquashTail4Kind41(k)&&s.policy==SourcePlantAttack41Policy::DamageOnly&&SourceShooterParent41Fresh(s.parent)&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceSquashTail4Profile41(k),s.timeline,events,true):events==0);}
template<class D>inline bool SourceCactusSquashSpike41(const D&d)
{return d.sourceRevision41&&d.kind==37&&d.sourceMovingWay41==8&&d.sourceFromType41==1463&&d.sourceCapturedAttack41&&!d.sourceParentId41&&!d.sourceParentToken41&&!d.sourceBulletStatus41&&!d.sourceRogueStatus41&&!d.specialType&&!d.isZombieBullet&&!d.sourceShootByZombie41;}
}
