#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include "FusionSourceFrozenBulletVisual41.h"
#include "FusionSourceIronStrike41Rules.h"
namespace LawnFusion {
struct SourceSquashRecipient41 {uint16_t id=0;uint32_t token=0;};
struct SourceUmbrellaSquash1495State41 {
 bool ready=false,blocking=false,blockQueued=false,exhaustQueued=false,squashReady=false,jumping=false,attackStarted=false,moving=false,attackPending=false,reparented=false;
 uint8_t blockCount=0,row=0;uint32_t jumpTick=0;
 float elapsed=0,duration=0;
 SourceIronVector41 root,start,end,originalTarget;
 std::array<float,6> crownLocal{};
 std::vector<SourceSquashRecipient41> pending;
};
struct SourceUmbrellaSquash1495Projectile41 {
 bool ready=false;SourceIronStrike41State motion;std::array<float,4> basis{1,0,0,1};SourceFrozenBulletVisual41 frozen;
};
struct SourceFumeSquash1498State41 {
 bool ready=false,visible=false,queued=false;uint8_t phase=0,row=0;
 SourceSquashRecipient41 target;float elapsed=0,returnTime=0;
 SourceIronVector41 landing;std::array<SourceIronVector41,2> start{},position{};
 SourceAttackTimeline41 layer;uint32_t events=0;
};
bool ReadNativeSourceSquashRemainder41Input(const Plant*,FusionSourceGraph313Parameters&);
bool ConsumeNativeSourceSquashRemainder41Input(Plant*,FusionSourceGraph313TriggerMask);
bool ReadNativeSourceFumeSquash1498Layer41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceFumeSquash1498Layer41(Plant*,const SourceAttackTimeline41&,uint32_t);
const SourcePlantGraph41Profile& SourceUmbrellaSquash1495Profile41();
const SourcePlantGraph41Profile& SourceFumeSquash1498Profile41();
const SourcePlantGraph41Profile& SourceFumeSquash1498LayerProfile41();
inline bool SourceSquashRemainder41Kind(uint16_t k){return k==1495||k==1498;}
inline bool SourceUmbrellaSquash1495Fresh41(const SourceUmbrellaSquash1495State41&s)
{if(s.ready||s.blocking||s.blockQueued||s.exhaustQueued||s.squashReady||s.jumping||s.attackStarted||s.moving||s.attackPending||s.reparented||s.blockCount||s.row||s.jumpTick||s.elapsed||s.duration||!s.pending.empty())return false;for(auto v:{s.root,s.start,s.end,s.originalTarget})if(v.x||v.y||v.z)return false;for(float f:s.crownLocal)if(f)return false;return true;}
inline bool SourceUmbrellaSquash1495Valid41(const SourceUmbrellaSquash1495State41&s)
{if(!s.ready||s.blockCount>3||s.row>5||!std::isfinite(s.elapsed)||s.elapsed<0||!std::isfinite(s.duration)||s.duration<0||(s.moving&&s.duration<=0)||s.pending.size()>65535||s.squashReady&&s.blockCount!=3)return false;for(auto v:{s.root,s.start,s.end,s.originalTarget})if(!SourceIronVector41Finite(v))return false;if(s.reparented){if(!CapturedMatrix314Valid(s.crownLocal))return false;}else for(float f:s.crownLocal)if(f!=0)return false;for(auto r:s.pending)if(!r.id||!r.token)return false;return true;}
inline bool SourceFumeSquash1498Fresh41(const SourceFumeSquash1498State41&s)
{if(s.ready||s.visible||s.queued||s.phase||s.row||s.target.id||s.target.token||s.elapsed||s.returnTime||s.events||s.layer.ready||s.layer.phase!=SourceAttackPhase41::Idle||s.layer.seconds||s.layer.loops||s.layer.shootQueued||s.layer.shoot2Queued||s.layer.nearZombie||s.layer.shotConsumed||s.layer.blending||s.layer.outgoing!=SourceAttackPhase41::Idle||s.layer.outgoingLoops||s.layer.outgoingSeconds||s.layer.fadeElapsed||s.layer.fadeDuration)return false;for(auto v:{s.landing,s.start[0],s.start[1],s.position[0],s.position[1]})if(v.x||v.y||v.z)return false;return true;}
inline bool SourceFumeSquash1498Valid41(const SourceFumeSquash1498State41&s)
{if(!s.ready||s.phase>4||s.row>5||bool(s.target.id)!=bool(s.target.token)||!std::isfinite(s.elapsed)||s.elapsed<0||!std::isfinite(s.returnTime)||s.returnTime<0||!SourcePlantGraph41TimelineValid(SourceFumeSquash1498LayerProfile41(),s.layer,s.events,false)||s.layer.shootQueued||s.layer.shoot2Queued||s.layer.nearZombie||s.layer.shotConsumed)return false;for(auto v:{s.landing,s.start[0],s.start[1],s.position[0],s.position[1]})if(!SourceIronVector41Finite(v))return false;return true;}
inline bool SourceUmbrellaSquash1495ProjectileFresh41(const SourceUmbrellaSquash1495Projectile41&s)
{return !s.ready&&SourceIronStrike41Fresh(s.motion)&&s.basis==std::array<float,4>{1,0,0,1}&&SourceFrozenBulletVisual41Fresh(s.frozen);}
inline bool SourceUmbrellaSquash1495ProjectileValid41(const SourceUmbrellaSquash1495Projectile41&s)
{if(!s.ready||!SourceIronStrike41Valid(s.motion)||!SourceFrozenBulletVisual41Valid(s.frozen))return false;for(float f:s.basis)if(!std::isfinite(f))return false;return std::abs(double(s.basis[0])*s.basis[3]-double(s.basis[1])*s.basis[2])>1e-12;}
inline bool SourceSquashRemainderAttack41Valid(uint16_t k,const SourcePlantAttack41State&s,uint32_t events)
{if(k==1495)return s.policy==SourcePlantAttack41Policy::DamageOnly&&s.baseDamage==1800&&SourceShooterParent41Fresh(s.parent)&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceUmbrellaSquash1495Profile41(),s.timeline,events,true):events==0);
 return k==1498&&s.policy==SourcePlantAttack41Policy::Shooter&&s.baseDamage==40&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceFumeSquash1498Profile41(),s.timeline,events,false):events==0);}
}

#include "FusionSourceSquashRemainder41Graph.h"
