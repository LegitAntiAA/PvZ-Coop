#pragma once
#include "FusionSourceThrower41Rules.h"
#include "FusionPlantAttack41Rules.h"
#include "FusionPlantAttack41Timeline.h"
namespace LawnFusion {
inline bool SourceThrower41TimelineExactValid(uint16_t kind,const SourcePlantAttack41State&s)
{
 const auto*p=FindSourceThrower41(kind);const auto&t=s.timeline;
 if(!p||s.policy!=SourcePlantAttack41Policy::Thrower||!SourceAttackTimeline41Valid(s.policy,t))return false;
 if(!t.ready)return true; // Pre-derivedStart candidate; full live frames require ready separately.
 const uint8_t phase=uint8_t(t.phase),outgoing=uint8_t(t.outgoing);
 const auto allowed=[&](uint8_t q){return q==kSourceThrowerIdle41||q==kSourceThrowerShoot41||
  (q==kSourceThrowerShoot2_41&&p->secondary)||(q==kSourceThrowerGrow41&&p->grow);};
 if(!allowed(phase)||t.seconds>SourceThrower41Duration(*p,phase)||(!p->secondary&&t.shoot2Queued)||t.nearZombie)return false;
 const bool shooting=phase==kSourceThrowerShoot41||phase==kSourceThrowerShoot2_41;
 if(shooting?(t.shotConsumed!=(t.seconds>=SourceThrower41Marker(*p,phase))):t.shotConsumed)return false;
 if(!t.blending)return true;
 if(!allowed(outgoing)||t.outgoingSeconds>SourceThrower41Duration(*p,outgoing))return false;
 float fade=-1;
 if(phase==kSourceThrowerShoot41&&(outgoing==kSourceThrowerIdle41||p->anyState))fade=p->entryFade;
 if(phase==kSourceThrowerShoot2_41&&(outgoing==kSourceThrowerIdle41||p->anyState))fade=p->secondEntryFade;
 if(phase==kSourceThrowerIdle41&&outgoing==kSourceThrowerShoot41)fade=p->exitFade;
 if(phase==kSourceThrowerIdle41&&outgoing==kSourceThrowerShoot2_41&&!p->grow)fade=p->secondExitFade;
 return fade>0&&t.fadeDuration==fade;
}
}
