#pragma once
#include "FusionPlantAttack41Rules.h"
namespace LawnFusion
{
// Finite append for the existing FNS Fields(IO,NativePlantData) codec.
template<bool Reading,class IO> void FieldsSourcePlantAttack41(IO& io,SourcePlantAttack41State& s,bool sourceShoot2=false)
{
    uint8_t policy=uint8_t(s.policy);io.U8(policy);if constexpr(Reading)s.policy=SourcePlantAttack41Policy(policy);
    io.I32(s.baseDamage);io.I32(s.damage);
    io.F32(s.interval);io.F32(s.speedAdder);io.F32(s.attributeSpeed);io.F32(s.countdown);io.F32(s.externalSpeed);io.F32(s.cherryFastRemaining106);io.F32(s.portalBalloonRemaining102);io.F32(s.lotusFastRemaining107);
    io.Bool(s.shootSpeedWritten);io.F32(s.shootSpeed);
    io.Bool(s.selfSpeedPresent);io.F32(s.selfSpeed);io.U8(s.damageCount);
    if(s.damageCount>s.damageEntries.size()){io.valid=false;return;}
    if constexpr(Reading){if(size_t(s.damageCount)>io.b.Remaining()/5){io.valid=false;return;}s.damageEntries={};}
    for(unsigned i=0;i<s.damageCount;++i){auto&e=s.damageEntries[i];io.U8(e.key);io.F32(e.value);}
    if(s.jalaRemaining.size()>65535){io.valid=false;return;}
    uint16_t count=uint16_t(s.jalaRemaining.size());io.U16(count);if(!io.valid)return;
    if constexpr(Reading){if(size_t(count)>io.b.Remaining()/4){io.valid=false;return;}s.jalaRemaining.resize(count);}
    for(auto& remaining:s.jalaRemaining)io.F32(remaining);
    if(s.sunRepairRemaining31.size()>65535){io.valid=false;return;}
    uint16_t repairCount=uint16_t(s.sunRepairRemaining31.size());io.U16(repairCount);if(!io.valid)return;
    if constexpr(Reading){if(size_t(repairCount)>io.b.Remaining()/4){io.valid=false;return;}s.sunRepairRemaining31.resize(repairCount);}
    for(auto& remaining:s.sunRepairRemaining31)io.F32(remaining);
    if(s.tempDamage41.size()>65535){io.valid=false;return;}
    uint16_t tempCount=uint16_t(s.tempDamage41.size());io.U16(tempCount);if(!io.valid)return;
    if constexpr(Reading){if(size_t(tempCount)>io.b.Remaining()/22){io.valid=false;return;}s.tempDamage41.resize(tempCount);}
    for(auto& w:s.tempDamage41){io.U8(w.key);io.F32(w.value);io.F32(w.remaining);io.F32(w.refreshDeadline);io.Bool(w.refresh);io.I32(w.initialNativeTick);io.I32(w.deadlineWrittenTick);}
    if(s.potSpeed41.size()>65535){io.valid=false;return;}
    uint16_t speedCount=uint16_t(s.potSpeed41.size());io.U16(speedCount);if(!io.valid)return;
    if constexpr(Reading){if(size_t(speedCount)>io.b.Remaining()/12){io.valid=false;return;}s.potSpeed41.resize(speedCount);}
    for(auto& w:s.potSpeed41){io.F32(w.value);io.F32(w.remaining);io.I32(w.initialNativeTick);}
    auto& t=s.timeline;io.Bool(t.ready);
    uint8_t phase=uint8_t(t.phase),outgoing=uint8_t(t.outgoing);
    io.U8(phase);io.U32(t.loops);io.F32(t.seconds);
    io.Bool(t.shootQueued);io.Bool(t.nearZombie);io.Bool(t.shotConsumed);
    if(s.policy==SourcePlantAttack41Policy::Thrower||sourceShoot2)io.Bool(t.shoot2Queued);
    io.Bool(t.blending);io.U8(outgoing);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);
    if constexpr(Reading){t.phase=SourceAttackPhase41(phase);t.outgoing=SourceAttackPhase41(outgoing);}
    io.F32(s.parent.dreamTime);io.I32(s.parent.onShootTimes);io.F32(s.parent.fastShootTimer);io.Bool(s.parent.fastShoot);
    if(!SourcePlantAttack41StateValid(s))io.valid=false;
}
}
