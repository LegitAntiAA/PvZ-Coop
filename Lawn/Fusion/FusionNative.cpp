#include "FusionPerf377.h"
#include <cstdlib>
#include "FusionNativeTravelBuff369.h"
#include "FusionNativeProjectileBuff369.h"
#include "FusionNative.h"
#include "FusionSourceZombieBaseStatus41.h"
#include "FusionNativeExtendedZombie313Bridge.h"
#include "FusionNativeWaterZombie313Bridge.h"
#include "FusionNativeHeavyZombie313BBridge.h"
#include "FusionNativeDayZombie273.h"
#include "FusionNativeConveyor308.h"
#include "FusionNativeCharred311.h"
#include "FusionNativeObstacle313.h"
#include "FusionNativeCapturedSourcePlant314.h"
#include "FusionNativeZombie313Dispatch.h"
#include "FusionNativeJackbox309Bridge.h"
#include "../Net/NetJackbox309Audio.h"
#include "NativeSpecialZombie269.h"
#include "FusionDefenderRules.h"
#include "FusionPlantTags41.h"
#include "FusionPlantDamage41Initial.h"
#include "FusionNativePlantDamage.h"
#include "FusionSourceField41.h"
#include "FusionBatchActionRules.h"
#include "FusionMoneyRules.h"
#include "FusionNativeProjectileMetadata.h"
#include <cmath>
#include "FusionNativeVisual.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeEffects269.h"
#include "FusionNativeSummon269.h"
#include "FusionNativeGarlic.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeGloveUI.h"
#include "FusionCherryShooterRules.h"
#include "FusionStraightProjectileRules.h"
#include "FusionSplitShooterRules.h"
#include "FusionColdRules.h"
#include "FusionFireRules.h"
#include "FusionProducerRules.h"
#include "FusionPoisonRules.h"
#include "FusionLobberRules.h"
#include "FusionButterRules.h"
#include "FusionChomper268Rules.h"
#include "../Board.h"
#include "../SeedPacket.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../Widget/GameButton.h"
#include "../../LawnApp.h"
#include <atomic>

namespace LawnFusion
{
namespace
{
std::atomic<uint64_t> nativeContextLifetimeSequence41{1};
template <typename T> uint32_t LiveId(DataArray<T>& array, const T* entity)
{
    if (!array.mBlock || !entity) return 0;
    const uintptr_t begin = reinterpret_cast<uintptr_t>(array.mBlock);
    const uintptr_t pointer = reinterpret_cast<uintptr_t>(entity);
    const size_t stride = sizeof(typename DataArray<T>::DataArrayItem);
    if (pointer < begin || pointer - begin >= static_cast<size_t>(array.mMaxUsedCount) * stride ||
        (pointer - begin) % stride != 0) return 0;
    const auto& item = array.mBlock[(pointer - begin) / stride];
    return array.DataArrayTryToGet(item.mID) == entity ? item.mID : 0;
}
}

NativeContext::NativeContext() : lifetimeSerial(nativeContextLifetimeSequence41.fetch_add(1,std::memory_order_relaxed))
{
    for (auto& terrain : lastColumnTerrain) terrain = GRIDSQUARE_GRASS;
}
NativeContext::~NativeContext()
{if(capturedPlants314)capturedPlants314->Clear();}

uint64_t GetNativeContextLifetimeSerial41(const Board* board)
{
    const auto* context=GetNativeContext(board);
    return context?context->lifetimeSerial:0;
}

bool GetNativeSourceAbsoluteTime41(const Board* board,float& sourceTime)
{
 const auto*c=GetNativeContext(board);if(!c||!board||!NativeSourceDamage41WorldSupported(board)||board->mMainCounter<0||uint32_t(board->mMainCounter)<c->sourceTimeStartNativeTick41||!std::isfinite(c->sourceTimeAnchor41)||c->sourceTimeAnchor41<0)return false;
 sourceTime=c->sourceTimeAnchor41+float(uint32_t(board->mMainCounter)-c->sourceTimeStartNativeTick41)*.01f;
 return std::isfinite(sourceTime)&&sourceTime>=0;
}
NativeCapturedPlants314* GetNativeCapturedPlants314(Board* board)
{
    auto* context=GetNativeContext(board);if(!context)return nullptr;
    if(!context->capturedPlants314)context->capturedPlants314=std::make_unique<NativeCapturedPlants314>(board);
    return context->capturedPlants314.get();
}

NativeSourceEffects269* GetNativeSourceEffects269(Board* board,bool create)
{
    auto* context=GetNativeContext(board);
    if(!context)return nullptr;
    if(!context->sourceEffects269&&create)
        context->sourceEffects269=std::make_unique<NativeSourceEffects269>(board->mApp);
    return context->sourceEffects269.get();
}

bool IsNativeFusionBoard(const Board* board)
{
    return board && board->mApp && board->mFusionNative &&
        board->mApp->GetContentMode() == ContentMode::Fusion && !board->mApp->mFusionRuntime;
}

void ApplyNativeSourceRealDamage(Zombie* zombie, int damage)
{
    if (!zombie || !IsNativeFusionBoard(zombie->mBoard) || !zombie->mApp ||
        zombie->mApp->NetIsClient() || zombie->mNetGhost || damage<=0 || zombie->IsDeadOrDying()) return;
    // Source DmgType6 ignores each armor callback's remainder. All three
    // native components receive the original amount, in source order.
    if (zombie->mShieldType!=SHIELDTYPE_NONE) zombie->TakeShieldDamage(damage,0);
    if (zombie->mHelmType!=HELMTYPE_NONE) zombie->TakeHelmDamage(damage,0);
    zombie->TakeBodyDamage(damage,0);
}
bool CanApplyNativeFusionGameplay(Board* board)
{
    return board&&board->mApp&&board->mApp->mBoard==board&&IsNativeFusionBoard(board)&&
        board->mApp->mGameScene==SCENE_PLAYING&&!board->mPaused&&board->mBoardFadeOutCounter<0&&
        !board->mApp->GetDialog(DIALOG_ALMANAC)&&!board->HasLevelAwardDropped();
}

NativeContext* GetNativeContext(Board* board)
{
    return IsNativeFusionBoard(board) ? board->mFusionNative.get() : nullptr;
}

const NativeContext* GetNativeContext(const Board* board)
{
    return IsNativeFusionBoard(board) ? board->mFusionNative.get() : nullptr;
}

bool NativeZombieMayHaveOpposite377(const Zombie* zombie)
{
    if(!zombie||zombie->mMindControlled)return true;
    auto* board=zombie->mBoard;auto* context=GetNativeContext(board);
    if(!context)return true; // Exact Classic fallthrough.
    static const bool parity=[]{const char* v=std::getenv("PVZ_COOP_SMOKE_FUSION_FRIENDLY_PARITY377");return v&&v[0]=='1'&&!v[1];}();
    const bool diagnostic=parity||Perf377::Enabled();auto& stats=context->friendlyProbe377;
    if(diagnostic)++stats.queries;
    const auto scan=[&]
    {
        Zombie* actor=nullptr;
        // Dead/offboard actors remain allocated: they only cause extra scans.
        while(board->mZombies.IterateNext(actor))
        {if(diagnostic)++stats.visited;if(actor->mMindControlled)return true;}
        return false;
    };
    auto& hint=context->friendlyHint377;
    if(hint.NeedsScan(board->mMainCounter,board->mZombies.mBlock))
    {if(diagnostic)++stats.scans;hint.Scanned(board->mMainCounter,board->mZombies.mBlock,scan());}
    bool may=hint.MayHaveFriendly();
    if(!may&&parity)
    {
        ++stats.parityChecks;
        if(scan())
        {
            ++stats.mismatches;hint.FriendlyAssigned();may=true;
            LawnNet::NetTrace("FUSION_FRIENDLY_HINT377_MISMATCH epoch=%u tick=%d rawFriendly=1",context->epoch,board->mMainCounter);
            if(board->mApp->CoopSmokeActive())board->mApp->CoopSmokeFail("native friendly hint negative proof mismatch");
        }
    }
    if(diagnostic)
    {
        if(!may)++stats.skips;
        // Time reads/logs are amortized; never emit per actor or per update.
        if((stats.queries&1023)==0)
        {
            const auto now=GetTickCount64();
            if(!stats.at)stats.at=now;
            else if(now-stats.at>=1000)
            {
                LawnNet::NetTrace("FUSION_FRIENDLY_HINT377 epoch=%u tick=%d queries=%llu scans=%llu visited=%llu skips=%llu parityChecks=%llu mismatches=%llu hostileOnly=1 allocatedIncludesDead=1 parity=%d",
                    context->epoch,board->mMainCounter,stats.queries,stats.scans,stats.visited,stats.skips,stats.parityChecks,stats.mismatches,parity?1:0);
                stats={};stats.at=now;
            }
        }
    }
    return may;
}
void NativeZombieFriendlyAssigned377(Zombie* zombie) noexcept
{
    if(zombie&&zombie->mMindControlled)
        if(auto* context=GetNativeContext(zombie->mBoard))context->friendlyHint377.FriendlyAssigned();
}
void InvalidateNativeZombieFriendlyHint377(Board* board) noexcept
{if(auto* context=GetNativeContext(board))context->friendlyHint377.Invalidate();}

NativePlantData* GetNativePlantData(Plant* plant)
{
    auto* context = GetNativeContext(plant ? plant->mBoard : nullptr);
    if (!context) return nullptr;
    const uint32_t id = LiveId(plant->mBoard->mPlants, plant);
    const auto found = context->plants.find(id);
    return id && found != context->plants.end() ? &found->second : nullptr;
}

const NativePlantData* GetNativePlantData(const Plant* plant)
{
    return GetNativePlantData(const_cast<Plant*>(plant));
}

NativeProjectileData* GetNativeProjectileData(Projectile* projectile)
{
    auto* context = GetNativeContext(projectile ? projectile->mBoard : nullptr);
    if (!context) return nullptr;
    const uint32_t id = LiveId(projectile->mBoard->mProjectiles, projectile);
    const auto found = context->projectiles.find(id);
    return id && found != context->projectiles.end() ? &found->second : nullptr;
}

const NativeProjectileData* GetNativeProjectileData(const Projectile* projectile)
{
    return GetNativeProjectileData(const_cast<Projectile*>(projectile));
}

const NativePacketData* GetNativePacketData(const SeedPacket* packet)
{
    const auto* context = GetNativeContext(packet ? packet->mBoard : nullptr);
    if (!context || !packet->mNetId) return nullptr;
    const auto found = context->packets.find(packet->mNetId);
    return found != context->packets.end() ? &found->second : nullptr;
}

NativeSourceZombieData* GetNativeSourceZombieData(Zombie* zombie)
{
    auto* context = GetNativeContext(zombie ? zombie->mBoard : nullptr);
    if (!context) return nullptr;
    const uint32_t id = LiveId(zombie->mBoard->mZombies, zombie);
    const auto found = context->sourceZombies.find(id);
    return id && found != context->sourceZombies.end() ? &found->second : nullptr;
}

const NativeSourceZombieData* GetNativeSourceZombieData(const Zombie* zombie)
{
    return GetNativeSourceZombieData(const_cast<Zombie*>(zombie));
}

bool AttachNativeSourceZombieData(Board* board, Zombie* zombie, const NativeSourceZombieData& data)
{
    auto* context = GetNativeContext(board);
    if (!context || !zombie || zombie->mBoard != board ||
        !NativeSourceZombieDataValid(data,zombie->mBodyMaxHealth) ||
        zombie->mZombieType != GetNativeSourceZombieCarrier(data.kind)) return false;
    const uint32_t id = LiveId(board->mZombies,zombie);
    if (!id) return false;
    const bool sourceFresh=!board->mApp->NetIsClient()&&!zombie->mNetGhost&&!context->sourceZombieBirthOrdinals.contains(id);
    if(sourceFresh)
    {
        if(context->sourceZombieBirthSequence==UINT64_MAX)return false;
        context->sourceZombieBirthOrdinals.emplace(id,++context->sourceZombieBirthSequence);
    }
    context->sourceZombies[id] = data;
    if(sourceFresh&&FusionUsesSource41Zombie(data.kind)&&data.kind==60)context->sourceZombies[id].sourceBaseStatus41=10;
    return true;
}

int GetNativeFusionZombieKind(const Zombie* zombie)
{
    if (!zombie) return -1;
    const auto* data = GetNativeSourceZombieData(zombie);
    if (data) return FindFusionZombieProfile(data->kind) && zombie->mZombieType == GetNativeSourceZombieCarrier(data->kind) ? data->kind : -1;
    // Known source equivalents are used by type-specific Fusion effects.
    // Physical target eligibility below uses native rules for every Classic type.
    switch(zombie->mZombieType)
    {
    case ZOMBIE_NORMAL:case ZOMBIE_FLAG:return 0;
    case ZOMBIE_TRAFFIC_CONE:return 2;
    case ZOMBIE_PAIL:return 4;
    case ZOMBIE_DOOR:return 8;
    default:return -1;
    }
}

bool IsNativeFusionGroundZombie(const Zombie* zombie)
{
    if (!zombie) return false;
    if (GetNativeSourceZombieData(zombie)) return GetNativeFusionZombieKind(zombie) >= 0;
    if (!zombie->mBoard || !zombie->mApp) return false;
    unsigned flags = 1U << DAMAGES_GROUND;
    if (zombie->mMindControlled) flags |= 1U << DAMAGES_ONLY_MINDCONTROLLED;
    return const_cast<Zombie*>(zombie)->EffectedByDamage(flags);
}

#include "FusionSourceZombieBaseStatus41.inc"
int GetNativeFusionZombieStatus(const Zombie* zombie)
{
    if (!zombie) return -1;
    if(const auto*d=GetNativeSourceZombieData(zombie);d&&FusionUsesSource41Zombie(d->kind)&&SourceBaseStatus41Owner(d->kind))
        return zombie->mDead||const_cast<Zombie*>(zombie)->IsDeadOrDying()?1:d->sourceBaseStatus41;
    NativeZombie313Semantics semantic;
    if(GetNativeZombie313Semantics(zombie,semantic))return semantic.status;
    if (!GetNativeSourceZombieData(zombie))
    {
        auto* native = const_cast<Zombie*>(zombie);
        if (native->IsDeadOrDying()) return 1;
        if (IsNativeFusionGroundZombie(zombie)) return 0;
        if (!zombie->mBoard || !zombie->mApp) return -1;
        const unsigned allegiance = zombie->mMindControlled ? 1U << DAMAGES_ONLY_MINDCONTROLLED : 0U;
        if (native->IsFlying() && native->EffectedByDamage(allegiance | (1U << DAMAGES_FLYING))) return 10;
        if (zombie->mZombiePhase == PHASE_DIGGER_TUNNELING &&
            native->EffectedByDamage(allegiance | (1U << DAMAGES_UNDERGROUND))) return 12;
        if (native->EffectedByDamage(allegiance | (1U << DAMAGES_SUBMERGED))) return 16;
        return 7; // Native invulnerable, entering, jumping, or otherwise unavailable.
    }
    int dayStatus=0;
    if(const auto* jackbox=GetNativeJackbox309(zombie))return FusionJackbox300SourceStatus(*jackbox);
    if(GetNativeDayZombie273Status(zombie,dayStatus))return dayStatus;
    if (!IsNativeFusionGroundZombie(zombie)) return -1;
    int specialStatus=0;
    if(GetNativeSpecialZombie269Status(zombie,specialStatus))return specialStatus;
    // Source theStatus is independent of its sparse theZombieType identity.
    // The admitted ordinary ground families have status0; death changes it to1.
    return const_cast<Zombie*>(zombie)->IsDeadOrDying() ? 1 : 0;
}

float GetNativeFusionZombieHealth(const Zombie* zombie)
{
    const auto* data = GetNativeSourceZombieData(zombie);
    return data ? data->health : zombie ? static_cast<float>(zombie->mBodyHealth) : 0.0f;
}

NativeZombieColdData* GetNativeZombieColdData(Zombie* zombie)
{
    auto* context = GetNativeContext(zombie ? zombie->mBoard : nullptr);
    if (!context) return nullptr;
    const uint32_t id = LiveId(zombie->mBoard->mZombies, zombie);
    const auto found = context->coldZombies.find(id);
    return id && found != context->coldZombies.end() ? &found->second : nullptr;
}

const NativeZombieColdData* GetNativeZombieColdData(const Zombie* zombie)
{
    return GetNativeZombieColdData(const_cast<Zombie*>(zombie));
}

NativeZombieColdData* GetOrCreateNativeZombieColdData(Zombie* zombie, bool includeRetiring)
{
    auto* context = GetNativeContext(zombie ? zombie->mBoard : nullptr);
    if (!context || (zombie->mDead && !includeRetiring) || zombie->mNetGhost || !zombie->mApp || zombie->mApp->NetIsClient()) return nullptr;
    const uint32_t id = LiveId(zombie->mBoard->mZombies, zombie);
    return id ? &context->coldZombies.try_emplace(id).first->second : nullptr;
}

NativeZombieButterData* GetNativeZombieButterData(Zombie* zombie)
{
    auto* context = GetNativeContext(zombie ? zombie->mBoard : nullptr);
    if (!context) return nullptr;
    const uint32_t id = LiveId(zombie->mBoard->mZombies,zombie);
    const auto found = context->butterZombies.find(id);
    return id && found != context->butterZombies.end() ? &found->second : nullptr;
}
const NativeZombieButterData* GetNativeZombieButterData(const Zombie* zombie)
{ return GetNativeZombieButterData(const_cast<Zombie*>(zombie)); }
NativeZombieButterData* GetOrCreateNativeZombieButterData(Zombie* zombie)
{
    auto* context = GetNativeContext(zombie ? zombie->mBoard : nullptr);
    if (!context || zombie->mDead || zombie->mNetGhost || !zombie->mApp ||
        zombie->mApp->NetIsClient() || zombie->mApp->mBoard != zombie->mBoard) return nullptr;
    const uint32_t id = LiveId(zombie->mBoard->mZombies,zombie);
    return id ? &context->butterZombies.try_emplace(id).first->second : nullptr;
}
bool AttachNativeZombieButterData(Board* board, Zombie* zombie, const NativeZombieButterData& data)
{
    auto* context = GetNativeContext(board);
    if (!context || !zombie || zombie->mBoard != board || zombie->mDead ||
        !FusionButterStateValid(data.ticks,data.visible)) return false;
    const uint32_t id = LiveId(board->mZombies,zombie);
    if (!id) return false;
    context->butterZombies[id] = data;
    return true;
}

bool AttachNativeZombieColdData(Board* board, Zombie* zombie, const NativeZombieColdData& data)
{
    auto* context = GetNativeContext(board);
    if (!context || !zombie || zombie->mBoard != board || zombie->mDead ||
        !FusionColdStateValid(data.level,data.threshold,data.chilledTicks,data.frozenTicks,
            GetNativeSourceZombieData(zombie)&&FusionUsesSource41Zombie(GetNativeSourceZombieData(zombie)->kind)?
                FusionColdSimulation::Source41:FusionColdSimulation::Reference231)) return false;
    const uint32_t id = LiveId(board->mZombies, zombie);
    if (!id) return false;
    context->coldZombies[id] = data;
    return true;
}

bool AttachNativePlant(Board* board, Plant* plant, const NativePlantData& data)
{
    auto* context = GetNativeContext(board);
    if (!context || !plant || plant->mBoard != board ||
        GetNativeSeedForPlant(data.kind) == SEED_NONE || !FusionNativeAnimationSpeedValid(data.kind, data.animationSpeed) ||
        !NativePlantAbilityCooldown41Valid(data) || !NativePlantSourceTags41Valid(data) || !NativePlantSourceDamage41Valid(data) ||
        (data.kind == 1012 || FindFusionStrongChomperProfile(data.kind) || FusionDefenderHasDamageStages(data.kind) || data.kind == 29 || (FusionUsesSource41Plant(data.kind)&&(data.kind==353||data.kind==367)) ? data.damageStage > 2 : data.damageStage != 0)) return false;
    const uint32_t id = LiveId(board->mPlants, plant);
    if (!id) return false;
    NativePlantData attached = data;
    if (plant->mNetGhost || (plant->mApp && plant->mApp->NetIsClient()))
    {
        if (!attached.instanceToken) return false;
    }
    else
    {
        attached.instanceToken = id;
        if(FusionUsesSource41Plant(attached.kind)&&!attached.sourceTagsReady41)
        {
            // This seam precedes PlantInitialize. It binds only a fresh native
            // actor; a later attachment must not erase mutable source tags.
            if(context->plants.contains(id)||!Source41Generated::TryGetPlantTags41(attached.kind,attached.sourceTags41))return false;
            attached.sourceTagsReady41=true;
        }
        if(FusionUsesSource41Plant(attached.kind)&&!attached.sourceDamage41.ready&&!context->plants.contains(id))
        {
            const auto* initial=FindPlantDamage41Initial(attached.kind);
            if(!initial)return false;
            if(initial->baseGetDamage||NativeSourcePlantHasGetDamageOverride41(attached.kind))
            {
                attached.sourceDamage41.ready=true;
                attached.sourceDamage41.defence=initial->defence;
                attached.sourceDamage41.shield=initial->shield;
                attached.sourceDamage41.undead=initial->undead;
            }
        }
    }
    const bool freshSource41=!plant->mNetGhost&&plant->mApp&&!plant->mApp->NetIsClient()&&FusionUsesSource41Plant(attached.kind)&&!context->plants.contains(id);
    context->plants[id] = attached;
    if(freshSource41){context->sourcePlantListOrder41.push_back(id);context->sourceGridPlantOrder41.push_back(id);}
    if (plant->mNetGhost || (plant->mApp && plant->mApp->NetIsClient()))
        RestoreNativeFireActionPresentation(plant);
    return true;
}

bool TryGetNativeSourcePlantTags41(const Plant* plant,uint32_t& out)
{
    if(!plant||!plant->mApp||plant->mApp->mBoard!=plant->mBoard||plant->mDead||!plant->mIsOnBoard)return false;
    const auto* data=GetNativePlantData(plant);
    if(!data||!data->sourceTagsReady41||!NativePlantSourceTags41Valid(*data))return false;
    out=data->sourceTags41;return true;
}
bool QueryNativeSourceCampaignScene41(const Board* board,uint16_t& scene)
{
    if(!board||!board->mApp||board->mApp->mBoard!=board||!IsNativeFusionBoard(board))return false;
    const auto* context=GetNativeContext(board);
    if(!context||!context->lifetimeSerial||context->adventureTeardown||!context->sourceCampaign41Enabled)return false;
    const auto* descriptor=FindFusionCampaign41(context->sourceCampaign41Key);
    if(!descriptor)return false;
    scene=descriptor->scene;return true;
}
bool SetNativeSourcePlantTags41(Plant* plant,uint32_t mask)
{
    if(mask&~0x7ffffu||!plant||!plant->mApp||plant->mApp->NetIsClient()||plant->mNetGhost||
        plant->mApp->mBoard!=plant->mBoard||plant->mDead||!plant->mIsOnBoard)return false;
    auto* data=GetNativePlantData(plant);
    if(!data||!data->sourceTagsReady41||!NativePlantSourceTags41Valid(*data))return false;
    data->sourceTags41=mask;return true;
}
bool RefreshNativeSourcePlantTags41(Plant* plant)
{
    uint32_t mask=0;
    const auto* data=GetNativePlantData(plant);
    if(!data||!TryGetNativeSourcePlantTags41(plant,mask)||!Source41Generated::ApplyPlantTags41(data->kind,mask))return false;
    return SetNativeSourcePlantTags41(plant,mask);
}

bool PrepareNativeProjectileSource41(NativeProjectileData& data,int from,uint8_t way,int age,float seconds)
{
    if(age<0||!std::isfinite(seconds)||seconds<0)return false;
    auto next=data;next.sourceRevision41=true;next.sourceBlackHole41={};next.sourceFromType41=from;next.sourceMovingWay41=way;next.sourceBulletStatus41=0;next.sourceCapturedAttack41=false;next.sourcePeaFumeBoosts41=0;next.sourcePeaFumeBaseDamage41=0;next.sourcePierceMaxHits41=next.kind==2||next.kind==232?(std::numeric_limits<int>::max)():0;
    next.sourceNativeAge41=next.sourceExistAnchorAge41=uint32_t(age);next.sourceExistBaseSeconds41=seconds;
    if(!NativeProjectileSource41FieldsValid(next))return false;data=next;return true;
}
namespace {
 bool MarkSourceCapturedAttackCore41(NativeProjectileData&data,const Plant*p)
 {
  const auto*d=GetNativePlantData(p);
  if(!p||!d||!p->mApp||!p->mBoard||p->mApp->mBoard!=p->mBoard||p->mNetGhost||p->mApp->NetIsClient()||
     !data.sourceRevision41||data.isZombieBullet||(data.sourceFromType41!=d->kind&&!(data.sourceFromType41==-1&&SourceCapturedAttack41AnonymousOrigin(d->kind,data.kind)))||
     d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound||!SourceCapturedAttack41Origin(d->kind,data.kind))return false;
  const auto uid=p->mBoard->mPlants.DataArrayGetID(const_cast<Plant*>(p));if(!uid||p->mBoard->mPlants.DataArrayTryToGet(uid)!=p)return false;
  auto next=data;next.sourceCapturedAttack41=true;if(!NativeProjectileSource41FieldsValid(next))return false;data=next;return true;
 }
}
bool MarkNativeSourceCapturedAttack41(NativeProjectileData&data,const Plant*p)
{return p&&!p->mDead&&p->mIsOnBoard&&MarkSourceCapturedAttackCore41(data,p);}
bool MarkNativeSourceCapturedAttackAllocated41(NativeProjectileData&data,const NativePlant41Key&key)
{
 NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts)||!NativeSourcePlantDamage41WorldSupported(key.board))return false;
 const auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);
 return p&&GetNativePlantData(p)->instanceToken==key.instanceToken&&MarkSourceCapturedAttackCore41(data,p);
}
bool CaptureNativeProjectileSource41(const Projectile* p,NativeProjectileData& out)
{
    const auto* d=GetNativeProjectileData(p);if(!p||!d||!p->mBoard||!NativeProjectileSource41FieldsValid(*d))return false;
    const uint32_t uid=LiveId(p->mBoard->mProjectiles,p);
    LawnFusionGenerated41::SourceProjectileCore41View next;
    if(!LawnFusionGenerated41::TryCaptureSourceProjectileCore41(
        {d->sourceRevision41,d->sourceFromType41,d->sourceMovingWay41,d->sourceNativeAge41,d->sourceExistAnchorAge41,d->sourceExistBaseSeconds41},d->kind,
        uid,uid,p->mProjectileAge,[](int id){return id==-1||FusionFindPlant(id)!=nullptr;},
        [](unsigned id){return FusionFindBullet(id)!=nullptr;},next))return false;
    auto captured=*d;captured.sourceNativeAge41=next.nativeAge;out=captured;return true;
}
bool AdoptNativeProjectileSource41(Projectile* p,const NativeProjectileData& data)
{
    if(!p||!p->mApp||!p->mBoard||p->mApp->mBoard!=p->mBoard||
       !(p->mNetGhost||p->mApp->NetIsClient())||!GetNativeProjectileData(p)||!NativeProjectileSource41FieldsValid(data))return false;
    if(data.sourceRevision41)p->mProjectileAge=int(data.sourceNativeAge41);
    return true;
}
bool SampleNativeProjectileSourceExist41(const Projectile* p,float& out)
{
    const auto* d=GetNativeProjectileData(p);return p&&d&&d->sourceRevision41&&
        LawnFusionGenerated41::TrySampleSourceExist41(d->sourceMovingWay41,p->mProjectileAge,
            {int(d->sourceExistAnchorAge41),d->sourceExistBaseSeconds41},out);
}
bool ChangeNativeProjectileSourceMovingWay41(Projectile* p,uint8_t way)
{
    auto* d=GetNativeProjectileData(p);if(!p||!d||!d->sourceRevision41||p->mDead||p->mNetGhost||
       !p->mApp||p->mApp->NetIsClient()||p->mApp->mBoard!=p->mBoard)return false;
    LawnFusionGenerated41::SourceExistAnchor41 anchor;
    if(!LawnFusionGenerated41::TryRebaseSourceExist41(d->sourceMovingWay41,way,p->mProjectileAge,
        {int(d->sourceExistAnchorAge41),d->sourceExistBaseSeconds41},anchor))return false;
    if(d->sourceMovingWay41!=way)UpdateNativeSourceStarMovingWayFilters41(p,way);
    d->sourceMovingWay41=way;d->sourceNativeAge41=d->sourceExistAnchorAge41=uint32_t(anchor.nativeAge);
    d->sourceExistBaseSeconds41=anchor.seconds;return true;
}
bool AttachNativeProjectile(Board* board, Projectile* projectile, const NativeProjectileData& data)
{
    auto* context = GetNativeContext(board);
    if (!context || !projectile || projectile->mBoard != board ||
        !NativeTravelProjectileLedgerValid369(data,GetNativeTravelBuff369(board))) return false;
    const uint32_t id = LiveId(board->mProjectiles, projectile);
    if (!id) return false;
    const auto state=context->star269Projectiles.find(id);
    const auto* star=state==context->star269Projectiles.end()?nullptr:&state->second;
    const bool freshStar=!star&&!board->mApp->NetIsClient()&&!projectile->mNetGhost&&
        NativeStar269MetadataValid(data,projectile->mProjectileType,projectile->mMotionType);
    if(!NativeProjectileMetadataValid(data,projectile->mProjectileType,projectile->mMotionType,star)&&!freshStar)return false;
    if(data.sourceRevision41&&!projectile->mNetGhost&&!board->mApp->NetIsClient()&&
       (projectile->mProjectileAge<0||data.sourceNativeAge41!=uint32_t(projectile->mProjectileAge)))return false;
    context->projectiles[id] = data;
    if(FusionStar269ProjectileClass(data.kind)&&!board->mApp->NetIsClient()&&!projectile->mNetGhost)
        return NativeStar269ProjectileCreated(projectile);
    return true;
}

NativeZombieActionData* GetNativeZombieActionData(Zombie* zombie)
{
    auto* context = GetNativeContext(zombie ? zombie->mBoard : nullptr);
    if (!context) return nullptr;
    const uint32_t id = LiveId(zombie->mBoard->mZombies,zombie);
    const auto found = context->zombieActions.find(id);
    return id && found != context->zombieActions.end() ? &found->second : nullptr;
}
const NativeZombieActionData* GetNativeZombieActionData(const Zombie* zombie)
{ return GetNativeZombieActionData(const_cast<Zombie*>(zombie)); }
NativeZombieActionData* GetOrCreateNativeZombieActionData(Zombie* zombie)
{
    auto* context = GetNativeContext(zombie ? zombie->mBoard : nullptr);
    if (!context || zombie->mDead || zombie->mNetGhost || !zombie->mApp ||
        zombie->mApp->NetIsClient() || zombie->mApp->mBoard != zombie->mBoard) return nullptr;
    const uint32_t id = LiveId(zombie->mBoard->mZombies,zombie);
    if (!id) return nullptr;
    auto [entry,inserted] = context->zombieActions.try_emplace(id);
    if (inserted) entry->second.scale = zombie->mScaleZombie;
    return &entry->second;
}
bool AttachNativeZombieActionData(Board* board, Zombie* zombie, const NativeZombieActionData& data)
{
    auto* context = GetNativeContext(board);
    if (!context || !zombie || zombie->mBoard != board || zombie->mDead || data.colorMask > 127 ||
        !std::isfinite(data.scale) || data.scale <= 0 || data.scale > 8 ||
        !NativeZombieAction41FieldsValid(data)) return false;
    const uint32_t id = LiveId(board->mZombies,zombie);
    if (!id) return false;
    context->zombieActions[id] = data;
    return true;
}

namespace
{
bool GarlicZombieSupported(Board* board, Zombie* zombie,const GarlicActionState* garlic=nullptr)
{
    if(garlic&&garlic->policy==FusionGarlicPolicy::Source41)
    {
        const auto* source=GetNativeSourceZombieData(zombie);FusionGarlicNpcPolicy41 policy;
        return GetNativeContext(board)&&zombie&&source&&zombie->mBoard==board&&zombie->mApp==board->mApp&&board->mApp->mBoard==board&&
            NativeFusionBackgroundValid(static_cast<uint8_t>(board->mBackground))&&!zombie->mDead&&!zombie->IsDeadOrDying()&&zombie->mBodyHealth>0&&
            zombie->mRow>=0&&zombie->mRow<GetNativeFusionRowCount(board)&&std::isfinite(zombie->mPosX)&&std::isfinite(zombie->mPosY)&&
            TryGetFusionGarlicNpcPolicy41(source->kind,policy)&&
            (policy.eat66==FusionGarlicVirtual41::Base||policy.garliced67==FusionGarlicVirtual41::Base)&&!policy.driver13&&
            (board->mPlantRow[zombie->mRow]==PLANTROW_NORMAL||board->mPlantRow[zombie->mRow]==PLANTROW_POOL);
    }
    if (!GetNativeContext(board) || !zombie || zombie->mBoard != board || zombie->mApp != board->mApp ||
        board->mApp->mBoard != board || !NativeFusionBackgroundValid(static_cast<uint8_t>(board->mBackground)) ||
        zombie->mDead || zombie->IsDeadOrDying() || zombie->mBodyHealth <= 0 || !zombie->mHasHead ||
        !IsNativeFusionGroundZombie(zombie) || zombie->mZombiePhase != PHASE_ZOMBIE_NORMAL ||
        zombie->mZombieHeight != HEIGHT_ZOMBIE_NORMAL || zombie->mMindControlled ||
        zombie->mOnHighGround || zombie->mRow < 0 || zombie->mRow >= GetNativeFusionRowCount(board) ||
        !std::isfinite(zombie->mPosX) || !std::isfinite(zombie->mPosY)) return false;
    return board->mPlantRow[zombie->mRow]==PLANTROW_NORMAL||board->mPlantRow[zombie->mRow]==PLANTROW_POOL;
}
}
GarlicActionState* GetNativeZombieGarlicData(Zombie* zombie)
{
    auto* context = GetNativeContext(zombie ? zombie->mBoard : nullptr);
    if (!context) return nullptr;
    const uint32_t id = LiveId(zombie->mBoard->mZombies,zombie);
    const auto found = context->garlicZombies.find(id);
    return id && found != context->garlicZombies.end() ? &found->second : nullptr;
}
const GarlicActionState* GetNativeZombieGarlicData(const Zombie* zombie)
{ return GetNativeZombieGarlicData(const_cast<Zombie*>(zombie)); }
GarlicActionState* GetOrCreateNativeZombieGarlicData(Zombie* zombie)
{
    if (!zombie || !GarlicZombieSupported(zombie->mBoard,zombie) || zombie->mNetGhost || zombie->mApp->NetIsClient()) return nullptr;
    auto* context = GetNativeContext(zombie->mBoard);
    const uint32_t id = LiveId(zombie->mBoard->mZombies,zombie);
    return id ? &context->garlicZombies.try_emplace(id).first->second : nullptr;
}
GarlicActionState* GetOrCreateNativeZombieGarlicData(Zombie* zombie,FusionGarlicPolicy policy)
{
    if(policy==FusionGarlicPolicy::Reference231)return GetOrCreateNativeZombieGarlicData(zombie);
    if(policy!=FusionGarlicPolicy::Source41)return nullptr;
    GarlicActionState probe;probe.policy=policy;
    if(!zombie||!GarlicZombieSupported(zombie->mBoard,zombie,&probe)||zombie->mNetGhost||zombie->mApp->NetIsClient())return nullptr;
    auto* context=GetNativeContext(zombie->mBoard);const uint32_t id=LiveId(zombie->mBoard->mZombies,zombie);
    // Admission only: never change an existing record's policy before the
    // transactional bite planner has accepted all inputs.
    return id?&context->garlicZombies.try_emplace(id).first->second:nullptr;
}
bool AttachNativeZombieGarlicData(Board* board, Zombie* zombie, const GarlicActionState& data)
{
    if (!GarlicZombieSupported(board,zombie,&data) || !NativeGarlicActionStateValid(data,GetNativeFusionRowCount(board)) ||
        FusionGarlicLogicalRow(data,zombie->mRow) != zombie->mRow) return false;
    const uint32_t id = LiveId(board->mZombies,zombie);
    if (!id) return false;
    GetNativeContext(board)->garlicZombies[id] = data;
    return true;
}
void PruneNativeZombieGarlicData(Board* board)
{
    auto* context = GetNativeContext(board);
    if (!context) return;
    for (auto it = context->garlicZombies.begin(); it != context->garlicZombies.end(); )
    {
        auto* zombie = board->mZombies.DataArrayTryToGet(it->first);
        if (!GarlicZombieSupported(board,zombie,&it->second) || !NativeGarlicActionStateValid(it->second,GetNativeFusionRowCount(board)) ||
            FusionGarlicLogicalRow(it->second,zombie->mRow) != zombie->mRow)
        {
            const bool resume = zombie && FusionGarlicStopsWalking(it->second) && !zombie->mNetGhost &&
                !board->mApp->NetIsClient() && !zombie->mDead && !zombie->IsDeadOrDying() && zombie->mHasHead;
            if (zombie) RestoreNativeGarlicPresentation(zombie,{});
            it = context->garlicZombies.erase(it);
            if (resume) zombie->UpdateAnimSpeed();
        }
        else ++it;
    }
}

bool AttachNativeCoinValue(Board* board, Coin* coin, int value, bool money)
{
    auto* context = GetNativeContext(board);
    if (!context || !coin || coin->mBoard != board ||
        (money ? (!coin->IsMoney() || !FusionMoneyCoinMetadataValid(coin->mType,value)) :
            (!coin->IsSun() || !FusionSunCoinMetadataValid(coin->mType,value)))) return false;
    const uint32_t id = LiveId(board->mCoins, coin);
    if (!id) return false;
    auto next=NativeCoinData(value,money);
    if(!money)if(const auto found=context->coinValues.find(id);found!=context->coinValues.end())
    {
        next.sourceSunItem41=found->second.sourceSunItem41;next.sourceSunAction41=found->second.sourceSunAction41;
        next.sourceSunTargetId41=found->second.sourceSunTargetId41;next.sourceSunTargetToken41=found->second.sourceSunTargetToken41;
        next.sourceSunFollowValue41=found->second.sourceSunFollowValue41;
    }
    context->coinValues[id] = next;
    return true;
}

int GetNativeCoinValue(const Coin* coin, int fallback)
{
    const auto* context = GetNativeContext(coin ? coin->mBoard : nullptr);
    if (!context) return fallback;
    // ScoreCoin marks the native Coin dead before asking its value. The live
    // DataArray generation, rather than mDead, identifies that final credit.
    const uint32_t id = LiveId(coin->mBoard->mCoins, coin);
    const auto found = context->coinValues.find(id);
    return id && found != context->coinValues.end() ? found->second.value : fallback;
}

bool IsNativeMoneyCoin(const Coin* coin)
{
    const auto* context = GetNativeContext(coin ? coin->mBoard : nullptr);
    if (!context) return false;
    const uint32_t id = LiveId(coin->mBoard->mCoins,coin);
    const auto found = context->coinValues.find(id);
    return id && found != context->coinValues.end() && found->second.money;
}

bool ClaimNativeMoneyCoinValue(Coin* coin, int& value)
{
    auto* context = GetNativeContext(coin ? coin->mBoard : nullptr);
    if (!context || !coin->IsMoney() || coin->mNetGhost || !coin->mApp ||
        coin->mApp->NetIsClient() || coin->mApp->mBoard != coin->mBoard) return false;
    const uint32_t id = LiveId(coin->mBoard->mCoins,coin);
    const auto found = context->coinValues.find(id);
    if (!id || found == context->coinValues.end() || !found->second.money) return false;
    value = found->second.value;
    found->second.value = 0; // Keep the typed claimed tombstone until the native generation retires.
    return true;
}

void ApplyNativeSourceSquashDamage(Zombie* zombie,int damage)
{
    if(damage<=0||!zombie||!IsNativeFusionBoard(zombie->mBoard)||zombie->mNetGhost||
        zombie->mApp->NetIsClient()||zombie->mDead||zombie->IsDeadOrDying()||zombie->mMindControlled)return;
    if(NativeSummon269MoneyDamage(zombie,damage))return;
    // Source damage11 sends the full operand to second armor, then compares
    // that same operand with body+first armor (not the shield remainder).
    if(zombie->mShieldType!=SHIELDTYPE_NONE)zombie->TakeShieldDamage(damage,2U);
    const bool garg=zombie->mZombieType==ZOMBIE_GARGANTUAR||zombie->mZombieType==ZOMBIE_REDEYE_GARGANTUAR;
    if(!garg&&float(damage)>=GetNativeFusionZombieHealth(zombie)+float(zombie->mHelmHealth))zombie->DieWithLoot();
    else zombie->TakeDamage(damage,1U); // Second armor was already processed exactly once.
}
bool CanCreditNativeGoldPaper269SourcePoints(Board* b,float amount)
{
    const auto* c=b&&b->mApp&&b->mApp->mBoard==b&&IsNativeFusionBoard(b)?GetNativeContext(b):nullptr;
    return c&&!b->mApp->NetIsClient()&&std::isfinite(amount)&&amount>=0&&
        std::isfinite(c->sourcePoints)&&c->sourcePoints>=0&&std::isfinite(c->sourcePoints+amount);
}
bool CreditNativeGoldPaper269SourcePoints(Board* b,float amount)
{
    if(!CanCreditNativeGoldPaper269SourcePoints(b,amount))return false;
    auto* c=GetNativeContext(b);c->sourcePoints+=amount;
    LawnNet::NetTrace("Fusion Gold270 points amount=%.9g total=%.9g tick=%d",amount,c->sourcePoints,b->mMainCounter);
    return true;
}

}
