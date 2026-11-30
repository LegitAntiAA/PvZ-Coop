#include "FusionDefenderRules.h"
#include "FusionNativeDefender.h"
#include "FusionNative.h"
#include "FusionNativeTravelUltimate370.h"
#include "FusionNativeZombie313Dispatch.h"
#include "FusionNativeCold.h"
#include "FusionNativeFire.h"
#include "FusionNativeButter.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeAction266.h"
#include "FusionNativePlantDisable363.h"
#include "FusionEquipmentRules.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include <algorithm>

namespace LawnFusion
{
namespace
{
bool Current(const Plant* plant)
{
    return plant && plant->mApp && plant->mBoard && plant->mApp->mBoard == plant->mBoard &&
        IsNativeFusionBoard(plant->mBoard) &&
        !plant->mDead && plant->mIsOnBoard && plant->mPlantHealth > 0;
}
bool Host(const Plant* plant)
{ return Current(plant) && !plant->mNetGhost && !plant->mApp->NetIsClient(); }
const FusionDefenderProfile* Profile(const Plant* plant)
{
    const auto* data = GetNativePlantData(plant);
    const auto* profile = data ? FindFusionDefenderProfile(data->kind) : nullptr;
    return profile && GetNativeSeedForPlant(profile->kind) != SEED_NONE &&
        GetNativeSeedForPlant(profile->kind) == plant->mSeedType ? profile : nullptr;
}
bool SameCell(const Plant* a, const Plant* b)
{ return a && b && a->mBoard == b->mBoard && a->mPlantCol == b->mPlantCol && a->mRow == b->mRow; }
bool Recover(Plant* plant, int amount)
{
    if (!Host(plant) || !Profile(plant) || amount <= 0 || plant->mPlantMaxHealth <= 0 ||
        plant->mPlantHealth > plant->mPlantMaxHealth) return false;
    if(!NativeSourcePlantRecoveryAllowed41(plant))return true;
    plant->mPlantHealth = static_cast<int>((std::min)(static_cast<int64_t>(plant->mPlantMaxHealth),
        static_cast<int64_t>(plant->mPlantHealth)+amount));
    NativeDefenderHealthChanged(plant);
    return true;
}
bool Biter(Zombie* zombie, Plant* victim)
{
    const auto* profile=Profile(victim);
    const auto* data=GetNativePlantData(victim);
    const bool sourceButter=(data&&FusionUsesSource41Plant(data->kind))||(profile&&profile->bite==FusionDefenderBite::Butter);
    return Host(victim) && zombie && zombie->mBoard == victim->mBoard && !zombie->mNetGhost &&
        !zombie->mDead && !zombie->IsDeadOrDying() && zombie->mBodyHealth > 0 &&
        (sourceButter?GetNativeSourceZombieData(zombie)!=nullptr:IsNativeFusionGroundZombie(zombie)) &&
        (!GetNativeSourceZombieData(zombie) || sourceButter || (zombie->mZombiePhase == PHASE_ZOMBIE_NORMAL && !zombie->mInPool && !zombie->mOnHighGround)) &&
        !zombie->mMindControlled && !zombie->IsFlying() &&
        zombie->mRow == victim->mRow;
}
}

bool IsNativeDefender(const Plant* plant) { return Profile(plant) != nullptr; }
bool IsNativeSource41Defender(const Plant* plant)
{const auto* d=GetNativePlantData(plant);return d&&FusionUsesSource41Plant(d->kind)&&Profile(plant);}
namespace {
bool EligibleSourcePotBody(const Plant* plant)
{
 if(!Current(plant))return false;const auto* d=GetNativePlantData(plant);if(!d||d->kind==12)return false;
 if(FusionUsesSource41Plant(d->kind)){uint32_t flags=0;return TryGetNativeSourcePlantTags41(plant,flags)&&!(flags&((1u<<0)|(1u<<14)));}
 // Existing231 neighbours retain their native layer semantics; never pretend
 // a source fresh mask is their current mutable runtime tag state.
 PlantsOnLawn nativeLayers{};plant->mBoard->GetPlantsOnLawn(plant->mPlantCol,plant->mRow,&nativeLayers);
 return nativeLayers.mNormalPlant==plant||nativeLayers.mPumpkinPlant==plant;
}
bool SourcePotCarry(const Plant* pot)
{
 if(!Current(pot))return false;PlantsOnLawn cell{};auto* board=pot->mBoard;
 board->GetPlantsOnLawn(pot->mPlantCol,pot->mRow,&cell);
 for(const auto* p:{cell.mNormalPlant,cell.mPumpkinPlant,cell.mFlyingPlant})if(p!=pot&&EligibleSourcePotBody(p))return true;
 if(pot->mPlantCol<=0)return false;board->GetPlantsOnLawn(pot->mPlantCol-1,pot->mRow,&cell);
 for(const auto* p:{cell.mNormalPlant,cell.mPumpkinPlant,cell.mFlyingPlant})if(Current(p))
 {const auto* d=GetNativePlantData(p);if(d&&FusionUsesSource41Plant(d->kind)){uint32_t flags=0;if(TryGetNativeSourcePlantTags41(p,flags)&&(flags&(1u<<9)))return true;}
  else if(p->mSeedType==SEED_TALLNUT)return true;}
 return false;
}
bool SourceNutBeingEaten(Plant* p)
{
 Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))
 {if(z->mDead||z->mMindControlled||z->mRow!=p->mRow||!z->mIsEating||GetNativeFusionZombieStatus(z)==1)continue;
  if(z->FindPlantTarget(ATTACKTYPE_CHEW)==p)return true;}
 return false;
}
}
bool CanApplyNativeSource41Defender(Board* board,uint16_t kind,std::string* error)
{
 if(!FusionUsesSource41Plant(kind)||!FindFusionDefenderProfile(kind))return true;
 if(!NativeSourcePlantDamage41WorldSupported(board)){if(error)*error="source41 passive damage/world profile unavailable";return false;}
 return true;
}
bool NativeSource41PotRaisesPlant(const Plant* p)
{
 if(!EligibleSourcePotBody(p))return false;PlantsOnLawn cell{};p->mBoard->GetPlantsOnLawn(p->mPlantCol,p->mRow,&cell);
 const auto* data=GetNativePlantData(cell.mUnderPlant);const auto* profile=Profile(cell.mUnderPlant);
 return data&&FusionUsesSource41Plant(data->kind)&&profile&&profile->family==FusionDefenderFamily::Pot;
}
bool NativeSource41PotBlocksCrush(const Plant* p)
{const auto* profile=Profile(p);return IsNativeSource41Defender(p)&&profile&&profile->family==FusionDefenderFamily::Pot&&p->mStateCountdown>0;}
void NativeSource41DefenderTryDisabled(Plant* p)
{const auto* profile=Profile(p);if(Host(p)&&IsNativeSource41Defender(p)&&profile&&profile->family==FusionDefenderFamily::Pot)
 {p->mStateCountdown=0;GetNativePlantData(p)->sourceAbilityCooldown41=0;}}
void MaintainNativeSource41Defender(Plant* p)
{
 if(!IsNativeSource41Defender(p)||!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING||NativePlantDisabled363(p))return;
 NativeDefenderHealthChanged(p);auto* d=GetNativePlantData(p);const auto* profile=Profile(p);
 if(profile->family==FusionDefenderFamily::Pot)d->sourceAbilityCooldown41=uint16_t((std::max)(0,(std::min)(50,p->mStateCountdown)));
}
bool UpdateNativeSource41Defender(Plant* p)
{
 if(!IsNativeSource41Defender(p))return false;
 if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING||NativePlantDisabled363(p))return true;
 auto* d=GetNativePlantData(p);const auto* profile=Profile(p);
 const bool held=profile->family==FusionDefenderFamily::Pot?SourcePotCarry(p):SourceNutBeingEaten(p);
 if(!held)d->idleSeconds+=.01f;
 return true;
}

void InitializeNativeDefender(Plant* plant)
{
    const auto* profile = Profile(plant);
    if (!profile || !Host(plant)) return;
    plant->mPlantMaxHealth = plant->mPlantHealth = profile->maxHealth;
    auto* data = GetNativePlantData(plant);
    data->damageStage = 0;
    if(FusionUsesSource41Plant(profile->kind))
    {
        // Equipment's existing initializer already sampled this same source
        // Awake origin speed. Never sample twice for1027/1028/1029.
        if(!FindFusionEquipmentProfile(profile->kind))data->animationSpeed=RandRangeFloat(.9f,1.1f);
        if(profile->family==FusionDefenderFamily::Pot)
        {plant->mState=STATE_READY;plant->mStateCountdown=50;data->sourceAbilityCooldown41=50;}
    }

    LawnNet::NetTrace("Fusion native Defender init id=%u token=%u kind=%u hp=%d layer=%d pending=%u",
        plant->mNetId,data->instanceToken,data->kind,plant->mPlantHealth,static_cast<int>(profile->layer),profile->pendingDependencies);
}
void NativeDefenderHealthChanged(Plant* plant)
{
    const auto* profile = Profile(plant);
    if (!profile || !plant->mApp || !plant->mBoard || plant->mApp->mBoard != plant->mBoard ||
        !IsNativeFusionBoard(plant->mBoard) || !NativeFusionBackgroundValid(static_cast<uint8_t>(plant->mBoard->mBackground)) ||
        plant->mApp->NetIsClient() || plant->mNetGhost || !profile->damageNodes[0] || plant->mDead) return;
    auto* data = GetNativePlantData(plant);
    uint8_t stage = data->damageStage;
    if (TryGetFusionDefenderDamageStage(plant->mPlantHealth,plant->mPlantMaxHealth,data->damageStage,stage))
        data->damageStage = stage;
}
uint16_t GetNativeDefenderPotKind(Plant* plant)
{
    if (!Current(plant) || !GetNativePlantData(plant) || plant->mPlantCol < 0 || plant->mRow < 0 ||
        plant->mPlantCol >= plant->mBoard->GetColumnCount() || plant->mRow >= GetNativeFusionRowCount(plant->mBoard)) return 0xffff;
    PlantsOnLawn layers{};
    plant->mBoard->GetPlantsOnLawn(plant->mPlantCol,plant->mRow,&layers);
    const auto* pot = layers.mUnderPlant;
    const auto* profile = Profile(pot);
    return profile && profile->layer == FusionDefenderLayer::Under && Current(pot) && SameCell(plant,pot) ? profile->kind : 0xffff;
}
float GetNativeDefenderLobberInterval(Plant* plant, float original)
{
    const auto* data = GetNativePlantData(plant);
    return data ? FusionDefenderLobberInterval(data->kind,GetNativeDefenderPotKind(plant),original) : original;
}
int GetNativeDefenderCornDenominator(Plant* plant, int original)
{
    const auto* data = GetNativePlantData(plant);
    return data ? FusionDefenderCornDenominator(data->kind,GetNativeDefenderPotKind(plant),original) : original;
}
bool GetNativeDefenderMelonEnhanced(Plant* plant)
{
    const auto* data = GetNativePlantData(plant);
    return data && (FusionDefenderMelonEnhanced(data->kind,GetNativeDefenderPotKind(plant))||NativeTravelUltimate370MelonEnhanced(plant));
}
void NativeDefenderBeforeBite(Zombie* biter, Plant* victim, int biteDamage)
{
    const auto* profile = Profile(victim);
    FusionDefenderBiteEffect effect;
    const auto* victimKindData=GetNativePlantData(victim);if(!victimKindData||!Biter(biter,victim))return;
    const auto kind=victimKindData->kind;
    if(!TryGetFusionSource41CounterBite50(kind,effect)&&
       (!profile||!TryGetFusionDefenderBiteEffect(kind,biteDamage,effect)))return;
    const bool source41=FusionUsesSource41Plant(kind);
    if(source41&&effect.warm&&!CanApplyNativeSource41Jala(biter))return;
    auto* app=biter->mApp;auto* board=biter->mBoard;const auto serial=GetNativeContextLifetimeSerial41(board);
    const auto uid=board->mZombies.DataArrayGetID(biter);const auto victimUid=board->mPlants.DataArrayGetID(victim);
    const auto* victimData=GetNativePlantData(victim);const auto victimKind=victimData->kind;const auto victimToken=victimData->instanceToken;
    const auto* sourceBiter=GetNativeSourceZombieData(biter);const int biterKind=sourceBiter?sourceBiter->kind:-1;
    if (effect.shieldlessDamage)
    {
        if(source41)ApplyNativeSourceTypedDamage313(biter,4,effect.shieldlessDamage,false,kind);
        else biter->TakeDamage(effect.shieldlessDamage,1U);
        if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||
           board->mZombies.DataArrayTryToGet(uid)!=biter||board->mPlants.DataArrayTryToGet(victimUid)!=victim)return;
        const auto* currentVictim=GetNativePlantData(victim);const auto* currentBiter=GetNativeSourceZombieData(biter);
        if(!currentVictim||currentVictim->kind!=victimKind||currentVictim->instanceToken!=victimToken||
           (currentBiter?currentBiter->kind:-1)!=biterKind)return;
    }

    if (effect.warm){if(source41)ApplyNativeAction266Jalaed(biter,true);else NativeWarmAfterDamage(biter);}
    if(effect.butteredTicks)
    {
        int ticks=0;
        if(TryGetFusionDefenderButterTicks(kind,biter->mButteredCounter,ticks))
            ApplyNativeFusionButter(biter,ticks,true);
    }
    if (effect.chilledTicks)
    {
        auto* cold = GetOrCreateNativeZombieColdData(biter);
        if (cold)
        {
            // EatEffect first overwrites SetCold10, then adds10 levels. The
            // existing cold primitive alone owns threshold/freeze behavior.
            if(GetNativeColdPolicy(biter).simulation==FusionColdSimulation::Source41)ApplyNativeColdSlow(biter);
            else if(!NativeZombie313ApplyCold(biter,false,effect.chilledTicks))biter->SetColdCounters(effect.chilledTicks,biter->mIceTrapCounter);
            cold->chilledTicks = biter->mChilledCounter;
            cold->frozenTicks = biter->mIceTrapCounter;
            AddNativeColdLevel(biter,effect.coldLevels);
        }
    }
    if (effect.shieldlessDamage || effect.chilledTicks || effect.warm || effect.butteredTicks)
        LawnNet::NetTrace("Fusion native Defender bite plant=%u kind=%u target=%u bite=%d reflect=%d slow=%d levels=%d warm=%d tick=%d",
            victim->mNetId,kind,biter->mNetId,biteDamage,effect.shieldlessDamage,effect.chilledTicks,
            effect.coldLevels,effect.warm?1:0,victim->mBoard->mMainCounter);
    // EatEffect returns false for these effects. Caller still performs the
    // original bite; no source actor, plant timer or native phase is replaced.
}
bool NativeDefenderBlocksDamage(Plant* plant, int sourceDamageType)
{
    const auto* profile = Profile(plant);
    if (!profile || !Host(plant) || profile->layer != FusionDefenderLayer::Under) return false;
    if(FusionUsesSource41Plant(profile->kind))
        return plant->mStateCountdown>0||FusionDefenderBlocksPotDamage(profile->kind,SourcePotCarry(plant),sourceDamageType);
    PlantsOnLawn layers{};
    plant->mBoard->GetPlantsOnLawn(plant->mPlantCol,plant->mRow,&layers);
    const bool carrying = (Current(layers.mNormalPlant) && SameCell(plant,layers.mNormalPlant)) ||
        (Current(layers.mPumpkinPlant) && SameCell(plant,layers.mPumpkinPlant));
    return FusionDefenderBlocksPotDamage(profile->kind,carrying,sourceDamageType);
}
void NativeDefenderElementPulse(Board* board, FusionDefenderElement element, int row)
{
    if (!board || !board->mApp || board->mApp->mBoard != board || board->mApp->NetIsClient() ||
        !IsNativeFusionBoard(board) || !NativeFusionBackgroundValid(static_cast<uint8_t>(board->mBackground)) ||
        (element == FusionDefenderElement::Fire && (row < 0 || row >= GetNativeFusionRowCount(board)))) return;
    Plant* plant = nullptr;
    while (board->IteratePlants(plant))
    {
        const auto* profile = Profile(plant);
        if (!profile || (element == FusionDefenderElement::Fire && plant->mRow != row)) continue;
        const bool sourceTall=FusionUsesSource41Plant(profile->kind)&&(profile->kind==913||profile->kind==925);
        const int amount = sourceTall&&element==FusionDefenderElement::Freeze?
            static_cast<int>(float(plant->mPlantMaxHealth-plant->mPlantHealth)*.1f):
            NativeTravelUltimate370ElementRecovery(plant,element==FusionDefenderElement::Fire,FusionDefenderElementRecovery(profile->kind,element));
        const int before = plant->mPlantHealth;
        if (amount && Recover(plant,amount))
            LawnNet::NetTrace("Fusion native Defender pulse plant=%u kind=%u element=%d before=%d after=%d amount=%d row=%d tick=%d",
                plant->mNetId,profile->kind,static_cast<int>(element),before,plant->mPlantHealth,amount,plant->mRow,board->mMainCounter);
    }
}
bool CanUseNativeDefenderBucket(const Plant* plant, int bucket, FusionDefenderBucketEffect& effect)
{
    const auto* profile = Profile(plant);
    return profile && Current(plant) && TryGetFusionDefenderBucketEffect(profile->kind,bucket,effect);
}
bool ApplyNativeDefenderBucket(Plant* plant, int bucket, Plant* replacement)
{
    FusionDefenderBucketEffect effect;
    if (!Host(plant) || !CanUseNativeDefenderBucket(plant,bucket,effect)) return false;
    const auto* old = GetNativePlantData(plant);
    if (effect.replacementKind != 0xffff)
    {
        const auto* fresh = GetNativePlantData(replacement);
        const auto* expected = FindFusionDefenderProfile(effect.replacementKind);
        if (!Host(replacement) || replacement == plant || !SameCell(plant,replacement) || !Profile(replacement) ||
            !fresh || fresh->kind != effect.replacementKind || !expected || !fresh->instanceToken ||
            fresh->instanceToken == old->instanceToken || fresh->owner != old->owner || fresh->packetId != old->packetId ||
            fresh->randomOrigin != old->randomOrigin || replacement->mPlantMaxHealth != expected->maxHealth ||
            replacement->mPlantHealth != expected->maxHealth) return false;
        const uint16_t beforeId = plant->mNetId, afterId = replacement->mNetId;
        plant->Die(0); // Original UseItem retires the old actor with source Default.
        LawnNet::NetTrace("Fusion native Defender bucket replace old=%u new=%u kind=%u bucket=%d tick=%d",
            beforeId,afterId,effect.replacementKind,bucket,replacement->mBoard->mMainCounter);
        return true;
    }
    if (replacement) return false;
    const int before = plant->mPlantHealth;
    if (!Recover(plant,effect.recoverHealth)) return false;
    LawnNet::NetTrace("Fusion native Defender bucket recover plant=%u kind=%u bucket=%d before=%d after=%d tick=%d",
        plant->mNetId,old->kind,bucket,before,plant->mPlantHealth,plant->mBoard->mMainCounter);
    return true;
}
bool ApplyNativeSource41DefenderFeed(Plant* p,uint16_t incoming)
{
 const auto* d=GetNativePlantData(p);
 if(!Host(p)||!d||!FusionUsesSource41Plant(d->kind)||d->kind!=1334||incoming!=19||
    !NativeSourcePlantDamage41WorldSupported(p->mBoard)||p->mBoard->mPaused)return false;
 int recovered=0;
 if(!TryGetFusionSource41DefenderFeed(d->kind,incoming,p->mPlantHealth,p->mPlantMaxHealth,recovered))return false;
 if(recovered>p->mPlantHealth&&!Recover(p,recovered-p->mPlantHealth))return false;
 p->mEatenFlashCountdown=25;NativePlantHealthChanged(p);return true;
}

}
