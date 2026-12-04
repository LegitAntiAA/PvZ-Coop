#include "FusionPerf377.h"
#include "../../include/zlib/zlib.h"
#include "FusionQuickJackson367Rules.h"
#include "FusionNativeProjectileBuff369.h"
#include "FusionExtendedZombie347Rules.h"
#include "FusionDrown343Rules.h"
#include "FusionNativeConveyor308.h"
#include "FusionNativeWire.h"
#include "FusionCampaign41Geometry.h"
#include "FusionSourceSetPlantMix41Data.h"
#include "FusionSourceTorch41Rules.h"
#include "FusionPlantAttack41Wire.h"
#include "FusionPlantDisable363Rules.h"
#include "FusionMorePlants269Rules.h"
#include "FusionRollingActors269Rules.h"
#include "FusionNativeWorldRemainder269.h"
#include "FusionLastPlants269Rules.h"
#include "FusionRemainingPlants269Rules.h"
#include "FusionCherryShooterRules.h"
#include "FusionShooterTiming.h"
#include "FusionStraightProjectileRules.h"
#include "FusionProducerRules.h"
#include "FusionColdRules.h"
#include "FusionFireRules.h"
#include "FusionDeathRules.h"
#include "FusionChomperRules.h"
#include "FusionLobberRules.h"
#include "FusionButterRules.h"
#include "FusionSplitShooterRules.h"
#include "FusionRecipe.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionShooterBatchRules.h"
#include "FusionFireActionBatchRules.h"
#include "FusionDefenderRules.h"
#include "FusionEconomyRules.h"
#include "FusionPoisonRules.h"
#include "FusionAction266Rules.h"
#include "FusionAction267Rules.h"
#include "FusionUmbrellaBatchRules.h"
#include "FusionWaterPlants267Rules.h"
#include "FusionSeaLantern267Rules.h"
#include "FusionShooter267Rules.h"
#include "FusionWater268Rules.h"
#include "FusionCannon268Rules.h"
#include "FusionNativeEquipment268.h"
#include "FusionChomper268Rules.h"
#include "FusionShulk268Rules.h"
#include "FusionExtras268Rules.h"
#include "FusionSummon269Rules.h"
#include "FusionSolar269Rules.h"
#include "../Net/NetCommon.h"
#include "../Net/NetGameplayPolicy.h"
#include <algorithm>
#include <bit>
#include <cmath>
#include <limits>
#include <set>
#include <utility>
#include "type_traits"

namespace LawnFusion
{
namespace
{
constexpr uint32_t kMagic = 0x31534e46; // FNS1
constexpr uint16_t kVersion = kNativeFusionSnapshotVersion;
constexpr size_t kMaximumBytes = LawnNet::NET_MAX_FRAME - 8;

struct Writer
{
    LawnNet::NetBuffer& b;
    bool valid = true;
    void U8(uint8_t& v) { b.WriteU8(v); }
    void U16(uint16_t& v) { b.WriteU16(v); }
    void U32(uint32_t& v) { b.WriteU32(v); }
    void I32(int& v) { b.WriteI32(v); }
    void F32(float& v) { b.WriteF32(v); }
    void Bool(bool& v) { b.WriteU8(v ? 1 : 0); }
};
struct Reader
{
    LawnNet::NetBuffer& b;
    bool valid = true;
    void U8(uint8_t& v) { if (valid) valid = b.ReadU8(&v); }
    void U16(uint16_t& v) { if (valid) valid = b.ReadU16(&v); }
    void U32(uint32_t& v) { if (valid) valid = b.ReadU32(&v); }
    void I32(int& v) { if (valid) valid = b.ReadI32(&v); }
    void F32(float& v) { if (valid) valid = b.ReadF32(&v); }
    void Bool(bool& v) { uint8_t n = 0; U8(n); if (n > 1) valid = false; if (valid) v = n != 0; }
};

#include "FusionNative313Fields.inc"
#include "FusionNativeCaptured314Fields.inc"

template<class IO>void Fields(IO&io,FusionAnimationDrawOptions::NodeLocalScale&v){Fields(io,v.nodePath);for(auto&f:v.scale)io.F32(f);}
template<class IO>void Fields(IO&io,FusionAnimationDrawOptions::NodeLocalRotation&v){Fields(io,v.nodePath);for(auto&f:v.quaternion)io.F32(f);}
template<class IO>void Fields(IO&io,FusionAnimationDrawOptions::SpriteColor&v){Fields(io,v.nodePath);for(auto&f:v.rgba)io.F32(f);}
template<class IO,class T,class F>void FrozenList41(IO&io,std::vector<T>&xs,uint16_t maximum,F fields)
{uint16_t n=uint16_t(xs.size());if constexpr(std::is_same_v<IO,Writer>)if(xs.size()>maximum){io.valid=false;return;}io.U16(n);if(!io.valid||n>maximum){io.valid=false;return;}if constexpr(std::is_same_v<IO,Reader>)xs.resize(n);for(auto&x:xs){if(!io.valid)return;fields(x);}}
template<class IO>void Fields(IO&io,SourceFrozenBulletLayer41&v)
{
 io.U16(v.modelKind);Fields(io,v.pose);for(auto&f:v.placement)io.F32(f);
 FrozenList41(io,v.localScales,2048,[&](auto&x){Fields(io,x);});FrozenList41(io,v.localRotations,2048,[&](auto&x){Fields(io,x);});FrozenList41(io,v.spriteColors,2048,[&](auto&x){Fields(io,x);});
 io.F32(v.brightness);io.F32(v.shootSpeed);io.F32(v.potShootSpeed);io.F32(v.rollSpeed);io.U8(v.maskInteraction);if(!FusionFindBullet(v.modelKind))io.valid=false;
}
template<class IO>void Fields(IO&io,SourceFrozenBulletVisual41&v)
{for(auto&f:v.rootBasis)io.F32(f);FrozenList41(io,v.layers,2,[&](auto&l){Fields(io,l);});if(!SourceFrozenBulletVisual41Valid(v))io.valid=false;}
template<class IO>void Fields(IO&io,SourceIronStrike41State&s){io.Bool(s.ready);io.Bool(s.aimed);io.Bool(s.impact);io.U8(s.attempts);io.U32(s.batch);io.U32(s.targetToken);io.U16(s.targetId);io.I32(s.damage);
     io.F32(s.elapsed);io.F32(s.moveBegin);io.F32(s.moveDuration);io.F32(s.currentZ);io.F32(s.impactElapsed);
     SourceIronVector41*points[]={&s.start,&s.moveStart,&s.moveVelocity,&s.aim,&s.aimVelocity,&s.velocity,&s.hitVelocity,&s.contact};for(auto*p:points){io.F32(p->x);io.F32(p->y);io.F32(p->z);}
     for(auto&f:s.originalBasis)io.F32(f);for(auto&f:s.impactBasis)io.F32(f);if(!SourceIronStrike41Valid(s))io.valid=false;
}
template<class IO>void Fields(IO&io,SourceMagnetNutVisual5008_41&v)
{
 io.Bool(v.ready);io.Bool(v.launched);io.Bool(v.aimed);io.Bool(v.hit);io.U32(v.flight);io.U32(v.targetToken);io.U16(v.targetId);io.I32(v.damage);io.F32(v.angle);io.F32(v.retargetTime);io.F32(v.retargetEnd);io.F32(v.alpha);
 SourceIronVector41*points[]={&v.start,&v.offset,&v.contact,&v.airOffset,&v.shape};for(auto*p:points){io.F32(p->x);io.F32(p->y);io.F32(p->z);}Fields(io,v.frozen);if(!SourceMagnetNutVisual5008Valid41(v))io.valid=false;
}


template<class IO>void Fields(IO& io,FusionBoss361View& v){FieldsBoss361(io,v);}

template<class IO>void Fields(IO& io,FusionSourceObstacle313View& v)
{
    io.I32(v.jackboxPlantDamage41);io.I32(v.jackboxZombieDamage41);io.I32(v.kirovDamage41);io.I32(v.kirovPlantDamageType41);io.I32(v.bigSnowBallDamage22841);io.I32(v.swordQiDamage41);io.F32(v.swordQiRemaining41);io.Bool(v.swordQiFree41);io.Bool(v.drownSource41);io.Bool(v.drownFree41);io.Bool(v.drownCold41);io.I32(v.drownDamageAdder41);
    uint8_t kind=uint8_t(v.kind);io.U8(kind);v.kind=FusionSourceObstacle313Kind(kind);
    io.U32(v.instanceToken);io.U16(v.ownerId);io.U16(v.targetPlantId);io.U32(v.ownerToken);io.U32(v.targetPlantToken);
    io.Bool(v.landed);io.Bool(v.hit);io.Bool(v.fromHypno);io.Bool(v.exploded);
    io.Bool(v.spiderSubmarine311);io.U8(v.variant);io.U16(v.hitCount);io.Bool(v.drownLongFlash);io.U32(v.lastHitAge);Fields(io,v.clock);
    io.I32(v.ageTicks);io.F32(v.velocityX);io.F32(v.velocityY);io.F32(v.velocityZ);io.F32(v.accelerationZ);io.U8(v.squashPhase);io.U8(v.squashColumn);io.U32(v.squashPhaseAge);io.Bool(v.squashFire);io.Bool(v.squashGourmet41);
    io.Bool(v.zombieBallPlant41);if(v.zombieBallPlant41){io.I32(v.zombieBallDamage41);io.F32(v.zombieBallTimer41);io.Bool(v.zombieBallStartPending41);}
    else if(v.zombieBallDamage41||v.zombieBallTimer41||v.zombieBallStartPending41)io.valid=false;
    if(v.kind==FusionSourceObstacle313Kind::DrownWeapon||v.kind==FusionSourceObstacle313Kind::SpiderWeapon){io.I32(v.air41.health);io.F32(v.air41.flashTimer);io.Bool(v.air41.dying);}
    else if(!SourceAirProjectile41Fresh(v.air41))io.valid=false;
}

template <typename IO> void DayFields273(IO& io,NativeDayZombie273State& state)
{
    io.F32(state.shootCountdown);io.U8(state.status);io.U8(state.armorStage);
    io.U8(state.shootEvent);io.Bool(state.shadowEnabled);io.F32(state.sourcePoleAcceleration41);io.Bool(state.sourceHypnoPea41);
}
void Fields(Writer& io,NativeDayZombie273State& state)
{
    DayFields273(io,state);
    if(!LawnNet::NetEncodeZombieAnimState(state.head,io.b))io.valid=false;
}
void Fields(Reader& io,NativeDayZombie273State& state)
{
    DayFields273(io,state);
    if(io.valid)io.valid=LawnNet::NetDecodeZombieAnimState(io.b,state.head);
}
template <typename IO> void Fields(IO& io, FusionBankState& v)
{
    io.U32(v.epoch); io.U32(v.revision);
    uint8_t phase = (uint8_t)v.phase; io.U8(phase); v.phase = (FusionBankPhase)phase;
    io.U8(v.difficulty); io.U8(v.activeMask); io.U8(v.readyMask); io.U8(v.mysteryMask); io.U8(v.targetCount);
    for (auto& quota : v.quotas) io.U8(quota);
    io.U32(v.nextPacketId);
}
template <typename IO> void Fields(IO& io, FusionBankPacket& v)
{
    io.U16(v.id); io.U16(v.kind); io.Bool(v.isExtra); io.U8(v.owner); io.U8(v.randomOrigin);
    io.Bool(v.mysteryPending); io.I32(v.price); io.F32(v.rechargeSeconds); io.F32(v.remainingRechargeSeconds); io.U8(v.conveyorUses);
}
template <typename IO> void Fields(IO& io, NativePacketData& v)
{
    io.U16(v.selectionId); io.U16(v.kind); io.Bool(v.isExtra); io.U8(v.owner); io.U8(v.randomOrigin); io.I32(v.price); io.F32(v.rechargeSeconds);io.U8(v.sourceCardCostFlags41);
    if(!SourceCardCostFlags41Valid(v.sourceCardCostFlags41)||(!FusionUsesSource41Plant(v.kind)&&v.sourceCardCostFlags41))io.valid=false;
}
template <typename IO> void FieldsSourcePumpinerDictionary41(IO&io,SourcePumpinerDictionary41&d){
 if(d.slots.size()>54||d.freeSlots.size()>54){io.valid=false;return;}uint16_t size=uint16_t(d.slots.size());io.U16(size);if(!io.valid||size>54){io.valid=false;return;}
 if constexpr(std::is_same_v<IO,Reader>){if(size_t(size)>io.b.Remaining()){io.valid=false;return;}d.slots.assign(size,{});}
 for(auto&e:d.slots){bool live=e.kind!=0xffff;io.Bool(live);if(live){io.U16(e.kind);io.I32(e.count);}else if constexpr(std::is_same_v<IO,Reader>)e={};}
 uint16_t freeCount=uint16_t(d.freeSlots.size());io.U16(freeCount);if(!io.valid||freeCount>size){io.valid=false;return;}
 if constexpr(std::is_same_v<IO,Reader>){if(size_t(freeCount)>io.b.Remaining()/2){io.valid=false;return;}d.freeSlots.resize(freeCount);}
 for(auto&i:d.freeSlots)io.U16(i);if(!SourcePumpinerDictionaryValid41(d))io.valid=false;
}
template<class IO>void HypnoCattailRigFields993_41(IO&io,SourceRigHistory41&s)
{
 io.Bool(s.ready);io.F32(s.remainder);io.F32(s.effectsLocalX);io.F32(s.effectsLocalY);
 if constexpr(std::is_same_v<IO,Writer>)if(s.angular.size()>65535){io.valid=false;return;}
 uint16_t count=uint16_t(s.angular.size());io.U16(count);if(!io.valid)return;
 if(count!=0&&count!=185){io.valid=false;return;}if constexpr(std::is_same_v<IO,Reader>)s.angular.resize(count);
 for(auto&v:s.angular){io.F32(v.previousTipX);io.F32(v.previousTipY);io.F32(v.offset);io.F32(v.velocity);}
}
template<class IO>void HypnoCattailFields993_41(IO&io,SourceHypnoCattail993State41&s)
{
 io.Bool(s.ready);io.Bool(s.canExplode);io.Bool(s.skillPending);io.Bool(s.skillBoneOverride);io.U8(s.status);io.U8(s.targetRow);
 io.F32(s.idleTimer);io.F32(s.spineSpeed);io.F32(s.brightness);io.F32(s.skillRemaining);io.F32(s.targetX);io.F32(s.targetY);
 for(auto&t:s.tracks){uint8_t a=uint8_t(t.animation),b=uint8_t(t.previous);io.U8(a);io.U8(b);t.animation=SourceHypnoCattailAnimation41(a);t.previous=SourceHypnoCattailAnimation41(b);io.F32(t.time);io.F32(t.previousTime);io.F32(t.mixTime);io.Bool(t.queuedIdle);}
 if constexpr(std::is_same_v<IO,Writer>)if(s.shots.size()>65535){io.valid=false;return;}
 uint16_t count=uint16_t(s.shots.size());io.U16(count);if(!io.valid)return;if constexpr(std::is_same_v<IO,Reader>)s.shots.resize(count);
 for(auto&t:s.shots){io.F32(t.remaining);io.U8(t.stage);}
}
template<class IO>void IFVIronPuff942Fields41(IO&io,SourceIFVIronPuff942State41&s)
{
 io.Bool(s.ready);io.Bool(s.heartActive);io.F32(s.sniperCountdown);io.F32(s.pultCountdown);io.F32(s.pultRadians);io.F32(s.heartX);io.F32(s.heartY);
 io.U16(s.sniper.id);io.U32(s.sniper.token);io.U16(s.pult.id);io.U32(s.pult.token);io.U8(s.heartRow);io.I32(s.heartOrder);
 for(unsigned i=0;i<2;++i){auto&t=s.side[i];uint8_t phase=uint8_t(t.phase),previous=uint8_t(t.outgoing);
  io.Bool(t.ready);io.U8(phase);io.U32(t.loops);io.F32(t.seconds);io.Bool(t.shootQueued);io.Bool(t.blending);io.U8(previous);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U32(s.events[i]);
  if constexpr(std::is_same_v<IO,Reader>){t.phase=SourceAttackPhase41(phase);t.outgoing=SourceAttackPhase41(previous);}}
}
template<class IO>void LaserBallRegistry937Fields41(IO&io,SourceLaserBall937Registry41&s)
{
 io.U32(s.nextToken);if constexpr(std::is_same_v<IO,Writer>)if(s.objects.size()>UINT32_MAX){io.valid=false;return;}
 uint32_t count=uint32_t(s.objects.size());io.U32(count);if(!io.valid)return;
 if constexpr(std::is_same_v<IO,Reader>){if(count>io.b.Remaining()/9){io.valid=false;return;}s.objects.resize(count);}
 for(auto&v:s.objects){io.U32(v.key.id);io.U32(v.key.token);io.Bool(v.alive);if(v.alive){io.U8(v.row);io.F32(v.position[0]);io.F32(v.position[1]);for(auto&e:v.legEnd){io.F32(e[0]);io.F32(e[1]);}}else if constexpr(std::is_same_v<IO,Reader>){v.row=0;v.position={};v.legEnd={};}}
}
template<class IO>void LaserUmbrella937Fields41(IO&io,SourceLaserUmbrella937State41&s)
{
 io.Bool(s.ready);io.Bool(s.started);io.Bool(s.registered);io.Bool(s.shooting);io.U32(s.ball.id);io.U32(s.ball.token);io.F32(s.channelStart[0]);io.F32(s.channelStart[1]);for(auto&row:s.channelRows)io.U8(row);
 io.F32(s.recoverRemaining);io.F32(s.healRemaining);io.F32(s.explodeRemaining);
 auto&t=s.secondary;uint8_t phase=uint8_t(t.phase),previous=uint8_t(t.outgoing);
 io.Bool(t.ready);io.U8(phase);io.U32(t.loops);io.F32(t.seconds);io.Bool(t.shootQueued);io.Bool(t.blending);io.U8(previous);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U32(s.secondaryEvents);
 if constexpr(std::is_same_v<IO,Reader>){t.phase=SourceAttackPhase41(phase);t.outgoing=SourceAttackPhase41(previous);}
 io.U8(s.activeChannels);for(auto&e:s.end){io.F32(e[0]);io.F32(e[1]);}
}
template <typename IO> void Fields(IO& io, NativePlantData& v)
{
    io.U16(v.kind);
    if(FusionUsesSource41Plant(v.kind)&&v.kind==937)LaserUmbrella937Fields41(io,v.sourceLaserUmbrella937_41);else if(!SourceLaserUmbrella937Fresh41(v.sourceLaserUmbrella937_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==942)IFVIronPuff942Fields41(io,v.sourceIFVIronPuff942_41);else if(!SourceIFVIronPuff942Fresh41(v.sourceIFVIronPuff942_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==1487)for(auto&s:v.sourceBigSpikes1487_41){io.U16(s.target.id);io.U32(s.target.token);io.F32(s.x);io.F32(s.y);io.F32(s.localX);io.F32(s.localY);io.F32(s.recover);io.F32(s.elapsed);io.U8(s.row);io.Bool(s.created);io.Bool(s.attacking);io.Bool(s.hit);}
    if(FusionUsesSource41Plant(v.kind)&&v.kind==926)io.I32(v.sourceCattailLourCount926_41);else if(v.sourceCattailLourCount926_41)io.valid=false;if(FusionUsesSource41Plant(v.kind))io.I32(v.sourceShootingLevel41);else if(v.sourceShootingLevel41)io.valid=false; io.U16(v.firstParent); io.U16(v.secondParent); io.U16(v.packetId);
    io.U8(v.owner); io.U8(v.randomOrigin); io.I32(v.productionTicks); io.I32(v.pendingProductionTicks);
    io.U8(v.producerRewardFlags); io.U8(v.deathEventFlags);if(FusionUsesSource41Plant(v.kind)&&SourceContactMine41FuturePotato(v.kind))io.Bool(v.sourceMineExploded41);else if(v.sourceMineExploded41)io.valid=false;io.U8(v.crushFlags366);io.F32(v.crushShadowX366);io.F32(v.crushShadowY366);
    io.U8(v.damageStage);
    auto& doom=v.sourceDoomShooter41;io.Bool(doom.ready);io.F32(doom.countdown);io.F32(doom.interval);io.F32(doom.extraCountdown);io.F32(doom.parent.dreamTime);io.I32(doom.parent.onShootTimes);io.F32(doom.parent.fastShootTimer);io.Bool(doom.parent.fastShoot);if(!SourceDoomShooter41StateValid(doom))io.valid=false;
    io.Bool(v.sourceScaredyNutNear41);io.F32(v.sourceScaredyNutTime41);io.F32(v.sourceScaredyNutCooldown41);io.F32(v.sourceScaredyNutAction41);
    io.F32(v.sourceDoomScaredyCooldown41);io.F32(v.sourceBloverPulse41.countdown);io.U8(v.sourceBloverPulse41.pulses);io.Bool(v.sourceBloverPulse41.begun);if(v.kind==998)io.Bool(v.sourceHurricaneBlowed99841);else if(v.sourceHurricaneBlowed99841)io.valid=false;
if(FusionUsesSource41Plant(v.kind)&&SourceHypnoCattail993Kind41(v.kind)){HypnoCattailFields993_41(io,v.sourceHypnoCattail993_41);HypnoCattailRigFields993_41(io,v.sourceHypnoCattailRig993_41);}else if(!SourceHypnoCattail993Fresh41(v.sourceHypnoCattail993_41)||!SourceRigHistoryFresh41(v.sourceHypnoCattailRig993_41))io.valid=false;
if(v.kind==1244){io.U16(v.sourceCherryBlover1244_41.targetId);io.U32(v.sourceCherryBlover1244_41.targetToken);io.F32(v.sourceCherryBlover1244_41.headLocalX);io.F32(v.sourceCherryBlover1244_41.headLocalY);}
    auto& pot=v.sourceScaredyPot41;io.Bool(pot.ready);io.F32(pot.effect);io.F32(pot.timer);
    if(pot.recipients.size()>65535){io.valid=false;return;}uint16_t potRefs=uint16_t(pot.recipients.size());io.U16(potRefs);if(!io.valid)return;
    if constexpr(std::is_same_v<IO,Reader>){if(size_t(potRefs)>io.b.Remaining()/6){io.valid=false;return;}pot.recipients.resize(potRefs);}
    for(auto& ref:pot.recipients){io.U16(ref.id);io.U32(ref.token);}if(!SourceScaredyPot41StateValid(pot))io.valid=false;
    auto& spruce=v.sourceSpruce41;io.Bool(spruce.ready);io.U8(spruce.phase);io.F32(spruce.lotusRecoverRemaining);io.I32(spruce.magazine);io.F32(spruce.fillingRemaining);io.I32(spruce.thornsFromType);
    if(!SourceSpruce41StateValid(v.kind,spruce))io.valid=false;
    auto& sniper=v.sourceSniper41;
    io.F32(sniper.attackInterval);
    io.Bool(sniper.ready);io.Bool(sniper.crosshair);io.F32(sniper.countdown);io.F32(sniper.angleDegrees);io.F32(sniper.crosshairX);io.F32(sniper.crosshairY);io.I32(sniper.shots);io.I32(sniper.crosshairOrder);
    io.F32(sniper.parent.dreamTime);io.I32(sniper.parent.onShootTimes);io.F32(sniper.parent.fastShootTimer);io.Bool(sniper.parent.fastShoot);
    if(!SourceSniper41StateValid(sniper))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)){io.I32(v.sourceButterP41);io.Bool(v.sourceMelonSputter41);io.F32(v.sourcePotRootLift41);}
    else if(v.sourceButterP41!=4||v.sourceMelonSputter41||v.sourcePotRootLift41!=0)io.valid=false;
    io.F32(v.idleSeconds); io.F32(v.shootSeconds); io.F32(v.animationSpeed);io.F32(v.sourceIceShroomAttackSpeed41);
    io.U32(v.instanceToken);
    io.U32(v.batchShotCount); io.U16(v.batchRageTicks); io.U16(v.batchBagCount); io.U8(v.batchMode);
    if(v.kind==1064){io.F32(v.sourceThreeSpikeShootTimer41);io.F32(v.sourceThreeSpikeExtraTimer41);}
    if(FusionUsesSource41Plant(v.kind)&&v.kind==1500){auto&own=v.sourceMelonScaredy1500_41;io.Bool(own.scared);io.Bool(own.chargedShotPending);io.Bool(own.releasingCharge);io.Bool(own.chargeReady);io.F32(own.chargeTime);}
    if(!SourceMelonScaredy1500FieldsValid41(v.kind,FusionUsesSource41Plant(v.kind),v.sourceMelonScaredy1500_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&SourceCactus4Kind41(v.kind)){io.Bool(v.sourceCactus4_41.rise);if(v.kind==1079)io.Bool(v.sourceCactus4_41.lanternGlow);
        if(SourceUltimateCactus4Kind41(v.kind)){io.Bool(v.sourceCactus4_41.superQueued);io.I32(v.sourceCactus4_41.killCount);if(v.kind==1191)io.U8(v.sourceCactus4_41.doomFalseRemaining);}}
    if(!SourceCactus4_41FieldsValid(v.kind,FusionUsesSource41Plant(v.kind),v.sourceCactus4_41))io.valid=false;
    if(v.kind==1076){io.I32(v.sourceShooterGrowLevel1076_41);io.Bool(v.sourceShooterGrowQueued1076_41);}
    if(v.kind==996){io.I32(v.sourceThisCount996_41);io.I32(v.sourceCurrentCount996_41);io.I32(v.sourceRestCount996_41);}
    if(v.kind==42||v.kind==1467||v.kind==1469)io.F32(v.sourceSwordAttackRange41);
    if(v.kind==960){auto&sea=v.sourceSea960_41;io.Bool(sea.ready);io.U8(sea.status);io.Bool(sea.knockbackQueued);io.Bool(sea.stemWritten);io.F32(sea.stemLocalX);io.F32(sea.stemLocalY);io.U8(sea.stemSortingRow);
        const auto layer=[&](SourceAttackTimeline41&t,uint32_t&events){io.Bool(t.ready);uint8_t phase=uint8_t(t.phase);io.U8(phase);t.phase=SourceAttackPhase41(phase);io.U32(t.loops);io.F32(t.seconds);
            io.Bool(t.blending);uint8_t previous=uint8_t(t.outgoing);io.U8(previous);t.outgoing=SourceAttackPhase41(previous);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U32(events);};
        layer(sea.shoot2,sea.shoot2Events);layer(sea.knockback,sea.knockbackEvents);
        if(!FusionUsesSource41Plant(v.kind)||!SourceSea960_41ExactValid(sea))io.valid=false;
    }else if(!SourceSea960_41Fresh(v.sourceSea960_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&SourceSeaMine41Kind(v.kind)){
        auto&s=v.sourceSeaMine41;io.Bool(s.ready);io.I32(s.grow);io.F32(s.rootScale);io.F32(s.flashInterval);io.F32(s.flashTime);
    }
    if(!SourceSeaMine41FieldsValid(v.kind,FusionUsesSource41Plant(v.kind),v.sourceSeaMine41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==1007){
        auto&s=v.sourcePeaMine1007_41;io.Bool(s.ready);io.Bool(s.isAready);io.Bool(s.invincible);io.F32(s.flashInterval);io.F32(s.flashTime);
        auto&t=s.secondary;io.Bool(t.ready);uint8_t phase=uint8_t(t.phase);io.U8(phase);t.phase=SourceAttackPhase41(phase);io.U32(t.loops);io.F32(t.seconds);
        io.Bool(t.blending);uint8_t previous=uint8_t(t.outgoing);io.U8(previous);t.outgoing=SourceAttackPhase41(previous);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U32(s.secondaryEvents);
    }
    if(!SourcePeaMine1007FieldsValid41(v.kind,FusionUsesSource41Plant(v.kind),v.sourcePeaMine1007_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&SourceSquashTail4Kind41(v.kind)){auto&s=v.sourceSquashTail4_41;
        io.Bool(s.ready);io.Bool(s.jumping);io.Bool(s.moving);io.Bool(s.invincible);io.Bool(s.summoning);io.Bool(s.superQueued);io.U8(s.shootRound);io.U32(s.targetTick);
        io.F32(s.originalTargetX);io.F32(s.rootX);io.F32(s.rootY);io.F32(s.startX);io.F32(s.startY);io.F32(s.endX);io.F32(s.endY);io.F32(s.elapsed);io.F32(s.duration);}
    if(FusionUsesSource41Plant(v.kind)&&(v.kind==1502||v.kind==1503))for(auto&ref:v.sourceSquashTail4_41.shadows){io.U16(ref.id);io.U32(ref.token);}
    if(FusionUsesSource41Plant(v.kind)&&v.kind==1495){auto&s=v.sourceUmbrellaSquash1495_41;io.Bool(s.ready);io.Bool(s.blocking);io.Bool(s.blockQueued);io.Bool(s.exhaustQueued);io.Bool(s.squashReady);io.Bool(s.jumping);io.Bool(s.attackStarted);io.Bool(s.moving);io.Bool(s.attackPending);io.Bool(s.reparented);io.U8(s.blockCount);io.U8(s.row);io.U32(s.jumpTick);io.F32(s.elapsed);io.F32(s.duration);for(auto*point:{&s.root,&s.start,&s.end,&s.originalTarget}){io.F32(point->x);io.F32(point->y);io.F32(point->z);}for(auto&f:s.crownLocal)io.F32(f);FrozenList41(io,s.pending,65535,[&](auto&ref){io.U16(ref.id);io.U32(ref.token);});if(s.ready?!SourceUmbrellaSquash1495Valid41(s):!SourceUmbrellaSquash1495Fresh41(s))io.valid=false;}else if(!SourceUmbrellaSquash1495Fresh41(v.sourceUmbrellaSquash1495_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==1498){auto&s=v.sourceFumeSquash1498_41;io.Bool(s.ready);io.Bool(s.visible);io.Bool(s.queued);io.U8(s.phase);io.U8(s.row);io.U16(s.target.id);io.U32(s.target.token);io.F32(s.elapsed);io.F32(s.returnTime);for(auto*point:{&s.landing,&s.start[0],&s.start[1],&s.position[0],&s.position[1]}){io.F32(point->x);io.F32(point->y);io.F32(point->z);}auto&t=s.layer;io.Bool(t.ready);uint8_t phase=uint8_t(t.phase),outgoing=uint8_t(t.outgoing);io.U8(phase);t.phase=SourceAttackPhase41(phase);io.U32(t.loops);io.F32(t.seconds);io.Bool(t.blending);io.U8(outgoing);t.outgoing=SourceAttackPhase41(outgoing);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U32(s.events);if(s.ready?!SourceFumeSquash1498Valid41(s):!SourceFumeSquash1498Fresh41(s))io.valid=false;}else if(!SourceFumeSquash1498Fresh41(v.sourceFumeSquash1498_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==1370){auto&s=v.sourcePuffSquash1370_41;io.Bool(s.ready);io.Bool(s.back);io.Bool(s.colliderEnabled);io.U8(s.status);io.F32(s.timer);io.F32(s.moveSpeed);for(auto*point:{&s.root,&s.target,&s.origin}){io.F32(point->x);io.F32(point->y);io.F32(point->z);}if(s.ready?!SourcePuffSquash1370Valid41(s):!SourcePuffSquash1370Fresh41(s))io.valid=false;}else if(!SourcePuffSquash1370Fresh41(v.sourcePuffSquash1370_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==945){auto&s=v.sourcePortalNut945_41;io.Bool(s.ready);io.Bool(s.holeVision);io.Bool(s.autoMode);io.I32(s.loseShield);io.F32(s.blackHoleCD);io.U16(s.hole.id);io.U32(s.hole.token);if(s.hole.id){io.F32(s.centerX);io.F32(s.centerY);}else if(s.centerX||s.centerY)io.valid=false;FrozenList41(io,s.records,151,[&](auto&r){io.I32(r.health);io.I32(r.shield);});if(s.ready?!SourcePortalNut945Valid41(s):!SourcePortalNut945Fresh41(s))io.valid=false;}else if(!SourcePortalNut945Fresh41(v.sourcePortalNut945_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==1279){auto&s=v.sourceMagnetNut1279_41;io.Bool(s.ready);FrozenList41(io,s.bullets,65535,[&](auto&r){io.U16(r.id);io.U32(r.token);});FrozenList41(io,s.counts,65535,[&](auto&r){io.U16(r.kind);uint64_t raw=std::bit_cast<uint64_t>(r.count);uint32_t low=uint32_t(raw),high=uint32_t(raw>>32);io.U32(low);io.U32(high);r.count=std::bit_cast<int64_t>((uint64_t(high)<<32)|low);});if(s.ready?!SourceMagnetNut1279Valid41(s):!SourceMagnetNut1279Fresh41(s))io.valid=false;}else if(!SourceMagnetNut1279Fresh41(v.sourceMagnetNut1279_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==5008){auto&s=v.sourceMagnetNut5008_41;io.Bool(s.ready);io.Bool(s.jumping);io.Bool(s.launched);io.Bool(s.jumpQueued);io.Bool(s.collidersEnabled);io.U32(s.flight);FrozenList41(io,s.stored,10,[&](auto&r){io.U16(r.id);io.U32(r.token);});if(s.ready?!SourceMagnetNutState5008Valid41(s):!SourceMagnetNutState5008Fresh41(s))io.valid=false;}else if(!SourceMagnetNutState5008Fresh41(v.sourceMagnetNut5008_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==1494)io.Bool(v.sourceSquashTail4_41.ironAttackStarted1494_41);
    if(FusionUsesSource41Plant(v.kind)&&v.kind==248){auto&own=v.sourceSquashTail4_41;io.I32(own.squalourCount248_41);io.Bool(own.squalourHit248_41);io.Bool(own.squalourSkin248_41);}
    if(!SourceSquashTail4FieldsValid41(v.kind,FusionUsesSource41Plant(v.kind),v.sourceSquashTail4_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==1232){auto&s=v.sourceKelpMine1232_41;io.Bool(s.ready);io.Bool(s.isAready);io.Bool(s.invincible);io.Bool(s.flashPlayed);io.Bool(s.grabbing);io.F32(s.grabSeconds);io.F32(s.grabX);io.F32(s.grabY);io.U8(s.grabRow);}
    if(!SourceKelpMine1232FieldsValid41(v.kind,FusionUsesSource41Plant(v.kind),v.sourceKelpMine1232_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==1401){auto&s=v.sourcePotathisom41;io.Bool(s.ready);io.Bool(s.isAready);io.Bool(s.invincible);io.F32(s.flashInterval);io.F32(s.flashTime);}
    if(FusionUsesSource41Plant(v.kind)&&(v.kind==1364||v.kind==983)){
        auto&s=v.sourcePotathisom41;io.Bool(s.ready);io.Bool(s.isAready);io.Bool(s.invincible);io.F32(s.flashInterval);io.F32(s.flashTime);
        auto&t=s.flash;io.Bool(t.ready);uint8_t phase=uint8_t(t.phase);io.U8(phase);t.phase=SourceAttackPhase41(phase);io.U32(t.loops);io.F32(t.seconds);
        io.Bool(t.blending);uint8_t previous=uint8_t(t.outgoing);io.U8(previous);t.outgoing=SourceAttackPhase41(previous);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U32(s.flashEvents);
    }
    if(!SourcePotathisom41FieldsValid(v.kind,FusionUsesSource41Plant(v.kind),v.sourcePotathisom41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&SourceGrave41Kind(v.kind))io.F32(v.sourceGraveOffsetY41);
    if(!SourceGrave41OffsetValid(v.kind,FusionUsesSource41Plant(v.kind),v.sourceGraveOffsetY41))io.valid=false;
    if(v.kind==1416)io.F32(v.sourceThornsShulkAngle1416_41);
    if(v.kind==1471)io.F32(v.sourceHostSearch1471_41);
    if(FusionUsesSource41Plant(v.kind)){
        auto&sniper=v.sourceSniperLeaves41;
        if(v.kind==1272){io.I32(sniper.craze1272);io.F32(sniper.crazeTimer1272);}
        if(v.kind==1290)io.I32(sniper.shootCount1290);
        if(v.kind==309||v.kind==946){
            if(v.kind==309)io.Bool(sniper.superShoot309);else io.F32(sniper.angle946);
            auto&t=sniper.secondary;io.Bool(t.ready);uint8_t phase=uint8_t(t.phase);io.U8(phase);t.phase=SourceAttackPhase41(phase);io.U32(t.loops);io.F32(t.seconds);
            io.Bool(t.blending);uint8_t previous=uint8_t(t.outgoing);io.U8(previous);t.outgoing=SourceAttackPhase41(previous);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U32(sniper.secondaryEvents);
        }
    }
    if(FusionUsesSource41Plant(v.kind)){
        auto&tail=v.sourceDirectShooterTail8_41;
        if(SourceShield43Family41(v.kind))io.Bool(tail.shieldAwarded43);
        if(SourceDirectShooterTail8Kind41(v.kind)){
            auto&t=tail.secondary;io.Bool(t.ready);uint8_t phase=uint8_t(t.phase);io.U8(phase);t.phase=SourceAttackPhase41(phase);io.U32(t.loops);io.F32(t.seconds);
            io.Bool(t.blending);uint8_t previous=uint8_t(t.outgoing);io.U8(previous);t.outgoing=SourceAttackPhase41(previous);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U32(tail.secondaryEvents);
        }
    }
    if(FusionUsesSource41Plant(v.kind)&&v.kind==243){io.F32(v.sourceHamburger243_41.produceRemaining);io.F32(v.sourceHamburger243_41.producePending);}
    else if(!SourceHamburger243StateFresh41(v.sourceHamburger243_41))io.valid=false;
    if(!SourceHamburger243StateValid41(v.sourceHamburger243_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==312){
        auto&jala=v.sourceJalaGatling312_41;io.Bool(jala.dragon);io.F32(jala.backAlpha);auto&t=jala.secondary;
        io.Bool(t.ready);uint8_t phase=uint8_t(t.phase);io.U8(phase);t.phase=SourceAttackPhase41(phase);io.U32(t.loops);io.F32(t.seconds);
        io.Bool(t.blending);uint8_t previous=uint8_t(t.outgoing);io.U8(previous);t.outgoing=SourceAttackPhase41(previous);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U32(jala.secondaryEvents);
        if(t.ready?!SourceJalaGatling312SideValid41(jala):!SourceJalaGatling312Fresh41(jala))io.valid=false;
    }else if(!SourceJalaGatling312Fresh41(v.sourceJalaGatling312_41))io.valid=false;
    if(!SourceDirectShooterTail8FieldsValid41(v.kind,FusionUsesSource41Plant(v.kind),v.sourceDirectShooterTail8_41))io.valid=false;
    if(!SourceSniperLeaves41FieldsValid(v.kind,FusionUsesSource41Plant(v.kind),v.sourceSniperLeaves41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&(SourceTumble41Kind(v.kind)||v.kind==4000||v.kind==4001)){
        auto&s=v.sourcePlantwalker41;io.Bool(s.ready);io.Bool(s.startMove);io.Bool(s.signalUsed);io.Bool(s.iceFrozen);
        io.U8(s.towards);io.F32(s.rollSpeed);io.F32(s.worldX);io.F32(s.worldY);
        if(v.kind==4000||v.kind==4001){io.Bool(s.dying);io.I32(s.column);}
        if(!SourcePlantwalker41Valid(v.kind,s))io.valid=false;
    }else if(!SourcePlantwalker41Fresh(v.sourcePlantwalker41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==4001)io.Bool(v.sourceSnowBird4001Be41);
    else if(v.sourceSnowBird4001Be41)io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&SourcePeaPult41Kind(v.kind)){auto&s=v.sourcePeaPult41;io.Bool(s.attackInProgress);io.Bool(s.bouncing);io.Bool(s.headThrown);io.I32(s.airborneShots);}
    if(!SourcePeaPult41FieldsValid(v.kind,FusionUsesSource41Plant(v.kind),v.sourcePeaPult41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&SourcePeaPultCarry41Kind(v.kind)){auto&s=v.sourcePeaPultCarry41;io.I32(s.level);io.I32(s.lilyKind);io.Bool(s.imitatless);io.Bool(s.dieMeansLose);io.Bool(s.uncrashable);}
    else if(!SourcePeaPultCarryFresh41(v.sourcePeaPultCarry41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&SourceUltimateChomper41Kind(v.kind)){auto&s=v.sourceUltimateChomper41;io.Bool(s.eatRecover);io.Bool(s.undead);io.F32(s.undeadTimer);io.F32(s.undeadCD);io.F32(s.decayTimer);}
    if(!SourceUltimateChomper41FieldsValid(v.kind,FusionUsesSource41Plant(v.kind),v.sourceUltimateChomper41))io.valid=false;
    io.U16(v.waterTargetId); io.U32(v.waterTargetToken);
    io.U16(v.sourceFollowPlant41.id);io.U32(v.sourceFollowPlant41.token);
    if(v.kind==1151&&FusionUsesSource41Plant(1151)){io.U16(v.sourceMachineNutLinked1151_41.id);io.U32(v.sourceMachineNutLinked1151_41.token);}else if(v.sourceMachineNutLinked1151_41.id||v.sourceMachineNutLinked1151_41.token)io.valid=false;
    io.U16(v.sourceTargetPlant41.id);io.U32(v.sourceTargetPlant41.token);io.U16(v.sourceJalapuff41.id);io.U32(v.sourceJalapuff41.token);
    io.F32(v.sourceJalaPuffShield41.x);io.F32(v.sourceJalaPuffShield41.y);io.U8(v.sourceJalaPuffShield41.row);io.Bool(v.sourceJalaPuffShield41.bound);
    io.I32(v.sourceManualDisableCount41);if(v.sourceManualDisableCount41<0){io.valid=false;return;}
    if(v.disable363.size()>65535){io.valid=false;return;}
    uint16_t disableCount363=uint16_t(v.disable363.size());io.U16(disableCount363);
    if(!io.valid)return;
    if constexpr(std::is_same_v<IO,Reader>)
    {if(size_t(disableCount363)>io.b.Remaining()/2){io.valid=false;return;}v.disable363.resize(disableCount363);}
    for(auto& tick:v.disable363)io.U16(tick);
    if(!FusionPlantDisable363ViewValid(v.disable363))io.valid=false;
    io.Bool(v.ultimateMelonPot370);
    if(v.ultimateMelonPot370&&v.kind!=914)io.valid=false;
    io.I32(v.sourceSnapshotHealth41);io.I32(v.sourceSnapshotMaximum41);
    io.U16(v.sourceAbilityCooldown41);
    if(!NativePlantAbilityCooldown41Valid(v))io.valid=false;
    io.Bool(v.sourceTagsReady41);io.U32(v.sourceTags41);
    if(!NativePlantSourceTags41Valid(v))io.valid=false;
    io.F32(v.sourceCurseValue41);
    auto& damage=v.sourceDamage41;
    io.Bool(damage.ready);io.F32(damage.defence);io.I32(damage.shield);io.Bool(damage.undead);io.F32(damage.lastTakeDamageTime);
    io.F32(damage.flashCountDown);
    for(auto& timer:damage.timers)io.F32(timer);
    io.U8(damage.jigsawMask);io.Bool(damage.hasEffect101);io.F32(damage.effect101);
    io.F32(damage.fragileRemaining101);
    if(!NativePlantSourceDamage41Valid(v))io.valid=false;
    io.F32(v.sourceWetRemaining41);io.F32(v.sourceWetContribution41);io.F32(v.sourceAttackTickFraction41);
    if(FusionUsesSource41Plant(v.kind)&&v.kind==978)io.F32(v.sourcePotTailTimer978_41);else if(v.sourcePotTailTimer978_41!=0)io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==1202){io.U16(v.sourceLittleSquash1202_41.id);io.U32(v.sourceLittleSquash1202_41.token);}
    else if(v.sourceLittleSquash1202_41.id||v.sourceLittleSquash1202_41.token)io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&IsFusionSourcePuffKind(v.kind))io.U8(v.sourcePuffPlace41);else if(v.sourcePuffPlace41)io.valid=false;
    if(SourceKelpCore41Kind(v.kind)&&FusionUsesSource41Plant(v.kind)){
      auto&s=v.sourceKelpGrab41;auto&t=s.timeline;uint8_t phase=uint8_t(t.phase),outgoing=uint8_t(t.outgoing);
      io.Bool(t.ready);io.U8(phase);io.U32(t.loops);io.F32(t.seconds);io.Bool(t.shootQueued);io.Bool(t.nearZombie);io.Bool(t.shotConsumed);io.Bool(t.shoot2Queued);
      io.Bool(t.blending);io.U8(outgoing);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U32(s.events);io.F32(s.movingElapsed);io.F32(s.grabX);io.F32(s.grabY);
      if constexpr(std::is_same_v<IO,Reader>){t.phase=SourceAttackPhase41(phase);t.outgoing=SourceAttackPhase41(outgoing);}
      if(!SourceKelpGrab41Shape(s))io.valid=false;
    }else if(!SourceKelpGrab41Fresh(v.sourceKelpGrab41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==1240){auto&s=v.sourceThreeMine1240_41;auto&t=s.body;uint8_t phase=uint8_t(t.phase),outgoing=uint8_t(t.outgoing);
      io.Bool(t.ready);io.U8(phase);io.U32(t.loops);io.F32(t.seconds);io.Bool(t.shootQueued);io.Bool(t.nearZombie);io.Bool(t.shotConsumed);io.Bool(t.shoot2Queued);
      io.Bool(t.blending);io.U8(outgoing);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U32(s.events);io.Bool(s.invincible);
      if constexpr(std::is_same_v<IO,Reader>){t.phase=SourceAttackPhase41(phase);t.outgoing=SourceAttackPhase41(outgoing);}if(!SourceThreeMine1240Shape41(s))io.valid=false;
    }else if(!SourceThreeMine1240Fresh41(v.sourceThreeMine1240_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==1296){auto&s=v.sourceTreasureMine1296_41;auto&t=s.flash;uint8_t phase=uint8_t(t.phase),outgoing=uint8_t(t.outgoing);
      io.F32(s.timer);io.F32(s.flashTimer);io.I32(s.restPlant);io.Bool(t.ready);io.U8(phase);io.U32(t.loops);io.F32(t.seconds);io.Bool(t.shootQueued);io.Bool(t.nearZombie);io.Bool(t.shotConsumed);io.Bool(t.shoot2Queued);
      io.Bool(t.blending);io.U8(outgoing);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U32(s.flashEvents);
      if constexpr(std::is_same_v<IO,Reader>){t.phase=SourceAttackPhase41(phase);t.outgoing=SourceAttackPhase41(outgoing);}if(!SourceTreasure1296Shape41(s))io.valid=false;
    }else if(!SourceTreasure1296Fresh41(v.sourceTreasureMine1296_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==219){auto&s=v.sourceVector219_41;io.U16(s.corner.id);io.U32(s.corner.token);io.U8(s.facing);io.U8(s.startPhase);io.Bool(s.green);if(!SourceVector219Shape41(s))io.valid=false;}else if(!SourceVector219Fresh41(v.sourceVector219_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&SourceVisualPlantPair41Kind(v.kind)){auto&s=v.sourceVisualPlantPair41;if constexpr(std::is_same_v<IO,Reader>)s={};io.Bool(s.started);
      if(v.kind==217){io.I32(s.holographicType);if(s.holographicImages.size()>65535){io.valid=false;return;}uint16_t n=uint16_t(s.holographicImages.size());io.U16(n);if constexpr(std::is_same_v<IO,Reader>){if(size_t(n)>io.b.Remaining()/2){io.valid=false;return;}s.holographicImages.resize(n);}for(auto&k:s.holographicImages)io.U16(k);}
      else{io.F32(s.mixedElapsed);io.F32(s.centerX);io.F32(s.centerY);io.I32(s.column);io.I32(s.row);io.I32(s.result);if(s.materials.size()>65535){io.valid=false;return;}uint16_t n=uint16_t(s.materials.size());io.U16(n);if constexpr(std::is_same_v<IO,Reader>){if(size_t(n)>io.b.Remaining()/10){io.valid=false;return;}s.materials.resize(n);}for(auto&m:s.materials){io.U16(m.kind);io.F32(m.angle);io.F32(m.radius);}}
      if(!SourceVisualPlantPairShape41(v.kind,s))io.valid=false;
    }else if(!SourceVisualPlantPairFresh41(v.sourceVisualPlantPair41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&SourcePumpinerChest41Kind(v.kind)){auto&s=v.sourcePumpinerChest41;io.I32(s.maxGridCount);io.Bool(s.gambling);if(s.contains.size()>65535){io.valid=false;return;}uint16_t count=uint16_t(s.contains.size());io.U16(count);
      if constexpr(std::is_same_v<IO,Reader>){if(size_t(count)>io.b.Remaining()/2){io.valid=false;return;}s.contains.resize(count);}for(auto&kind:s.contains)io.U16(kind);
      if(v.kind==1410)FieldsSourcePumpinerDictionary41(io,s.local);else {io.F32(s.collectRemaining);io.I32(s.lastPlacedPlant);if(!SourcePumpinerDictionaryFresh41(s.local))io.valid=false;}
      if(!SourcePumpinerChestShape41(v.kind,s))io.valid=false;
    }else if(!SourcePumpinerChestFresh41(v.sourcePumpinerChest41))io.valid=false;
    FieldsSourcePlantAttack41<std::is_same_v<IO,Reader>>(io,v.sourceAttack41,v.kind==909||v.kind==311||v.kind==951||SourceSolarLunar41Kind(v.kind)||v.kind==1370||SourceSquashTail4Kind41(v.kind)||v.kind==1495||v.kind==953||v.kind==943||v.kind==940||v.kind==1417||v.kind==1458||v.kind==915||v.kind==964||v.kind==903||SourcePeaPult41Kind(v.kind)||v.kind==1500||SourceCactus4Kind41(v.kind)||v.kind==1175||v.kind==1347||v.kind==999||v.kind==1064||v.kind==42||v.kind==235||v.kind==1469||v.kind==960||v.kind==362||v.kind==1290||v.kind==309||v.kind==946||v.kind==356||v.kind==975||v.kind==1453);
    if(SourceCornUmbrella41SecondLayerKind(v.kind)){
      auto&layer=v.sourceCornUmbrellaLayer41;auto&t=layer.timeline;uint8_t phase=uint8_t(t.phase),outgoing=uint8_t(t.outgoing);uint16_t events=uint16_t(layer.events);
      if(layer.events>65535)io.valid=false;
      io.Bool(t.ready);io.U8(phase);io.U32(t.loops);io.F32(t.seconds);io.Bool(t.blending);io.U8(outgoing);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U16(events);
      if constexpr(std::is_same_v<IO,Reader>){t.phase=SourceAttackPhase41(phase);t.outgoing=SourceAttackPhase41(outgoing);layer.events=events;}
    }
    if(v.kind==915&&FusionUsesSource41Plant(915)){
      auto&layer=v.sourceCannon915Layer41;auto&t=layer.timeline;uint8_t phase=uint8_t(t.phase),outgoing=uint8_t(t.outgoing);uint16_t events=uint16_t(layer.events);
      if(layer.events>65535)io.valid=false;
      io.Bool(t.ready);io.U8(phase);io.U32(t.loops);io.F32(t.seconds);io.Bool(t.blending);io.U8(outgoing);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U16(events);
      if constexpr(std::is_same_v<IO,Reader>){t.phase=SourceAttackPhase41(phase);t.outgoing=SourceAttackPhase41(outgoing);layer.events=events;}
    }
    if(v.kind==910&&FusionUsesSource41Plant(910)){io.F32(v.sourceGloomRange910_41);}else if(v.sourceGloomRange910_41)io.valid=false;
    if(v.kind==909&&FusionUsesSource41Plant(909)){
      auto&layer=v.sourceUltimateStar909Summon41;auto&t=layer.timeline;uint8_t phase=uint8_t(t.phase),outgoing=uint8_t(t.outgoing);
      io.Bool(t.ready);io.U8(phase);io.U32(t.loops);io.F32(t.seconds);io.Bool(t.blending);io.U8(outgoing);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U32(layer.events);
      if constexpr(std::is_same_v<IO,Reader>){t.phase=SourceAttackPhase41(phase);t.outgoing=SourceAttackPhase41(outgoing);}
    }else if(!SourceUltimateStar909LayerFresh41(v.sourceUltimateStar909Summon41))io.valid=false;
    if(v.kind==311&&FusionUsesSource41Plant(311)){
      auto&layer=v.sourceHolyStar311Skill41;auto&t=layer.timeline;uint8_t phase=uint8_t(t.phase),outgoing=uint8_t(t.outgoing);
      io.Bool(t.ready);io.U8(phase);io.U32(t.loops);io.F32(t.seconds);io.Bool(t.blending);io.U8(outgoing);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U32(layer.events);
      if constexpr(std::is_same_v<IO,Reader>){t.phase=SourceAttackPhase41(phase);t.outgoing=SourceAttackPhase41(outgoing);}
    }else if(!SourceHolyStar311LayerFresh41(v.sourceHolyStar311Skill41))io.valid=false;
    if(SourceTower41Kind(v.kind)){auto&t=v.sourceTower41;io.U8(t.towards);io.U8(t.upgradeType);io.F32(t.basicDamage);io.F32(t.attackSpeed);io.F32(t.attackTimer);}
    if(v.kind==353||(FusionUsesSource41Plant(v.kind)&&(SourceWallNut41SpeedKind(v.kind)||SourceSquashRemainder41Kind(v.kind)||v.kind==1370)))io.F32(v.sourceTowerNutSpeed41);
    if(v.kind==969&&FusionUsesSource41Plant(969))io.F32(v.sourceNutCooldown969_41);
    if(v.kind==997&&FusionUsesSource41Plant(997)){io.F32(v.sourceHugeNutCooldown997_41);io.F32(v.sourceHugeNutTemper997_41);}
    if(v.kind==1417&&FusionUsesSource41Plant(1417)){auto&s=v.sourceCabbageCaltrop1417_41;io.I32(s.kind);io.I32(s.damage);}
    else if(v.sourceCabbageCaltrop1417_41!=SourceCabbageCaltrop1417Payload41{})io.valid=false;
    if(v.kind==1459&&FusionUsesSource41Plant(1459)){auto&s=v.sourcePuffChomper1459_41;io.F32(s.worldX);io.F32(s.worldY);}
    else if(v.sourcePuffChomper1459_41!=SourcePuffChomper1459_41State{})io.valid=false;
    if(v.kind==1293&&FusionUsesSource41Plant(1293)){auto&s=v.sourceSeaNut1293_41;io.F32(s.scaleRatio);io.F32(s.axisX);io.F32(s.axisY);}
    if(v.kind==1215&&FusionUsesSource41Plant(1215)){io.Bool(v.sourcePortalNutRevived1215_41);io.F32(v.sourcePortalNutInvuln1215_41);}
    if(v.kind==354){io.Bool(v.sourceTowerMineReady41);io.Bool(v.sourceTowerMineExploded41);}
    if(v.kind==354||v.kind==368)io.Bool(v.sourceTowerMineInvincible41);
    if(v.kind==356)io.Bool(v.sourceTowerChompCanChew41);
    if(v.kind==357)io.I32(v.sourceTowerPrismStage41);
    if(v.kind==368){io.F32(v.sourceTowerThreeTimer41);io.F32(v.sourceTowerThreeCooldown41);io.F32(v.sourceTowerThreeFade41);}
    if(FusionUsesSource41Plant(v.kind)){
      auto&a=v.sourceAbstract210_41;io.Bool(a.present);if(a.present){io.Bool(a.applied);io.I32(a.revision);for(auto&c:a.image)io.U8(c);for(auto&f:a.local)io.F32(f);}else if constexpr(std::is_same_v<IO,Reader>)a={};
      if(v.kind==210){auto side=[&](SourceAttackTimeline41&t){io.Bool(t.ready);uint8_t phase=uint8_t(t.phase),outgoing=uint8_t(t.outgoing);io.U8(phase);io.U32(t.loops);io.F32(t.seconds);io.Bool(t.shootQueued);io.Bool(t.blending);io.U8(outgoing);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);if constexpr(std::is_same_v<IO,Reader>){t.phase=SourceAttackPhase41(phase);t.outgoing=SourceAttackPhase41(outgoing);}};side(v.sourcePaintingLayers210_41.face);side(v.sourcePaintingLayers210_41.pen);}
    }
    if(!SourceAbstractPlantFields210_41(FusionUsesSource41Plant(v.kind),v.sourceAbstract210_41)||!SourcePaintingLayersFields210_41(v.kind,FusionUsesSource41Plant(v.kind),v.sourcePaintingLayers210_41))io.valid=false;
    auto& producer=v.sourceProducer41;io.Bool(producer.ready);io.F32(producer.remaining);io.F32(producer.interval);io.F32(producer.pending);io.F32(producer.changeRemaining);io.U8(producer.stage);
    if(producer.repairJobs.size()>65535){io.valid=false;return;}
    uint16_t repairJobs=uint16_t(producer.repairJobs.size());io.U16(repairJobs);if(!io.valid)return;
    if constexpr(std::is_same_v<IO,Reader>){if(size_t(repairJobs)>io.b.Remaining()/16){io.valid=false;return;}producer.repairJobs.resize(repairJobs);}
    for(auto& job:producer.repairJobs){
        if(job.recipients.size()>1024){io.valid=false;return;}uint16_t refs=uint16_t(job.recipients.size());io.U16(refs);if(!io.valid)return;
        if constexpr(std::is_same_v<IO,Reader>){if(refs>1024||size_t(refs)>io.b.Remaining()/6){io.valid=false;return;}job.recipients.resize(refs);}
        for(auto& ref:job.recipients){io.U16(ref.id);io.U32(ref.token);}
        io.U16(job.cursor);io.I32(job.remainingItems);io.F32(job.remaining);io.U32(job.initialNativeTick);
    }
    if(!SourceProducer41StateValid(v.kind,producer))io.valid=false;
    uint16_t rains=uint16_t(v.sourceFumeRain41.size());io.U16(rains);if constexpr(std::is_same_v<IO,Reader>)v.sourceFumeRain41.resize(rains);
    for(auto&s:v.sourceFumeRain41){io.F32(s.startX);io.F32(s.cloudY);io.I32(s.damage);io.U8(s.wave);io.U8(s.wait);}
    if(!SourceFumeRain41StateValid(v.kind,FusionUsesSource41Plant(v.kind),v.sourceFumeRain41))io.valid=false;
    io.F32(v.sourceStarGrowWait41);if(!std::isfinite(v.sourceStarGrowWait41)||(FusionUsesSource41Plant(v.kind)&&v.kind==1083?(v.sourceStarGrowWait41< -1||v.sourceStarGrowWait41>1.12f):v.sourceStarGrowWait41!=-1))io.valid=false;
    auto&chomper=v.sourceChomperDerived41;io.F32(chomper.digestInterval);io.F32(chomper.mineWait);io.F32(chomper.lanternWait);io.F32(chomper.growthWait);if(!SourceChomperDerived41StateValid(v.kind,FusionUsesSource41Plant(v.kind),chomper))io.valid=false;
    auto&group=v.sourceShooterGroup41;io.Bool(group.ready);io.Bool(group.shooting);io.Bool(group.queued);io.Bool(group.fuming);io.U8(group.scaredHeads);io.U8(group.burst);io.F32(group.seconds);io.F32(group.countdown);io.F32(group.shootSpeed);io.F32(group.selfSpeed);io.F32(group.burstWait);io.F32(group.burstX);io.F32(group.burstY);io.F32(group.edgeWait);
    io.F32(group.parent.dreamTime);io.I32(group.parent.onShootTimes);io.F32(group.parent.fastShootTimer);io.Bool(group.parent.fastShoot);
    if(group.delayedFumes.size()>65535){io.valid=false;return;}uint16_t fumes=uint16_t(group.delayedFumes.size());io.U16(fumes);if constexpr(std::is_same_v<IO,Reader>){if(size_t(fumes)>io.b.Remaining()/4){io.valid=false;return;}group.delayedFumes.resize(fumes);}for(auto&wait:group.delayedFumes)io.F32(wait);
    if(!SourceShooterGroup41StateValid(v.kind,FusionUsesSource41Plant(v.kind),group))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==313){auto&s=v.sourceBlackHoleTorch313_41;io.Bool(s.startPending);io.I32(s.lastFrame);io.I32(s.count);}else if(!SourceBlackHoleTorch313Fresh41(v.sourceBlackHoleTorch313_41))io.valid=false;
    if(SourceOrdinaryCurse3500Kind41(v.kind)&&FusionUsesSource41Plant(v.kind))io.Bool(v.sourceCurseStartPending3500_41);else if(v.sourceCurseStartPending3500_41)io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==956)io.Bool(v.sourceDeathChomperStartPending956_41);else if(v.sourceDeathChomperStartPending956_41)io.valid=false;
    auto& ultimate=v.sourceUltimateGatling41;io.Bool(ultimate.ready);
    if(FusionUsesSource41Plant(v.kind)&&v.kind==927){io.Bool(ultimate.started);io.Bool(ultimate.gun);io.F32(ultimate.rate);auto&t=ultimate.raised;uint8_t phase=uint8_t(t.phase),outgoing=uint8_t(t.outgoing);
      io.Bool(t.ready);io.U8(phase);io.U32(t.loops);io.F32(t.seconds);io.Bool(t.shootQueued);io.Bool(t.nearZombie);io.Bool(t.shotConsumed);io.Bool(t.shoot2Queued);io.Bool(t.blending);io.U8(outgoing);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U32(ultimate.raisedEvents);
      if constexpr(std::is_same_v<IO,Reader>){t.phase=SourceAttackPhase41(phase);t.outgoing=SourceAttackPhase41(outgoing);}}

    if(!SourceUltimateGatling41StateValid(v.kind,FusionUsesSource41Plant(v.kind),ultimate))io.valid=false;
    auto& attribute=v.sourceAttribute41;
    io.Bool(attribute.ready);io.F32(attribute.remaining);io.F32(attribute.maximum);io.F32(attribute.last);
    io.Bool(attribute.completionPending);io.U32(attribute.revision);io.I32(v.sourceAttributeCount41);if(FusionUsesSource41Plant(v.kind)&&v.kind==980)io.I32(v.sourceStoredDamage980_41);else if(v.sourceStoredDamage980_41)io.valid=false;if(FusionUsesSource41Plant(v.kind)&&v.kind==1150)io.I32(v.sourceGoldCaptured1150_41);else if(v.sourceGoldCaptured1150_41)io.valid=false;io.I32(v.sourcePlantStage41);io.Bool(v.sourceStarUp41);io.F32(v.sourceGoldSunflowerWait41);if(!std::isfinite(v.sourceGoldSunflowerWait41)||v.sourceGoldSunflowerWait41< -1||v.sourceGoldSunflowerWait41>.1f)io.valid=false;if(FusionUsesSource41Plant(v.kind)&&v.kind==940){io.Bool(v.sourceSpring940_41.chargeQueued);io.F32(v.sourceSpring940_41.aimX);io.F32(v.sourceSpring940_41.aimY);if(!SourceSpring940FieldsValid41(v.sourceSpring940_41))io.valid=false;}else if(!SourceSpring940Fresh41(v.sourceSpring940_41))io.valid=false;io.F32(v.sourceMelonFumeTimer41);if(!std::isfinite(v.sourceMelonFumeTimer41)||v.sourceMelonFumeTimer41<0||v.sourceMelonFumeTimer41>30||(((v.kind!=1196&&v.kind!=940)||!FusionUsesSource41Plant(v.kind))&&v.sourceMelonFumeTimer41!=0))io.valid=false;io.F32(v.sourceNutGrowth41);io.F32(v.sourcePotExtra41.iceElapsed);io.U16(v.sourcePotExtra41.bloverDelayTicks);io.Bool(v.sourcePotExtra41.hypnoAlternate);
    io.F32(v.sourcePotExtra41.fireCooldown);io.F32(v.sourcePotExtra41.dragonRecoveryCooldown);io.F32(v.sourcePotExtra41.dragonDamageCountdown);
    if(v.sourcePotExtra41.dragonRecipients.size()>65535){io.valid=false;return;}
    uint16_t dragonCount=uint16_t(v.sourcePotExtra41.dragonRecipients.size());io.U16(dragonCount);if(!io.valid)return;
    if constexpr(std::is_same_v<IO,Reader>){if(size_t(dragonCount)>io.b.Remaining()/12){io.valid=false;return;}v.sourcePotExtra41.dragonRecipients.resize(dragonCount);}
    for(auto& ref:v.sourcePotExtra41.dragonRecipients){io.U32(ref.uid);io.U32(ref.token);io.U16(ref.kind);io.U16(ref.netId);}
    io.F32(v.sourcePotExtra41.threeDamageCountdown);
    if(v.sourcePotExtra41.threeRecipients.size()>65535){io.valid=false;return;}
    uint16_t threeCount=uint16_t(v.sourcePotExtra41.threeRecipients.size());io.U16(threeCount);if(!io.valid)return;
    if constexpr(std::is_same_v<IO,Reader>){if(size_t(threeCount)>io.b.Remaining()/12){io.valid=false;return;}v.sourcePotExtra41.threeRecipients.resize(threeCount);}
    for(auto& ref:v.sourcePotExtra41.threeRecipients){io.U32(ref.uid);io.U32(ref.token);io.U16(ref.kind);io.U16(ref.netId);}
    if(!SourcePotExtra41StateValid(v.kind,FusionUsesSource41Plant(v.kind),v.sourcePotExtra41))io.valid=false;if(!std::isfinite(v.sourceNutGrowth41)||v.sourceNutGrowth41<0||v.sourceNutGrowth41>1.001f)io.valid=false;io.U8(v.sourceSeedEffectPhase41);if(v.sourceSeedEffectPhase41>1)io.valid=false;io.F32(v.sourceSkillRemaining41);if(!std::isfinite(v.sourceSkillRemaining41)||v.sourceSkillRemaining41<0)io.valid=false;io.I32(v.sourceCryo41);io.F32(v.sourceNutFlashInterval41);io.F32(v.sourceNutFlashElapsed41);
    if(FusionUsesSource41Plant(v.kind)&&(v.kind==1234||v.kind==5004)){io.F32(v.sourceFurnaceShootTimer1234_41);io.Bool(v.sourceFurnaceStartPending1234_41);}else if(v.sourceFurnaceShootTimer1234_41!=0||v.sourceFurnaceStartPending1234_41)io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==5004){
        auto&s=v.sourceUltimateFurnace5004_41;io.I32(s.essence);uint16_t count=0;
        if constexpr(std::is_same_v<IO,Writer>){if(s.waits.size()>65535){io.valid=false;return;}count=uint16_t(s.waits.size());}
        io.U16(count);if(!io.valid)return;
        if constexpr(std::is_same_v<IO,Reader>){if(size_t(count)>io.b.Remaining()/8){io.valid=false;return;}s.waits.resize(count);}
        for(auto&w:s.waits){io.F32(w.remaining);io.U32(w.registeredTick);}
    }
    if(!SourceUltimateFurnace5004FieldsValid41(v.kind,FusionUsesSource41Plant(v.kind),v.sourceUltimateFurnace5004_41))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==227)io.Bool(v.sourceDiamondStartPending22741);
    else if(v.sourceDiamondStartPending22741)io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&SourcePresentGift41Kind(v.kind)){io.Bool(v.sourcePresentStartPending41);if(v.kind==256){io.Bool(v.sourcePresent25641.buff);io.I32(v.sourcePresent25641.minCost);io.Bool(v.sourcePresent25641.ulti);}else io.F32(v.sourceLuckyDelay22941);}
    if(!SourcePresentGiftFields41Valid(v.kind,FusionUsesSource41Plant(v.kind),v.sourcePresent25641,v.sourcePresentStartPending41,v.sourceLuckyDelay22941))io.valid=false;
    if(FusionUsesSource41Plant(v.kind)&&v.kind==220){auto&s=v.sourceGoldScaryPot22041;io.Bool(s.ulti);uint16_t count=0;if constexpr(std::is_same_v<IO,Writer>){if(s.storedPlants.size()>65535){io.valid=false;return;}count=uint16_t(s.storedPlants.size());}io.U16(count);if(!io.valid)return;if constexpr(std::is_same_v<IO,Reader>){if(size_t(count)>io.b.Remaining()/2){io.valid=false;return;}s.storedPlants.resize(count);}for(auto&kind:s.storedPlants)io.U16(kind);}
    if(!SourceGoldScaryPot220Fields41(v.kind,FusionUsesSource41Plant(v.kind),v.sourceGoldScaryPot22041))io.valid=false;
    if(v.kind==961){io.U16(v.sourceIfvWingman961_41.id);io.U32(v.sourceIfvWingman961_41.token);io.Bool(v.sourceIfvStartPending961_41);}
    auto& furnace=v.sourceFurnace41;
    io.I32(furnace.consumedIngredient);io.Bool(furnace.awardActive);io.F32(furnace.awardElapsed);io.U32(furnace.awardInitialNativeTick);
    if(!NativePlantSourceAttribute41Valid(v))io.valid=false;
    auto& torch=v.sourceTorchFume41;io.Bool(torch.trigger);io.U8(torch.phase);io.F32(torch.seconds);
    uint16_t pulses=uint16_t(torch.pending.size());io.U16(pulses);if constexpr(std::is_same_v<IO,Reader>)torch.pending.resize(pulses);
    for(auto&pulse:torch.pending){io.F32(pulse.elapsed);io.U8(pulse.event);}if(!SourceTorchFume41StateValid(FusionUsesSource41Plant(v.kind)?v.kind:0,torch))io.valid=false;
    auto& scared=v.sourceScaredy41;io.Bool(scared.ready);io.Bool(scared.queued);io.Bool(scared.shot);io.Bool(scared.empowered);io.U8(scared.phase);
    io.F32(scared.countdown);io.F32(scared.seconds);io.F32(scared.fade);io.F32(scared.scaredSeconds);io.F32(scared.interval);io.F32(scared.parent.dreamTime);io.I32(scared.parent.onShootTimes);io.F32(scared.parent.fastShootTimer);io.Bool(scared.parent.fastShoot);
    if(!SourceScaredy41StateValid(FusionUsesSource41Plant(v.kind)?v.kind:0,scared))io.valid=false;
    if(v.kind==957)
    {
        auto& winter=v.sourceWinterMelon95741;
        io.Bool(winter.ready);io.Bool(winter.shooting);io.Bool(winter.summoning);io.Bool(winter.summonQueued);
        uint8_t phase=uint8_t(winter.phase);io.U8(phase);winter.phase=SourceWinterMelon957Phase(phase);
        io.F32(winter.seconds);io.F32(winter.countdown);io.Bool(winter.blending);
        uint8_t outgoing=uint8_t(winter.outgoing);io.U8(outgoing);winter.outgoing=SourceWinterMelon957Phase(outgoing);
        io.F32(winter.outgoingSeconds);io.F32(winter.fadeElapsed);io.F32(winter.fadeDuration);
        io.F32(winter.parent.dreamTime);io.I32(winter.parent.onShootTimes);io.F32(winter.parent.fastShootTimer);io.Bool(winter.parent.fastShoot);
    }
    if(!SourceWinterMelon957Valid(v.sourceWinterMelon95741)||
       ((!FusionUsesSource41Plant(v.kind)||v.kind!=957)&&!SourceWinterMelon957Fresh(v.sourceWinterMelon95741)))io.valid=false;
    if(v.kind==1208)
    {
        auto& portal=v.sourcePortalPea41;
        io.Bool(portal.ready);io.Bool(portal.queued);io.Bool(portal.shooting);io.Bool(portal.outgoingShooting);
        io.F32(portal.seconds);io.F32(portal.outgoingSeconds);io.F32(portal.fadeRemaining);io.F32(portal.countdown);
        io.F32(portal.parent.dreamTime);io.I32(portal.parent.onShootTimes);io.F32(portal.parent.fastShootTimer);io.Bool(portal.parent.fastShoot);
    }
    if(!SourcePortalPea41Valid(v.sourcePortalPea41)||
       ((!FusionUsesSource41Plant(v.kind)||v.kind!=1208)&&v.sourcePortalPea41.ready))io.valid=false;
    if(SourceLichen41Kind(v.kind))
    {
        auto& lichen=v.sourceLichen41;io.Bool(lichen.ready);io.Bool(lichen.shooting);io.F32(lichen.seconds);
        if(lichen.targets.size()>1024){io.valid=false;return;}
        uint16_t targets=uint16_t(lichen.targets.size());io.U16(targets);if(!io.valid)return;
        if constexpr(std::is_same_v<IO,Reader>){if(targets>1024||size_t(targets)>io.b.Remaining()/6){io.valid=false;return;}lichen.targets.resize(targets);}
        for(auto&target:lichen.targets){io.U16(target.id);io.U32(target.token);}
        if(SourceLichen41BladeKind(v.kind)){io.Bool(lichen.bladeDrawn);io.Bool(lichen.drawYieldPending);io.I32(lichen.drawYieldStarted);}
    }
    if(!SourceLichen41KindStateValid(v.kind,v.sourceLichen41)||
       ((!FusionUsesSource41Plant(v.kind)||!SourceLichen41Kind(v.kind))&&v.sourceLichen41.ready))io.valid=false;
    if(v.kind==1327)io.F32(v.sourcePumpkinSupplyTimer41);
    if(!SourcePumpkinSupplyTimer41Valid(v.kind,FusionUsesSource41Plant(v.kind),v.sourcePumpkinSupplyTimer41))io.valid=false;
    if(v.kind==967)io.F32(v.sourceHypnoPumpkinTimer41);
    if(v.kind==1238||v.kind==1232)io.F32(v.sourceWaterSpeed4_41);
    if(v.kind==985||v.kind==1407||v.kind==1271||v.kind==1423||v.kind==1432||v.kind==1471)io.F32(v.sourceGatlingTimer41);
    if(v.kind==1271){io.F32(v.sourceSideOutgoing1271_41);io.F32(v.sourceSideFade1271_41);}
    if(!std::isfinite(v.sourceHypnoPumpkinTimer41)||v.sourceHypnoPumpkinTimer41<0||v.sourceHypnoPumpkinTimer41>15||
       ((!FusionUsesSource41Plant(v.kind)||v.kind!=967)&&v.sourceHypnoPumpkinTimer41!=0))io.valid=false;
    if(v.kind==1375)
    {auto& ice=v.sourceIceCabbage41;io.U8(ice.phase);io.F32(ice.elapsed);io.F32(ice.restoreSpeed);io.F32(ice.remaining);io.I32(ice.startedNativeTick);}
    if(!SourceIceCabbage41Valid(v.sourceIceCabbage41)||
       ((!FusionUsesSource41Plant(v.kind)||v.kind!=1375)&&v.sourceIceCabbage41.phase))io.valid=false;
    // Cross-field validation must observe the complete decoded Plant record.
    if(!NativeSnapshotPlantSourceAttack41Valid(v))io.valid=false;
}
template <typename IO> void Fields(IO& io, NativeProjectileData& v)
{
    io.U16(v.kind); io.I32(v.damage); io.I32(v.sunOnHit); io.U8(v.specialType);
    io.U8(v.fireState); io.U16(v.lastTorchId); io.U32(v.lastTorchToken);
    io.Bool(v.melonEnhanced); io.U8(v.effectVariant);
    io.Bool(v.isZombieBullet); io.Bool(v.hitLatched); io.Bool(v.umbrellaed);
    io.Bool(v.goldAttracted);
    io.I32(v.sourceUnmodifiedDamage369);
    io.I32(v.sourceSteelAttack370);io.F32(v.sourceSteelFactor370);io.U8(v.sourceSteelHits370);
    io.Bool(v.sourceShootByZombie41); // FNS proposal: one canonical byte; Root bumps identity jointly.
    io.I32(v.sourcePeaFumeBaseDamage41);io.U32(v.sourcePeaFumeBoosts41);
    io.Bool(v.sourceRevision41);
    if(v.sourceRevision41&&v.kind==91)io.F32(v.sourceLourTimer926_41);else if(v.sourceLourTimer926_41)io.valid=false;if(v.sourceRevision41){io.U16(v.sourceBlackHole41.id);io.U32(v.sourceBlackHole41.token);}else if(v.sourceBlackHole41.id||v.sourceBlackHole41.token)io.valid=false;if(v.sourceRevision41)io.Bool(v.sourceBlocked41);else if(v.sourceBlocked41)io.valid=false;if(v.sourceRevision41&&v.kind==267){auto&s=v.sourcePeaPultReceiver267_41;io.U16(s.plant.id);io.U32(s.plant.token);io.F32(s.x);io.F32(s.y);io.F32(s.remaining);io.Bool(s.active);}
    if(!SourcePeaPultReceiverValid267_41(v.sourceRevision41,v.kind,v.sourcePeaPultReceiver267_41))io.valid=false;
    if(v.sourceRevision41&&v.kind==266)io.Bool(v.sourcePeaCabbageBounced41);else if(v.sourcePeaCabbageBounced41)io.valid=false;if(v.sourceRevision41&&(v.kind==268||v.kind==265||v.kind==267)){io.F32(v.sourcePultSprite41.x);io.F32(v.sourcePultSprite41.y);io.F32(v.sourcePultSprite41.angle);}else if(!SourcePultSpriteFresh41(v.sourcePultSprite41))io.valid=false;if(v.sourceRevision41&&(v.kind==100||v.kind==102))io.Bool(v.sourceCactusFromPlant41);else if(v.sourceCactusFromPlant41)io.valid=false;io.Bool(v.sourceCapturedAttack41);io.I32(v.sourcePierceMaxHits41);io.I32(v.sourceFromType41);io.U16(v.sourceParentId41);io.U32(v.sourceParentToken41);io.U8(v.sourceMovingWay41);io.U8(v.sourceBulletStatus41);if(v.sourceRevision41&&(v.kind==111||v.kind==141||v.kind==222))io.I32(v.sourceShootingLevel111_41);else if(v.sourceShootingLevel111_41)io.valid=false;if(v.sourceRevision41&&(v.sourceMovingWay41==8||NativeSourceProjectilePhysicalMode41(v))){io.U16(v.sourceTargetPlant41.id);io.U32(v.sourceTargetPlant41.token);}else if(v.sourceTargetPlant41.id||v.sourceTargetPlant41.token)io.valid=false;
    io.U32(v.sourceNativeAge41);io.U32(v.sourceExistAnchorAge41);io.F32(v.sourceExistBaseSeconds41);
    if(v.sourceRevision41&&SourceActualBulletClass41(v.kind)&&!FusionStar269ProjectileClass(v.kind))io.F32(v.sourceBaseAngle41);else if(v.sourceBaseAngle41!=0)io.valid=false;
    io.F32(v.sourceNormalSpeed41);
    if(v.kind==3||(v.sourceRevision41&&v.kind==145))io.U8(v.sourceRogueStatus41);
    io.F32(v.sourceTrackSpeed41);
    if(v.sourceRevision41&&SourceCannonPosition41Kind(v.kind)){io.F32(v.sourceCannonPos41[0]);io.F32(v.sourceCannonPos41[1]);}
    else if(v.sourceCannonPos41[0]!=0||v.sourceCannonPos41[1]!=0)io.valid=false;
    if(!SourceCannonPosition41Valid(v.sourceRevision41,v.kind,v.sourceCannonPos41))io.valid=false;
    io.I32(v.sourceAttributeCount41);
    if(NativeProjectileHasSourceTarget41Fields(v)){io.U16(v.sourceTargetId41);io.U32(v.sourceTargetToken41);}
    io.F32(v.sourceProjectileScale41);
    if(v.sourceRevision41&&SourceUltimateLunarStar41(v.kind)){auto&s=v.sourceLunarStarMotion41;io.U8(s.phase);io.F32(s.centerX);io.F32(s.centerY);io.F32(s.angle);io.F32(s.radius);io.F32(v.sourceLunarStarDamageTimer41);}
    if(!SourceLunarStarMotion41Valid(v.kind,v.sourceRevision41,v.sourceLunarStarMotion41,v.sourceLunarStarDamageTimer41))io.valid=false;
    if(v.sourceRevision41&&SourceSuperMelonButterPKind41(v.kind))io.I32(v.sourceMelonButterP41);else if(v.sourceMelonButterP41)io.valid=false;
    if(!NativeProjectileSource41FieldsValid(v))io.valid=false;
}

template <typename IO> void Fields(IO& io, NativeZombieColdData& v)
{ io.I32(v.level); io.I32(v.threshold); io.I32(v.chilledTicks); io.I32(v.frozenTicks); }
template <typename IO> void Fields(IO& io, NativeZombieButterData& v)
{ io.I32(v.ticks); io.Bool(v.visible); }
template <typename IO> void Fields(IO& io, NativeZombieActionData& v)
{
    io.Bool(v.sourceGold41);io.Bool(v.sourceGoldDropCommitted41);io.F32(v.sourceGoldCurseRemaining41);io.I32(v.sourceGoldCurseReward41);io.I32(v.sourceSuperHypnoTransformAnchorAge41);
    io.F32(v.sourceSeaMarkRemaining41);
    io.U8(v.colorMask); io.F32(v.scale); io.Bool(v.doomOnDeath); io.Bool(v.garlicDoom41); io.Bool(v.jalaedOnDeath);
    io.I32(v.poisonLevel); io.I32(v.poisonTicks); io.I32(v.poisonDamageTicks);
    io.I32(v.waterGrapTicks); io.I32(v.waterGrapCount);
    io.Bool(v.poisonSource41);io.F32(v.poisonRemaining41);io.F32(v.poisonPulseRemaining41);
    io.Bool(v.sourceUltiEmbered41);io.Bool(v.sourceEmberActive41);io.F32(v.sourceEmberRemaining41);io.Bool(v.sourceIsSmall41);io.F32(v.sourceSmallFactor41);
    io.Bool(v.launch41.active);io.F32(v.launch41.height);io.F32(v.launch41.velocity);io.F32(v.launch41.baseAltitude);
    if(!NativeZombieAction41FieldsValid(v))io.valid=false;
}

template <typename IO> void Fields(IO& io,FusionNightZombie281View& v)
{
    uint8_t phase=static_cast<uint8_t>(v.phase),outgoing=static_cast<uint8_t>(v.outgoing);
    uint8_t flags=uint8_t(v.lookBack)|(uint8_t(v.moonWalkFinished)<<1)|(uint8_t(v.canAttack)<<2)|(uint8_t(v.loseDancer)<<3);
    io.U8(phase);io.U8(flags);io.U8(outgoing);
    if(flags&0xf0)io.valid=false;
    v.phase=static_cast<FusionNightZombie281Phase>(phase);v.outgoing=static_cast<FusionNightZombie281Phase>(outgoing);
    v.lookBack=bool(flags&1);v.moonWalkFinished=bool(flags&2);v.canAttack=bool(flags&4);v.loseDancer=bool(flags&8);
    io.F32(v.outgoingSourceSeconds);io.F32(v.transitionElapsed);io.F32(v.transitionTotal);
}

template <typename IO> void Fields(IO& io,FusionJackbox300View& v)
{
    uint8_t phase=static_cast<uint8_t>(v.phase),outgoing=static_cast<uint8_t>(v.outgoing);
    uint8_t flags=uint8_t(v.boxPresent)|(uint8_t(v.popTriggered)<<1)|(uint8_t(v.audioPlaying)<<2);
    io.U8(phase);io.U8(outgoing);io.U8(flags);
    if(flags&0xf8)io.valid=false;
    v.phase=static_cast<FusionJackbox300Phase>(phase);v.outgoing=static_cast<FusionJackbox300Phase>(outgoing);
    v.boxPresent=bool(flags&1);v.popTriggered=bool(flags&2);v.audioPlaying=bool(flags&4);
    io.F32(v.countdown);io.F32(v.originalCountdown);io.F32(v.outgoingSeconds);
    io.F32(v.transitionElapsed);io.F32(v.transitionTotal);
}

template <typename IO> void Fields(IO& io,FusionTrainingDummy54View& v)
{
    const auto signed64=[&](int64_t& value){
        const auto bits=std::bit_cast<uint64_t>(value);uint32_t low=uint32_t(bits),high=uint32_t(bits>>32);
        io.U32(low);io.U32(high);value=std::bit_cast<int64_t>((uint64_t(high)<<32)|low);
    };
    signed64(v.lastDamage);signed64(v.totalDamage);io.F32(v.average10SecDps);
    if(!FusionTrainingDummy54ViewValid(v))io.valid=false;
}
template<class IO>void Fields(IO&io,SourceStorm339State41&s)
{
 io.U8(s.skill);io.U8(s.homeRow);io.U8(s.tridentRow);io.U8(s.rushStep);
 io.Bool(s.ready);io.Bool(s.dead);io.Bool(s.eventHandled);io.Bool(s.throwRecovered);io.Bool(s.tridentLanded);io.Bool(s.weaponVisible);io.Bool(s.thrownPresent);
 for(auto*p:{&s.stateTime,&s.summonTime,&s.groundTime,&s.damageTime,&s.afterimageTime,&s.flightDuration,&s.pickupTime,&s.ballAge,&s.ballFadeTime})io.F32(*p);
 for(auto*p:{&s.home,&s.trident,&s.flightStart,&s.moveStart,&s.moveEnd,&s.flightTipOffset,&s.pickupStart,&s.weapon}){io.F32(p->x);io.F32(p->y);}
 for(auto*q:{&s.flightRotation,&s.landingRotation,&s.pickupRotation,&s.weaponRotation}){io.F32(q->x);io.F32(q->y);io.F32(q->z);io.F32(q->w);}
 io.U16(s.lightningTarget);io.U32(s.lightningTargetToken);if(!SourceStorm339State41Valid(s))io.valid=false;
}
template <typename IO> void Fields(IO& io, NativeSourceZombieData& v)
{
    io.U16(v.kind); io.U32(v.instanceToken);if(FusionUsesSource41Zombie(v.kind)&&v.kind==228)io.Bool(v.sourceSnowBoss22841);else if(v.sourceSnowBoss22841)io.valid=false;io.U8(v.sourceBaseStatus41);io.Bool(v.sourceColliderEnabled41);io.U8(v.sourceArmedEye23341);io.U8(v.sourceGoldGarg241Flags);io.U8(v.sourceDrownGargWeapons41);io.F32(v.originSpeed);if(FusionUsesSource41Zombie(v.kind))io.F32(v.sourceButterSpeed41);else if(v.sourceButterSpeed41!=1.f)io.valid=false;if(!SourceButterSpeed41Valid(FusionUsesSource41Zombie(v.kind),v.sourceButterSpeed41))io.valid=false;io.F32(v.sourceHoleSpeed41);if(!SourceHoleSpeed41Valid(FusionUsesSource41Zombie(v.kind),v.sourceHoleSpeed41))io.valid=false;io.I32(v.sourceRead41);io.I32(v.sourceVoodooType24741);if(FusionUsesSource41Zombie(v.kind)&&v.kind==247)io.F32(v.sourceVoodooRate24741);else if(v.sourceVoodooRate24741!=1.f)io.valid=false;io.F32(v.health);io.Bool(v.sourceLostBroken41);io.Bool(v.sourceCurse13);
    auto&timeBomb=v.sourceTimeBomb41;io.Bool(timeBomb.present);io.F32(timeBomb.seconds);io.F32(timeBomb.offsetX);io.F32(timeBomb.offsetY);io.I32(timeBomb.damage);io.I32(timeBomb.report);if(timeBomb.present){io.F32(timeBomb.chargeSeconds);io.F32(timeBomb.basis0);io.F32(timeBomb.basis1);io.F32(timeBomb.basis2);io.F32(timeBomb.basis3);}else{timeBomb.chargeSeconds=-1;timeBomb.basis0=timeBomb.basis3=1;timeBomb.basis1=timeBomb.basis2=0;}if(!SourceTimeBomb41Valid(timeBomb)||(timeBomb.report!=-1&&!FusionFindPlant(timeBomb.report)))io.valid=false;
    if(v.sourceBallistaBombs41.size()>65535){io.valid=false;return;}
    uint16_t bombs=uint16_t(v.sourceBallistaBombs41.size());io.U16(bombs);if(!io.valid)return;
    if constexpr(std::is_same_v<IO,Reader>){if(size_t(bombs)>io.b.Remaining()/14){io.valid=false;return;}v.sourceBallistaBombs41.resize(bombs);}
    for(auto&bomb:v.sourceBallistaBombs41){io.F32(bomb.remaining);io.I32(bomb.raw);io.I32(bomb.report);io.U16(bomb.particle);
        if(!SourceBallistaBomb41Valid(bomb)||(bomb.report!=-1&&!FusionFindPlant(bomb.report)))io.valid=false;}
    auto&water=v.sourceWaterSpray41;io.Bool(water.present);io.Bool(water.active);io.F32(water.liveRemaining);io.F32(water.coolRemaining);
    if(!SourceWaterSpray41Valid(water))io.valid=false;
    auto&portal=v.sourcePortal41;io.Bool(portal.present);io.F32(portal.elapsed);io.F32(portal.remaining);if(!SourcePortalEffect41Valid(portal))io.valid=false;
    if(v.sourceBlows41.size()>65535){io.valid=false;return;}
    uint16_t blows=uint16_t(v.sourceBlows41.size());io.U16(blows);if(!io.valid)return;
    if constexpr(std::is_same_v<IO,Reader>){if(size_t(blows)>io.b.Remaining()/13){io.valid=false;return;}v.sourceBlows41.resize(blows);}
    for(auto& blow:v.sourceBlows41){io.F32(blow.elapsed);io.F32(blow.vision);io.F32(blow.force);io.U8(blow.mode);if(!SourceBlow41StateValid(blow))io.valid=false;}

    uint8_t entity = static_cast<uint8_t>(v.targetEntity); io.U8(entity);
    v.targetEntity = static_cast<NativeZombieTargetEntity>(entity);
    io.U16(v.targetId); io.U32(v.targetGeneration);
    io.U16(v.sourceParentId);io.U32(v.sourceParentToken);io.Bool(v.dieWithParent);io.U8(v.firstArmorStage);
    io.U8(v.sourcePaperArmor41);io.U8(v.sourcePaperShieldStage41);
    io.U8(v.paperShootTicks);io.U8(v.paperShootEvent);
    auto& head=v.paperHead;
    io.Bool(head.mPresent);io.Bool(head.mDead);io.U16(head.mFrameStart);io.U16(head.mFrameCount);
    io.F32(head.mAnimTime);io.F32(head.mAnimRate);io.U8(head.mLoopType);io.U8(head.mLoopCount);
    io.F32(v.projectileVx60);io.F32(v.projectileVy60);io.F32(v.projectileAx60);io.F32(v.projectileAy60);io.F32(v.projectileAngle60);
    io.U8(v.submarinePhase313);io.F32(v.submarineShootSeconds313);io.Bool(v.submarineShooting313);
    io.F32(v.submarineShootSeconds311);io.Bool(v.submarineShooting311);
    io.Bool(v.vehicleStopped);io.Bool(v.sourcePaperReturning59);io.Bool(v.sourceSpeedAura41);io.U8(v.sourceTowards41);if(FusionUsesSource41Zombie(v.kind)){io.U16(v.sourceTargetCorner219_41.id);io.U32(v.sourceTargetCorner219_41.token);}else if(v.sourceTargetCorner219_41.id||v.sourceTargetCorner219_41.token)io.valid=false;
    io.Bool(v.beforeDying);io.Bool(v.sourceLoveEffect41);io.U8(v.sourceFireFlyCount41);
    if(FusionUsesSource41Zombie(v.kind)&&v.kind!=94&&v.kind!=132&&v.kind!=220&&v.kind!=241&&v.kind!=249)io.I32(v.sourceBaseAttackDamage41);else if(v.sourceBaseAttackDamage41!=50)io.valid=false;
    io.I32(v.sourceLevel41);io.I32(v.sourceStatusLevel);io.I32(v.sourceKelpTimes41);io.F32(v.sourceKelpRemaining41);io.F32(v.sourceAirCrashCount41);io.I32(v.sourceEndoflameBlocks41);if(v.kind==261)io.Bool(v.sourceJacksonHeadFlip26141);if(v.kind==53)io.Bool(v.sourceDisablePlant53Stopped41);if(v.kind==339)Fields(io,v.sourceStorm33941);
    uint8_t layer=static_cast<uint8_t>(v.collisionLayer41);io.U8(layer);v.collisionLayer41=static_cast<MiasmaSourceLayer41>(layer);if(!MiasmaSourceLayerValid41(v.collisionLayer41))io.valid=false;
    io.U8(v.sourceFirstArmorType41);io.U8(v.sourceSecondArmorType41);
    io.Bool(v.sourceFirstArmorPresent41);io.Bool(v.sourceSecondArmorPresent41);
    if(v.sourceFirstArmorType41>10||v.sourceSecondArmorType41>6)io.valid=false;
    io.F32(v.sourceTakeDamageMultiplier41);io.F32(v.sourceFragileValue41);io.F32(v.sourceArmor41);io.F32(v.sourceHypnoArmor41);if(!std::isfinite(v.sourceHypnoArmor41)||(!FusionUsesSource41Zombie(v.kind)&&v.sourceHypnoArmor41!=0))io.valid=false;
    io.F32(v.sourceLevitationArmor41);if(!std::isfinite(v.sourceLevitationArmor41)||(!FusionUsesSource41Zombie(v.kind)&&v.sourceLevitationArmor41!=0))io.valid=false;
    io.Bool(v.sourceFragile41);io.Bool(v.sourceFlyArmor41);
    if(v.kind==54)Fields(io,v.sourceTrainingDummy54);
    if(!LawnFusionGenerated41::SourceDamage41MutableFactsValid({v.sourceTakeDamageMultiplier41,v.sourceFragileValue41,v.sourceArmor41,v.sourceFragile41}))io.valid=false;
}

void Fields(Writer& io,NativeStar269PlantState& v)
{
    io.U16(v.sourceMaxBullets41);io.F32(v.sourceAccelerateTime92041);io.F32(v.sourceCenterX41);io.F32(v.sourceCenterY41);
    io.Bool(v.attracting);uint16_t count=0;
    for(const auto& ref:v.slots)if(ref.id)++count;
    io.U16(count);
    for(size_t i=0;i<v.slots.size();++i)if(v.slots[i].id)
    {auto slot=static_cast<uint8_t>(i);io.U8(slot);io.U16(v.slots[i].id);io.U32(v.slots[i].token);}
}
void Fields(Reader& io,NativeStar269PlantState& v)
{
    io.U16(v.sourceMaxBullets41);io.F32(v.sourceAccelerateTime92041);io.F32(v.sourceCenterX41);io.F32(v.sourceCenterY41);
    io.Bool(v.attracting);uint16_t count=0;io.U16(count);
    if(count>v.slots.size()){io.valid=false;return;}
    std::array<bool,240> used{};
    for(unsigned i=0;i<count&&io.valid;++i)
    {
        uint8_t slot=0;io.U8(slot);
        if(slot>=v.slots.size()||used[slot]){io.valid=false;return;}
        used[slot]=true;io.U16(v.slots[slot].id);io.U32(v.slots[slot].token);
        if(!v.slots[slot].id||!v.slots[slot].token)io.valid=false;
    }
}
template <typename IO> void Fields(IO& io,NativeStar269ProjectileState& v)
{
    io.U32(v.instanceToken);io.U16(v.ownerId);io.U16(v.ownerSlot);io.U32(v.ownerToken);
    io.Bool(v.accelerated);io.Bool(v.colliderEnabled);io.Bool(v.movingToCircle);io.Bool(v.backwardShot41);io.Bool(v.sourceIceSpiral41);
    io.F32(v.elapsed);io.F32(v.angularSpeed);io.F32(v.angle);io.F32(v.trackSpeed);
    io.F32(v.targetX);io.F32(v.targetY);io.U16(v.targetZombieId);io.U32(v.targetZombieToken);
}
template <typename IO> void Fields(IO& io,NativeDoom269PlantState& v)
{io.F32(v.interval);io.I32(v.ordinal);io.I32(v.power);io.Bool(v.queuedTrigger);}

template <typename IO> void Fields(IO& io,NativeCompanion269State& v)
{
    uint8_t family=static_cast<uint8_t>(v.family);io.U8(family);v.family=static_cast<FusionCompanion269Family>(family);
    io.U32(v.instanceToken);io.U16(v.parentId);io.U32(v.parentToken);io.U16(v.targetId);io.U32(v.targetToken);
    io.F32(v.offsetX);io.F32(v.offsetY);io.F32(v.positionOffset);io.F32(v.shootCountdown);
    io.Bool(v.source41);io.I32(v.sourceCherryDamage41);io.I32(v.sourceReport41);
    io.Bool(v.onTarget);io.Bool(v.smallVariant);io.Bool(v.shotEmitted);io.I32(v.ageTicks);io.I32(v.shootStartAge);
}
template <typename IO> void Fields(IO& io,FusionWorld269Reference& v){io.U16(v.id);io.U32(v.token);}
template <typename IO> void Fields(IO& io,NativeDroppedCard269Data& v)
{io.U16(v.kind);io.I32(v.cost);io.U32(v.instanceToken);io.U8(v.heldSlot);io.Bool(v.landed);io.Bool(v.flashing);io.Bool(v.fallByBoss366);io.U8(v.sourceMovingWay41);if(v.sourceMovingWay41==1||v.sourceMovingWay41==2)io.F32(v.sourceMinY41);else if(v.sourceMovingWay41||v.sourceMinY41)io.valid=false;if(FusionUsesSource41Plant(v.kind))io.Bool(v.sourceFromPumpiner41);else if(v.sourceFromPumpiner41)io.valid=false;if(FusionUsesSource41Plant(v.kind)&&(v.kind==993||v.kind==994))io.Bool(v.sourceHypnoCattailCooldown5_41);else if(v.sourceHypnoCattailCooldown5_41)io.valid=false;}
template <typename IO> void Fields(IO& io,NativeFertilize269Data& v)
{
    io.U32(v.instanceToken);io.U16(v.targetId);io.U32(v.targetToken);
    uint8_t phase=uint8_t(v.phase);io.U8(phase);v.phase=NativeFertilize269Phase(phase);
    io.Bool(v.sourceZombie41);io.U8(v.heldSlot);io.I32(v.phaseStartAge);io.F32(v.anchorX);io.F32(v.anchorY);
}
template <typename IO> void Fields(IO& io,NativeWorldRemainder269Pending& v)
{io.I32(v.deadline);io.U8(v.type);}
void Fields(Writer& io,NativeWorldRemainder269BoardState& v)
{
    io.Bool(v.initialized);io.I32(v.passiveDeadline);io.I32(v.activeDeadline);io.I32(v.ultimateDeadline);
    auto count=uint16_t(v.pending.size());io.U16(count);for(auto& p:v.pending)Fields(io,p);
}
void Fields(Reader& io,NativeWorldRemainder269BoardState& v)
{
    io.Bool(v.initialized);io.I32(v.passiveDeadline);io.I32(v.activeDeadline);io.I32(v.ultimateDeadline);
    uint16_t count=0;io.U16(count);if(count>1024){io.valid=false;return;}
    v.pending.resize(count);for(auto& p:v.pending)Fields(io,p);
}
template <typename IO> void Fields(IO& io,NativeWorldRemainder269Reference& v)
{io.U16(v.id);io.U32(v.token);}
template <typename IO> void Fields(IO& io,SourceConnectPortal41State& v)
{
    io.Bool(v.ready);io.I32(v.damage);io.I32(v.expireAge);io.U8(v.portalCount);io.F32(v.inY);io.F32(v.outY);
    for(auto& node:v.nodes){io.F32(node.x);io.U8(node.shotsRemaining);io.I32(node.nextShotAge);}
    if(v.balls.size()>400){io.valid=false;return;}
    uint16_t count=uint16_t(v.balls.size());io.U16(count);if(!io.valid)return;
    if constexpr(std::is_same_v<IO,Reader>){if(count>400||size_t(count)>io.b.Remaining()/22){io.valid=false;return;}v.balls.resize(count);}
    for(auto& ball:v.balls){io.F32(ball.x);io.F32(ball.y);io.F32(ball.moveSpeed);io.F32(ball.rotateSpeed);io.F32(ball.angle);io.U8(ball.portal);io.U8(ball.direction);}
    if(!SourceConnectPortal41StateValid(v))io.valid=false;
}
template<class IO>void FieldsSourceCornerGrid219_41(IO&io,std::vector<SourceCorner219GridCell41>&v){
 if(v.size()>60){io.valid=false;return;}uint8_t count=uint8_t(v.size());io.U8(count);if constexpr(std::is_same_v<IO,Reader>){if(count>60||size_t(count)>io.b.Remaining()/7){io.valid=false;return;}v.resize(count);}for(auto&r:v){io.U8(r.cell);io.U16(r.corner.id);io.U32(r.corner.token);}if(!SourceCorner219GridShape41(v))io.valid=false;
}
template <typename IO> void Fields(IO& io,NativeWorldRemainder269AuxState& v)
{
    uint8_t family=uint8_t(v.family);io.U8(family);v.family=NativeWorldRemainder269Family(family);
    io.U32(v.instanceToken);Fields(io,v.parent);io.F32(v.targetX);io.F32(v.targetY);io.I32(v.parentDamage);
    io.I32(v.ageTicks);io.I32(v.nextShotAge);io.U8(v.shots);io.U8(v.type);io.Bool(v.ready);io.Bool(v.sun);io.Bool(v.impacted);
    if(v.jumpTargets41.size()>65535){io.valid=false;return;}uint16_t refs=uint16_t(v.jumpTargets41.size());io.U16(refs);if(!io.valid)return;
    if constexpr(std::is_same_v<IO,Reader>){if(size_t(refs)>io.b.Remaining()/6){io.valid=false;return;}v.jumpTargets41.resize(refs);}
    for(auto& ref:v.jumpTargets41)Fields(io,ref);
    io.U16(v.jumpCursor41);io.U8(v.jumpLive41);io.F32(v.jumpSpeed41);
    io.Bool(v.sourceSniperMeteorite41);io.I32(v.sourceMeteoriteFromType41);
    auto& radiation=v.radiation41;io.F32(radiation.timer);io.F32(radiation.lifeTimer);io.F32(radiation.particleLife);io.I32(radiation.fromType);io.I32(radiation.damage);
    if(v.family==NativeWorldRemainder269Family::ConnectPortal41)Fields(io,v.connectPortal41);
    if(v.family==NativeWorldRemainder269Family::WinterCloud41)
    {auto& cloud=v.winterCloud41;io.Bool(cloud.ready);io.Bool(cloud.melonSputter);io.U8(cloud.status);io.F32(cloud.shootTimer);if(!SourceWinterCloud41Valid(cloud))io.valid=false;}
    if(v.family==NativeWorldRemainder269Family::SquashResidue41)
    {auto& residue=v.squashResidue41;io.Bool(residue.ready);io.I32(residue.damage);io.I32(residue.report);io.Bool(residue.melonSputter);if(!SourceSquashResidue41Valid(residue))io.valid=false;}
    if(v.family==NativeWorldRemainder269Family::LittleCabbageSquash41)
    {auto& little=v.littleCabbage41;io.Bool(little.ready);io.I32(little.damage);io.I32(little.report);io.U8(little.splitDepth);io.U8(little.eventMask);io.F32(little.speed);io.F32(little.dy);if(!SourceLittleCabbage41Valid(little))io.valid=false;}
    if(v.family==NativeWorldRemainder269Family::PortalCornBlackHole41)
    {auto& hole=v.portalCornHole41;io.Bool(hole.ready);io.Bool(hole.started);io.Bool(hole.detonated);io.I32(hole.damage);io.I32(hole.report);if(!SourcePortalCornHole41Valid(hole))io.valid=false;
     auto&gold=v.goldBlackHole141_41;if(v.type==1){if(hole.report==945)io.I32(gold.sourceNutOwnerMax945_41);else if(gold.sourceNutOwnerMax945_41)io.valid=false;io.I32(gold.shootLevel);io.Bool(gold.garlic);io.Bool(gold.dying);io.F32(gold.timer);io.F32(gold.existTime);io.F32(gold.rootScale);io.F32(gold.dieSeconds);if(!SourceGoldBlackHole141Valid41(gold))io.valid=false;}else if(!SourceGoldBlackHole141Fresh41(gold))io.valid=false;}
    if(v.family==NativeWorldRemainder269Family::UmbrellaSquashProjectile1495_41){auto&s=v.umbrellaSquash1495_41;io.Bool(s.ready);Fields(io,s.motion);for(auto&f:s.basis)io.F32(f);Fields(io,s.frozen);if(!SourceUmbrellaSquash1495ProjectileValid41(s))io.valid=false;}else if(!SourceUmbrellaSquash1495ProjectileFresh41(v.umbrellaSquash1495_41))io.valid=false;
    if(v.family==NativeWorldRemainder269Family::MagnetSquashNutVisual5008_41)Fields(io,v.magnetNutVisual5008_41);else if(!SourceMagnetNutVisual5008Fresh41(v.magnetNutVisual5008_41))io.valid=false;
    if(v.family==NativeWorldRemainder269Family::Corner219_41){auto&s=v.corner219_41;io.Bool(s.ready);io.Bool(s.disposed);io.I32(s.column);io.U16(s.next.id);io.U32(s.next.token);io.Bool(s.jump);io.Bool(s.turn);io.I32(s.road);if(!SourceCorner219Shape41(s))io.valid=false;}else if(!SourceCorner219Fresh41(v.corner219_41))io.valid=false;
    if(v.family==NativeWorldRemainder269Family::BigSword300_41){auto&s=v.bigSword300_41;io.F32(s.moveSpeed);io.F32(s.existTimer);io.U8(s.phase);io.F32(s.remaining);if(!SourceBigSword300Valid41(s,v.impacted))io.valid=false;}else if(!SourceBigSword300Fresh41(v.bigSword300_41))io.valid=false;
    if(v.family==NativeWorldRemainder269Family::IFVWingman961_41){auto&s=v.ifvWingman961_41;io.Bool(s.ready);io.Bool(s.nearTarget);io.Bool(s.hasTarget);io.Bool(s.shooting);io.U8(s.column);io.U8(s.row);io.F32(s.speed);
     auto&t=s.timeline;io.Bool(t.ready);uint8_t phase=uint8_t(t.phase),outgoing=uint8_t(t.outgoing);io.U8(phase);io.U32(t.loops);io.F32(t.seconds);io.Bool(t.blending);io.U8(outgoing);io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U32(s.events);
     if constexpr(std::is_same_v<IO,Reader>){t.phase=SourceAttackPhase41(phase);t.outgoing=SourceAttackPhase41(outgoing);}if(!SourceIFVWingman961Valid41(s))io.valid=false;
    }else if(!SourceIFVWingman961Fresh41(v.ifvWingman961_41))io.valid=false;
    if(v.family==NativeWorldRemainder269Family::CattailLourFly41){auto&s=v.lourFly926_41;io.Bool(s.ready);io.Bool(s.onion);io.F32(s.moveSpeed);io.F32(s.timer);io.I32(s.shootCount);io.F32(s.childX);io.F32(s.childY);if(!SourceCattailLourFly926Valid41(s))io.valid=false;}else if(!SourceCattailLourFly926Fresh41(v.lourFly926_41))io.valid=false;
    if(v.family==NativeWorldRemainder269Family::SolarLunar41){auto&s=v.solarLunar41;io.Bool(s.ready);io.I32(s.damage);io.F32(s.life);io.F32(s.timer);io.F32(s.timer2);io.Bool(s.arrived);if(!SourceSolarLunar41Valid(s,v.type))io.valid=false;}else if(!SourceSolarLunar41Fresh(v.solarLunar41))io.valid=false;
    if(v.family==NativeWorldRemainder269Family::CannonExplodeSplat41){auto&s=v.cannonExplodeSplat41;io.Bool(s.ready);io.I32(s.damage);io.I32(s.report);io.U8(s.variant);io.F32(s.velocityX);io.F32(s.velocityY);if(!SourceCannonExplodeSplat41Valid(s))io.valid=false;}else if(!SourceCannonExplodeSplat41Fresh(v.cannonExplodeSplat41))io.valid=false;
    if(v.family==NativeWorldRemainder269Family::FireOcean41){auto&s=v.fireOcean41;io.Bool(s.ready);io.I32(s.damage);io.I32(s.report);io.F32(s.remaining);io.F32(s.soundRemaining);if(!SourceFireOcean41Valid(s))io.valid=false;}else if(!SourceFireOcean41Fresh(v.fireOcean41))io.valid=false;
    if(v.family==NativeWorldRemainder269Family::SubMelon41){io.I32(v.subMelon41.damage);io.Bool(v.subMelon41.doom);if(!SourceSubMelon41Valid(v.subMelon41))io.valid=false;}else if(!SourceSubMelon41Fresh(v.subMelon41))io.valid=false;
    if(v.family==NativeWorldRemainder269Family::GoldSquashShadow41){
        auto&s=v.goldSquashShadow41;io.I32(s.damage);io.I32(s.orderOffset);io.U16(s.targetId);io.U32(s.targetToken);io.U32(s.targetTick);io.Bool(s.moving);io.Bool(s.airLayer);
        io.F32(s.originalTargetX);io.F32(s.startX);io.F32(s.startY);io.F32(s.endX);io.F32(s.endY);io.F32(s.elapsed);io.F32(s.duration);auto&t=s.timeline;
        io.Bool(t.ready);uint8_t phase=uint8_t(t.phase);io.U8(phase);t.phase=SourceAttackPhase41(phase);io.U32(t.loops);io.F32(t.seconds);
        io.Bool(t.shootQueued);io.Bool(t.shoot2Queued);io.Bool(t.blending);uint8_t previous=uint8_t(t.outgoing);io.U8(previous);t.outgoing=SourceAttackPhase41(previous);
        io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U16(s.events);
        if(!SourceGoldSquashShadow41Valid(s))io.valid=false;
    }else if(!SourceGoldSquashShadow41Fresh(v.goldSquashShadow41))io.valid=false;
    if(v.family==NativeWorldRemainder269Family::LittleSquash41){
        auto&s=v.littleSquash41;io.I32(s.damage);io.U8(s.status);io.U8(s.crashes);io.F32(s.timer);auto&t=s.timeline;
        io.Bool(t.ready);uint8_t phase=uint8_t(t.phase);io.U8(phase);t.phase=SourceAttackPhase41(phase);io.U32(t.loops);io.F32(t.seconds);
        io.Bool(t.shootQueued);io.Bool(t.shoot2Queued);io.Bool(t.blending);uint8_t previous=uint8_t(t.outgoing);io.U8(previous);t.outgoing=SourceAttackPhase41(previous);
        io.U32(t.outgoingLoops);io.F32(t.outgoingSeconds);io.F32(t.fadeElapsed);io.F32(t.fadeDuration);io.U16(s.events);io.U16(s.report);io.U8(s.callback);io.U16(s.owner.id);io.U32(s.owner.token);io.U16(s.callbackLastChild.id);io.U32(s.callbackLastChild.token);
        if(!SourceLittleSquash41TypeValid(v.type,s))io.valid=false;
    }else if(!SourceLittleSquash41Fresh(v.littleSquash41))io.valid=false;
    if(v.family==NativeWorldRemainder269Family::LoonNut41){
        auto&s=v.loonNut41;io.I32(s.damage);io.I32(s.hitCount);io.U8(s.direction);io.Bool(s.hit);
        if(!SourceLoonNut41Valid(s))io.valid=false;
    }else if(!SourceLoonNut41Fresh(v.loonNut41))io.valid=false;
    if(v.family==NativeWorldRemainder269Family::PotatoSeed41){io.U8(v.potatoSeed41.column);io.U8(v.potatoSeed41.row);
        if(!SourcePotatoSeed41Valid(v.potatoSeed41))io.valid=false;
    }else if(!SourcePotatoSeed41Fresh(v.potatoSeed41))io.valid=false;
    if(v.family==NativeWorldRemainder269Family::FlyingDragon979_41){auto&d=v.flyingDragon979_41;
        io.Bool(d.ready);io.U8(d.status);io.F32(d.speed);io.F32(d.moreX);io.Bool(d.attack);io.I32(d.shootAnchorAge);
        if(!SourceFlyingDragon979Valid41(d,v.ageTicks))io.valid=false;
    }else if(!SourceFlyingDragon979Fresh41(v.flyingDragon979_41))io.valid=false;
    if(v.family==NativeWorldRemainder269Family::Tentacle960_41){auto&t=v.tentacle960_41;io.Bool(t.ready);io.U16(t.targetZombie.id);io.U32(t.targetZombie.token);io.Bool(t.grab);io.Bool(t.eat);io.F32(t.timer);io.I32(t.grabAnchorAge);io.U8(t.eventMask);
        if(!SourceTentacle960_41Valid(t))io.valid=false;
    }else if(!SourceTentacle960_41Fresh(v.tentacle960_41))io.valid=false;
}
template <typename IO> void Fields(IO& io,NativeWorldRemainder269ShotState& v)
{Fields(io,v.parent);io.I32(v.ageTicks);}

template <typename IO> void Fields(IO& io,NativeWheat269Snapshot& v)
{io.Bool(v.isFromWheat);io.F32(v.wheatTime);io.Bool(v.source41);io.U8(v.wheatType41);io.F32(v.effect100Remaining41);io.I32(v.count41);}

template <typename IO> void Fields(IO& io,NativeRollingActor269Snapshot& v)
{
    io.U16(v.kind);io.U16(v.factoryKind);io.U32(v.instanceToken);io.I32(v.bornTick);
    io.F32(v.originX);io.F32(v.originY);io.F32(v.rootOffsetX);io.F32(v.rootOffsetY);io.I32(v.health);
    if(v.kind==251&&FusionUsesSource41Plant(251)){io.F32(v.sourceScale251_41);io.Bool(v.ulti251_41);io.Bool(v.jala251_41);}
}
template <typename IO> void Fields(IO& io,NativeWorld269PlantState& v)
{
    for(auto& ref:v.zombies)Fields(io,ref);for(auto& ref:v.plants)Fields(io,ref);
    Fields(io,v.receiver);Fields(io,v.connectedPlant);
    io.I32(v.energy);io.I32(v.maximumEnergy);io.I32(v.contributors);io.Bool(v.connected);io.Bool(v.main);io.I32(v.explosionDeadline);
    io.Bool(v.connectedAttackBonus369);
}
template <typename IO> void Fields(IO& io,NativeWorld269BeamState& v)
{
    io.U32(v.instanceToken);io.U16(v.ownerId);io.U32(v.ownerToken);
    io.F32(v.startX);io.F32(v.startY);io.F32(v.endX);io.F32(v.endY);io.F32(v.width);io.I32(v.sortingRow);io.I32(v.ageTicks);
    io.U8(v.sourceLaserStyle41);if(v.sourceLaserStyle41==2||v.sourceLaserStyle41==3)io.F32(v.sourceLaserFraction41);else if(v.sourceLaserFraction41!=1)io.valid=false;
}
template<class IO> void Fields(IO& io,NativeWorld269Miasma41State& v)
{io.U32(v.instanceToken);io.I32(v.ageTicks);io.F32(v.pulseRemaining);io.F32(v.lifeSeconds);io.U8(v.mode);io.F32(v.range);io.F32(v.damageMultiplier);io.F32(v.directionX);io.F32(v.directionY);}
void Fields(Writer& io,NativeCompanions269PlantState& v)
{
    auto count=static_cast<uint16_t>(v.children.size());io.U16(count);
    for(auto& child:v.children){io.U16(child.id);io.U32(child.token);}
}
void Fields(Reader& io,NativeCompanions269PlantState& v)
{
    uint16_t count=0;io.U16(count);if(count>1024){io.valid=false;return;}
    v.children.resize(count);
    for(auto& child:v.children){io.U16(child.id);io.U32(child.token);}
}

template <typename IO> void Fields(IO& io, GarlicActionState& v)
{
    uint8_t phase = static_cast<uint8_t>(v.phase); io.U8(phase); v.phase = static_cast<GarlicActionPhase>(phase);
    io.Bool(v.certainRow); io.U16(v.waitTicks); io.U16(v.moveElapsedTicks); io.U16(v.faceTicks); io.U16(v.moveDurationTicks);
    uint8_t origin = static_cast<uint8_t>(v.originRow), target = static_cast<uint8_t>(v.targetRow);
    io.U8(origin); io.U8(target);
    // Decode the maximum native terrain first; frame validation applies its
    // actual Day5/Pool6 row and terrain compatibility rules atomically.
    v.originRow = origin == 255 ? -1 : origin < 6 ? static_cast<int8_t>(origin) : -2;
    v.targetRow = target == 255 ? -1 : target < 6 ? static_cast<int8_t>(target) : -2;
    io.F32(v.startY); io.F32(v.targetY);
    uint8_t policy=static_cast<uint8_t>(v.policy);io.U8(policy);v.policy=static_cast<FusionGarlicPolicy>(policy);if(policy>1)io.valid=false;
}
template <typename IO> void Fields(IO& io, NativeCoinData& v)
{ io.I32(v.value); io.Bool(v.money);io.U16(v.sourceSunItem41);io.I32(v.sourceSunFollowValue41);io.U8(v.sourceSunAction41);io.U16(v.sourceSunTargetId41);io.U32(v.sourceSunTargetToken41);
  if(!SourceProducerSun41FieldsValid(v.sourceSunItem41,v.sourceSunAction41,v.sourceSunTargetId41,v.sourceSunTargetToken41,v.sourceSunFollowValue41)||(v.money&&(v.sourceSunItem41!=65535||v.sourceSunAction41)))io.valid=false;
}
template <typename IO> void Fields(IO& io, NativeEquipmentData& v)
{
    uint8_t type=static_cast<uint8_t>(v.type),factory=static_cast<uint8_t>(v.factoryType),phase=static_cast<uint8_t>(v.phase);
    io.U8(type);io.U8(factory);io.U8(phase);
    v.type=static_cast<FusionEquipmentType>(type);v.factoryType=static_cast<FusionEquipmentType>(factory);v.phase=static_cast<NativeEquipmentPhase>(phase);
    io.U32(v.instanceToken);io.U16(v.sourcePlantId);io.U32(v.sourcePlantToken);io.U8(v.claimSlot);
    io.F32(v.anchorX);io.F32(v.anchorY);io.F32(v.pullStartX);io.F32(v.pullStartY);io.F32(v.pullEndX);io.F32(v.pullEndY);
    io.F32(v.gravity);io.I32(v.phaseStartAge);io.Bool(v.disappear);io.Bool(v.flashing);
    io.Bool(v.weapon);
    for(auto& element:v.attachmentBasis)io.F32(element);
    io.U8(v.sourceUltimate944_41.mode);if(v.sourceUltimate944_41.mode){auto&s=v.sourceUltimate944_41;io.F32(s.angle);io.F32(s.existTimer);io.F32(s.targetX);io.F32(s.targetY);io.I32(s.damage);io.Bool(s.startPending);}
    if(!SourceUltimateMagnet944ItemValid41(v.sourceUltimate944_41))io.valid=false;
    if(v.phase==NativeEquipmentPhase::IronStrike41)Fields(io,v.sourceIronStrike41);else if(!SourceIronStrike41Fresh(v.sourceIronStrike41))io.valid=false;
}
template <typename IO> void Fields(IO& io, NativeEquipmentPlantState& v)
{
    io.U32(v.seaCallbacks);io.U16(v.componentSize);io.U16(v.targetItemId);io.U32(v.targetItemToken);
    uint8_t type=static_cast<uint8_t>(v.lastCapturedType);io.U8(type);v.lastCapturedType=static_cast<FusionEquipmentType>(type);
    io.U8(v.retainedRowRange);io.Bool(v.seaGrown);
    uint8_t draw=static_cast<uint8_t>(v.pendingItemDraw);io.U8(draw);v.pendingItemDraw=draw==255?-1:static_cast<int8_t>(draw);
    auto&s=v.sourceUltimate944_41;io.Bool(s.ready);if(s.ready)for(auto*list:{&s.buckets,&s.bullets}){
        if constexpr(std::is_same_v<IO,Writer>)if(list->size()>65535){io.valid=false;return;}
        uint16_t count=uint16_t(list->size());io.U16(count);if(!io.valid)return;if constexpr(std::is_same_v<IO,Reader>)list->resize(count);
        for(auto&r:*list){io.U16(r.id);io.U32(r.token);}
    }
}
template <typename IO> void Fields(IO& io, int& v) { io.I32(v); }
template <typename IO> void Fields(IO& io, uint32_t& v) { io.U32(v); }
template <typename IO> void GloveFields(IO& io, NativeSnapshotFrame& frame)
{
    for (auto& hold : frame.gloveHolds) { io.U16(hold.plantId); io.U32(hold.instanceToken); }
    io.I32(frame.gloveCooldownTicks);
}
template <typename IO, typename T> void Fields(IO& io, NativeSnapshotRecord<T>& v)
{ io.U16(v.id); Fields(io, v.data); }
template <typename T> void Vector(Writer& io, std::vector<T>& v)
{
    uint16_t count = (uint16_t)v.size(); io.U16(count);
    for (auto& item : v) Fields(io, item);
}
template <typename T> void Vector(Reader& io, std::vector<T>& v, size_t maximum)
{
    uint16_t count = 0; io.U16(count);
    if (!io.valid || count > maximum) { io.valid = false; return; }
    v.resize(count); for (auto& item : v) Fields(io, item);
}
// World owner kind is already available in the plant prefix. Source973 alone
// carries its real managed coroutine instances and attack-count dictionaries.
template<class IO,class PlantRows>void WorldPlantsVector973(IO&io,std::vector<NativeSnapshotRecord<NativeWorld269PlantState>>&rows,const PlantRows&plants){
 uint16_t count=0;if constexpr(std::is_same_v<IO,Writer>){if(rows.size()>1024){io.valid=false;return;}count=uint16_t(rows.size());}io.U16(count);if(!io.valid||count>1024){io.valid=false;return;}if constexpr(std::is_same_v<IO,Reader>)rows.resize(count);
 for(auto&r:rows){io.U16(r.id);Fields(io,r.data);if(!io.valid)return;const auto owner=std::find_if(plants.begin(),plants.end(),[&](const auto&p){return p.id==r.id;});if(owner==plants.end()){io.valid=false;return;}
  if(owner->data.kind!=973||!FusionUsesSource41Plant(973)){if(!r.data.pinkChains973_41.empty())io.valid=false;continue;}
  auto&chains=r.data.pinkChains973_41;uint16_t n=0;if constexpr(std::is_same_v<IO,Writer>){if(chains.size()>65535){io.valid=false;return;}n=uint16_t(chains.size());}io.U16(n);if(!io.valid)return;if constexpr(std::is_same_v<IO,Reader>)chains.resize(n);
  for(auto&c:chains){io.U8(c.phase);io.F32(c.remaining);io.I32(c.left);io.I32(c.raw);io.F32(c.x);io.F32(c.y);Fields(io,c.target);io.I32(c.targetRow);uint16_t entries=0;
   if constexpr(std::is_same_v<IO,Writer>){if(c.counts.size()>3078){io.valid=false;return;}entries=uint16_t(c.counts.size());}io.U16(entries);if(!io.valid||entries>3078){io.valid=false;return;}if constexpr(std::is_same_v<IO,Reader>)c.counts.resize(entries);
   for(auto&e:c.counts){Fields(io,e.zombie);io.I32(e.count);if(!io.valid)return;}if(!SourcePink973ChainValid41(c)){io.valid=false;return;}
  }
 }
}
template<class IO>void SourceGraphVector53(IO& io,std::vector<NativeSnapshotRecord<NativeSourceGraph313Snapshot>>& records,
    const std::vector<NativeSnapshotRecord<NativeSourceZombieData>>& sources)
{
    std::vector<std::pair<uint16_t,uint16_t>> kinds;kinds.reserve(sources.size());
    for(const auto& source:sources)kinds.emplace_back(source.id,source.data.kind);
    std::sort(kinds.begin(),kinds.end());
    for(size_t n=1;n<kinds.size();++n)if(kinds[n-1].first==kinds[n].first){io.valid=false;return;}
    uint16_t count=0;
    if constexpr(std::is_same_v<IO,Writer>){if(records.size()>1024){io.valid=false;return;}count=uint16_t(records.size());}
    io.U16(count);if(!io.valid||count>1024){io.valid=false;return;}
    if constexpr(std::is_same_v<IO,Reader>)records.resize(count);
    for(auto& record:records){
        io.U16(record.id);Fields(io,record.data);if(!io.valid)return;
        const auto kind=std::lower_bound(kinds.begin(),kinds.end(),std::pair<uint16_t,uint16_t>{record.id,0});
        if(kind==kinds.end()||kind->first!=record.id){io.valid=false;return;}
        if(kind->second==53)io.I32(record.data.sourceSignedBodyLoop53);
        else if(record.data.sourceSignedBodyLoop53){io.valid=false;return;}
    }
}
template<class IO>void StarFilterList41(IO&io,std::vector<uint8_t>&v)
{
 uint16_t count=0;if constexpr(std::is_same_v<IO,Writer>){if(v.size()>65535){io.valid=false;return;}count=uint16_t(v.size());}
 io.U16(count);if(!io.valid)return;if constexpr(std::is_same_v<IO,Reader>)v.resize(count);
 for(auto&value:v){io.U8(value);if(!io.valid)return;if(value>6){io.valid=false;return;}}
}
template<class IO>void SourceStarVector41(IO&io,NativeSnapshotFrame&frame)
{
 auto&v=frame.star269Projectiles;uint16_t count=0;if constexpr(std::is_same_v<IO,Writer>){if(v.size()>1024){io.valid=false;return;}count=uint16_t(v.size());}
 io.U16(count);if(!io.valid||count>1024){io.valid=false;return;}if constexpr(std::is_same_v<IO,Reader>)v.resize(count);
 for(auto&record:v){io.U16(record.id);Fields(io,record.data);if(!io.valid)return;
  const auto p=std::find_if(frame.projectiles.begin(),frame.projectiles.end(),[&](const auto&q){return q.id==record.id;});if(p==frame.projectiles.end()){io.valid=false;return;}
  if(p->data.sourceRevision41){StarFilterList41(io,record.data.sourceHitFilters41);if(!io.valid)return;if(record.data.ownerId)StarFilterList41(io,record.data.sourceBeforeHitFilters41);}
  if(!NativeSourceStarHitFilterLists41Valid(record.data,p->data.sourceRevision41)){io.valid=false;return;}
 }
}
template <typename T> bool UniqueIds(const std::vector<NativeSnapshotRecord<T>>& v, size_t maximum)
{
    if (v.size() > maximum) return false;
    std::set<uint16_t> seen;
    for (const auto& item : v) if (!item.id || !seen.insert(item.id).second) return false;
    return true;
}
bool Equipment268PlantValid(const NativePlantData& v)
{
    if(v.kind==944&&FusionUsesSource41Plant(944))return NativePlantSourceAttack41Valid(v);
    const auto* p=FindFusionEquipmentProfile(v.kind);if(!p||v.batchShotCount||v.batchRageTicks||v.batchBagCount)return false;
    const auto mode=v.batchMode;
    if(v.kind==1102)
    {if(mode!=kEquipmentBlow&&mode!=kEquipmentBlowLoop)return false;return v.productionTicks==0&&v.pendingProductionTicks==0&&v.shootSeconds>=0&&
        (mode==kEquipmentBlow?v.shootSeconds<1.2666667f/v.animationSpeed:v.shootSeconds<=10);}
    if(p->family==FusionEquipmentFamily::Capture)
    {
        if(v.productionTicks||v.pendingProductionTicks)return false;
        if(mode==kEquipmentIdle||mode==kEquipmentHolding)return v.shootSeconds==-1;
        if(mode==kEquipmentAttract)return v.shootSeconds>=0&&v.shootSeconds<(v.kind==1101?.6333333f:.68333334f)/v.animationSpeed;
        return v.kind==1101&&mode==kEquipmentGrow&&v.shootSeconds>=0&&v.shootSeconds<1.f/v.animationSpeed;
    }
    if(mode||v.shootSeconds!=-1)return false;
    if(v.kind!=1154)return !v.productionTicks&&!v.pendingProductionTicks;
    return FindFusionProducerProfile(v.kind)&&v.productionTicks<=FusionProducerMaximumTicks(v.kind)&&v.pendingProductionTicks<=FusionProducerMaximumPendingTicks(v.kind,FusionUsesSource41Plant(v.kind));
}
bool Water268PlantValid(const NativePlantData& v)
{
    if(!FusionWater268PlantStateValid(v.kind,v.batchShotCount,v.batchRageTicks,v.batchBagCount,v.batchMode))return false;
    const bool capture=(FusionUsesSource41Plant(v.kind)&&SourceTangle41MainKind(v.kind))||v.kind==15||v.kind==1049||v.kind==1156||v.kind==1050||v.kind==1051||v.kind==1066;
    if(capture)
    {
        if(!FusionWater268CaptureStateValid(v.kind,v.batchMode,v.productionTicks,v.pendingProductionTicks,v.waterTargetId,v.waterTargetToken,v.animationSpeed))return false;
        if(v.kind==15||v.kind==1049||v.kind==1156||(FusionUsesSource41Plant(v.kind)&&(v.kind==1233||v.kind==1414)))return v.shootSeconds==-1;
        if(v.kind==1050){int ticks=0;return TryGetFusionWater268SearchTicks(v.animationSpeed,ticks)&&
            (v.shootSeconds==-1||(v.shootSeconds>=0&&v.shootSeconds<=ticks*.01f));}
    }
    else
    {
        if(v.waterTargetId||v.waterTargetToken||v.pendingProductionTicks)return false;
        if(v.kind==252)
        {const int maximum=int(std::ceil(double(12.433333f)*double(.8304291f)/(4*v.animationSpeed)*100));if(v.productionTicks>maximum)return false;}
        else if(v.kind==1076||v.kind==1083)
        {
            if(v.batchMode==2)
            {const int grow=int(std::ceil(100./(v.kind==1076?1:v.animationSpeed)));return v.batchBagCount==1&&v.productionTicks<=grow&&v.shootSeconds>=0&&v.shootSeconds<=grow*.01f;}
            if(v.productionTicks>(v.batchBagCount?0:v.kind==1076?12001:6001))return false;
        }
        else if(v.productionTicks)return false;
    }
    const auto* timing=FindFusionWater268Timing(v.kind,(v.kind==1076||v.kind==1083)&&v.batchBagCount>0,v.batchMode==1);
    return timing&&(v.shootSeconds==-1||(v.shootSeconds>=0&&v.shootSeconds<FusionShooterDuration(*timing,v.animationSpeed)));
}
bool Cannon268PlantValid(const NativePlantData& v)
{
    if(v.kind==915&&FusionUsesSource41Plant(915))return SourceUltimateCannon915Attack41Valid(v.sourceAttack41,v.batchShotCount)&&v.sourceAttack41.timeline.ready&&
        SourceUltimateCannon915Layer41Valid(915,true,v.sourceCannon915Layer41)&&(v.batchMode==0||v.batchMode==2)&&v.batchBagCount<=1&&
        v.productionTicks>=0&&v.productionTicks<=3500&&!v.pendingProductionTicks&&!v.batchRageTicks&&!v.damageStage&&v.shootSeconds==-1&&!v.waterTargetId&&!v.waterTargetToken;
    if(v.kind==953&&FusionUsesSource41Plant(953))return SourceUltimateExplodeCannon953Attack41Valid(v.sourceAttack41,v.batchShotCount)&&v.sourceAttack41.timeline.ready&&
        (v.batchMode==0||v.batchMode==2)&&v.productionTicks>=0&&v.productionTicks<=3500&&!v.pendingProductionTicks&&!v.batchRageTicks&&!v.batchBagCount&&!v.damageStage&&v.shootSeconds==-1&&!v.waterTargetId&&!v.waterTargetToken;
    if(v.kind==964&&FusionUsesSource41Plant(964))return SourceUltimateMelon964Attack41Valid(v.sourceAttack41,v.batchShotCount)&&v.sourceAttack41.timeline.ready&&
        (v.batchMode==0||v.batchMode==2)&&v.productionTicks>=0&&v.productionTicks<=3500&&!v.pendingProductionTicks&&!v.batchRageTicks&&!v.batchBagCount&&!v.damageStage&&v.shootSeconds==-1&&!v.waterTargetId&&!v.waterTargetToken;
    const auto* p=FindFusionCannon268Profile(v.kind);
    if(!p||!FusionCannon268StateValid(v.kind,v.batchMode,v.productionTicks,v.pendingProductionTicks,v.batchRageTicks,v.batchBagCount))return false;
    if(p->manual)
    {
        if(v.batchMode==0)return v.shootSeconds==-1;
        if(v.batchMode==2&&v.shootSeconds==-1)return true;
        if(v.shootSeconds<0)return false;
        const auto* timing=FindFusionCannon268Timing(v.kind,v.batchMode==1||v.batchMode==2);
        int ticks=0;return timing&&TryGetFusionCannon268ShotCounter(*timing,v.animationSpeed,ticks)&&v.shootSeconds<=ticks*.01f;
    }
    if(v.shootSeconds==-1)return v.batchMode==0;
    if(v.shootSeconds<0)return false;
    const char* state=v.batchMode?(v.kind==1139?"shoot3":"shoot2"):"shoot";
    const auto* timing=FindFusionCannon268LobberTiming(v.kind,state);
    if(v.kind==1139&&!v.batchMode)
    {const auto* alternate=FindFusionCannon268LobberTiming(v.kind,"shoot2");return v.shootSeconds<(std::max)(FusionShooterDuration(*timing,v.animationSpeed),FusionShooterDuration(*alternate,v.animationSpeed));}
    return timing&&v.shootSeconds<FusionShooterDuration(*timing,v.animationSpeed);
}
bool SupportedPlant(uint16_t kind) { return GetNativeSeedForPlant(kind) != SEED_NONE; }
bool ValidNativeAncestry(const NativePlantData& data,bool magicUpgrade)
{
    if(data.crushFlags366>3||!std::isfinite(data.crushShadowX366)||!std::isfinite(data.crushShadowY366)||std::abs(data.crushShadowX366)>4096||std::abs(data.crushShadowY366)>4096||(!(data.crushFlags366&2)&&(data.crushShadowX366||data.crushShadowY366)))return false;
    if(FusionUsesSource41Plant(data.kind)&&data.kind==1464&&(data.crushFlags366>1||data.crushShadowX366||data.crushShadowY366))return false;
    if(data.sourceManualDisableCount41<0)return false;
    if(!FusionPlantDisable363ViewValid(data.disable363)||(!data.disable363.empty()&&FusionSourcePlantDisable363Immune(data.kind)))return false;
    if(data.ultimateMelonPot370&&data.kind!=914)return false;
    // A recipe can produce a base kind (e.g. Puff + Scaredy produces Puff).
    // Only parentless plants use the direct acquisition rule.
    if (data.firstParent == kFusionNoPlant && data.secondParent == kFusionNoPlant &&
        (IsNativeBasePlantKind(data.kind) || data.kind == 1020 || data.kind == 1096 || data.kind == 1161)) return true;
    if (data.kind == 1028 && data.firstParent == 1027 && data.secondParent == kFusionNoPlant) return true;
    if (IsFusionMoneyUpgradeAncestry(data.firstParent,data.secondParent,data.kind)) return true;
    if(data.secondParent==kFusionNoPlant&&((data.firstParent==935&&(data.kind==911||data.kind==922))||
        (data.firstParent==1082&&data.kind==912)))return true;
    if (!IsNativeBasePlantKind(data.kind) &&
        data.firstParent == kFusionNoPlant && data.secondParent == kFusionNoPlant &&
        (data.owner == LawnNet::NET_SHARED_OWNER||data.owner<kFusionBankPlayers) && !data.packetId && !data.randomOrigin) return true;
    if(FusionUsesSource41Plant(data.kind)&&SourceSetMixAncestry41(data.firstParent,data.secondParent,data.kind))return true;
    const auto* recipe = FindFusionRecipe(data.firstParent, data.secondParent);
    return recipe&&(recipe->result==data.kind||(FusionUsesSource41Plant(data.kind)&&data.kind==302&&recipe->result==955)||(magicUpgrade&&FusionUsesSource41Plant(data.kind)&&data.kind==5001&&recipe->result==1443));
}
}

bool ValidateNativeSnapshotFrame(const NativeSnapshotFrame& frame, const std::vector<FusionBankEligibleCard>& eligible)
{
    if(!SourcePaintingOpenShape210_41(frame.sourcePaintingOpen210_41)||(frame.sourcePaintingOpen210_41.target.id&&!(frame.selection.activeMask&(1u<<frame.sourcePaintingOpen210_41.drawer))))return false;
    if(frame.sourcePaintingOpen210_41.target.id&&std::none_of(frame.plants.begin(),frame.plants.end(),[&](const auto&p){return p.id==frame.sourcePaintingOpen210_41.target.id&&p.data.instanceToken==frame.sourcePaintingOpen210_41.target.token&&FusionUsesSource41Plant(p.data.kind);}))return false;
    if(!SourcePumpinerDictionaryValid41(frame.sourceEndChestDictionary41)||!SourcePumpinerOpenValid41(frame.sourcePumpinerChestOpen41)||(!FusionUsesSource41Plant(5002)&&!SourcePumpinerDictionaryFresh41(frame.sourceEndChestDictionary41)))return false;
    if(frame.sourcePumpinerChestOpen41.owner.id&&std::none_of(frame.plants.begin(),frame.plants.end(),[&](const auto&p){return p.id==frame.sourcePumpinerChestOpen41.owner.id&&p.data.instanceToken==frame.sourcePumpinerChestOpen41.owner.token&&FusionUsesSource41Plant(p.data.kind)&&SourcePumpinerChest41Kind(p.data.kind);}))return false;

    const int treasureRows1296=NativeFusionRowsForBackground(frame.background);if(treasureRows1296<1||treasureRows1296>6||(frame.sourceTreasureCells1296_41>>(treasureRows1296*10)))return false;
    LawnFusion::Perf377::Scope perf377(LawnFusion::Perf377::Counter::SnapshotValidate);
    const auto bankPolicy=FusionAdventureBankPolicy308(frame.adventure);
    const auto bankCapacity=bankPolicy==FusionBankPolicy::SourceConveyor?kFusionSourceConveyor305Capacity:kNativeFusionBankCapacity;
    if (!NativeFusionBackgroundValid(frame.background) || !frame.epoch || frame.epoch != frame.selection.epoch || frame.gloveCooldownTicks < 0 || frame.gloveCooldownTicks > 1000 ||
        !FusionSeedBank::ValidateSnapshot(frame.selection, eligible, bankCapacity, bankPolicy) ||
        !UniqueIds(frame.packets, 32) || !UniqueIds(frame.plants, 1024) ||
        !UniqueIds(frame.projectiles, 1024) || !UniqueIds(frame.coldZombies, 1024) ||
        !UniqueIds(frame.butterZombies, 1024) || !UniqueIds(frame.zombieActions, 1024) ||
        !UniqueIds(frame.coins, 1024) || !UniqueIds(frame.garlicZombies, 1024) ||
        !UniqueIds(frame.sourceZombies, 1024) || !UniqueIds(frame.star269Plants,1024) ||
        !UniqueIds(frame.star269Projectiles,1024) || !UniqueIds(frame.doom269Plants,1024) || !UniqueIds(frame.equipmentCoins,1024) ||
        !UniqueIds(frame.equipmentPlants,1024) || !UniqueIds(frame.zombieIdentities,1024) ||
        !UniqueIds(frame.companions269,1024) || !UniqueIds(frame.companionPlants269,1024) ||
        !UniqueIds(frame.worldMiasmas41,36)||!UniqueIds(frame.worldPlants269,1024)||!UniqueIds(frame.worldBeams269,1024)||!UniqueIds(frame.droppedCards269,128)||
        !UniqueIds(frame.rollingPlants269,1024)||!UniqueIds(frame.fertilizeCoins269,1024)||
        !UniqueIds(frame.worldRemainder269Aux,1024)||!UniqueIds(frame.worldRemainder269Shots,1024)||!UniqueIds(frame.wheatPlants269,1024)||
        !UniqueIds(frame.dayZombies273,1024)||!UniqueIds(frame.nightZombies281,1024)||!UniqueIds(frame.jackboxZombies300,1024)||!NativeWorldRemainder269BoardStateValid(frame.worldRemainder269Board)||
        !FusionTravelBuff360LedgerValid(frame.travelBuff369)||!std::isfinite(frame.travelBuffCooldown369)||frame.travelBuffCooldown369<0||frame.travelBuffCooldown369>60||
        !SourceLaserBall937RegistryValid41(frame.sourceLaserBalls937_41,NativeFusionRowsForBackground(frame.background))||(!FusionUsesSource41Plant(937)&&(frame.sourceLaserBalls937_41.nextToken!=1||!frame.sourceLaserBalls937_41.objects.empty()))||
        !std::isfinite(frame.sourceTimeAnchor41)||frame.sourceTimeAnchor41<0||frame.sourceTimeStartNativeTick41>uint32_t((std::numeric_limits<int>::max)())||
        !std::isfinite(frame.sourceSolarCountDown41)||frame.sourceSolarCountDown41<0||frame.sourceSolarCountDown41>30||frame.sourceSwordTools24441>7||!std::isfinite(frame.sourceIceDoomFreezeTime41)||frame.sourceIceDoomFreezeTime41<0||frame.sourceIceDoomFreezeTime41>10||
        !FusionAdventureSessionValid273(frame.adventure)||frame.money < 0 || frame.money > 99999||
        !UniqueIds(frame.sourceGraphs313,1024)||!UniqueIds(frame.waterZombies313,1024)||
        !UniqueIds(frame.heavyZombies313,1024)||!UniqueIds(frame.extendedZombies313,1024)||!UniqueIds(frame.bossZombies361,1024)||!NativeBossRoom366Valid(frame.bossRoom366)||
        !UniqueIds(frame.sourceObstacles313,1024)||!UniqueIds(frame.capturedPlants314,1024)||
        !std::isfinite(frame.sourceGoldDropPoints41)||frame.sourceGoldDropPoints41<0||frame.sourceGoldCurseDueWave41< -1||frame.sourceGoldCurseLeaderWave41< -1||frame.sourceGoldCurseRewardWave41< -1||frame.sourceGoldSpCurseDueWave41< -1||frame.sourceGoldSpCurseRewardWave41< -1||
        !std::isfinite(frame.sourcePoints)||frame.sourcePoints<0||frame.extendedBoard313.ultimateCount<0||frame.extendedBoard313.ultimateFootballDrownCount<0||
        !std::isfinite(frame.extendedBoard313.punishTime)||frame.extendedBoard313.punishTime<0) return false;
    const auto family313=[&](const auto& records,const auto& owns,const auto& valid)
    {
        for(const auto& record:records)
        {
            const auto source=std::find_if(frame.sourceZombies.begin(),frame.sourceZombies.end(),[&](const auto& s){return s.id==record.id;});
            if(source==frame.sourceZombies.end()||!owns(source->data.kind)||!valid(source->data.kind,record.data))return false;
        }
        for(const auto& source:frame.sourceZombies)
            if(owns(source.data.kind)&&std::none_of(records.begin(),records.end(),[&](const auto& v){return v.id==source.id;}))return false;
        return true;
    };
    if(!family313(frame.sourceGraphs313,[](uint16_t k){return !FusionWaterZombie313Kind(k)&&FindFusionSourceGraph313(k)!=nullptr;},Native313GraphViewValid)||
       !family313(frame.waterZombies313,FusionWaterZombie313Kind,Native313WaterViewValid)||
       !family313(frame.heavyZombies313,NativeHeavyZombie313BKind,Native313HeavyViewValid)||
       !family313(frame.extendedZombies313,[](uint16_t k){return FindFusionExtendedZombie313Profile(k)!=nullptr;},Native313ExtendedViewValid)||
       !family313(frame.bossZombies361,FusionBoss361Kind,[](uint16_t k,const FusionBoss361View& v){return v.kind==k&&FusionBoss361ViewValid(v);}))return false;
    const auto& room=frame.bossRoom366;
    if(!frame.bossZombies361.empty()&&!room.enabled)return false;
    if(room.enabled&&NativeFusionRowsForBackground(frame.background)!=5)return false;
    if(!room.enabled&&(room.boss2||room.fastBoard||room.hammerGranted||room.gloveGranted||room.fakeTrophyNext||room.won||room.trophyFake||room.trophyClaimed||
       room.hammerCooldownTicks!=6000||room.trophyId||room.trophyToken||room.trophyAnimationBaseAge||room.enemyCount||room.trophyStartX||room.trophyStartY))return false;
    if((!frame.sourceGraphs313.empty()||!frame.waterZombies313.empty()||!frame.sourceObstacles313.empty())&&frame.background>BACKGROUND_6_BOSS)return false;
    std::set<uint32_t> obstacleTokens;
    for(const auto& record:frame.sourceObstacles313)
    {
        const auto& v=record.data;
        if(!FusionSourceObstacle313ViewValid(v)||!obstacleTokens.insert(v.instanceToken).second||
           std::any_of(frame.projectiles.begin(),frame.projectiles.end(),[&](const auto& p){return p.id==record.id;}))return false;
        const auto owner=std::find_if(frame.sourceZombies.begin(),frame.sourceZombies.end(),[&](const auto& z){return z.id==v.ownerId&&z.data.instanceToken==v.ownerToken;});
        if(v.kind==FusionSourceObstacle313Kind::FootballFlag260&&(owner==frame.sourceZombies.end()||owner->data.kind!=260||!FusionUsesSource41Zombie(260)))return false;
        const uint16_t expected=v.kind==FusionSourceObstacle313Kind::FootballFlag260?260:v.kind==FusionSourceObstacle313Kind::JackboxBomb?239:v.kind==FusionSourceObstacle313Kind::DrownWeapon?20:v.kind==FusionSourceObstacle313Kind::KirovBomb?26:
            v.kind==FusionSourceObstacle313Kind::SuperBall?(v.variant?212:43):40;
        if(owner!=frame.sourceZombies.end()&&v.kind==FusionSourceObstacle313Kind::DrownWeapon&&
           (v.drownSource41!=((FusionUsesSource41Zombie(owner->data.kind)&&(owner->data.kind==51||owner->data.kind==76||owner->data.kind==202||owner->data.kind==240||owner->data.kind==262))||(owner->data.kind>=315&&owner->data.kind<=317)||(owner->data.kind>=333&&owner->data.kind<=335))||v.drownCold41!=(owner->data.kind==51||owner->data.kind==262)||v.drownFree41!=(owner->data.kind==335&&v.variant==0)||
            v.drownDamageAdder41!=(v.targetPlantId?(owner->data.kind==316?100:owner->data.kind==317?300:0):0)))return false;
        FusionExtended347Family ownerFamily;
        const bool machineOwner=owner!=frame.sourceZombies.end()&&(owner->data.kind==40||
            (TryGetFusionExtended347Family(owner->data.kind,ownerFamily)&&ownerFamily==FusionExtended347Family::Machine));
        if(owner!=frame.sourceZombies.end()&&(v.kind==FusionSourceObstacle313Kind::DrownWeapon?
            !FusionDrown343OwnerVariant(owner->data.kind,v.variant):v.kind==FusionSourceObstacle313Kind::KirovBomb?
            (v.kirovDamage41?(owner->data.kind!=327&&owner->data.kind!=328&&owner->data.kind!=329):owner->data.kind!=(v.variant?206:26)):v.kind==FusionSourceObstacle313Kind::MachineBall?
            !machineOwner:v.kind==FusionSourceObstacle313Kind::BossBall? !FusionBoss361Kind(owner->data.kind):unsigned(v.kind)==7?owner->data.kind!=(v.squashGourmet41?133:v.variant?116:115):unsigned(v.kind)==5?owner->data.kind!=(v.spiderSubmarine311?311:221):owner->data.kind!=expected))return false;
    }
    std::set<std::pair<uint16_t,uint32_t>> capturedOriginals;
    for(const auto& record:frame.capturedPlants314)
    {
        const auto& v=record.data;
        if(record.id!=v.ownerId||v.epoch!=frame.epoch||!CapturedSourcePlant314ViewValid(v)||
           !capturedOriginals.insert({v.plantId,v.plantToken}).second)return false;
        const auto owner=std::find_if(frame.sourceZombies.begin(),frame.sourceZombies.end(),[&](const auto& z){return z.id==v.ownerId&&z.data.instanceToken==v.ownerToken&&z.data.kind==45;});
        if(owner==frame.sourceZombies.end())return false;
        const auto original=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto& p){return p.id==v.plantId;});
        if(v.retainedActor?(original==frame.plants.end()||original->data.instanceToken!=v.plantToken||original->data.kind!=v.kind):original!=frame.plants.end())return false;
    }
    if(frame.adventure.enabled)
    {
        const auto*d=FindFusionCampaign41({frame.adventure.sourceMode41,frame.adventure.run.level});
        FusionCampaign41Geometry geometry;if(!d||!TryFusionCampaign41Geometry(*d,geometry)||frame.background!=geometry.background)return false;
    }
    const bool blowReward40=frame.adventure.enabled&&frame.adventure.sourceMode41==10&&SourceStarMissionResult41(frame.adventure.profile.sourceStarMissionResults41,40)==1;
    for(const auto&source:frame.sourceZombies)for(const auto&blow:source.data.sourceBlows41)if(blow.force!=1.f&&!blowReward40)return false;
    for(const auto& record:frame.jackboxZombies300)
    {
        const auto source=std::find_if(frame.sourceZombies.begin(),frame.sourceZombies.end(),
            [&](const auto& value){return value.id==record.id;});
        if(source==frame.sourceZombies.end()||!FusionJackbox300ViewValid(source->data.kind,record.data)||
            !FusionJackbox300RuntimeSpeedValid(source->data.kind,record.data,source->data.originSpeed))return false;
    }
    for(const auto& source:frame.sourceZombies)
        if(FusionJackbox300Kind(source.data.kind)&&std::none_of(frame.jackboxZombies300.begin(),frame.jackboxZombies300.end(),
            [&](const auto& value){return value.id==source.id;}))return false;
    for(const auto& record:frame.nightZombies281)
    {
        const auto source=std::find_if(frame.sourceZombies.begin(),frame.sourceZombies.end(),
            [&](const auto& value){return value.id==record.id;});
        if(source==frame.sourceZombies.end()||!FusionJacksonFamily367Kind(source->data.kind)||!FusionNightZombie281ViewValid(record.data))return false;
    }
    for(const auto& source:frame.sourceZombies)
        if(FusionJacksonFamily367Kind(source.data.kind)&&std::none_of(frame.nightZombies281.begin(),frame.nightZombies281.end(),
            [&](const auto& value){return value.id==source.id;}))return false;
    for(const auto& record:frame.dayZombies273)
    {
        const auto source=std::find_if(frame.sourceZombies.begin(),frame.sourceZombies.end(),
            [&](const auto& value){return value.id==record.id;});
        if(source==frame.sourceZombies.end()||!NativeDayZombie273StateValid(source->data.kind,record.data))return false;
    }
    for(const auto& source:frame.sourceZombies)
        if(FindFusionDayZombie273Profile(source.data.kind)&&std::none_of(frame.dayZombies273.begin(),frame.dayZombies273.end(),
            [&](const auto& value){return value.id==source.id;}))return false;
    const bool committedPhase = frame.selection.phase == FusionBankPhase::Intro || frame.selection.phase == FusionBankPhase::Playing;
    if (frame.selectionCommitted != committedPhase) return false;
    // Source duck variants require the actual Pool/Fog background.
    if(NativeFusionRowsForBackground(frame.background)!=6)
        for(const auto& source:frame.sourceZombies)if(const auto* p=FindFusionZombieProfile(source.data.kind);p&&p->waterOnly)return false;
    if (frame.packets.size() != frame.selection.packets.size()) return false;
    std::set<uint16_t> selectionIds;
    for (const auto& record : frame.packets)
    {
        const auto& v = record.data;
        const bool sourceCard=FusionUsesSource41Plant(v.kind)&&bankPolicy!=FusionBankPolicy::SourceConveyor;
        if(!SourceCardCostFlags41Valid(v.sourceCardCostFlags41)||(!sourceCard&&v.sourceCardCostFlags41))return false;
        if ((bankPolicy==FusionBankPolicy::SourceConveyor?v.owner!=0xff:v.owner>=kFusionBankPlayers) || v.randomOrigin > 10 || !std::isfinite(v.rechargeSeconds)) return false;
        const auto selected = std::find_if(frame.selection.packets.begin(), frame.selection.packets.end(), [&](const auto& p) { return p.id == v.selectionId; });
        if (!v.selectionId || !selectionIds.insert(v.selectionId).second || selected == frame.selection.packets.end() || selected->kind != v.kind || selected->isExtra != v.isExtra ||
            selected->owner != v.owner || selected->randomOrigin != v.randomOrigin || (!sourceCard&&(selected->price != v.price || selected->rechargeSeconds != v.rechargeSeconds))) return false;
        if (v.kind == kFusionNoPlant)
        {
            if (!v.randomOrigin || v.isExtra || v.price || v.rechargeSeconds != 0 || frame.selection.phase == FusionBankPhase::Playing) return false;
            continue;
        }
        const auto card = std::find_if(eligible.begin(), eligible.end(), [&](const auto& c) { return c.kind == v.kind && c.isExtra == v.isExtra; });
        if (!SupportedPlant(v.kind) || card == eligible.end() || (!sourceCard&&(v.price != FusionBankPacketCost(card->baseCost, v.randomOrigin) || v.rechargeSeconds != card->rechargeSeconds))||v.rechargeSeconds<0||double(v.rechargeSeconds)*100.>(std::numeric_limits<int>::max)()) return false;
    }
    std::set<uint32_t> instanceTokens;
    for (const auto& record : frame.plants)
    {
        const auto& v = record.data;
        const bool validOwner = v.owner < kFusionBankPlayers || (v.owner == LawnNet::NET_SHARED_OWNER && v.packetId == 0);
        if (!v.instanceToken || !instanceTokens.insert(v.instanceToken).second ||
            !SupportedPlant(v.kind) || !validOwner || !NativePlantAbilityCooldown41Valid(v) ||
            !NativePlantSourceTags41Valid(v)||!NativePlantSourceDamage41Valid(v)||
            !NativeSnapshotPlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v)||v.randomOrigin > 10 ||
            (bankPolicy==FusionBankPolicy::SourceConveyor&&v.randomOrigin) || (!v.packetId && v.randomOrigin) ||
            (v.productionTicks < 0 && !(v.kind==924 && v.productionTicks==-100)) || v.productionTicks > 1000000 || v.pendingProductionTicks < 0 || v.pendingProductionTicks > 1000000 ||
            !std::isfinite(v.idleSeconds) || v.idleSeconds < 0 || v.idleSeconds > 10000000 ||
            !std::isfinite(v.shootSeconds) || v.shootSeconds < -1 || v.shootSeconds > 10000000 ||
            !FusionNativeAnimationSpeedValid(v.kind, v.animationSpeed) || !ValidNativeAncestry(v,frame.sourceMagicSnowUpgrade41)) return false;
        if(FusionUsesSource41Plant(v.kind)?(v.sourceSnapshotMaximum41<=0||(v.kind!=228&&!NativeSourcePlantNegativeHealth41(v)&&v.sourceSnapshotHealth41<0)):(v.sourceSnapshotHealth41!=0||v.sourceSnapshotMaximum41!=0))return false;
        if(FusionUsesSource41Plant(v.kind)&&FindSourceThrowerEmission41(v.kind)&&bool(v.waterTargetId)!=bool(v.waterTargetToken))return false;
        if(FusionUsesSource41Plant(v.kind)&&SourceTower41Kind(v.kind)){
            if(!v.sourceAttack41.timeline.ready||!SourceTower41GraphValid(v.kind,v.sourceAttack41,v.batchShotCount)||
               v.productionTicks||v.pendingProductionTicks||((v.kind==356||v.kind==357)?bool(v.waterTargetId)!=bool(v.waterTargetToken):v.waterTargetId||v.waterTargetToken))return false;continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1064){
            if(v.damageStage||v.batchMode||v.batchRageTicks||v.batchBagCount||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.waterTargetId||v.waterTargetToken||
               !SourceThreeSpikeAttack41Valid(v.sourceAttack41,v.batchShotCount))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1484){
            if(v.damageStage||v.batchMode||v.batchRageTicks||v.batchBagCount||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.waterTargetId||v.waterTargetToken||
               !SourceGloomGatling41AttackValid(v.sourceAttack41,v.batchShotCount))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&FindSourceShooterGraphLeaf41Profile(v.kind)){
            if(v.damageStage||v.batchMode||v.batchRageTicks||v.batchBagCount||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.waterTargetId||v.waterTargetToken||
               !SourcePlantGraph41TimelineValid(*FindSourceShooterGraphLeaf41Profile(v.kind),v.sourceAttack41.timeline,v.batchShotCount,false))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&SourceSPThree41Kind(v.kind)){
            if(v.damageStage||v.batchMode||v.batchRageTicks||v.batchBagCount||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.waterTargetId||v.waterTargetToken||
               !SourceSPThree41AttackValid(v.kind,v.sourceAttack41,v.batchShotCount))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&SourceGatlingLeaf41Kind(v.kind)){
            if(v.damageStage||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.waterTargetId||v.waterTargetToken||
               !SourceGatlingLeaf41AttackValid(v.kind,v.sourceAttack41,v.batchShotCount,v.batchMode,v.batchBagCount))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1423){
            if(v.damageStage>2||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.waterTargetId||v.waterTargetToken||
               v.shootSeconds!=-1||!v.sourceAttack41.timeline.ready||!SourceNutGatling1423AttackValid41(v.sourceAttack41,v.batchShotCount,v.batchMode,v.batchBagCount))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1271){
            if(v.damageStage||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.waterTargetId||v.waterTargetToken||
               !SourceThreeGatling1271AttackValid41(v.sourceAttack41,v.batchShotCount,v.batchMode,v.batchBagCount,v.shootSeconds,v.sourceSideOutgoing1271_41,v.sourceSideFade1271_41))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&FindSourceSeaMelee5_41Profile(v.kind)){
            if((v.kind==960&&(!SourceSea960_41ExactValid(v.sourceSea960_41)||v.sourceSea960_41.stemSortingRow>=NativeFusionRowsForBackground(frame.background)))||!v.sourceAttack41.timeline.ready||!SourceSeaMelee5Attack41Valid(v.kind,v.sourceAttack41,v.batchShotCount)||
               v.batchMode||v.batchBagCount||v.batchRageTicks||v.damageStage||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.waterTargetId||v.waterTargetToken)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1302){
            if(v.sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter||!v.sourceAttack41.timeline.ready||!SourceShooter33TimelineValid41(v.kind,v.sourceAttack41.timeline,v.batchShotCount)||
               v.batchMode>1||v.batchBagCount||v.batchRageTicks||v.damageStage||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.waterTargetId||v.waterTargetToken)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&SourceGrave41Kind(v.kind)){
            if(!v.sourceAttack41.timeline.ready||!SourceGrave41AttackValid(v.sourceAttack41,v.batchShotCount)||
               !SourceGrave41OffsetValid(v.kind,true,v.sourceGraveOffsetY41)||v.batchMode||v.batchBagCount||v.batchRageTicks||
               v.damageStage||v.productionTicks||v.pendingProductionTicks||v.waterTargetId||v.waterTargetToken||
               (v.shootSeconds!=-1&&(v.shootSeconds<0||v.shootSeconds>4.511f)))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1401){
            if(!v.sourcePotathisom41.ready||!SourcePotathisom41FieldsValid(v.kind,true,v.sourcePotathisom41)||
               !v.sourceAttack41.timeline.ready||!SourceIceMine1401AttackValid41(v.sourceAttack41,v.batchShotCount)||
               !SourceReactive41ClockValid(1401,v.sourceAttribute41)||(v.batchMode!=0&&v.batchMode!=29&&v.batchMode!=30)||v.batchBagCount||v.batchRageTicks||v.damageStage||
               v.productionTicks||v.pendingProductionTicks||v.waterTargetId||v.waterTargetToken||v.shootSeconds!=-1||v.idleSeconds)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==983){
            if(!v.sourcePotathisom41.ready||!SourcePotathisom41FieldsValid(v.kind,true,v.sourcePotathisom41)||
               !v.sourceAttack41.timeline.ready||!SourceDeathMine983AttackValid41(v.sourceAttack41,v.batchShotCount)||
               !SourceReactive41ClockValid(983,v.sourceAttribute41)||v.batchMode||v.batchBagCount||v.batchRageTicks||v.damageStage||
               v.productionTicks||v.pendingProductionTicks||v.waterTargetId||v.waterTargetToken||v.shootSeconds!=-1)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1364){
            if(!v.sourcePotathisom41.ready||!SourcePotathisom41FieldsValid(v.kind,true,v.sourcePotathisom41)||
               !v.sourceAttack41.timeline.ready||!SourcePotathisom41AttackValid(v.sourceAttack41,v.batchShotCount)||
               v.batchMode||v.batchBagCount||v.batchRageTicks||v.damageStage||v.productionTicks||v.pendingProductionTicks||
               v.waterTargetId||v.waterTargetToken||v.shootSeconds!=-1)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1232){
            if(!v.sourceKelpMine1232_41.ready||!SourceKelpMine1232FieldsValid41(v.kind,true,v.sourceKelpMine1232_41)||
               !v.sourceAttack41.timeline.ready||!SourceKelpMine1232AttackValid41(v.sourceAttack41,v.batchShotCount)||
               (v.batchMode!=0&&v.batchMode!=20)||v.batchBagCount||v.batchRageTicks||v.damageStage||v.productionTicks||v.pendingProductionTicks||
               bool(v.waterTargetId)!=bool(v.waterTargetToken)||v.shootSeconds!=-1||v.idleSeconds||
               (bool(v.batchMode)!=v.sourceKelpMine1232_41.grabbing))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&SourceSquashTail4Kind41(v.kind)){
            if(!v.sourceSquashTail4_41.ready||!SourceSquashTail4FieldsValid41(v.kind,true,v.sourceSquashTail4_41)||
               !v.sourceAttack41.timeline.ready||!SourceSquashTail4AttackValid41(v.kind,v.sourceAttack41,v.batchShotCount)||
               v.batchMode||v.batchBagCount||v.batchRageTicks||v.damageStage||v.productionTicks||v.pendingProductionTicks||
               bool(v.waterTargetId)!=bool(v.waterTargetToken)||v.shootSeconds!=-1||v.idleSeconds)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1007){
            if(!v.sourcePeaMine1007_41.ready||!SourcePeaMine1007FieldsValid41(v.kind,true,v.sourcePeaMine1007_41)||
               !v.sourceAttack41.timeline.ready||!SourcePeaMine1007AttackValid41(v.sourceAttack41,v.batchShotCount)||
               v.batchMode||v.batchBagCount||v.batchRageTicks||v.damageStage||v.productionTicks||v.pendingProductionTicks||
               v.waterTargetId||v.waterTargetToken||v.shootSeconds!=-1)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&SourceSeaMine41Kind(v.kind)){
            if(!v.sourceSeaMine41.ready||!SourceSeaMine41StateValid(v.sourceSeaMine41)||v.sourceAttack41.timeline.ready||
               v.sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly||v.batchShotCount||v.batchMode||v.batchBagCount||v.batchRageTicks||
               v.damageStage||v.productionTicks||v.pendingProductionTicks||v.waterTargetId||v.waterTargetToken||
               (v.shootSeconds!=-1&&(v.shootSeconds<0||v.shootSeconds>=.1f)))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&(v.kind==4000||v.kind==4001)){
            if(!SourcePlantwalker41Valid(v.kind,v.sourcePlantwalker41)||!SourceNightWalker41AttackValid(v.kind,v.sourceAttack41,v.batchShotCount)||
               !SourceReactive41ClockValid(v.kind,v.sourceAttribute41)||v.sourceAttributeCount41||v.batchMode||v.batchBagCount||v.batchRageTicks||(v.kind==4001?v.damageStage>2:v.damageStage!=0)||
               v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||((v.waterTargetId==0)!=(v.waterTargetToken==0)))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&SourceTumble41Kind(v.kind)){
            if(!SourcePlantwalker41Valid(v.kind,v.sourcePlantwalker41)||!SourcePlantwalker41AttackValid(v.sourceAttack41,v.batchShotCount)||
               !SourceReactive41ClockValid(v.kind,v.sourceAttribute41)||v.sourceAttributeCount41||v.batchMode||v.batchBagCount||v.batchRageTicks||
               v.damageStage||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||((v.waterTargetId==0)!=(v.waterTargetToken==0)))return false;
            if(!v.sourcePlantwalker41.startMove&&(v.sourceAttack41.timeline.phase!=SourceAttackPhase41::ShooterEmpty||v.waterTargetId))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1227){
            if(!v.sourceAttack41.timeline.ready||!SourceLotusAloes1227AttackValid41(v.sourceAttack41,v.batchShotCount)||
               !SourceReactive41ClockValid(1227,v.sourceAttribute41)||v.batchMode||v.batchBagCount||v.batchRageTicks||v.damageStage||
               v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.waterTargetId||v.waterTargetToken)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1426){
            if(v.sourceAttack41.timeline.ready||v.sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly||
               !SourceReactive41ClockValid(1426,v.sourceAttribute41)||v.batchShotCount||v.batchMode||v.batchBagCount||v.batchRageTicks||v.damageStage||
               v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.idleSeconds<0||v.idleSeconds>=2||v.waterTargetId||v.waterTargetToken)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1353){
            if(!v.sourceAttack41.timeline.ready||!SourcePotatoSquashBody1353AttackValid41(v.sourceAttack41,v.batchShotCount)||
               !SourceReactive41ClockValid(1353,v.sourceAttribute41)||(v.batchMode!=0&&v.batchMode!=29)||v.batchBagCount||v.batchRageTicks||v.damageStage||
               v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.idleSeconds<0||v.idleSeconds>=2.0166667f||v.waterTargetId||v.waterTargetToken)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1170){
            if(!v.sourceAttack41.timeline.ready||!SourcePotatoPuff1170AttackValid41(v.sourceAttack41,v.batchShotCount)||
               !SourcePotatoPuff1170ClockValid41(v.sourceAttribute41)||v.batchMode>1||v.batchBagCount||v.batchRageTicks||v.damageStage||
               v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.idleSeconds||v.waterTargetId||v.waterTargetToken)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1043){
            if(!v.sourceAttack41.timeline.ready||!SourceDoomFume1043AttackValid41(v.sourceAttack41,v.batchShotCount)||
               !SourceReactive41ClockValid(1043,v.sourceAttribute41)||(v.batchMode!=0&&v.batchMode!=15)||v.batchBagCount||v.batchRageTicks||v.damageStage||
               v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.idleSeconds||v.waterTargetId||v.waterTargetToken)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==250){
            if(!v.sourceAttack41.timeline.ready||!SourcePresentZombie250AttackValid41(v.sourceAttack41,v.batchShotCount)||
               !NativePlantSourceAttribute41Valid(v)||v.batchMode||v.batchBagCount||v.batchRageTicks||v.damageStage||
               v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.idleSeconds||v.waterTargetId||v.waterTargetToken)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==243){
            if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v)||
               !SourceHamburger243Stage41(v.sourcePlantStage41))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&(SourceShooterTail5Kind41(v.kind)||v.kind==312||v.kind==979)){
            if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;
            if(v.kind==312&&!SourceJalaGatling312SideValid41(v.sourceJalaGatling312_41))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&SourceDirectShooterTail8Kind41(v.kind)){
            if(!v.sourceAttack41.timeline.ready||!SourceDirectShooterTail8AttackValid41(v.kind,v.sourceAttack41,v.batchShotCount)||
               !SourceDirectShooterTail8SideValid41(v.kind,v.sourceDirectShooterTail8_41)||v.batchRageTicks||v.damageStage||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||
               (v.kind==1175?((v.batchMode!=0&&v.batchMode!=15)||v.batchBagCount||bool(v.waterTargetId)!=bool(v.waterTargetToken)):
                (v.batchMode<39||v.batchMode>41||v.batchBagCount>15||v.waterTargetId||v.waterTargetToken)))return false;
            if(v.kind==1175&&v.waterTargetId&&!std::any_of(frame.zombieIdentities.begin(),frame.zombieIdentities.end(),[&](const auto&z){return z.id==v.waterTargetId&&z.data==v.waterTargetToken;}))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&FindSourceSniperLeaves41Profile(v.kind)){
            if(!v.sourceAttack41.timeline.ready||!SourceSniperLeaves41AttackValid(v.kind,v.sourceAttack41,v.batchShotCount)||
               !SourceSniperLeaves41FieldsValid(v.kind,true,v.sourceSniperLeaves41)||v.batchBagCount||v.batchRageTicks||v.damageStage||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||(v.kind==309?bool(v.waterTargetId)!=bool(v.waterTargetToken):v.waterTargetId||v.waterTargetToken)||
               (v.kind==946?(v.batchMode!=8&&v.batchMode!=28):v.kind==1290?(v.batchMode!=0&&v.batchMode!=25):v.batchMode!=0))return false;
            if(v.kind==946&&!SourceSniperLeaves946SecondaryValid41(v.sourceSniperLeaves41.secondary,v.sourceSniperLeaves41.secondaryEvents))return false;
            if(v.kind==309){
                if(!SourceSniperLeaves309SecondaryValid41(v.sourceSniperLeaves41.secondary,v.sourceSniperLeaves41.secondaryEvents))return false;
                if(v.waterTargetId&&!std::any_of(frame.zombieIdentities.begin(),frame.zombieIdentities.end(),[&](const auto&z){return z.id==v.waterTargetId&&z.data==v.waterTargetToken;}))return false;
            }
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==219){if(!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==961){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&(v.kind==1234||v.kind==5004)){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1487){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceGiftUtility41Kind(v.kind)){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==973){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==34){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==311){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==909){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceUltimateTorch41Kind(v.kind)){if(!v.sourceAttribute41.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==218){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1202){if(!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v)||v.sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly||v.sourceAttack41.timeline.ready||v.batchMode||v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.waterTargetId||v.waterTargetToken)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1150){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!v.sourceAttribute41.ready||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1307){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==236){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!v.sourceAttribute41.ready||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceThreePeaterLeaf41Kind(v.kind)){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1372){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!v.sourceAttribute41.ready||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1237){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1337){if(!v.sourceAttribute41.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1417){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1459){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1458){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&(v.kind==940||v.kind==1303||SourceCornFume41Kind(v.kind))){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1198){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceUltimateChomper41Kind(v.kind)){
            if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&SourcePeaPult41Kind(v.kind)){
            if(!SourcePeaPult41AttackValid(v.kind,v.sourceAttack41,v.batchShotCount)||!SourcePeaPult41FieldsValid(v.kind,true,v.sourcePeaPult41)||v.sourcePlantStage41<0||v.sourcePlantStage41>15||
               v.batchMode||v.batchBagCount||v.batchRageTicks||v.damageStage||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||bool(v.waterTargetId)!=bool(v.waterTargetToken))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1409){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==926){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceSolarLunar41Kind(v.kind)){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceCabbageCannon41Kind(v.kind)){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==943){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1500){
            if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&SourceCactus4Kind41(v.kind)){
            if(!v.sourceAttack41.timeline.ready||!SourceCactus4Attack41Valid(v.kind,v.sourceAttack41,v.batchShotCount)||
               !SourceCactus4_41FieldsValid(v.kind,true,v.sourceCactus4_41)||(SourceUltimateCactus4Kind41(v.kind)?(v.batchMode!=0&&v.batchMode!=13):v.batchMode!=0)||v.batchBagCount||v.batchRageTicks||v.damageStage||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.waterTargetId||v.waterTargetToken)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&SourceLanternPea41Kind(v.kind)){
            if(!v.sourceAttack41.timeline.ready||!SourceLanternPea41AttackValid(v.kind,v.sourceAttack41,v.batchShotCount)||
               !SourceLanternPea41AttributeValid(v.sourceAttribute41,v.sourceAttributeCount41)||v.batchMode||v.batchBagCount||v.batchRageTicks||v.damageStage||
               v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.waterTargetId||v.waterTargetToken)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1204){
            if(!v.sourceAttack41.timeline.ready||!SourceBloverUmbrella1204AttackValid41(v.sourceAttack41,v.batchShotCount)||
               (v.batchMode!=0&&v.batchMode!=19)||v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.damageStage||v.waterTargetId||v.waterTargetToken)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&SourceCornUmbrella41Kind(v.kind)){
            if(!v.sourceAttack41.timeline.ready||!SourceCornUmbrellaAttack41Valid(v.kind,v.sourceAttack41,v.batchShotCount)||
               !SourceCornUmbrellaLayer41Valid(v.kind,true,v.sourceCornUmbrellaLayer41)||v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.damageStage||v.waterTargetId||v.waterTargetToken||
               ((v.kind==975||v.kind==1301)?(v.batchMode!=0&&v.batchMode!=25):v.batchMode!=0))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1370){if(!v.sourcePuffSquash1370_41.ready||!SourcePuffSquash1370Valid41(v.sourcePuffSquash1370_41)||!v.sourceAttack41.timeline.ready||!SourcePuffSquash1370AttackValid41(v.sourceAttack41,v.batchShotCount)||v.batchMode||v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.damageStage||v.waterTargetId||v.waterTargetToken||v.idleSeconds)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceSquashRemainder41Kind(v.kind)){if(!v.sourceAttack41.timeline.ready||!SourceSquashRemainderAttack41Valid(v.kind,v.sourceAttack41,v.batchShotCount)||v.batchMode||v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.damageStage||!v.sourceAttribute41.ready||(v.kind==1495?!SourceUmbrellaSquash1495Valid41(v.sourceUmbrellaSquash1495_41):!SourceFumeSquash1498Valid41(v.sourceFumeSquash1498_41)))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.sourceAttack41.policy==SourcePlantAttack41Policy::Shooter){
            if(!v.sourceAttack41.timeline.ready||v.batchMode||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.waterTargetId||v.waterTargetToken)return false;
            if(SourceShooterGrowth3_41Kind(v.kind)){if(v.batchBagCount||v.damageStage||!NativePlantSourceAttack41Valid(v))return false;}
            else if(SourceUltimateMelon914Kind41(v.kind)){if(v.batchBagCount||v.damageStage||!SourceUltimateMelon914AttackValid41(v.kind,v.sourceAttack41,v.batchShotCount))return false;}
            else if(SourceGatling41Kind(v.kind)){if(v.batchBagCount>1||(v.kind==985?v.damageStage!=0:v.damageStage>2)||!SourceGatling41AttackValid(v.kind,v.sourceAttack41,v.batchShotCount))return false;}
            else if(!FindSourceShooter33Profile41(v.kind)||v.batchBagCount||((v.kind==1004||v.kind==1295||v.kind==1312)?v.damageStage>2:v.damageStage!=0)||
                    !SourceShooter33TimelineValid41(v.kind,v.sourceAttack41.timeline,v.batchShotCount))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&(v.kind==970||v.kind==1238)){
            if(v.sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly||v.batchMode||v.batchShotCount||v.batchBagCount||v.batchRageTicks||
               v.productionTicks||v.pendingProductionTicks||v.waterTargetId||v.waterTargetToken)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&SourceHypnoPumpkin41Kind(v.kind)){
            if(!SourceHypnoPumpkin41StateValid(v.kind,v.sourceAttributeCount41,v.batchMode,v.sourceHypnoPumpkinTimer41)||
               v.sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly||v.sourceAttack41.timeline.ready||!SourceShooterParent41Fresh(v.sourceAttack41.parent)||
               v.batchShotCount||v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||
               bool(v.waterTargetId)!=bool(v.waterTargetToken)||(v.kind==967&&v.damageStage))return false;
            continue;
        }
        if (v.kind == 1006 ? (v.producerRewardFlags & ~kFusionSunNutRewardMask) != 0 : v.producerRewardFlags != 0) return false;
        if (!FusionDeathFlagsValid(v.kind, v.deathEventFlags,FusionUsesSource41Plant(v.kind))) return false;
        if (v.kind == 1012 || v.kind==1129 || v.kind==1147 || v.kind==1164 || FindFusionStrongChomperProfile(v.kind) || FusionDefenderHasDamageStages(v.kind) || IsFusionAction266Rock(v.kind) || v.kind == 29 ? v.damageStage > 2 : v.damageStage != 0) return false;
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1188){if(v.productionTicks||v.pendingProductionTicks||v.batchShotCount||v.batchRageTicks||v.batchBagCount||v.batchMode||v.shootSeconds!=-1)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1368){if(v.productionTicks||v.pendingProductionTicks||v.batchRageTicks||v.batchBagCount||v.waterTargetId||v.waterTargetToken||!SourceGoldIce41PhaseValid(v.batchMode,v.batchShotCount,v.shootSeconds))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==990){if(v.productionTicks||v.pendingProductionTicks||v.batchMode>1||v.batchShotCount>=500||v.batchBagCount||v.batchRageTicks||v.shootSeconds!=-1||v.waterTargetId||v.waterTargetToken||v.sourceJalaPuffShield41.row>=NativeFusionRowsForBackground(frame.background))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&(v.kind==305||v.kind==364||v.kind==995||v.kind==1277)){if(v.productionTicks||v.pendingProductionTicks||v.batchMode||v.batchShotCount||v.batchBagCount||v.batchRageTicks||v.shootSeconds!=-1||v.waterTargetId||v.waterTargetToken)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==981){if(v.productionTicks||v.pendingProductionTicks||v.waterTargetId||v.waterTargetToken||!SourceUltimateIceDoom41PhaseValid(v.sourceAttributeCount41,v.batchMode,v.batchShotCount,v.batchBagCount,v.batchRageTicks,v.shootSeconds,kNativeFusionColumns,NativeFusionRowsForBackground(frame.background)))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==992){if(v.productionTicks||v.pendingProductionTicks||v.batchRageTicks||!SourceUltimateIce41PhaseValid(v.batchMode,v.batchShotCount,v.batchBagCount,v.shootSeconds,v.sourceIceShroomAttackSpeed41)||bool(v.waterTargetId)!=bool(v.waterTargetToken))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==977){if(v.productionTicks||v.pendingProductionTicks||v.batchRageTicks||v.batchBagCount||v.batchShotCount>=500||v.batchMode||v.waterTargetId||v.waterTargetToken||v.shootSeconds!=-1)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1212){if(v.productionTicks||v.pendingProductionTicks||v.batchRageTicks||v.batchBagCount||v.batchShotCount||v.batchMode||v.waterTargetId||v.waterTargetToken||v.shootSeconds!=-1)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1196){if(v.productionTicks||v.pendingProductionTicks||v.batchShotCount||v.batchRageTicks||v.batchBagCount||(v.batchMode!=0&&v.batchMode!=17))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&(v.kind==2||v.kind==40)){if(v.productionTicks||v.pendingProductionTicks||v.batchShotCount||v.batchRageTicks||v.batchBagCount||v.batchMode||v.waterTargetId||v.waterTargetToken||v.shootSeconds!=-1)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1384){if(v.productionTicks||v.pendingProductionTicks||v.batchShotCount||v.batchRageTicks||v.batchBagCount||v.batchMode>1||v.waterTargetId||v.waterTargetToken||(v.batchMode?(v.shootSeconds<0||v.shootSeconds>1.02f):v.shootSeconds!=-1))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceLotus41Kind(v.kind)){if(v.productionTicks||v.pendingProductionTicks||v.batchShotCount||v.batchRageTicks>1||v.batchBagCount>1||v.batchMode>1||(v.batchMode?(v.shootSeconds<0||v.shootSeconds>2):(v.shootSeconds!=-1)))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==957){if(!v.sourceWinterMelon95741.ready||v.animationSpeed<.9f||v.animationSpeed>1.1f)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&FindSourceThrower41(v.kind)){
            if(v.sourceAttack41.policy!=SourcePlantAttack41Policy::Thrower||!v.sourceAttack41.timeline.ready||
               !SourceThrower41TimelineExactValid(v.kind,v.sourceAttack41)||v.batchShotCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||
               (v.kind==1363?v.batchBagCount>1:v.batchBagCount!=0)||
               (v.kind==1375?(v.batchMode!=(v.sourceIceCabbage41.phase?25:0)):v.batchMode!=0))return false;
            const float interval=v.sourceAttack41.interval;
            if(v.kind==1375?(v.sourceIceCabbage41.phase==1?(interval!=.2f&&interval!=2.f&&interval!=3.f):(interval!=2.f&&interval!=3.f)):
                v.kind==1439?(interval!=1.5f&&interval!=2.25f):v.kind==1378?(interval!=2.f&&interval!=3.f):
                v.kind==1491?(interval!=1.f&&interval!=.67f):interval!=3.f)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&SourceLichen41Kind(v.kind)){if(!v.sourceLichen41.ready||v.sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly||v.batchShotCount||v.batchMode||v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourcePumpkinAttack41Kind(v.kind)){
            if(!SourcePumpkinTimeline41Valid(v.kind,v.sourceAttack41.timeline,v.batchShotCount)||!SourceShooterParent41Fresh(v.sourceAttack41.parent)||
               v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.waterTargetId||v.waterTargetToken||v.shootSeconds!=-1||v.idleSeconds!=0||
               (v.kind==1327?(v.batchMode>2||v.sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly):
                (v.batchMode||v.sourceAttack41.policy!=SourcePlantAttack41Policy::PlainPlant)))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1318){
            if(!SourcePeaPumpkinTimeline41Valid(v.sourceAttack41.timeline,v.batchShotCount)||v.batchMode||v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.waterTargetId||v.waterTargetToken||v.shootSeconds!=-1)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1374){
            if(!SourceSquashDrone41TimelineValid(v.sourceAttack41.policy,v.sourceAttack41.timeline)||v.batchMode!=SourceSquashDrone41Status(v.sourceAttack41.timeline)||
               v.batchShotCount||v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.waterTargetId||v.waterTargetToken||v.shootSeconds!=-1||v.idleSeconds!=0)return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&(v.kind==1413||v.kind==1435||v.kind==1436)){
            if(v.batchShotCount||v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.waterTargetId||v.waterTargetToken||
               (v.kind==1413?(v.batchMode>2||v.shootSeconds<0||v.sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly):
                (v.batchMode||v.shootSeconds!=-1)))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1208){if(!v.sourcePortalPea41.ready||v.sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly||v.batchShotCount||v.batchMode||v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceShooterGroup41Kind(v.kind)){if(v.batchShotCount||v.batchMode||v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceOrdinaryCurse3500Kind41(v.kind)){if(!SourceOrdinaryCurse3500AttackValid41(v.sourceAttack41)||!SourceOrdinaryCurse3500ClockValid41(v.sourceAttribute41)||v.animationSpeed<.9f||v.animationSpeed>1.1f)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==956){if(!SourceDeathChomper956AttackValid41(v.sourceAttack41,v.batchShotCount)||!NativePlantSourceAttribute41Valid(v)||(v.batchMode!=0&&v.batchMode!=22)||v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==927){if(!SourceUltimateGatling927AttackValid41(v.sourceAttack41,v.batchShotCount)||!SourceUltimateGatling41StateValid(927,true,v.sourceUltimateGatling41)||(v.batchMode!=0&&v.batchMode!=8)||v.batchBagCount>1||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==924){if(!FusionHypno269PlantStateValid(v.kind,v.batchMode,v.batchBagCount,0,v.idleSeconds,v.shootSeconds,v.animationSpeed,v.batchShotCount)||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&(v.kind==900||v.kind==917)){if(v.batchMode||v.batchBagCount>5||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.batchShotCount||v.shootSeconds>FusionSummonPlants269MaximumDuration(v.kind,v.animationSpeed)+.02f)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1199){if(v.batchMode!=0&&v.batchMode!=18)return false;if(v.batchShotCount||v.batchRageTicks||v.batchBagCount||v.pendingProductionTicks||v.productionTicks>100||v.shootSeconds!=-1)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceTorch41MainKind(v.kind)){if(v.batchRageTicks||v.batchBagCount||v.batchMode||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==228){if((v.batchMode!=0&&v.batchMode!=25)||v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||!v.sourceAttack41.timeline.ready||!SourceNecroflame228AttackValid41(v.sourceAttack41,v.batchShotCount))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==978){
            if(v.sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly||v.sourceAttack41.timeline.ready||!SourceShooterParent41Fresh(v.sourceAttack41.parent)||v.batchShotCount||v.batchMode||v.batchRageTicks||v.batchBagCount||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.damageStage||v.waterTargetId||v.waterTargetToken)return false;continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==950){if(!v.sourceProducer41.ready||v.productionTicks||v.pendingProductionTicks||v.batchShotCount||v.batchMode>1||v.batchBagCount!=65535||v.batchRageTicks||v.shootSeconds!=-1||v.waterTargetId||v.waterTargetToken)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceProducer41Kind(v.kind)){
            if(!v.sourceProducer41.ready||v.productionTicks||v.pendingProductionTicks||v.batchShotCount||v.batchMode||v.batchBagCount||v.batchRageTicks||v.shootSeconds!=-1||v.waterTargetId||v.waterTargetToken)return false;continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&(v.kind==1396||v.kind==1397)){if(v.batchMode!=1||v.productionTicks||v.pendingProductionTicks||v.batchShotCount||v.batchRageTicks||v.batchBagCount||v.shootSeconds!=-1)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceScaredy41MainKind(v.kind)){if(!v.sourceScaredy41.ready||v.productionTicks||v.pendingProductionTicks||v.batchShotCount||v.batchRageTicks||v.batchBagCount||v.batchMode||v.shootSeconds!=-1)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&(v.kind==1297||v.kind==1305)){if(v.productionTicks||v.pendingProductionTicks||v.batchShotCount||v.batchRageTicks||v.batchMode>1||v.batchBagCount>3||(v.batchMode?(v.shootSeconds<0||v.shootSeconds>(v.kind==1297?1.78f:1.01f)):(v.batchBagCount||v.shootSeconds!=-1)))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceBlover41Kind(v.kind))
        {const float speed=v.kind==1086?1:v.animationSpeed;if(v.productionTicks||v.pendingProductionTicks||(v.kind==1348?v.batchMode>1:v.kind==1176?(v.batchMode!=0&&v.batchMode!=9):v.batchMode!=0)||v.batchBagCount||(v.kind==1348?v.batchShotCount>72:v.batchShotCount!=0)||v.batchRageTicks||v.shootSeconds<0||v.shootSeconds>(SourceBlover41PulseKind(v.kind)?11.f:v.kind==1176?5.f:2.f)+.48333332f/speed+.02f)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&(v.kind==1165||v.kind==1168||v.kind==1292||v.kind==1331)){if(v.batchShotCount>uint32_t((std::numeric_limits<int>::max)())||v.batchBagCount>1||v.batchRageTicks>500||v.batchMode>1||bool(v.batchMode)!=bool(v.batchRageTicks)||v.productionTicks||v.pendingProductionTicks)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceDoomShooter41MainKind(v.kind))
        {if(!v.sourceDoomShooter41.ready||v.productionTicks||v.pendingProductionTicks||v.batchMode||v.batchBagCount||v.batchRageTicks||(v.kind==1194?v.batchShotCount>60:v.kind==1440?v.batchShotCount!=0:v.batchShotCount>=16)||(v.shootSeconds>=0&&v.shootSeconds>FusionShooterDuration(*FindSourceDoomShooter41Timing(v.kind),v.animationSpeed)+.02f))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceSpruce41Kind(v.kind)){if(!v.sourceSpruce41.ready)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceSniper41Kind(v.kind))
        {if(!v.sourceSniper41.ready||v.sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly||v.productionTicks||v.pendingProductionTicks||((v.kind==1478||v.kind==986)?(v.batchMode!=0&&v.batchMode!=25):v.batchMode!=0)||v.batchBagCount||v.batchShotCount||v.batchRageTicks||(v.shootSeconds>=0&&v.shootSeconds>FusionShooterDuration(*FindSourceSniper41Timing(v.kind),v.animationSpeed)+.02f))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1357){if(!v.sourceScaredyPot41.ready||v.productionTicks||v.pendingProductionTicks||v.batchMode||v.batchBagCount||v.batchShotCount||v.batchRageTicks||v.shootSeconds!=-1)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceKelpCore41Kind(v.kind)){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        const bool waterCapture=(FusionUsesSource41Plant(v.kind)&&SourceTangle41MainKind(v.kind))||v.kind==1175||v.kind==15||v.kind==1049||v.kind==1156||v.kind==1050||v.kind==1051||v.kind==1056||v.kind==1066;
        if(!waterCapture&&!(FusionUsesSource41Plant(v.kind)&&FindSourceThrowerEmission41(v.kind))&&(v.waterTargetId||v.waterTargetToken))return false;
        if(FusionUsesSource41Plant(v.kind)&&SourceDerivedFume41Kind(v.kind)){if(v.productionTicks||v.pendingProductionTicks||(v.kind==1395?v.batchBagCount>2:v.batchBagCount!=0)||v.batchRageTicks||v.batchShotCount||(v.kind==1193?(v.batchMode!=0&&v.batchMode!=16):(v.batchMode!=0&&v.batchMode!=25))||(v.shootSeconds>=0&&v.shootSeconds>1.01f/v.animationSpeed))return false;continue;}
        if(IsFusionLastPlants269Kind(v.kind))
        {if(!FusionLastPlants269StateValid(v.kind,v.batchShotCount,v.batchRageTicks,v.batchBagCount,v.batchMode,v.damageStage)||
            !FusionLastPlants269ClockValid(v.kind,v.productionTicks,v.pendingProductionTicks,v.animationSpeed,v.shootSeconds)||
            (v.kind==1056&&!FusionWater268CaptureStateValid(v.kind,v.batchMode,v.productionTicks,v.pendingProductionTicks,v.waterTargetId,v.waterTargetToken,v.animationSpeed)))return false;continue;}
        if(v.kind==909||v.kind==926||v.kind==918)
        {if(!FusionWorldRemainder269PlantStateValid(v.kind,v.batchShotCount,v.batchRageTicks,v.batchBagCount,v.batchMode,v.damageStage)||
            !FusionWorldRemainder269ClockValid(v.kind,v.productionTicks,v.pendingProductionTicks,v.animationSpeed,v.shootSeconds))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceElementWallNut41Kind(v.kind)){
            if(!v.sourceAttack41.timeline.ready||!SourceElementWallNutAttack41Valid(v.kind,v.sourceAttack41,v.batchShotCount)||!v.sourceAttribute41.ready||
               v.productionTicks||v.pendingProductionTicks||v.batchBagCount||v.batchRageTicks||v.waterTargetId||v.waterTargetToken||
               v.shootSeconds!=-1||v.animationSpeed<.9f||v.animationSpeed>1.1f||v.damageStage||
               (v.kind==997?v.batchMode!=0:v.batchMode!=((v.sourceAttack41.timeline.phase==SourceAttackPhase41::ShooterShoot||v.sourceAttack41.timeline.shootQueued)?25:0))||
               (v.kind==997&&(v.sourceAttack41.timeline.phase!=SourceAttackPhase41::ShooterEmpty||v.sourceAttack41.timeline.blending)))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&SourceTemporalWallNut41Kind(v.kind)){
            if(!v.sourceAttack41.timeline.ready||!SourceTemporalWallNut41AttackValid(v.kind,v.sourceAttack41,v.batchShotCount)||(v.kind==1215&&!v.sourceAttribute41.ready)||
               v.productionTicks||v.pendingProductionTicks||v.batchBagCount||v.batchRageTicks||v.waterTargetId||v.waterTargetToken||
               v.shootSeconds!=-1||v.animationSpeed<.9f||v.animationSpeed>1.1f||v.damageStage>2||
               v.batchMode!=(v.kind==1250&&v.sourceAttack41.timeline.phase==SourceAttackPhase41::ShooterShoot?32:0))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&SourceWallNutWeapon41Kind(v.kind)){
            if(!v.sourceAttack41.timeline.ready||!SourceWallNutWeapon41AttackValid(v.kind,v.sourceAttack41,v.batchShotCount)||
               v.productionTicks||v.pendingProductionTicks||v.batchBagCount||v.batchRageTicks||v.waterTargetId||v.waterTargetToken||
               v.shootSeconds!=-1||v.animationSpeed<.9f||v.animationSpeed>1.1f||v.damageStage>2||
               v.batchMode!=(SourceMelonNut41Kind(v.kind)&&v.sourceAttack41.timeline.phase==SourceAttackPhase41::ShooterShoot?33:0))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&v.kind==5008){if(!v.sourceMagnetNut5008_41.ready||!SourceMagnetNutState5008Valid41(v.sourceMagnetNut5008_41)||!v.sourceAttack41.timeline.ready||!SourceMagnetNut5008Attack41Valid(v.sourceAttack41,v.batchShotCount)||v.batchMode||v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.damageStage>2||v.waterTargetId||v.waterTargetToken||v.animationSpeed<.9f||v.animationSpeed>1.1f)return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1279&&(!v.sourceMagnetNut1279_41.ready||!SourceMagnetNut1279Valid41(v.sourceMagnetNut1279_41)))return false;
        if(FusionUsesSource41Plant(v.kind)&&v.kind==945&&(!v.sourcePortalNut945_41.ready||!SourcePortalNut945Valid41(v.sourcePortalNut945_41)))return false;
        if(FusionUsesSource41Plant(v.kind)&&SourceWallNut41Kind(v.kind)){
            if(!v.sourceAttack41.timeline.ready||!SourceWallNut41AttackValid(v.kind,v.sourceAttack41,v.batchShotCount)||
               v.productionTicks||v.pendingProductionTicks||v.batchBagCount||v.batchRageTicks||v.waterTargetId||v.waterTargetToken||
               v.shootSeconds!=-1||v.animationSpeed<.9f||v.animationSpeed>1.1f||v.damageStage>2||
               (v.kind==307?(v.batchMode!=(v.sourceAttack41.timeline.phase==SourceAttackPhase41::GatlingShooting?25:0)):(v.kind==945?(v.batchMode!=0&&v.batchMode!=25):v.batchMode!=0)))return false;
            continue;
        }
        if(v.kind==251&&FusionUsesSource41Plant(251)){
            if((v.batchMode!=0&&v.batchMode!=27)||v.batchBagCount||v.batchShotCount||v.batchRageTicks||v.damageStage||
               v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||v.waterTargetId||v.waterTargetToken||
               v.sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly||v.sourceAttack41.timeline.ready||
               !v.sourceAttribute41.ready||v.animationSpeed!=(std::max)(1.f,2.f-float(v.sourceAttributeCount41)*.1f))return false;
            continue;
        }
        if(v.kind==255)
        {if(v.batchMode||v.batchBagCount||v.batchShotCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1.f)return false;continue;}
        if(v.kind==243||v.kind==248||v.kind==256)
        {if(!FusionMorePlants269StateValid(v.kind,v.batchMode,v.batchBagCount,v.batchRageTicks,v.batchShotCount,v.productionTicks,v.pendingProductionTicks)||
            (v.shootSeconds>=0&&v.shootSeconds>=FusionShooterMaximumDuration(v.kind,v.animationSpeed)))return false;continue;}
        if(FindFusionRemainingLeaves269Timing(v.kind)||v.kind==34||v.kind==937)
        {if(v.productionTicks||v.pendingProductionTicks||v.batchMode||v.batchBagCount||v.batchRageTicks||
            (v.shootSeconds>=0&&(v.kind==937||v.shootSeconds>=FusionShooterMaximumDuration(v.kind,v.animationSpeed))))return false;continue;}
        if(FusionRemaining269ControllerKind(v.kind))
        {if(!FusionRemaining269StateValid(v.kind,v.batchMode,v.batchBagCount,v.batchRageTicks,v.batchShotCount,v.productionTicks,v.pendingProductionTicks)||
            (v.shootSeconds>=0&&v.shootSeconds>=FusionShooterMaximumDuration(v.kind,v.animationSpeed)))return false;continue;}
        if(IsFusionSummonPlants269Kind(v.kind))
        {
            if(!FusionSummonPlants269StateValid(v.kind,v.batchMode,v.batchBagCount,v.batchRageTicks,
                v.productionTicks,v.pendingProductionTicks,v.batchShotCount)||
                (v.shootSeconds>=0&&v.shootSeconds>=FusionShooterMaximumDuration(v.kind,v.animationSpeed)))return false;
            continue;
        }
        if(FindFusionCompanions269Profile(v.kind)&&v.kind!=1169)
        {
            if(v.productionTicks||v.pendingProductionTicks||v.batchMode||v.batchBagCount||v.batchRageTicks||
                (v.kind==1178?v.batchShotCount>31:v.kind!=912&&v.batchShotCount!=0)||
                (v.kind==912&&v.shootSeconds>=0&&v.shootSeconds>=FusionShooterMaximumDuration(v.kind,v.animationSpeed))||
                (v.kind!=912&&v.shootSeconds!=-1.f))return false;
            continue;
        }
        if(v.kind==924||v.kind==1026)
        {
            if(v.batchRageTicks||v.pendingProductionTicks||
                !FusionHypno269PlantStateValid(v.kind,v.batchMode,v.batchBagCount,v.productionTicks,
                    v.idleSeconds,v.shootSeconds,v.animationSpeed,v.batchShotCount))return false;
            continue;
        }
        if(v.kind==934)
        {
            if(v.productionTicks||v.pendingProductionTicks||
                !FusionSolar269PlantStateValid(v.batchShotCount,v.batchRageTicks,v.batchBagCount,v.batchMode)||
                (v.shootSeconds>=0&&v.shootSeconds>=FusionShooterMaximumDuration(v.kind,v.animationSpeed)))return false;
            continue;
        }
        if(FusionUsesSource41Plant(v.kind)&&FindSourceStar41(v.kind)){if(v.productionTicks||v.pendingProductionTicks>(v.kind==1104?253:0)||v.batchRageTicks||v.batchBagCount||v.batchMode||(v.shootSeconds>=0&&v.shootSeconds>FusionShooterMaximumDuration(v.kind,v.animationSpeed)))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceBloverFamily3Kind41(v.kind)){
            if(v.productionTicks||v.pendingProductionTicks||v.batchRageTicks||v.batchBagCount||v.shootSeconds!=-1||
               (v.batchMode!=0&&v.batchMode!=25)||!SourceBloverFamily3Attack41Valid(v.kind,v.sourceAttack41,v.batchShotCount))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==937){if(!v.sourceLaserUmbrella937_41.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;
            const auto key=v.sourceLaserUmbrella937_41.ball;if(key.id&&std::none_of(frame.sourceLaserBalls937_41.objects.begin(),frame.sourceLaserBalls937_41.objects.end(),[&](const auto&object){return object.key==key;}))return false;
            for(auto row:v.sourceLaserUmbrella937_41.channelRows)if(row>=NativeFusionRowsForBackground(frame.background))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==942){if(!v.sourceIFVIronPuff942_41.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&SourceHypnoCattail993Kind41(v.kind)){if(!v.sourceHypnoCattail993_41.ready||!v.sourceHypnoCattailRig993_41.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==1244){if(v.batchMode||v.batchShotCount||v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.shootSeconds!=-1||!SourceCherryBlover1244Attack41Valid(v.sourceAttack41))return false;continue;}
        if(const auto* star=FindFusionStar269Profile(v.kind))
        {
            if(v.productionTicks||v.pendingProductionTicks>(v.kind==1104?253:0)||v.batchRageTicks||v.batchBagCount||v.batchMode>(star->storageSlots?1:0)||
                (v.shootSeconds>=0&&v.shootSeconds>=FusionShooterMaximumDuration(v.kind,v.animationSpeed)))return false;
            continue;
        }
        if(v.kind==223&&FusionUsesSource41Plant(223)){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(v.kind==958&&FusionUsesSource41Plant(958)){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(v.kind==904&&FusionUsesSource41Plant(904)){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(v.kind==910&&FusionUsesSource41Plant(910)){if(!v.sourceAttack41.timeline.ready||!NativePlantSourceAttack41Valid(v)||!NativePlantSourceAttribute41Valid(v))return false;continue;}
        if(v.kind==910||v.kind==930||(v.kind==972&&FusionUsesSource41Plant(972)))
        {
            if(v.productionTicks||v.pendingProductionTicks||v.batchRageTicks||v.batchBagCount||v.batchMode||
                (v.shootSeconds>=0&&v.shootSeconds>=FusionShooterMaximumDuration(v.kind,v.animationSpeed)))return false;
            continue;
        }
        if(IsFusionExtras268Kind(v.kind))
        {if(!FusionExtras268PlantStateValid(v.kind,v.batchShotCount,v.batchRageTicks,v.batchBagCount,v.batchMode,v.damageStage,v.productionTicks,v.pendingProductionTicks,v.shootSeconds))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==951){if(!NativePlantSourceAttack41Valid(v))return false;continue;}
        if(FindFusionStrongChomperProfile(v.kind))
        {if(!FusionChomper268StateValid(v.kind,v.batchShotCount,v.batchRageTicks,v.batchBagCount,v.batchMode,v.damageStage)||
            !FusionChomper268ClockStateValid(v.kind,v.productionTicks,v.pendingProductionTicks,v.animationSpeed,v.shootSeconds,v.batchMode))return false;continue;}
        if(IsFusionShulk268Kind(v.kind))
        {if(!FusionShulk268StateValid(v.kind,v.batchShotCount,v.batchRageTicks,v.batchBagCount,v.batchMode)||
            !FusionShulk268ClockStateValid(v.kind,v.productionTicks,v.pendingProductionTicks,v.animationSpeed,v.shootSeconds,v.batchMode))return false;continue;}
        if(FusionUsesSource41Plant(v.kind)&&v.kind==935){if(v.batchMode>1||v.batchShotCount||v.batchBagCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||v.waterTargetId||v.waterTargetToken||v.shootSeconds!=-1)return false;continue;}
        if(FindFusionEquipmentProfile(v.kind)){if(!Equipment268PlantValid(v))return false;continue;}
        if(v.kind==1377&&FusionUsesSource41Plant(1377)){if(v.batchMode>1||v.batchBagCount>1||v.batchShotCount||v.batchRageTicks||v.productionTicks||v.pendingProductionTicks||(v.batchMode?(v.shootSeconds<0||v.shootSeconds>.68f):v.shootSeconds!=-1))return false;continue;}
        if(IsFusionWater268Kind(v.kind)){if(!Water268PlantValid(v))return false;continue;}
        if(FindFusionCannon268Profile(v.kind)){if(!Cannon268PlantValid(v))return false;continue;}
        if ((v.kind==1078||(FusionUsesSource41Plant(v.kind)&&SourceLantern41Kind(v.kind))) ?
            !FusionSeaLantern267StateValid(v.kind,v.batchShotCount,v.batchRageTicks,v.batchBagCount,v.batchMode,v.productionTicks,v.pendingProductionTicks) :
            FusionLily267PlantKind(v.kind) ? !(FusionUsesSource41Plant(v.kind)?(!v.batchShotCount&&!v.batchRageTicks&&(v.batchBagCount==65535||SourceLily41CanMimic(v.batchBagCount))&&v.batchMode<=1):FusionWater267PlantStateValid(v.kind,v.batchShotCount,v.batchRageTicks,v.batchBagCount,v.batchMode)) :
            IsFusionAction267Kind(v.kind) ? !FusionAction267PlantStateValid(v.kind,v.batchShotCount,v.batchRageTicks,v.batchBagCount,v.batchMode) :
            IsFusionUmbrellaBatchKind(v.kind) ? !FusionUmbrellaBatchPlantStateValid(v.kind,v.batchShotCount,v.batchRageTicks,v.batchBagCount,v.batchMode) :
            IsFusionEconomyBatchKind(v.kind) ?
            !FusionEconomyPlantStateValid(v.kind,v.batchShotCount,v.batchRageTicks,v.batchBagCount,v.batchMode) :
            IsFusionAction266Kind(v.kind) ?
            !FusionAction266PlantStateValid(v.kind,v.batchShotCount,v.batchRageTicks,v.batchBagCount,v.batchMode) :
            IsFusionShooter267Kind(v.kind) || IsFusionShooterBatchKind(v.kind) || v.kind==1011 || v.kind==1135 ?
            !FusionShooterBatchStateValid(v.kind,v.batchShotCount,v.batchRageTicks,v.batchBagCount,v.batchMode) :
            !FusionBatchPlantStateValid(v.kind,v.batchShotCount,v.batchRageTicks,v.batchBagCount,v.batchMode,FusionUsesSource41Plant(v.kind))) return false;
        if (const auto* producer = FindFusionProducerProfile(v.kind))
        {
            const int maximumDeadline = FusionProducerMaximumTicks(producer->kind);
            if (maximumDeadline <= 0 ||
                v.productionTicks > maximumDeadline || v.pendingProductionTicks > FusionProducerMaximumPendingTicks(v.kind,FusionUsesSource41Plant(v.kind))) return false;
        }
        const float fireDuration=FusionFireActionMaximumDuration(v.kind,v.animationSpeed);
        if (fireDuration>0 && v.shootSeconds>=fireDuration) return false;
        const float actionDuration=FusionAction266MaximumDuration(v.kind,v.animationSpeed);
        if (actionDuration>0 && v.shootSeconds>=actionDuration) return false;
        const float action267Duration=FusionAction267MaximumDuration(v.kind,v.animationSpeed);
        const float umbrellaDuration=FusionUmbrellaBatchMaximumDuration(v.kind,v.animationSpeed);
        if((action267Duration>0&&v.shootSeconds>=action267Duration)||(umbrellaDuration>0&&v.shootSeconds>=umbrellaDuration))return false;
        if(IsFusionAction267Kind(v.kind)&&(v.productionTicks>FusionAction267MaximumProductionTicks(v.kind)||v.pendingProductionTicks>50))return false;
        if(FusionLily267PlantKind(v.kind)&&(v.productionTicks||v.shootSeconds!=-1.f||v.pendingProductionTicks>(FusionUsesSource41Plant(v.kind)&&v.batchBagCount==11?9000:0)))return false;
        if(v.kind==1078&&((!v.batchMode&&v.shootSeconds!=-1.f)||v.shootSeconds>=1.f/v.animationSpeed))return false;
        if (v.kind==1188&&(v.productionTicks>kFusionGoldSunflowerCycleTicks||v.pendingProductionTicks>10||
            ((v.batchMode!=0)!=(v.pendingProductionTicks!=0)))) return false;
        const auto* chomper=FusionUsesSource41Plant(v.kind)?FindSourceChomper41Profile(v.kind):FindFusionChomperProfile(v.kind);
        if (const auto* profile = chomper?nullptr:FindFusionShooterTimingProfile(v.kind))
        {
            if ((!FindFusionProducerProfile(v.kind)&&(v.productionTicks||v.pendingProductionTicks)) ||
                (v.shootSeconds != -1.0f && (v.shootSeconds < 0 || v.shootSeconds >= FusionShooterMaximumDuration(v.kind,v.animationSpeed)))) return false;
        }
        else if (chomper)
        {
            if (v.productionTicks || v.pendingProductionTicks ||
                (v.kind == 5&&!FusionUsesSource41Plant(5) ? v.shootSeconds != -1.0f :
                    (v.shootSeconds != -1.0f && (v.shootSeconds < 0 || v.shootSeconds > (FusionUsesSource41Plant(v.kind)&&SourceChomper41SimpleKind(v.kind)?(std::max)(3.f,v.sourceAttribute41.last):float(chomper->digestTicks)*.01f))))) return false;
        }
    }
    std::set<uint32_t> zombieTokens;
    for(const auto& record:frame.plants)
    {
        if(const auto* profile=FindFusionStar269Profile(record.data.kind);profile&&profile->storageSlots)
        {
            const auto state=std::find_if(frame.star269Plants.begin(),frame.star269Plants.end(),[&](const auto& p){return p.id==record.id;});
            if(state==frame.star269Plants.end()||
               (!(FusionUsesSource41Plant(record.data.kind)&&SourceStarBloverStorage41(record.data.kind))&&
                state->data.attracting!=(record.data.batchMode==1)))return false;
        }
        if(((record.data.kind==910&&!FusionUsesSource41Plant(910))||record.data.kind==930)&&
            std::none_of(frame.doom269Plants.begin(),frame.doom269Plants.end(),[&](const auto& p){return p.id==record.id;}))return false;
    }
    for(const auto& identity:frame.zombieIdentities)
        if(!identity.data||!zombieTokens.insert(identity.data).second)return false;
    for(const auto& source:frame.sourceZombies)if(!frame.zombieIdentities.empty())
    {
        const auto found=std::find_if(frame.zombieIdentities.begin(),frame.zombieIdentities.end(),[&](const auto& z){return z.id==source.id;});
        if(found==frame.zombieIdentities.end()||found->data!=source.data.instanceToken)return false;
    }
    std::set<uint16_t> captureTargets;
    for(const auto& record:frame.plants)
    {
        const auto& v=record.data;
        if(!v.waterTargetId)continue;
        if(v.kind!=1175&&!(FusionUsesSource41Plant(v.kind)&&FindSourceThrowerEmission41(v.kind))&&(v.batchMode==1||v.batchMode==2)&&!captureTargets.insert(v.waterTargetId).second)return false;
        const auto target=std::find_if(frame.zombieIdentities.begin(),frame.zombieIdentities.end(),[&](const auto& z){return z.id==v.waterTargetId;});
        if(target==frame.zombieIdentities.end()||target->data!=v.waterTargetToken)return false;
    }
    for(const auto& record:frame.plants)
    {
        const auto& data=record.data;
        if(data.sourceTargetPlant41.id&&std::none_of(frame.plants.begin(),frame.plants.end(),[&](const auto& target){return target.id==data.sourceTargetPlant41.id&&target.data.instanceToken==data.sourceTargetPlant41.token&&FusionUsesSource41Plant(target.data.kind)&&(data.kind!=1471||SourceGatlingBaby1471HostKind41(target.data.kind))&&(data.kind!=357||target.data.kind==357)&&(data.kind!=946||target.data.kind==949||target.data.kind==982)&&(!SourceLanternPea41Kind(data.kind)||SourceLanternPea41TargetKind(data.kind,target.data.kind))&&(!SourceWallNut41TargetKind(data.kind)||target.data.kind==251);}))return false;
        if(data.sourceFollowPlant41.id&&(!SourceGatlingBaby1471HostKind41(data.kind)||std::none_of(frame.plants.begin(),frame.plants.end(),[&](const auto& target){return target.id==data.sourceFollowPlant41.id&&target.data.instanceToken==data.sourceFollowPlant41.token&&target.data.kind==1471&&FusionUsesSource41Plant(1471); })))return false;
        if(data.sourceJalapuff41.id&&std::none_of(frame.plants.begin(),frame.plants.end(),[&](const auto& owner){return owner.id==data.sourceJalapuff41.id&&owner.data.instanceToken==data.sourceJalapuff41.token&&owner.data.kind==990&&FusionUsesSource41Plant(990);}))return false;
    }
    std::set<uint32_t> equipmentTokens;std::set<uint8_t> equipmentClaims;std::set<std::pair<uint16_t,uint32_t>> equipmentSources;
    for(const auto& record:frame.equipmentCoins)
    {
        const auto& v=record.data;
        if(!NativeEquipmentDataValid(v)||!equipmentTokens.insert(v.instanceToken).second||
            std::any_of(frame.coins.begin(),frame.coins.end(),[&](const auto& coin){return coin.id==record.id;}))return false;
        if(v.phase==NativeEquipmentPhase::Cursor&&
            (frame.selection.phase!=FusionBankPhase::Playing||!(frame.selection.activeMask&(1U<<v.claimSlot))||!equipmentClaims.insert(v.claimSlot).second))return false;
        if(v.sourcePlantId)
        {
            const auto source=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto& p){return p.id==v.sourcePlantId&&p.data.instanceToken==v.sourcePlantToken;});
            const auto* profile=source==frame.plants.end()?nullptr:FindFusionEquipmentProfile(source->data.kind);
            if(source==frame.plants.end()||
                (v.weapon?source->data.kind!=1166:!profile||profile->family!=FusionEquipmentFamily::Capture)||
                (!v.sourceUltimate944_41.mode&&!equipmentSources.insert({v.sourcePlantId,v.sourcePlantToken}).second)||
                ((v.sourceUltimate944_41.mode!=0)!=(source->data.kind==944)))return false;
        }
    }
    for(const auto& record:frame.equipmentPlants)
    {
        const auto plant=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto& p){return p.id==record.id;});
        if(plant==frame.plants.end()||!NativeEquipmentPlantStateValid(plant->data.kind,record.data))return false;
        const auto& v=record.data;
        if(v.targetItemId)
        {
            const auto item=std::find_if(frame.equipmentCoins.begin(),frame.equipmentCoins.end(),[&](const auto& c){return c.id==v.targetItemId&&c.data.instanceToken==v.targetItemToken;});
            if(item==frame.equipmentCoins.end()||item->data.sourcePlantId!=record.id||item->data.sourcePlantToken!=plant->data.instanceToken)return false;
        }
    }
    //944 owns ordered lists, while the same Coin carries each live record.
    std::set<std::pair<uint16_t,uint32_t>> ultimate944Items;
    for(const auto&record:frame.equipmentPlants)if(record.data.sourceUltimate944_41.ready){
        const auto p=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto&q){return q.id==record.id;});
        if(p==frame.plants.end()||p->data.kind!=944||!FusionUsesSource41Plant(944))return false;
        unsigned mode=1;for(const auto*list:{&record.data.sourceUltimate944_41.buckets,&record.data.sourceUltimate944_41.bullets}){
            for(const auto&ref:*list){if(!ultimate944Items.insert({ref.id,ref.token}).second)return false;
                const auto c=std::find_if(frame.equipmentCoins.begin(),frame.equipmentCoins.end(),[&](const auto&q){return q.id==ref.id&&q.data.instanceToken==ref.token;});
                if(c==frame.equipmentCoins.end()||c->data.sourceUltimate944_41.mode!=mode||c->data.sourcePlantId!=record.id||c->data.sourcePlantToken!=p->data.instanceToken)return false;
            }++mode;
        }
    }
    for(const auto&r:frame.equipmentCoins)if(r.data.sourceUltimate944_41.mode&&!ultimate944Items.contains({r.id,r.data.instanceToken}))return false;
    std::set<uint16_t> heldPlants;
    for (size_t slot = 0; slot < frame.gloveHolds.size(); ++slot)
    {
        const auto& hold = frame.gloveHolds[slot];
        if (!hold.plantId && !hold.instanceToken) continue;
        if (!hold.plantId || !hold.instanceToken || !(frame.selection.activeMask & (1U << slot)) ||
            frame.selection.phase != FusionBankPhase::Playing || !heldPlants.insert(hold.plantId).second) return false;
        const auto plant = std::find_if(frame.plants.begin(), frame.plants.end(),
            [&](const auto& record) { return record.id == hold.plantId && record.data.instanceToken == hold.instanceToken; });
        if (plant == frame.plants.end()) return false;
    }
    for (const auto& record : frame.projectiles)
    {
        const auto& v = record.data;
        const auto state=std::find_if(frame.star269Projectiles.begin(),frame.star269Projectiles.end(),[&](const auto& s){return s.id==record.id;});
        if(v.sourceBlackHole41.id){
            const auto same=std::find_if(frame.worldRemainder269Aux.begin(),frame.worldRemainder269Aux.end(),[&](const auto&q){return q.id==v.sourceBlackHole41.id&&q.data.instanceToken==v.sourceBlackHole41.token;});
            if(same!=frame.worldRemainder269Aux.end()&&(same->data.family!=NativeWorldRemainder269Family::PortalCornBlackHole41||same->data.type!=1))return false;
        }
        if(v.sourceTargetPlant41.id){const auto target=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto&r){return r.id==v.sourceTargetPlant41.id&&r.data.instanceToken==v.sourceTargetPlant41.token&&r.data.kind==1369&&FusionUsesSource41Plant(1369);});if(target==frame.plants.end())return false;}
        if(v.sourceTargetId41){
            if(v.kind==164){const auto target=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto&r){return r.id==v.sourceTargetId41&&r.data.instanceToken==v.sourceTargetToken41&&r.data.kind==365&&FusionUsesSource41Plant(365);});if(target==frame.plants.end())return false;}
            else {const auto target=std::find_if(frame.zombieIdentities.begin(),frame.zombieIdentities.end(),[&](const auto&r){return r.id==v.sourceTargetId41;});if(target==frame.zombieIdentities.end()||target->data!=v.sourceTargetToken41)return false;}}
        if(v.sourceRevision41&&v.kind==267&&v.sourcePeaPultReceiver267_41.plant.id){const auto&ref=v.sourcePeaPultReceiver267_41.plant;
            if(std::none_of(frame.plants.begin(),frame.plants.end(),[&](const auto&p){return p.id==ref.id&&p.data.instanceToken==ref.token&&p.data.kind==26&&FusionUsesSource41Plant(26);}))return false;}
        if(v.sourceCactusFromPlant41&&std::none_of(frame.plants.begin(),frame.plants.end(),[&](const auto&r){return r.id==v.sourceParentId41&&r.data.instanceToken==v.sourceParentToken41&&(r.data.kind==v.sourceFromType41||NativeSourceProjectilePhysicalMode41(v))&&SourceUltimateCactus4Kind41(r.data.kind);}))return false;
        if(v.sourceRevision41&&v.sourceFromType41==312&&(v.kind==261||v.kind==262)&&v.sourceParentId41&&
           std::any_of(frame.plants.begin(),frame.plants.end(),[&](const auto&r){return r.id==v.sourceParentId41&&(r.data.instanceToken!=v.sourceParentToken41||r.data.kind!=312);}))return false;
        if(v.kind==164&&v.sourceParentId41&&std::none_of(frame.plants.begin(),frame.plants.end(),[&](const auto&r){return r.id==v.sourceParentId41&&r.data.instanceToken==v.sourceParentToken41&&r.data.kind==365&&FusionUsesSource41Plant(365);}))return false;
        const auto* star=state==frame.star269Projectiles.end()?nullptr:&state->data;
        const auto motion=NativeSourceProjectilePhysicalMode41(v)?NativeProjectileMetadataMotion(v):v.goldAttracted&&(v.specialType==4||v.specialType==5)?MOTION_THREEPEATER:
            star?(v.specialType==6?MOTION_HOMING:MOTION_STAR):NativeProjectileMetadataMotion(v);
        if (!NativeTravelProjectileLedgerValid369(v,&frame.travelBuff369)||
            !NativeProjectileMetadataValid(v,NativeProjectileMetadataType(v),motion,star)) return false;
        if((v.kind==43||v.kind==44||v.kind==45||v.kind==48||v.kind==49)&&!star)return false;
    }
    for (const auto& record : frame.coldZombies)
    {
        const auto& v = record.data;
        auto simulation=FusionColdSimulation::Reference231;
        for(const auto& source:frame.sourceZombies)
            if(source.id==record.id&&FusionUsesSource41Zombie(source.data.kind))
            {simulation=FusionColdSimulation::Source41;break;}
        if(!FusionColdStateValid(v.level,v.threshold,v.chilledTicks,v.frozenTicks,simulation))return false;
    }
    for (const auto& record : frame.butterZombies)
        if (!FusionButterStateValid(record.data.ticks,record.data.visible)) return false;
    for (const auto& record : frame.zombieActions)
        if (record.data.colorMask > 127 || !std::isfinite(record.data.scale) ||
            record.data.scale <= 0 || record.data.scale > 8 ||
            !NativeZombieAction41FieldsValid(record.data)||
            record.data.waterGrapTicks<0||record.data.waterGrapCount<0||
            static_cast<int64_t>(record.data.waterGrapTicks)>static_cast<int64_t>(record.data.waterGrapCount)*200) return false;
    const auto sourceOwner41=[&](uint16_t id)->const NativeSourceZombieData* {
        const auto source=std::find_if(frame.sourceZombies.begin(),frame.sourceZombies.end(),[&](const auto& s){return s.id==id;});
        if(source==frame.sourceZombies.end()||GetNativeSourceZombieCarrier(source->data.kind)<0)return nullptr;
        return std::any_of(frame.zombieIdentities.begin(),frame.zombieIdentities.end(),[&](const auto& z){return z.id==id&&z.data==source->data.instanceToken;})?&source->data:nullptr;
    };
    for(const auto& record:frame.zombieActions)if((record.data.sourceGold41||record.data.sourceGoldCurseRemaining41>0||record.data.sourceGoldCurseReward41||record.data.sourceSeaMarkRemaining41>0||record.data.poisonSource41||record.data.sourceUltiEmbered41||record.data.sourceEmberActive41||record.data.sourceIsSmall41||record.data.garlicDoom41)&&!sourceOwner41(record.id))return false;
    for(const auto& record:frame.zombieActions)if(record.data.sourceSuperHypnoTransformAnchorAge41>=0){const auto* owner=sourceOwner41(record.id);if(!owner||owner->kind!=212)return false;}
    for (const auto& record : frame.garlicZombies)
    {
        if(frame.selection.phase!=FusionBankPhase::Playing||!NativeGarlicActionStateValid(record.data,NativeFusionRowsForBackground(frame.background)))return false;
        if(record.data.policy==FusionGarlicPolicy::Source41)
        {const auto* source=sourceOwner41(record.id);FusionGarlicNpcPolicy41 policy;
         if(!source||!TryGetFusionGarlicNpcPolicy41(source->kind,policy)||
            (policy.eat66!=FusionGarlicVirtual41::Base&&policy.garliced67!=FusionGarlicVirtual41::Base)||policy.driver13)return false;}
    }
    std::set<uint32_t> sourceZombieTokens;
    for (const auto& record : frame.sourceZombies)
    {
        if(record.data.sourceTowards41!=255&&(FindFusionExtendedZombie313Profile(record.data.kind)||
            FusionWaterZombie313Kind(record.data.kind)||NativeHeavyZombie313BKind(record.data.kind)||FusionJacksonFamily367Kind(record.data.kind)))return false;
        if (!NativeSourceZombieDataValid(record.data,(std::numeric_limits<int>::max)()) ||
            !sourceZombieTokens.insert(record.data.instanceToken).second ||
            (record.data.targetEntity == NativeZombieTargetEntity::Zombie && record.data.targetId == record.id)) return false;
        if(record.data.sourceParentId&&std::none_of(frame.plants.begin(),frame.plants.end(),[&](const auto& p){return p.id==record.data.sourceParentId&&p.data.instanceToken==record.data.sourceParentToken;}))return false;
    }
    for(const auto& record:frame.star269Plants)
    {
        const auto plant=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto& p){return p.id==record.id;});
        if(plant==frame.plants.end()||!NativeStar269PlantStateValid(plant->data.kind,record.data,FusionUsesSource41Plant(plant->data.kind)))return false;
        for(size_t slot=0;slot<record.data.slots.size();++slot)if(const auto ref=record.data.slots[slot];ref.id)
        {
            const auto child=std::find_if(frame.star269Projectiles.begin(),frame.star269Projectiles.end(),[&](const auto& q){return q.id==ref.id;});
            if(child==frame.star269Projectiles.end()||child->data.instanceToken!=ref.token||child->data.ownerId!=record.id||
                child->data.ownerToken!=plant->data.instanceToken||child->data.ownerSlot!=slot)return false;
        }
    }
    std::set<uint32_t> starTokens;
    for(const auto& record:frame.star269Projectiles)
    {
        const auto projectile=std::find_if(frame.projectiles.begin(),frame.projectiles.end(),[&](const auto& q){return q.id==record.id;});
        if(projectile==frame.projectiles.end()||!NativeSourceStarHitFilterLists41Valid(record.data,projectile->data.sourceRevision41)||!NativeStar269ProjectileStateValid(projectile->data.kind,projectile->data.specialType,record.data,projectile->data.sourceRevision41)||
            !starTokens.insert(record.data.instanceToken).second)return false;
        if(record.data.ownerId)
        {
            const auto parent=std::find_if(frame.star269Plants.begin(),frame.star269Plants.end(),[&](const auto& p){return p.id==record.data.ownerId;});
            if(parent==frame.star269Plants.end()||record.data.ownerSlot>=parent->data.slots.size())return false;
            const auto ref=parent->data.slots[record.data.ownerSlot];if(ref.id!=record.id||ref.token!=record.data.instanceToken)return false;
        }
        if(record.data.targetZombieId&&std::none_of(frame.zombieIdentities.begin(),frame.zombieIdentities.end(),[&](const auto& z){return z.id==record.data.targetZombieId&&z.data==record.data.targetZombieToken;}))return false;
    }
    for(const auto& record:frame.doom269Plants)
    {
        const auto plant=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto& p){return p.id==record.id;});
        if(plant==frame.plants.end()||!NativeDoom269PlantStateValid(plant->data.kind,record.data))return false;
    }
    for(const auto& record:frame.wheatPlants269)
    {
        const auto plant=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto& p){return p.id==record.id;});
        NativeWheat269State state;state.isFromWheat=record.data.isFromWheat;state.wheatTime=record.data.wheatTime;
        state.source41=record.data.source41;state.wheatType41=record.data.wheatType41;state.effect100Remaining41=record.data.effect100Remaining41;state.count41=record.data.count41;
        if(plant==frame.plants.end()||(!state.source41&&!FusionEve269Candidate(plant->data.kind))||!NativeWheat269SourceJoinValid(plant->data.kind,state))return false;
    }
    std::set<uint32_t> companionTokens;
    std::set<uint32_t> cardTokens;std::set<uint8_t> cardSlots;
    std::set<uint32_t> fertilizeTokens;std::set<uint8_t> fertilizeSlots;
    for(const auto& record:frame.fertilizeCoins269)
    {
        const auto& d=record.data;
        if(!NativeFertilize269DataValid(d)||!fertilizeTokens.insert(d.instanceToken).second||
            std::any_of(frame.coins.begin(),frame.coins.end(),[&](const auto& c){return c.id==record.id;})||
            std::any_of(frame.equipmentCoins.begin(),frame.equipmentCoins.end(),[&](const auto& c){return c.id==record.id;})||
            std::any_of(frame.droppedCards269.begin(),frame.droppedCards269.end(),[&](const auto& c){return c.id==record.id;}))return false;
        if(d.heldSlot<4&&(!(frame.selection.activeMask&(1U<<d.heldSlot))||!fertilizeSlots.insert(d.heldSlot).second||
            equipmentClaims.contains(d.heldSlot)||frame.gloveHolds[d.heldSlot].plantId))return false;
        if(d.targetId&&std::none_of(frame.plants.begin(),frame.plants.end(),[&](const auto& p){return p.id==d.targetId&&p.data.instanceToken==d.targetToken;}))return false;
    }
    for(const auto& record:frame.droppedCards269)
    {
        const auto& d=record.data;
        if(d.sourceMovingWay41==1&&(!frame.adventure.enabled||frame.adventure.sourceMode41!=10||frame.adventure.run.level!=43))return false;
        if(!NativeDroppedCard269DataValid(d)||!SupportedPlant(d.kind)||!cardTokens.insert(d.instanceToken).second||
            std::any_of(frame.coins.begin(),frame.coins.end(),[&](const auto& c){return c.id==record.id;})||
            std::any_of(frame.equipmentCoins.begin(),frame.equipmentCoins.end(),[&](const auto& c){return c.id==record.id;}))return false;
        if(d.heldSlot<4&&(!(frame.selection.activeMask&(1U<<d.heldSlot))||!cardSlots.insert(d.heldSlot).second||
            equipmentClaims.contains(d.heldSlot)||fertilizeSlots.contains(d.heldSlot)||frame.gloveHolds[d.heldSlot].plantId))return false;
    }
    for(const auto& record:frame.rollingPlants269)
        if(!NativeRollingActor269StateValid(record.data)||std::none_of(frame.plants.begin(),frame.plants.end(),[&](const auto& p)
            {return p.id==record.id&&p.data.kind==record.data.kind&&p.data.instanceToken==record.data.instanceToken;}))return false;
    for(const auto& record:frame.plants)if((record.data.kind==255||(record.data.kind==251&&FusionUsesSource41Plant(251)))&&std::none_of(frame.rollingPlants269.begin(),frame.rollingPlants269.end(),[&](const auto& p){return p.id==record.id;}))return false;
    unsigned pinkMain973Count=0;
    for(const auto& record:frame.worldPlants269)
    {
        const auto plant=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto& p){return p.id==record.id;});
        if(plant==frame.plants.end()||!NativeWorld269PlantStateValid(plant->data.kind,record.data))return false;
        if(plant->data.kind==973&&FusionUsesSource41Plant(973)){
            if(record.data.main&&++pinkMain973Count>1)return false;
            for(const auto&chain:record.data.pinkChains973_41)if(chain.targetRow>=NativeFusionRowsForBackground(frame.background))return false;
        }
        const auto validPlant=[&](FusionWorld269Reference ref){return !ref.id||std::any_of(frame.plants.begin(),frame.plants.end(),[&](const auto& p){return p.id==ref.id&&p.data.instanceToken==ref.token;});};
        const bool weakLaser=plant->data.kind==937&&FusionUsesSource41Plant(937);
        if(!weakLaser)for(auto ref:record.data.plants)if(!validPlant(ref))return false;
        const bool weakPrism=weakLaser||((plant->data.kind==34&&FusionUsesSource41Plant(34))||(plant->data.kind==973&&FusionUsesSource41Plant(973)));
        if((!weakPrism&&!validPlant(record.data.receiver))||(!weakLaser&&!validPlant(record.data.connectedPlant)))return false;
        if(!weakPrism)for(auto ref:record.data.zombies)if(ref.id&&std::none_of(frame.zombieIdentities.begin(),frame.zombieIdentities.end(),[&](const auto& z){return z.id==ref.id&&z.data==ref.token;}))return false;
    }
    for(const auto& record:frame.worldBeams269)
    {
        if(!NativeWorld269BeamStateValid(record.data)||!companionTokens.insert(record.data.instanceToken).second||
            std::any_of(frame.projectiles.begin(),frame.projectiles.end(),[&](const auto& p){return p.id==record.id;})||
            std::any_of(frame.companions269.begin(),frame.companions269.end(),[&](const auto& p){return p.id==record.id;}))return false;
    }
    for(const auto& record:frame.companions269)
    {
        const auto& v=record.data;
        if(!NativeCompanion269StateValid(v)||!companionTokens.insert(v.instanceToken).second||
            std::any_of(frame.projectiles.begin(),frame.projectiles.end(),[&](const auto& p){return p.id==record.id;}))return false;
        const auto parent=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto& p){return p.id==v.parentId&&p.data.instanceToken==v.parentToken;});
        if(parent==frame.plants.end()||!FindFusionCompanions269Profile(parent->data.kind)||v.source41!=FusionUsesSource41Plant(parent->data.kind)||
            (v.sourceCherryDamage41&&(!v.source41||parent->data.kind!=1178))||v.sourceReport41!=(v.source41&&parent->data.kind!=1178?int(parent->data.kind):-1))return false;
        const auto slots=std::find_if(frame.companionPlants269.begin(),frame.companionPlants269.end(),[&](const auto& p){return p.id==v.parentId;});
        if(slots==frame.companionPlants269.end()||std::none_of(slots->data.children.begin(),slots->data.children.end(),[&](const auto& c){return c.id==record.id&&c.token==v.instanceToken;}))return false;
        if(v.targetId&&std::none_of(frame.zombieIdentities.begin(),frame.zombieIdentities.end(),[&](const auto& z){return z.id==v.targetId&&z.data==v.targetToken;}))return false;
    }
    for(const auto& record:frame.companionPlants269)
    {
        const auto parent=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto& p){return p.id==record.id;});
        if(parent==frame.plants.end()||!NativeCompanions269PlantStateValid(parent->data.kind,record.data))return false;
        for(const auto ref:record.data.children)if(ref.id&&std::none_of(frame.companions269.begin(),frame.companions269.end(),[&](const auto& c)
            {return c.id==ref.id&&c.data.instanceToken==ref.token&&c.data.parentId==record.id&&c.data.parentToken==parent->data.instanceToken;}))return false;
    }
    const auto validWorldRemainderOwner=[&](NativeWorldRemainder269Reference ref)
    {
        if(!ref.id)return true;
        const auto live=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto& p){return p.id==ref.id;});
        // A destroyed managed owner survives in source references. If its UID
        // is live in this frame, only the original full generation may bind.
        return live==frame.plants.end()||(live->data.kind==926&&live->data.instanceToken==ref.token);
    };
    if(!SourceCorner219GridShape41(frame.sourceCornerGrid219_41))return false;
    const auto corner219=[&](SourceCorner219Ref41 ref){if(!SourceCorner219RefShape41(ref))return false;if(!ref.id)return true;return std::any_of(frame.worldRemainder269Aux.begin(),frame.worldRemainder269Aux.end(),[&](const auto&q){return q.id==ref.id&&q.data.instanceToken==ref.token&&q.data.family==NativeWorldRemainder269Family::Corner219_41;});};
    for(auto&r:frame.sourceCornerGrid219_41){if(r.cell/10>=NativeFusionRowsForBackground(frame.background)||!corner219(r.corner))return false;const auto q=std::find_if(frame.worldRemainder269Aux.begin(),frame.worldRemainder269Aux.end(),[&](const auto&q){return q.id==r.corner.id;});if(q==frame.worldRemainder269Aux.end()||q->data.corner219_41.column!=r.cell%10)return false;}
    for(auto&r:frame.plants)if(r.data.kind==219&&FusionUsesSource41Plant(219)&&!corner219(r.data.sourceVector219_41.corner))return false;
    for(auto&r:frame.sourceZombies)if(!corner219(r.data.sourceTargetCorner219_41))return false;
    for(auto&r:frame.worldRemainder269Aux)if(r.data.family==NativeWorldRemainder269Family::Corner219_41&&!corner219(r.data.corner219_41.next))return false;
    unsigned radiationCount41=0,winterCloudCount41=0,solarCount41=0,lunarCount41=0;
    for(const auto& record:frame.worldRemainder269Aux)
    {
        const auto& d=record.data;
        if(d.family==NativeWorldRemainder269Family::PotatoSeed41&&d.potatoSeed41.row>=NativeFusionRowsForBackground(frame.background))return false;
        if(d.family==NativeWorldRemainder269Family::SolarLunar41&&((d.type==0?++solarCount41:++lunarCount41)>1))return false;
        if(d.family==NativeWorldRemainder269Family::Radiation41&&++radiationCount41>1)return false;
        if(d.family==NativeWorldRemainder269Family::WinterCloud41&&++winterCloudCount41>1)return false;
        if(d.family==NativeWorldRemainder269Family::LittleSquash41&&d.type){
            const auto&v=d.littleSquash41;
            const auto owner=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto&p){return p.id==v.owner.id&&p.data.instanceToken==v.owner.token;});
            if(owner!=frame.plants.end()&&owner->data.kind!=1202)return false;
            // Destroyed parents and last children may legitimately be absent.
            const auto child=std::find_if(frame.worldRemainder269Aux.begin(),frame.worldRemainder269Aux.end(),[&](const auto&q){return q.id==v.callbackLastChild.id&&q.data.instanceToken==v.callbackLastChild.token;});
            if(child!=frame.worldRemainder269Aux.end()&&(child->data.family!=NativeWorldRemainder269Family::LittleSquash41||child->data.littleSquash41.owner.id!=v.owner.id||child->data.littleSquash41.owner.token!=v.owner.token))return false;
            for(const auto&q:frame.worldRemainder269Aux)if(q.data.family==NativeWorldRemainder269Family::LittleSquash41){const auto&other=q.data.littleSquash41;
                if(other.owner.id==v.owner.id&&other.owner.token==v.owner.token&&(other.callbackLastChild.id!=v.callbackLastChild.id||other.callbackLastChild.token!=v.callbackLastChild.token))return false;}
        }
        const bool tentacle=d.family==NativeWorldRemainder269Family::Tentacle960_41;
        const auto tentacleZombie=[&](auto ref){return !ref.id||std::any_of(frame.sourceZombies.begin(),frame.sourceZombies.end(),[&](const auto&z){return z.id==ref.id&&z.data.instanceToken==ref.token&&FusionUsesSource41Zombie(z.data.kind);});};
        if(tentacle&&(!tentacleZombie(d.tentacle960_41.targetZombie)||std::any_of(d.jumpTargets41.begin(),d.jumpTargets41.end(),[&](auto ref){return !tentacleZombie(ref);})))return false;
        const bool ifv=d.family==NativeWorldRemainder269Family::IFVWingman961_41;
        if(ifv&&d.ifvWingman961_41.row>=NativeFusionRowsForBackground(frame.background))return false;
        const bool ifvOwner=std::none_of(frame.plants.begin(),frame.plants.end(),[&](const auto&p){return p.id==d.parent.id&&p.data.instanceToken==d.parent.token;})||
            std::any_of(frame.plants.begin(),frame.plants.end(),[&](const auto&p){return p.id==d.parent.id&&p.data.instanceToken==d.parent.token&&p.data.kind==961&&p.data.sourceIfvWingman961_41.id==record.id&&p.data.sourceIfvWingman961_41.token==d.instanceToken;});
        const bool dragon=d.family==NativeWorldRemainder269Family::FlyingDragon979_41;
        const bool dragonOwner=!d.parent.id||std::none_of(frame.plants.begin(),frame.plants.end(),[&](const auto&p){return p.id==d.parent.id;})||
            std::any_of(frame.plants.begin(),frame.plants.end(),[&](const auto&p){return p.id==d.parent.id&&p.data.instanceToken==d.parent.token&&p.data.kind==979;});
        const bool bigSword=d.family==NativeWorldRemainder269Family::BigSword300_41;
        const bool bigSwordOwner=!d.parent.id||std::any_of(frame.plants.begin(),frame.plants.end(),[&](const auto&p){return p.id==d.parent.id&&p.data.instanceToken==d.parent.token&&p.data.kind==300;});
        const bool ownerValid=bigSword?bigSwordOwner:ifv?ifvOwner:dragon?dragonOwner:tentacle?(!d.parent.id||std::any_of(frame.plants.begin(),frame.plants.end(),[&](const auto&p){return p.id==d.parent.id&&p.data.instanceToken==d.parent.token&&p.data.kind==960;})):validWorldRemainderOwner(d.parent);
        if(!NativeWorldRemainder269AuxStateValid(d)||starTokens.contains(d.instanceToken)||!companionTokens.insert(d.instanceToken).second||
            !ownerValid||
            std::any_of(frame.projectiles.begin(),frame.projectiles.end(),[&](const auto& p){return p.id==record.id;})||
            std::any_of(frame.companions269.begin(),frame.companions269.end(),[&](const auto& p){return p.id==record.id;})||
            std::any_of(frame.worldBeams269.begin(),frame.worldBeams269.end(),[&](const auto& p){return p.id==record.id;}))return false;
    }
    for(const auto& record:frame.worldRemainder269Shots)
    {
        if(!NativeWorldRemainder269ShotStateValid(record.data)||!validWorldRemainderOwner(record.data.parent)||
            std::none_of(frame.projectiles.begin(),frame.projectiles.end(),[&](const auto& p){return p.id==record.id&&p.data.kind==91;}))return false;
    }
    for(const auto& record:frame.projectiles)if(record.data.kind==91&&
        std::none_of(frame.worldRemainder269Shots.begin(),frame.worldRemainder269Shots.end(),[&](const auto& p){return p.id==record.id;}))return false;
    if(frame.worldMiasmas41.size()>size_t(30+NativeFusionRowsForBackground(frame.background)))return false;
    for(const auto& record:frame.worldMiasmas41)
    {
        const auto& v=record.data;
        const auto overlap=[&](const auto& rows){return std::any_of(rows.begin(),rows.end(),[&](const auto& r){return r.id==record.id;});};
        if(frame.selection.phase!=FusionBankPhase::Playing||!NativeWorld269Miasma41StateValid(v)||starTokens.contains(v.instanceToken)||
           obstacleTokens.contains(v.instanceToken)||!companionTokens.insert(v.instanceToken).second||
           overlap(frame.projectiles)||overlap(frame.companions269)||overlap(frame.worldBeams269)||
           overlap(frame.worldRemainder269Aux)||overlap(frame.sourceObstacles313)||overlap(frame.worldRemainder269Shots))return false;
    }
    for (const auto& record : frame.coins)
    {
        const auto& coin = record.data;
        if(!SourceProducerSun41FieldsValid(coin.sourceSunItem41,coin.sourceSunAction41,coin.sourceSunTargetId41,coin.sourceSunTargetToken41,coin.sourceSunFollowValue41))return false;
        if(coin.sourceSunAction41){
            const auto target=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto&r){return r.id==coin.sourceSunTargetId41;});
            if(target!=frame.plants.end()&&(target->data.instanceToken!=coin.sourceSunTargetToken41||(coin.sourceSunAction41==1?(target->data.kind!=1245&&target->data.kind!=351):target->data.kind!=954)))return false;
        }
        if (coin.money ? (coin.value != 25 && coin.value != 100 && coin.value != 300 && coin.value != 1000) :
            (coin.value != 5 && coin.value != 15 && coin.value != 20 && coin.value != 25 && coin.value != 35 && coin.value != 50)) return false;
    }
    return true;
}

void ProjectNativeStar269LiveTargets(NativeSnapshotFrame& frame)
{
    for(auto& record:frame.star269Projectiles)
        if(record.data.targetZombieId&&std::none_of(frame.zombieIdentities.begin(),frame.zombieIdentities.end(),
            [&](const auto& target){return target.id==record.data.targetZombieId&&target.data==record.data.targetZombieToken;}))
        {record.data.targetZombieId=0;record.data.targetZombieToken=0;}
    for(auto& record:frame.companions269)
        if(record.data.targetId&&std::none_of(frame.zombieIdentities.begin(),frame.zombieIdentities.end(),
            [&](const auto& target){return target.id==record.data.targetId&&target.data==record.data.targetToken;}))
        {record.data.targetId=0;record.data.targetToken=0;}
    const auto plantAlive=[&](FusionWorld269Reference ref){return !ref.id||std::any_of(frame.plants.begin(),frame.plants.end(),[&](const auto& p){return p.id==ref.id&&p.data.instanceToken==ref.token;});};
    for(auto& record:frame.worldPlants269)
    {
        auto& state=record.data;
        const auto owner=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto& p){return p.id==record.id;});
        if(owner!=frame.plants.end()&&owner->data.kind==937&&FusionUsesSource41Plant(937))continue; // Actual channel weak fields survive until their own UpdateLight/Heal pass.
        if(owner!=frame.plants.end()&&((owner->data.kind==34&&FusionUsesSource41Plant(34))||(owner->data.kind==973&&FusionUsesSource41Plant(973))))continue; // Actual Unity weak references expire at AnimShoot.
        for(auto& ref:state.zombies)if(ref.id&&std::none_of(frame.zombieIdentities.begin(),frame.zombieIdentities.end(),[&](const auto& z){return z.id==ref.id&&z.data==ref.token;}))ref={};
        for(auto& ref:state.plants)if(!plantAlive(ref))ref={};
        if(!plantAlive(state.receiver))state.receiver={};
        if(!plantAlive(state.connectedPlant))
        {state.connectedPlant={};state.connected=state.main=false;state.zombies[4]=state.zombies[5]={};}
    }
}

namespace {
template<class IO> void TravelFields369(IO& io,FusionTravelBuff360Ledger& ledger,float& cooldown)
{
 bool present=ledger.advanced||ledger.ultimate||cooldown!=0;io.Bool(present);if(!io.valid)return;
 if(!present){if constexpr(std::is_same_v<IO,Reader>){ledger={};cooldown=0;}return;}
 uint32_t low=uint32_t(ledger.advanced),high=uint32_t(ledger.advanced>>32);
 io.U32(low);io.U32(high);io.U32(ledger.ultimate);io.F32(cooldown);
 if constexpr(std::is_same_v<IO,Reader>)ledger.advanced=uint64_t(low)|(uint64_t(high)<<32);
 for(auto& round:ledger.advancedUnlockRound)io.I32(round);
 if(!FusionTravelBuff360LedgerValid(ledger)||!std::isfinite(cooldown)||cooldown<0||cooldown>60||
    (!ledger.advanced&&!ledger.ultimate&&cooldown==0))io.valid=false;
}
}
bool EncodeNativeSnapshot(const NativeSnapshotFrame& frame, const std::vector<FusionBankEligibleCard>& eligible, LawnNet::NetBuffer& nativeBody)
{
    if (nativeBody.mReadPos || nativeBody.Size() > kNativeFusionSnapshotMaximumDecodedBytes || !ValidateNativeSnapshotFrame(frame, eligible)) return false;
    auto copy = frame;
    LawnNet::NetBuffer metadata;
    Writer writer{metadata}; writer.U32(copy.epoch); writer.U8(copy.background); writer.Bool(copy.selectionCommitted);
    Fields(writer, copy.selection); Vector(writer, copy.selection.packets);
    Vector(writer, copy.packets); Vector(writer, copy.plants); Vector(writer, copy.projectiles); Vector(writer, copy.coldZombies); Vector(writer, copy.butterZombies); Vector(writer, copy.zombieActions); Vector(writer, copy.coins);
    GloveFields(writer, copy);
    writer.I32(copy.money);LaserBallRegistry937Fields41(writer,copy.sourceLaserBalls937_41);
    uint32_t sourceTreasureLow1296_41=uint32_t(copy.sourceTreasureCells1296_41);
    uint32_t sourceTreasureHigh1296_41=uint32_t(copy.sourceTreasureCells1296_41>>32);
    writer.U16(copy.temporaryLightLevel);writer.F32(copy.sourceIceDoomFreezeTime41);writer.U8(copy.sourceSwordTools24441);writer.Bool(copy.sourceMagicSnowUpgrade41);writer.Bool(copy.sourceLuckyBlover22941);writer.F32(copy.sourceSolarCountDown41);FieldsSourceCornerGrid219_41(writer,copy.sourceCornerGrid219_41);FieldsSourcePumpinerDictionary41(writer,copy.sourceEndChestDictionary41);writer.U16(copy.sourcePumpinerChestOpen41.owner.id);writer.U32(copy.sourcePumpinerChestOpen41.owner.token);writer.U8(copy.sourcePumpinerChestOpen41.slot);writer.U16(copy.sourcePaintingOpen210_41.target.id);writer.U32(copy.sourcePaintingOpen210_41.target.token);writer.U8(copy.sourcePaintingOpen210_41.drawer);writer.U32(copy.sourcePaintingOpen210_41.openingSequence);writer.Bool(copy.sourcePaintingOpen210_41.previousPause);writer.U32(sourceTreasureLow1296_41);writer.U32(sourceTreasureHigh1296_41);writer.U32(copy.sourceTimeStartNativeTick41);writer.F32(copy.sourceTimeAnchor41);
    if(!EncodeFusionAdventureSession273(copy.adventure,metadata))return false;
    Vector(writer, copy.garlicZombies);
    Vector(writer, copy.sourceZombies);
    Vector(writer, copy.equipmentCoins);Vector(writer, copy.equipmentPlants);Vector(writer,copy.zombieIdentities);
    Vector(writer,copy.star269Plants);SourceStarVector41(writer,copy);Vector(writer,copy.doom269Plants);
    Vector(writer,copy.companions269);Vector(writer,copy.companionPlants269);
    WorldPlantsVector973(writer,copy.worldPlants269,copy.plants);Vector(writer,copy.worldBeams269);
    Vector(writer,copy.droppedCards269);Vector(writer,copy.rollingPlants269);
    Vector(writer,copy.fertilizeCoins269);
    Fields(writer,copy.worldRemainder269Board);writer.Bool(copy.goldHypnoSummoned);
    Vector(writer,copy.worldRemainder269Aux);Vector(writer,copy.worldRemainder269Shots);
    Vector(writer,copy.wheatPlants269);
    Vector(writer,copy.dayZombies273);Vector(writer,copy.nightZombies281);Vector(writer,copy.jackboxZombies300);
    SourceGraphVector53(writer,copy.sourceGraphs313,copy.sourceZombies);Vector(writer,copy.waterZombies313);Vector(writer,copy.heavyZombies313);Vector(writer,copy.extendedZombies313);
    Vector(writer,copy.sourceObstacles313);Vector(writer,copy.capturedPlants314);
    writer.F32(copy.sourceGoldDropPoints41);writer.I32(copy.sourceGoldCurseDueWave41);writer.I32(copy.sourceGoldCurseLeaderWave41);writer.I32(copy.sourceGoldCurseRewardWave41);writer.I32(copy.sourceGoldSpCurseDueWave41);writer.I32(copy.sourceGoldSpCurseRewardWave41);
    writer.F32(copy.sourcePoints);writer.I32(copy.extendedBoard313.ultimateCount);writer.I32(copy.extendedBoard313.ultimateFootballDrownCount);writer.F32(copy.extendedBoard313.punishTime);
    Vector(writer,copy.bossZombies361);FieldsBossRoom366(writer,copy.bossRoom366);
    TravelFields369(writer,copy.travelBuff369,copy.travelBuffCooldown369);
    Vector(writer,copy.worldMiasmas41);
    if(!writer.valid)return false;
    if (metadata.Size() > kNativeFusionSnapshotMaximumDecodedBytes - nativeBody.Size()) return false;
    LawnNet::NetBuffer raw;
    raw.WriteBytes(metadata.Data(),metadata.Size());raw.WriteBytes(nativeBody.Data(),nativeBody.Size());
    uint8_t flags=0;
    std::vector<uint8_t> compressed;
    const std::vector<uint8_t>* payload=&raw.mData;
    if (raw.Size() > kMaximumBytes-kNativeFusionSnapshotHeaderBytes)
    {
        compressed.resize(kMaximumBytes-kNativeFusionSnapshotHeaderBytes);
        uLongf bytes=static_cast<uLongf>(compressed.size());
        if (compress2(compressed.data(),&bytes,raw.Data(),static_cast<uLong>(raw.Size()),Z_BEST_SPEED)!=Z_OK) return false;
        compressed.resize(bytes);payload=&compressed;flags=1;
    }
    LawnNet::NetBuffer encoded;
    encoded.WriteU32(kMagic);encoded.WriteU16(kVersion);encoded.WriteU8(flags);encoded.WriteU8(0);
    encoded.WriteU32(static_cast<uint32_t>(metadata.Size()));encoded.WriteU32(static_cast<uint32_t>(nativeBody.Size()));
    encoded.WriteU32(static_cast<uint32_t>(payload->size()));encoded.WriteU32(LawnNet::NetFnv1a32(raw.Data(),raw.Size()));
    encoded.WriteBytes(payload->data(),payload->size());
    nativeBody = std::move(encoded);
    return true;
}

bool DecodeNativeSnapshot(LawnNet::NetBuffer& wire, const std::vector<FusionBankEligibleCard>& eligible, uint32_t expectedEpoch, NativeSnapshotFrame& frame, LawnNet::NetBuffer& nativeBody)
{
    LawnFusion::Perf377::Scope perf377(LawnFusion::Perf377::Counter::SnapshotDecode);
    auto candidate = wire;
    uint32_t magic=0,hash=0,metadataBytes=0,bodyBytes=0,payloadBytes=0;
    uint16_t version=0;uint8_t flags=0,reserved=0;
    if (candidate.Remaining()>kMaximumBytes || !candidate.ReadU32(&magic) || magic!=kMagic ||
        !candidate.ReadU16(&version) || version!=kVersion || !candidate.ReadU8(&flags) || flags>1 ||
        !candidate.ReadU8(&reserved) || reserved || !candidate.ReadU32(&metadataBytes) ||
        !candidate.ReadU32(&bodyBytes) || !candidate.ReadU32(&payloadBytes) || !candidate.ReadU32(&hash) ||
        candidate.Remaining()!=payloadBytes || metadataBytes>kNativeFusionSnapshotMaximumDecodedBytes ||
        bodyBytes>kNativeFusionSnapshotMaximumDecodedBytes-metadataBytes) return false;
    const size_t rawBytes=size_t(metadataBytes)+bodyBytes;
    if (!rawBytes || !payloadBytes || (!flags && payloadBytes!=rawBytes)) return false;
    std::vector<uint8_t> raw(rawBytes);
    if (flags)
    {
        z_stream stream{};
        stream.next_in=const_cast<Bytef*>(candidate.Data()+candidate.mReadPos);stream.avail_in=payloadBytes;
        stream.next_out=raw.data();stream.avail_out=static_cast<uInt>(raw.size());
        if (inflateInit(&stream)!=Z_OK) return false;
        const int status=inflate(&stream,Z_FINISH);
        const bool complete=status==Z_STREAM_END && stream.total_in==payloadBytes && stream.total_out==rawBytes;
        inflateEnd(&stream);
        if (!complete) return false;
        candidate.mReadPos+=payloadBytes;
    }
    else if (payloadBytes!=rawBytes || !candidate.ReadBytes(raw.data(),raw.size())) return false;
    if (LawnNet::NetFnv1a32(raw.data(),raw.size())!=hash) return false;
    LawnNet::NetBuffer metadata;
    metadata.mData.assign(raw.begin(),raw.begin()+metadataBytes);
    NativeSnapshotFrame decoded;
    Reader reader{metadata}; reader.U32(decoded.epoch); reader.U8(decoded.background); reader.Bool(decoded.selectionCommitted);
    Fields(reader, decoded.selection); Vector(reader, decoded.selection.packets, kFusionBankCapacity);
    Vector(reader, decoded.packets, 32); Vector(reader, decoded.plants, 1024); Vector(reader, decoded.projectiles, 1024); Vector(reader, decoded.coldZombies, 1024); Vector(reader, decoded.butterZombies, 1024); Vector(reader, decoded.zombieActions, 1024); Vector(reader, decoded.coins, 1024);
    GloveFields(reader, decoded);
    reader.I32(decoded.money);LaserBallRegistry937Fields41(reader,decoded.sourceLaserBalls937_41);
    reader.U16(decoded.temporaryLightLevel);reader.F32(decoded.sourceIceDoomFreezeTime41);reader.U8(decoded.sourceSwordTools24441);reader.Bool(decoded.sourceMagicSnowUpgrade41);reader.Bool(decoded.sourceLuckyBlover22941);reader.F32(decoded.sourceSolarCountDown41);FieldsSourceCornerGrid219_41(reader,decoded.sourceCornerGrid219_41);FieldsSourcePumpinerDictionary41(reader,decoded.sourceEndChestDictionary41);reader.U16(decoded.sourcePumpinerChestOpen41.owner.id);reader.U32(decoded.sourcePumpinerChestOpen41.owner.token);reader.U8(decoded.sourcePumpinerChestOpen41.slot);reader.U16(decoded.sourcePaintingOpen210_41.target.id);reader.U32(decoded.sourcePaintingOpen210_41.target.token);reader.U8(decoded.sourcePaintingOpen210_41.drawer);reader.U32(decoded.sourcePaintingOpen210_41.openingSequence);reader.Bool(decoded.sourcePaintingOpen210_41.previousPause);uint32_t treasureLow1296=0,treasureHigh1296=0;reader.U32(treasureLow1296);reader.U32(treasureHigh1296);decoded.sourceTreasureCells1296_41=uint64_t(treasureLow1296)|(uint64_t(treasureHigh1296)<<32);reader.U32(decoded.sourceTimeStartNativeTick41);reader.F32(decoded.sourceTimeAnchor41);
    if(reader.valid)reader.valid=DecodeFusionAdventureSession273(metadata,decoded.adventure);
    Vector(reader, decoded.garlicZombies, 1024);
    Vector(reader, decoded.sourceZombies, 1024);
    Vector(reader, decoded.equipmentCoins,1024);Vector(reader, decoded.equipmentPlants,1024);Vector(reader,decoded.zombieIdentities,1024);
    Vector(reader,decoded.star269Plants,1024);SourceStarVector41(reader,decoded);Vector(reader,decoded.doom269Plants,1024);
    Vector(reader,decoded.companions269,1024);Vector(reader,decoded.companionPlants269,1024);
    WorldPlantsVector973(reader,decoded.worldPlants269,decoded.plants);Vector(reader,decoded.worldBeams269,1024);
    Vector(reader,decoded.droppedCards269,128);Vector(reader,decoded.rollingPlants269,1024);
    Vector(reader,decoded.fertilizeCoins269,1024);
    Fields(reader,decoded.worldRemainder269Board);reader.Bool(decoded.goldHypnoSummoned);
    Vector(reader,decoded.worldRemainder269Aux,1024);Vector(reader,decoded.worldRemainder269Shots,1024);
    Vector(reader,decoded.wheatPlants269,1024);
    Vector(reader,decoded.dayZombies273,1024);Vector(reader,decoded.nightZombies281,1024);Vector(reader,decoded.jackboxZombies300,1024);
    SourceGraphVector53(reader,decoded.sourceGraphs313,decoded.sourceZombies);Vector(reader,decoded.waterZombies313,1024);Vector(reader,decoded.heavyZombies313,1024);Vector(reader,decoded.extendedZombies313,1024);
    Vector(reader,decoded.sourceObstacles313,1024);Vector(reader,decoded.capturedPlants314,1024);
    reader.F32(decoded.sourceGoldDropPoints41);reader.I32(decoded.sourceGoldCurseDueWave41);reader.I32(decoded.sourceGoldCurseLeaderWave41);reader.I32(decoded.sourceGoldCurseRewardWave41);reader.I32(decoded.sourceGoldSpCurseDueWave41);reader.I32(decoded.sourceGoldSpCurseRewardWave41);
    reader.F32(decoded.sourcePoints);reader.I32(decoded.extendedBoard313.ultimateCount);reader.I32(decoded.extendedBoard313.ultimateFootballDrownCount);reader.F32(decoded.extendedBoard313.punishTime);
    Vector(reader,decoded.bossZombies361,1024);FieldsBossRoom366(reader,decoded.bossRoom366);
    TravelFields369(reader,decoded.travelBuff369,decoded.travelBuffCooldown369);
    Vector(reader,decoded.worldMiasmas41,36);
    if (!reader.valid || metadata.Remaining() || decoded.epoch != expectedEpoch || !ValidateNativeSnapshotFrame(decoded, eligible)) return false;
    LawnNet::NetBuffer body;
    body.mData.assign(raw.begin()+metadataBytes,raw.end());
    frame = std::move(decoded); nativeBody = std::move(body); wire.mReadPos = candidate.mReadPos;
    return true;
}
}
