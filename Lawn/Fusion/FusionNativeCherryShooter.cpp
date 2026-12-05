#include "FusionNativeAdventure273.h"
#include "FusionNativeEffects269.h"
#include "FusionSourceBamboo41Rules.h"
#include "FusionNativeRemainingPlants269.h"
#include "FusionSpruce41Rules.h"
#include "FusionAdventureResult41Rules.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeZombies.h"
#include "FusionSource41ArmorFacts.h"
#include "../Net/NetPresentation.h"
#include "FusionNativeVisual.h"
#include "FusionBasePlantRules.h"
#include "FusionGeneratedKernel41Rules.h"
#include "FusionNativeProjectileBuff369.h"
#include "FusionNativeCherryShooter.h"
#include "FusionNativeGarlic.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionCherryShooterRules.h"
#include "FusionStraightProjectileRules.h"
#include "FusionSplitShooterRules.h"
#include "FusionColdRules.h"
#include "FusionFireRules.h"
#include "FusionNative.h"
#include "FusionNativeMorePlants269Backend.h"
#include "FusionNativeShooterTiming.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include <cmath>
#include <cstdlib>

namespace LawnFusion
{
namespace
{
bool HostPlant(Plant* plant)
{
    return plant && plant->mApp && !plant->mApp->NetIsClient() && !plant->mNetGhost &&
        !plant->mDead && IsNativeTimedPeaShooter(plant);
}

double SourceProjectileX(const Projectile* projectile, float centerX)
{
    return (centerX-projectile->mBoard->GetCellCenterX(0,0))/(72.0/1.35)-4.8;
}
}

bool NativeStandardShooter41UsesSourceSound(const Plant* plant)
{
    const auto* data=GetNativePlantData(plant);
    return data&&FusionUsesSource41Plant(data->kind)&&FusionStandardShooter41Kind(data->kind);
}
bool PlayNativeStandardShooter41ShotSound(Plant* plant)
{
    if(!NativeStandardShooter41UsesSourceSound(plant)||plant->mDead||plant->mNetGhost||
       !plant->mApp||plant->mApp->NetIsClient())return false;
    const auto kind=GetNativePlantData(plant)->kind;
    uint16_t low=0,high=0;
    if(!TryGetFusionStandardShooter41Sound(kind,0,low)||!TryGetFusionStandardShooter41Sound(kind,1,high)||
       !LawnNet::NetSourceSound284Ready(plant->mApp,low)||!LawnNet::NetSourceSound284Ready(plant->mApp,high))return false;
    const auto sound=low==high?low:static_cast<uint16_t>(low+Sexy::Rand(2));
    return LawnNet::NetPlaySourceSound284(plant->mApp,sound,.5f,1.f);
}
bool IsNativeCherryShooter(const Plant* plant)
{
    const auto* data = GetNativePlantData(plant);
    return data && data->kind == 1001;
}

bool IsNativeCherryProjectile(const Projectile* projectile)
{
    const auto* data = GetNativeProjectileData(projectile);
    return data && data->kind == 1 && (data->sourceCapturedAttack41?NativeProjectileMetadataValid(*data,projectile->mProjectileType,projectile->mMotionType):FusionStraightProjectileMetadataValid(1,PROJECTILE_PEA,NativeProjectileValidationDamage369(*data),0)) &&
        data->sunOnHit == 0 && projectile->mProjectileType == PROJECTILE_PEA;
}

bool IsNativeTimedPeaShooter(const Plant* plant)
{
    const auto* data = GetNativePlantData(plant);
    const auto* profile = data ? FindFusionShooterTimingProfile(data->kind) : nullptr;
    return profile && (profile->projectileKind == 2 || FindFusionStraightProjectileProfile(profile->projectileKind) ||
        (data->kind==1000 && FusionUsesSource41Plant(1000))) &&
        GetNativeSeedForPlant(data->kind) == SEED_PEASHOOTER;
}

bool IsNativeTimedPeaProjectile(const Projectile* projectile)
{
    const auto* data = GetNativeProjectileData(projectile);
    if(data&&data->sourceRevision41&&data->kind==0&&data->sourceFromType41==1435&&data->sourceMovingWay41==2)
        return NativeProjectileMetadataValid(*data,projectile->mProjectileType,projectile->mMotionType);
    if(data&&data->sourceRevision41&&(data->kind==206||data->kind==153||data->kind==154))return NativeProjectileMetadataValid(*data,projectile->mProjectileType,projectile->mMotionType);
    if(data&&data->kind==15&&data->sourceShootByZombie41&&NativeDay273ProjectileMetadataValid(*data,projectile->mProjectileType,projectile->mMotionType))return true;
    if(data&&data->sourceCapturedAttack41&&FindFusionStraightProjectileProfile(data->kind))return NativeProjectileMetadataValid(*data,projectile->mProjectileType,projectile->mMotionType);
    if(data&&NativeSource1425ProjectileMetadata41(*data,projectile->mProjectileType,projectile->mMotionType))return true;
    if(data&&data->sourceRevision41&&data->kind==127)
        return NativeProjectileMetadataValid(*data,projectile->mProjectileType,projectile->mMotionType);
    if(data&&FusionSource41SharedProjectile(data->kind))
        return NativeProjectileMetadataValid(*data,projectile->mProjectileType,projectile->mMotionType);
    return data && FindFusionStraightProjectileProfile(data->kind) &&
        (IsNativeMore269Projectile(projectile)||FusionFireProjectileMetadataValid(data->kind,NativeProjectileValidationDamage369(*data),data->sunOnHit,data->fireState,
            data->lastTorchId,data->lastTorchToken,projectile->mProjectileType,data->kind == 0 && data->effectVariant == 1)) &&
        FusionSplitProjectilePhaseValid(data->kind,data->specialType,projectile->mMotionType);
}

bool IsNativeSplitShooter(const Plant* plant)
{
    const auto* data = GetNativePlantData(plant);
    return data && IsNativeTimedPeaShooter(plant) && !GetFusionSplitEmissionSpecs(data->kind).empty();
}

Zombie* FindNativeSplitShooterTarget(Plant* plant, int row)
{
    if (!HostPlant(plant) || !IsNativeSplitShooter(plant) || row != plant->mRow) return nullptr;
    const double vision = 1.35*(plant->mBoard->GetColumnCount()-1)-4.8+1.85;
    Zombie* zombie = nullptr;
    while (plant->mBoard->IterateZombies(zombie))
    {
        if (!IsNativeFusionGroundZombie(zombie) || zombie->mDead || zombie->IsDeadOrDying() || zombie->IsFlying()) continue;
        float x = 0.0f, y = 0.0f;
        if (!zombie->GetShadowCenter(x,y)) continue;
        const double sourceX = (x-plant->mBoard->GetCellCenterX(0,0))/(72.0/1.35)-4.8;
        if (FusionSplitShooterCanTarget(GetNativeFusionZombieStatus(zombie), zombie->mRow == row, zombie->mMindControlled,
            static_cast<float>(zombie->mBodyHealth), sourceX, vision)) return zombie;
    }
    return nullptr;
}

void InitializeNativeCherryShooter(Plant* plant)
{
    if (!HostPlant(plant)) return;
    auto* data = GetNativePlantData(plant);
    if(data->kind==36&&!NativeSpruce41WorldSupported(plant->mBoard))return;
    const auto* definition = FusionFindPlant(data->kind);
    if (!definition || !definition->hasStats || definition->maxHealth <= 0) return;
    plant->mPlantHealth = plant->mPlantMaxHealth = definition->maxHealth;
    if (!InitializeNativeShooterTiming(plant, *FindFusionShooterTimingProfile(data->kind), false)) return;
    // Shared4.1 Awake initializes the native15s AttributeCountdown.
    if(NativePlantHasSourceAbilityCooldown41(data->kind))plant->mStateCountdown=1500;
    if(!InitializeNativeSourceFreePeaTap41Clock(plant)){plant->Die(255);return;}
    LawnNet::NetTrace("Fusion native CherryShooter init id=%u health=%d launch=%d animationSpeed=%.9g",
        plant->mNetId, plant->mPlantMaxHealth, plant->mLaunchCounter, data->animationSpeed);
}

bool ResetNativeCherryLaunchCounter(Plant* plant)
{
    if (!HostPlant(plant)) return false;
    return ResetNativeShooterLaunchCounter(plant, *FindFusionShooterTimingProfile(GetNativePlantData(plant)->kind));
}

void BeginNativeCherryShot(Plant* plant)
{
    if (!HostPlant(plant)) return;
    auto* data = GetNativePlantData(plant);
    if (!BeginNativeShooterShot(plant, *FindFusionShooterTimingProfile(data->kind))) return;
    LawnNet::NetTrace("Fusion native CherryShooter trigger id=%u shootCounter=%d animationSpeed=%.9g",
        plant->mNetId, plant->mShootingCounter, data->animationSpeed);
}

void UpdateNativeCherryShooterPhase(Plant* plant)
{
    if (!HostPlant(plant)) return;
    UpdateNativeShooterPhase(plant, *FindFusionShooterTimingProfile(GetNativePlantData(plant)->kind));
}

bool GetNativeCherryShooterGroundAnchor(Plant* plant, float& x, float& y)
{
    return plant && plant->mBoard && IsNativeTimedPeaShooter(plant) && plant->GetShadowCenter(x, y);
}

bool GetNativeCherryProjectileCenter(const Projectile* projectile, float& x, float& y)
{
    if (!IsNativeCherryProjectile(projectile)) return false;
    return GetNativeTimedPeaProjectileCenter(projectile, x, y);
}

bool GetNativeTimedPeaProjectileCenter(const Projectile* projectile, float& x, float& y)
{
    if (!IsNativeTimedPeaProjectile(projectile)) return false;
    x = projectile->mPosX+kFusionCherryProjectileCenterOffset;
    y = projectile->mPosY+projectile->mPosZ+kFusionCherryProjectileCenterOffset;
    return std::isfinite(x) && std::isfinite(y);
}

void CreateNativeCherryProjectile(Plant* source, Projectile* projectile)
{
    if (!source || !GetNativePlantData(source)) return;
    const auto* profile = FindFusionShooterTimingProfile(GetNativePlantData(source)->kind);
    if (profile && profile->projectileKind == 1) CreateNativeTimedPeaProjectile(source, projectile);
}

void CreateNativeTimedPeaProjectile(Plant* source, Projectile* projectile, const FusionSplitEmissionSpec* emission)
{
    if (!HostPlant(source) || !projectile || projectile->mNetGhost || projectile->mBoard != source->mBoard) return;
    const uint16_t plantKind = GetNativePlantData(source)->kind;
    const auto* profile = FindFusionShooterTimingProfile(plantKind);
    const bool split = !GetFusionSplitEmissionSpecs(plantKind).empty();
    if ((split && (!emission || !FusionSplitEmissionValid(plantKind,*emission))) || (!split && emission))
    { projectile->Die(); return; }
    const uint16_t payloadKind = (plantKind==1105||plantKind==1107)&&FusionUsesSource41Plant(plantKind)?NativeRemaining269SnowGatlingPayload(source):emission ? emission->projectileKind :
        (plantKind==1034||plantKind==1105||plantKind==1107) && FusionUsesSource41Plant(plantKind) ? NativeRemaining269SnowGatlingPayload(source) : profile->projectileKind;
    const auto* payload = FindFusionStraightProjectileProfile(payloadKind);
    if (!payload) return;
    const auto* definition = FusionFindPlant(GetNativePlantData(source)->kind);
    const bool source41=FusionUsesSource41Plant(plantKind);
    if(plantKind==36&&!NativeSpruce41WorldSupported(source->mBoard)){projectile->Die();return;}
    int damage=payload->damage;
    if(source41&&payloadKind!=127&&!GetNativeSourceAttackDamage41(source,damage)){projectile->Die();return;}
    if (!definition || !definition->hasStats || (!source41 && definition->damage!=payload->damage) ||
        !FusionStraightProjectileMetadataValid(payloadKind,payload->nativeType,source41?payload->damage:damage,0))
    { projectile->Die(); return; }
    NativeProjectileData data;
    data.kind = payloadKind;
    data.damage = damage;
    data.sunOnHit = 0;
    data.specialType = emission ? emission->specialType : 0;
    if(source41&&!PrepareNativeProjectileSource41(data,emission&&!emission->sourceReportsPlant?-1:int(plantKind),data.specialType==1?7:0)){projectile->Die();return;}
    float groundX = 0.0f, groundY = 0.0f;
    projectile->mMotionType = data.specialType == 1 ? MOTION_BACKWARDS : MOTION_STRAIGHT;
    if (!GetNativeCherryShooterGroundAnchor(source, groundX, groundY) ||
        !AttachNativeTravelProjectile369(source,projectile,data))
    {
        projectile->Die();
        return;
    }
    // Nominal source clip-key muzzle aligned to the real native ground anchor.
    // Additive/blended Unity live-transform parity is not implied by this art
    // adaptation.60 is art scale; physical velocity uses72/1.35.
    float muzzleX = .514f, muzzleY = .6003f;
    if (emission) { muzzleX = emission->muzzleX; muzzleY = emission->muzzleY; }
    else if (!source41 && FindFusionColdProjectileProfile(data.kind) && !TryGetFusionColdMuzzle(plantKind,muzzleX,muzzleY))
    { projectile->Die(); return; }
    else if (!source41 && data.kind == 10 && !TryGetFusionPuffPeaMuzzle(plantKind, muzzleX, muzzleY))
    { projectile->Die(); return; }
    float centerX = groundX+muzzleX*60.0f;
    float centerY = groundY-muzzleY*60.0f;
    if (source41)
    {
        const char* node=emission&&emission->sourceMuzzleNodePath ? emission->sourceMuzzleNodePath : profile->muzzleNodePath;
        if (!GetNativeSourcePlantNodePoint(source,node,centerX,centerY)) { projectile->Die(); return; }
        centerX+=profile->muzzleOffsetX*float(kFusionBasePixelsX);
    }
    projectile->mPosX = centerX-kFusionCherryProjectileCenterOffset;
    projectile->mPosY = centerY-kFusionCherryProjectileCenterOffset;
    projectile->mPosZ = 0.0f;
    projectile->mX = static_cast<int>(projectile->mPosX);
    projectile->mY = static_cast<int>(projectile->mPosY);
    projectile->mShadowY = groundY;
    projectile->mVelX = data.specialType == 1 ? -payload->pixelsPerTick : payload->pixelsPerTick;
    projectile->mVelY = projectile->mVelZ = projectile->mAccZ = 0.0f;
    if((!emission||emission->sourcePlaySound)&&NativeStandardShooter41UsesSourceSound(source)&&!PlayNativeStandardShooter41ShotSound(source))
    {projectile->Die();return;}
    if(plantKind==36)
    {
        projectile->mNumPierced=0; // Actual source hitCount, host-only, never a visual/FNS fact.
        LawnNet::NetPlaySourceSound284(source->mApp,uint16_t(3+Sexy::Rand(2)),.5f,1.f);
    }
    LawnNet::NetTrace("Fusion native CherryShooter projectile plant=%u id=%u kind=%u damage=%d sun=0 center=%.3f,%.3f vx=%.3f shootCounter=%d special=%u event=%d",
        source->mNetId, projectile->mNetId, data.kind, data.damage, centerX, centerY, projectile->mVelX, source->mShootingCounter,
        data.specialType, emission ? static_cast<int>(emission->eventIndex) : -1);
}

bool UpdateNativeTimedPeaProjectileMotion(Projectile* projectile)
{
    if (!IsNativeTimedPeaProjectile(projectile)) return false;
    if (projectile->mNetGhost || !projectile->mApp || projectile->mApp->NetIsClient()) return true;
    auto* data = GetNativeProjectileData(projectile);
    const auto* profile = FindFusionStraightProjectileProfile(data->kind);
    if (data->fireState && data->specialType == 0)
    {
        // Heating keeps the existing trajectory, including the native base Pea.
        projectile->mPosX += projectile->mVelX;
        return true;
    }
    // Match source FixedUpdate order at native100Hz: old way sets velocity,
    // current position may turn the phase, then that old velocity integrates.
    // No clamp, age reset or immediate positive-velocity refresh on the turn.
    projectile->mVelX = projectile->mMotionType == MOTION_BACKWARDS ? -profile->pixelsPerTick : profile->pixelsPerTick;
    float x = 0.0f, y = 0.0f;
    uint8_t next = data->specialType;
    if (!GetNativeTimedPeaProjectileCenter(projectile,x,y) ||
        !TryAdvanceFusionSplitProjectilePhase(SourceProjectileX(projectile,x),-10.0,data->specialType,next))
    { projectile->Die(); return true; }
    if (next != data->specialType)
    {
        if(data->sourceRevision41&&!ChangeNativeProjectileSourceMovingWay41(projectile,0)){projectile->Die();return true;}
        data->specialType = next;
        projectile->mMotionType = MOTION_STRAIGHT;
        data->lastTorchId = 0;
        data->lastTorchToken = 0;
        projectile->SyncFireballPresentationDirection();
        LawnNet::NetTrace("Fusion native Split projectile turn id=%u kind=%u x=%.3f age=%d vx=%.3f special=2",
            projectile->mNetId,data->kind,x,projectile->mProjectileAge,projectile->mVelX);
    }
    projectile->mPosX += projectile->mVelX;
    return true;
}

bool TryGetNativeTimedPeaDamageFlags(const Projectile* projectile, unsigned int& flags)
{
    const auto* data = GetNativeProjectileData(projectile);
    if (data && data->fireState && IsNativeTimedPeaProjectile(projectile))
    {
        flags = 0U; // FireZombie uses Normal even for a rear Split shot.
        return true;
    }
    return data && IsNativeTimedPeaProjectile(projectile) &&
        TryGetFusionSplitProjectileDamageFlags(data->kind,data->specialType,flags);
}

bool GetNativeCherryProjectileRect(const Projectile* projectile, Sexy::Rect& rect)
{
    if (!IsNativeCherryProjectile(projectile)) return false;
    return GetNativeTimedPeaProjectileRect(projectile, rect);
}

bool GetNativeTimedPeaProjectileRect(const Projectile* projectile, Sexy::Rect& rect)
{
    if (!IsNativeTimedPeaProjectile(projectile)) return false;
    const auto* data = GetNativeProjectileData(projectile);
    if (data->kind == 0 && data->fireState)
    {
        // The flame attachment changes appearance, not the original Pea collider.
        rect = Sexy::Rect(projectile->mX-15,projectile->mY,projectile->mWidth+15,projectile->mHeight);
        return true;
    }
    const auto* profile = FindFusionStraightProjectileProfile(data->kind);
    if (!profile->sourceCollider) return false;
    float x = 0.0f, y = 0.0f;
    FusionStraightProjectileRect bounds;
    if (!GetNativeTimedPeaProjectileCenter(projectile, x, y) || !TryMakeFusionStraightProjectileRect(*profile, x, y, bounds))
    {
        rect = Sexy::Rect(0,0,0,0);
        return true;
    }
    if(FusionSource41SharedProjectile(data->kind)||data->kind==153||data->kind==154||data->kind==206||data->kind==127)
    {
        const double ratio=GetNativeFusionPixelsY(projectile->mBoard)/kFusionBasePixelsY;
        bounds.y=y+(bounds.y-y)*ratio;bounds.height*=ratio;
    }
    const int left = static_cast<int>(std::floor(bounds.x)), top = static_cast<int>(std::floor(bounds.y));
    rect = Sexy::Rect(left, top, static_cast<int>(std::ceil(bounds.x+bounds.width))-left,
        static_cast<int>(std::ceil(bounds.y+bounds.height))-top);
    return true;
}

bool NativeCherryProjectileCanHit(const Projectile* projectile, Zombie* zombie)
{
    return IsNativeCherryProjectile(projectile) && NativeTimedPeaProjectileCanHit(projectile, zombie);
}

bool NativeTimedPeaProjectileCanHit(const Projectile* projectile, Zombie* zombie)
{
    if(const auto*d=GetNativeProjectileData(projectile);d&&d->sourceRevision41&&(d->sourceFromType41==1165||d->sourceFromType41==1168)&&d->sourceMovingWay41==16){const auto*s=GetNativeSourceZombieData(zombie);return IsNativeTimedPeaProjectile(projectile)&&s&&zombie->mBoard==projectile->mBoard&&!zombie->mDead&&!zombie->mMindControlled&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(zombie));}
    if (!IsNativeTimedPeaProjectile(projectile) || projectile->mNetGhost || !projectile->mApp || projectile->mApp->NetIsClient() ||
        !zombie || zombie->mDead || zombie->mRow != projectile->mRow || zombie->IsDeadOrDying() || zombie->IsFlying() || !IsNativeFusionGroundZombie(zombie)) return false;
    // Supported source ground families. Native dead phases are rejected independently;
    // native IsDeadOrDying is not a conversion to the source status enum.
    return FusionStraightProjectileCanHit(GetNativeFusionZombieStatus(zombie),
        zombie->mRow == projectile->mRow, zombie->mMindControlled, GetNativeFusionZombieHealth(zombie));
}

bool NativeCherryProjectileExpired(const Projectile* projectile)
{
    return IsNativeCherryProjectile(projectile) && NativeTimedPeaProjectileExpired(projectile);
}

bool NativeTimedPeaProjectileExpired(const Projectile* projectile)
{
    if (!IsNativeTimedPeaProjectile(projectile) || projectile->mNetGhost || !projectile->mBoard ||
        !projectile->mApp || projectile->mApp->NetIsClient()) return false;
    float x = 0.0f, y = 0.0f;
    if (!GetNativeTimedPeaProjectileCenter(projectile, x, y)) return true;
    Board* board = projectile->mBoard;
    const double sourceX = SourceProjectileX(projectile,x);
    const bool shared41=FusionSource41SharedProjectile(GetNativeProjectileData(projectile)->kind)||GetNativeProjectileData(projectile)->kind==153||GetNativeProjectileData(projectile)->kind==154||GetNativeProjectileData(projectile)->kind==206||GetNativeProjectileData(projectile)->kind==127;
    const double sourcePixelsY=shared41?GetNativeFusionPixelsY(projectile->mBoard):100.0/1.67;
    const double sourceY = 2.3-(y-(projectile->mBoard->GridToPixelY(0,0)+50))/sourcePixelsY;
    // Source Board.Awake/SetBoundaries0x180312620/0x18031C5A0; NativeFusion
    // descriptor fixes10x5. Original bullets add+1 in Awake and+1 in MoveDie.
    const double maxX = 1.35*(board->GetColumnCount()-1)-4.8+1.85;
    const double minY = shared41?2.3-(100.0/sourcePixelsY)*(GetNativeFusionRowCount(board)-1)-.6:2.3-1.67*(kNativeFusionRows-1)-0.6;
    return FusionStraightProjectileExpired(*FindFusionStraightProjectileProfile(GetNativeProjectileData(projectile)->kind),
        sourceX, sourceY, projectile->mProjectileAge, -10.0, maxX, minY, 6.5, GetNativeProjectileData(projectile)->specialType);
}

bool IsNativeSpruce41Plant(const Plant* plant)
{const auto* d=GetNativePlantData(plant);return d&&d->kind==36&&FusionUsesSource41Plant(36);}

bool NativeSpruce41WorldSupported(const Board* board)
{
    if(!NativeSourceDamage41WorldSupported(board))return false;
    const auto* c=GetNativeContext(board);bool reward=true;
    // Native immutable mode identity is the exact source LevelType projection.
    return c&&!c->adventureTeardown&&c->adventure.enabled&&c->sourceCampaign41Enabled&&
        FusionCampaign41OrdinaryActorMode(c->sourceCampaign41Key.mode)&&FindFusionCampaign41(c->sourceCampaign41Key)&&
        (c->sourceCampaign41Key.mode==10?!(reward=GetNativeSourceStarMissionResult41(board,62,2)):
         TryFusionAdventureResult41Default(c->sourceCampaign41Key.mode,reward)&&!reward);
}

bool IsNativeSpruce41Projectile(const Projectile* p)
{
    const auto* d=GetNativeProjectileData(p);
    return p&&d&&d->sourceRevision41&&d->kind==127&&
        NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
}

namespace {
struct SpruceContact41
{
    LawnApp* app;Board* board;uint64_t serial;uint32_t epoch,uid,zuid;uint16_t id,zid;int damage,report;
    SpruceContact41(Projectile* p,Zombie* z):app(p->mApp),board(p->mBoard),serial(GetNativeContextLifetimeSerial41(board)),
        epoch(GetNativeContext(board)->epoch),uid(board->mProjectiles.DataArrayGetID(p)),zuid(z?board->mZombies.DataArrayGetID(z):0),
        id(p->mNetId),zid(z?z->mNetId:0),damage(GetNativeProjectileData(p)->damage),report(GetNativeProjectileData(p)->sourceFromType41){}
    bool Same()const {const auto* c=app&&app->mBoard==board&&serial&&GetNativeContextLifetimeSerial41(board)==serial?GetNativeContext(board):nullptr;return c&&c->epoch==epoch;}
    Projectile* P()const {if(!Same())return nullptr;auto* p=board->mProjectiles.DataArrayTryToGet(uid);return p&&p->mNetId==id&&!p->mDead&&IsNativeSpruce41Projectile(p)?p:nullptr;}
    Zombie* Z(bool retired=false)const {if(!Same()||!zuid)return nullptr;auto* z=board->mZombies.DataArrayTryToGet(zuid);return z&&z->mNetId==zid&&(retired||!z->mDead)?z:nullptr;}
    bool Ready()const {auto* p=P();return p&&!p->mNetGhost&&!app->NetIsClient()&&!board->mPaused&&CanApplyNativeFusionGameplay(board)&&NativeSpruce41WorldSupported(board);}
    bool SoundPlan(FusionSource41ImpactSoundPlan& plan)const
    {
        if(!zuid){plan.groups=1;plan.first[0]=0;plan.count[0]=3;return true;}
        auto* z=Z(true);const auto* d=GetNativeSourceZombieData(z);FusionSource41ArmorFacts facts;
        return d&&QueryNativeSource41ArmorFacts(z,facts)&&TryPlanGarlic177ImpactSound41(d->kind,facts,plan);
    }
    void Sound()const
    {
        FusionSource41ImpactSoundPlan plan;if(!Ready()||!SoundPlan(plan))return;
        for(uint8_t i=0;i<plan.groups;++i)LawnNet::NetPlaySourceSound284(app,uint16_t(plan.first[i]+Sexy::Rand(plan.count[i])),.5f,1.f);
    }
};
}

bool ApplyNativeSpruce41Impact(Projectile* p,Zombie* z)
{
    if(!IsNativeSpruce41Projectile(p))return false;
    if(!p->mApp||!p->mBoard||!GetNativeContext(p->mBoard))return true;
    SpruceContact41 call(p,z);if(!call.Ready())return true;
    if(!z){call.Sound();if(auto* live=call.P())live->Die();return true;}
    if(z->mBoard!=p->mBoard||z->mDead)return true;
    const auto* zd=GetNativeSourceZombieData(z);
    if(!zd||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie||
        !Spruce41Target(GetNativeFusionZombieStatus(z),z->mRow-p->mRow,z->mMindControlled,GetNativeFusionZombieHealth(z)>0))return true;
    int next=0;bool retire=false;FusionSource41ImpactSoundPlan sound;
    if(!TrySpruce41AcceptedHit(p->mNumPierced,next,retire)||!call.SoundPlan(sound)||
        !CanApplyNativeSourceProjectileDamage41(p,z,4,call.damage,call.report,false))return true;
    const char* smoke=std::getenv("PVZ_COOP_SMOKE_FUSION_SPRUCE36");
    const bool trace=smoke&&smoke[0]=='1'&&!smoke[1];
    const float before=trace?GetNativeFusionZombieHealth(z):0;
    const uint32_t token=trace?zd->instanceToken:0;
    if(!ApplyNativeSourceProjectileDamage41(p,z,4,call.damage,call.report,false))return true;
    auto* afterTarget=trace?call.Z(true):nullptr;
    const auto* afterData=trace?GetNativeSourceZombieData(afterTarget):nullptr;
    const bool sameTarget=trace&&afterData&&token&&afterData->instanceToken==token;
    const float after=sameTarget?GetNativeFusionZombieHealth(afterTarget):0;
    // Source HitZombie damage precedes shared PlaySound, then CheckZombie returns
    // true and OnTriggerEnter increments hitCount. Re-resolve after each callback.
    call.Sound();if(auto* live=call.P()){
        live->mNumPierced=next;
        if(sameTarget)LawnNet::NetTrace("SMOKE_SPRUCE36_IMPACT role=host projectile=%u projectileUID=%u target=%u token=%u type=4 raw=%d report=%d accepted=%d before=%.9g after=%.9g sameGeneration=1 actualDamageCall=1",call.id,call.uid,call.zid,token,call.damage,call.report,next,before,after);
        if(retire){live->Die();if(trace&&call.Same())LawnNet::NetTrace("SMOKE_SPRUCE36_RETIRE role=host projectile=%u projectileUID=%u accepted=%d cap=2 actualDie=1 gone=%d",call.id,call.uid,next,call.P()?0:1);}
    }
    return true;
}

bool HandleNativeSpruce41Collision(Projectile* p)
{
    if(!IsNativeSpruce41Projectile(p))return false;
    if(p->mDead||!p->mApp||p->mApp->NetIsClient()||p->mNetGhost||!p->mBoard||p->mBoard->mPaused||
        !CanApplyNativeFusionGameplay(p->mBoard)||!NativeSpruce41WorldSupported(p->mBoard))return true;
    GeneratedKernel41Rect box;
    if(!TrySpruce41Box(p->mPosX+20,p->mPosY+p->mPosZ+20,kFusionBasePixelsX,GetNativeFusionPixelsY(p->mBoard),box))return true;
    auto* board=p->mBoard;auto* app=p->mApp;const uint64_t serial=GetNativeContextLifetimeSerial41(board);
    const uint32_t uid=board->mProjectiles.DataArrayGetID(p);if(!serial||!uid)return true;
    Zombie* z=nullptr;
    while(board->IterateZombies(z))
    {
        const auto* zd=GetNativeSourceZombieData(z);
        if(!zd||z->mDead||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
        std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool active=false;
        if(!QueryNativeMiasmaRootCollider41(z,points,count,active)||!active||
            !GeneratedKernel41Touches(box,std::span<const MiasmaPoint41>(points.data(),count)))continue;
        const uint32_t zid=board->mZombies.DataArrayGetID(z);if(!zid)continue;
        // Source IgnoreCollision occurs BEFORE CanHit/health checks. Keep the
        // ignored full-generation set separate from accepted mNumPierced count.
        if(!RememberFusionRollingHit(GetNativeContext(board)->rollingHits,uid,zid))continue;
        (void)ApplyNativeSpruce41Impact(p,z);
        if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial)return true;
        p=board->mProjectiles.DataArrayTryToGet(uid);if(!p||p->mDead)return true;
    }
    return true;
}

namespace {
struct SpruceEffectWorld41 {
 LawnApp*app;Board*b;uint64_t serial;uint32_t epoch,uid;uint16_t id;uint32_t token;
 explicit SpruceEffectWorld41(Zombie*z):app(z->mApp),b(z->mBoard),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),
  uid(b->mZombies.DataArrayGetID(z)),id(z->mNetId),token(GetNativeSourceZombieData(z)->instanceToken){}
 bool Same()const {return app&&app->mBoard==b&&serial==GetNativeContextLifetimeSerial41(b)&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch;}
 Zombie* Get()const {if(!Same())return nullptr;auto*z=b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  return z&&!z->mDead&&z->mNetId==id&&d&&d->instanceToken==token?z:nullptr;}
};
bool SpruceEffectCurrent41(const Zombie*z)
{return z&&z->mApp&&z->mBoard&&z->mApp->mBoard==z->mBoard&&!z->mDead&&!z->mNetGhost&&!z->mApp->NetIsClient()&&NativeSourceDamage41WorldSupported(z->mBoard)&&GetNativeSourceZombieData(z);}
void ExplodeSourceBallista41(Zombie*owner,const SourceBallistaBomb41State& bomb)
{
 const SpruceEffectWorld41 world(owner);float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(owner,"",x,y))return;
 const int row=owner->mRow;y-=.8f*float(GetNativeFusionPixelsY(world.b)); // actual CC3C=.8f
 (void)SpawnNativeSourceEffect269(world.b,bomb.particle,x,y,Board::MakeRenderOrder(RENDER_LAYER_TOP,0,0),true);
 if(!world.Same())return;
 struct Ref{uint32_t uid;uint16_t id;uint32_t token;};std::vector<Ref> refs;Zombie*z=nullptr;
 while(world.b->IterateZombies(z)){
  const auto*d=GetNativeSourceZombieData(z);if(z->mDead||!d||z->mMindControlled||std::abs(z->mRow-row)>1||
   d->collisionLayer41!=MiasmaSourceLayer41::Zombie||!SourceBamboo41LandStatus(GetNativeFusionZombieStatus(z)))continue;
  std::array<MiasmaPoint41,8> polygon{};uint8_t n=0;bool active=false,hit=false;
  if(!QueryNativeMiasmaRootCollider41(z,polygon,n,active)||!active)continue;
  for(unsigned j=0;j<n;++j){polygon[j].x=float((polygon[j].x-x)/kFusionBasePixelsX);polygon[j].y=float((y-polygon[j].y)/GetNativeFusionPixelsY(world.b));}
  if(TryMiasmaCirclePolygon41(0,0,1.5,{polygon.data(),n},hit)&&hit)refs.push_back({world.b->mZombies.DataArrayGetID(z),z->mNetId,d->instanceToken});
 }
 for(auto ref:refs){if(!world.Same())return;z=world.b->mZombies.DataArrayTryToGet(ref.uid);const auto*d=GetNativeSourceZombieData(z);
  if(z&&!z->mDead&&z->mNetId==ref.id&&d&&d->instanceToken==ref.token)(void)ApplyNativeSourceTypedDamage41(z,10,bomb.raw,bomb.report,false);}
 if(world.Same())LawnNet::NetPlaySourceSound284(world.app,bomb.particle==108?139:40,bomb.particle==108?1.f:.2f,1.f);
}
}
bool AttachNativeSourceBallistaBomb41(Zombie*z,int raw,int report,uint16_t particle)
{
 if(!SpruceEffectCurrent41(z)||raw<0||(report!=-1&&!FusionFindPlant(report))||(particle!=107&&particle!=108))return false;
 auto*d=GetNativeSourceZombieData(z);if(d->sourceBallistaBombs41.size()==65535)return false;
 d->sourceBallistaBombs41.push_back({.3f,raw,report,particle});return true;
}
bool SetNativeSourceWaterSpray41(Zombie*z,float seconds)
{
 if(!SpruceEffectCurrent41(z)||!std::isfinite(seconds)||seconds<0||seconds>5)return false;
 auto&s=GetNativeSourceZombieData(z)->sourceWaterSpray41;
 if(!s.present)s={true,false,seconds,10.f};else s.liveRemaining=seconds;return true;
}
bool NativeSourceWaterSpray41Pending(const Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return d&&d->sourceWaterSpray41.present&&!d->sourceWaterSpray41.active;}
bool ActivateNativeSourceWaterSpray41(Zombie*z)
{
 if(!SpruceEffectCurrent41(z))return false;auto&s=GetNativeSourceZombieData(z)->sourceWaterSpray41;
 if(!s.present||s.active)return false;s.active=true;return true;
}
void UpdateNativeSourceSpruceEffects41(Zombie*z)
{
 if(!SpruceEffectCurrent41(z)||z->mBoard->mPaused||z->mBoard->mTimeStopCounter||z->mApp->mGameScene!=SCENE_PLAYING)return;
 const SpruceEffectWorld41 world(z);auto*d=GetNativeSourceZombieData(z);
 auto& water=d->sourceWaterSpray41;
 if(water.present){float& clock=water.active?water.coolRemaining:water.liveRemaining;clock-=.01f;
  if(clock<0||d->beforeDying||GetNativeFusionZombieStatus(z)==1)water={};}
 // AddComponent creates independent components. Remove each BEFORE callback;
 // newly attached components from recursive damage are not consumed this pass.
 const size_t initial=d->sourceBallistaBombs41.size();
 for(size_t i=initial;i>0;--i){z=world.Get();if(!z)return;d=GetNativeSourceZombieData(z);
  if(i>d->sourceBallistaBombs41.size())continue;auto bomb=d->sourceBallistaBombs41[i-1];bomb.remaining-=.01f;
  if(bomb.remaining>=0){d->sourceBallistaBombs41[i-1]=bomb;continue;}
  d->sourceBallistaBombs41.erase(d->sourceBallistaBombs41.begin()+i-1);ExplodeSourceBallista41(z,bomb);}
}

}
