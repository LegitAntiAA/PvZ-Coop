#include "FusionNativeBigChomper951_41.h"
#include "FusionSourceBigChomper951_41Rules.h"
#include "FusionNativeLantern41.h"
#include "FusionNativeZombie313Dispatch.h"
#include "NativeSpecialZombie269.h"
#include "FusionNativeCornCaltrop1337_41.h"
#include "FusionNativePuffChomper1459_41.h"
#include "FusionAnimation.h"
#include "FusionSourceMine41Geometry.generated.h"
#include "FusionNativeButter.h"
#include "FusionSourceCornCaltrop1337_41Rules.h"
#include "FusionPlantAttack41Timeline.h"
#include "FusionSourceBamboo41Rules.h"
#include "FusionSourcePuffChomper1459_41Rules.h"
#include "FusionSourceFumeChomper1458_41Rules.h"
#include "FusionSourceCaltropKelp1237_41Rules.h"
#include "FusionNativeCaltropKelp1237_41.h"
#include "FusionNativeCaltropPot1372_41.h"
#include "FusionNativeFrozenPear236_41.h"
#include "FusionSourceCaltrop41Rules.h"
#include "FusionNativeFumeChomper1458_41.h"
#include "FusionNativeFire.h"
#include "FusionNativeDefender.h"
#include "FusionNativeGarlic.h"
#include "FusionNativeSeaLantern267.h"
#include "FusionNativeBatchActions.h"
#include "FusionMiasmaCollision41.h"
#include "FusionBasePlantRules.h"
#include "FusionGeneratedKernel41Rules.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativeReactive41.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativePlantDisable363.h"
#include <limits>
#include "FusionSourceChomper41Rules.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativeSummonPlants269.h"
#include "FusionShulk268Rules.h"
#include "FusionNativeCherryShooter.h"
#include "FusionNativeEffects269.h"
#include "FusionSourcePuff41Rules.h"
#include "FusionGeneratedProjectile41Callbacks.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeZombies.h"
#include "FusionNativePoison.h"
#include "FusionNativeWorldActors269.h"
#include "../Net/NetPresentation.h"
#include "FusionNativeVisual.h"
#include "FusionNativeProjectileBuff369.h"
#include "FusionNativeBasePlants.h"
#include "FusionChomperRules.h"
#include "FusionNativeDeath.h"
#include "FusionNativeProducer.h"
#include "FusionNativeCold.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativeRollingProjectile.h"
#include "FusionNativeWater268.h"
#include "FusionNativeAction266.h"
#include "FusionCherryShooterRules.h"
#include "FusionNative.h"
#include "FusionNativeAdventure273.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeRemainingPlants269.h"
#include "FusionNativeDayZombie273Bridge.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../Projectile.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/Reanimator.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../Sexy.TodLib/TodFoley.h"
#include <cmath>
#include <vector>
#include <cstring>
#include <algorithm>

namespace LawnFusion
{

namespace
{
bool HostPlant(Plant* plant)
{
    return plant && plant->mApp && plant->mBoard && !plant->mApp->NetIsClient() &&
        !plant->mNetGhost && !plant->mDead && GetNativePlantData(plant);
}
bool NormalZombie(Zombie* zombie)
{
    return zombie && !zombie->mDead && !NativeWater268ZombieCaptured(zombie) && IsNativeFusionGroundZombie(zombie);
}
bool EatingThisPlant(Plant* plant, Zombie* zombie)
{
    // Basic native zombies find their real eating target; mTargetPlantID is
    // otherwise reserved for special actors such as Bungee, not ordinary eating.
    return zombie->mIsEating && zombie->FindPlantTarget(ATTACKTYPE_CHEW) == plant;
}
void PlayTimedBody(Plant* plant, const char* layer, int ticks, bool loop)
{
    auto* body = plant->mApp->ReanimationTryToGet(plant->mBodyReanimID);
    if (!body || !body->TrackExists(layer)) return;
    int start = 0, count = 0;
    body->GetFramesForLayer(layer, start, count);
    // Reanimation::Update advances time by dt*rate/mFrameCount.
    const float rate = ticks > 0 ? (count > 0 ? count : 1) * 100.0f / ticks : 15.0f;
    plant->PlayBodyReanim(layer, loop ? REANIM_LOOP : REANIM_PLAY_ONCE_AND_HOLD, 0, rate);
}
bool SourceChomper41(const Plant* p)
{const auto* d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceChomper41SimpleKind(d->kind);}
const FusionChomperProfile* LiveChomperProfile41(const Plant* p)
{const auto* d=GetNativePlantData(p);return !d?nullptr:SourceChomper41(p)?FindSourceChomper41Profile(d->kind):FindFusionChomperProfile(d->kind);}
bool SourceChomperAttribute41(const NativePlant41Key& key)
{auto* p=ResolveNativeAttributePlant41(key);if(!p||!SourceChomper41(p))return false;p->mLaunchCounter=0;if(key.kind==1011)p->mTargetX=0;AddNativeSourceStarMissionCount41(key.board,6);return true;}
float ChomperRange41(const Plant*);
bool ChomperCheck41(const Plant*,Zombie*);
Zombie* SourceChomperTarget41(Plant* p)
{
 if(!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!LawnNet::NetSourceSound284Ready(p->mApp,49))return nullptr;
 float px=0,py=0;if(!GetNativeSourcePlantNodePoint(p,"",px,py))return nullptr;
 Zombie* z=nullptr;Zombie* best=nullptr;float bestX=0;
 while(p->mBoard->IterateZombies(z))
 {
  const auto* d=GetNativeSourceZombieData(z);if(!d||z->mDead||z->mNetGhost||(d->collisionLayer41!=MiasmaSourceLayer41::Zombie&&!(GetNativePlantData(p)->kind==1335&&d->collisionLayer41==MiasmaSourceLayer41::Plant))||
   !ChomperCheck41(p,z))continue;
  if(EatingThisPlant(p,z))return z;
  std::array<MiasmaPoint41,8> polygon;uint8_t count=0;bool active=false,touches=false;
  if(!QueryNativeMiasmaRootCollider41(z,polygon,count,active)||!active)continue;
  const double pixelsY=GetNativeFusionPixelsY(p->mBoard);
  // Actual GetBoxCollidersFromOrigin(root+(0,1),right,ChompRange,2).
  if(!FusionShulkBoxPolygon41(px,py-2*pixelsY,px+ChomperRange41(p)*kFusionBasePixelsX,py,{polygon.data(),count},touches)||!touches)continue;
  float x=0,y=0;if(GetNativeSourceZombie269NodePoint(z,"",x,y)&&(!best||x<bestX)){best=z;bestX=x;}
 }
 return best;
}
Zombie* FindChomperTarget(Plant* plant)
{
    if(SourceChomper41(plant))return SourceChomperTarget41(plant);
    float px = 0, py = 0;
    FusionBaseRect area;
    if (!GetNativeBasePlantGroundAnchor(plant, px, py) || !TryMakeFusionChomperRect(px, py, area)) return nullptr;
    if(GetNativePlantData(plant)->kind==1015)
        area={px+.25*kFusionBasePixelsX,py-1.0*kFusionBasePixelsY,.5*kFusionBasePixelsX,1.0*kFusionBasePixelsY};
    if(GetNativePlantData(plant)->kind==1174)
    {
        float x=0,y=0,width=0,height=0;
        if(!GetNativeBigChomper269Range(plant,false,x,y,width,height))return nullptr;
        area={x-width*.5,y-height*.5,width,height};
    }
    Zombie* zombie = nullptr;
    Zombie* nearest = nullptr;
    float nearestX = 0;
    while (plant->mBoard->IterateZombies(zombie))
    {
        if (!NormalZombie(zombie) || !FusionChomperCanAcquire(zombie->IsDeadOrDying() ? 1 : 0,
            zombie->mRow == plant->mRow, zombie->mMindControlled, zombie->IsDeadOrDying())) continue;
        if (EatingThisPlant(plant, zombie)) return zombie;
        const auto rect = zombie->GetZombieRect();
        if (rect.mX >= area.x + area.width || rect.mX + rect.mWidth <= area.x ||
            rect.mY >= area.y + area.height || rect.mY + rect.mHeight <= area.y) continue;
        // Source orders by axis.worldX, not the collider's left edge.
        if (std::isfinite(zombie->mPosX) && (!nearest || zombie->mPosX < nearestX))
        { nearest = zombie; nearestX = zombie->mPosX; }
    }
    return nearest;
}
}

#include "FusionSourceChomperDerived41.inc"
#include "FusionSourceBigChomper951_41.inc"
#include "FusionSourceCornCaltrop1337_41.inc"
#include "FusionSourceFumeChomper1458_41.inc"
#include "FusionSourceCaltropKelp1237_41.inc"
#include "FusionSourceCaltropPot1372_41.inc"
#include "FusionSourceFrozenPear236_41.inc"
#include "FusionSourcePuffChomper1459_41.inc"
#include "FusionSourceSetCherry41.inc"
#include "FusionSourceFloatingFume41.inc"
#include "FusionSourceFumeDerived41.inc"
bool IsNativeBasePlant(const Plant* plant, uint16_t kind)
{
    const auto* data = GetNativePlantData(plant);
    return kind >= 5 && kind <= 7 && data && data->kind == kind;
}
bool IsNativeBaseMushroom(const Plant* plant)
{
    const auto* data=GetNativePlantData(plant);
    return IsNativeBasePlant(plant, 6) || (data && (data->kind==19 || FindFusionFumeProfile(data->kind) ||
        (FusionUsesSource41Plant(data->kind)&&FusionSource41SmallPuffPlant(data->kind))));
}

bool IsNativeChomper(const Plant* plant)
{
    const auto* data = GetNativePlantData(plant);
    return data && (FusionUsesSource41Plant(data->kind)?FindSourceChomper41Profile(data->kind):FindFusionChomperProfile(data->kind)) && plant->mSeedType == SEED_CHOMPER;
}

bool GetNativeChomperVisualPose(const Plant* plant, const char*& sourceState, float& elapsedSeconds)
{
    if (!IsNativeChomper(plant)) return false;
    const auto* data = GetNativePlantData(plant);
    if(data->kind==951&&FusionUsesSource41Plant(951))return false;
    if (data->kind == 5&&!SourceChomper41(plant)) return false; // Preserve the accepted native5 body path.
    if(data->kind==1011 && data->batchRageTicks>0)
    {
        sourceState="shoot";elapsedSeconds=(std::max)(0.f,FusionBaseShootDuration(1011,data->animationSpeed)-data->batchRageTicks*.01f);
        return std::isfinite(elapsedSeconds)&&elapsedSeconds>=0;
    }
    const char* state = nullptr;
    switch (plant->mState)
    {
    case STATE_READY: state = "idle"; break;
    case STATE_CHOMPER_BITING:
    case STATE_CHOMPER_BITING_GOT_ONE:
    case STATE_CHOMPER_BITING_MISSED: state = "bite"; break;
    case STATE_CHOMPER_DIGESTING: state = "chew"; break;
    case STATE_CHOMPER_SWALLOWING: state = "swallow"; break;
    default: return false;
    }
    if(data->kind==1011 && (plant->mState==STATE_CHOMPER_DIGESTING||plant->mState==STATE_CHOMPER_SWALLOWING))state="idle";
    // BigChomper.Chomp crossfades to chew at BiteEvent, before the inherited
    // ToChew event. Native state transitions still use both source callbacks.
    if(data->kind==1174&&plant->mState==STATE_CHOMPER_BITING_GOT_ONE)state="chew";
    const float seconds = plant->mState == STATE_READY || (data->kind==1011&&!std::strcmp(state,"idle")) ? data->idleSeconds : data->shootSeconds;
    if (!std::isfinite(seconds) || seconds < 0) return false;
    sourceState = state;
    elapsedSeconds = seconds;
    return true;
}

void NativeChomperHealthChanged(Plant* plant)
{
    if (!HostPlant(plant) || !IsNativeChomper(plant)) return;
    auto* data = GetNativePlantData(plant);
    TryAdvanceFusionChomperDamageStage(data->kind,plant->mPlantHealth,data->damageStage,data->damageStage);
}

void InitializeNativeBasePlant(Plant* plant)
{
    if (!HostPlant(plant)) return;
    auto* data = GetNativePlantData(plant);
    const auto* chomper = IsNativeChomper(plant) ? LiveChomperProfile41(plant) : nullptr;
    if (!chomper && !IsNativeBaseMushroom(plant)) return;
    const auto* sourceDefinition=FusionUsesSource41Plant(data->kind)?FusionFindPlant(data->kind):nullptr;
    plant->mPlantHealth = plant->mPlantMaxHealth = sourceDefinition?sourceDefinition->maxHealth:
        chomper ? chomper->maxHealth : data->kind==1159?2000:data->kind==1160?3000:300;
    if (chomper)
    {
        data->animationSpeed = RandRangeFloat(.9f, 1.1f);
        if(SourceChomper41(plant))
        {
            auto* clock=EditNativeAttributeClock41(plant);if(!clock||clock->ready)return;
            *clock={};clock->ready=true;data->sourceChomperDerived41.digestInterval=float(chomper->digestTicks)*.01f;
        }

        data->productionTicks = data->pendingProductionTicks = 0;
        plant->mLaunchRate = plant->mLaunchCounter = 0;
        plant->mState = STATE_READY;
        plant->mTargetZombieID = ZOMBIEID_NULL;
        if(data->kind==1011)
        {
            if(SourceChomper41(plant))plant->mTargetX=0;
            else TryGetFusionShooterInitialTicks(*FindFusionBaseTimingProfile(1011),RandRangeFloat(.2f,.8f),plant->mTargetX);
            plant->mTargetY=0;
        }
        if(data->kind==951&&!InitializeNativeSourceBigChomper951_41(plant))return;
        if(data->kind==1174)plant->mTargetX=0; // Host-only original digest length, not a second countdown.
    }
    else if (!InitializeNativeShooterTiming(plant, *BaseTiming(plant), true)) return;
    InitializeDerivedFume41(plant);
    LawnNet::NetTrace("Fusion native base init id=%u kind=%u health=%d speed=%.9g launch=%d awake=%d",
        plant->mNetId, data->kind, plant->mPlantHealth, data->animationSpeed, plant->mLaunchCounter, !plant->mIsAsleep);
}

bool ResetNativeBaseLaunchCounter(Plant* plant)
{
    return HostPlant(plant) && IsNativeBaseMushroom(plant) &&
        ResetNativeShooterLaunchCounter(plant, *BaseTiming(plant));
}

void BeginNativeBaseShot(Plant* plant)
{
    if (!HostPlant(plant) || !IsNativeBaseMushroom(plant)) return;
    auto* data = GetNativePlantData(plant);
    if (!BeginNativeShooterShot(plant, *BaseTiming(plant))) return;
    PlayTimedBody(plant, "anim_shooting", static_cast<int>(std::ceil(FusionShooterDuration(*BaseTiming(plant),data->animationSpeed) * 100)), false);
    LawnNet::NetTrace("Fusion native base trigger id=%u kind=%u shootCounter=%d speed=%.9g",
        plant->mNetId, data->kind, plant->mShootingCounter, data->animationSpeed);
}

void UpdateNativeBasePlantPhase(Plant* plant)
{
    if (!HostPlant(plant)) return;
    if(DerivedFume41(plant)){NativePlant41Key key;if(!TryBindNativePlant41(plant,key))return;UpdateDerivedFume41(plant);if((plant=ResolveNativeAttributePlant41(key)))UpdateNativeShooterPhase(plant,*BaseTiming(plant));return;}
    auto* data = GetNativePlantData(plant);
    if (IsNativeChomper(plant))
    {
        if(data->kind==951&&FusionUsesSource41Plant(951))return;
        if (data->kind == 5&&!SourceChomper41(plant)) return; // No old5 metadata/timing/RNG changes.
        if(data->kind==1011){data->batchRageTicks=static_cast<uint16_t>((std::max)(0,plant->mTargetY));data->batchMode=data->batchRageTicks?1:0;}
        data->idleSeconds += .01f;
        FusionChomperTiming timing;
        if (!(SourceChomper41(plant)?TryGetSourceChomper41Timing(data->kind,data->animationSpeed,timing):TryGetFusionChomperTiming(data->kind,data->animationSpeed,timing))) return;
        const auto* profile = LiveChomperProfile41(plant);
        int elapsed = -1;
        switch (plant->mState)
        {
        case STATE_CHOMPER_BITING: elapsed = timing.bite - plant->mStateCountdown; break;
        case STATE_CHOMPER_BITING_GOT_ONE: elapsed = timing.chew - plant->mStateCountdown; break;
        case STATE_CHOMPER_BITING_MISSED: elapsed = timing.biteEnd - plant->mStateCountdown; break;
        case STATE_CHOMPER_DIGESTING:
            elapsed = (SourceChomper41(plant)?int(std::ceil(EditNativeAttributeClock41(plant)->last*100)):profile->digestTicks) - plant->mLaunchCounter - (timing.chew - timing.bite); break;
        case STATE_CHOMPER_SWALLOWING: elapsed = timing.swallow - plant->mStateCountdown; break;
        default: break;
        }
        if(data->kind==1174&&(plant->mState==STATE_CHOMPER_BITING_GOT_ONE||plant->mState==STATE_CHOMPER_DIGESTING))
            elapsed=plant->mTargetX-plant->mLaunchCounter;
        // A presentation cache of actual native counters; clients never tick it.
        data->shootSeconds = elapsed < 0 ? -1.0f : elapsed * .01f;
        return;
    }
    if (IsNativeBaseMushroom(plant))
        UpdateNativeShooterPhase(plant,*FindFusionBaseTimingProfile(data->kind));
}

bool GetNativeBasePlantGroundAnchor(Plant* plant, float& x, float& y)
{
    return plant && plant->mBoard && GetNativePlantData(plant) && plant->GetShadowCenter(x, y);
}

bool GetNativeBaseZombieGroundAnchor(Zombie* zombie, float& x, float& y)
{
    return NormalZombie(zombie) && IsNativeFusionBoard(zombie->mBoard) && zombie->GetShadowCenter(x, y);
}

Zombie* FindNativeBaseShooterTarget(Plant* plant, int row)
{
    if (!HostPlant(plant) || !IsNativeBaseMushroom(plant)) return nullptr;
    float px = 0, py = 0;
    if (!GetNativeBasePlantGroundAnchor(plant, px, py)) return nullptr;
    const auto kind = GetNativePlantData(plant)->kind;
    if(DerivedFume41(plant)){std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(plant->mBoard,order))return nullptr;for(auto uid:order){auto*z=plant->mBoard->mZombies.DataArrayTryToGet(uid);float x=0,y=0;if(z&&GetNativeSourceZombie269NodePoint(z,"",x,y)&&x<plant->mBoard->GetCellCenterX(plant->mBoard->GetColumnCount()-1,row)+1.85*kFusionBasePixelsX&&FumeTarget41(plant,z,true))return z;}return nullptr;}
    FusionFumeHitPolicy41 sourcePolicy;
    const bool sourceSearch=FusionUsesSource41Plant(kind)&&
        (FusionSource41SmallPuffPlant(kind)||TryGetFusionFumeHitPolicy41(kind,sourcePolicy,true));
    const double sourceRange=(FusionSource41SmallPuffPlant(kind)?4.5:7)*kFusionBasePixelsX;
    const double vision = plant->mBoard->GetCellCenterX(plant->mBoard->GetColumnCount() - 1, row) + 1.85 * kFusionBasePixelsX;
    Zombie* zombie = nullptr;
    while (plant->mBoard->IterateZombies(zombie))
    {
        float x = 0, y = 0;
        if(sourceSearch)
        {
            if(zombie->mDead||zombie->mNetGhost||!GetNativeSourceZombieData(zombie)||
               !zombie->GetShadowCenter(x,y)||x>=vision)continue;
            if(FusionFumeOrdinaryTarget41(GetNativeFusionZombieStatus(zombie),zombie->mRow==row,
                zombie->mMindControlled,x-px,sourceRange,true))return zombie;
            continue;
        }
        if (!NormalZombie(zombie) || !GetNativeBaseZombieGroundAnchor(zombie, x, y) || x >= vision) continue;
        if (FusionBaseCanAcquire(kind, GetNativeFusionZombieStatus(zombie), zombie->mRow == row,
            zombie->mMindControlled, !zombie->mHasHead || zombie->IsDeadOrDying(), x - px)) return zombie;
    }
    return nullptr;
}

bool UpdateNativeChomper(Plant* plant)
{
    if (!IsNativeChomper(plant)) return false;
    if(UpdateNativeSourceBigChomper951_41(plant))return true;
    if (!HostPlant(plant)) return true;
    const auto* data = GetNativePlantData(plant);
    const uint16_t kind = data->kind;
    const uint32_t token = data->instanceToken;
    const float speed = data->animationSpeed;
    const auto* profile = LiveChomperProfile41(plant);
    if(kind==1011&&!SourceChomper41(plant))
    {
        if(plant->mTargetY>0)--plant->mTargetY;
        if(plant->mLaunchCounter>0 && --plant->mTargetX<0)
        {
            TryGetFusionShooterCycleTicks(*FindFusionBaseTimingProfile(1011),RandRangeFloat(.95f,1.05f),plant->mTargetX);
            if(plant->mTargetY==0 && BeginNativeShooterShot(plant,*FindFusionBaseTimingProfile(1011)))
                plant->mTargetY=int(std::ceil(FusionBaseShootDuration(1011,speed)*100));
        }
    }
    NativePlant41Key sourceKey;
    const bool source41=SourceChomper41(plant);
    if(source41)
    {
        if(!TryBindNativePlant41(plant,sourceKey)||!NativeSourcePlantDamage41WorldSupported(plant->mBoard))return true;
        ChomperDerivedTick41(plant);plant=ResolveNativeAttributePlant41(sourceKey);if(!plant)return true;
        const auto result=AdvanceNativeAttributeClock41(plant,.01f,SourceChomperAttribute41);
        if(result!=NativeAttributeStep41Result::Advanced)return true;
        plant=ResolveNativeAttributePlant41(sourceKey);if(!plant)return true;
        const auto* clock=EditNativeAttributeClock41(plant);if(!clock)return true;
        if(plant->mState==STATE_CHOMPER_BITING_GOT_ONE||plant->mState==STATE_CHOMPER_DIGESTING)
            plant->mLaunchCounter=int(std::ceil((std::max)(0.f,clock->remaining)*100.f));
    }
    if(kind==1011&&source41)
    {
        if(plant->mTargetY>0)--plant->mTargetY;
        if(EditNativeAttributeClock41(plant)->remaining>0 && --plant->mTargetX<0)
        {
            TryGetFusionShooterCycleTicks(*FindFusionBaseTimingProfile(1011),RandRangeFloat(.95f,1.05f),plant->mTargetX);
            if(plant->mTargetY==0 && BeginNativeShooterShot(plant,*FindFusionBaseTimingProfile(1011)))
                plant->mTargetY=int(std::ceil(FusionBaseShootDuration(1011,speed)*100));
        }
    }
    FusionChomperTiming timing;
    if (!(source41?TryGetSourceChomper41Timing(kind,speed,timing):TryGetFusionChomperTiming(kind,speed,timing))) return true;
    if (plant->mState == STATE_READY)
    {
        Zombie* target = FindChomperTarget(plant);
        if (target)
        {
            plant->mTargetZombieID = plant->mBoard->ZombieGetID(target);
            plant->mState = STATE_CHOMPER_BITING;
            plant->mStateCountdown = timing.bite;
            PlayTimedBody(plant, "anim_bite", timing.biteEnd, false);
            LawnNet::NetTrace("Fusion native Chomper lock id=%u target=%u biteTicks=%d kind=%u token=%u tick=%d",
                plant->mNetId,target->mNetId,timing.bite,kind,token,plant->mBoard->mMainCounter);
        }
    }
    else if (plant->mState == STATE_CHOMPER_BITING && plant->mStateCountdown == 0)
    {
        if(source41&&ChomperDerivedBite41(plant,timing))return true;
        Zombie* target = plant->mBoard->ZombieTryToGet(plant->mTargetZombieID);
        bool eat = NormalZombie(target) && (EatingThisPlant(plant, target) ||
            (!target->mMindControlled && !target->IsDeadOrDying() && target->mBodyHealth > 0));
        if(source41)
        {
            const auto* sourceTarget=GetNativeSourceZombieData(target);
            eat=target&&!target->mDead&&sourceTarget&&SourceChomper41BiteCanChomp(GetNativeFusionZombieStatus(target),target->mMindControlled,sourceTarget->beforeDying);
            if(eat&&SourceChomper41Gargantuar(sourceTarget->kind))
            {
                if(!CanApplyNativeSourceTypedDamage41(target,4,40,kind,false))return true;
                (void)ApplyNativeSourceTypedDamage41(target,4,40,kind,false);
                plant=ResolveNativeAttributePlant41(sourceKey);if(!plant)return true;eat=false;
            }
            if(eat&&!CanRetireNativeSourceZombie313(target,2))return true;
        }

        NativeBlastSpec blast;
        float sourceCherryX=0,sourceCherryY=0;int sourceCherryDamage=0;
        if(eat&&source41&&profile->cherryBite)
        {
            const auto* definition=FusionFindPlant(kind);if(!definition||!GetNativeSourcePlantNodePoint(plant,"",sourceCherryX,sourceCherryY))return true;
            sourceCherryX+=float(1.5*kFusionBasePixelsX);sourceCherryY-=float(.5*GetNativeFusionPixelsY(plant->mBoard));if(!GetNativeSourceAttackDamage41(plant,sourceCherryDamage))return true;
            if(!CanApplyNativeSourceCherry269ExplosionAt(plant->mBoard,sourceCherryX,sourceCherryY,plant->mRow,0,kind,sourceCherryDamage))return true;
        }

        if (eat && profile->cherryBite&&!source41)
        {
            float x = 0, y = 0;
            // Admission precedes the target kill. A native last-kill award must
            // not discard the already-admitted Cherry continuation afterward.
            eat = GetNativeBasePlantGroundAnchor(plant,x,y) &&
                TryMakeFusionChomperBlast(kind,x,y,plant->mRow,blast) &&
                CanStartNativeFusionBlast(plant->mBoard,blast);
        }
        Coin* dayBucket=nullptr;int dayOldHelm=0,dayOldHealth=0;
        // Direct source106 DropArmor precedes Die(2), including the mass bite.
        // Capacity failure keeps this exact locked bite pending without sound.
        if(eat&&!source41&&!PrepareNativeDayZombie273ChomperArmor(target,dayBucket,dayOldHelm,dayOldHealth))return true;
        plant->mTargetZombieID = ZOMBIEID_NULL;
        if(source41)LawnNet::NetPlaySourceSound284(plant->mApp,49,.5f,1.f);else plant->mApp->PlayFoley(FOLEY_BIGCHOMP);
        int actualDigest=profile->digestTicks;
        if(eat&&kind==1174)
        {
            // false is the source boss40/ChompBack path, never permission to
            // fall through into the ordinary native instant-chomp branch.
            const int sourceKind=GetNativeFusionZombieKind(target);
            eat=ApplyNativeBigChomper269Bite(plant,target);
            if(eat)
            {
                actualDigest=plant->mStateCountdown; // Source Random.value*3+8, quantized once.
                plant->mTargetX=actualDigest;
            }
            LawnNet::NetTrace("Fusion native BigChomper269 bite plant=%u token=%u target=%u sourceKind=%d digest=%d chompBack=%d tick=%d",
                plant->mNetId,token,target->mNetId,sourceKind,eat?actualDigest:0,eat?0:1,plant->mBoard->mMainCounter);
        }
        if (eat)
        {
            const auto id = target->mNetId;
            // The mass leaf may already have retired this actual primary.
            // A locked primary that moved outside the secondary area still
            // receives source Chomp's unconditional final Die(2).
            if(source41)
            {
                if(!RetireNativeSourceZombie313(target,2))return true;
                plant=ResolveNativeAttributePlant41(sourceKey);if(!plant)return true;
                auto* clock=EditNativeAttributeClock41(plant);SourceAttributeClock41 next;
                if(!clock||!TryAssignSourceAttributeCountdown41(*clock,GetNativePlantData(plant)->sourceChomperDerived41.digestInterval,next))return true;*clock=next;
            }
            else if(!target->mDead)
            {target->DropHelm(0U); target->DropShield(0U); target->DropFlag();target->DieWithLoot();}
            plant->mState = STATE_CHOMPER_BITING_GOT_ONE;
            plant->mStateCountdown = timing.chew - timing.bite;
            plant->mLaunchCounter = actualDigest;
            LawnNet::NetTrace("Fusion native Chomper swallow id=%u target=%u digest=%d kind=%u token=%u tick=%d",
                plant->mNetId,id,plant->mLaunchCounter,kind,token,plant->mBoard->mMainCounter);
            if (kind==1192) NativeShooterBatchChomperSwallowed(plant);
            if(profile->cherryBite)
            {
                if(source41)(void)ApplyNativeSourceCherry269ExplosionAt(sourceKey.board,sourceCherryX,sourceCherryY,plant->mRow,0,kind,sourceCherryDamage);
                else ContinueNativeFusionBlast(plant->mBoard,blast);
            }
        }
        else
        {
            RollbackNativeDayZombie273ChomperArmor(target,dayBucket,dayOldHelm,dayOldHealth);
            plant->mState = STATE_CHOMPER_BITING_MISSED;
            plant->mStateCountdown = timing.biteEnd - timing.bite;
            plant->mLaunchCounter = 0;
            if(source41&&kind==1011)plant->mTargetX=0;
            LawnNet::NetTrace("Fusion native Chomper miss id=%u noReacquire=1 kind=%u token=%u tick=%d",
                plant->mNetId,kind,token,plant->mBoard->mMainCounter);
        }
    }
    else if (plant->mState == STATE_CHOMPER_BITING_GOT_ONE || plant->mState == STATE_CHOMPER_DIGESTING)
    {
        if (!source41&&plant->mLaunchCounter > 0) --plant->mLaunchCounter;
        if (plant->mState == STATE_CHOMPER_BITING_GOT_ONE && plant->mStateCountdown == 0)
        {
            plant->mState = STATE_CHOMPER_DIGESTING;
            int chewTicks = 0;
            (void)(source41?TryGetSourceChomper41ChewTicks(kind,speed,chewTicks):TryGetFusionChomperChewTicks(kind,speed,chewTicks));
            PlayTimedBody(plant, "anim_chew", chewTicks, true);
        }
        if (plant->mLaunchCounter == 0)
        {
            plant->mState = STATE_CHOMPER_SWALLOWING;
            plant->mStateCountdown = timing.swallow;
            if(source41)ChomperDerivedSwallow41(plant);
            else if(kind==1015)NativeAction266ChomperSwallowStarted(plant);
            PlayTimedBody(plant, "anim_swallow", timing.swallow, false);
            const int before = plant->mPlantHealth;
            int after = before;
            if (NativeSourcePlantRecoveryAllowed41(plant)&&TryRecoverFusionChomper(kind,before,plant->mPlantMaxHealth,after))
            {
                plant->mPlantHealth = after;
                NativePlantHealthChanged(plant,after-before,true,false);
                if(source41)
                {
                    plant=ResolveNativeAttributePlant41(sourceKey);if(!plant)return true;
                    float rx=0,ry=0;
                    if(EnsureNativeSourceEffect269(plant->mBoard,16)&&GetNativeSourcePlantNodePoint(plant,"",rx,ry))
                        SpawnNativeSourceEffect269(plant->mBoard,16,rx,ry-float(.7*GetNativeFusionPixelsY(plant->mBoard)),Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,plant->mRow,0),true);
                }

                LawnNet::NetTrace("Fusion native Chomper recover id=%u token=%u kind=%u before=%d after=%d max=%d tick=%d",
                    plant->mNetId,token,kind,before,after,plant->mPlantMaxHealth,plant->mBoard->mMainCounter);
            }
            if (profile->sunCount && !plant->mApp->IsIZombieLevel())
            {
                plant->mLaunchCounter = profile->sunDelayTicks;
                LawnNet::NetTrace("Fusion native Chomper reward scheduled id=%u token=%u kind=%u pending=%d count=%d tick=%d",
                    plant->mNetId,token,kind,plant->mLaunchCounter,profile->sunCount,plant->mBoard->mMainCounter);
            }
        }
    }
    else if (plant->mState == STATE_CHOMPER_SWALLOWING || plant->mState == STATE_CHOMPER_BITING_MISSED)
    {
        if (plant->mState == STATE_CHOMPER_SWALLOWING && profile->sunCount)
        {
            int count = 0;
            if (AdvanceFusionChomperSunReward(kind,true,plant->mLaunchCounter,count) && count)
            {
                const bool emitted = EmitNativeSunBatch(plant,count,true);
                LawnNet::NetTrace("Fusion native Chomper reward id=%u token=%u kind=%u count=%d value=25 emitted=%d capacityOmit=%d col=%d row=%d tick=%d",
                    plant->mNetId,token,kind,count,emitted ? 1 : 0,emitted ? 0 : 1,
                    plant->mPlantCol,plant->mRow,plant->mBoard->mMainCounter);
            }
        }
        if (plant->mStateCountdown == 0)
        {
            plant->PlayIdleAnim(static_cast<float>(15.0 * profile->idleStateSpeed * speed));
            plant->mState = STATE_READY;
        }
    }
    return true;
}

bool FireNativeSource41Fume(Plant* plant)
{
    if(FireDerivedFume41(plant))return true;
    const auto* data=GetNativePlantData(plant);uint16_t sourceFx=0;
    if(!data||!FusionUsesSource41Plant(data->kind)||!TryGetFusionFumeEffect41(data->kind,sourceFx))return false;
    if(!HostPlant(plant)||!plant->IsInPlay()||plant->mBoard->mPaused||
        plant->mApp->mGameScene!=SCENE_PLAYING)return true;
    const auto* timing=FindFusionSource41ShooterTimingProfile(data->kind);float x=0,y=0;
    if(!timing||!GetNativeSourcePlantNodePoint(plant,timing->muzzleNodePath,x,y))return true;
    // The shared factory places the source particle first; the callback then
    // rotates its root Y90, plays58, and dispatches the virtual area hit.
    // Existing19/21/30 have the admitted final Y90 resource basis. New91..94
    // require the independently scoped resource bridge, never legacy IDs.
    SpawnNativeSourceEffect269(plant->mBoard,sourceFx,x,y,plant->mRenderOrder+1,true);
    LawnNet::NetPlaySourceSound284(plant->mApp,58,.5f,1.f);
    ApplyNativeFumeAreaDamage(plant,0,0);
    return true;
}

bool EmitNativeSource41FumeEffect(Plant* plant)
{
    const auto* data=GetNativePlantData(plant);
    if (!data || !FusionUsesSource41Plant(data->kind) ||
        (data->kind!=7 && data->kind!=1023 && data->kind!=1037 && data->kind!=1025)) return false;
    if (!HostPlant(plant) || !plant->IsInPlay() || plant->mBoard->mPaused ||
        plant->mApp->mGameScene!=SCENE_PLAYING) return true;
    const auto* profile=FindFusionSource41ShooterTimingProfile(data->kind,data->kind==1025?"shoot1":"shoot");
    float x=0,y=0;
    if (profile && GetNativeSourcePlantNodePoint(plant,profile->muzzleNodePath,x,y))
        SpawnNativeSourceEffect269(plant->mBoard,data->kind==1023?21:data->kind==1037?30:19,
            x,y,plant->mRenderOrder+1,true);
    return true;
}

namespace
{
bool PrepareSourceFumeHit41(Plant* plant,Zombie* target,FusionFumeHitPolicy41& policy,int& amount)
{
    const auto* d=GetNativePlantData(plant);const auto* z=GetNativeSourceZombieData(target);
    if(!d||!z||!FusionUsesSource41Plant(d->kind)||!TryGetFusionFumeHitPolicy41(d->kind,policy,true)||
       !HostPlant(plant)||plant->mApp->mBoard!=plant->mBoard||target->mBoard!=plant->mBoard||target->mDead||
       target->mNetGhost||plant->mBoard->mPaused||plant->mApp->mGameScene!=SCENE_PLAYING)return false;
    float px=0,py=0,zx=0,zy=0;
    if(!GetNativeBasePlantGroundAnchor(plant,px,py)||!target->GetShadowCenter(zx,zy)||
       !FusionFumeOrdinaryTarget41(GetNativeFusionZombieStatus(target),target->mRow==plant->mRow,
           target->mMindControlled,zx-px,7*kFusionBasePixelsX))return false;
    const auto* def=FusionFindPlant(d->kind);if(!def)return false;
    FusionSource41ArmorFacts armor;
    if(policy.multiplier!=FusionFumeMultiplier41::One&&!QueryNativeSource41ArmorFacts(target,armor))return false;
    int raw=0;if(!GetNativeSourceAttackDamage41(plant,raw))return false;
    if(!TryGetFusionFumeDamage41(policy,raw,z->kind,armor.firstType,armor.secondType,armor.firstPresent,amount)||
       !CanApplyNativeSourceTypedDamage41(target,policy.damageType,amount,d->kind,false))return false;
    if(policy.coldLevelsAfterDamage&&!HasNativeSource41Controls(target))return false;
    if(policy.addPoisonAfterDamage){FusionPoison41Inputs inputs;if(!QueryNativePoison41Inputs(target,inputs))return false;}
    return true;
}
bool CommitSourceFumeHit41(Plant* plant,Zombie* target)
{
    FusionFumeHitPolicy41 policy;int amount=0;if(!PrepareSourceFumeHit41(plant,target,policy,amount))return false;
    auto* app=plant->mApp;auto* board=plant->mBoard;const auto serial=GetNativeContextLifetimeSerial41(board);
    const auto puid=board->mPlants.DataArrayGetID(plant),zuid=board->mZombies.DataArrayGetID(target);
    const auto plantKind=GetNativePlantData(plant)->kind;const auto plantToken=GetNativePlantData(plant)->instanceToken;
    const auto zombieKind=GetNativeSourceZombieData(target)->kind;const auto zombieToken=GetNativeSourceZombieData(target)->instanceToken;
    if(!ApplyNativeSourceTypedDamage41(target,policy.damageType,amount,plantKind,false))return false;
    if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||
       board->mPlants.DataArrayTryToGet(puid)!=plant||board->mZombies.DataArrayTryToGet(zuid)!=target)return true;
    const auto* currentPlant=GetNativePlantData(plant);const auto* currentZombie=GetNativeSourceZombieData(target);
    if(!currentPlant||!currentZombie||currentPlant->kind!=plantKind||currentPlant->instanceToken!=plantToken||
       currentZombie->kind!=zombieKind||currentZombie->instanceToken!=zombieToken)return true;
    if(policy.coldLevelsAfterDamage)AddNativeColdLevel(target,policy.coldLevelsAfterDamage);
    if(policy.addPoisonAfterDamage)AddNativePoisonLevel41(target);
    return true;
}
}
bool ApplyNativeFumeAreaDamage(Plant* plant, int damage, unsigned int flags)
{
    const auto* data=GetNativePlantData(plant);
    const auto* profile=data ? FindFusionFumeProfile(data->kind) : nullptr;
    if (!profile) return false;
    if (!HostPlant(plant)) return true;
    if(FusionUsesSource41Plant(data->kind)&&!GetNativeSourceAttackDamage41(plant,damage))return true;
    if(!FusionUsesSource41Plant(data->kind)&&data->kind==1159){damage=40;flags=2U;}
    if(!FusionUsesSource41Plant(data->kind)&&data->kind==1160)damage=80;
    FusionFumeHitPolicy41 sourcePolicy;const bool sourceHit=TryGetFusionFumeHitPolicy41(data->kind,sourcePolicy,FusionUsesSource41Plant(data->kind));
    float px = 0, py = 0;
    if (!GetNativeBasePlantGroundAnchor(plant, px, py)) return true;
    std::vector<ZombieID> targets;
    Zombie* zombie = nullptr;
    while (plant->mBoard->IterateZombies(zombie))
    {
        float x = 0, y = 0;
        if(sourceHit)
        {
            // GetZombiesByRow8885C0 + ordinary SearchUniqueZombie4D2790:
            // no projectile-only flying/head/collider/capture predicate.
            if(zombie->mDead||zombie->mNetGhost||!GetNativeSourceZombieData(zombie)||
               !zombie->GetShadowCenter(x,y))continue;
            if(FusionFumeOrdinaryTarget41(GetNativeFusionZombieStatus(zombie),zombie->mRow==plant->mRow,
                zombie->mMindControlled,x-px,7*kFusionBasePixelsX))targets.push_back(plant->mBoard->ZombieGetID(zombie));
        }
        else
        {
            if (!NormalZombie(zombie) || !GetNativeBaseZombieGroundAnchor(zombie, x, y)) continue;
            if (FusionFumeCanHit(GetNativeFusionZombieStatus(zombie), zombie->mRow == plant->mRow,
                zombie->mMindControlled, !zombie->mHasHead || zombie->IsDeadOrDying(), x - px)) targets.push_back(plant->mBoard->ZombieGetID(zombie));
        }
    }
    const auto plantUid=plant->mBoard->mPlants.DataArrayGetID(plant);auto* app=plant->mApp;auto* board=plant->mBoard;
    const auto serial=GetNativeContextLifetimeSerial41(board);const auto parentKind=data->kind;const auto parentToken=data->instanceToken;
    const auto parentCurrent=[&](){
        if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||
            board->mPlants.DataArrayTryToGet(plantUid)!=plant)return false;
        const auto* current=GetNativePlantData(plant);
        return current&&current->kind==parentKind&&current->instanceToken==parentToken;
    };
    bool sourceAttacked=false;
    for (auto it = targets.rbegin(); it != targets.rend(); ++it)
        if (auto* target = board->ZombieTryToGet(*it))
        {
            if(sourceHit){FusionFumeHitPolicy41 policy;int amount=0;if(!PrepareSourceFumeHit41(plant,target,policy,amount))continue;}
            if (profile->hypnotize)
            {
                const auto* source=GetNativeSourceZombieData(target);
                const auto* colors=GetNativeZombieActionData(target);
                float threshold=0;
                if (!TryGetFusionHypnoFumeThreshold(source?source->health:static_cast<float>(target->mBodyHealth),
                    target->mBodyMaxHealth,target->mHelmHealth,target->mHelmMaxHealth,colors?colors->colorMask:0,threshold)) continue;
                const float draw=RandRangeFloat(0,1);
                LawnNet::NetTrace("Fusion native HypnoFume id=%u target=%u threshold=%.9g draw=%.9g",plant->mNetId,target->mNetId,threshold,draw);
                if (draw>=threshold)
                {
                    if(!sourceHit){target->StopEating();target->StartMindControlled();target->TrySpawnLevelAward();continue;}
                    const auto targetUid=board->mZombies.DataArrayGetID(target);
                    const auto* before=GetNativeSourceZombieData(target);
                    if(!before)continue;
                    const auto targetKind=before->kind;const auto targetToken=before->instanceToken;
                    target->StopEating();target->StartMindControlled();sourceAttacked=true;
                    if(!parentCurrent())return true;
                    auto* currentTarget=board->mZombies.DataArrayTryToGet(targetUid);
                    const auto* after=currentTarget?GetNativeSourceZombieData(currentTarget):nullptr;
                    if(currentTarget==target&&after&&after->kind==targetKind&&after->instanceToken==targetToken)
                        currentTarget->TrySpawnLevelAward();
                    if(!parentCurrent())return true;
                    continue;
                }
            }
            if(sourceHit)
            {
                sourceAttacked=CommitSourceFumeHit41(plant,target)||sourceAttacked;
                if(!parentCurrent())return true;
                continue;
            }
            const FusionColdDamageContext cold{0,FusionColdDamageDelivery::IceAll};
            const int delivered=data->kind==1159&&target->mHelmType!=HELMTYPE_NONE?damage*3:damage;
            if(data->kind==1160)ApplyNativeSourceRealDamage(target,delivered);
            else target->TakeDamage(delivered, flags,profile->coldLevelsAfterDamage ? &cold : nullptr);
            if (profile->coldLevelsAfterDamage) AddNativeColdLevel(target,profile->coldLevelsAfterDamage);
            plant->mApp->PlayFoley(FOLEY_SPLAT);
        }
    // Source AttackZombie plays one impact sound after the reverse victim
    // loop, including a successful Hypno branch, rather than once per victim.
    if(sourceHit&&sourceAttacked&&parentCurrent())
        LawnNet::NetPlaySourceSound284(app,static_cast<uint16_t>(RandRangeInt(0,2)),.5f,1.f);
    return true;
}

bool FireNativePeaChomper(Plant* plant)
{
    const auto* data=GetNativePlantData(plant);if(!data||data->kind!=1011)return false;
    if(HostPlant(plant))
    {
        const bool source41=SourceChomper41(plant);
        if(LaunchNativeChomperBlock(plant,source41?4:static_cast<uint16_t>(RandRangeInt(4,5)))&&source41)
            LawnNet::NetPlaySourceSound284(plant->mApp,static_cast<uint16_t>(RandRangeInt(3,4)),.5f,1.f);
    }
    return true;
}

namespace
{
struct SourcePuffOps41
{
    LawnApp* app; Board* board; uint64_t serial; uint32_t epoch,uid,zuid; uint16_t id,zid;
    bool hadTarget,ready=false; int damage,report,row; float x,y;
    SourcePuffOps41(Projectile* p,Zombie* z):app(p->mApp),board(p->mBoard),serial(GetNativeContextLifetimeSerial41(board)),
        epoch(GetNativeContext(board)->epoch),uid(board->mProjectiles.DataArrayGetID(p)),zuid(z?board->mZombies.DataArrayGetID(z):0),
        id(p->mNetId),zid(z?z->mNetId:0),hadTarget(z!=nullptr),damage(GetNativeProjectileData(p)->damage),
        report(GetNativeProjectileData(p)->sourceFromType41),row(p->mRow),x(p->mPosX+20),y(p->mPosY+p->mPosZ+20){}
    bool Same()const {const auto* c=app&&app->mBoard==board&&serial&&GetNativeContextLifetimeSerial41(board)==serial?GetNativeContext(board):nullptr;return c&&c->epoch==epoch;}
    Projectile* P()const {if(!Same())return nullptr;auto* p=board->mProjectiles.DataArrayTryToGet(uid);return p&&p->mNetId==id&&!p->mDead?p:nullptr;}
    Zombie* Z(bool retiring=false)const {if(!Same()||!zuid)return nullptr;auto* z=board->mZombies.DataArrayTryToGet(zuid);return z&&z->mNetId==zid&&(retiring||!z->mDead)?z:nullptr;}
    bool Source41Origin()const {return Same();}
    bool LiveFullUid()const {auto* p=P();return p&&!app->NetIsClient()&&!p->mNetGhost&&!board->mPaused&&CanApplyNativeFusionGameplay(board);}
    bool BindingsReady()const {return ready&&LiveFullUid();}
    int CapturedDamage()const {return damage;} int CapturedReportType()const {return report;}
    bool Preflight()
    {
        if(!LiveFullUid()||!PrepareNativeSourcePuff41Resources(board)||!std::isfinite(x)||!std::isfinite(y))return false;
        if(hadTarget)
        {
            auto* z=Z();FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan sound;const auto* source=GetNativeSourceZombieData(z);
            if(!source||!CanApplyNativeSourceProjectileDamage41(P(),z,0,damage,report,false)||
               !QueryNativeSource41ArmorFacts(z,facts)||!TryPlanGarlic177ImpactSound41(source->kind,facts,sound))return false;
        }
        ready=true;return true;
    }
    void Damage(int raw,int type,int from,bool fix) {if(LiveFullUid())if(auto* z=Z())(void)ApplyNativeSourceProjectileDamage41(P(),z,type,raw,from,fix);}
    void SourceEffect(int source) {if(Same()&&ready&&!app->NetIsClient())SpawnNativeSourceEffect269(board,uint16_t(source),x,y,Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,1),true);}
    void SourceImpactSound()
    {
        if(!Same()||!ready)return;FusionSource41ImpactSoundPlan plan;
        if(hadTarget)
        {
            auto* z=Z(true);const auto* source=GetNativeSourceZombieData(z);FusionSource41ArmorFacts facts;
            if(!source||!QueryNativeSource41ArmorFacts(z,facts)||!TryPlanGarlic177ImpactSound41(source->kind,facts,plan))return;
        }
        else {plan.groups=1;plan.first[0]=0;plan.count[0]=3;}
        for(uint8_t i=0;i<plan.groups;++i)LawnNet::NetPlaySourceSound284(app,uint16_t(plan.first[i]+Sexy::Rand(plan.count[i])),.5f,1.f);
    }
    void RetireFullUid() {if(auto* p=P())p->Die();}
};
}
bool IsNativeSourcePuff41Projectile(const Projectile* p)
{
    const auto* d=GetNativeProjectileData(p);
    return p&&d&&d->sourceRevision41&&(d->kind==9||d->kind==155)&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
}
bool PrepareNativeSourcePuff41Resources(Board* board)
{
    if(!board||!NativeSourceDamage41WorldSupported(board)||!EnsureNativeSourceEffect269(board,17))return false;
    for(uint16_t id:{0,1,2,12,13,14,15})if(!LawnNet::NetSourceSound284Ready(board->mApp,id))return false;
    return true;
}
bool ApplyNativeSourcePuff41Impact(Projectile* p,Zombie* z)
{
    const auto* d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->kind!=9)return false;
    if(!IsNativeSourcePuff41Projectile(p)||p->mDead||d->hitLatched||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||
       !GetNativeContext(p->mBoard)||p->mBoard->mPaused||!CanApplyNativeFusionGameplay(p->mBoard))return true;
    if(z&&(z->mBoard!=p->mBoard||z->mDead))return true;
    SourcePuffOps41 ops(p,z);if(!ops.Preflight())return true;
    GetNativeProjectileData(p)->hitLatched=true;
    if(z)(void)LawnFusionGenerated41::Projectile9Hit(ops);else(void)LawnFusionGenerated41::Projectile9Land(ops);
    return true;
}
bool HandleNativeSourcePuff41Collision(Projectile* p)
{
    const auto* d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->kind!=9)return false;
    if(!IsNativeSourcePuff41Projectile(p)||p->mDead||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||
       p->mBoard->mPaused||!CanApplyNativeFusionGameplay(p->mBoard))return true;
    if(NativePuffProjectileExpired(p)){p->Die();return true;}
    GeneratedKernel41Rect box;
    if(!TrySourcePuff41Rect(p->mPosX+20,p->mPosY+p->mPosZ+20,kFusionBasePixelsX,GetNativeFusionPixelsY(p->mBoard),box))return true;
    Zombie* z=nullptr;Zombie* first=nullptr;
    while(p->mBoard->IterateZombies(z))
    {
        const auto* s=GetNativeSourceZombieData(z);
        if(!s||z->mDead||s->collisionLayer41!=MiasmaSourceLayer41::Zombie||
           !GeneratedKernel41Target(s->kind,GetNativeFusionZombieStatus(z),z->mRow-p->mRow,z->mMindControlled,GetNativeFusionZombieHealth(z)>0))continue;
        std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool active=false;
        if(!QueryNativeMiasmaRootCollider41(z,points,count,active)||!active||!GeneratedKernel41Touches(box,std::span<const MiasmaPoint41>(points.data(),count)))continue;
        if(!first||z->mPosX<first->mPosX)first=z;
    }
    if(first)(void)ApplyNativeSourcePuff41Impact(p,first);
    return true;
}

bool IsNativePuffProjectile(const Projectile* projectile)
{
    const auto* data = GetNativeProjectileData(projectile);
    return data && data->kind == 9 && (data->sourceRevision41?IsNativeSourcePuff41Projectile(projectile):NativeProjectileValidationDamage369(*data) == 20) && data->sunOnHit == 0 &&
        projectile->mProjectileType == PROJECTILE_PUFF && projectile->mMotionType == MOTION_PUFF;
}
void CreateNativePuffProjectile(Plant* plant, Projectile* projectile)
{
    const auto* source=GetNativePlantData(plant);
    if (!HostPlant(plant) || !source || (source->kind!=6&&source->kind!=19&&!(FusionUsesSource41Plant(source->kind)&&FusionSource41SmallPuffPlant(source->kind))) || !projectile) return;
    NativeProjectileData data; data.kind = 9;
    if(FusionUsesSource41Plant(source->kind)&&!GetNativeSourceAttackDamage41(plant,data.damage)){projectile->Die();return;}
    if(FusionUsesSource41Plant(source->kind)&&!PrepareNativeProjectileSource41(data,source->kind,1)){projectile->Die();return;}
    // The factory hook runs before Plant::Fire assigns Puff motion. Initialize
    // the real body before attachment validates its source metadata.
    projectile->mMotionType = MOTION_PUFF;
    projectile->mVelX = kFusionPuffPixelsPerTick;
    projectile->mVelY = projectile->mVelZ = projectile->mAccZ = 0;
    if (!AttachNativeTravelProjectile369(plant,projectile,data)) { projectile->Die(); return; }
    // Preserve real native Puff muzzle/FX/art. The native40x40 logical centre
    // is still (posX+20,posY+posZ+20).
    if (FusionUsesSource41Plant(source->kind))
    {
        float x=0,y=0;
        if (!GetNativeSourcePlantNodePoint(plant,FindFusionSource41ShooterTimingProfile(source->kind)->muzzleNodePath,x,y)) { projectile->Die(); return; }
        projectile->mPosX=x+float(.1*kFusionBasePixelsX)-20; projectile->mPosY=y-20;
        projectile->mPosZ=0; projectile->mShadowY=y;
        projectile->mX=int(projectile->mPosX); projectile->mY=int(projectile->mPosY);
    }
    else if(source->kind==19)
    {
        // Actual SeaShroom prefab is SmallPuff with its own muzzle/controller.
        float x=0,y=0;
        if(plant->GetShadowCenter(x,y))
        {
            projectile->mPosX=x+float(.40775*kFusionBasePixelsX)-20;
            projectile->mPosY=y-float(.15325*kFusionBasePixelsY)-20;
            projectile->mPosZ=0;projectile->mShadowY=projectile->mPosY+20;
            projectile->mX=int(projectile->mPosX);projectile->mY=int(projectile->mPosY);
        }
    }
    if(NativeStandardShooter41UsesSourceSound(plant)&&!PlayNativeStandardShooter41ShotSound(plant))projectile->Die();
}
bool GetNativePuffProjectileRect(const Projectile* projectile, Sexy::Rect& rect)
{
    if (!IsNativePuffProjectile(projectile)) return false;
    if(GetNativeProjectileData(projectile)->sourceRevision41)return GetNativeSource41ProjectileRect(projectile,rect);
    FusionBaseRect bounds;
    if (!TryMakeFusionPuffRect(projectile->mPosX + 20, projectile->mPosY + projectile->mPosZ + 20, bounds))
    { rect = Sexy::Rect(0,0,0,0); return true; }
    const int x = static_cast<int>(std::floor(bounds.x)), y = static_cast<int>(std::floor(bounds.y));
    rect = Sexy::Rect(x, y, static_cast<int>(std::ceil(bounds.x + bounds.width)) - x,
        static_cast<int>(std::ceil(bounds.y + bounds.height)) - y);
    return true;
}
bool NativePuffProjectileCanHit(const Projectile* projectile, Zombie* zombie)
{
    if(IsNativeSourcePuff41Projectile(projectile))
    {
        const auto* d=GetNativeSourceZombieData(zombie);
        return d&&zombie->mBoard==projectile->mBoard&&!zombie->mDead&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&
            GeneratedKernel41Target(d->kind,GetNativeFusionZombieStatus(zombie),zombie->mRow-projectile->mRow,zombie->mMindControlled,GetNativeFusionZombieHealth(zombie)>0);
    }
    return IsNativePuffProjectile(projectile) && !projectile->mNetGhost && projectile->mApp && !projectile->mApp->NetIsClient() &&
        NormalZombie(zombie) && FusionCherryProjectileCanHit(zombie->IsDeadOrDying() ? 1 : 0,
            zombie->mRow == projectile->mRow, zombie->mMindControlled, static_cast<float>(zombie->mBodyHealth));
}
bool NativePuffProjectileExpired(const Projectile* projectile)
{
    if ((!IsNativePuffProjectile(projectile)&&!IsNativeSourcePuff41Projectile(projectile)) || projectile->mNetGhost || !projectile->mBoard ||
        !projectile->mApp || projectile->mApp->NetIsClient()) return false;
    const auto* source=GetNativeProjectileData(projectile);
    if(source->sourceRevision41)
    {
        float seconds=0;bool expired=false;
        if(!SampleNativeProjectileSourceExist41(projectile,seconds)||
           !LawnFusionGenerated41::TrySourceBaseLifetime41(source->sourceMovingWay41,seconds,expired)||expired)return true;
    }
    else if (FusionPuffLifetimeExpired(projectile->mProjectileAge)) return true;
    Board* board = projectile->mBoard;
    const double x = (projectile->mPosX + 20 - board->GetCellCenterX(0,0)) / kFusionBasePixelsX - 4.8;
    const double py=source->sourceRevision41?GetNativeFusionPixelsY(board):kFusionBasePixelsY;
    const double y = 2.3 - (projectile->mPosY + projectile->mPosZ + 20 - (board->GridToPixelY(0,0) + 50)) / py;
    return FusionCherryProjectileExpired(x, y, projectile->mProjectileAge, -10,
        1.35 * (board->GetColumnCount() - 1) - 4.8 + 1.85,
        source->sourceRevision41?2.3-(board->GridToPixelY(0,GetNativeFusionRowCount(board)-1)-board->GridToPixelY(0,0))/py-.6:2.3-1.67*(kNativeFusionRows-1)-.6,6.5);
}
}
