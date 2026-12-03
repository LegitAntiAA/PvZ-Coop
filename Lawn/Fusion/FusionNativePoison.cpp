#include "FusionNativePoison.h"
#include "FusionNativeRemaining6_41.h"
#include "FusionNativeGarg41.h"
#include "FusionNativeLastPlants269.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include "FusionNative.h"
#include "FusionNativeCold.h"
#include "FusionNativeZombies.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativePlacement.h"
#include "FusionNativeZombieVisual.h"
#include <bit>
#include "FusionNativeZombie313Dispatch.h"
#include "FusionNativeSummon269.h"
#include "FusionNativeTravelConsumers369.h"
#include "../Board.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"

namespace LawnFusion
{
bool UpdateNativePoison41(Zombie*);
namespace
{
bool HostPoison41(const Zombie*);
bool HostActor(const Zombie* z)
{
    bool source313=false;if(NativeZombie313StatusTarget(z,FusionExtendedEffect313::Poison,source313))return source313;
    return z&&z->mApp&&!z->mApp->NetIsClient()&&!z->mNetGhost&&z->mApp->mBoard==z->mBoard&&
        IsNativeFusionBoard(z->mBoard)&&NativeFusionBackgroundValid(static_cast<uint8_t>(z->mBoard->mBackground))&&
        IsNativeFusionGroundZombie(z);
}
FusionPoisonState Read(const NativeZombieActionData& data)
{return {data.poisonLevel,data.poisonTicks,data.poisonDamageTicks};}
void Commit(NativeZombieActionData& data,const FusionPoisonState& s)
{data.poisonLevel=s.level;data.poisonTicks=s.ticks;data.poisonDamageTicks=s.damageTicks;}
}
int GetNativePoisonLevel(const Zombie* z)
{const auto* data=GetNativeZombieActionData(z);return data?data->poisonLevel:0;}
bool AddNativePoisonLevel(Zombie* z)
{
    if(HasNativeSource41Controls(z))return AddNativePoisonLevel41(z);
    if(const auto* d=GetNativeZombieActionData(z);d&&d->poisonSource41)return AddNativePoisonLevel41(z);
    if(!HostActor(z)||z->mDead||NativeSummon269RejectStatus(z))return false;
    auto* data=GetOrCreateNativeZombieActionData(z);if(!data)return false;
    const auto before=Read(*data);FusionPoisonState after;
    if(!TryAddFusionPoisonLevel(before,after))return false;
    Commit(*data,after);
    if(before.level>=5)data->jalaedOnDeath=false;
    LawnNet::NetTrace("Fusion native Poison add zombie=%u level=%d remaining=%d pulse=%d tick=%d",z->mNetId,after.level,after.ticks,after.damageTicks,z->mBoard->mMainCounter);
    return true;
}
bool SetNativePoison(Zombie* z,int ticks)
{
    if(HasNativeSource41Controls(z))return SetNativePoison41(z,float(ticks)/100.f);
    if(const auto* d=GetNativeZombieActionData(z);d&&d->poisonSource41)return SetNativePoison41(z,float(ticks)/100.f);
    if(!HostActor(z)||z->mDead||NativeSummon269RejectStatus(z))return false;
    auto* data=GetOrCreateNativeZombieActionData(z);if(!data)return false;
    FusionPoisonState after;if(!TrySetFusionPoison(Read(*data),ticks,after))return false;
    Commit(*data,after);data->jalaedOnDeath=false;
    LawnNet::NetTrace("Fusion native Poison set zombie=%u level=%d remaining=%d pulse=%d tick=%d",z->mNetId,after.level,after.ticks,after.damageTicks,z->mBoard->mMainCounter);
    return true;
}
void WarmNativePoison(Zombie* z)
{
    if(const auto* d=GetNativeZombieActionData(z);d&&d->poisonSource41){WarmNativePoison41(z);return;}
    if(!HostActor(z))return;auto* data=GetNativeZombieActionData(z);if(!data)return;
    FusionPoisonState after;if(TryWarmFusionPoison(Read(*data),after))Commit(*data,after);
}
void UpdateNativePoison(Zombie* z)
{
    if(HostPoison41(z)&&!z->mBoard->mPaused&&z->mApp->mGameScene==SCENE_PLAYING)
        if(auto*a=GetNativeZombieActionData(z);a&&a->sourceEmberActive41){a->sourceEmberRemaining41=(std::max)(0.f,a->sourceEmberRemaining41-.01f);a->sourceEmberActive41=a->sourceEmberRemaining41>0;}

    UpdateNativeSourceGoldCurse41(z);
    if(HostPoison41(z)&&!z->mBoard->mPaused&&z->mApp->mGameScene==SCENE_PLAYING)if(auto*a=GetNativeZombieActionData(z);a&&a->sourceSeaMarkRemaining41>0)a->sourceSeaMarkRemaining41=(std::max)(0.f,a->sourceSeaMarkRemaining41-.01f);
    UpdateNativeSourceKelped41(z);
    if(UpdateNativePoison41(z))return;
    if(!HostActor(z)||z->mDead||z->IsDeadOrDying()||z->mBodyHealth<=0||z->mBoard->mPaused||
        z->mApp->mGameScene!=SCENE_PLAYING)return;
    auto* data=GetNativeZombieActionData(z);if(!data)return;
    const auto before=Read(*data);FusionPoisonState after;int damage=0;bool pulse=false;
    if(!TryStepFusionPoison(before,after,damage,pulse))return;
    // Commit before native damage: canonical death can erase metadata or recurse.
    Commit(*data,after);
    if(before.ticks>0&&!after.ticks)
        LawnNet::NetTrace("Fusion native Poison expired zombie=%u pulseRemaining=%d tick=%d",z->mNetId,after.damageTicks,z->mBoard->mMainCounter);
    if(pulse)
    {
        LawnNet::NetTrace("Fusion native Poison pulse zombie=%u level=%d damage=%d remaining=%d tick=%d",z->mNetId,after.level,damage,after.ticks,z->mBoard->mMainCounter);
        z->TakeDamage(damage,1U); // Source Shieldless4: bypass shield, preserve helmet/body.
    }
}

namespace {
bool HostPoison41(const Zombie* z)
{return z&&z->mApp&&z->mBoard&&z->mApp->mBoard==z->mBoard&&!z->mNetGhost&&!z->mApp->NetIsClient()&&!z->mDead&&GetNativeSourceZombieData(z)&&IsNativeFusionBoard(z->mBoard);}
bool ReadPoison41(const NativeZombieActionData& d,FusionPoison41State& out)
{if(d.poisonSource41){out={d.poisonLevel,d.poisonRemaining41,d.poisonPulseRemaining41};return FusionPoison41StateValid(out);}return TryPromoteFusionPoison41(Read(d),out);}
void CommitPoison41(NativeZombieActionData& d,const FusionPoison41State& s)
{
    d.poisonSource41=true;d.poisonLevel=s.level;d.poisonRemaining41=s.remaining;d.poisonPulseRemaining41=s.pulse;
    TryGetFusionPoison41Mirrors(s,d.poisonTicks,d.poisonDamageTicks); // Validated before every commit.
}
}
namespace {
bool SetNativeSourceKelpedCore41(Zombie* z,float seconds,bool land,bool allocated)
{
    if(!z||(!allocated&&!HostPoison41(z))||!NativeSourceDamage41WorldSupported(z->mBoard)||!std::isfinite(seconds)||seconds<=0)return false;
    auto*d=GetNativeSourceZombieData(z);if(!d||!FusionUsesSource41Zombie(d->kind))return false;
    // Actual TypeMgr.IsBossZombie category0; Gargantuar category15 alone is not immunity.
    if(SourceSniper41Boss(d->kind))return true;
    const float duration=d->sourceKelpRemaining41+seconds;if(!std::isfinite(duration))return false;
    const int maximum=int(uint32_t(z->mBodyMaxHealth)+uint32_t(z->mHelmMaxHealth))/(land?3:1);
    if(maximum<0)return false;const int percent=int(float(maximum)*.01f),before=d->sourceKelpTimes41;
    if(!z->mDead&&((before>5&&!CanApplyNativeSourceTypedDamage41(z,1,percent,-1,false))||
       (before>29&&!CanApplyNativeSourceTypedDamage41(z,1,maximum,-1,false))))return false;
    auto*app=z->mApp;auto*b=z->mBoard;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
    const uint32_t uid=b->mZombies.DataArrayGetID(z),token=d->instanceToken;const uint16_t id=z->mNetId;
    const auto same=[&](){const auto*c=app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial?GetNativeContext(b):nullptr;return serial&&c&&c->epoch==epoch;};
    const auto owner=[&]()->Zombie*{if(!same())return nullptr;auto*q=b->mZombies.DataArrayTryToGet(uid);const auto*s=GetNativeSourceZombieData(q);return q&&(allocated||!q->mDead)&&q->mNetId==id&&s&&s->instanceToken==token?q:nullptr;};
    // KelpEffect's constructor carries old remaining time into the replacement.
    // Its OnStart writes kelpSpeed=.5; one source effect owns this finite lease.
    d->sourceKelpRemaining41=duration;
    if(before>5&&!z->mDead){(void)ApplyNativeSourceTypedDamage41(z,1,percent,-1,false);if(!(z=owner()))return true;}
    if(before>29&&!z->mDead){(void)ApplyNativeSourceTypedDamage41(z,1,maximum,-1,false);if(!(z=owner()))return true;}
    d=GetNativeSourceZombieData(z);d->sourceKelpTimes41=std::bit_cast<int32_t>(std::bit_cast<uint32_t>(d->sourceKelpTimes41)+1u);
    if(d->kind==237)d->sourceKelpTimes41=(std::min)(15,d->sourceKelpTimes41); // Actual CherrySubmarine override after Base.
    if(!land&&d->health<1){float x=0,y=0;if(GetNativeSourceZombie269NodePoint(z,"",x,y)){
        NativePlantData fresh;fresh.kind=1357;fresh.owner=LawnNet::NET_SHARED_OWNER;
        (void)TrySpawnNativeFusionPlant(b,b->PixelToGridX(int(x),int(y)),z->mRow,fresh);}}
    return true;
}
}
bool SetNativeSourceKelped41(Zombie*z,float seconds,bool land)
{return SetNativeSourceKelpedCore41(z,seconds,land,false);}
bool SetNativeSourceKelpedAllocated41(const NativePoisonRecipient41&key,float seconds,bool land)
{
 auto*z=ResolveNativePoisonRecipient41(key);if(!z)return true;
 if(!key.app||key.app->NetIsClient()||z->mNetGhost||!NativeSourceDamage41WorldSupported(key.board))return false;
 return SetNativeSourceKelpedCore41(z,seconds,land,true);
}
float GetNativeSourceKelpedSpeed41(const Zombie* z)
{const auto*d=GetNativeSourceZombieData(z);return d&&FusionUsesSource41Zombie(d->kind)&&d->sourceKelpRemaining41>0?.5f:1.f;}
void UpdateNativeSourceKelped41(Zombie* z)
{
    if(!HostPoison41(z)||z->mBoard->mPaused||z->mApp->mGameScene!=SCENE_PLAYING)return;
    auto*d=GetNativeSourceZombieData(z);if(d&&d->sourceKelpRemaining41>0)d->sourceKelpRemaining41=(std::max)(0.f,d->sourceKelpRemaining41-.01f);
}

bool NativePoison41WorldSupported(const Board* board)
{
    const auto* context=GetNativeContext(board);
    return board&&board->mApp&&board->mApp->mBoard==board&&IsNativeFusionBoard(board)&&
        context&&(context->validation||context->adventure.enabled)&&!HasNativeTravelUltimate369(board,13);
}
bool QueryNativePoison41Inputs(const Zombie* z,FusionPoison41Inputs& out)
{
    if(!z||!NativePoison41WorldSupported(z->mBoard))return false;
    const auto* source=GetNativeSourceZombieData(z);const auto* c=GetNativeContext(z->mBoard);
    if(!source||!c)return false;
    FusionPoison41Environment env;env.sourceLevelType=0;env.travelDebuffsKnown=true;
    env.ultimate13Active=HasNativeTravelUltimate369(z->mBoard,13);
    if(const auto* a=GetNativeZombieActionData(z))
    {env.ultiEmbered=a->sourceUltiEmbered41;env.embered=a->sourceEmberActive41;}
    if(!TryResolveFusionPoison41Inputs(source->kind,env,out))return false;
    out.addAllowed=out.addAllowed&&NativeGarg41ControlAllowed(z,FusionControlOperation41::AddPoisonLevel);
    out.setAllowed=out.setAllowed&&NativeGarg41ControlAllowed(z,FusionControlOperation41::SetPoison);return true;
}
bool AddNativePoisonLevel41(Zombie* z)
{
    if(!HostPoison41(z))return false;FusionPoison41Inputs v;if(!QueryNativePoison41Inputs(z,v))return false;
    if(!v.addAllowed)return true;auto* d=GetOrCreateNativeZombieActionData(z);if(!d)return false;
    FusionPoison41State before,after;bool effect=false;if(!ReadPoison41(*d,before)||!TryAddFusionPoison41(before,v,after,effect))return false;
    CommitPoison41(*d,after);if(FusionPoison41RunsOnStart(before,effect))d->jalaedOnDeath=false;
    LawnNet::NetTrace("Fusion Poison41 add id=%u level=%d remaining=%.9g pulse=%.9g effect=%d",z->mNetId,after.level,after.remaining,after.pulse,effect?1:0);return true;
}
bool SetNativePoison41(Zombie* z,float seconds)
{
    if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==261&&FusionUsesSource41Zombie(261))return NativeRemaining6Effect41(z,2);
    if(!HostPoison41(z))return false;FusionPoison41Inputs v;if(!QueryNativePoison41Inputs(z,v))return false;
    if(!v.setAllowed)return true;auto* d=GetOrCreateNativeZombieActionData(z);if(!d)return false;
    FusionPoison41State before,after;bool effect=false;if(!ReadPoison41(*d,before)||!TrySetFusionPoison41(before,seconds,v,after,effect))return false;
    CommitPoison41(*d,after);if(FusionPoison41RunsOnStart(before,effect))d->jalaedOnDeath=false;return true;
}
bool CanDamageNativeSourcePoison41(Zombie* z,float multiplier)
{
    if(!HostPoison41(z))return false;
    FusionPoison41Inputs input;int raw=0;
    return QueryNativePoison41Inputs(z,input)&&TryGetFusionPoison41Damage(GetNativePoisonLevel(z),multiplier,input.damageBoost52,raw)&&
        CanApplyNativeSourceTypedDamage41(z,4,raw,-1,false);
}
static bool DamageNativeSourcePoisonCore41(Zombie* z,float multiplier)
{
    FusionPoison41Inputs input;int raw=0;
    return QueryNativePoison41Inputs(z,input)&&TryGetFusionPoison41Damage(GetNativePoisonLevel(z),multiplier,input.damageBoost52,raw)&&
        ApplyNativeSourceTypedDamage41(z,4,raw,-1,false);
}
bool DamageNativeSourcePoison41(Zombie* z,float multiplier)
{return CanDamageNativeSourcePoison41(z,multiplier)&&DamageNativeSourcePoisonCore41(z,multiplier);}
bool DamageNativeSourcePoisonAllocated41(const NativePoisonRecipient41&key,float multiplier)
{auto*z=ResolveNativePoisonRecipient41(key);return z&&NativePoison41WorldSupported(key.board)&&DamageNativeSourcePoisonCore41(z,multiplier);}
bool CanSetNativePoison41(Zombie* z,float seconds)
{
    if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==261&&FusionUsesSource41Zombie(261))return CanNativeRemaining6Effect41(z,2);
    if(!HostPoison41(z))return false;
    FusionPoison41Inputs input;if(!QueryNativePoison41Inputs(z,input))return false;if(!input.setAllowed)return true;
    NativeZombieActionData fresh;const auto* d=GetNativeZombieActionData(z);
    FusionPoison41State before,after;bool effect=false;
    return ReadPoison41(d?*d:fresh,before)&&TrySetFusionPoison41(before,seconds,input,after,effect);
}
bool CaptureNativePoisonRecipient41(Zombie* z,NativePoisonRecipient41& out)
{
    if(!HostPoison41(z)||!NativePoison41WorldSupported(z->mBoard))return false;
    auto* c=GetNativeContext(z->mBoard);const auto* d=GetNativeSourceZombieData(z);
    const auto uid=z->mBoard->mZombies.DataArrayGetID(z);const auto serial=GetNativeContextLifetimeSerial41(z->mBoard);
    if(!c||!c->epoch||c->epoch!=z->mApp->mNativeFusionEpoch||!serial||!uid||!d||d->instanceToken!=uid||
       z->mBoard->mZombies.DataArrayTryToGet(uid)!=z)return false;
    out={z->mApp,z->mBoard,serial,c->epoch,uid,d->instanceToken,z->mNetId,d->kind};return true;
}
Zombie* ResolveNativePoisonRecipient41(const NativePoisonRecipient41& key)
{
    if(!key.app||key.app->mBoard!=key.board||key.app->NetIsClient()||!key.localUID||
       GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial)return nullptr;
    auto* c=GetNativeContext(key.board);
    if(!c||c->adventureTeardown||c->epoch!=key.epoch||c->epoch!=key.app->mNativeFusionEpoch||!NativePoison41WorldSupported(key.board))return nullptr;
    auto* z=key.board->mZombies.DataArrayTryToGet(key.localUID);const auto* d=GetNativeSourceZombieData(z);
    if(!z||z->mApp!=key.app||z->mBoard!=key.board||z->mNetGhost||z->mNetId!=key.netId||
       !d||d->kind!=key.kind||d->instanceToken!=key.instanceToken)return nullptr;
    return z;
}
namespace {
bool RemovePoisonEffect41(NativeZombieActionData& data)
{
 FusionPoison41State before,after;bool removed=false;
 if(!ReadPoison41(data,before)||!TryWarmFusionPoison41(before,after,removed))return false;
 if(removed)CommitPoison41(data,after);return true;
}
}
bool RemoveNativePoisonAllocated41(const NativePoisonRecipient41& key)
{
 auto*z=ResolveNativePoisonRecipient41(key);if(!z)return false;
 auto*c=GetNativeContext(key.board);const auto it=c->zombieActions.find(key.localUID);
 return it==c->zombieActions.end()||RemovePoisonEffect41(it->second);
}
bool SetNativePoisonAllocated41(const NativePoisonRecipient41& key,float seconds)
{
    auto*z=ResolveNativePoisonRecipient41(key);if(!z)return false;
    if(key.kind==261&&FusionUsesSource41Zombie(261))return NativeRemaining6Effect41(z,2);
    auto*c=GetNativeContext(key.board);
    FusionPoison41Inputs input;if(!QueryNativePoison41Inputs(z,input))return false;if(!input.setAllowed)return true;
    // The existing source data/actions remain allocated until Board's sweep.
    // This tail changes only poison state; it cannot reanimate or retarget z.
    auto it=c->zombieActions.find(key.localUID);NativeZombieActionData fresh;fresh.scale=z->mScaleZombie;
    FusionPoison41State before,after;bool effect=false;
    if(!ReadPoison41(it==c->zombieActions.end()?fresh:it->second,before)||
       !TrySetFusionPoison41(before,seconds,input,after,effect))return false;
    if(it==c->zombieActions.end())it=c->zombieActions.emplace(key.localUID,fresh).first;
    CommitPoison41(it->second,after);if(FusionPoison41RunsOnStart(before,effect))it->second.jalaedOnDeath=false;return true;
}
bool AddNativePoisonLevelAllocated41(const NativePoisonRecipient41& key)
{
    auto*z=ResolveNativePoisonRecipient41(key);if(!z)return false;
    FusionPoison41Inputs input;if(!QueryNativePoison41Inputs(z,input))return false;if(!input.addAllowed)return true;
    auto*c=GetNativeContext(key.board);auto it=c->zombieActions.find(key.localUID);
    NativeZombieActionData fresh;fresh.scale=z->mScaleZombie;
    FusionPoison41State before,after;bool effect=false;
    if(!ReadPoison41(it==c->zombieActions.end()?fresh:it->second,before)||
       !TryAddFusionPoison41(before,input,after,effect))return false;
    if(it==c->zombieActions.end())it=c->zombieActions.emplace(key.localUID,fresh).first;
    CommitPoison41(it->second,after);if(FusionPoison41RunsOnStart(before,effect))it->second.jalaedOnDeath=false;return true;
}
bool AddNativeSourcePoisonLevelsDirectAllocated41(const NativePoisonRecipient41&key,int delta)
{
 auto*z=ResolveNativePoisonRecipient41(key);if(!z||!FusionUsesSource41Zombie(key.kind)||delta<0)return false;
 auto*c=GetNativeContext(key.board);auto it=c->zombieActions.find(key.localUID);NativeZombieActionData fresh;fresh.scale=z->mScaleZombie;
 FusionPoison41State state;if(!ReadPoison41(it==c->zombieActions.end()?fresh:it->second,state))return false;
 const int64_t value=int64_t(state.level)+delta;if(value>(std::numeric_limits<int>::max)())return false;
 state.level=int(value);if(!FusionPoison41StateValid(state))return false;
 if(it==c->zombieActions.end())it=c->zombieActions.emplace(key.localUID,fresh).first;CommitPoison41(it->second,state);return true;
}
bool SetNativePoisonMinimum41(Zombie* z,int minimum)
{
    if(!HostPoison41(z)||minimum<0||minimum>5)return false;
    FusionPoison41Inputs input;if(!QueryNativePoison41Inputs(z,input))return false;
    auto*d=GetOrCreateNativeZombieActionData(z);FusionPoison41State state;
    if(!d||!ReadPoison41(*d,state))return false;
    state.level=(std::max)(state.level,minimum);if(!FusionPoison41StateValid(state))return false;
    CommitPoison41(*d,state);return SetNativePoison41(z);
}
void WarmNativePoison41(Zombie* z)
{
    if(!HostPoison41(z))return;auto* d=GetNativeZombieActionData(z);if(!d)return;
    (void)RemovePoisonEffect41(*d); // Untimed0..5 stacks are not Poison-effect membership.
}
bool UpdateNativePoison41(Zombie* z)
{
    auto* d=GetNativeZombieActionData(z);if(!d||!d->poisonSource41)return false;
    if(!HostPoison41(z)||z->mBoard->mPaused||z->mApp->mGameScene!=SCENE_PLAYING)return true;
    FusionPoison41Inputs v;FusionPoison41State before,after;int damage=0;bool pulse=false;
    if(!QueryNativePoison41Inputs(z,v)||!ReadPoison41(*d,before)||!TryStepFusionPoison41(before,.01f,v,after,damage,pulse))return true;
    CommitPoison41(*d,after); // Callback can retire the owner; never keep d afterwards.
    if(pulse){LawnNet::NetTrace("Fusion Poison41 pulse id=%u damage=%d remaining=%.9g",z->mNetId,damage,after.remaining);z->TakeDamage(damage,1U);}
    return true;
}

}

namespace LawnFusion {
bool AddNativeSourceSeaTimerAllocated41(const NativePoisonRecipient41&key,float seconds)
{
 if(!std::isfinite(seconds)||seconds<0)return false;auto*z=ResolveNativePoisonRecipient41(key);if(!z)return true;
 if(!FusionUsesSource41Zombie(key.kind)||!NativeSourceDamage41WorldSupported(key.board))return false;
 auto*a=GetNativeZombieActionData(z);if(!a)a=GetOrCreateNativeZombieActionData(z);
 if(!a)return z->mDead; // Native destruction has already retired this receiver's storage.
 const float next=a->sourceSeaMarkRemaining41+seconds;if(!std::isfinite(next))return false;
 a->sourceSeaMarkRemaining41=next;return true; // Actual Zombie.AddTimer0 +=, never assignment/max3.
}
}

namespace LawnFusion {
bool WarmNativeSourceZombieAllocated41(const NativePoisonRecipient41&key)
{
 auto*z=ResolveNativePoisonRecipient41(key);if(!z||!FusionUsesSource41Zombie(key.kind)||!NativeSourceDamage41WorldSupported(key.board))return false;
 // RemoveBuff2 is the real Unfreezing removal, preserving accumulated levels
 // and threshold. RemoveBuff10 has no ordinary-world timed-effect writer.
 if(auto*cold=GetNativeZombieColdData(z))cold->frozenTicks=cold->chilledTicks=0;
 z->SetColdCounters(0,0);
 if(!ResolveNativePoisonRecipient41(key))return true;
 return RemoveNativePoisonAllocated41(key); // Only timed PoisonEffect; no stack reset.
}
}
