#include "FusionNativeLunarEssence247_41.h"
#include "FusionNativeUltimatePortalNut945_41.h"
#include "FusionNativeThornsAloes1409_41.h"
#include "FusionNativeSpruce41.h"
#include <map>
#include <bit>
#include "FusionNativeLantern41.h"
#include "FusionNativeSolarLunar41.h"
#include "FusionSourceCabbageFume1369_41.h"
#include "FusionSourceSetBulletChild41.h"
#include "FusionNativeDefaultHeavyWay8_41.h"
#include "FusionNativeCornUmbrella41.h"
#include "FusionNativeIceSword14341.h"
#include "FusionNativeSpruce41.h"
#include <bit>
#include "FusionNativePeaPult41.h"
#include "FusionNativeWire.h"
#include "FusionNativePlacement.h"
#include "FusionNativeMelonScaredy1500_41.h"
#include "FusionNativeUltimateMelon914_41.h"
#include "FusionNativeUltimateCorn943_41.h"
#include "FusionNativeCabbageCannon41.h"
#include "FusionSourceUltimateCorn943_41Rules.h"
#include "FusionSourceUltimateMelon914_41Rules.h"
#include "FusionSourceMelonScaredy1500_41Rules.h"
#include "FusionNativePotMove41.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionSourceWinterMelon41Rules.h"
#include "FusionSourceThrower41Rules.h"
#include "FusionSourceThrowerEmission41Rules.h"
#include "FusionPlantAttack41Timeline.h"
#include "FusionNativeKinematics41.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativeWorldRemainder269.h"
#include "FusionNativeSummonPlants269.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionLobberRules.h"
#include "FusionNativeProjectileBuff369.h"
#include "FusionNativeLobber.h"
#include "FusionNativeSpring940_41.h"
#include "FusionNativePotMove41.h"
#include "FusionSourceGarg41Rules.h"
#include "FusionNativeGeneratedKernel41.h"
#include "FusionNativeGeneratedLobber41.h"
#include "FusionGeneratedLobber41Rules.h"
#include "FusionGeneratedKernel41Rules.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNative.h"
#include "FusionNativeAdventure273.h"
#include "../Net/NetFusionOrdinary7Smoke.h"
#include "FusionNativeMorePlants269Backend.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeCold.h"
#include "FusionNativePoison.h"
#include "FusionNativeFire.h"
#include "FusionNativeZombies.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativeZombieVisual.h"
#include "FusionAnimation.h"
#include "FusionNativeEffects269.h"
#include "FusionNativeButter.h"
#include "FusionNativeMoney.h"
#include "FusionNativeDefender.h"
#include "FusionNativeVisual.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeUmbrellaBatch.h"
#include "FusionNativeWater268.h"
#include "FusionNativeCannon268.h"
#include "FusionNativeSolar269.h"
#include "FusionNativeHostileProjectile.h"
#include "FusionButterRules.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../Coin.h"
#include "../Net/NetCommon.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/TodFoley.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include <algorithm>
#include <array>
#include <iterator>
#include <cmath>
#include <vector>
#include <limits>

namespace LawnFusion
{
// Root-owned factory supplies real sourceorigin41/fromType/way8 and Init/mover policy.
Projectile* EmitNativeSource41LobberChild(Board*,int,float,const FusionLobberLaunch&,uint16_t,int,int);
namespace
{
bool Host(const GameObject* object)
{
    return object && object->mApp && object->mBoard && object->mApp->mBoard == object->mBoard &&
        !object->mNetGhost && !object->mApp->NetIsClient() && IsNativeFusionBoard(object->mBoard) &&
        NativeFusionBackgroundValid(static_cast<uint8_t>(object->mBoard->mBackground));
}
const FusionLobberProfile* PlantProfile(uint16_t kind,bool alternate=false)
{
    return FusionUsesSource41Plant(kind)&&FusionSource41LobberPlant(kind)?
        FindFusionSource41LobberProfile(kind,alternate):FindFusionLobberProfile(kind,alternate);
}
int CornDenominator(uint16_t kind)
{if(kind==38&&FusionUsesSource41Plant(38))return 0;
return FusionUsesSource41Plant(kind)&&FusionSource41LobberPlant(kind)?
    (FindFusionSource41LobberProfile(kind,true)?4:0):FusionLobberCornDenominator(kind);}
float LobberInterval(Plant* plant,float original)
{
    const auto kind=GetNativePlantData(plant)->kind;
    return FusionUsesSource41Plant(kind)&&FusionSource41LobberPlant(kind)?
        GetNativeSourceLobberInterval41(plant,original):GetNativeDefenderLobberInterval(plant,original);
}
bool LivePlant(Plant* plant)
{ return IsNativeLobber(plant) && Host(plant) && !plant->mDead && plant->mIsOnBoard && plant->mPlantHealth > 0; }
bool Normal(Zombie* target)
{
    return target && !target->mDead && !target->mNetGhost && IsNativeFusionGroundZombie(target) &&
        !target->IsDeadOrDying() && target->mBodyHealth > 0 && !target->mMindControlled && !target->IsFlying() &&
        !NativeWater268ZombieCaptured(target);
}
bool SourcePlantTarget(Plant* plant,Zombie* target)
{
    const auto* pd=GetNativePlantData(plant);
    if(!pd||!FusionUsesSource41Plant(pd->kind)||!FusionSource41LobberPlant(pd->kind))return Normal(target);
    if(!Host(plant)||!target||target->mBoard!=plant->mBoard||target->mDead||target->mNetGhost||
       target->IsDeadOrDying()||target->mBodyHealth<=0||target->mMindControlled||
       !GetNativeSourceZombieData(target)||NativeWater268ZombieCaptured(target)||
       !FusionSource41ThrowerStatusAllowed(GetNativeFusionZombieStatus(target)))return false;
    FusionAnimationBoxCollider303 box;
    // Known disabled geometry isauthoritative. Unavailable geometry retains
    // the existing nativefallback, including non-Box sourcecolliders.
    return !GetNativeSourceZombieBox313(target,box)||(box.enabled&&box.nodeActive);
}
FusionLobberRect TargetRect(Zombie* target)
{
    const auto r = target->GetZombieRect();
    return {static_cast<double>(r.mX),static_cast<double>(r.mY),static_cast<double>(r.mWidth),static_cast<double>(r.mHeight)};
}
bool Overlaps(const Sexy::Rect& a, const FusionLobberRect& b)
{ return a.mX <= b.x+b.width && a.mX+a.mWidth >= b.x && a.mY <= b.y+b.height && a.mY+a.mHeight >= b.y; }
bool Ground(Projectile* p)
{
    const double pixelsY=GetNativeFusionPixelsY(p->mBoard);
    return FusionSource41LobberProjectile(GetNativeProjectileData(p)->kind)?
        FusionSource41LobberGroundHit(p->mPosZ,p->mVelZ,pixelsY):FusionLobberGroundHit(p->mPosZ,p->mVelZ,pixelsY);
}
bool Frozen(const Zombie* target) { return target->mIceTrapCounter > 0; }
Plant* RedirectUmbrella(Plant* source,float firstTargetX,int sourceRow=-1)
{
    Plant* p=nullptr;Plant* first=nullptr;
    if(sourceRow<0)sourceRow=source->mRow;
    while(source->mBoard->IteratePlants(p))
    {
        const auto* d=GetNativePlantData(p);float x=0,y=0;
        // Thrower.AnimShoot scans the actual cell columns from its own column;
        // source+1B0 is the captured zombie B0.x, not the shooter's root X.
        const bool relay=d&&(d->kind==1128||d->kind==916||(IsNativeSolar269(source)&&FusionSolar269RelayKind(d->kind)));
        if(p->mDead||!p->mIsOnBoard||p->mPlantHealth<=0||!relay||p->mRow!=sourceRow||
            p->mPlantCol<source->mPlantCol||!p->GetShadowCenter(x,y)||x>=firstTargetX)continue;
        if(!first||p->mPlantCol<first->mPlantCol)first=p;
    }
    return first;
}
void Retire(Projectile* projectile)
{
    if (auto* context = GetNativeContext(projectile->mBoard))
    {
        const auto id = projectile->mBoard->mProjectiles.DataArrayGetID(projectile);
        context->rollingHits.erase(id); context->lobberPierceLimits.erase(id);context->lobberPlantTargets.erase(id);
    }
    projectile->Die();
}
int CapturedLimit(Projectile* projectile, const FusionLobberProjectileTraits& traits)
{
    if (traits.fixedPierceLimit == 1) return 1;
    if(traits.kind==157)
    {
        const auto* context=GetNativeContext(projectile->mBoard);
        if(!context)return 0;
        const auto found=context->lobberPierceLimits.find(projectile->mBoard->mProjectiles.DataArrayGetID(projectile));
        return found!=context->lobberPierceLimits.end()&&found->second>=1&&found->second<=3?found->second:0;
    }
    const auto* context = GetNativeContext(projectile->mBoard);
    if (!context) return 0;
    const auto found = context->lobberPierceLimits.find(projectile->mBoard->mProjectiles.DataArrayGetID(projectile));
    if (found == context->lobberPierceLimits.end() || found->second < 2 || (traits.kind != 63 && found->second > 6) ||
        (traits.kind != 63 && traits.fixedPierceLimit && found->second != traits.fixedPierceLimit)) return 0;
    return found->second;
}
void EmitFiveSun(Projectile* projectile, bool ground)
{
    if (projectile->mBoard->mCoins.mSize >= projectile->mBoard->mCoins.mMaxSize)
    {
        LawnNet::NetTrace("Fusion native Lobber sun capacity omitted projectile=%u ground=%d value=5",projectile->mNetId,ground?1:0);
        return; // Explicit native capacity adaptation: consume this callback, never write the ledger.
    }
    auto* coin = projectile->mBoard->AddCoin(static_cast<int>(projectile->mPosX),
        static_cast<int>(projectile->mPosY+projectile->mPosZ),COIN_SMALLSUN,COIN_MOTION_FROM_PLANT,SEED_NONE,5);
    if (coin) LawnNet::NetTrace("Fusion native Lobber sun projectile=%u coin=%u value=%d ground=%d tick=%d",
        projectile->mNetId,coin->mNetId,GetNativeCoinValue(coin,0),ground?1:0,projectile->mBoard->mMainCounter);
}
}

namespace
{
Projectile* EmitLobberChild(Board* board,int row,float baseline,const FusionLobberLaunch& launch,
    uint16_t kind,int damage,bool enhanced,uint8_t variant=0,bool source41=false,int fromType=-1,const Plant* capturedEmitter=nullptr,float sourceRootScale=.4f,
    bool copiedCapture=false,uint8_t sourceStatus=0,int sourceCapacity=0,const SourcePultSprite41*sourceSprite=nullptr,int shootingLevel111=0,int ultimateButterP=0)
{
    const bool kernel41=source41&&FindGeneratedKernel41(kind);
    const bool generated41=source41&&FindGeneratedLobber41(kind);
    const bool ordinary41=source41&&FusionSource41LobberProjectile(kind);
    if(source41&&((!kernel41&&!generated41&&!ordinary41)||(enhanced&&!SourceUltimateMelon914Payload41(kind)&&!(kind>=61&&kind<=64)&&kind!=111&&kind!=264&&kind!=265&&kind!=266&&kind!=267&&kind!=268&&kind!=176&&kind!=59&&!SourceThrowerEmissionSputter41(kind))||(variant&&((kind!=71&&kind!=162)||variant>1))||damage<0||!NativeSourceDamage41WorldSupported(board)||
        row<0||row>=GetNativeFusionRowCount(board)||!std::isfinite(baseline)||!std::isfinite(launch.spawn.x)||!std::isfinite(launch.spawn.y)||
        !std::isfinite(launch.velocityX)||!std::isfinite(launch.velocityY)||!std::isfinite(launch.accelerationY)||(launch.accelerationY<0||(launch.accelerationY==0&&!(kind==59&&(fromType==-1||fromType==1343))))||
        (fromType!=-1&&!FusionFindPlant(fromType))))return nullptr;
    if(kernel41&&!EnsureNativeGeneratedKernel41Effects(board,kind))return nullptr;
    if(generated41&&!PrepareNativeGeneratedLobber41(board,kind))return nullptr;
    const auto* profile=ordinary41||generated41?FindFusionSource41LobberProjectileProfile(kind):FindFusionLobberProjectileProfile(kind);
    if((!profile&&!kernel41) || board->mProjectiles.mSize>=board->mProjectiles.mMaxSize || !EnsureNativeProjectileVisuals(board,kind))return nullptr;
    auto* p=board->AddProjectile(int(launch.spawn.x-20),int(launch.spawn.y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,kernel41?(FindGeneratedKernel41(kind)->butterCarrier?PROJECTILE_BUTTER:PROJECTILE_KERNEL):profile->nativeType);
    if(!p)return nullptr;
    NativeProjectileData d;d.kind=kind;d.damage=damage;d.sourceMelonButterP41=ultimateButterP;
    if(source41&&SourceUltimateMelon914Bullet41(kind))d.sourceProjectileScale41=sourceStatus==9?.8f:.4f;if(kind==111||kind==141||kind==222)d.sourceShootingLevel111_41=shootingLevel111;if(sourceSprite)d.sourcePultSprite41=*sourceSprite;d.melonEnhanced=enhanced;d.effectVariant=variant;
    d.sourceCapturedAttack41=copiedCapture;d.sourceBulletStatus41=sourceStatus;d.sourcePierceMaxHits41=sourceCapacity;
    if(source41&&(kind==200||kind==137)&&capturedEmitter){const auto*owner=GetNativePlantData(capturedEmitter);if(!owner||owner->kind!=(kind==137?1227:1375)){p->Die();return nullptr;}
        d.sourceParentId41=capturedEmitter->mNetId;d.sourceParentToken41=owner->instanceToken;}
    if(source41&&kind==176){if(!SourceWinterMelon176Scale41Valid(sourceRootScale)){p->Die();return nullptr;}d.sourceProjectileScale41=sourceRootScale;
        if(capturedEmitter){const auto*owner=GetNativePlantData(capturedEmitter);if(!owner||owner->kind!=957){p->Die();return nullptr;}
            d.sourceParentId41=capturedEmitter->mNetId;d.sourceParentToken41=owner->instanceToken;}}
    p->mMotionType=MOTION_LOBBED;
    if(source41&&!PrepareNativeProjectileSource41(d,fromType,8)){p->Die();return nullptr;}
    if(source41&&(kind==221||kind==111||SourceUltimateMelon914Bullet41(kind))){d.sourceBulletStatus41=sourceStatus;d.sourcePierceMaxHits41=sourceCapacity;}
    if(copiedCapture)d.sourceCapturedAttack41=true;
    if(capturedEmitter)(void)MarkNativeSourceCapturedAttack41(d,capturedEmitter);
    if(!AttachNativeProjectile(board,p,d)){p->Die();return nullptr;}
    p->mPosX=float(launch.spawn.x-20);p->mPosY=baseline-20;p->mPosZ=float(launch.spawn.y-baseline);
    p->mVelX=float(launch.velocityX);p->mVelY=0;p->mVelZ=float(launch.velocityY);p->mAccZ=float(launch.accelerationY);
    p->mShadowY=float(baseline+.1*GetNativeFusionPixelsY(board));p->mRotation=p->mRotationSpeed=0;
    p->mX=int(p->mPosX);p->mY=int(p->mPosY+p->mPosZ);
    int limit=generated41?GeneratedLobber41InitialLimit(kind,board->mSunMoney):0;
    if(kind!=200&&kind!=260&&(generated41||TryGetFusionLobberPierceLimit(kind,0,limit))&&limit>1)GetNativeContext(board)->lobberPierceLimits[board->mProjectiles.DataArrayGetID(p)]=limit;
    return p;
}
void EmitNativeSuperMelonChildren(Projectile* parent,float x,float y)
{
    const auto data=*GetNativeProjectileData(parent);
    const float baseline=parent->mPosY+20;
    FusionLobberLaunch launch;launch.spawn={x,y-.3*GetNativeFusionPixelsY(parent->mBoard)};launch.accelerationY=parent->mAccZ;
    launch.velocityX=parent->mVelX*.5f;launch.velocityY=-std::abs(parent->mVelZ)*.5f;
    EmitLobberChild(parent->mBoard,parent->mRow,baseline,launch,70,100,data.melonEnhanced);
    const bool butter=RandRangeInt(0,data.effectVariant?1:3)==1;
    launch.velocityX=parent->mVelX*.3f;launch.velocityY=-std::abs(parent->mVelZ)*.3f;
    EmitLobberChild(parent->mBoard,parent->mRow,baseline,launch,butter?67:66,butter?120:100,data.melonEnhanced);
    LawnNet::NetTrace("Fusion native SuperMelon split projectile=%u second=%d p=%d tick=%d",parent->mNetId,butter?67:66,data.effectVariant?2:4,parent->mBoard->mMainCounter);
}
}
Projectile* EmitNativeLobberChild(Board* board,int row,float baseline,const FusionLobberLaunch& launch,
    uint16_t kind,int damage,bool enhanced,uint8_t variant)
{
    return EmitLobberChild(board,row,baseline,launch,kind,damage,enhanced,variant);
}
Projectile* EmitNativeSource41LobberChild(Board* board,int row,float baseline,const FusionLobberLaunch& launch,
    uint16_t kind,int damage,int fromType)
{return EmitLobberChild(board,row,baseline,launch,kind,damage,false,0,true,fromType);}
Projectile* EmitNativeSource41CapturedLobberChild(Board* board,int row,float baseline,const FusionLobberLaunch& launch,
    uint16_t kind,int damage,int fromType,const Plant* actualEmitter)
{return EmitLobberChild(board,row,baseline,launch,kind,damage,false,0,true,fromType,actualEmitter);}
void UpdateNativeSourceWinterMelonStage41(Plant*p)
{
    auto*d=GetNativePlantData(p);if(!p||!d||d->kind!=957||!FusionUsesSource41Plant(957)||p->mDead)return;
    d->batchBagCount=SourceWinterMelon41Status(d->sourceAttributeCount41);
    // Virtual UpdateHealthText is presentation; canonical health is untouched.
}
float NativeSourceLobberShadowY41(Board*b,float x,int row)
{
 const float py=float(GetNativeFusionPixelsY(b));float y=float(b->GridToPixelY(0,0)+50+row*(b->StageHasRoof()||GetNativeFusionRowCount(b)==6?85:100));
 const float sx=(x-float(b->GetCellCenterX(0,0)))/float(kFusionBasePixelsX)-4.8f;if(b->StageHasRoof()&&sx<=1.5f)y-=(sx*.22f-.33f)*py;return y;
}
Projectile* EmitNativeSourceUltimateMelon914Projectile41(Board*b,int row,float baseline,const FusionLobberLaunch&launch,
 uint16_t kind,int raw,int report,bool enhanced,uint8_t status,int butterP,const Plant*owner)
{
 if(!SourceUltimateMelon914Payload41(kind)&&!(kind>=61&&kind<=64))return nullptr;
 return EmitLobberChild(b,row,baseline,launch,kind,raw,enhanced,0,true,report,owner,.4f,true,status,0,nullptr,0,butterP);
}
Projectile* EmitNativeSourceSpringMelon111_41(Board*b,int row,float baseline,const FusionLobberLaunch&launch,int raw,int report,uint8_t status,int level,bool enhanced,const Plant*owner,bool copied)
{
 if(status!=0&&status!=7)return nullptr;
 return EmitLobberChild(b,row,baseline,launch,111,raw,enhanced,0,true,report,owner,.54f,copied,status,status==7?99999:0,nullptr,level);
}
Projectile* EmitNativeSourceMagmaButter221_41(Plant* owner,int row,float baseline,const FusionLobberLaunch&launch,int raw)
{
 const auto*d=GetNativePlantData(owner);if(!d||d->kind!=991||!FusionUsesSource41Plant(991))return nullptr;
 return EmitLobberChild(owner->mBoard,row,baseline,launch,221,raw,false,0,true,991,owner,.4f,false,9);
}
Projectile* EmitNativeSourceWinterMelon176_41(Board*b,int row,float baseline,const FusionLobberLaunch&launch,int damage,int fromType,float scale,bool melonSputter,const Plant*emitter)
{
    if((fromType!=957&&fromType!=-1)||(emitter&&fromType!=957)||!SourceWinterMelon176Scale41Valid(scale))return nullptr;
    return EmitLobberChild(b,row,baseline,launch,176,damage,melonSputter,0,true,fromType,emitter,scale);
}
#include "FusionSourceWinterMelon957_41.inc"
#include "FusionSourceThrower8_41.inc"
#include "FusionSourceSetBulletChild41.inc"
#include "FusionSourceMelonScaredy1500_41.inc"
#include "FusionSourceUltimateMelon914_41.inc"
#include "FusionSourceUltimateCorn943_41.inc"
#include "FusionSourceCabbageCannon41.inc"
#include "FusionSourceSolarLunar41.inc"
#include "FusionSourceThornsAloes1409_41.inc"
#include "FusionSourcePeaPult41.inc"
#include "FusionSourceDoomCorn1411.inc"
Projectile* EmitNativeSource41KernelChild(Board* board,int row,float baseline,const FusionLobberLaunch& launch,
    uint16_t kind,int damage,int fromType)
{
    return EmitLobberChild(board,row,baseline,launch,kind,damage,false,0,true,fromType);
}
bool TryActivateNativeGoldCabbage(Plant* plant)
{
    if(!LivePlant(plant)||GetNativePlantData(plant)->kind!=1135||plant->mShootingCounter>0)return false;
    auto* data=GetNativePlantData(plant);
    if(!BeginNativeShooterShot(plant,*FindFusionExtendedLobberTimingProfile(1135,"supershoot")))return false;
    data->batchMode=1;return true;
}
void FireNativeGoldCabbageVolley(Plant* plant)
{
    if(!LivePlant(plant)||GetNativePlantData(plant)->kind!=1135)return;
    float x=0,y=0;if(!plant->GetShadowCenter(x,y))return;
    const auto* profile=FindFusionLobberProfile(1135);
    const double pixelsY=GetNativeFusionPixelsY(plant->mBoard);
    const FusionLobberPoint muzzle{x+profile->muzzleX*kFusionLobberPixelsX,y-profile->muzzleY*pixelsY};
    Zombie* target=nullptr;int count=0;
    while(plant->mBoard->IterateZombies(target))
    {
        if(!Normal(target)||GetNativeFusionZombieStatus(target)==16||!FusionLobberSplashCanAffect(GetNativeFusionZombieStatus(target),0,false))continue;
        const auto rect=TargetRect(target);
        const FusionLobberPoint current{rect.x+rect.width*.5,rect.y};
        const FusionLobberPoint sample{current.x+(target->IsImmobilizied()||target->mIsEating?0:target->mVelX),current.y}; // Actual native leftward velocity, one tick sample.
        FusionLobberLaunch launch;
        if(TryMakeFusionLobberLaunch(muzzle,sample,current,.01,nullptr,launch,pixelsY)&&
            EmitLobberChild(plant->mBoard,target->mRow,y,launch,75,160,false,1))++count;
    }
    LawnNet::NetTrace("Fusion native GoldCabbage volley plant=%u count=%d miusa=1 damage=160 tick=%d",plant->mNetId,count,plant->mBoard->mMainCounter);
}

bool IsNativeLobber(const Plant* plant)
{
    const auto* data = GetNativePlantData(plant);
    return data && PlantProfile(data->kind) && GetNativeSeedForPlant(data->kind) != SEED_NONE &&
        GetNativeSeedForPlant(data->kind) == plant->mSeedType;
}
const FusionShooterTimingProfile* GetNativeLobberTimingProfile(const Plant* plant)
{
    if (!IsNativeLobber(plant)) return nullptr;
    const auto kind = GetNativePlantData(plant)->kind;
    if(kind==934&&GetNativePlantData(plant)->batchMode)return FindFusionSolar269Timing("super");
    if(kind==1135 && GetNativePlantData(plant)->batchMode)return FindFusionExtendedLobberTimingProfile(kind,"supershoot");
    if((kind==1139||kind==1142)&&GetNativePlantData(plant)->batchMode)
        return FindFusionCannon268LobberTiming(kind,kind==1139?"shoot3":"shoot2");
    return FindFusionShooterTimingProfile(kind,CornDenominator(kind) && plant->mState == STATE_KERNELPULT_BUTTER ? "shoot2" : "shoot");
}
void InitializeNativeLobber(Plant* plant)
{
    if (!LivePlant(plant)) return;
    if(IsNativeSourcePeaPult41(plant)){if(!InitializeNativeSourcePeaPult41(plant))plant->Die(255);return;}
    if(SourceThrower8_41(plant)){if(!InitializeNativeSourceThrower8_41(plant))plant->Die(255);return;}
    if(Winter957(plant)){if(!InitializeNativeSourceWinterMelon95741(plant))plant->Die(255);return;}
    const auto* data = GetNativePlantData(plant);
    const auto* timing = FindFusionShooterTimingProfile(data->kind);
    if (!timing) return;
    auto initial = *timing;
    initial.attackIntervalSeconds = data->kind==934?GetNativeSolar269LobberInterval(plant):LobberInterval(plant,timing->attackIntervalSeconds);
    if (!InitializeNativeShooterTiming(plant,initial,false)) return;
    if (CornDenominator(data->kind)) plant->mState = STATE_NOTREADY;
    if(data->kind==1196&&FusionUsesSource41Plant(1196)){
      auto*d=GetNativePlantData(plant);d->sourceMelonFumeTimer41=0;d->batchMode=0;
      SourceAttributeClock41 c;c.ready=true;SourceAttributeClock41 next;
      if(TryAssignSourceAttributeCountdown41(c,1,next))d->sourceAttribute41=next;
    }
    if(data->kind==1126){plant->mLaunchCounter=0;
      if(FusionUsesSource41Plant(1126))GetNativePlantData(plant)->sourceAttack41.countdown=0;}
    if(data->kind==934){auto* d=GetNativePlantData(plant);d->batchMode=0;d->batchRageTicks=d->batchBagCount=0;plant->mTargetX=0;}
    if(FindFusionCannon268LobberProfile(data->kind))
    {
        plant->mStateCountdown=0;auto* state=GetNativePlantData(plant);
        state->batchMode=0;state->batchShotCount=0;state->batchRageTicks=state->batchBagCount=0;
    }
    LawnNet::NetTrace("Fusion native Lobber init id=%u kind=%u speed=%.9g launch=%d tick=%d",
        plant->mNetId,data->kind,data->animationSpeed,plant->mLaunchCounter,plant->mBoard->mMainCounter);
}
bool ResetNativeLobberLaunchCounter(Plant* plant)
{
    const auto* data = GetNativePlantData(plant);
    const auto* timing = data ? FindFusionShooterTimingProfile(data->kind) : nullptr;
    if (!LivePlant(plant) || !timing) return false;
    const float interval = data->kind==934?GetNativeSolar269LobberInterval(plant):LobberInterval(plant,timing->attackIntervalSeconds);
    if(FusionUsesSource41Plant(data->kind)&&FusionSource41LobberPlant(data->kind))
    {auto cycle=*timing;cycle.attackIntervalSeconds=interval;return TryGetFusionShooterCycleTicks(cycle,RandRangeFloat(.95f,1.05f),plant->mLaunchCounter);}
    return TryGetFusionLobberCycleTicks(data->kind,RandRangeFloat(-.1f,.1f),plant->mLaunchCounter,interval);
}
namespace {
bool MelonFumeAttribute1196(const NativePlant41Key& key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return false;auto*d=GetNativePlantData(p);
 if(!d||d->kind!=1196)return false;
 if(!d->batchMode)d->batchMode=17;
 SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,1,next))return false;
 d->sourceAttribute41=next;return true;
}
void StepMelonFume1196(const NativePlant41Key& key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p||!LivePlant(p)||p->mIsAsleep)return;
 SourceAttack41View attack;if(!QueryNativeSourceAttack41(p,attack)||attack.speedAdder< -1)return;
 auto*d=GetNativePlantData(p);
 d->sourceMelonFumeTimer41=(std::min)(30.f,d->sourceMelonFumeTimer41+.01f*(1+attack.speedAdder));
 // Plant's ordinary Attribute clock is separate from MelonFume.timer288.
 const float elapsed=.01f*GetNativeSourceAttributeSpeedFactor41(p);
 if(std::isfinite(elapsed)&&elapsed>=0)AdvanceNativeAttributeClock41(p,elapsed,MelonFumeAttribute1196);
}
}
bool UpdateNativeSourceMelonFume1196(Plant* p)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1196||!FusionUsesSource41Plant(1196))return false;
 if(!LivePlant(p)||p->mIsAsleep||NativePlantDisabled363(p)||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 AdvanceNativeSourceAttackCounter41(p);
 // Source60DD10 calls Thrower.PlantShootUpdate only after charge readiness.
 // In particular, do not reset an expired attack timer while still charging.
 if(d->batchMode==17&&d->sourceMelonFumeTimer41>1.5f&&p->mLaunchCounter<=0){
  ResetNativeLobberLaunchCounter(p);
  if(auto*z=FindNativeLobberTarget(p,p->mRow))BeginNativeLobberShot(p,z);
 }
 StepMelonFume1196(key);return true;
}
void BeginNativeLobberShot(Plant* plant, Zombie* target)
{
    if(SourceThrower8_41(plant))return;
    if(Winter957(plant))return; // Own actual Shooter Animator, never legacy launch state.
    if (!LivePlant(plant) || !SourcePlantTarget(plant,target) || target->mBoard != plant->mBoard) return;
    if(GetNativePlantData(plant)->batchMode&&(GetNativePlantData(plant)->kind==1135||
        GetNativePlantData(plant)->kind==1139||GetNativePlantData(plant)->kind==1142))return;
    const auto* data = GetNativePlantData(plant);
    const auto* timing = FindFusionShooterTimingProfile(data->kind);
    const auto rect = TargetRect(target);
    if (!timing || rect.width <= 0 || rect.height <= 0) return;
    const int denominator=FusionUsesSource41Plant(data->kind)&&FusionSource41LobberPlant(data->kind)?
        GetNativeSourceCornDenominator41(plant,FusionSource41LobberCornDenominator(data->kind,0xffff)):
        GetNativeDefenderCornDenominator(plant,CornDenominator(data->kind));
    if (denominator)
    {
        const auto* alternate = FindFusionShooterTimingProfile(data->kind,"shoot2"); int counter = 0;
        if (!alternate || !TryGetFusionShooterShotCounter(*timing,data->animationSpeed,counter) ||
            !TryGetFusionShooterShotCounter(*alternate,data->animationSpeed,counter)) return;
        bool chosen = false;
        if(FusionUsesSource41Plant(data->kind)&&FusionSource41LobberPlant(data->kind))chosen=RandRangeInt(0,denominator-1)==0;
        else if (!TryChooseFusionLobberAlternate(data->kind,RandRangeInt(0,denominator-1),chosen)) return;
        plant->mState = chosen ? STATE_KERNELPULT_BUTTER : STATE_NOTREADY;
        timing = chosen ? alternate : timing;
    }
    if (!BeginNativeShooterShot(plant,*timing)) return;
    NativeLobberAim aim;
    aim.targetGeneration = static_cast<uint32_t>(plant->mBoard->ZombieGetID(target));
    aim.sampleTick = plant->mBoard->mMainCounter;
    aim.targetCenterX = static_cast<float>(rect.x+rect.width*.5);
    aim.targetTopY = static_cast<float>(rect.y);
    if(data->kind==934)plant->mTargetZombieID=plant->mBoard->ZombieGetID(target);
    GetNativeContext(plant->mBoard)->lobberAims[data->instanceToken] = aim;
    LawnNet::NetTrace("Fusion native Lobber trigger plant=%u kind=%u target=%u generation=%u sampleTick=%d b0=%.6f,%.6f shootCounter=%d speed=%.9g state=%s",
        plant->mNetId,data->kind,target->mNetId,aim.targetGeneration,aim.sampleTick,aim.targetCenterX,aim.targetTopY,
        plant->mShootingCounter,data->animationSpeed,timing->visualState);
}
void UpdateNativeLobberPhase(Plant* plant)
{
    if (!LivePlant(plant)) return;
    if (const auto* timing = GetNativeLobberTimingProfile(plant))
    {
        UpdateNativeShooterPhase(plant,*timing);
        if(GetNativePlantData(plant)->kind==1135 && GetNativePlantData(plant)->shootSeconds<0)GetNativePlantData(plant)->batchMode=0;
        const auto* data = GetNativePlantData(plant);
        if (CornDenominator(data->kind) && data->shootSeconds < 0 && !plant->mShootingCounter) plant->mState = STATE_NOTREADY;
    }
}
Zombie* FindNativeLobberTarget(Plant* plant, int row)
{
    if (!LivePlant(plant)) return nullptr;
    const auto* own=GetNativePlantData(plant);
    if(own&&own->kind==1196&&FusionUsesSource41Plant(1196)&&
       (own->batchMode!=17||own->sourceMelonFumeTimer41<=1.5f))return nullptr;
    float x = 0, y = 0;
    if (!plant->GetShadowCenter(x,y)) return nullptr;
    const double maximum = plant->mBoard->GetCellCenterX(plant->mBoard->GetColumnCount()-1,row)+1.85*kFusionLobberPixelsX;
    Zombie* target = nullptr; Zombie* closest = nullptr; float distance = 0;
    while (plant->mBoard->IterateZombies(target))
    {
        float tx = 0, ty = 0;
        const auto* pd=GetNativePlantData(plant);const bool source41=pd&&FusionUsesSource41Plant(pd->kind)&&FusionSource41LobberPlant(pd->kind);
        const auto* zd=GetNativeSourceZombieData(target);const bool sameRow=target->mRow==row||(source41&&(pd->kind==1433||pd->kind==1434)&&std::abs(target->mRow-row)<=1)||(source41&&zd&&FusionSource41ThrowerBossKind(zd->kind));
        if(source41&&pd->kind==1203&&target->mRow!=row)continue; // Own override has strict same-row, no boss exception.
        if(!sameRow||!SourcePlantTarget(plant,target)||!target->GetShadowCenter(tx,ty))continue;
        if(source41){if(!(x<tx&&tx<maximum))continue;if(pd->kind==1196&&!(tx<x+7.0f*float(kFusionLobberPixelsX)))continue;}
        else if(!FusionLobberCanAcquire(GetNativeFusionZombieStatus(target),sameRow,target->mMindControlled,target->IsDeadOrDying(),x,tx,maximum))continue;
        if(source41&&pd->kind==1203){
            // CornPuff5D2A90 keeps nearest-all and nearest-not-small separately,
            // then prefers the latter. Both use actual source isSmall metadata.
            const bool targetSmall=NativeSource41ZombieIsSmall(target);
            const bool previousSmall=closest&&NativeSource41ZombieIsSmall(closest);
            if(closest&&!previousSmall&&targetSmall)continue;
            if(!closest||(previousSmall&&!targetSmall)||tx-x<distance){closest=target;distance=tx-x;}
        }else if (!closest || tx-x < distance) { closest = target; distance = tx-x; }
    }
    return closest;
}
namespace {
bool FireNativeThreeMelon41(Plant* parent)
{
 const auto*d=GetNativePlantData(parent);if(!d||(d->kind!=1433&&d->kind!=1434)||!FusionUsesSource41Plant(d->kind))return false;
 if(!LivePlant(parent))return true;NativePlant41Key key;if(!TryBindNativePlant41(parent,key))return true;
 const uint16_t kind=d->kind;const bool corn=kind==1434,alternate=corn&&parent->mState==STATE_KERNELPULT_BUTTER;
 const uint16_t payload=corn?(alternate?55:54):59;
 const int sourceRow=parent->mRow,rows=GetNativeFusionRowCount(parent->mBoard);const auto*timing=GetNativeLobberTimingProfile(parent);
 if(!timing)return true;
 const auto emit=[&](int row,float edgeX,uint32_t forcedTarget)->bool{
  auto*p=ResolveNativeAttributePlant41(key);if(!p||!LivePlant(p))return false;
  float sx=0,sy=0,mx=0,my=0;if(!p->GetShadowCenter(sx,sy)||!GetNativeSourcePlantNodePoint(p,timing->muzzleNodePath,mx,my))return false;
  mx+=edgeX*float(kFusionLobberPixelsX);
  Zombie*z=nullptr,*target=nullptr;float best=0;
  if(forcedTarget){target=p->mBoard->mZombies.DataArrayTryToGet(forcedTarget);if(!target||target->mDead)return true;}
  else{
   const float maximum=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,row)+1.85*kFusionLobberPixelsX);
   while(p->mBoard->IterateZombies(z)){float x=0,y=0;if(z->mRow!=row||!SourcePlantTarget(p,z)||!z->GetShadowCenter(x,y)||x<=sx||x>=maximum)continue;
    if(!target||x<best){target=z;best=x;}}
  }
  const float baseline=sy+float(p->mBoard->GridToPixelY(p->mPlantCol,row)-p->mBoard->GridToPixelY(p->mPlantCol,sourceRow));
  FusionLobberPoint b{double(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,row)),baseline},velocity{};
  FusionLobberRect rect{};const FusionLobberRect*box=nullptr;
  if(target){rect=TargetRect(target);b={rect.x+rect.width*.5,rect.y};box=&rect;
   if(!target->IsImmobilizied()&&!target->mIsEating)velocity.x=(target->IsWalkingBackwards()?1:-1)*target->mVelX*100*(target->IsMovingAtChilledSpeed()?CHILLED_SPEED_FACTOR:1)*p->mBoard->GetPvPZombieSpeedMultiplier()*GetNativeWater268GrapSpeedFactor(target);}
  uint32_t relayUid=0;
  if(!forcedTarget)if(auto*relay=RedirectUmbrella(p,float(b.x),row)){float x=0,y=0;
   if(relay->GetShadowCenter(x,y)){b={x,y-.75*GetNativeFusionPixelsY(p->mBoard)};velocity={};box=nullptr;relayUid=p->mBoard->mPlants.DataArrayGetID(relay);}}
  FusionLobberLaunch launch;if(!TryMakeFusionLobberVelocityLaunch({mx,my},b,velocity,1.5,box,launch,GetNativeFusionPixelsY(p->mBoard)))return true;
  int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;
  if(alternate){if(raw>(std::numeric_limits<int>::max)()-20)return false;raw+=20;}
  auto*q=EmitNativeSource41CapturedLobberChild(p->mBoard,row,baseline,launch,payload,raw,kind,p);
  if(q){if(relayUid)GetNativeContext(q->mBoard)->lobberPlantTargets[q->mBoard->mProjectiles.DataArrayGetID(q)]=relayUid;
   p=ResolveNativeAttributePlant41(key);if(!p)return false;
   if(!corn)if(auto*shot=GetNativeProjectileData(q))shot->melonEnhanced=FusionSource41LobberMelonEnhanced(kind,GetNativeDefenderPotKind(p));}
  return true;
 };
 if(!emit(sourceRow?sourceRow-1:sourceRow,sourceRow?0.f:.5f,0))return true;
 if(!emit(sourceRow<rows-1?sourceRow+1:sourceRow,sourceRow<rows-1?0.f:(corn?-.5f:.5f),0))return true;
 if(corn){
  auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*state=GetNativePlantData(p);
  if(!alternate)state->sourceAttributeCount41=GeneratedLobber41Signed(uint32_t(state->sourceAttributeCount41)+1U);
  std::vector<uint32_t> pool;Zombie*z=nullptr;
  while(p->mBoard->IterateZombies(z))if(std::abs(z->mRow-sourceRow)<=1&&SourcePlantTarget(p,z))pool.push_back(p->mBoard->mZombies.DataArrayGetID(z));
  for(int i=1;!pool.empty();++i){p=ResolveNativeAttributePlant41(key);if(!p)return true;state=GetNativePlantData(p);
   if(i>=state->sourceAttributeCount41)break;
   const uint32_t targetUid=pool[Sexy::Rand(int(pool.size()))];auto*target=p->mBoard->mZombies.DataArrayTryToGet(targetUid);
   if(target&&!target->mDead)if(!emit(target->mRow,0,targetUid))return true;
  }
  if(alternate){p=ResolveNativeAttributePlant41(key);if(!p)return true;GetNativePlantData(p)->sourceAttributeCount41=0;}
 }
 (void)emit(sourceRow,0,0);return true;
}
}
bool FireNativeLobberProjectile(Plant* plant)
{
    if(IsNativeSourceThornsAloes1409_41(plant)){Projectile*q=nullptr;(void)InvokeNativeSourceThornsAloes1409_41(plant,false,q);return true;}
    if(IsNativeSourceCabbageCannon41(plant)){Projectile*q=nullptr;(void)InvokeNativeSourceCabbageCannon41(plant,false,q);return true;}
    if(IsNativeSourceUltimateCorn943_41(plant)){Projectile*q=nullptr;(void)InvokeNativeSourceUltimateCorn943_41(plant,false,false,q);return true;}
    if(IsNativeSourcePeaPult41(plant)){Projectile*q=nullptr;(void)InvokeNativeSourcePeaPult41(plant,false,q);return true;}
    if(IsNativeSourceUltimateMelon914_41(plant)){Projectile*q=nullptr;(void)InvokeNativeSourceUltimateMelon914_41(plant,false,q);return true;}
    if(IsNativeSourceMelonScaredy1500_41(plant)){Projectile*q=nullptr;(void)InvokeNativeSourceMelonScaredy1500_41(plant,false,q);return true;}
    if (!IsNativeLobber(plant)) return false;
    if(SourceThrower8_41(plant)){(void)ShootNativeSourceThrower8_41(plant);return true;}
    if(Winter957(plant))return Winter957Shoot1(plant);
    if (!LivePlant(plant)) return true;
    if(FireNativeThreeMelon41(plant))return true;
    if(HandleNativeSolar269LobberEvent(plant))return true;
    if(FireNativeCannon268Money(plant))return true;
    if(GetNativePlantData(plant)->kind==1135 && GetNativePlantData(plant)->batchMode)
    {
        FireNativeGoldCabbageVolley(plant);return true;
    }
    auto* context = GetNativeContext(plant->mBoard);
    const auto* data = GetNativePlantData(plant);
    const auto found = context->lobberAims.find(data->instanceToken);
    if (found == context->lobberAims.end()) return true;
    NativeLobberAim aim = found->second;
    const bool solar=data->kind==934;
    const bool source41=FusionUsesSource41Plant(data->kind)&&FusionSource41LobberPlant(data->kind);
    if(source41)
    {
        // Source Shoot1/Shoot2 searches at the actual callback, not shot start.
        auto* current=FindNativeLobberTarget(plant,plant->mRow);
        aim.targetPlant=false;aim.targetGeneration=current?plant->mBoard->mZombies.DataArrayGetID(current):0;
        aim.sampleTick=plant->mBoard->mMainCounter;
        if(current)
        {
            const auto box=TargetRect(current);
            aim.targetCenterX=float(box.x+box.width*.5);aim.targetTopY=float(box.y);
        }
        else
        {
            const int last=plant->mBoard->GetColumnCount()-1;float px=0,py=0;
            if(!plant->GetShadowCenter(px,py))return true;
            aim.targetCenterX=float(plant->mBoard->GetCellCenterX(last,plant->mRow));
            aim.targetTopY=py+plant->mBoard->GridToPixelY(last,plant->mRow)-plant->mBoard->GridToPixelY(plant->mPlantCol,plant->mRow);
        }
    }
    if(solar){int initial=0;if(TryGetFusionShooterShotCounter(*FindFusionSolar269Timing(),data->animationSpeed,initial))GetNativePlantData(plant)->shootSeconds=(initial-plant->mShootingCounter)*.01f;}
    if(!solar)context->lobberAims.erase(found); // Legacy one-event ownership remains unchanged.
    const auto* profile = PlantProfile(data->kind,CornDenominator(data->kind) && plant->mState == STATE_KERNELPULT_BUTTER);
    if(source41&&data->kind==38){auto*d=GetNativePlantData(plant);const bool charged=d->sourceAttributeCount41>0;if(charged){--d->sourceAttributeCount41;AddNativeSourceStarMissionCount41(plant->mBoard,65);}profile=FindFusionSource41LobberProfile(38,charged);}
    const uint16_t payload=source41&&profile?profile->projectileKind:solar?FusionSolar269Projectile(NativeSolar269TravelUltimate22(plant)):profile?profile->projectileKind:0xffff;
    const auto* traits = profile ? FindFusionLobberProjectileTraits(payload) : nullptr;
    const bool kernel41=source41&&FindGeneratedKernel41(payload);
    const bool generated41=source41&&FindGeneratedLobber41(payload);
    int pierceLimit = 0;
    if ((!traits&&!kernel41&&!generated41) || (!source41&&!TryGetFusionLobberPierceLimit(payload,plant->mBoard->mSunMoney,pierceLimit))) return true;
    float sx = 0, sy = 0;
    if (!plant->GetShadowCenter(sx,sy)) return true;
    const double pixelsY=GetNativeFusionPixelsY(plant->mBoard);
    // Source gives a live CabbageUmbrella first refusal at AnimShoot. Both
    // samples are its current Shadow+.75, so glove movement is not predicted.
    if(auto* receiver=RedirectUmbrella(plant,aim.targetCenterX))
    {
        float x=0,y=0;receiver->GetShadowCenter(x,y);
        aim.targetPlant=true;aim.targetGeneration=plant->mBoard->mPlants.DataArrayGetID(receiver);
        aim.targetCenterX=x;aim.targetTopY=y-float(.75*pixelsY);
    }
    FusionLobberPoint a{sx+profile->muzzleX*kFusionLobberPixelsX,sy-profile->muzzleY*pixelsY};
    if(FindFusionCannon268LobberProfile(data->kind)||solar||source41)
    {float x=0,y=0;if(!GetNativeSourcePlantNodePoint(plant,source41?GetNativeLobberTimingProfile(plant)->muzzleNodePath:"Shoot",x,y))return true;a={x,y};}
    const FusionLobberPoint b0{aim.targetCenterX,aim.targetTopY};
    FusionLobberPoint b1 = b0; FusionLobberRect rect; const FusionLobberRect* liveRect = nullptr;
    // Do not recheck HP, status, row or target eligibility at emission. Only
    // the exact full-generation actor/collider identity can update B1.
    Zombie* target = aim.targetPlant?nullptr:solar?plant->mBoard->ZombieTryToGet(plant->mTargetZombieID):plant->mBoard->mZombies.DataArrayTryToGet(aim.targetGeneration);
    if (target && target->mBoard == plant->mBoard && !NativeWater268ZombieCaptured(target))
    {
        rect = TargetRect(target);
        if (rect.width > 0 && rect.height > 0) { b1 = {rect.x+rect.width*.5,rect.y}; liveRect = &rect; }
    }
    const double elapsed = (static_cast<int64_t>(plant->mBoard->mMainCounter)-aim.sampleTick)*.01;
    FusionLobberLaunch launch;
    bool solved=false;
    if(solar||source41)
    {
        // Solar owns source flight1 and reads actual current native velocity;
        // relay/fallback use the proved Vector2.zero, never global mouse input.
        FusionLobberPoint velocity{};
        if(target&&!target->IsImmobilizied()&&!target->mIsEating)
            velocity.x=(target->IsWalkingBackwards()?1:-1)*target->mVelX*100*(target->IsMovingAtChilledSpeed()?CHILLED_SPEED_FACTOR:1)*plant->mBoard->GetPvPZombieSpeedMultiplier()*GetNativeWater268GrapSpeedFactor(target);
        solved=TryMakeFusionLobberVelocityLaunch(a,b1,velocity,source41?1.5:1,liveRect,launch,pixelsY);
    }
    else solved=TryMakeFusionLobberLaunch(a,b0,b1,elapsed,liveRect,launch,pixelsY);
    if (!solved ||
        plant->mBoard->mProjectiles.mSize >= plant->mBoard->mProjectiles.mMaxSize) return true;
    Projectile* projectile=nullptr;
    NativeProjectileData bullet;
    if(source41)
    {
        const auto plantUid=plant->mBoard->mPlants.DataArrayGetID(plant);
        auto* app=plant->mApp;auto* board=plant->mBoard;const auto serial=GetNativeContextLifetimeSerial41(board);
        const auto plantKind=data->kind;const auto plantToken=data->instanceToken;
        int currentDamage=0;if(!GetNativeSourceAttackDamage41(plant,currentDamage))return true;
        if(plantKind==1196){const float extra=float(currentDamage/2)*data->sourceMelonFumeTimer41;
            if(!std::isfinite(extra)||extra<0||double(extra)>(std::numeric_limits<int>::max)()-currentDamage)return true;
            currentDamage+=int(extra);
        }
        // Actual shared Thrower.Shoot2 stores attackDamage+20. Water38's
        // charged alternate is emitted by its custom Shoot1 and is excluded.
        if(profile->alternate&&plantKind!=38){
            const int64_t raw=int64_t(currentDamage)+20;if(raw>(std::numeric_limits<int>::max)())return true;currentDamage=int(raw);
        }
        projectile=EmitNativeSource41CapturedLobberChild(board,plant->mRow,sy,launch,payload,currentDamage,plantKind,plant);
        if(!projectile)return true;
        if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||board->mPlants.DataArrayTryToGet(plantUid)!=plant)return true;
        const auto* current=GetNativePlantData(plant);
        if(!current||current->kind!=plantKind||current->instanceToken!=plantToken)return true;
        data=current;context=GetNativeContext(board);
        if(plantKind==1196){auto*live=GetNativePlantData(plant);SourceAttributeClock41 next;
            if(TryAssignSourceAttributeCountdown41(live->sourceAttribute41,1,next))live->sourceAttribute41=next;
            live->sourceMelonFumeTimer41=0;
        }
        auto* born=GetNativeProjectileData(projectile);if(!born)return true;
        born->melonEnhanced=!profile->alternate&&GetNativeSourceMelonSputter41(plant);
        if(plantKind==1126){
            // UniqueEffect627060 captures live butterP (2 or4 from actual Pot)
            // in the canonical Bullet_superMelon.p field; Classic keeps its old branch.
            born->sourceMelonButterP41=current->sourceButterP41;
            if(RandRangeInt(0,99)<42)plant->mLaunchCounter=10;
        }
        bullet=*born;
        if(aim.targetPlant)context->lobberPlantTargets[board->mProjectiles.DataArrayGetID(projectile)]=aim.targetGeneration;
    }
    else
    {
    projectile = plant->mBoard->AddProjectile(static_cast<int>(launch.spawn.x-20),
        static_cast<int>(launch.spawn.y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,plant->mRow,0),plant->mRow,profile->nativeType);
    if (!projectile) return true;
    bullet.kind = payload; bullet.damage = profile->damage; bullet.sunOnHit = traits->sunReward ? 5 : 0;
    if(source41&&!PrepareNativeProjectileSource41(bullet,data->kind,8)){projectile->Die();return true;}
    if(solar)bullet.specialType=13;
    if(data->kind==1126)
    {
        bullet.effectVariant=GetNativeDefenderCornDenominator(plant,4)==2?1:0;
        if(RandRangeInt(0,99)<42)plant->mLaunchCounter=11;
    }
    bullet.melonEnhanced = traits->splash && (source41?
        GetNativeSourceMelonSputter41(plant):GetNativeDefenderMelonEnhanced(plant)); // Source trait captured on emission, not impact.
    projectile->mMotionType = MOTION_LOBBED;
    if (!AttachNativeTravelProjectile369(plant,projectile,bullet)) { projectile->Die(); return true; }
    if(aim.targetPlant)context->lobberPlantTargets[plant->mBoard->mProjectiles.DataArrayGetID(projectile)]=aim.targetGeneration;
    if (pierceLimit > 1) context->lobberPierceLimits[plant->mBoard->mProjectiles.DataArrayGetID(projectile)] = pierceLimit;
    projectile->mPosX = static_cast<float>(launch.spawn.x-20);
    projectile->mPosY = sy-20; // Constant source Shadow baseline, reused native height field.
    projectile->mPosZ = static_cast<float>(launch.spawn.y-sy);
    projectile->mVelX = static_cast<float>(launch.velocityX); projectile->mVelY = 0;
    projectile->mVelZ = static_cast<float>(launch.velocityY); projectile->mAccZ = static_cast<float>(launch.accelerationY);
    projectile->mShadowY = static_cast<float>(sy+.1*pixelsY);
    if (traits->sourceRotation) projectile->mRotation = projectile->mRotationSpeed = 0;
    projectile->mX = static_cast<int>(projectile->mPosX); projectile->mY = static_cast<int>(projectile->mPosY+projectile->mPosZ);
    }
    if(aim.targetPlant)LawnNet::NetTrace("Fusion native Lobber plant aim plant=%u projectile=%u targetGeneration=%u b0=%.6f,%.6f b1=%.6f,%.6f pixelsY=%.9g",plant->mNetId,projectile->mNetId,aim.targetGeneration,b0.x,b0.y,b1.x,b1.y,pixelsY);
    if(FindFusionCannon268LobberProfile(data->kind))++GetNativePlantData(plant)->batchShotCount;
    NativeCannon268LobberEmitted(plant,projectile);
    if(solar){++GetNativePlantData(plant)->batchShotCount;auto* next=FindNativeLobberTarget(plant,plant->mRow);plant->mTargetZombieID=next?plant->mBoard->ZombieGetID(next):ZOMBIEID_NULL;}
    plant->mApp->PlayFoley(FOLEY_THROW);
    LawnNet::NetTrace("Fusion native Lobber fire plant=%u kind=%u projectile=%u payload=%u damage=%d targetGeneration=%u tick=%d sampleTick=%d targetAvailable=%d a=%.6f,%.6f b0=%.6f,%.6f b1=%.6f,%.6f spawn=%.6f,%.6f vx=%.9g vz=%.9g acc=%.9g baseline=%.6f pierceLimit=%d wallet=%d",
        plant->mNetId,data->kind,projectile->mNetId,bullet.kind,bullet.damage,aim.targetGeneration,plant->mBoard->mMainCounter,aim.sampleTick,
        liveRect ? 1 : 0,a.x,a.y,b0.x,b0.y,b1.x,b1.y,launch.spawn.x,launch.spawn.y,projectile->mVelX,projectile->mVelZ,projectile->mAccZ,sy,pierceLimit,plant->mBoard->mSunMoney);
    return true;
}
bool IsNativeLobberProjectile(const Projectile* projectile)
{
    const auto* data = GetNativeProjectileData(projectile);
    if(data&&data->sourceRevision41&&FindGeneratedLobber41(data->kind))return IsNativeGeneratedLobber41(projectile);
    if(data&&data->sourceRevision41&&FindGeneratedKernel41(data->kind))return IsNativeGeneratedKernel41(projectile);
    if(!data||data->isZombieBullet||data->hitLatched||!FindFusionLobberProjectileTraits(data->kind))return false;
    if(FusionMore269PlanarLobber(data->kind)&&IsNativeMore269Projectile(projectile))return true;
    if((data->kind==59&&data->specialType==13)||data->umbrellaed)
        return NativeProjectileMetadataValid(*data,projectile->mProjectileType,projectile->mMotionType);
    if((data->kind==53||data->kind==75)&&data->specialType==13)
        return NativeProjectileMetadataValid(*data,projectile->mProjectileType,projectile->mMotionType);
    if(data->sourceCapturedAttack41)return NativeProjectileMetadataValid(*data,projectile->mProjectileType,projectile->mMotionType);
    if(FusionSource41LobberProjectile(data->kind))
        return !data->specialType&&!data->fireState&&!data->lastTorchId&&!data->lastTorchToken&&
            FusionSource41LobberMetadataValid(data->kind,NativeProjectileValidationDamage369(*data),data->sunOnHit,projectile->mProjectileType);
    return data && !data->specialType && !data->fireState && !data->lastTorchId && !data->lastTorchToken &&
        FusionLobberProjectileMetadataValid(data->kind,NativeProjectileValidationDamage369(*data),data->sunOnHit,projectile->mProjectileType);
}
bool SetNativeLobberRetarget(Projectile* p,int row,float vx,float vy,float gravity)
{
    if(!IsNativeLobberProjectile(p)||!Host(p)||p->mDead||!std::isfinite(vx)||!std::isfinite(vy)||
        !std::isfinite(gravity)||gravity<=0||row<0||row>=(p->mBoard->StageHas6Rows()?6:5))return false;
    const bool planar=IsNativeSourcePlanarProjectile(p);
    const float shift=float(p->mBoard->GridToPixelY(0,row)-p->mBoard->GridToPixelY(0,p->mRow));
    // The world root remains PosY+PosZ; only its existing ground decomposition
    // moves to the retargeted lane. Planar bodies already store absolute PosY.
    if(planar)p->mVelY=vy;
    else {p->mPosY+=shift;p->mPosZ-=shift;p->mVelZ=vy;}
    p->mShadowY+=shift;p->mVelX=vx;p->mAccZ=gravity;p->mRow=row;
    p->mX=int(p->mPosX);p->mY=int(p->mPosY+p->mPosZ);
    return true;
}
bool GetNativeLobberProjectileCenter(const Projectile* projectile, float& x, float& y)
{
    if (!IsNativeLobberProjectile(projectile)) return false;
    const float nx = projectile->mPosX+20, ny = projectile->mPosY+projectile->mPosZ+20;
    if (!std::isfinite(nx) || !std::isfinite(ny)) return false;
    x = nx; y = ny; return true;
}
bool GetNativeLobberProjectileRect(const Projectile* projectile, Sexy::Rect& rect)
{
    if (!IsNativeLobberProjectile(projectile)) return false;
    if(IsNativeGeneratedKernel41(projectile)||IsNativeGeneratedLobber41(projectile))return GetNativeSource41ProjectileRect(projectile,rect);
    float x = 0, y = 0; FusionLobberRect r;
    if (!GetNativeLobberProjectileCenter(projectile,x,y) || !TryMakeFusionLobberRect(GetNativeProjectileData(projectile)->kind,x,y,r,GetNativeFusionPixelsY(projectile->mBoard)))
    { rect = Sexy::Rect(0,0,0,0); return true; }
    const int left = static_cast<int>(std::floor(r.x)), top = static_cast<int>(std::floor(r.y));
    rect = Sexy::Rect(left,top,static_cast<int>(std::ceil(r.x+r.width))-left,static_cast<int>(std::ceil(r.y+r.height))-top);
    return true;
}
bool UpdateNativeLobberMotion(Projectile* projectile)
{
    if (!IsNativeLobberProjectile(projectile)) return false;
    if(MoveNativeMore269PlanarLobber(projectile))return true;
    if(IsNativeSourcePlanarProjectile(projectile))return false; // Actual source-planar58/59 owns its movement step.
    if (!Host(projectile) || projectile->mDead) return true;
    if((IsNativeGeneratedKernel41(projectile)||IsNativeGeneratedLobber41(projectile))&&!NativeSourceDamage41WorldSupported(projectile->mBoard))return true;
    bool peaReceiver=false;if(GetNativeProjectileData(projectile)->kind==267){SourceThrowerChild41Ref before(projectile);peaReceiver=StepNativeSourcePeaPultReceiver267_41(projectile);if(!(projectile=before.Get()))return true;}
    float x = 0, y = 0;
    if (!AdvanceFusionLobberMotion(projectile->mVelX,projectile->mAccZ,projectile->mPosX,projectile->mPosZ,projectile->mVelZ) ||
        !GetNativeLobberProjectileCenter(projectile,x,y)) { Retire(projectile); return true; }
    const bool kernel41=IsNativeGeneratedKernel41(projectile);
    const bool generated41=IsNativeGeneratedLobber41(projectile);
    const auto* traits = FindFusionLobberProjectileTraits(GetNativeProjectileData(projectile)->kind);
    UpdateNativeCannon268LittleGoldRotation(projectile);
    if(kernel41)projectile->mRotation+=GeneratedKernel41RotationStep(projectile->mBoard->mMainCounter,projectile->mVelX,GetNativeProjectileData(projectile)->sourceMovingWay41);
    if(generated41&&(GetNativeProjectileData(projectile)->kind==111||GetNativeProjectileData(projectile)->kind==222)){if(!(projectile->mBoard->mMainCounter&1))projectile->mRotation=std::atan2(-projectile->mVelZ/float(GetNativeFusionPixelsY(projectile->mBoard)),projectile->mVelX/float(kFusionBasePixelsX));}
    else if(generated41)projectile->mRotation+=GeneratedLobber41RotationStep(GetNativeProjectileData(projectile)->kind,projectile->mBoard->mMainCounter,projectile->mVelX,GetNativeProjectileData(projectile)->sourceMovingWay41);
    if (!kernel41&&!generated41&&GetNativeProjectileData(projectile)->kind!=80&&traits->sourceRotation) projectile->mRotation -= static_cast<float>(3.14159265358979323846/36.0); //−500°/s, once per native tick.
    const auto* board = projectile->mBoard;
    const double sourceX = (x-projectile->mBoard->GetCellCenterX(0,0))/kFusionLobberPixelsX-4.8;
    const double maximum = 1.35*(board->GetColumnCount()-1)-4.8+1.85+1;
    float sourceSeconds=0;
    if (((kernel41||generated41)&&(!SampleNativeProjectileSourceExist41(projectile,sourceSeconds)||sourceSeconds>20.f||
        FusionLobberExpired(sourceX,0,-10,maximum)))||(!kernel41&&!generated41&&FusionLobberExpired(sourceX,projectile->mProjectileAge,-10,maximum))) { Retire(projectile); return true; }
    Sexy::Rect rect; GetNativeLobberProjectileRect(projectile,rect);
    auto* context=GetNativeContext(projectile->mBoard);
    const auto generation=projectile->mBoard->mProjectiles.DataArrayGetID(projectile);
    if(context)
    {
        const auto goal=context->lobberPlantTargets.find(generation);
        if(goal!=context->lobberPlantTargets.end())
        {
            auto* receiver=projectile->mBoard->mPlants.DataArrayTryToGet(goal->second);
            if(!receiver||receiver->mDead||!receiver->mIsOnBoard)context->lobberPlantTargets.erase(goal);
            else if(NativeSourcePlantColliderEnabled(receiver)&&rect.Intersects(receiver->GetPlantRect())&&
                TryEnhanceNativeUmbrellaProjectile(projectile,receiver))
            {
                // A source Emerald relay may have replaced the actual full-generation
                // target during this callback. Preserve that new reservation.
                const auto next=context->lobberPlantTargets.find(generation);
                if(next!=context->lobberPlantTargets.end()&&next->second==projectile->mBoard->mPlants.DataArrayGetID(receiver))context->lobberPlantTargets.erase(next);
                LawnNet::NetTrace("Fusion native Lobber plant contact projectile=%u target=%u generation=%u tick=%d",projectile->mNetId,receiver->mNetId,projectile->mBoard->mPlants.DataArrayGetID(receiver),projectile->mBoard->mMainCounter);
                return true;
            }
        }
    }
    if(peaReceiver)return true;
    if(kernel41)return NativeGeneratedKernel41Contact(projectile);
    if(generated41)return NativeGeneratedLobber41Contact(projectile);
    if (traits->fixedPierceLimit != 1||FusionSource41LobberProjectile(GetNativeProjectileData(projectile)->kind))
    {
        if (!CapturedLimit(projectile,*traits)) { Retire(projectile); return true; }
        std::vector<ZombieID> targets; Zombie* target = nullptr;
        while (projectile->mBoard->IterateZombies(target))
            if (Normal(target) && target->mRow == projectile->mRow && Overlaps(rect,TargetRect(target)))
                targets.push_back(projectile->mBoard->ZombieGetID(target));
        for (const auto id : targets)
            if (!projectile->mDead)
                if (auto* target = projectile->mBoard->ZombieTryToGet(id)) projectile->DoImpact(target);
        if (!projectile->mDead && Ground(projectile)) {NativeSourceThrowLandEvent17Scope41 landed(projectile);projectile->DoImpact(nullptr);}
        return true;
    }
    Zombie* target = nullptr; Zombie* hit = nullptr;
    while (projectile->mBoard->IterateZombies(target))
        if (Normal(target) && target->mRow == projectile->mRow && Overlaps(rect,TargetRect(target)) &&
            (!hit || target->mPosX < hit->mPosX)) hit = target;
    // Source colliders are active while ascending too. Vanilla lobbed landing
    // thresholds and descending-only collision must not run a second time.
    if(hit)projectile->DoImpact(hit);
    else if(Ground(projectile)){NativeSourceThrowLandEvent17Scope41 landed(projectile);projectile->DoImpact(nullptr);}
    return true;
}
namespace {
void Source41LobberEffect(Projectile* p,uint16_t kind,float x,float y)
{SpawnNativeOrdinary7Effect41(p->mBoard,kind,x,y,p->mRenderOrder+1,true);}
// Queries/BeSmall are supplied by the owning typed-NPC/FNS33 implementation.
// No scale comparison or native-carrier armor-enum reinterpretation is allowed.
bool SourceAloeImpact41(Projectile*p,Zombie*z)
{
    const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||(d->kind!=132&&d->kind!=133))return false;
    if(!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
    const auto shot=*d;auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b),epoch=uint64_t(GetNativeContext(b)->epoch);
    const auto uid=b->mProjectiles.DataArrayGetID(p),zuid=z?b->mZombies.DataArrayGetID(z):0;const auto*zd=GetNativeSourceZombieData(z);const auto token=zd?zd->instanceToken:0;
    const auto same=[&](){const auto*c=app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial?GetNativeContext(b):nullptr;return c&&c->epoch==epoch;};
    const auto projectile=[&](){auto*q=same()?b->mProjectiles.DataArrayTryToGet(uid):nullptr;return q&&!q->mDead?q:nullptr;};
    const auto target=[&](){auto*q=same()?b->mZombies.DataArrayTryToGet(zuid):nullptr;const auto*s=GetNativeSourceZombieData(q);return q&&s&&s->instanceToken==token?q:nullptr;};
    if(z){
        const int64_t maximum=int64_t(shot.damage)*(shot.kind==133?8:1);
        if(!zd||maximum>(std::numeric_limits<int>::max)()||!CanApplyNativeSourceProjectileDamage41(p,z,shot.kind==133?5:4,int(maximum),shot.sourceFromType41,false))return true;
        if(shot.kind==133){
            if(FusionZombieControlPolicy41(zd->kind,FusionControlOperation41::SetCold)==FusionControlVirtual41::Held)return true;
            AddNativeColdLevel(z,40,0);if(!(p=projectile()))return true;if(!(z=target())){Retire(p);return true;}
        }
        const int raw=shot.kind==133?shot.damage*(z->mIceTrapCounter>0?8:2):shot.damage;
        (void)ApplyNativeSourceProjectileDamage41(p,z,shot.kind==133?5:4,raw,shot.sourceFromType41,false);
        if(!(p=projectile()))return true;z=target();
        if(z&&shot.kind==133){ApplyNativeColdSlowFor41(z,1500,1);if(!(p=projectile()))return true;z=target();}
        if(z){FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan sound;const auto*s=GetNativeSourceZombieData(z);
            if(s&&QueryNativeSource41ArmorFacts(z,facts)&&TryPlanGarlic177ImpactSound41(s->kind,facts,sound))
                for(uint8_t i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(app,uint16_t(sound.first[i]+Sexy::Rand(sound.count[i])),.5f,1);
        }
    }else LawnNet::NetPlaySourceSound284(app,uint16_t(Sexy::Rand(3)),.5f,1);
    if((p=projectile())){const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;const auto effect=shot.kind==133?PARTICLE_SNOWPEA_SPLAT:PARTICLE_POOL_SPLASH;
        app->AddTodParticle(x,y,p->mRenderOrder+1,effect);LawnNet::NetBroadcastParticle(app,x,y,p->mRenderOrder+1,effect);Retire(p);}
    return true;
}

bool Source41LobberImpact(Projectile* p,Zombie* primary)
{
    auto* data=GetNativeProjectileData(p);const auto kind=data->kind;
    if(!FusionSource41LobberProjectile(kind))return false;
    if(SourceAloeImpact41(p,primary))return true;
    float x=0,y=0;if(!GetNativeLobberProjectileCenter(p,x,y)){Retire(p);return true;}
    const bool contact=primary!=nullptr;
    const auto targetUID=primary?p->mBoard->mZombies.DataArrayGetID(primary):0;
    const bool splash=kind==172||kind==173;
    const uint16_t effect=kind==156?111:kind==172?123:kind==173?124:kind==258?46:kind==122||kind==259?18:kind==118?44:0;
    // Iron melon emits before primary damage; ordinary butter emits before damage.
    if(kind==117||kind==121||kind==118||(!primary&&kind==157))p->PlayImpactSound(primary);
    if(kind==173||kind==118)Source41LobberEffect(p,effect,x,y);
    if(primary)
    {
        const bool targetSmall=NativeSource41ZombieIsSmall(primary);
        if(kind==157)
        {
            if(targetSmall)data->effectVariant=1;
            else if(data->effectVariant&&!ApplyNativeSource41ZombieBeSmall(primary,.7f))
            {Retire(p);return true;} // Admission failure never becomes a guessed raw mutation.
        }
        primary=targetUID?p->mBoard->mZombies.DataArrayTryToGet(targetUID):nullptr;
        if(primary)
        {
        int damage=0;
        if(!TryGetFusionSource41LobberDamage(kind,data->damage,targetSmall,NativeSource41ZombieHasFirstArmor(primary),primary->mHelmHealth,damage))
        {Retire(p);return true;}
        if(kind==259)TryApplyFusionSource41LobberBounce(kind,0,NativeSource41ZombieFirstArmorType(primary),p->mVelX,p->mVelZ);
        const bool smokeOrdinary7=LawnNet::NetSmokeOrdinary7Enabled(p->mApp);
        uint16_t proofTarget=0;uint32_t proofToken=0;float proofBefore=0;
        if(smokeOrdinary7)if(const auto* source=GetNativeSourceZombieData(primary))
        {proofTarget=primary->mNetId;proofToken=source->instanceToken;proofBefore=source->health+float(primary->mHelmHealth)+float(primary->mShieldHealth);}
        primary->TakeDamage(damage,splash?2U:1U); // source1 NormalAll / source4 Shieldless.
        primary=p->mBoard->mZombies.DataArrayTryToGet(targetUID);
        if(smokeOrdinary7&&proofToken&&primary)if(const auto* source=GetNativeSourceZombieData(primary))
            LawnNet::NetSmokeObserveOrdinary7Damage(p,proofTarget,proofToken,damage,splash?2U:1U,proofBefore,source->health+float(primary->mHelmHealth)+float(primary->mShieldHealth));
        if(primary&&(kind==118||kind==122))ApplyNativeFusionButter(primary,400,true);
        }
        if(kind==156||kind==157) p->PlayImpactSound(primary);
    }
    if(splash)
    {
        std::vector<ZombieID> targets;Zombie* z=nullptr;int colliderCount=0;
        const double pixelsY=GetNativeFusionPixelsY(p->mBoard);
        const auto center=FusionLobberSplashCenter(x,y,pixelsY);
        while(p->mBoard->IterateZombies(z))
        {
            const auto box=TargetRect(z);
            if(box.width<=0||box.height<=0||!FusionLobberAreaTouchesRect(center.x,center.y,box,pixelsY))continue;
            ++colliderCount; // Source denominator is overlap count BEFORE target filtering.
            if(z!=primary&&!z->mDead&&FusionLobberSplashCanAffect(GetNativeFusionZombieStatus(z),z->mRow-p->mRow,z->mMindControlled))
                targets.push_back(p->mBoard->ZombieGetID(z));
        }
        if(colliderCount)
        {
            int amount=0;if(!TryGetFusionSource41LobberSplashDamage(data->damage,colliderCount,data->melonEnhanced,amount))
            {Retire(p);return true;}
            for(auto id:targets)if(auto* z=p->mBoard->ZombieTryToGet(id))
            {
                int damage=0;
                if(TryGetFusionSource41LobberDamage(kind,amount,false,NativeSource41ZombieHasFirstArmor(z),z->mHelmHealth,damage))
                    z->TakeDamage(damage,2U);
            }
        }
    }
    if(effect&&kind!=173&&kind!=118)Source41LobberEffect(p,effect,x,y);
    if(!primary&&kind==156)p->PlayImpactSound(nullptr); // Source FX111 -> base HitLand sound -> Die.
    if(kind==122||kind==172||kind==173||kind==258||kind==259)p->PlayImpactSound(primary);
    if(kind==157&&contact)
    {
        auto* context=GetNativeContext(p->mBoard);const auto uid=p->mBoard->mProjectiles.DataArrayGetID(p);
        auto found=context->lobberPierceLimits.find(uid);
        if(found==context->lobberPierceLimits.end()||found->second<1){Retire(p);return true;}
        // Source callback observes prior hitCount; BulletHelper increments AFTER it.
        Source41LobberEffect(p,0,x,y);
        TryApplyFusionSource41LobberBounce(kind,3-found->second,0,p->mVelX,p->mVelZ);
        if(--found->second==0)Retire(p);
    }
    else
    {
        if(!effect&&kind==157)Source41LobberEffect(p,0,x,y);
        Retire(p);
    }
    return true;
}
}
bool ApplyNativeLobberImpact(Projectile* projectile, Zombie* primary)
{
 if(NativeSourceCabbageFume1369HitBlocked41(projectile,primary))return true;
 NativeSourceThrowHit1369Scope41 cabbageFumeScope41(projectile,primary);

    if(ApplyNativeGeneratedLobber41Impact(projectile,primary))return true;
    if(ApplyNativeGeneratedKernel41Impact(projectile,primary))return true;
    if (!IsNativeLobberProjectile(projectile)) return false;
    if (!Host(projectile) || projectile->mDead) return true;
    if (primary && (!Normal(primary) || primary->mBoard != projectile->mBoard || primary->mRow != projectile->mRow)) return true;
    if(Source41LobberImpact(projectile,primary))return true;
    if(ApplyNativeCannon268LittleGoldImpact(projectile))return true;
    const auto* data = GetNativeProjectileData(projectile);
    const uint16_t kind = data->kind; const int base = data->damage;
    const auto& traits = *FindFusionLobberProjectileTraits(kind); const bool cold = traits.cold;
    const int limit = CapturedLimit(projectile,traits); int hits = 0;
    if (!limit) { Retire(projectile); return true; }
    if(primary && kind==63)
    {
        auto* c=GetNativeContext(projectile->mBoard);
        const auto found=c->rollingHits.find(projectile->mBoard->mProjectiles.DataArrayGetID(projectile));
        if(found!=c->rollingHits.end()&&found->second.count(projectile->mBoard->ZombieGetID(primary)))return true;
    }
    if(primary && kind==63 && GetNativePoisonLevel(primary)>0)
    {
        auto* c=GetNativeContext(projectile->mBoard);
        auto& captured=c->lobberPierceLimits[projectile->mBoard->mProjectiles.DataArrayGetID(projectile)];
        if(captured<(std::numeric_limits<int>::max)())++captured;
    }
    const int activeLimit=kind==63?CapturedLimit(projectile,traits):limit;
    if (primary && activeLimit > 1)
    {
        auto* context = GetNativeContext(projectile->mBoard);
        const uint32_t id = projectile->mBoard->mProjectiles.DataArrayGetID(projectile);
        if (!context || FusionProjectileHitCount(context->rollingHits,id) >= static_cast<std::size_t>(activeLimit)) { Retire(projectile); return true; }
        if (!RememberFusionRollingHit(context->rollingHits,id,projectile->mBoard->ZombieGetID(primary))) return true;
        hits = static_cast<int>(FusionProjectileHitCount(context->rollingHits,id)); // Source increments BEFORE callback.
    }
    float x = 0, y = 0;
    if (!GetNativeLobberProjectileCenter(projectile,x,y)) { Retire(projectile); return true; }
    projectile->PlayImpactSound(primary);
    if (traits.moneyItem)
    {
        const bool emitted = EmitNativeMoneyItem(projectile->mBoard,x,y,traits.moneyItem);
        LawnNet::NetTrace("Fusion native Lobber money projectile=%u payload=%u item=%u ground=%d emitted=%d beforeDamage=1 tick=%d",
            projectile->mNetId,kind,traits.moneyItem,primary?0:1,emitted?1:0,projectile->mBoard->mMainCounter);
    }
    const FusionColdDamageContext context{60};
    if (primary)
    {
        int damage = base;
        if (cold) TryGetFusionLobberColdDamage(base,Frozen(primary),damage);
        if(kind>=61&&kind<=64)TryGetFusionPoisonLobberDamage(kind,base,GetNativePoisonLevel(primary),false,damage);
        if(kind==75&&data->effectVariant && static_cast<float>(primary->mHelmHealth)+GetNativeFusionZombieHealth(primary)<=300.f)damage=1000000;
        primary->TakeDamage(damage,kind==64?2U:cold ? 2U : 1U,cold ? &context : nullptr);
        if(kind>=61&&kind<=64&&kind!=62)AddNativePoisonLevel(primary);
        if(kind==86)NativeWarmAfterDamage(primary);
        if (cold) AddNativeColdLevel(primary,50); // AFTER damage, even a lethal hit on an allocated actor.
        if (traits.butter) ApplyNativeFusionButter(primary,400,kind!=62); // Source direct butter follows primary damage.
        if(kind==62)SetNativePoison(primary,1000);
        LawnNet::NetTrace("Fusion native Lobber primary projectile=%u payload=%u target=%u damage=%d flags=%u coldAfter=%d tick=%d",
            projectile->mNetId,kind,primary->mNetId,damage,cold ? 2U : 1U,cold ? 50 : 0,projectile->mBoard->mMainCounter);
    }
    std::vector<ZombieID> targets;
    const double pixelsY=GetNativeFusionPixelsY(projectile->mBoard);
    const auto areaCenter = FusionLobberSplashCenter(x,y,pixelsY);
    if (traits.splash)
    {
        Zombie* target = nullptr;
        while (projectile->mBoard->IterateZombies(target))
            if (target != primary && Normal(target) && FusionLobberSplashCanAffect(0,target->mRow-projectile->mRow,target->mMindControlled) &&
                FusionLobberAreaTouchesRect(areaCenter.x,areaCenter.y,TargetRect(target),pixelsY)) targets.push_back(projectile->mBoard->ZombieGetID(target));
    }
    int splash = 0;
    int butterTicks = 0;
    if (traits.splash && traits.butter && !targets.empty()) TryGetFusionButterSplashTicks(static_cast<int>(targets.size()),butterTicks);
    if (!targets.empty() && TryGetFusionLobberSplashDamage(base,static_cast<int>(targets.size()),splash,data->melonEnhanced))
        for (const auto id : targets)
            if (auto* target = projectile->mBoard->ZombieTryToGet(id))
            {
                if (!Normal(target)) continue;
                if (cold) AddNativeColdLevel(target,5); // BEFORE current-hit frozen multiplier.
                int damage = splash;
                if (cold) TryGetFusionLobberColdDamage(splash,Frozen(target),damage);
                if(kind==64)TryGetFusionPoisonLobberDamage(kind,splash,GetNativePoisonLevel(target),true,damage);
                if(!ApplyNativeCannon268SplashDamage(projectile,target,damage))
                    target->TakeDamage(damage,2U,cold ? &context : nullptr);
                if(kind==64)AddNativePoisonLevel(target);
                if(kind==86)NativeWarmAfterDamage(target);
                if (butterTicks) ApplyNativeFusionButter(target,butterTicks); // NormalAll damage BEFORE distributed butter.
                LawnNet::NetTrace("Fusion native Lobber secondary projectile=%u payload=%u target=%u count=%zu base=%d damage=%d flags=2 coldBefore=%d tick=%d",
                    projectile->mNetId,kind,target->mNetId,targets.size(),splash,damage,cold ? 5 : 0,projectile->mBoard->mMainCounter);
            }
    if (primary && activeLimit > 1) TryApplyFusionLobberBounce(kind,hits,projectile->mVelX,projectile->mVelZ);
    if (traits.sunReward) EmitFiveSun(projectile,primary == nullptr);
    const auto effect = !traits.splash ? PARTICLE_CABBAGE_SPLAT : cold ? PARTICLE_WINTERMELON : PARTICLE_MELONSPLASH;
    projectile->mApp->AddTodParticle(x,y,projectile->mRenderOrder+1,effect);
    LawnNet::NetBroadcastParticle(projectile->mApp,x,y,projectile->mRenderOrder+1,effect);
    LawnNet::NetTrace("Fusion native Lobber impact projectile=%u payload=%u primary=%u count=%zu splash=%d age=%d center=%.6f,%.6f tick=%d areaCenter=%.6f,%.6f hits=%d limit=%d vx=%.9g vz=%.9g butter=%d sun=%d enhanced=%d",
        projectile->mNetId,kind,primary ? primary->mNetId : 0,targets.size(),splash,projectile->mProjectileAge,x,y,projectile->mBoard->mMainCounter,areaCenter.x,areaCenter.y,
        hits,limit,projectile->mVelX,projectile->mVelZ,butterTicks,traits.sunReward?5:0,data->melonEnhanced?1:0);
    if(primary && kind==71)EmitNativeSuperMelonChildren(projectile,x,y);
    NativeCannon268LobberChildren(projectile,primary);
    if (!primary || activeLimit == 1 || hits >= activeLimit) Retire(projectile);
    return true; // No post-primary award gate; finish this accepted splash once.
}
void NativeLobberPlantRemoved(Plant* plant)
{
    if (!plant) return;
    auto* context = GetNativeContext(plant->mBoard); const auto* data = GetNativePlantData(plant);
    if (context && data && PlantProfile(data->kind)) context->lobberAims.erase(data->instanceToken);
}
namespace {
constexpr uint16_t smallScope41[]={0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,55,84,85,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,200,201,202,203,204,205,206,207,208,209,210,211,212,213,214,215,216,217,218,219,220,221,222,223,224};
bool SmallScope41(uint16_t kind)
{return FusionUsesSource41Zombie(kind)||kind==249||FusionSourceGargFamily41Kind(kind)||std::binary_search(std::begin(smallScope41),std::end(smallScope41),kind);}
bool SmallBoss41(uint16_t kind)
{if(FusionUsesSource41Zombie(kind))return SourceSniper41Boss(kind);switch(kind){case 229:case 230:case 231:case 228:case 244:case 243:case 249:case 43:case 44:case 46:case 212:case 218:case 219:case 220:case 221:case 222:case 223:case 224:return true;default:return false;}}
struct SmallHealth41
{float health=0;int maximum=0,body=0,first=0,firstMax=0,second=0,secondMax=0;};
bool SmallNumber41(float value,float factor,int& out)
{
    const float result=value*factor;
    if(!std::isfinite(value)||value<0||!std::isfinite(result)||result<0||double(result)>(std::numeric_limits<int>::max)())return false;
    out=static_cast<int>(result);return true;
}
bool PrepareSmallHealth41(uint16_t kind,float health,int maximum,int first,int firstMax,int second,int secondMax,float factor,SmallHealth41& out)
{
    if(!std::isfinite(factor)||factor<=0||factor>1)return false;
    SmallHealth41 next;int value=0;
    if(!SmallNumber41(health,factor,value)||!SmallNumber41(float(maximum),factor,next.maximum)||next.maximum<=0||
       !SmallNumber41(float(first),factor,next.first)||!SmallNumber41(float(firstMax),factor,next.firstMax)||
       !SmallNumber41(float(second),factor,next.second)||!SmallNumber41(float(secondMax),factor,next.secondMax))return false;
    next.health=float(value);if(kind!=241&&next.health>next.maximum)return false;
    next.body=NativeSourceZombieLivenessHealth(next.health);out=next;return true;
}
bool SmallFields41(const NativeZombieActionData& d)
{return std::isfinite(d.sourceSmallFactor41)&&(d.sourceIsSmall41?d.sourceSmallFactor41>0&&d.sourceSmallFactor41<=1:d.sourceSmallFactor41==1);}
}
bool NativeSource41ZombieIsSmall(const Zombie* z)
{
    const auto* source=GetNativeSourceZombieData(z);const auto* action=GetNativeZombieActionData(z);
    return source&&SmallScope41(source->kind)&&action&&SmallFields41(*action)&&action->sourceIsSmall41;
}
bool CanApplyNativeSource41ZombieBeSmall(const Zombie* z,float factor)
{
 if(!z||!z->mBoard||!z->mApp||z->mApp->mBoard!=z->mBoard||z->mDead||z->mNetGhost||z->mApp->NetIsClient()||
  !IsNativeFusionBoard(z->mBoard)||z->mBoard->mPaused||!std::isfinite(factor)||factor<=0||factor>1)return false;
 const auto*d=GetNativeSourceZombieData(z);if(!d||!SmallScope41(d->kind))return false;
 if(FusionUsesSource41Zombie(d->kind)&&d->kind==60)return true;
 if(d->kind==37||d->kind==213||FusionUsesSource41Zombie(d->kind)&&d->kind==258)return CanRetireNativeSourceZombie313(const_cast<Zombie*>(z),2);
 const auto*a=GetNativeZombieActionData(z);if(a&&!SmallFields41(*a))return false;
 if((a&&a->sourceIsSmall41)||SmallBoss41(d->kind))return true;
 SmallHealth41 next;return CanProjectNativeSourceSmall41(z->mBoard,d->kind)&&
  PrepareSmallHealth41(d->kind,d->health,z->mBodyMaxHealth,z->mHelmHealth,z->mHelmMaxHealth,z->mShieldHealth,z->mShieldMaxHealth,factor,next);
}
bool ApplyNativeSource41ZombieBeSmallImpl41(Zombie* z,float factor,bool allocated)
{
    if(!z||!z->mBoard||!z->mApp||z->mApp->mBoard!=z->mBoard||!IsNativeFusionBoard(z->mBoard)||
       z->mApp->NetIsClient()||z->mNetGhost||(z->mDead&&!allocated)||z->mApp->mGameScene!=SCENE_PLAYING||z->mBoard->mPaused||
       !std::isfinite(factor)||factor<=0||factor>1)return false;
    auto* board=z->mBoard;const auto uid=board->mZombies.DataArrayGetID(z);
    auto* source=GetNativeSourceZombieData(z);
    if(!uid||board->mZombies.DataArrayTryToGet(uid)!=z||!source||!SmallScope41(source->kind)||
       !NativeSourceZombieDataValid(*source,z->mBodyMaxHealth))return false;
    // Genuine slot77 overrides execute before the base guard and do not set isSmall.
    if(FusionUsesSource41Zombie(source->kind)&&source->kind==60)return true;
    if(source->kind==37||source->kind==213||FusionUsesSource41Zombie(source->kind)&&source->kind==258)
        return allocated&&z->mDead||CanRetireNativeSourceZombie313(z,2)&&RetireNativeSourceZombie313(z,2);
    const auto* current=GetNativeZombieActionData(z);
    if(current&&!SmallFields41(*current))return false;
    if((current&&current->sourceIsSmall41)||SmallBoss41(source->kind))return true;
    if(!CanProjectNativeSourceSmall41(board,source->kind))return false;
    SmallHealth41 next;
    if(!PrepareSmallHealth41(source->kind,allocated&&source->health<0?0:source->health,z->mBodyMaxHealth,z->mHelmHealth,z->mHelmMaxHealth,
        z->mShieldHealth,z->mShieldMaxHealth,factor,next))return false;
    if(allocated&&source->health<0){const float hp=std::trunc(source->health*factor);if(!std::isfinite(hp))return false;next.health=hp;next.body=NativeSourceZombieLivenessHealth(hp);}
    const float scale=z->mScaleZombie*factor;
    if(!std::isfinite(scale)||scale<=0||scale>8)return false;
    float oldX=0,oldY=0,newX=0,newY=0;
    if(!z->GetShadowCenter(oldX,oldY))return false;
    // GetShadowCenter/GetDrawPos/GetShadowDrawParams are synchronous read-only
    // queries. The probe restores the only temporary field before any return.
    bool projected=false;
    {
        struct RestoreScale { Zombie* zombie;float value;~RestoreScale(){zombie->mScaleZombie=value;} } restore{z,z->mScaleZombie};
        z->mScaleZombie=scale;projected=z->GetShadowCenter(newX,newY);
    }
    const float x=z->mPosX+oldX-newX,y=z->mPosY+oldY-newY;
    if(!projected||!std::isfinite(x)||!std::isfinite(y)||double(x)<(std::numeric_limits<int>::min)()||
       double(x)>(std::numeric_limits<int>::max)()||double(y)<(std::numeric_limits<int>::min)()||double(y)>(std::numeric_limits<int>::max)())return false;
    auto* action=allocated&&z->mDead?&GetNativeContext(board)->zombieActions.try_emplace(uid).first->second:GetOrCreateNativeZombieActionData(z);
    if(!action||board->mZombies.DataArrayTryToGet(uid)!=z)return false;
    source=GetNativeSourceZombieData(z);if(!source)return false;
    source->health=next.health;z->mBodyMaxHealth=next.maximum;z->mBodyHealth=next.body;
    z->mHelmHealth=next.first;z->mHelmMaxHealth=next.firstMax;z->mShieldHealth=next.second;z->mShieldMaxHealth=next.secondMax;
    z->mScaleZombie=scale;z->mPosX=x;z->mPosY=y;z->mX=int(x);z->mY=int(y);
    action->scale=scale;action->sourceIsSmall41=true;action->sourceSmallFactor41=factor;
    // Armor enum/presence/stage, originspeed, clocks, RNG and other action fields remain unchanged.
    return true;
}
bool ApplyNativeSource41ZombieBeSmall(Zombie*z,float factor)
{return ApplyNativeSource41ZombieBeSmallImpl41(z,factor,false);}
bool ApplyNativeSource41ZombieBeSmallAllocated41(const NativePoisonRecipient41&recipient,float factor)
{auto*z=ResolveNativePoisonRecipient41(recipient);return z&&ApplyNativeSource41ZombieBeSmallImpl41(z,factor,true);}
}
#include "FusionNativeThrowLandEvent17_41.inc"
