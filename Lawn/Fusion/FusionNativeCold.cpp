#include "FusionNativeAdventure273.h"
#include "FusionNativeProjection313.h"
#include "FusionNativeJackbox309Bridge.h"
#include "FusionNativeThornsAloes1409_41.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativePoison.h"
#include "FusionNativeChomper268.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativeTravelConsumers369.h"
#include "FusionNativeCold.h"
#include "FusionNativeRemaining6_41.h"
#include "FusionNativeGarg41.h"
#include "FusionNativeSpruce41.h"
#include "FusionNativeSnowGun363.h"
#include "FusionHeavyZombie313BRules.h"
#include "FusionColdRules.h"
#include "FusionNative.h"
#include "FusionNativeZombie313Dispatch.h"
#include "FusionNativeSummon269.h"
#include "FusionNativeDefender.h"
#include "FusionNativeExtras268.h"
#include "FusionNativeCherryShooter.h"
#include "FusionRollingProjectileRules.h"
#include "FusionBasePlantRules.h"
#include "FusionBatchActionRules.h"
#include "SpecialZombie269Rules.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/TodFoley.h"
#include "../../Sexy.TodLib/TodParticle.h"
#include <cmath>
#include <limits>
#include <vector>

namespace LawnFusion
{
// Root-owned catalog admission. Remains false until each complete4.1 target
// family (including its model/activity proof) is explicitly activated.
bool FusionUsesSource41Zombie(int id);
FusionColdPolicy GetNativeColdPolicy(const Zombie* target)
{
    const auto* data=GetNativeSourceZombieData(target);
    if(!data||!FusionUsesSource41Zombie(data->kind))return {};
    auto policy=GetFusionColdPolicy41(data->kind,GetNativeFusionZombieStatus(target),data->beforeDying);
    if(!NativeGarg41ControlAllowed(target,FusionControlOperation41::SetCold))policy.coldNoop=true;
    if(!NativeGarg41ControlAllowed(target,FusionControlOperation41::SetFreeze))policy.freezeNoop=true;
    // These are actual per-call base facts, not persisted policy/history.
    // Ordinary source worlds exclude all TravelAdvanced writers (including1011).
    const auto* action=GetNativeZombieActionData(target);
    policy=BindFusionColdWorld41(policy,false,action&&action->sourceUltiEmbered41,
        GetNativeSourceStarMissionResult41(target->mBoard,17,1));
    const bool needCold=!policy.coldNoop;
    const bool needFreeze=!policy.freezeNoop&&policy.freezeRoute==FusionColdFreezeRoute41::Freeze;
    if(!needCold&&!needFreeze)return policy;
    const auto unavailable=[&](){if(needCold)policy.coldImplemented=false;if(needFreeze)policy.freezeImplemented=false;return policy;};
    if(!NativeSourceDamage41WorldSupported(target->mBoard))return unavailable();
    float x=0,y=0;bool pointRead=false;
    Zombie* aura=nullptr;
    while(target->mBoard->IterateZombies(aura))
    {
        const auto* other=GetNativeSourceZombieData(aura);
        if(!other||other->kind!=222||!FusionUsesSource41Zombie(222)||
           int64_t(target->mRow)-aura->mRow>2||int64_t(aura->mRow)-target->mRow>2)continue;
        // GetCertainZombies(222) has no health, team, status or collider filter.
        if(!pointRead){if(!NativeSourcePoint313(target,"",x,y))return unavailable();pointRead=true;}
        float ax=0,ay=0;if(!NativeSourcePoint313(aura,"",ax,ay))return unavailable();
        if(FusionColdAura222Touches41(target->mRow,x,y,aura->mRow,ax,ay))
            return BindFusionColdWorld41(policy,true,policy.freezeUltiEmbered,policy.freezeStar17First);
    }
    return policy;
}
bool HasNativeSource41Controls(const Zombie* target)
{
    const auto* data=GetNativeSourceZombieData(target);
    return data&&FusionUsesSource41Zombie(data->kind);
}
bool NativeSource41ControlAllowed(const Zombie* target,FusionControlOperation41 operation,int level)
{
    const auto* data=GetNativeSourceZombieData(target);
    if(!data||!FusionUsesSource41Zombie(data->kind))return false;
    if(operation==FusionControlOperation41::SetCold||operation==FusionControlOperation41::SetFreeze){
        if(!FusionColdVirtualCallAllowed(GetNativeColdPolicy(target),operation==FusionControlOperation41::SetFreeze,level))return false;
    }else if(!FusionZombieControlAllowed41(FusionZombieControlPolicy41(data->kind,operation),level))return false;
    const int status=GetNativeFusionZombieStatus(target);
    if(!NativeGarg41ControlAllowed(target,operation))return false;
    if(operation==FusionControlOperation41::Buttered&&data->kind==251&&data->health<=1)return false;
    if(operation==FusionControlOperation41::Buttered)
        return FusionZombieBaseButterTarget41(data->kind,status,data->beforeDying);
    if(operation==FusionControlOperation41::SetMindControl)return !target->mMindControlled&&status!=1;
    return true;
}
namespace
{
bool LegacyColdRejected(const Zombie* target)
{return !HasNativeSource41Controls(target)&&NativeSummon269RejectCold(target);}
bool HostObject(const GameObject* object)
{
    return object && object->mApp && !object->mApp->NetIsClient() && !object->mNetGhost &&
        IsNativeFusionBoard(object->mBoard) && NativeFusionBackgroundValid(static_cast<uint8_t>(object->mBoard->mBackground));
}
bool HostTarget(Zombie* zombie,bool allowControlled=false)
{
    if(!HostObject(zombie)||zombie->IsDeadOrDying()||zombie->mBodyHealth<=0||
        (!allowControlled&&zombie->mMindControlled)||(GetNativeSourceZombieData(zombie)&&zombie->mOnHighGround))return false;
    if(IsNativeZombie313(zombie)){NativeZombie313Semantics v;return GetNativeZombie313Semantics(zombie,v)&&v.status!=1;}
    if(!NativeFusionGroundTerrainAllowed(static_cast<uint8_t>(zombie->mBoard->mBackground),zombie->mRow,zombie->mInPool))return false;
    const auto* source=GetNativeSourceZombieData(zombie);
    const bool paper=source&&SpecialZombie269PaperKind(source->kind)&&
        (zombie->mZombiePhase==PHASE_NEWSPAPER_READING||zombie->mZombiePhase==PHASE_NEWSPAPER_MADDENING||zombie->mZombiePhase==PHASE_NEWSPAPER_MAD);
    return (IsNativeFusionGroundZombie(zombie)&&!zombie->IsFlying()&&(!source||zombie->mZombiePhase==PHASE_ZOMBIE_NORMAL||paper))||
        zombie->mZombieType==ZOMBIE_BALLOON;
}
FusionColdState ReadState(Zombie* zombie, const NativeZombieColdData& data)
{
    return {data.level,data.threshold,zombie->mChilledCounter,zombie->mIceTrapCounter};
}
Zombie* Commit(Zombie* zombie, NativeZombieColdData& data, const FusionColdState& requested,int sourceOperation=0,int sourceTicks=0,int sourceControlLevel=0,bool virtualFreeze=false)
{
    auto state=requested;
    auto* current=&data;
    if(const auto* source=GetNativeSourceZombieData(zombie))
    {
        const int status=GetNativeFusionZombieStatus(zombie);
        if(!HasNativeSource41Controls(zombie)&&SpecialZombie269RejectEffect(source->kind,status,SpecialZombie269StatusEffect::Cold))state.chilledTicks=zombie->mChilledCounter;
        if(!HasNativeSource41Controls(zombie)&&SpecialZombie269RejectEffect(source->kind,status,SpecialZombie269StatusEffect::Freeze))state.frozenTicks=zombie->mIceTrapCounter;
        // Source AddfreezeLevel commits level/threshold before virtual SetFreeze.
    }
    current->level = state.level;
    current->threshold = state.threshold;
    const auto* source=GetNativeSourceZombieData(zombie);
    if(source&&HasNativeSource41Controls(zombie)&&FusionColdOwnFreezeAudio41(source->kind)&&(sourceOperation==2||virtualFreeze))
    {
        // AddfreezeLevel's reset/threshold commit precedes its virtual call.
        // Jackbox's own Pause precedes every base guard, even a no-op/refresh.
        auto* board=zombie->mBoard;const auto* context=GetNativeContext(board);
        if(!context)return nullptr;
        const NativePoisonRecipient41 key{zombie->mApp,board,GetNativeContextLifetimeSerial41(board),context->epoch,
            board->mZombies.DataArrayGetID(zombie),source->instanceToken,zombie->mNetId,source->kind};
        if(!PauseNativeJackboxFreezeAllocated41(key)||(zombie=ResolveNativePoisonRecipient41(key))==nullptr)return nullptr;
        current=GetOrCreateNativeZombieColdData(zombie,true);if(!current)return nullptr;
        const auto before=ReadState(zombie,*current);
        if(!TrySetFusionColdFreeze(before,sourceOperation==2?sourceTicks:kFusionColdFreezeTicks,state,
            GetNativeColdPolicy(zombie),sourceControlLevel))return zombie;
    }
    if (zombie->mDead || zombie->IsDeadOrDying() || zombie->mBodyHealth <= 0)
    {
        // A committed post-damage callback may still own the retiring DataArray
        // generation. Retain its counters without recreating removed effects.
        const bool deadFreeze=GetNativeColdPolicy(zombie).simulation==FusionColdSimulation::Source41&&
            GetNativeFusionZombieStatus(zombie)==1&&
            GetNativeColdPolicy(zombie).freezeRoute==FusionColdFreezeRoute41::Freeze&&
            (sourceOperation==2||(sourceOperation==0&&state.frozenTicks>zombie->mIceTrapCounter));
        if(!deadFreeze)
        {
            zombie->mChilledCounter = state.chilledTicks;
            zombie->mIceTrapCounter = state.frozenTicks;
        }
        // Source4.1 SetFreeze returns at status1 before its nested SetCold.
        // Accumulation above still commits; preserve the retiring real counters.
    }
    else if(IsNativeZombie313(zombie)&&!HasNativeSource41Controls(zombie))
    {
        if(sourceOperation==1)NativeZombie313ApplyCold(zombie,false,sourceTicks,sourceControlLevel);
        else if(sourceOperation==2)NativeZombie313ApplyCold(zombie,true,sourceTicks,sourceControlLevel);
        else if(state.frozenTicks>zombie->mIceTrapCounter)NativeZombie313ApplyCold(zombie,true,state.frozenTicks,sourceControlLevel);
        else zombie->SetColdCounters(state.chilledTicks,state.frozenTicks);
    }
    else zombie->SetColdCounters(state.chilledTicks,state.frozenTicks);
    // These are snapshot mirrors, never ticked here.
    current->chilledTicks = zombie->mChilledCounter;
    current->frozenTicks = zombie->mIceTrapCounter;
    return zombie;
}
bool Piercing(const Projectile* projectile)
{
    const auto* data = GetNativeProjectileData(projectile);
    const auto* profile = data ? FindFusionColdProjectileProfile(data->kind) : nullptr;
    return profile && profile->maximumHits > 1 && IsNativeColdProjectile(projectile);
}
bool Overlaps(const Sexy::Rect& a, const Sexy::Rect& b)
{
    return a.mX <= b.mX+b.mWidth && a.mX+a.mWidth >= b.mX &&
        a.mY <= b.mY+b.mHeight && a.mY+a.mHeight >= b.mY;
}
void IceDoomBurst(Projectile* projectile)
{
    float x=0,y=0;
    if (!GetNativeTimedPeaProjectileCenter(projectile,x,y)) return;
    // AoeDamage.MidBomb calls Bomb with rangeRow1 (3D3AF4), radius1.5,
    // damage10/Explode10. It includes the current and earlier direct victims.
    std::vector<ZombieID> victims; Zombie* zombie=nullptr;
    while (projectile->mBoard->IterateZombies(zombie))
    {
        if (!HostTarget(zombie) || !FusionColdBurstCanDamage(GetNativeFusionZombieStatus(zombie),
            zombie->mMindControlled,zombie->mRow-projectile->mRow,1)) continue;
        const auto r=zombie->GetZombieRect();
        if (FusionBatchCircleTouchesRect(x,y,1.5,r.mX,r.mY,r.mWidth,r.mHeight)) victims.push_back(projectile->mBoard->ZombieGetID(zombie));
    }
    for (auto id:victims)
        if ((zombie=projectile->mBoard->ZombieTryToGet(id)) && HostTarget(zombie)) zombie->TakeDamage(10,18U);
    projectile->mApp->AddTodParticle(x,y,projectile->mRenderOrder+1,PARTICLE_POWIE);
    LawnNet::NetBroadcastParticle(projectile->mApp,x,y,projectile->mRenderOrder+1,PARTICLE_POWIE);
    LawnNet::NetTrace("Fusion native IceDoomBullet burst id=%u targets=%zu damage=10 tick=%d",projectile->mNetId,victims.size(),projectile->mBoard->mMainCounter);
}
}

bool IsNativeIceShroom(const Plant* plant)
{
    const auto* data = GetNativePlantData(plant);
    return data && data->kind == 10;
}
void InitializeNativeIceShroom(Plant* plant)
{
    if (!IsNativeIceShroom(plant) || !HostObject(plant) || plant->mDead) return;
    plant->SetSleeping(false);
    plant->mWakeUpCounter = 0;
    plant->mState = STATE_DOINGSPECIAL;
    plant->mDoSpecialCountdown = kFusionIceShroomFuseTicks;
    LawnNet::NetTrace("Fusion native IceShroom init id=%u token=%u fuse=%d tick=%d",
        plant->mNetId,GetNativePlantData(plant)->instanceToken,plant->mDoSpecialCountdown,plant->mBoard->mMainCounter);
}
bool ApplyNativeIceShroom(Plant* plant)
{
    if (!IsNativeIceShroom(plant)) return false;
    if (!HostObject(plant) || plant->mDead) return true;
    float x = static_cast<float>(plant->mBoard->GetCellCenterX(plant->mPlantCol,plant->mRow));
    float y = static_cast<float>(plant->mBoard->GridToPixelY(plant->mPlantCol,plant->mRow)+50);
    plant->GetShadowCenter(x,y);
    if (!ApplyNativeColdBoardFreeze(plant->mBoard,x,y)) return true;
    LawnNet::NetTrace("Fusion native IceShroom effect plant=%u tick=%d",plant->mNetId,plant->mBoard->mMainCounter);
    plant->Die();
    return true;
}
bool ApplyNativeColdBoardFreeze(Board* board, float x, float y)
{
    if (!board || !board->mApp || board->mApp->mBoard!=board || board->mApp->NetIsClient() ||
        !IsNativeFusionBoard(board) || !NativeFusionBackgroundValid(static_cast<uint8_t>(board->mBackground)) || !std::isfinite(x) || !std::isfinite(y)) return false;
    // Also a continuation of an already-admitted death effect. Do not reject
    // the remaining callbacks merely because a previous kill awarded the level.
    Plant* influenced=nullptr;while(board->IteratePlants(influenced))if(!influenced->mDead){InfluenceNativeSourceThornsAloes1409ByIce41(influenced);InfluenceNativeSourceSpruce41ByIce(influenced);InfluenceNativeSourceSwordByIce1469_41(influenced);InfluenceNativeSourceWaterShield1470ByIce41(influenced);InfluenceNativeSourceShulk1218ByIce41(influenced);}
    NativeDefenderElementPulse(board,FusionDefenderElement::Freeze);
    NativeMachine268Element(board,-1,1);
    std::vector<ZombieID> targets;
    Zombie* zombie = nullptr;
    while (board->IterateZombies(zombie))
        if (HostTarget(zombie)) targets.push_back(board->ZombieGetID(zombie));
    for (const auto id : targets)
    {
        zombie = board->ZombieTryToGet(id);
        if (!HostTarget(zombie)) continue;
        if (!ApplyNativeColdFreeze(zombie,kFusionColdFreezeTicks)) continue;
        zombie->TakeDamage(20,2U); // NormalAll1; no Ice2 SetCold overwrite.
        const auto* data=GetNativeZombieColdData(zombie);
        if (!data) continue;
        LawnNet::NetTrace("Fusion native board freeze target=%u level=%d threshold=%d slow=%d freeze=%d damage=20 tick=%d",
            zombie->mNetId,data->level,data->threshold,zombie->mChilledCounter,zombie->mIceTrapCounter,board->mMainCounter);
    }
    board->mApp->PlayFoley(FOLEY_FROZEN);
    board->mApp->AddTodParticle(x,y,static_cast<int>(RENDER_LAYER_TOP),PARTICLE_ICE_TRAP);
    LawnNet::NetBroadcastParticle(board->mApp,x,y,static_cast<int>(RENDER_LAYER_TOP),PARTICLE_ICE_TRAP);
    return true;
}
bool IsNativeColdProjectile(const Projectile* projectile)
{
    const auto* data = GetNativeProjectileData(projectile);
    return data && FindFusionColdProjectileProfile(data->kind) && (IsNativeSnowBall363(projectile)||IsNativeTimedPeaProjectile(projectile));
}
bool PrepareNativeColdHit(Projectile* projectile,Zombie* target,int& damage,FusionColdDamageContext& context,
    int sourceForce,int sourceControlLevel)
{
    const auto* npcShot=GetNativeProjectileData(projectile);
    const bool npc15=npcShot&&npcShot->kind==15&&npcShot->sourceRevision41&&npcShot->sourceShootByZombie41&&npcShot->sourceFromType41==-1;
    if (!IsNativeColdProjectile(projectile) || !HostObject(projectile) || projectile->mDead ||
        !HostTarget(target,IsNativeSnowBall363(projectile)||npc15) || target->mBoard != projectile->mBoard ||
        (IsNativeSnowBall363(projectile)||npc15?target->mMindControlled!=GetNativeProjectileData(projectile)->isZombieBullet:!NativeTimedPeaProjectileCanHit(projectile,target))) return false;
    const auto* payload = GetNativeProjectileData(projectile);
    if(LegacyColdRejected(target))
    {
        // Reference-only immunity. Source41 dispatch is operation-specific;
        // Money inherits AddfreezeLevel/Cold/Freeze despite its other no-ops.
        const auto* profile=FindFusionColdProjectileProfile(payload->kind);
        if(!profile||damage<=0||damage>(std::numeric_limits<int>::max)()/profile->baseDamageMultiplier)return false;
        damage*=profile->baseDamageMultiplier;context.projectileKind=payload->kind;
        context.delivery=FusionColdDamageDelivery::ProjectileProfile;context.sourceControlLevel=sourceControlLevel;return true;
    }
    auto* data = GetOrCreateNativeZombieColdData(target);
    FusionColdState next;
    int resolved = 0;
    if(!data)return false;const auto before=ReadState(target,*data);
    if (!TryPrepareFusionColdHit(payload->kind,before,damage,next,resolved,GetNativeColdPolicy(target),sourceForce)) return false;
    const bool travelFreezeBoost=(payload->kind==18||payload->kind==24)&&HasNativeTravelAdvanced369(projectile->mBoard,18);
    if(travelFreezeBoost&&next.frozenTicks>0)
    {
        const auto* profile=FindFusionColdProjectileProfile(payload->kind);
        const int64_t boosted=int64_t(damage)*profile->baseDamageMultiplier*10;
        if(boosted>(std::numeric_limits<int>::max)())return false;
        resolved=int(boosted);
    }
    const auto* profile=FindFusionColdProjectileProfile(payload->kind);
    const bool virtualFreeze=before.frozenTicks==0&&int64_t(before.level)+profile->levelPerHit>=before.threshold;
    target=Commit(target,*data,next,0,0,sourceForce,virtualFreeze);
    if(!target)return false;data=GetNativeZombieColdData(target);if(!data)return false;
    // Effect/status dispatch can suppress a requested Freeze. Use the real
    // committed counter, not the speculative pre-virtual state, for damage.
    if(GetNativeColdPolicy(target).simulation==FusionColdSimulation::Source41&&
        !(travelFreezeBoost&&target->mIceTrapCounter>0))
    {
        int actual=0;
        if(!TryGetFusionColdHitDamage(payload->kind,damage,target->mIceTrapCounter>0,actual))return false;
        resolved=actual;
    }
    damage = resolved;
    context.projectileKind = payload->kind;
    context.sourceControlLevel=sourceControlLevel;
    context.delivery=FusionColdDamageDelivery::ProjectileProfile;
    if (payload->specialType==1 && !FindFusionColdProjectileProfile(payload->kind)->coldThroughShield)
        context.delivery=FusionColdDamageDelivery::IceShieldless; // Source way9 SnowPea/ExtremeSnowPea.
    LawnNet::NetTrace("Fusion native cold prepare projectile=%u kind=%u target=%u level=%d threshold=%d slow=%d freeze=%d damage=%d tick=%d",
        projectile->mNetId,payload->kind,target->mNetId,data->level,data->threshold,target->mChilledCounter,target->mIceTrapCounter,damage,projectile->mBoard->mMainCounter);
    return true;
}
void NativeColdDamageAfterShield(Zombie* target, const FusionColdDamageContext& context, bool shieldPassed)
{
    const bool applies=context.delivery == FusionColdDamageDelivery::ProjectileProfile ?
        FusionColdAppliesAfterShield(context.projectileKind,shieldPassed) :
        FusionColdDeliveryAppliesAfterShield(context.delivery,shieldPassed);
    if (!applies) return;
    if(context.projectileKind==101)
    {
        (void)ApplyNativeColdSlowFor41(target,kFusionColdSlowTicks,context.sourceControlLevel,true);
    }else ApplyNativeColdSlow(target,context.sourceControlLevel);
}
void ApplyNativeColdSlow(Zombie* target,int sourceControlLevel)
{(void)ApplyNativeColdSlowFor41(target,kFusionColdSlowTicks,sourceControlLevel,false);}
bool ApplyNativeColdSlowFor41(Zombie* target,int ticks,int sourceControlLevel,bool allowControlled)
{
    if(const auto*d=GetNativeSourceZombieData(target);d&&d->kind==261&&FusionUsesSource41Zombie(261))return NativeRemaining6Effect41(target,0);
    if(ticks<0||ticks>FusionColdSlowRequestLimit(GetNativeColdPolicy(target).simulation)||!HostTarget(target,allowControlled)||LegacyColdRejected(target))return false;
    auto* data=GetOrCreateNativeZombieColdData(target);FusionColdState next;
    if(!data||!TrySetFusionColdSlow(ReadState(target,*data),next,GetNativeColdPolicy(target),sourceControlLevel,ticks))return false;
    if(NativeSourceWaterSpray41Pending(target)){
        auto* app=target->mApp;auto* board=target->mBoard;const auto serial=GetNativeContextLifetimeSerial41(board);
        const auto uid=board->mZombies.DataArrayGetID(target),epoch=GetNativeContext(board)->epoch;
        const auto* sd=GetNativeSourceZombieData(target);const uint32_t token=sd?sd->instanceToken:0;
        NativeSourceSpruce41ColdStarting(target,GetNativeColdPolicy(target).coldForwardsFromFreeze,sourceControlLevel);
        if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||!GetNativeContext(board)||GetNativeContext(board)->epoch!=epoch)return true;
        target=board->mZombies.DataArrayTryToGet(uid);sd=GetNativeSourceZombieData(target);
        if(!target||target->mDead||!sd||sd->instanceToken!=token)return true;
        data=GetOrCreateNativeZombieColdData(target);
        if(!data||!TrySetFusionColdSlow(ReadState(target,*data),next,GetNativeColdPolicy(target),sourceControlLevel,ticks))return true;
    }
    Commit(target,*data,next,1,ticks,sourceControlLevel);return true;
}
bool ApplyNativeColdSlowAllocated41(const NativePoisonRecipient41&recipient,int ticks,int controlLevel)
{
 auto*z=ResolveNativePoisonRecipient41(recipient);if(!z||!HasNativeSource41Controls(z)||!HostObject(z)||
  ticks<0||ticks>FusionColdSlowRequestLimit(GetNativeColdPolicy(z).simulation))return false;
 if(!z->mDead&&!z->IsDeadOrDying()&&z->mBodyHealth>0)return ApplyNativeColdSlowFor41(z,ticks,controlLevel,true);
 // The admitted virtual call continues on the same retained source object.
 // Commit already implements Source status1 nested-freeze early return and
 // the retiring counter mirror; this never restores a native actor to life.
 auto*d=GetOrCreateNativeZombieColdData(z,true);FusionColdState next;
 if(!d||!TrySetFusionColdSlow(ReadState(z,*d),next,GetNativeColdPolicy(z),controlLevel,ticks))return false;
 Commit(z,*d,next,1,ticks,controlLevel);return true;
}
bool ApplyNativeColdFreezeAllocated41(const NativePoisonRecipient41&recipient,int ticks,int controlLevel)
{
 auto*z=ResolveNativePoisonRecipient41(recipient);const auto*source=GetNativeSourceZombieData(z);
 if(!z||!source||!HasNativeSource41Controls(z)||!HostObject(z)||!NativeSourceDamage41WorldSupported(recipient.board)||ticks<0)return false;
 if(source->kind==233||source->kind==241||source->kind==253)controlLevel=0;
 auto*d=GetOrCreateNativeZombieColdData(z,true);FusionColdState next;
 if(!d||!TrySetFusionColdFreeze(ReadState(z,*d),ticks,next,GetNativeColdPolicy(z),controlLevel))return false;
 Commit(z,*d,next,2,ticks,controlLevel);return true;
}
bool ApplyNativeColdFreeze(Zombie* target,int ticks,int sourceControlLevel)
{
    if(const auto*d=GetNativeSourceZombieData(target);d&&FusionUsesSource41Zombie(d->kind)&&(d->kind==233||d->kind==241))sourceControlLevel=0; // Actual override forwards base with freezeLevel0.
    if(const auto*d=GetNativeSourceZombieData(target);d&&d->kind==253&&FusionUsesSource41Zombie(253))sourceControlLevel=0; // Jackbox override forwards base with level0.
    if (!HostTarget(target) || LegacyColdRejected(target)) return false;
    if(const auto* source=GetNativeSourceZombieData(target);source&&!HasNativeSource41Controls(target)&&
       SpecialZombie269RejectEffect(source->kind,GetNativeFusionZombieStatus(target),SpecialZombie269StatusEffect::Freeze))return false;
    auto* data=GetOrCreateNativeZombieColdData(target);
    FusionColdState next;
    if (!data || !TrySetFusionColdFreeze(ReadState(target,*data),ticks,next,GetNativeColdPolicy(target),sourceControlLevel)) return false;
    Commit(target,*data,next,2,ticks,sourceControlLevel);
    return true;
}
bool UpdateNativeColdContact(Plant* plant)
{
    const auto* data=GetNativePlantData(plant);
    const auto* profile=data ? FindFusionColdContactProfile(data->kind) : nullptr;
    if (!profile) return false;
    if (!HostObject(plant) || plant->mDead) return true;
    float x=0,y=0;
    if (!plant->GetShadowCenter(x,y)) return true;
    const double width=profile->width*kFusionBasePixelsX,height=profile->height*kFusionBasePixelsY;
    const double left=x+profile->centerXFromShadow*kFusionBasePixelsX-width*.5;
    const double top=y-profile->centerYFromShadow*kFusionBasePixelsY-height*.5;
    Zombie* target=nullptr;
    while (plant->mBoard->IterateZombies(target))
    {
        if (!HostTarget(target) || !FusionColdContactCanTrigger(data->kind,GetNativeFusionZombieStatus(target),
            target->mRow==plant->mRow,target->mMindControlled,!target->mHasHead,target->mIceTrapCounter)) continue;
        const auto rect=target->GetZombieRect();
        if (rect.mX>left+width || rect.mX+rect.mWidth<left || rect.mY>top+height || rect.mY+rect.mHeight<top ||
            !ApplyNativeColdFreeze(target,profile->freezeTicks)) continue;
        plant->mApp->PlayFoley(FOLEY_FROZEN);
        plant->mApp->AddTodParticle(x,y,plant->mRenderOrder+1,PARTICLE_ICE_TRAP);
        LawnNet::NetBroadcastParticle(plant->mApp,x,y,plant->mRenderOrder+1,PARTICLE_ICE_TRAP);
        LawnNet::NetTrace("Fusion native contact freeze plant=%u kind=%u target=%u ticks=%d",plant->mNetId,data->kind,target->mNetId,profile->freezeTicks);
        plant->Die();
        break;
    }
    return true;
}
bool AddNativeColdLevel(Zombie* target,int amount,int sourceForce,bool allowControlled)
{
    if (LegacyColdRejected(target)) return false;
    // Continuation of an admitted collision, also after lethal damage. The
    // metadata factory checks the allocated full generation, not its old HP.
    if (!HostObject(target) || target->mApp->mBoard != target->mBoard ||
        (!IsNativeFusionGroundZombie(target)&&target->mZombieType!=ZOMBIE_BALLOON) || (!allowControlled&&target->mMindControlled)) return false;
    auto* data = GetOrCreateNativeZombieColdData(target,true);
    FusionColdState next;
    if(!data)return false;const auto before=ReadState(target,*data);
    if (!TryAddFusionColdLevels(before,amount,next,GetNativeColdPolicy(target),sourceForce)) return false;
    const bool virtualFreeze=before.frozenTicks==0&&int64_t(before.level)+amount>=before.threshold;
    target=Commit(target,*data,next,0,0,sourceForce,virtualFreeze);
    if(!target)return true;data=GetNativeZombieColdData(target);if(!data)return true;
    LawnNet::NetTrace("Fusion native cold add target=%u amount=%d level=%d threshold=%d slow=%d freeze=%d tick=%d retiring=%d hp=%d",
        target->mNetId,amount,data->level,data->threshold,target->mChilledCounter,target->mIceTrapCounter,target->mBoard->mMainCounter,
        target->mDead || target->IsDeadOrDying() || target->mBodyHealth <= 0 ? 1 : 0,target->mBodyHealth);
    return true;
}
bool AddNativeColdLevelAllocated41(const NativePoisonRecipient41&recipient,int amount,int sourceForce,bool allowControlled)
{
 auto*z=ResolveNativePoisonRecipient41(recipient);return z&&HasNativeSource41Controls(z)&&NativeSourceDamage41WorldSupported(recipient.board)&&
  AddNativeColdLevel(z,amount,sourceForce,allowControlled); // Existing core already accepts the same allocated retiring object.
}
namespace {
bool UnfreezeSourceCore41(Zombie*target)
{
    // FreezeEffect.OnRemove restores freezeSpeed and its timer only. In
    // particular this is not the natural-thaw accumulation reset.
    if(target->mIceTrapCounter>0)target->SetColdCounters(target->mChilledCounter,0);
    if(auto* data=GetNativeZombieColdData(target))data->frozenTicks=0;
    return true; // RemoveIceTrap already resumes genuine Jackbox audio.
}
}
bool UnfreezeNativeSource41(Zombie*target)
{return HostObject(target)&&!target->mDead&&HasNativeSource41Controls(target)&&UnfreezeSourceCore41(target);}
bool UnfreezeNativeSourceAllocated41(const NativePoisonRecipient41&recipient)
{
 auto*z=ResolveNativePoisonRecipient41(recipient);return z&&HostObject(z)&&HasNativeSource41Controls(z)&&
  NativeSourceDamage41WorldSupported(recipient.board)&&UnfreezeSourceCore41(z);
}
void NativeColdFreezeExpired(Zombie* target)
{
    if (!HostObject(target)) return;
    auto* data = GetNativeZombieColdData(target);
    FusionColdState next;
    if (!data || !TryEndFusionColdFreeze(ReadState(target,*data),next,GetNativeColdPolicy(target).simulation)) return;
    data->level = next.level;
    data->chilledTicks = target->mChilledCounter;
    data->frozenTicks = 0;
    LawnNet::NetTrace("Fusion native cold thaw target=%u threshold=%d slow=%d tick=%d",
        target->mNetId,data->threshold,target->mChilledCounter,target->mBoard->mMainCounter);
    LawnNet::NetBroadcastParticle(target->mApp,target->mPosX+75,target->mPosY+106,
        target->mRenderOrder+1,PARTICLE_ICE_TRAP_RELEASE);
}
bool HandleNativeColdPiercingCollision(Projectile* projectile)
{
    if (!Piercing(projectile)) return false;
    if (!HostObject(projectile) || projectile->mDead) return true;
    if (NativeTimedPeaProjectileExpired(projectile)) { projectile->Die(); return true; }
    const auto rect = projectile->GetProjectileRect();
    std::vector<ZombieID> targets;
    Zombie* target = nullptr;
    while (projectile->mBoard->IterateZombies(target))
        if (HostTarget(target) && NativeTimedPeaProjectileCanHit(projectile,target) && Overlaps(rect,target->GetZombieRect()))
            targets.push_back(projectile->mBoard->ZombieGetID(target));
    for (const auto id : targets)
    {
        if (projectile->mDead) break;
        if (auto* zombie = projectile->mBoard->ZombieTryToGet(id)) projectile->DoImpact(zombie);
    }
    return true;
}
bool ApplyNativeColdPiercingImpact(Projectile* projectile, Zombie* target)
{
    if (!Piercing(projectile)) return false;
    if (!HostObject(projectile) || projectile->mDead || !HostTarget(target) ||
        !NativeTimedPeaProjectileCanHit(projectile,target)) return true;
    auto* context = GetNativeContext(projectile->mBoard);
    const uint32_t projectileId = projectile->mBoard->mProjectiles.DataArrayGetID(projectile);
    const uint32_t zombieId = static_cast<uint32_t>(projectile->mBoard->ZombieGetID(target));
    if (!context || !RememberFusionRollingHit(context->rollingHits,projectileId,zombieId)) return true;
    int damage = GetNativeProjectileData(projectile)->damage;
    FusionColdDamageContext cold;
    if (!PrepareNativeColdHit(projectile,target,damage,cold)) { projectile->Die(); return true; }
    projectile->PlayImpactSound(target);
    target->TakeDamage(damage,projectile->GetDamageFlags(target),&cold);
    float x = 0.0f, y = 0.0f;
    if (GetNativeTimedPeaProjectileCenter(projectile,x,y))
    {
        projectile->mApp->AddTodParticle(x,y,projectile->mRenderOrder+1,PARTICLE_SNOWPEA_SPLAT);
        LawnNet::NetBroadcastParticle(projectile->mApp,x,y,projectile->mRenderOrder+1,PARTICLE_SNOWPEA_SPLAT);
    }
    if (cold.projectileKind==24) IceDoomBurst(projectile);
    const auto count = FusionProjectileHitCount(context->rollingHits,projectileId);
    LawnNet::NetTrace("Fusion native cold pierce id=%u target=%u generation=%u visited=%zu damage=%d",
        projectile->mNetId,target->mNetId,zombieId,count,damage);
    const auto limit=context->lobberPierceLimits.find(projectileId);
    const auto maximum=limit==context->lobberPierceLimits.end()?FindFusionColdProjectileProfile(cold.projectileKind)->maximumHits:limit->second;
    if (count >= static_cast<std::size_t>(maximum)) projectile->Die();
    return true;
}
bool ApplyNativeColdProjectileLand(Projectile* projectile)
{
    const auto* data=GetNativeProjectileData(projectile);
    if (!data || data->kind!=24 || !IsNativeColdProjectile(projectile)) return false;
    if (!HostObject(projectile) || projectile->mDead) return true;
    IceDoomBurst(projectile);
    projectile->PlayImpactSound(nullptr);
    projectile->Die();
    return true;
}
void RetireNativeColdProjectile(Projectile* projectile)
{
    if (!HostObject(projectile) || !IsNativeColdProjectile(projectile)) return;
    if (auto* context = GetNativeContext(projectile->mBoard))
        context->rollingHits.erase(projectile->mBoard->mProjectiles.DataArrayGetID(projectile));
}
}
