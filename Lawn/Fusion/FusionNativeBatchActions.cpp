#include "FusionNativeProjection313.h"
#include "FusionSourceZombieTypes313.h"
#include "FusionNativePainting210_41.h"
#include "FusionNativeUltimatePortalNut945_41.h"
#include "FusionNativeDeathChomper956_41.h"
#include "FusionNativeBamboo41.h"
#include "FusionNativePinkOnion973_41.h"
#include "FusionNativeThornsAloes1409_41.h"
#include "FusionNativeSquashPumpkin1202_41.h"
#include "FusionNativePuffSquash1370_41.h"
#include "FusionSourcePuffSquash1370_41Rules.h"
#include "FusionNativeSunStar1307_41.h"
#include "FusionSourceUmbrella41.generated.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativeSquashRemainder41.h"
#include "FusionSourceSquashRemainder41Art.h"
#include "FusionNativeHeavyZombie313BBridge.h"
#include "FusionSourceSquashRemainder41Graph.h"
#include "FusionNativeGoldSquashShadow41.h"
#include "FusionNativeSeaPot1460_41.h"
#include "FusionNativeCabbageCaltrop1417_41.h"
#include "FusionNativeBigSpike1487_41.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativeSquashTail4_41.h"
#include "FusionNativeThrowLandEvent17_41.h"
#include "FusionSourceCabbageCaltrop1417_41Rules.h"
#include "FusionSourceSetBulletChild41.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionNativeLobber.h"
#include "FusionNativeFireActionBatch.h"
#include <bit>
#include "FusionNativeFrozenPlant41.h"
#include "FusionNativeWallNut41.h"
#include "FusionNativeLotusAloes1227_41.h"
#include "FusionNativeLantern41.h"
#include "FusionNativeEffects269.h"
#include "FusionSourcePumpkin41Rules.h"
#include "FusionNativeWaterPlants267.h"
#include "FusionPuffSpread377Rules.h"
#include "FusionNativeReactive41.h"
#include "FusionNativeSnowBasic41.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeChomper268.h"
#include "FusionNativeCompanions269.h"
#include "FusionNativeStar269.h"
#include "FusionNativeRollingProjectile.h"
#include "FusionSourceChomper41Rules.h"
#include "FusionNativeSourceLaunch41.h"
#include "FusionSourceCaltrop41Rules.h"
#include "FusionSourceThreeSpike41Rules.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativeProducer.h"
#include "FusionNativeMoney.h"
#include "../Coin.h"
#include "FusionNativeVisual.h"
#include "FusionNativeIronStrike41.h"
#include "FusionSourceSquash41Rules.h"
#include "FusionSourceZombieBossCategories41.h"
#include "FusionNativeWorldRemainder269.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativePlantDamage.h"
#include "FusionShulk268Rules.h"
#include "FusionMiasmaCollision41.h"
#include "FusionNativeTravelConsumers369.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeProjectileBuff369.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativeCornFume41.h"
#include "FusionNativeZombies.h"
#include "FusionMiasmaCollision41.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativeEatEffect41.h"
#include "FusionNativeGarlic.h"
#include "FusionNativePoison.h"
#include "FusionSourceBamboo41Rules.h"
#include "FusionNativeCherryShooter.h"
#include "FusionNativeExtras268.h"
#include "FusionNativeSummonPlants269.h"
#include "FusionNativeLastPlants269.h"
#include "FusionNative.h"
#include "FusionNativeGoldScaryPot220_41.h"
#include "FusionNativeAdventure273.h"
#include "FusionNativeZombie313Dispatch.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativePlacement.h"
#include "FusionNativeBasePlants.h"
#include "FusionNativeFire.h"
#include "FusionNativeCold.h"
#include "FusionNativeButter.h"
#include "FusionNativeWater268.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeAction266.h"
#include "NativeSpecialZombie269.h"
#include "FusionNativeZombieVisual.h"
#include "FusionStraightProjectileRules.h"
#include "FusionSplitShooterRules.h"
#include "FusionNativeDefender.h"
#include "FusionBasePlantRules.h"
#include "FusionCherryShooterRules.h"
#include "../Board.h"
#include "../GridItem.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include "../../Resources.h"
#include "../../Sexy.TodLib/Reanimator.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../Sexy.TodLib/TodFoley.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <vector>

namespace LawnFusion
{
namespace
{
bool Host(const GameObject* object)
{
    return object && object->mApp && object->mBoard && object->mApp->mBoard == object->mBoard &&
        !object->mNetGhost && !object->mApp->NetIsClient() && IsNativeFusionBoard(object->mBoard) &&
        NativeFusionBackgroundValid(static_cast<uint8_t>(object->mBoard->mBackground)) && !object->mBoard->mPaused &&
        object->mApp->mGameScene == SCENE_PLAYING;
}
bool Normal(Zombie* zombie)
{
    return Host(zombie) && !zombie->mDead && !zombie->IsDeadOrDying() &&
        IsNativeFusionGroundZombie(zombie) && !zombie->mMindControlled &&
        !zombie->IsFlying() && (!GetNativeSourceZombieData(zombie) || !zombie->mOnHighGround) &&
        NativeFusionGroundTerrainAllowed(static_cast<uint8_t>(zombie->mBoard->mBackground),zombie->mRow,zombie->mInPool);
}
bool Ground(Plant* plant,float& x,float& y) { return plant && plant->GetShadowCenter(x,y); }
bool Touches(Plant* plant,Zombie* zombie,bool attack)
{
    float x=0,y=0; FusionBatchArea area;
    const auto* data=GetNativePlantData(plant);
    if (!data || !Ground(plant,x,y) || !TryMakeFusionBatchArea(data->kind,x,y,attack,area)) return false;
    const auto rect=zombie->GetZombieRect();
    return FusionBatchAreaTouchesRect(area,rect.mX,rect.mY,rect.mWidth,rect.mHeight);
}
void Play(Plant* plant,const char* state,int ticks,bool loop=false)
{
    auto* body=plant->mApp->ReanimationTryToGet(plant->mBodyReanimID);
    if (!body || !body->TrackExists(state)) return;
    int start=0,count=0; body->GetFramesForLayer(state,start,count);
    plant->PlayBodyReanim(state,loop?REANIM_LOOP:REANIM_PLAY_ONCE_AND_HOLD,0,
        (std::max)(count,1)*100.0f/(std::max)(ticks,1));
}
bool Source41SunProjectile(const Projectile* p)
{
    const auto* data=GetNativeProjectileData(p);
    return data && data->kind==8 && NativeProjectileValidationDamage369(*data)==30 &&
        !data->specialType && !data->effectVariant && !data->isZombieBullet && !data->fireState &&
        FusionUsesSource41Plant(1000) && NativeProjectileMetadataValid(*data,p->mProjectileType,p->mMotionType);
}
bool Source41ReplacementProjectile(const Projectile* p)
{
    const auto* data=GetNativeProjectileData(p);
    return data && !data->isZombieBullet && !data->effectVariant &&
        (data->kind==105 || data->kind==108 || data->kind==109) &&
        (FusionUsesSource41Plant(1052) || FusionUsesSource41Plant(902)) &&
        NativeProjectileMetadataValid(*data,p->mProjectileType,p->mMotionType);
}
bool Source41SharedSplitProjectile(const Projectile* p)
{
    const auto* data=GetNativeProjectileData(p);
    return data&&(((data->kind==206||data->kind==153||data->kind==154)&&data->sourceRevision41)||(FusionSource41SharedProjectile(data->kind)&&(data->kind==177||(data->kind==175&&data->sourceRevision41))))&&
        NativeProjectileMetadataValid(*data,p->mProjectileType,p->mMotionType);
}
bool Source41ThreeProjectile(const Projectile* p)
{
    const auto* data=GetNativeProjectileData(p);
    if (!data || data->isZombieBullet || data->effectVariant || p->mMotionType!=MOTION_THREEPEATER ||
        !NativeProjectileMetadataValid(*data,p->mProjectileType,p->mMotionType)) return false;
    // These phase tuples have only these current native producers. Require the
    // complete producer closure, rather than change an unreviewed producer
    // which happens to share its payload. No caster field or wire is invented.
    if (Source41ReplacementProjectile(p)||Source41SharedSplitProjectile(p)) return true;
    if(data->sourceRevision41&&data->kind==0&&data->sourceFromType41==1271&&data->sourceMovingWay41==2)return true;
    if ((data->kind==0 || data->kind==15 || data->kind==97) &&
        (data->specialType==kFusionThreeUpper || data->specialType==kFusionThreeLower))
        return FusionUsesSource41Plant(14) && FusionUsesSource41Plant(1058) &&
            FusionUsesSource41Plant(1055) && (data->kind==0 || FusionUsesSource41Plant(1182));
    return false;
}

const FusionBatchActionProfile* Profile(const Plant* plant)
{
    const auto* data=GetNativePlantData(plant);
    return data?FindFusionBatchActionProfile(data->kind):nullptr;
}
const FusionShooterTimingProfile* Timing(const Plant* plant)
{
    const auto* data=GetNativePlantData(plant);
    return data?FindFusionBatchTimingProfile(data->kind,data->kind==1025 && plant->mState==STATE_KERNELPULT_BUTTER):nullptr;
}
void Particle(Board* board,float x,float y,ParticleEffect effect)
{
    board->mApp->AddTodParticle(x,y,static_cast<int>(RENDER_LAYER_TOP),effect);
    LawnNet::NetBroadcastParticle(board->mApp,x,y,static_cast<int>(RENDER_LAYER_TOP),effect);
}
void FireRow(Board* board,int row,int damage=1800,bool fix=false)
{
    if (row<0 || row>=GetNativeFusionRowCount(board) || damage!=1800) return;
    NativeDefenderElementPulse(board,FusionDefenderElement::Fire,row);
    NativeMachine268Element(board,row,2);
    // Admission is made once by the source event. Last-kill awards do not cancel
    // its remaining victims, ladder cleanup, or adjacent source continuations.
    std::vector<ZombieID> victims; Zombie* zombie=nullptr;
    while (board->IterateZombies(zombie))
        if (Normal(zombie) && zombie->mRow==row) victims.push_back(board->ZombieGetID(zombie));
    for (auto id:victims) if ((zombie=board->ZombieTryToGet(id)) && Normal(zombie))
    { NativeWarmAfterDamage(zombie); ApplyNativeFusionCherryDamage(zombie); }
    GridItem* item=nullptr;
    while (board->IterateGridItems(item))
        if (!item->mDead && item->mGridItemType==GRIDITEM_LADDER && item->mGridY==row) item->GridItemDie();
    board->DoFwoosh(row);
    LawnNet::NetBroadcastFwoosh(board->mApp,row);
    board->mIceTimer[row]=(std::min)(board->mIceTimer[row],20);
    board->mApp->PlayFoley(FOLEY_JALAPENO_IGNITE);
    // Source fix reaches Charred's fallback TakeDamage. In bounded sourceD2,
    // it changes no multiplier; the existing1800 Charred helper is identical.
    LawnNet::NetTrace("Fusion native FireRow row=%d damage=%d fix=%d tick=%d",row,damage,fix?1:0,board->mMainCounter);
}
Zombie* Acquire(Plant* plant,bool close)
{
    float px=0,py=0; if (!Ground(plant,px,py)) return nullptr;
    const auto kind=GetNativePlantData(plant)->kind;
    if(FusionUsesSource41Plant(kind)&&IsFusionAction266Gloom(kind)){
        Zombie* z=nullptr;while(plant->mBoard->IterateZombies(z))if(NativeAction266GloomAcquire(plant,z))return z;
        return nullptr;
    }
    const double vision=plant->mBoard->GetCellCenterX(plant->mBoard->GetColumnCount()-1,plant->mRow)+1.85*kFusionBasePixelsX;
    Zombie* zombie=nullptr; Zombie* nearest=nullptr; float nearestX=0;
    while (plant->mBoard->IterateZombies(zombie))
    {
        float x=0,y=0;
        if (!Normal(zombie) || !zombie->GetShadowCenter(x,y) ||
            !(IsFusionAction266Gloom(kind)?NativeAction266GloomAcquire(plant,zombie):
            FusionBatchShooterCanAcquire(kind,GetNativeFusionZombieStatus(zombie),zombie->mRow-plant->mRow,false,false,x-px,vision-px)) ||
            (close && x-px>=7*kFusionBasePixelsX)) continue;
        if (!nearest || x<nearestX) { nearest=zombie; nearestX=x; }
    }
    return nearest;
}
bool NearScaredy(Plant* plant)
{
    Zombie* zombie=nullptr;
    while (plant->mBoard->IterateZombies(zombie))
        if (Normal(zombie) && (GetNativePlantData(plant)->kind!=1171 || zombie->mRow==plant->mRow) && Touches(plant,zombie,false)) return true;
    return false;
}
void FreezeScaredyArea(Plant* plant)
{
    float x=0,y=0;
    if (!Ground(plant,x,y)) return;
    std::vector<ZombieID> targets; Zombie* zombie=nullptr;
    while (plant->mBoard->IterateZombies(zombie))
        if (Normal(zombie) && std::abs(zombie->mRow-plant->mRow)<=1 && Touches(plant,zombie,true))
            targets.push_back(plant->mBoard->ZombieGetID(zombie));
    bool hit=false;
    for (auto id:targets)
        if ((zombie=plant->mBoard->ZombieTryToGet(id)) && Normal(zombie) && ApplyNativeColdFreeze(zombie,400))
        { zombie->TakeDamage(20,2U); hit=true; }
    Particle(plant->mBoard,x,y,PARTICLE_ICE_TRAP);
    if (hit) plant->mApp->PlayFoley(FOLEY_FROZEN);
    LawnNet::NetTrace("Fusion native Scaredy freeze plant=%u targets=%zu tick=%d",plant->mNetId,targets.size(),plant->mBoard->mMainCounter);
}
bool UpdateScaredyFear(Plant* plant,bool nearby)
{
    const auto* data=GetNativePlantData(plant);
    FusionScaredyFearTiming timing;
    if (!TryGetFusionScaredyFearTiming(data->kind,data->animationSpeed,timing)) return false;
    if (plant->mState==STATE_SCAREDYSHROOM_LOWERING)
    {
        if (plant->mStateCountdown==timing.lowering-timing.event) FreezeScaredyArea(plant);
        if (!plant->mStateCountdown)
        { plant->mState=STATE_SCAREDYSHROOM_SCARED; Play(plant,"anim_scaredidle",100,true); }
    }
    else if (plant->mState==STATE_SCAREDYSHROOM_SCARED)
    {
        if (!nearby)
        { plant->mState=STATE_SCAREDYSHROOM_RAISING; plant->mStateCountdown=timing.raising; Play(plant,"anim_raise",timing.raising); }
    }
    else if (plant->mState==STATE_SCAREDYSHROOM_RAISING)
    {
        if (!plant->mStateCountdown) { plant->mState=STATE_NOTREADY; plant->PlayIdleAnim(15); }
    }
    else if (nearby)
    { plant->mState=STATE_SCAREDYSHROOM_LOWERING; plant->mStateCountdown=timing.lowering; Play(plant,"anim_lower",timing.lowering); }
    return true;
}
bool Emit(Plant* plant,uint16_t kind,int row,uint8_t phase=0)
{
    auto* board=plant->mBoard;
    if (row<0 || row>=GetNativeFusionRowCount(board) || board->mProjectiles.mSize>=board->mProjectiles.mMaxSize) return false;
    float x=0,y=0; if (!Ground(plant,x,y)) return false;
    const auto* profile=Profile(plant); if (!profile) return false;
    // Full source hierarchy nominal-resting Shoot minus Shadow, plus the
    // callback's explicitX+.1. Animated mouth blending remains native art.
    x+=static_cast<float>(profile->muzzleXFromShadow*kFusionBasePixelsX);
    y-=static_cast<float>(profile->muzzleYFromShadow*GetNativeFusionPixelsY(board));
    const auto sourceKind=GetNativePlantData(plant)->kind;
    if (FusionUsesSource41Plant(sourceKind))
    {
        if (!GetNativeSourcePlantNodePoint(plant,FindFusionSource41ShooterTimingProfile(sourceKind)->muzzleNodePath,x,y)) return false;
        x+=float(.1*kFusionBasePixelsX);
    }
    const auto* straight=FindFusionStraightProjectileProfile(kind);
    const ProjectileType carrier=straight ? straight->nativeType : kind==0 ? PROJECTILE_PEA : PROJECTILE_PUFF;
    auto* p=board->AddProjectile(static_cast<int>(x-20),static_cast<int>(y-20),plant->mRenderOrder-1,row,carrier);
    if (!p) return false;
    if (FusionUsesSource41Plant(sourceKind))
    { p->mPosX=x-20; p->mPosY=y-20; p->mX=int(p->mPosX); p->mY=int(p->mPosY); }
    p->mMotionType=phase?MOTION_THREEPEATER:MOTION_STRAIGHT;
    p->mDamageRangeFlags=plant->GetDamageRangeFlags(WEAPON_PRIMARY);
    p->mVelX=kFusionPuffPixelsPerTick; p->mVelY=p->mVelZ=p->mAccZ=0;
    p->mShadowY=static_cast<float>(board->GridToPixelY(plant->mPlantCol,row)+50);
    NativeProjectileData data; data.kind=kind;
    data.damage=20;if(FusionUsesSource41Plant(sourceKind)&&!GetNativeSourceAttackDamage41(plant,data.damage)){p->Die();return false;} data.specialType=phase;
    if(FusionUsesSource41Plant(sourceKind)&&
       ((phase!=0&&phase!=kFusionThreeUpper&&phase!=kFusionThreeLower)||!PrepareNativeProjectileSource41(data,sourceKind,phase?2:0))){p->Die();return false;}
    if (kind==13) data.effectVariant=static_cast<uint8_t>(RandRangeInt(0,6));
    if (!AttachNativeTravelProjectile369(plant,p,data)) { p->Die(); return false; }
    LawnNet::NetTrace("Fusion native Batch projectile plant=%u kind=%u id=%u payload=%u row=%d phase=%u variant=%u damage=%d",
        plant->mNetId,GetNativePlantData(plant)->kind,p->mNetId,kind,row,phase,data.effectVariant,data.damage);
    return true;
}
bool SourceCaltropCurrent41(const NativePlant41Key& key)
{const auto* c=key.app&&key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial?GetNativeContext(key.board):nullptr;return c&&c->epoch==key.epoch&&!c->adventureTeardown;}
bool SourceCaltropTouches41(const NativePlant41Key& key,float x,float y,Zombie* z,bool attack,bool car=false)
{
 if(key.kind==1487){
  const double px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(key.board);const double cx=x+.67*px,cy=y-.5*py;
  std::array<MiasmaPoint41,8>points{};uint8_t n=0;bool enabled=false,hit=false;
  return QueryNativeSourceRawRootCollider41(z,points,n,enabled)&&enabled&&FusionShulkBoxPolygon41(cx-px,cy-py,cx+px,cy+py,{points.data(),n},hit)&&hit;
 }
 const bool direct=attack&&(key.kind==970||key.kind==1238||key.kind==1062||key.kind==1063||key.kind==1180);
 const bool fume=key.kind==1438&&!car;
 const double px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(key.board),cx=x+(fume?3.5*px:direct?0:.5*px),halfX=fume?3.5*px:.5*px,halfY=direct?.5*py:py;
 std::array<MiasmaPoint41,8> points;uint8_t n=0;bool enabled=false,touches=false;
 return QueryNativeMiasmaRootCollider41(z,points,n,enabled)&&enabled&&FusionShulkBoxPolygon41(cx-halfX,y-halfY,cx+halfX,y+halfY,{points.data(),n},touches)&&touches;
}
bool SourceCaltrop41(const Plant* p)
{const auto* d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&FindSourceCaltrop41Profile(d->kind);}
bool SourceCaltropReady41(Plant* p)
{
 NativePlant41Key key;float x=0,y=0;if(!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 Zombie* z=nullptr;while(key.board->IterateZombies(z))if(const auto* d=GetNativeSourceZombieData(z);d&&!z->mDead&&!z->mNetGhost&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&z->mRow==p->mRow&&(key.kind==1438?SourceCaltrop41FumeTarget(GetNativeFusionZombieStatus(z),z->mMindControlled):((key.kind==1415&&GetNativeFusionZombieStatus(z)==10)||SourceCaltrop41Target(GetNativeFusionZombieStatus(z),z->mMindControlled)))&&SourceCaltropTouches41(key,x,y,z,false))return true;
 return false;
}
bool SourceSuperCaltropStrike41(Plant* p)
{
 NativePlant41Key key;float x=0,y=0;
 if(!TryBindNativePlant41(p,key)||!SourceCaltropCurrent41(key)||!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 std::vector<uint32_t> targets,order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(z&&d&&!z->mDead&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&z->mRow==p->mRow&&
     SourceBamboo41LandStatus(GetNativeFusionZombieStatus(z))&&SourceCaltropTouches41(key,x,y,z,true))targets.push_back(uid);
 }
 bool hit=false;
 for(auto uid:targets){
  if(!SourceCaltropCurrent41(key))return true;
  p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*owner=GetNativePlantData(p);
  if(!p||!owner||owner->kind!=970||owner->instanceToken!=key.instanceToken)return true;
  auto*z=key.board->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead)continue;
  NativePoisonRecipient41 target;if(!CaptureNativePoisonRecipient41(z,target))return false;
  int raw=0;if(!GetNativeSourceAttackDamage41(p,raw)||!ApplyNativeSourceTypedDamage41(z,4,raw,970,false))return false;
  hit=true;if(!SourceCaltropCurrent41(key))return true;
  (void)ApplyNativeSourceKnockBackAllocated41(target,.2f);
  p=key.board->mPlants.DataArrayTryToGet(key.fullUid);auto*d=GetNativePlantData(p);
  if(!p||!d||d->kind!=970||d->instanceToken!=key.instanceToken)return true;
  // The actual field counts recipients, including lethal hits, not attack cycles.
  if(++d->sourceAttributeCount41>=3){d->sourceAttributeCount41=0;
   z=key.board->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead)(void)ApplyNativeFusionButter(z,100,true);
  }
 }
 if(hit&&SourceCaltropCurrent41(key))LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 return true;
}
bool SourceObsidianSpike906Attribute41(const NativePlant41Key& key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p||key.kind!=906||!SourceCaltrop41(p))return false;
 auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;
 if(!c||!TryAssignSourceAttributeCountdown41(*c,15.f,next))return false;*c=next;
 // Actual ObsidianSpike.AttributeEvent: countdown15, virtual Recover500.
 return RecoverNativeSourcePlant41(p,500);
}
bool SourceCaltropStrike41(Plant* p)
{
 if(const auto*d=GetNativePlantData(p);d&&d->kind==970&&FusionUsesSource41Plant(970))return SourceSuperCaltropStrike41(p);
 NativePlant41Key key;float x=0,y=0;
 if(!SourceCaltrop41(p)||!TryBindNativePlant41(p,key)||!NativeSourcePlantDamage41WorldSupported(key.board)||!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;const int row=p->mRow,type=key.kind==1180?5:key.kind==1438?1:4;
 std::vector<uint32_t> victims,cars;Zombie* z=nullptr;
 while(key.board->IterateZombies(z))
 {
  const auto* d=GetNativeSourceZombieData(z);if(!d||z->mDead||z->mNetGhost||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mRow!=row)continue;
  if((key.kind==1438?SourceCaltrop41FumeTarget(GetNativeFusionZombieStatus(z),z->mMindControlled):((key.kind==1415&&GetNativeFusionZombieStatus(z)==10)||SourceCaltrop41Target(GetNativeFusionZombieStatus(z),z->mMindControlled)))&&SourceCaltropTouches41(key,x,y,z,true))victims.push_back(key.board->mZombies.DataArrayGetID(z));
  if(SourceCaltrop41Driver(d->kind)&&GetNativeFusionZombieStatus(z)!=1&&SourceCaltropTouches41(key,x,y,z,false,true))cars.push_back(key.board->mZombies.DataArrayGetID(z));
 }
 for(auto uid:victims)if((z=key.board->mZombies.DataArrayTryToGet(uid)))
 {
  if(!CanApplyNativeSourceTypedDamage41(z,type,raw,key.kind,false))return false;
  if(key.kind==1418&&!CanApplyNativeSourceLaunch41(z))return false;
  const auto* d=GetNativeSourceZombieData(z);
  if(key.kind==1438&&d&&SourceCaltrop41Driver(d->kind)&&!SourceCaltrop41Boss(d->kind))
  {
   const int extra=int(float(int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth+z->mShieldMaxHealth)*.3f);
   if(!CanApplyNativeSourceTypedDamage41(z,4,extra,key.kind,false))return false;
  }
 }
 if(key.kind==1415&&(key.board->mProjectiles.mSize+3>key.board->mProjectiles.mMaxSize||!EnsureNativeProjectileVisuals(key.board,37)))return false;
 if(key.kind==1063&&!victims.empty()&&!CanEmitNativeSourceCaltropSquash41(p,x,y))return false;
 if(key.kind==1419&&!NativeSourceSunCoinCanFit41(key.board,1))return false;
 // Existing native virtual KillByCaltrop bridge owns vehicle caps and death.
 // Capture the whole damage pass before native Die retires the short plant.
 for(auto uid:cars)
 {
  if(!SourceCaltropCurrent41(key))return true;z=key.board->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead)continue;
  if(GetNativeSourceZombieData(z)->kind==18)HandleNativeSpecialZombie269DriverCaltrop(z);else NativeZombie313Caltrop(z);
  if(!SourceCaltropCurrent41(key))return true;LawnNet::NetPlaySourceSound284(key.app,77,.5f,1.f);
  if((p=ResolveNativeAttributePlant41(key)))
  {if(SourceCaltrop41Rock(key.kind))ApplyNativeSourcePlantDamage(p,50,0);else p->Die(0);}
 }
 for(auto uid:victims)
 {
  if(!SourceCaltropCurrent41(key))return true;z=key.board->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead)continue;
  if(!ApplyNativeSourceTypedDamage41(z,type,raw,key.kind,false))return false;
  if(!SourceCaltropCurrent41(key))return true;z=key.board->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead)continue;
  if(key.kind==1418)ApplyNativeSourceLaunch41(z);
  else if(key.kind==1438)
  {
   const auto* d=GetNativeSourceZombieData(z);
   if(d&&SourceCaltrop41Driver(d->kind)&&!SourceCaltrop41Boss(d->kind))
   {
    const int extra=int(float(int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth+z->mShieldMaxHealth)*.3f);
    ApplyNativeSourceTypedDamage41(z,4,extra,key.kind,false);
   }
  }
  else if(key.kind==1238)(void)SetNativeSourceKelped41(z,2.f,true);
  else if(key.kind==1063)ApplyNativeSourceCaltropKnockBack41(z,.2f);
  else if(key.kind==1062||key.kind==1075)NativeWarmAfterDamage(z);
  else if(key.kind==1180)AddNativeColdLevel(z,10,0);
  else if(key.kind==1074){ApplyNativeColdSlowFor41(z,1500,0);if(SourceCaltropCurrent41(key)&&(z=key.board->mZombies.DataArrayTryToGet(uid))&&!z->mDead)AddNativeColdLevel(z,5,0);}
 }
 if(!SourceCaltropCurrent41(key))return true;
 if(!victims.empty())LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if(key.kind==1415)
 {
  auto* rawParent=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto* d=GetNativePlantData(rawParent);
  if(rawParent&&d&&d->kind==key.kind&&d->instanceToken==key.instanceToken)
   for(int angle:{60,90,120})
   {
    if(!SourceCaltropCurrent41(key))return true;
    auto* liveParent=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto* liveData=GetNativePlantData(liveParent);
    if(!liveParent||!liveData||liveData->kind!=key.kind||liveData->instanceToken!=key.instanceToken)return true;
    SpawnNativeSourceCactusFree41(liveParent,x,y,float(angle)*.017453292f,raw);
   }
 }
 if(key.kind==1063&&!victims.empty())
 {
  // Plant.Die keeps its allocated generation and metadata until Board cleanup.
  // Source Unity Destroy likewise permits this synchronous derived continuation.
  auto* rawParent=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto* d=GetNativePlantData(rawParent);
  if(rawParent&&d&&d->kind==key.kind&&d->instanceToken==key.instanceToken)
      EmitNativeSourceCaltropSquash41(rawParent,x,y,raw);
 }
 if(key.kind==1419)
 {
  // Accepted continuation may outlive the last-kill award and its parent.
  // Use the same native Coin allocation/value receiver as Producer13 sun.
  if(auto* coin=key.board->AddCoin(int(x),int(y),COIN_SMALLSUN,COIN_MOTION_FROM_PLANT,SEED_NONE,5))AttachNativeCoinValue(key.board,coin,5);
 }
 return true;
}
void HitArea(Plant* plant,bool squash)
{
    const uint16_t kind=GetNativePlantData(plant)->kind;
    const auto* strike=squash?nullptr:FindFusionCaltropStrikeProfile(kind);
    if (!squash && !strike) return;
    const int damage=squash?1800:strike->damage;
    Zombie* zombie=nullptr; std::vector<ZombieID> targets;
    while (plant->mBoard->IterateZombies(zombie))
        if (Normal(zombie) && zombie->mRow==plant->mRow && Touches(plant,zombie,true)) targets.push_back(plant->mBoard->ZombieGetID(zombie));
    if(kind==17&&!squash)
    {
        // Caltrop.AnimAttack invokes its real KillCar before Damage4. Capture
        // ordinary targets first: native Die retires metadata immediately,
        // whereas Unity's method continues after its deferred Destroy.
        float x=0,y=0;
        // Both source overlap passes use Plant.shadow (+0x50), not self root.
        if(Ground(plant,x,y))
        {
            std::vector<ZombieID> drivers;Zombie* driver=nullptr;
            const double px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(plant->mBoard);
            while(plant->mBoard->IterateZombies(driver))
                if(Normal(driver)&&driver->mRow==plant->mRow)
                {
                    bool touches=IsNativeSpecialZombie269Vehicle(driver)&&
                        NativeSpecialZombie269VehicleTouchesRect(driver,GetNativeSourceZombie269NodePoint,x-px*.5,y-py*.5,px,py);
                    const auto* source=GetNativeSourceZombieData(driver);
                    if(source&&(source->kind==16||source->kind==31))
                    {
                        // The shared typed rect uses the actual303 source box,
                        // never a NORMAL/ZAMBONI carrier rectangle.
                        const auto body=driver->GetZombieRect();
                        touches=body.mWidth>0&&body.mHeight>0&&body.mX<=x+px*.5&&body.mX+body.mWidth>=x-px*.5&&
                            body.mY<=y+py*.5&&body.mY+body.mHeight>=y-py*.5;
                    }
                    if(touches)drivers.push_back(plant->mBoard->ZombieGetID(driver));
                }
            for(auto driverId:drivers)if((driver=plant->mBoard->ZombieTryToGet(driverId))&&Normal(driver))
            {
                if(GetNativeSourceZombieData(driver)->kind==18)HandleNativeSpecialZombie269DriverCaltrop(driver);
                else NativeZombie313Caltrop(driver);
                // Source14's inherited KillByCaltrop is empty; the spike still
                // consumes itself and continues its already captured Damage4.
                plant->mApp->PlayFoley(FOLEY_TIRE_POP);
                LawnNet::NetTrace("Fusion source Caltrop KillCar plant=%u kind=%u driver=%u source=%u tick=%d",
                    plant->mNetId,kind,driver->mNetId,GetNativeSourceZombieData(driver)->kind,plant->mBoard->mMainCounter);
                if(!plant->mDead)plant->Die();
            }
        }
    }
    for (auto id:targets) if ((zombie=plant->mBoard->ZombieTryToGet(id)) && Normal(zombie))
    {
        // IceShieldless5 bypasses the shield, then sets slow before helmet/body.
        // The Caltrop callback has no projectile-style frozen damage multiplier.
        if (strike && strike->coldLevelsAfterDamage>0) ApplyNativeColdSlow(zombie);
        zombie->TakeDamage(damage,FusionBatchDamageFlags(kind));
        // This admitted hit may have killed the still-allocated generation.
        if (strike && strike->coldLevelsAfterDamage>0) AddNativeColdLevel(zombie,strike->coldLevelsAfterDamage);
        if (strike && strike->warmAfterDamage) NativeWarmAfterDamage(zombie);
        LawnNet::NetTrace("Fusion native Batch area plant=%u kind=%u target=%u damage=%d shield=%d helm=%d body=%d",
            plant->mNetId,kind,zombie->mNetId,damage,zombie->mShieldHealth,zombie->mHelmHealth,zombie->mBodyHealth);
    }
    if (!targets.empty()) plant->mApp->PlayFoley(squash?FOLEY_THUMP:FOLEY_SPLAT);
}
void HitFume(Plant* plant,bool unbounded=false,int damage=20)
{
    const auto sourceKind=GetNativePlantData(plant)->kind;
    if(FusionUsesSource41Plant(sourceKind)&&!GetNativeSourceAttackDamage41(plant,damage))return;
    const bool sourceEffect=EmitNativeSource41FumeEffect(plant);
    float px=0,py=0; if (!Ground(plant,px,py)) return;
    std::vector<ZombieID> targets; Zombie* zombie=nullptr;
    while (plant->mBoard->IterateZombies(zombie))
    {
        float x=0,y=0;
        if (Normal(zombie) && zombie->mRow==plant->mRow && zombie->GetShadowCenter(x,y) &&
            x>=px && (unbounded || x<=px+7*kFusionBasePixelsX) &&
            (!unbounded || FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(zombie),false,!zombie->mHasHead))) targets.push_back(plant->mBoard->ZombieGetID(zombie));
    }
    for (auto it=targets.rbegin();it!=targets.rend();++it)
        if ((zombie=plant->mBoard->ZombieTryToGet(*it)) && Normal(zombie)) zombie->TakeDamage(damage,2U);
    if (!sourceEffect) Particle(plant->mBoard,px,py-static_cast<float>(kFusionBasePixelsY*.5),PARTICLE_FUMECLOUD);
    plant->mApp->PlayFoley(FOLEY_FUME);
}
void SmallBlast(Plant* plant,bool potato)
{
    float x=0,y=0;
    if (!Ground(plant,x,y)) return;
    std::vector<ZombieID> targets; Zombie* target=nullptr;
    while (plant->mBoard->IterateZombies(target))
    {
        if (!Normal(target) || target->mRow!=plant->mRow) continue;
        const auto r=target->GetZombieRect();
        if (FusionBatchCircleTouchesRect(x,y,1,r.mX,r.mY,r.mWidth,r.mHeight)) targets.push_back(plant->mBoard->ZombieGetID(target));
    }
    for (auto id:targets)
        if ((target=plant->mBoard->ZombieTryToGet(id)) && Normal(target))
        {
            if (potato) target->TakeDamage(600,18U); // Source SmallBombPotato Explode10, normalD2.
            else ApplyNativeFusionCherryDamage(target);
        }
    LawnNet::NetTrace("Fusion native Batch smallblast id=%u kind=%u targets=%zu damage=%d tick=%d",
        plant->mNetId,GetNativePlantData(plant)->kind,targets.size(),potato?600:1800,plant->mBoard->mMainCounter);
}
int ScaledTicks(double seconds,float speed) { return static_cast<int>(std::ceil(seconds/speed*100)); }
bool SourceSquash41(const Plant* p)
{const auto* d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&FindSourceSquash41Profile(d->kind);}
bool SourceSquashTouches41(Plant* p,Zombie* z,bool attack)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,GetNativePlantData(p)->kind==1390&&!attack?"Shadow":"",x,y))return false;
 std::array<MiasmaPoint41,8> points;uint8_t count=0;bool active=false,touches=false;
 if(!QueryNativeMiasmaRootCollider41(z,points,count,active)||!active)return false;
 const double px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(p->mBoard),cx=x+(attack?0:.5*px),range=SourceSquash41SearchRange(GetNativePlantData(p)->kind),width=(attack?1:range)*px,height=(attack?3:range)*py;
 return FusionShulkBoxPolygon41(cx-width*.5,y-height*.5,cx+width*.5,y+height*.5,{points.data(),count},touches)&&touches;
}
bool SourceSquashBoardCurrent41(const NativePlant41Key& key)
{return key.app&&key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial&&GetNativeContext(key.board)&&GetNativeContext(key.board)->epoch==key.epoch&&!GetNativeContext(key.board)->adventureTeardown;}
bool SourceSquashIce41(const NativePlant41Key& key,float x,float y,int row,int raw,bool apply)
{
 if(!SourceSquashBoardCurrent41(key))return false;
 std::vector<uint32_t> victims;Zombie* z=nullptr;
 while(key.board->IterateZombies(z))
 {
  const auto* d=GetNativeSourceZombieData(z);
  if(z->mDead||z->mNetGhost||z->mMindControlled||!d||std::abs(z->mRow-row)>=2||!SourceSquash41IceStatus(GetNativeFusionZombieStatus(z)))continue;
  std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool enabled=false;
  if(!QueryNativeMiasmaRootCollider41(z,points,count,enabled))return false;if(!enabled)continue;
  for(unsigned i=0;i<count;++i){points[i].x=float((points[i].x-x)/kFusionBasePixelsX);points[i].y=float((points[i].y-y)/GetNativeFusionPixelsY(key.board));}
  bool hit=false;if(!TryMiasmaCirclePolygon41(0,0,2,{points.data(),count},hit))return false;if(!hit)continue;
  if(!GetNativeColdPolicy(z).freezeImplemented||!CanApplyNativeSourceTypedDamage41(z,1,raw,key.kind,false))return false;
  victims.push_back(key.board->mZombies.DataArrayGetID(z));
 }
 if(!apply)return true;
 // Source globalParticle97 only instantiates/sorts a picture. Keep the native
 // reliable ice presentation while the actual typed gameplay stays below.
 Particle(key.board,x,y,PARTICLE_ICE_TRAP);
 for(auto uid:victims)
 {
  if(!SourceSquashBoardCurrent41(key))return true;
  z=key.board->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead)continue;
  if(!ApplyNativeSourceTypedDamage41(z,1,raw,key.kind,false))return false;
  if(!SourceSquashBoardCurrent41(key))return true;
  z=key.board->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead)(void)ApplyNativeColdFreeze(z,400,0);
 }
 return true;
}
#include "FusionSourceSquashLeaf41.inc"
#include "FusionSourcePeaSquash41.inc"
#include "FusionSourceGarlicSquash41.inc"
#include "FusionSourceChomperSquash1390_41.inc"
bool SourceSquashHit41(Plant* p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return false;
 int currentDamage=0;if(!GetNativeSourceAttackDamage41(p,currentDamage))return false;
 Zombie* z=nullptr;std::vector<uint32_t> victims;
 while(p->mBoard->IterateZombies(z))
 {
  const auto* d=GetNativeSourceZombieData(z);
  if(d&&!z->mDead&&!z->mNetGhost&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&z->mRow==p->mRow&&
   SourceSquash41HitStatus(GetNativeFusionZombieStatus(z),z->mMindControlled)&&SourceSquashTouches41(p,z,true))victims.push_back(p->mBoard->mZombies.DataArrayGetID(z));
 }
 // Whole actual victim set before callbacks. No alias or late row/category fallback.
 bool canEat1390=key.kind==1390&&GetNativePlantData(p)->batchMode!=25;
 for(auto uid:victims){z=key.board->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead)continue;const auto*zd=GetNativeSourceZombieData(z);
  if(canEat1390&&zd&&!SourceZombieBossOrGarg41(zd->kind)){if(!CanRetireNativeSourceZombie313(z,2))return false;canEat1390=false;}
  else if(!CanApplyNativeSourceTypedDamage41(z,11,currentDamage,key.kind,false)||(key.kind==1501&&!CanSetNativePoison41(z,10.f)))return false;
 }
 for(auto uid:victims)
 {
  p=ResolveNativeAttributePlant41(key);if(!p)return true;z=key.board->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead)continue;
  if(key.kind==1390){if(!SourceChomperSquashAction1390_41(key,z,currentDamage))return false;continue;}
  if(key.kind==1229)
  {
   // Actual HypnoSquash.ActionOnZombie calls virtual SetMindControl(0)
   // first; Type11 follows only if the same captured recipient remains hostile.
   z->StartMindControlled();p=ResolveNativeAttributePlant41(key);if(!p)return true;
   z=key.board->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead)continue;
   if(z->mMindControlled){z->StopEating();z->TrySpawnLevelAward();continue;}
  }
  NativePoisonRecipient41 recipient;
  if(key.kind==1501&&!CaptureNativePoisonRecipient41(z,recipient))return false;
  if(!ApplyNativeSourceTypedDamage41(z,11,currentDamage,key.kind,false))return false;
  // Source1501 base Type11 may retire the victim. The managed SetPoison tail
  // still targets that captured allocation, without resolving another zombie.
  if(key.kind==1501&&SourceSquashBoardCurrent41(key)&&!SetNativePoisonAllocated41(recipient,10.f))return false;
 }
 if(victims.size()>=5&&SourceSquashBoardCurrent41(key))AddNativeSourceStarMissionCount41(key.board,26);
 return true;
}
// Actual inherited Plant.AttributeEvent is empty.
bool SourceNuclearSquashAttribute41(const NativePlant41Key&key){return key.kind==965&&SourceSquashBoardCurrent41(key);}
void Squash(Plant* plant)
{
    NativePlant41Key sourceKey;const bool source41=SourceSquash41(plant);
    if(source41&&(!TryBindNativePlant41(plant,sourceKey)||!NativeSourcePlantDamage41WorldSupported(plant->mBoard)))return;
    auto* data=GetNativePlantData(plant); const float speed=data->animationSpeed;
    if(source41&&sourceKey.kind==965){AdvanceNativeAttributeClock41(plant,.01f,SourceNuclearSquashAttribute41);plant=ResolveNativeAttributePlant41(sourceKey);if(!plant)return;data=GetNativePlantData(plant);}
    if (plant->mState==STATE_NOTREADY)
    {
        if(source41&&NativeSourceSquashPumpkin1202Holds41(plant))return;
        Zombie* z=nullptr; Zombie* closest=nullptr; double distance=0; float px=0,py=0;
        if (!(source41?GetNativeSourcePlantNodePoint(plant,"",px,py):Ground(plant,px,py))) return;
        while (plant->mBoard->IterateZombies(z))
        {
            float x=0,y=0;
            if(source41)
            {
                const auto* actual=GetNativeSourceZombieData(z);
                if(!actual||z->mDead||z->mNetGhost||z->mMindControlled||actual->collisionLayer41!=MiasmaSourceLayer41::Zombie||
                    z->mRow!=plant->mRow||!SourceSquash41SearchStatus(GetNativeFusionZombieStatus(z))||!SourceSquashTouches41(plant,z,false)||!GetNativeSourceZombie269NodePoint(z,"",x,y))continue;
                if(sourceKey.kind==1390){float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy)||plant->mBoard->PixelToGridXKeepOnBoard(int(zx),int(zy))<=plant->mPlantCol)continue;}
            }
            else if (!Normal(z) || z->mRow!=plant->mRow || !Touches(plant,z,false) || !z->GetShadowCenter(x,y)) continue;
            if (!closest || std::abs(x-px)<distance) { closest=z; distance=std::abs(x-px); }
        }
        if (!closest) return;
        float x=0,y=0; if(source41){if(!GetNativeSourceZombie269NodePoint(closest,"",x,y))return;}else closest->GetShadowCenter(x,y);
        plant->mTargetZombieID=plant->mBoard->ZombieGetID(closest);
        plant->mTargetX=static_cast<int>(x); plant->mTargetY=plant->mBoard->mMainCounter;
        plant->mState=STATE_SQUASH_LOOK; plant->mStateCountdown=ScaledTicks(1.5*static_cast<double>(.8333333f)/static_cast<double>(1.2f),speed);
        Play(plant,x<px?"anim_lookleft":"anim_lookright",plant->mStateCountdown);
        if(source41)LawnNet::NetPlaySourceSound284(plant->mApp,uint16_t(RandRangeInt(72,73)),.5f,1.f);else plant->mApp->PlayFoley(FOLEY_SQUASH_HMM); data->shootSeconds=0;
    }
    else if (plant->mState==STATE_SQUASH_LOOK && !plant->mStateCountdown)
    {
        plant->mState=STATE_SQUASH_PRE_LAUNCH; plant->mStateCountdown=ScaledTicks(static_cast<double>(.55f),speed);
        Play(plant,"anim_jumpup",ScaledTicks(static_cast<double>(1.1666666f)*.875,speed)); data->shootSeconds=0;
    }
    else if (plant->mState==STATE_SQUASH_PRE_LAUNCH && !plant->mStateCountdown)
    {
        const int originalRow=plant->mRow;
        float x=static_cast<float>(plant->mTargetX),y=0;
        auto* target=plant->mBoard->ZombieTryToGet(plant->mTargetZombieID);
        if (source41?(target&&!target->mDead&&GetNativeSourceZombieData(target)&&GetNativeSourceZombie269NodePoint(target,"",x,y)):(Normal(target)&&target->GetShadowCenter(x,y)))
        {
            if(source41)plant->mRow=target->mRow; // Actual base AnimMove adopts the captured target's current row.
            const float time=(plant->mBoard->mMainCounter-plant->mTargetY)*.01f;
            if (time>0) x+=(x-plant->mTargetX)/time*.5f; // Source average observed motion, not new aim prediction.
        }
        float px=0,py=0; if(!(source41?GetNativeSourcePlantNodePoint(plant,"",px,py):Ground(plant,px,py)))return;
        plant->mTargetX=static_cast<int>(x-(px-plant->mX)); plant->mTargetY=plant->mY;
        plant->mLaunchCounter=plant->mX;
        plant->mState=STATE_SQUASH_RISING;
        plant->mStateCountdown=ScaledTicks(static_cast<double>(1.1666666f)*.875-static_cast<double>(.55f),speed);
        data->shootSeconds=0;
        if(source41&&sourceKey.kind==1501&&!SourceGarlicSquashAnimMove41(plant,originalRow))return;
    }
    else if (plant->mState==STATE_SQUASH_RISING)
    {
        const int duration=ScaledTicks(static_cast<double>(1.1666666f)*.875-static_cast<double>(.55f),speed);
        const double dx=(plant->mTargetX-plant->mLaunchCounter)/kFusionBasePixelsX;
        const double distance=std::sqrt(dx*dx+1.75*1.75);
        const double travelSeconds=distance/(8.0*(distance>2?distance*.5:1.0));
        const float t=static_cast<float>((std::min)(1.0,(duration-plant->mStateCountdown)*.01/travelSeconds));
        const float ease=t<.5f?2*t*t:1-2*(1-t)*(1-t);
        plant->mX=static_cast<int>(plant->mLaunchCounter+(plant->mTargetX-plant->mLaunchCounter)*ease);
        plant->mY=plant->mTargetY-static_cast<int>(1.75*kFusionBasePixelsY*ease);
        if (!plant->mStateCountdown)
        {
            plant->mState=STATE_SQUASH_FALLING; plant->mStateCountdown=ScaledTicks(static_cast<double>(.33333334f)/static_cast<double>(1.8f),speed);
            Play(plant,"anim_jumpdown",plant->mStateCountdown); data->shootSeconds=0;
        }
    }
    else if (plant->mState==STATE_SQUASH_FALLING)
    {
        const int duration=ScaledTicks(static_cast<double>(.33333334f)/static_cast<double>(1.8f),speed);
        plant->mY=plant->mTargetY-static_cast<int>(1.75*kFusionBasePixelsY*plant->mStateCountdown/(std::max)(duration,1));
        if (!plant->mStateCountdown)
        {
            if(source41)
            {
                const bool cherry=sourceKey.kind==1344,jala=sourceKey.kind==1054,ice=sourceKey.kind==1228,doom=sourceKey.kind==1345,star=sourceKey.kind==1441,pea=sourceKey.kind==1366,nuclear=sourceKey.kind==965;
                float derivedX=0,derivedY=0;const int derivedRow=plant->mRow;
                const auto* definition=FusionFindPlant(sourceKey.kind);if(!definition||!GetNativeSourcePlantNodePoint(plant,"",derivedX,derivedY))return;
                int derivedDamage=0;if(!GetNativeSourceAttackDamage41(plant,derivedDamage))return;
                NativeSourceNuclearSquash41Birth nuclearBirth;
                if(nuclear&&!CaptureNativeSourceNuclearSquash41(plant,sourceKey,derivedX,derivedY,derivedDamage,nuclearBirth))return;
                SourcePeaSquashBirth41 peaBirth;
                if(pea&&!CaptureSourcePeaSquashBirth41(plant,sourceKey,derivedX,derivedY,derivedDamage,peaBirth))return;
                const int derivedCol=sourceKey.board->PixelToGridXKeepOnBoard(int(derivedX),int(derivedY));
                if(cherry)derivedY+=float(.5*GetNativeFusionPixelsY(sourceKey.board));
                if(ice)derivedY+=float(.7*GetNativeFusionPixelsY(sourceKey.board));
                // Doom source passes Vector2.zero: its board routine computes
                // the landing cell center, rather than the airborne plant root.
                if(doom){derivedX=float(sourceKey.board->GetCellCenterX(derivedCol,derivedRow)-.3*kFusionBasePixelsX);derivedY=float(sourceKey.board->GetPosYBasedOnRow(derivedX,derivedRow)+50-.2*GetNativeFusionPixelsY(sourceKey.board));}
                if(star&&!SourceStarSquashFour41(sourceKey,derivedX,derivedY,derivedRow,derivedDamage,false))return;
                if(cherry&&!CanApplyNativeSourceCherry269ExplosionAt(sourceKey.board,derivedX,derivedY,derivedRow,0,sourceKey.kind,derivedDamage))return;
                if(jala&&!CanApplyNativeSourceJala41(sourceKey.board,derivedRow,derivedDamage,sourceKey.kind))return;
                if(ice&&!SourceSquashIce41(sourceKey,derivedX,derivedY,derivedRow,derivedDamage/3,false))return;
                if(doom&&!CanApplyNativeSourceDoom41(sourceKey.board,derivedX,derivedY,derivedCol,derivedRow,true,false,derivedDamage,sourceKey.kind))return;
                const auto continuation=[&]()
                {
                    if(!SourceSquashBoardCurrent41(sourceKey))return;
                    if(nuclear)(void)EmitNativeSourceNuclearSquash41(sourceKey,nuclearBirth);
                    if(pea)(void)EmitSourcePeaSquash41(sourceKey,peaBirth);
                    if(star)(void)SourceStarSquashFour41(sourceKey,derivedX,derivedY,derivedRow,derivedDamage,true);
                    if(cherry)(void)ApplyNativeSourceCherry269ExplosionAt(sourceKey.board,derivedX,derivedY,derivedRow,0,sourceKey.kind,derivedDamage);
                    if(jala)(void)ApplyNativeSourceJala41(sourceKey.board,derivedRow,derivedDamage,sourceKey.kind);
                    if(ice)(void)SourceSquashIce41(sourceKey,derivedX,derivedY,derivedRow,derivedDamage/3,true);
                    if(doom)(void)ApplyNativeSourceDoom41(sourceKey.board,derivedX,derivedY,derivedCol,derivedRow,true,false,derivedDamage,sourceKey.kind);
                };
                if(!SourceSquashHit41(plant))return;
                plant=ResolveNativeAttributePlant41(sourceKey);if(!plant)return;data=GetNativePlantData(plant);
                float rootX=0,rootY=0;
                if(!GetNativeSourcePlantNodePoint(plant,"",rootX,rootY))return;
                const int column=plant->mBoard->PixelToGridXKeepOnBoard(int(rootX),int(rootY));
                if(plant->mBoard->GetGridSquareTypeAt(column,plant->mRow)==GRIDSQUARE_POOL)
                {
                    // Exact gameplay continuation: land damage, Source75, Die8.
                    // Existing native reliable pool splash represents the two
                    // source cosmetic instantiations; exact WaterSplat pixels are partial.
                    Particle(plant->mBoard,rootX,rootY,PARTICLE_POOL_SPLASH);
                    LawnNet::NetPlaySourceSound284(plant->mApp,75,.5f,1.f);
                    plant->Die(8);
                    // Source Destroy is deferred: the derived callback still
                    // runs after water Die8, using its captured caller values.
                    continuation();
                    return;
                }
                LawnNet::NetPlaySourceSound284(plant->mApp,74,.5f,1.f);
                plant->mBoard->ShakeBoard(1,4);
                continuation();
                plant=ResolveNativeAttributePlant41(sourceKey);if(!plant)return;data=GetNativePlantData(plant);

            }
            else
            {
                HitArea(plant,true);
                if (data->kind==1054) FireRow(plant->mBoard,plant->mRow);
                Particle(plant->mBoard,plant->mX+40.0f,plant->mY+80.0f,PARTICLE_DUST_SQUASH);
                plant->mBoard->ShakeBoard(1,4);
            }
            plant->mState=STATE_SQUASH_DONE_FALLING;
            plant->mStateCountdown=ScaledTicks((1.5-static_cast<double>(.33333334f))/static_cast<double>(1.8f),speed);
        }
    }
    else if (plant->mState==STATE_SQUASH_DONE_FALLING && !plant->mStateCountdown) plant->Die();
}
}
#include "FusionSourcePuffSquash1370_41.inc"
#include "FusionSourceSquashTail4_41.inc"
#include "FusionSourceSquashRemainder41.inc"

bool SnowBasic41Host(const Plant*p)
{const auto*d=GetNativePlantData(p);return p&&d&&FusionUsesSource41Plant(d->kind)&&(SourceLotus41Kind(d->kind)||d->kind==38)&&!p->mDead&&p->mIsOnBoard&&!p->mNetGhost&&!p->mApp->NetIsClient()&&NativeSourceDamage41WorldSupported(p->mBoard);}
bool ChargeNativeSnowBasic41(Plant*p)
{
    if(ChargeNativeSourceUltimateBamboo980_41(p))return true;
    if(ChargeNativeSourceShulk41(p))return true;
    if(ChargeNativeSourceWaterShield1470_41(p))return true;
    if(ChargeNativeSourceSword1469_41(p))return true;
    if(ChargeNativeLichen41(p))return true;
    if(ChargeNativeSourceThornsAloes1409_41(p))return true;
    if(ChargeNativeSourceLotusAloes1227_41(p))return true;
    if(!SnowBasic41Host(p))return false;auto*d=GetNativePlantData(p);
    d->sourceAttributeCount41=int32_t(uint32_t(d->sourceAttributeCount41)+1u);
    if(SourceLotus41Kind(d->kind)&&d->sourceAttributeCount41>=5){d->sourceAttributeCount41-=5;d->batchBagCount=1;}
    return true;
}
void InfluenceNativeSnowBasic41ByIce(Plant*p)
{
    InfluenceNativeSourceThornsAloes1409ByIce41(p);
    InfluenceNativeSourceLotusAloes1227ByIce41(p);
    if(!SnowBasic41Host(p)||GetNativePlantData(p)->kind!=38)return;
    auto*d=GetNativePlantData(p);d->sourceAttributeCount41=int32_t(uint32_t(d->sourceAttributeCount41)+14u);
    DisableNativePlant363(p,100); // Actual virtual TryBeDisable(1,false), not healing.
}
bool SnowLotus41Attribute(const NativePlant41Key& key)
{
    auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;
    auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;
    if(!c||!TryAssignSourceAttributeCountdown41(*c,10,next))return false;*c=next;
    return ChargeNativeSnowBasic41(p);
}
void SnowLotus41Recover(Plant*p)
{
    AddNativeSourceStarMissionCount41(p->mBoard,64); // Actual effective AnimRecover includes inherited Shulk/Thorns overrides.
    NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
    const int col=p->mPlantCol,row=p->mRow;std::vector<uint32_t> recipients;Plant*q=nullptr;
    while(key.board->mPlants.IterateNext(q))if(!q->mDead&&q->mIsOnBoard&&std::abs(q->mPlantCol-col)<=1&&std::abs(q->mRow-row)<=1)recipients.push_back(key.board->mPlants.DataArrayGetID(q));
    for(auto uid:recipients){p=ResolveNativeAttributePlant41(key);if(!p)return;q=key.board->mPlants.DataArrayTryToGet(uid);
        if(!q||q->mDead||q->mPlantHealth<=0)continue;
        if(key.kind==1222){AddNativeSourcePlantShield41(q,50);if(!ResolveNativeAttributePlant41(key))return;RecoverNativeSourcePlant41(q,50);continue;}
        if(key.kind==1403){const auto*other=GetNativePlantData(q);if(!other||other->kind==1403)continue;
            NativePlant41Key target;if(!TryBindNativePlant41(q,target))continue;RecoverNativeSourcePlant41(q,100);
            for(int i=0;i<5;++i){if(!ResolveNativeAttributePlant41(key))return;if((q=ResolveNativeAttributePlant41(target)))DisableNativePlant363(q,500);}continue;}
        if(q->mPlantHealth>=q->mPlantMaxHealth)continue;
        // Existing family Recover overrides keep their native lifecycle. Base
        // ordinary Recover truncates50 and applies native health/stage callbacks.
        if(RecoverNativeChomper268(q,50)||RecoverNativeMachine268(q,50)||RecoverNativeCompanions269Plant(q,50))continue;
        q->mPlantHealth=int((std::min)(int64_t(q->mPlantMaxHealth),int64_t(q->mPlantHealth)+50));NativePlantHealthChanged(q,50,true,false);
    }
    if((p=ResolveNativeAttributePlant41(key)))LawnNet::NetPlaySourceSound284(p->mApp,94,.5f,1);
}
bool InitializeNativeSnowLotus41(Plant*p)
{
    if(!SnowBasic41Host(p)||!SourceLotus41Kind(GetNativePlantData(p)->kind))return false;
    if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
    if(GetNativePlantData(p)->kind==1403)GetNativePlantData(p)->sourceAttack41.attributeSpeed+=1;
    auto*d=GetNativePlantData(p);SourceAttributeClock41 initial=d->sourceAttribute41,clock;initial.ready=true;
    if(!TryAssignSourceAttributeCountdown41(initial,10,clock))return false;
    d->sourceAttribute41=clock;d->sourceAttributeCount41=0;d->batchMode=0;d->batchBagCount=d->batchRageTicks=0;d->shootSeconds=-1;return true;
}
bool UpdateNativeSnowLotus41(Plant*p)
{
    const auto*d=GetNativePlantData(p);if(!d||!SourceLotus41Kind(d->kind)||!FusionUsesSource41Plant(d->kind))return false;
    if(!SnowBasic41Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING||NativePlantDisabled363(p))return true;
    NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
    AdvanceNativeAttributeClock41(p,.01f*GetNativeSourceAttributeSpeedFactor41(p),SnowLotus41Attribute);p=ResolveNativeAttributePlant41(key);if(!p)return true;
    auto*state=GetNativePlantData(p);state->idleSeconds+=.01f;
    if(!state->batchMode&&state->batchBagCount){state->batchBagCount=0;state->batchMode=1;state->batchRageTicks=0;state->shootSeconds=0;}
    if(state->batchMode){const float old=state->shootSeconds;state->shootSeconds+=.01f;
        if(!state->batchRageTicks&&old<double(.9166667f)&&state->shootSeconds>=double(.9166667f)){state->batchRageTicks=1;SnowLotus41Recover(p);p=ResolveNativeAttributePlant41(key);if(!p)return true;state=GetNativePlantData(p);}
        if(state->shootSeconds>=double(2.f)*double(.968311f)+double(.01349628f)){state->batchMode=0;state->batchRageTicks=0;state->shootSeconds=-1;}
    }
    return true;
}

bool SourceScaredy41Plant(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceScaredy41MainKind(d->kind);}
bool SourceScaredy41Ready(Plant*p)
{bool dream=false;return SourceScaredy41Plant(p)&&Host(p)&&NativeSourcePlantDamage41WorldSupported(p->mBoard)&&
    TryQueryNativeSourceScaredyDream41(p->mBoard,dream)&&NativeSourcePlantShootEvent5Bindings41(p->mBoard);}
bool SourceScaredy41Near(Plant*p)
{
    const auto kind=GetNativePlantData(p)->kind;
    float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,kind==1042?"":"Shadow",x,y))return false;
    if(kind==1294)return !GetNativePlantData(p)->sourceScaredy41.empowered;const double px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(p->mBoard);
    for(size_t ray=0;ray<(kind==1201?5u:1u);++ray){std::array<float,6> pose;char node[]="Shoot1";node[5]=char('1'+ray);
        if(kind==1201&&!GetNativeSourcePlantNodeTransform(p,node,pose))return false;
        Zombie*z=nullptr;while(p->mBoard->IterateZombies(z)){
            const auto*d=GetNativeSourceZombieData(z);if(z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
            if(kind==1171&&(z->mMindControlled||std::abs(z->mRow-p->mRow)>1))continue;
            if((kind==1042||kind==1274||kind==1452)&&!Source1425NearTarget41(GetNativeFusionZombieStatus(z),z->mMindControlled))continue;
            float zx=0,zy=0;if(kind==1201&&(!GetNativeSourceZombie269NodePoint(z,"",zx,zy)||(zx<x&&z->mRow!=p->mRow)))continue;
            std::array<MiasmaPoint41,8> points;uint8_t count=0;bool active=false;if(!QueryNativeMiasmaRootCollider41(z,points,count,active)||!active)continue;
            if(kind==1201){
                // Actual GetNearZombies ray length literal D304 = 2147483648f.
                const double length=std::hypot(pose[0]/px,pose[1]/py);if(length==0)continue;
                for(uint8_t i=0;i<count;++i)points[i]={(points[i].x-pose[4])/float(px),-(points[i].y-pose[5])/float(py)};
                const double dx=pose[0]/px/length,dy=-pose[1]/py/length;
                if(SourceStar41RayTouches(0,0,dx,dy,{points.data(),count}))return true;
            }else{
                std::array<SourceAttackPoint41,8> source;for(uint8_t i=0;i<count;++i)source[i]={(points[i].x-x)/px,-(points[i].y-y)/py};
                bool touch=false;if(TrySource1425NearBox41(0,0,source.data(),count,touch)&&touch)return true;
            }
        }
    }return false;
}
void SourceScaredyChomp1452(Plant*p)
{
    NativePlant41Key key;if(!TryBindNativePlant41(p,key)||GetNativePlantData(p)->sourceScaredy41.empowered)return;
    float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return;y-=float(.5*GetNativeFusionPixelsY(p->mBoard));
    std::vector<uint32_t> ids;Zombie*z=nullptr;while(p->mBoard->IterateZombies(z)){
        const auto*d=GetNativeSourceZombieData(z);if(!d||z->mDead||SourceChomper41Gargantuar(d->kind)||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
        const int s=GetNativeFusionZombieStatus(z);
        // Actual Lawnf.InLandStatus888D80, including its two primary switch tables.
        if((s>=3&&s<=13&&s!=4&&s!=5&&s!=6&&s!=8&&s!=11)||(s>=16&&s<=24&&s!=17&&s!=18&&s!=19&&s!=22)||s==44)continue;
        std::array<MiasmaPoint41,8> points;uint8_t count=0;bool active=false,touch=false;if(!QueryNativeMiasmaRootCollider41(z,points,count,active)||!active)continue;
        for(uint8_t i=0;i<count;++i)points[i]={(points[i].x-x)/float(kFusionBasePixelsX),(points[i].y-y)/float(GetNativeFusionPixelsY(p->mBoard))};
        if(!TryMiasmaCirclePolygon41(0,0,1.5f,{points.data(),count},touch)||!touch)continue;
        if(CanRetireNativeSourceZombie313(z,2)){ids.push_back(p->mBoard->mZombies.DataArrayGetID(z));if(ids.size()==3)break;}
    }
    if(!CanRetireNativeSourceZombieBatch313(key.board,ids,2))return;
    for(auto uid:ids){p=ResolveNativeAttributePlant41(key);if(!p)return;z=key.board->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead)RetireNativeSourceZombie313(z,2);}
    p=ResolveNativeAttributePlant41(key);if(!p)return;auto*d=GetNativePlantData(p);auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;
    if(c&&TryAssignSourceAttributeCountdown41(*c,40,next)){*c=next;d->sourceScaredy41.empowered=true;}
    LawnNet::NetPlaySourceSound284(p->mApp,49,.5f,1);
}

void SourceScaredy41Shoot(Plant*p)
{
    NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!SourceScaredy41Ready(p))return;
    auto*d=GetNativePlantData(p);auto parent=d->sourceScaredy41.parent;SourceShooterParent41Plan plan;
    if(!TrySourceShooterParent41(parent,false,false,false,true,plan)||(plan.event5&&!NativeSourcePlantShootEvent5Bindings41(p->mBoard)))return;
    d->sourceScaredy41.parent=parent;
    if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return;p=ResolveNativeAttributePlant41(key);if(!p)return;d=GetNativePlantData(p);
    if(d->kind==1042){
        auto&s=d->sourceScaredy41;s.interval=s.interval<=.2f?.2f:s.interval-.1f;
        float modifier=0;for(unsigned i=0;i<d->sourceAttack41.damageCount;++i)if(d->sourceAttack41.damageEntries[i].key==27)modifier=d->sourceAttack41.damageEntries[i].value;
        (void)SetNativeSourceAttackModifier27_41(p,modifier);
        Plant* other=nullptr;while(p->mBoard->IteratePlants(other))if(!other->mDead&&other->mPlantCol==p->mPlantCol+1&&other->mRow==p->mRow){
            const auto*n=GetNativePlantData(other);int raw=0;
            if(n&&n->kind==1194&&GetNativeSourceAttackDamage41(other,raw)){const int64_t value=int64_t(raw)+n->batchShotCount;if(value<=(std::numeric_limits<int>::max)())SetNativeSourceAttackDamage41(p,int(value));break;}
        }
    }
    if(d->kind==1201){EmitNativeSourceScaredyStar41(p);return;}
    const uint16_t payload=d->kind==1042?22:d->kind==1274?155:d->kind==1452?(d->sourceScaredy41.empowered?4:9):d->kind==1294?9:92;
    float x=0,y=0;int raw=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y)||!GetNativeSourceAttackDamage41(p,raw)||!EnsureNativeProjectileVisuals(p->mBoard,payload))return;
    const bool prepared=d->kind==1171&&d->sourceAttribute41.remaining>0;if(d->kind==1171&&!prepared)raw=int(float(raw)*.1f);
    if(d->kind!=1274)x+=float(.1*kFusionBasePixelsX);auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,(payload==155||payload==9)?PROJECTILE_PUFF:PROJECTILE_PEA);if(!q)return;
    NativeProjectileData shot;shot.kind=payload;shot.damage=raw;if(payload==4)shot.specialType=1;if(!PrepareNativeProjectileSource41(shot,d->kind,payload==4?10:0)||(payload==22&&!MarkNativeSourceCapturedAttack41(shot,p))||!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return;}
    q->mProjectileType=(payload==155||payload==9)?PROJECTILE_PUFF:PROJECTILE_PEA;q->mMotionType=MOTION_STRAIGHT;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mVelX=float(6*kFusionBasePixelsX*.01);
    q->mVelY=q->mVelZ=q->mAccZ=q->mRotation=q->mRotationSpeed=0;q->mShadowY=y;
    if(payload==4&&!InitializeNativeChomperBlockMotion(p,q,y)){q->Die();return;}
    LawnNet::NetPlaySourceSound284(p->mApp,57,.5f,1);
    if(prepared){ApplyNativeSourcePlantDamage(p,75,0);if((p=ResolveNativeAttributePlant41(key)))p->mEatenFlashCountdown=25;}
}
bool InitializeSourceScaredy41(Plant*p)
{
    if(!SourceScaredy41Ready(p))return false;auto*d=GetNativePlantData(p);const auto*stats=FusionFindPlant(d->kind);if(!stats)return false;
    auto&s=d->sourceScaredy41;s={};s.ready=true;d->animationSpeed=RandRangeFloat(.9f,1.1f);
    if(d->kind==1042)s.interval=stats->attackIntervalSeconds;
    s.countdown=d->kind==1171?0:stats->attackIntervalSeconds*RandRangeFloat(.2f,.8f);TryInitializeSourceShooterParent41(s.parent);
    d->batchMode=d->batchBagCount=d->batchRageTicks=d->batchShotCount=0;d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
    p->mShootingCounter=p->mDoSpecialCountdown=p->mLaunchCounter=0;p->mState=STATE_READY;
    if(d->kind==1452||d->kind==1294){d->sourceAttribute41={};d->sourceAttribute41.ready=true;}
    if(d->kind==1171){d->sourceAttribute41={};d->sourceAttribute41.ready=true;SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,20,next))return false;d->sourceAttribute41=next;}
    return true;
}
bool SourceScaredy41Attribute(const NativePlant41Key&key){if(key.kind==1452||key.kind==1294)if(auto*p=ResolveNativeAttributePlant41(key))GetNativePlantData(p)->sourceScaredy41.empowered=false;return true;} // Actual1171 event changes presentation only.
bool UpdateSourceScaredy41(Plant*p)
{
    if(!SourceScaredy41Plant(p))return false;if(!SourceScaredy41Ready(p)||p->mDead||!p->mIsOnBoard||p->mIsAsleep||p->mSquished||NativePlantDisabled363(p))return true;
    NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);if(!d->sourceScaredy41.ready)return true;
    if(d->kind==1171||d->kind==1452||d->kind==1294){AdvanceNativeAttributeClock41(p,.01f,SourceScaredy41Attribute);p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);}
    auto&s=d->sourceScaredy41;bool direct=false;auto parent=s.parent;if(!TryBeginSourceShooterFixed41(parent,.01f,true,direct))return true;s.parent=parent;
    if(direct){SourceScaredy41Shoot(p);p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);}
    TryFinishSourceShooterFixed41(d->sourceScaredy41.parent,.01f,true);
    const bool scaredyNear=SourceScaredy41Near(p);auto&state=d->sourceScaredy41;const float marker=d->kind==1201?.25f:.3f,duration=d->kind==1201?.41666666f:.5f;
    if(d->kind==1042&&scaredyNear&&p->mBoard->mMainCounter%2==0){
        if(state.interval==.2f){float x=0,y=0;if(GetNativeSourcePlantNodePoint(p,"",x,y)&&ApplyNativeSourceDoom41(p->mBoard,x,y,p->mPlantCol,p->mRow,true,false,1800,1042)){if((p=ResolveNativeAttributePlant41(key)))p->Die(0);return true;}}
        else state.interval=1.5f;
    }
    state.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);if(state.countdown<0){state.countdown=(d->kind==1042?state.interval:FusionFindPlant(d->kind)->attackIntervalSeconds)*RandRangeFloat(.95f,1.05f);bool shoot=false;if(QueryNativeSourceScaredyShootable41(p,shoot)&&shoot)state.queued=true;}
    const auto enter=[&](uint8_t phase,float fade){state.phase=phase;state.seconds=0;state.shot=false;state.fade=fade;if(phase==1)state.queued=false;if(phase==2&&(d->kind==1274||d->kind==1452))state.scaredSeconds=0;};
    if(state.fade<=0){if(state.phase==0){if(scaredyNear)enter(2,.25f);else if(state.queued)enter(1,d->kind==1294?.25f:.05f);}
        else if(state.phase==1&&state.seconds>=duration)enter(0,0);else if(state.phase==2&&state.seconds>=(d->kind==1294?.75f*.8333333f:.75f))enter(3,.25f);
        else if(state.phase==3&&!scaredyNear)enter(4,.25f);else if(state.phase==4&&state.seconds>=(d->kind==1294?.75f*.8333333f:.75f))enter(0,.25f);else if(state.phase==5&&state.seconds>=.75f)enter(4,.25f);}
    state.fade=(std::max)(0.f,state.fade-.01f);state.seconds+=.01f*d->animationSpeed*(d->kind==1042&&state.phase==1?3.f:1.f);
    if((d->kind==1274||d->kind==1452)&&state.scaredSeconds>=0){state.scaredSeconds+=.01f*d->animationSpeed;
        if(state.scaredSeconds>=.8333333f){state.scaredSeconds=-1;float x=0,y=0;int raw=0;
            if(d->kind==1452)SourceScaredyChomp1452(p);
            else if(GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&GetNativeSourceAttackDamage41(p,raw)&&int64_t(raw)*15<=(std::numeric_limits<int>::max)())
                ApplyNativeSourceCherry269ExplosionAt(p->mBoard,x,y,p->mRow,0,1274,raw*15);
            p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
        }
    }
    if(state.phase==0||state.phase==3)state.seconds=std::fmod(state.seconds,d->kind==1294?2.f:state.phase==0?1.5f:1.5166667f);
    if(state.phase==5&&!state.shot&&state.seconds>=.75f){state.shot=true;float x=0,y=0;if(GetNativeSourcePlantNodePoint(p,"Shadow",x,y)){Particle(p->mBoard,x,y,PARTICLE_POOL_SPLASH);LawnNet::NetPlaySourceSound284(p->mApp,24,.5f,1);}}
    if(state.phase==1&&!state.shot&&state.seconds>=marker){state.shot=true;SourceScaredy41Shoot(p);}
    return true;
}
bool GetSourceScaredy41Pose(const Plant*p,const char*&state,float&seconds)
{
    if(!SourceScaredy41Plant(p))return false;const auto*d=GetNativePlantData(p);const auto&s=d->sourceScaredy41;
    static const char*names[]={"idle","shoot","scared","scaredidle","scaredgrow","sea"};state=names[s.phase];seconds=s.seconds/(d->animationSpeed*(d->kind==1042&&s.phase==1?3.f:1.f));return true;
}

bool FeedNativeSourceScaredySea41(Plant*p)
{
    if(!SourceScaredy41Ready(p)||p->mDead||!p->mIsOnBoard||GetNativePlantData(p)->kind!=1294)return false;
    auto*d=GetNativePlantData(p);auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;
    if(!d->sourceScaredy41.ready||!c||!TryAssignSourceAttributeCountdown41(*c,10,next))return false;
    *c=next;auto&s=d->sourceScaredy41;s.empowered=true;s.phase=5;s.seconds=0;s.shot=false;s.fade=.25f;return true;
}
#include "FusionSourceSeaFed41.inc"
#include "FusionSourceThreeSpike41.inc"
bool NativeSourceSquashLeafRemoving41(Plant*p,int reason){return SourceChomperSquashDie1390_41(p,reason)||SourceSunSquashDie41(p,reason);}
void UpdateNativeSourceCaltropWaterSpeed41(Plant* p)
{
 auto*d=GetNativePlantData(p);if(!d||d->kind!=1238||!FusionUsesSource41Plant(1238)||!Host(p)||p->mDead||
    p->mBoard->mPaused||p->mBoard->mMainCounter%2||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return;
 // Ordinary Adventure has the actual dry0/water1 grid levels. OnFixedUpdate
 // sets index4 to min(WaterLevel,1)*.5; repeated sets must not stack.
 const float value=GetNativeSourceGridWaterLevel41(p->mBoard,p->mPlantCol,p->mRow)>0?.5f:0.f;
 const float delta=value-d->sourceWaterSpeed4_41;if(!delta)return;
 auto next=d->sourceAttack41;next.speedAdder+=delta;next.attributeSpeed+=delta;
 if(SourcePlantAttack41StateValid(next)){d->sourceAttack41=std::move(next);d->sourceWaterSpeed4_41=value;}
}
#include "FusionSourceCabbageCaltrop1417_41.inc"
bool IsNativeBatchAction(const Plant* plant) { return Profile(plant)!=nullptr; }
const FusionShooterTimingProfile* GetNativeBatchTimingProfile(const Plant* plant) { return Timing(plant); }
void InitializeNativeBatchAction(Plant* plant)
{
    const auto* profile=Profile(plant);
    if (!profile || !Host(plant) || plant->mDead) return;
    auto* data=GetNativePlantData(plant);
    if(!InitializeNativeReactiveBlast41(plant)){plant->Die(255);return;}
    plant->mState=STATE_NOTREADY; plant->mDoSpecialCountdown=0; plant->mShootingCounter=0;
    if(SourceSquash41(plant)){plant->SetSleeping(false);plant->mWakeUpCounter=0;if(data->kind==1351)data->sourceAttributeCount41=1;
        if(data->kind==965){data->sourceAttribute41={};data->sourceAttribute41.ready=true;SourceAttributeClock41 next;
            if(!TryAssignSourceAttributeCountdown41(data->sourceAttribute41,30,next)){plant->Die(255);return;}data->sourceAttribute41=next;}}
    if(data->kind==906&&FusionUsesSource41Plant(906)){
        data->sourceAttribute41={};data->sourceAttribute41.ready=true;SourceAttributeClock41 next;
        if(!TryAssignSourceAttributeCountdown41(data->sourceAttribute41,15.f,next)){plant->Die(255);return;}data->sourceAttribute41=next;
    }
    if(SourceScaredy41Plant(plant)){if(!InitializeSourceScaredy41(plant))plant->Die(255);return;}
    if (const auto* timing=Timing(plant))
    {
        if (profile->family==FusionBatchActionFamily::Caltrop)
        {
            data->animationSpeed=RandRangeFloat(.9f,1.1f);
            plant->mLaunchRate=static_cast<int>(timing->attackIntervalSeconds*100);
            const float seconds=RandRangeFloat(.2f,.8f)*timing->attackIntervalSeconds;
            plant->mLaunchCounter=static_cast<int>(std::ceil(static_cast<double>(seconds)*100));
        }
        else InitializeNativeShooterTiming(plant,*timing,true);
    }
    else data->animationSpeed=RandRangeFloat(.9f,1.1f);
    if(IsNativeSourceSquashTail4_41(plant)){if(!InitializeNativeSourceSquashTail4_41(plant))plant->Die(255);return;}
    if(SourceSquash41(plant)&&data->kind==1390){(void)RandRangeFloat(.9f,1.1f);data->batchMode=0;} // Actual factory current348, interval0 skips attack RNG.
    if (profile->family==FusionBatchActionFamily::Hypno || profile->family==FusionBatchActionFamily::Doom ||
        profile->family==FusionBatchActionFamily::Contact || profile->family==FusionBatchActionFamily::Passive)
    { plant->SetSleeping(false); plant->mWakeUpCounter=0; }
    if (profile->family==FusionBatchActionFamily::Doom || profile->family==FusionBatchActionFamily::Jalapeno)
    {
        TryGetFusionBatchInstantTicks(data->kind,data->animationSpeed,plant->mDoSpecialCountdown);
        Play(plant,"anim_explode",plant->mDoSpecialCountdown); data->shootSeconds=0;
    }
    if (profile->family==FusionBatchActionFamily::ManualFume) plant->mLaunchCounter=0;
    if(SourceLotus41Kind(data->kind)&&FusionUsesSource41Plant(data->kind))InitializeNativeSnowLotus41(plant);
    if (data->kind==1042) data->batchShotCount=0;
    if (data->kind==1171) { plant->mDoSpecialCountdown=2000; data->batchMode=0; }
    LawnNet::NetTrace("Fusion native Batch init id=%u kind=%u speed=%.9g launch=%d special=%d",plant->mNetId,data->kind,data->animationSpeed,plant->mLaunchCounter,plant->mDoSpecialCountdown);
}
void NativeBatchPlantPlaced(Plant* plant)
{
    const auto* data=GetNativePlantData(plant);
    if (!data || !Host(plant) || plant->mDead || plant->mApp->IsIZombieLevel()) return;
    if(FusionUsesSource41Plant(data->kind)&&SourceWallNut41JalaKind(data->kind)&&data->secondParent==16){
        (void)ApplyNativeSourceJala41(plant->mBoard,plant->mRow,1800,16);return; // Actual MixEvent incoming Jalapeno16.
    }
    std::array<int,3> rows{}; size_t count=0;
    if (!TryGetFusionBatchEntryRows(data->kind,plant->mRow,GetNativeFusionRowCount(plant->mBoard),rows,count)) return;
    for (size_t i=0;i<count;++i) FireRow(plant->mBoard,rows[i]);
    LawnNet::NetTrace("Fusion native Batch entry id=%u kind=%u rows=%zu moving=0",plant->mNetId,data->kind,count);
}
bool UpdateNativeBatchAction(Plant* plant)
{
    if(UpdateSourceSeaFed41(plant))return true;
    if(UpdateNativeSnowLotus41(plant))return true;
    if(UpdateSourceScaredy41(plant))return true;
    const auto* profile=Profile(plant); if (!profile) return false;
    if (!Host(plant) || plant->mDead) return true;
    if(GetNativePlantData(plant)->kind==906&&FusionUsesSource41Plant(906)&&!NativePlantDisabled363(plant)){
        NativePlant41Key key;if(!TryBindNativePlant41(plant,key))return true;
        AdvanceNativeAttributeClock41(plant,.01f,SourceObsidianSpike906Attribute41);
        plant=ResolveNativeAttributePlant41(key);if(!plant)return true;
    }
    const auto family=profile->family;
    if (family==FusionBatchActionFamily::Contact)
    {
        if (UpdateNativeColdContact(plant)) return true;
        if (profile->kind==1044)
        {
            float x=0,y=0;
            if (!Ground(plant,x,y)) return true;
            Zombie* target=nullptr;
            while (plant->mBoard->IterateZombies(target))
            {
                if (!Normal(target) || target->mRow!=plant->mRow || !target->mHasHead ||
                    GetNativeFusionZombieStatus(target)==10) continue;
                const auto r=target->GetZombieRect();
                bool touch=false;
                for (size_t i=0;i<2;++i)
                { FusionBatchArea a; if (TryMakeFusionDoomPuffTrigger(i,x,y,a) && FusionBatchAreaTouchesRect(a,r.mX,r.mY,r.mWidth,r.mHeight)) touch=true; }
                if (!touch) continue;
                Particle(plant->mBoard,x,y,PARTICLE_DOOM);
                plant->mBoard->ShakeBoard(1,4); plant->mApp->PlaySample(Sexy::SOUND_DOOMSHROOM);
                SmallBlast(plant,false);
                // Source contact attacks before setting exploded, then Die.
                plant->mState=STATE_DOINGSPECIAL;
                plant->Die();
                break;
            }
        }
        return true;
    }
    if (family==FusionBatchActionFamily::ManualFume)
    { if (plant->mLaunchCounter>0) --plant->mLaunchCounter; return true; }
    if (family==FusionBatchActionFamily::Squash) { if(!UpdateNativeSourceSquashTail4_41(plant))Squash(plant); return true; }
    if (family==FusionBatchActionFamily::Doom || family==FusionBatchActionFamily::Jalapeno || family==FusionBatchActionFamily::Hypno || family==FusionBatchActionFamily::Passive) return true;
    auto* data=GetNativePlantData(plant);
    if (family==FusionBatchActionFamily::Threepeater && plant->mState==STATE_READY && !plant->mStateCountdown)
    { Emit(plant,FusionUsesSource41Plant(data->kind)?Timing(plant)->projectileKind:0,plant->mRow); plant->mState=STATE_NOTREADY; }
    if (family==FusionBatchActionFamily::Scaredy)
    {
        const bool nearby=NearScaredy(plant);
        if (data->kind==1042 && nearby)
        {
            uint32_t after=0; bool explode=false;
            if (!TryAdvanceFusionScaredyDoom(data->batchShotCount,true,after,explode)) return true;
            data->batchShotCount=after;
            if (explode)
            {
                float x=0,y=0; if (!Ground(plant,x,y)) return true;
                ApplyNativeBatchDoomAt(plant->mBoard,x,y,plant->mPlantCol,plant->mRow);
                plant->Die(); return true;
            }
        }
        if (UpdateScaredyFear(plant,nearby)) { }
        else if (nearby)
        {
            if (plant->mState!=STATE_SCAREDYSHROOM_SCARED)
            { plant->mState=STATE_SCAREDYSHROOM_SCARED; Play(plant,"anim_scaredidle",100,true); }
        }
        else if (plant->mState==STATE_SCAREDYSHROOM_SCARED)
        { plant->mState=STATE_NOTREADY; plant->PlayIdleAnim(15); }
    }
    if ((SourceCaltrop41(plant)?AdvanceNativeSourceAttackCounter41(plant):--plant->mLaunchCounter)>0) return true;
    if (family==FusionBatchActionFamily::Caltrop)
    {
        TryGetFusionCaltropCycleTicks(data->kind,RandRangeFloat(-.1f,.1f),plant->mLaunchCounter);
        Zombie* z=nullptr; bool found=false;
        if(SourceCaltrop41(plant))found=SourceCaltropReady41(plant);
        else while (plant->mBoard->IterateZombies(z)) if (Normal(z) && z->mRow==plant->mRow && Touches(plant,z,false)) { found=true; break; }
        if (found && data->shootSeconds<0)
        { BeginNativeShooterShot(plant,*Timing(plant)); Play(plant,"anim_attack",static_cast<int>(std::ceil(FusionShooterDuration(*Timing(plant),data->animationSpeed)*100))); }
        return true;
    }
    // ScaredFume intentionally resets to the exact CSV interval, without the
    // ordinary PlantShootUpdate multiplicative jitter.
    if (family==FusionBatchActionFamily::AdaptiveFume) plant->mLaunchCounter=151;
    else if (data->kind==1042)
    {
        auto clock=*Timing(plant);
        if (!TryGetFusionScaredyDoomInterval(data->batchShotCount,clock.attackIntervalSeconds)) return true;
        ResetNativeShooterLaunchCounter(plant,clock);
    }
    else ResetNativeShooterLaunchCounter(plant,*Timing(plant));
    if (family==FusionBatchActionFamily::Scaredy && (plant->mState==STATE_SCAREDYSHROOM_SCARED ||
        plant->mState==STATE_SCAREDYSHROOM_LOWERING || plant->mState==STATE_SCAREDYSHROOM_RAISING)) return true;
    if (data->shootSeconds>=0) return true;
    if (family==FusionBatchActionFamily::AdaptiveFume)
    {
        const bool close=Acquire(plant,true)!=nullptr;
        if (!close && !Acquire(plant,false)) return true;
        plant->mState=close?STATE_KERNELPULT_BUTTER:STATE_NOTREADY;
    }
    else if (!Acquire(plant,false)) return true;
    BeginNativeShooterShot(plant,*Timing(plant));
    Play(plant,"anim_shooting",static_cast<int>(std::ceil(FusionShooterDuration(*Timing(plant),data->animationSpeed)*100)));
    return true;
}
void UpdateNativeBatchActionPhase(Plant* plant)
{
    if(const auto*d=GetNativePlantData(plant);d&&SourceLotus41Kind(d->kind)&&FusionUsesSource41Plant(d->kind))return;
    if(SourceScaredy41Plant(plant)||SourceSeaFed41(plant))return;
    const auto* profile=Profile(plant); if (!profile || !Host(plant) || plant->mDead) return;
    auto* data=GetNativePlantData(plant);
    // Presentation mirrors the host counter; clients never own a second timer.
    if (data->kind==1171) data->batchMode=plant->mDoSpecialCountdown==0?1:0;
    if (const auto* timing=Timing(plant))
    {
        UpdateNativeShooterPhase(plant,*timing);
        if (profile->family==FusionBatchActionFamily::AdaptiveFume && data->shootSeconds<0) plant->mState=STATE_NOTREADY;
    }
    else { data->idleSeconds+=.01f; if (data->shootSeconds>=0) data->shootSeconds+=.01f; }
}
bool DispatchNativeBatchShot(Plant* plant)
{
    if(SourceScaredy41Plant(plant))return true;
    const auto* profile=Profile(plant); if (!profile || !Timing(plant)) return false;
    if (!Host(plant) || plant->mDead) return true;
    const auto* data=GetNativePlantData(plant); const auto* timing=Timing(plant);
    for (size_t i=0;i<timing->eventClipSeconds.size();++i)
    {
        bool due=false; if (!TryGetFusionShooterEventAtCounter(*timing,data->animationSpeed,plant->mShootingCounter,i,due) || !due) continue;
        if (profile->family==FusionBatchActionFamily::Caltrop)
        { if(SourceCaltrop41(plant)){(void)SourceCaltropStrike41(plant);}else if (!ApplyNativeFireCaltropStrike(plant)) HitArea(plant,false); }
        else if (profile->family==FusionBatchActionFamily::Gloom) {
            if(FusionUsesSource41Plant(data->kind)){
                NativePlant41Key key;if(!TryBindNativePlant41(plant,key)||!DispatchNativeSourcePlantOnShoot41(plant))return true;
                plant=ResolveNativeAttributePlant41(key);if(!plant)return true;data=GetNativePlantData(plant);
            }
            ApplyNativeAction266GloomAttack(plant);
        }
        else if (profile->family==FusionBatchActionFamily::ManualFume) HitFume(plant,true,profile->damage);
        else if (profile->family==FusionBatchActionFamily::AdaptiveFume && plant->mState==STATE_KERNELPULT_BUTTER) HitFume(plant);
        else if (profile->family==FusionBatchActionFamily::Threepeater)
        {
            const uint16_t payload=FusionUsesSource41Plant(data->kind)?timing->projectileKind:0;
            Emit(plant,payload,plant->mRow);
            if (plant->mRow<GetNativeFusionRowCount(plant->mBoard)-1) Emit(plant,payload,plant->mRow+1,kFusionThreeLower);
            if (plant->mRow>0) Emit(plant,payload,plant->mRow-1,kFusionThreeUpper);
            if (plant->mRow==0 || plant->mRow==GetNativeFusionRowCount(plant->mBoard)-1)
            { plant->mState=STATE_READY; plant->mStateCountdown=21; } // This frame's common-- leaves20; Invoke is wall-time, independent of Speed.
        }
        else if (data->kind==1170) LaunchNativePotatoPuff(plant,20);
        else if (data->kind==1171)
        {
            const bool prepared=plant->mDoSpecialCountdown>0;
            if (LaunchNativePotatoPuff(plant,prepared?600:60) && prepared)
            { plant->mPlantHealth-=75; plant->mEatenFlashCountdown=25; NativePlantHealthChanged(plant); if (plant->mPlantHealth<=0&&!TryNativeSourcePlantFatalHealthRescue41(plant)) plant->Die(); }
        }
        else if (Emit(plant,timing->projectileKind,plant->mRow) && data->kind==1042)
        {
            uint32_t after=0; bool explode=false;
            if (TryAdvanceFusionScaredyDoom(data->batchShotCount,false,after,explode)) GetNativePlantData(plant)->batchShotCount=after;
        }
    }
    return true;
}
bool ApplyNativeBatchSpecial(Plant* plant)
{
    const auto* profile=Profile(plant);
    if (profile && profile->kind==1171) return true; // Common native countdown reached source preparation20s.
    if (!profile || (profile->family!=FusionBatchActionFamily::Doom && profile->family!=FusionBatchActionFamily::Jalapeno)) return false;
    if (!Host(plant) || plant->mDead) return true;
    auto* board=plant->mBoard; const int col=plant->mPlantCol,row=plant->mRow; float x=0,y=0; Ground(plant,x,y);
    if (profile->family==FusionBatchActionFamily::Jalapeno)
    { FireRow(board,row); plant->Die(); return true; }
    // Source Doom removes itself before SetDoom.
    plant->Die();
    ApplyNativeBatchDoomAt(board,x,y,col,row,profile->damage,true,profile->kind==1040);
    return true;
}
bool IsNativePlantActivationTarget(const Plant* plant)
{
    const auto* data=GetNativePlantData(plant);
    return data&&(IsNativeSourceDeathChomper956_41(plant)||IsNativeSourceGoldScaryPot220_41(plant)||IsNativeSourcePinkOnion973_41(plant)||IsNativeSourceSunStar1307_41(plant)||(FusionUsesSource41Plant(data->kind)&&SourceCornFume41Kind(data->kind))||CanActivateNativeSourcePortalNut945_41(plant)||CanActivateNativeSourceWallNut41(plant)||CanActivateNativeSourceLanternPea41(plant)||(data->kind==312&&FusionUsesSource41Plant(312))||(data->kind==1347&&FusionUsesSource41Plant(1347))||(FusionUsesSource41Plant(data->kind)&&SourcePumpkin41ClickKind(data->kind))||data->kind==1043||(data->kind==957&&FusionUsesSource41Plant(957))||(data->kind==1393&&FusionUsesSource41Plant(1393))||IsNativeSource41FreePeaTapPlant(plant));
}

bool TryActivateNativeDoomFume(Plant* plant)
{
    if(ActivateNativeSourceDoomFume1043_41(plant))return true;
    if(TryActivateNativeDerivedFume41(plant))return true;
    const auto* data=GetNativePlantData(plant);
    if (!data || data->kind!=1043) return false;
    if (!Host(plant) || plant->mDead || plant->mLaunchCounter!=0) return true;
    const auto* clock=Timing(plant);
    if (!clock || !BeginNativeShooterShot(plant,*clock)) return true;
    plant->mLaunchCounter=6000;
    Play(plant,"anim_shooting",static_cast<int>(std::ceil(FusionShooterDuration(*clock,data->animationSpeed)*100)));
    LawnNet::NetTrace("Fusion native DoomFume activate id=%u cooldown=%d tick=%d",plant->mNetId,plant->mLaunchCounter,plant->mBoard->mMainCounter);
    return true;
}
namespace
{
bool CanonicalBoard(Board* board)
{
    const auto* context=GetNativeContext(board);
    return context && board->mApp && board->mApp->mBoard==board && !board->mApp->NetIsClient() &&
        board->mApp->mGameScene==SCENE_PLAYING && context->selection.State().phase==FusionBankPhase::Playing &&
        NativeFusionBackgroundValid(static_cast<uint8_t>(board->mBackground)) && board->mBoardFadeOutCounter<0;
}
}
void ApplyNativeBatchFireRow(Board* board,int row,int damage,bool fix)
{
    if (CanonicalBoard(board)) FireRow(board,row,damage,fix);
}
void ApplyNativeBatchDoomAt(Board* board,float x,float y,int col,int row,int damage,bool setPit,bool iceDoom)
{
    if(HasNativeTravelAdvanced369(board,38))setPit=false;
    if (!CanonicalBoard(board) || (damage!=1800&&damage!=1000000) || row<0 || row>=GetNativeFusionRowCount(board) ||
        !std::isfinite(x) || !std::isfinite(y) || (setPit && !board->IsValidGridCell(col,row))) return;
    // Source default position is relative to the cell's logical Shadow anchor.
    x-=.3f*static_cast<float>(kFusionBasePixelsX); y-=.2f*static_cast<float>(kFusionBasePixelsY);
    std::vector<ZombieID> targets; Zombie* zombie=nullptr;
    while (board->IterateZombies(zombie))
    {
        if (!Normal(zombie)) continue; const auto r=zombie->GetZombieRect();
        if (iceDoom || FusionDoomTouchesRect(x,y,r.mX,r.mY,r.mWidth,r.mHeight)) targets.push_back(board->ZombieGetID(zombie));
    }
    for (auto id:targets) if ((zombie=board->ZombieTryToGet(id)) && Normal(zombie))
    {
        if (iceDoom) ApplyNativeColdFreeze(zombie,kFusionColdMaximumFreezeTicks);
        if(damage==1800)ApplyNativeFusionCherryDamage(zombie);else ApplyNativeSourceCharred315(zombie,damage);
    }
    GridItem* item=nullptr;
    while (board->IterateGridItems(item))
    {
        if (item->mDead || item->mGridItemType!=GRIDITEM_LADDER || !board->IsValidGridCell(item->mGridX,item->mGridY)) continue;
        const double w=.98*.7*kFusionBasePixelsX,h=2.09*.7*kFusionBasePixelsY;
        if (FusionDoomTouchesRect(x,y,board->GetCellCenterX(item->mGridX,item->mGridY)+.3*kFusionBasePixelsX-w*.5,
            board->GridToPixelY(item->mGridX,item->mGridY)+50-.6*kFusionBasePixelsY-h*.5,w,h)) item->GridItemDie();
    }
    if (setPit)
    {
        Plant* other=nullptr; std::vector<uint32_t> plants;
        while (board->IteratePlants(other)) if (!other->mDead && other->mPlantCol==col && other->mRow==row) plants.push_back(board->mPlants.DataArrayGetID(other));
        for (auto id:plants) if ((other=board->mPlants.DataArrayTryToGet(id)) && !other->mDead) other->Die();
        if (board->mGridItems.mSize<board->mGridItems.mMaxSize)
            if (auto* crater=board->AddACrater(col,row)) crater->mGridItemCounter=18000; // Source GridItem.CraterUpdate90/180s.
    }
    board->mApp->PlaySample(Sexy::SOUND_DOOMSHROOM); board->ShakeBoard(3,-4); Particle(board,x,y,PARTICLE_DOOM);
    LawnNet::NetTrace("Fusion native Doom col=%d row=%d pit=%d ice=%d damage=%d tick=%d",col,row,setPit?1:0,iceDoom?1:0,damage,board->mMainCounter);
}

namespace {
struct BlastRef41 {uint32_t uid;uint16_t net;};
struct Blast41 {
 Board* board;LawnApp* app;uint64_t serial;uint32_t epoch;int row,raw,report;
 float x,y;bool jala,ice,fix;std::vector<BlastRef41> refs;bool typedIce41=false;uint8_t iceEffect41=0;
 bool Same()const {if(!app||app->mBoard!=board||!serial||GetNativeContextLifetimeSerial41(board)!=serial)return false;const auto* c=GetNativeContext(board);return c&&c->epoch==epoch;}
 Zombie* Live(BlastRef41 r)const {if(!Same())return nullptr;auto* z=board->mZombies.DataArrayTryToGet(r.uid);return z&&!z->mDead&&z->mNetId==r.net?z:nullptr;}
};
bool JalaTarget41(int kind,int status,int dz,bool controlled) {
 // BoardAction.<FireLineDamage>.MoveNext497C80: these are ZombieType,
 // not status aliases. Balloon-pumpkins44/46 are hit irrespective of row/MC.
 return ((!controlled&&dz==0)||kind==44||kind==46)&&status!=21;
}
int IceBlastRaw41(const Blast41&a,const Zombie*z)
{if(a.iceEffect41!=2)return a.raw;const float maximum=float(int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth);return int32_t(uint32_t(a.raw)+uint32_t(int32_t(maximum*.3f)));}
bool GatherBlast41(Blast41& a,const NativeSourceBlastAfter41* after=nullptr) {
 if(after&&(!after->ready||!after->apply))return false;
 if(!a.Same()||a.app->NetIsClient()||!CanonicalBoard(a.board)||
    !NativeSourceDamage41WorldSupported(a.board)||a.row<0||a.row>=GetNativeFusionRowCount(a.board)||
    a.raw<0||a.report< -1||a.report>=65535||(a.report!=-1&&(!FusionFindPlant(a.report)||!FusionUsesSource41Plant(uint16_t(a.report))))||
    !std::isfinite(a.x)||!std::isfinite(a.y))return false;
 Zombie* z=nullptr;while(a.board->IterateZombies(z)) {
  if(z->mDead)continue;const auto* d=GetNativeSourceZombieData(z);if(!d)return false;
  if(a.jala) {if(!JalaTarget41(d->kind,GetNativeFusionZombieStatus(z),z->mRow-a.row,z->mMindControlled))continue;}
  else if(a.ice) {if(z->mMindControlled)continue;}
  else {
   // SetDoom489A30 is Physics.OverlapCircleAll over all four source layers.
   // Do not borrow the hostile-only Miasma layer admission predicate.
   std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool enabled=false;
   if(!QueryNativeMiasmaRootCollider41(z,points,count,enabled))return false;if(!enabled)continue;
   for(unsigned i=0;i<count;++i){points[i].x=float((points[i].x-a.x)/kFusionBasePixelsX);points[i].y=float((points[i].y-a.y)/GetNativeFusionPixelsY(a.board));}
   bool hit=false;if(!TryMiasmaCirclePolygon41(0,0,5,{points.data(),count},hit))return false;if(!hit)continue;
  }
  if(after&&!after->ready(z,after->context))return false;
  if(a.jala&&(d->kind==16||d->kind==18||d->kind==201)) {if(!CanRetireNativeSourceZombie313(z,2))return false;}
  else if(a.jala&&d->kind==126) {} // exact source no-damage branch
  else if(a.jala&&(d->kind==111||d->kind==127)) {
   if(!CanApplyNativeSourceTypedDamage41(z,1,int((int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth)/3),a.report,true))return false;
  } else if(a.typedIce41?!CanApplyNativeSourceTypedDamage41(z,12,IceBlastRaw41(a,z),a.report,false):!CanApplyNativeSourceCharred315(z,a.raw,nullptr,a.report,a.jala&&a.fix))return false;
  a.refs.push_back({a.board->mZombies.DataArrayGetID(z),z->mNetId});
 }
 return true;
}
Blast41 BlastArgs41(Board* b,float x,float y,int row,int raw,int report,bool jala,bool ice,bool fix=false) {
 return {b,b?b->mApp:nullptr,b?GetNativeContextLifetimeSerial41(b):0,b&&GetNativeContext(b)?GetNativeContext(b)->epoch:0,row,raw,report,x,y,jala,ice,fix,{}};
}
void ApplyBlastVictims41(Blast41& a,const NativeSourceBlastAfter41* after=nullptr) {
 for(auto ref:a.refs) {
  auto* z=a.Live(ref);if(!a.Same())return;if(!z)continue;
  const int kind=GetNativeSourceZombieData(z)->kind;
  if(a.jala) {
   if(kind==16||kind==18||kind==201)RetireNativeSourceZombie313(z,2);
   else if(kind==126){} // Source still invokes Action after this deliberate no-damage branch.
   else if(kind==111||kind==127)ApplyNativeSourceTypedDamage41(z,1,int((int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth)/3),a.report,true);
   else {NativeWarmAfterDamage(z);z=a.Live(ref);if(!a.Same())return;if(z)ApplyNativeSourceCharred315(z,a.raw,a.report,a.fix);}
   if(!a.Same())return;
   // Unity's queued Destroy does not end this delegate continuation. Resolve
   // the same allocated full generation, including a genuinely retired victim.
   if(after){z=a.board->mZombies.DataArrayTryToGet(ref.uid);if(z&&z->mNetId!=ref.net)z=nullptr;if(z||after->receiveDestroyed)after->apply(z,after->context);if(!a.Same())return;}
   continue;
  }
  if(a.ice){if(a.typedIce41){NativePoisonRecipient41 retained;if(CaptureNativePoisonRecipient41(z,retained))(void)ApplyNativeColdFreezeAllocated41(retained,500,0);}else ApplyNativeColdFreeze(z,500);z=a.Live(ref);if(!a.Same())return;if(!z)continue;}
  if(a.typedIce41)ApplyNativeSourceTypedDamage41(z,12,IceBlastRaw41(a,z),a.report,false);else ApplyNativeSourceCharred315(z,a.raw,a.report);
  if(!a.Same())return;
  if(after){z=a.board->mZombies.DataArrayTryToGet(ref.uid);if(z&&z->mNetId!=ref.net)z=nullptr;if(z||after->receiveDestroyed)after->apply(z,after->context);if(!a.Same())return;}
 }
}
}
#include "FusionSourceSmallDoom41.inc"
bool CanApplyNativeSourceJala41(Board* b,int row,int raw,int report,const NativeSourceBlastAfter41* after,bool fix) {
 auto a=BlastArgs41(b,0,0,row,raw,report,true,false,fix);return CanApplyNativeSourcePotFireRow41(b,row)&&GatherBlast41(a,after);
}
bool ApplyNativeSourceJala41(Board* b,int row,int raw,int report,const NativeSourceBlastAfter41* after,bool fix) {
 auto a=BlastArgs41(b,0,0,row,raw,report,true,false,fix);if(!CanApplyNativeSourcePotFireRow41(b,row)||!GatherBlast41(a,after))return false;
 // Source sound/visual birth precedes the ordinary coroutine's first pass.
 b->DoFwoosh(row);LawnNet::NetBroadcastFwoosh(b->mApp,row);b->mApp->PlayFoley(FOLEY_JALAPENO_IGNITE);b->ShakeBoard(3,-4);
 ApplyBlastVictims41(a,after);if(!a.Same())return true;
 ApplyNativeSourcePotFireRow41(b,row);if(!a.Same())return true;
 GridItem* item=nullptr;while(b->IterateGridItems(item))if(!item->mDead&&item->mGridItemType==GRIDITEM_LADDER&&item->mGridY==row)item->GridItemDie();
 b->mIceTimer[row]=(std::min)(b->mIceTimer[row],20);return true;
}
namespace {
GridItem* ExistingDoomCrater41(Board* b,int col,int row) {
 GridItem* item=nullptr;while(b->IterateGridItems(item))if(!item->mDead&&item->mGridItemType==GRIDITEM_CRATER&&item->mGridX==col&&item->mGridY==row)return item;
 return nullptr;
}
}
bool CanApplyNativeSourceDoom41(Board* b,float x,float y,int col,int row,bool pit,bool ice,int raw,int report,const NativeSourceBlastAfter41* after) {
 if(!b)return false;
 // SetCrater48AC70 water branch uses the real same-cell LilyPad factory.
 if(pit&&b->IsValidGridCell(col,row)&&b->IsPoolSquare(col,row)){if(!CanCreateNativeBrownLily41(b,col,row))return false;auto water=BlastArgs41(b,x,y,row,raw,report,false,ice);return GatherBlast41(water,after);}
 if(pit&&(!b->IsValidGridCell(col,row)||(!ExistingDoomCrater41(b,col,row)&&
    (b->IsPoolSquare(col,row)||b->mGridItems.mSize>=b->mGridItems.mMaxSize))))return false;
 auto a=BlastArgs41(b,x,y,row,raw,report,false,ice);return GatherBlast41(a,after);
}
bool ApplyNativeSourceDoom41(Board* b,float x,float y,int col,int row,bool pit,bool ice,int raw,int report,const NativeSourceBlastAfter41* after) {
 if(!CanApplyNativeSourceDoom41(b,x,y,col,row,pit,ice,raw,report,after))return false;
 auto a=BlastArgs41(b,x,y,row,raw,report,false,ice);if(!GatherBlast41(a,after))return false;
 ApplyBlastVictims41(a,after);if(!a.Same())return true;
 // Native presentation is shared; source effect/model parity is a separate
 // resource dependency. No source effect ID is aliased to a native enum.
 b->mApp->PlaySample(Sexy::SOUND_DOOMSHROOM);b->ShakeBoard(3,-4);Particle(b,x,y,PARTICLE_DOOM);
 if(pit&&a.Same()&&b->IsPoolSquare(col,row)){(void)CreateNativeBrownLily41(b,col,row);return true;}
 if(pit&&a.Same()) {
  // Existing source Crater refresh returns before destroying plants.
  if(auto* crater=ExistingDoomCrater41(b,col,row)){InitializeNativeSourceCrater41(crater,x,y);return true;}
  if(auto* crater=b->AddACrater(col,row)) {
   InitializeNativeSourceCrater41(crater,x,y);
   // SetCrater snapshots GetPlantsAt AFTER blast callbacks and creates the
   // crater before virtual Die(0). Capture generations, never retain pointers
   // across the first plant's recursive death/replacement callback.
   std::vector<NativePlant41Key> plants;Plant* plant=nullptr;
   while(b->IteratePlants(plant))if(!plant->mDead&&plant->mPlantCol==col&&plant->mRow==row) {
    NativePlant41Key key;if(TryBindNativePlant41(plant,key))plants.push_back(key);
   }
   for(const auto& key:plants){if(!a.Same())return true;if(auto* current=ResolveNativeAttributePlant41(key))current->Die(0);}
  }
 }
 return true;
}

bool ApplyNativeSourceIceDoomNoPit41(Board*b,float x,float y,int row,int raw,int report,uint8_t effect){
 if(!b||(effect!=0&&effect!=2))return false;
 // Actual id25 argument is the optional presentation index, not effect25.
 auto a=BlastArgs41(b,x-.3f*float(kFusionBasePixelsX),y-.3f*float(GetNativeFusionPixelsY(b)),row,raw,report,false,true);a.typedIce41=true;a.iceEffect41=effect;
 if(!GatherBlast41(a))return false;(void)SpawnNativeSourceEffect269(b,29,a.x,a.y,Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,row,0),true);if(!a.Same())return true;ApplyBlastVictims41(a);if(!a.Same())return true;
 std::vector<uint32_t>grids;GridItem*g=nullptr;while(b->IterateGridItems(g))if(!g->mDead&&(g->mGridItemType==GRIDITEM_LADDER||g->mGridItemType==GRIDITEM_FUSION_FREEZED))grids.push_back(b->mGridItems.DataArrayGetID(g));
 for(auto uid:grids){if(!a.Same())return true;g=b->mGridItems.DataArrayTryToGet(uid);if(!g||g->mDead)continue;if(g->mGridItemType==GRIDITEM_LADDER)g->GridItemDie();else if(g->mGridItemType==GRIDITEM_FUSION_FREEZED)DamageNativeFrozenPlant41(g,raw,false);}
 if(a.Same()){b->ShakeBoard(3,-4);LawnNet::NetPlaySourceSound284(a.app,41,.5f,1.f);}return true;
 // An unbound actual PS29 remains cosmetic debt, never native Doom.
}

void NativeBatchPlantRemoving(Plant* plant,int reason)
{
    if (!plant || reason<0 || reason>7 || !CanonicalBoard(plant->mBoard) || plant->mNetGhost ||
        !plant->mIsOnBoard || !plant->mDead) return;
    const auto* data=GetNativePlantData(plant);
    if (!data || (data->kind!=1044 && data->kind!=1171)) return;
    if(data->kind==1044&&FusionUsesSource41Plant(data->kind))return; // Source removal callback owns it once.
    const auto kind=data->kind;
    float x=0,y=0;
    if (!Ground(plant,x,y)) return;
    const bool potato=kind==1171;
    if (!potato && plant->mState==STATE_DOINGSPECIAL) return; // Already emitted by contact.
    if(potato&&FusionUsesSource41Plant(1171)){
        if(!NativeSourceDamage41WorldSupported(plant->mBoard)||!GetNativeSourcePlantNodePoint(plant,"Shadow",x,y))return;
        const int raw=data->sourceAttack41.damage;ApplyNativeSourcePotatoArea41(plant->mBoard,x,y,plant->mRow,raw,1171);
        Particle(plant->mBoard,x,y,PARTICLE_POTATO_MINE);LawnNet::NetPlaySourceSound284(plant->mApp,47,.5f,1);return;
    }
    SmallBlast(plant,potato);
    if (potato)
    { Particle(plant->mBoard,x,y-static_cast<float>(.2*kFusionBasePixelsY),PARTICLE_POTATO_MINE); plant->mApp->PlaySample(Sexy::SOUND_POTATO_MINE); }
    LawnNet::NetTrace("Fusion native Batch death id=%u kind=%u reason=%d damage=%d tick=%d",
        plant->mNetId,kind,reason,potato?600:1800,plant->mBoard->mMainCounter);
}
void NativeBatchZombieDying(Zombie* zombie)
{
    if (!zombie || zombie->mNetGhost || !CanonicalBoard(zombie->mBoard)) return;
    auto* action=GetNativeZombieActionData(zombie);
    if (!action || (!action->doomOnDeath && !action->jalaedOnDeath)) return;
    float x=0,y=0;
    if (!zombie->GetShadowCenter(x,y)) return;
    const bool doom=action->doomOnDeath,jalaed=action->jalaedOnDeath;
    action->doomOnDeath=false; action->jalaedOnDeath=false; // Consume before recursive damage.
    LawnNet::NetTrace("Fusion native Doom tag consumed zombie=%u tick=%d",zombie->mNetId,zombie->mBoard->mMainCounter);
    if (doom&&FusionUsesSource41Zombie(GetNativeFusionZombieKind(zombie))) {
        auto* board=zombie->mBoard;auto* app=zombie->mApp;const auto serial=GetNativeContextLifetimeSerial41(board);const auto uid=board->mZombies.DataArrayGetID(zombie);
        // Source Zombie death passes position=zero and doomWithPit=false for
        // the fresh ordinary1045 writer; SetDoom derives the cell centre.
        const int col=board->PixelToGridXKeepOnBoard(int(x),int(y)),row=zombie->mRow;
        const float cx=float(board->GetCellCenterX(col,row)-.3*kFusionBasePixelsX);
        const float cy=float(board->GetPosYBasedOnRow(cx,row)+50-.2*GetNativeFusionPixelsY(board));
        (void)ApplyNativeSourceDoom41(board,cx,cy,col,row,false,false,1800,-1);
        if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||board->mZombies.DataArrayTryToGet(uid)!=zombie)return;
    }
    else if(doom)ApplyNativeBatchDoomAt(zombie->mBoard,x,y,-1,zombie->mRow,1800,false,false);
    if (jalaed) ApplyNativeFireSourceExplosion(zombie,100,true);
}
bool HandleNativeBatchPlantEaten(Zombie* zombie,Plant* plant)
{
    // Source NPCs call this helper directly, before EatPlant/chew sound.
    // An owned source reaction must execute once through EatPlant instead.
    if(NativeSourceEatEffect41OwnsReaction(zombie,plant))return false;
    if(HandleNativeLastPlants269Eaten(zombie,plant))return true;
    if(HandleNativeSummonPlants269Eaten(zombie,plant))return true;
    const auto* data=GetNativePlantData(plant);
    if (!data || (data->kind!=8 && data->kind!=1022 && data->kind!=1024 && data->kind!=1045)) return false;
    if (!Normal(zombie) || !Host(plant) || plant->mDead || zombie->mBoard!=plant->mBoard) return true;
    const auto before=*data; auto* board=plant->mBoard; const int col=plant->mPlantCol,row=plant->mRow;
    if (before.kind==1045)
    {
        auto* action=GetOrCreateNativeZombieActionData(zombie);
        if (!action) return true;
        action->doomOnDeath=true;
    }
    zombie->StopEating(); zombie->StartMindControlled(); plant->Die();
    if (before.kind==1022)
    {
        if (IsNativeSourceZombie(zombie))
        {
            if (!TryShrinkNativeSourceZombie(zombie))
            {
                LawnNet::NetTrace("Fusion source Zombie shrink rejected id=%u",zombie->mNetId);
                return true;
            }
        }
        else
        {
            zombie->mBodyHealth/=2; zombie->mBodyMaxHealth/=2;
            if (zombie->mHelmMaxHealth>0) { zombie->mHelmHealth/=2; zombie->mHelmMaxHealth/=2; }
            if (zombie->mShieldMaxHealth>0) { zombie->mShieldHealth/=2; zombie->mShieldMaxHealth/=2; }
            zombie->mScaleZombie*=.5f; zombie->UpdateAnimSpeed();
        }
        if (auto* action=GetOrCreateNativeZombieActionData(zombie)) action->scale=zombie->mScaleZombie;
    }
    if (before.kind==1024)
    {
        NativePlantData replacement; replacement.kind=9; replacement.packetId=before.packetId;
        replacement.owner=before.owner; replacement.randomOrigin=before.randomOrigin;
        TrySpawnNativeFusionPlant(board,col,row,replacement);
    }
    Particle(board,zombie->mPosX+60,zombie->mPosY+40,PARTICLE_MIND_CONTROL);
    zombie->TrySpawnLevelAward();
    LawnNet::NetTrace("Fusion native Batch hypnotize kind=%u zombie=%u shrink=%d replacement=%d",before.kind,zombie->mNetId,before.kind==1022?1:0,before.kind==1024?9:-1);
    return true;
}
bool NativeNecroflame228_41(const Plant*p) {const auto*d=GetNativePlantData(p);return d&&d->kind==228&&FusionUsesSource41Plant(228);}
bool NativeBatchPlantUntargetable(const Plant* plant)
{
    const auto* p=Profile(plant);
    return p && p->family==FusionBatchActionFamily::Squash && plant->mState>=STATE_SQUASH_LOOK && plant->mState<=STATE_SQUASH_DONE_FALLING;
}
bool NativeBatchPlantInvincible(const Plant* plant)
{
    const auto* p=Profile(plant);
    return p && (p->family==FusionBatchActionFamily::Doom || p->family==FusionBatchActionFamily::Jalapeno || NativeBatchPlantUntargetable(plant));
}
bool GetNativeBatchContactPlantRect(const Plant* plant,Sexy::Rect& rect)
{
    const auto* profile=Profile(plant);
    if (!profile || profile->family!=FusionBatchActionFamily::Contact) return false;
    float x=0,y=0;
    if (!const_cast<Plant*>(plant)->GetShadowCenter(x,y)) return false;
    FusionBatchArea area;
    if (const auto* cold=FindFusionColdContactProfile(profile->kind))
    {
        area.width=cold->width*kFusionBasePixelsX;
        area.height=cold->height*kFusionBasePixelsY;
        area.x=x+cold->centerXFromShadow*kFusionBasePixelsX-area.width*.5;
        area.y=y-cold->centerYFromShadow*kFusionBasePixelsY-area.height*.5;
    }
    else
    {
        if (profile->kind!=1044 || !TryMakeFusionDoomPuffTrigger(0,x,y,area)) return false;
        FusionBatchArea second;
        if (!TryMakeFusionDoomPuffTrigger(1,x,y,second)) return false;
        const double right=(std::max)(area.x+area.width,second.x+second.width);
        const double bottom=(std::max)(area.y+area.height,second.y+second.height);
        area.x=(std::min)(area.x,second.x);area.y=(std::min)(area.y,second.y);
        area.width=right-area.x;area.height=bottom-area.y;
    }
    const int left=static_cast<int>(std::floor(area.x)),top=static_cast<int>(std::floor(area.y));
    rect=Sexy::Rect(left,top,static_cast<int>(std::ceil(area.x+area.width))-left,
        static_cast<int>(std::ceil(area.y+area.height))-top);
    return true;
}
bool GetNativeBatchVisualPose(const Plant* plant,const char*& state,float& elapsed)
{
    const auto* p=Profile(plant); if (!p) return false;
    const auto* d=GetNativePlantData(plant); const char* next="idle";
    if(SourceSeaFed41(plant)){state=d->batchMode?(d->kind==1297?"freezed":"eat"):"idle";elapsed=d->batchMode?d->shootSeconds:d->idleSeconds;return true;}
    if(SourceLotus41Kind(d->kind)&&FusionUsesSource41Plant(d->kind)){state=d->batchMode?"recover":"idle";elapsed=d->batchMode?d->shootSeconds:d->idleSeconds;return true;}
    if(GetSourceScaredy41Pose(plant,state,elapsed))return true;
    FusionScaredyFearTiming fear;
    if (TryGetFusionScaredyFearTiming(d->kind,d->animationSpeed,fear) &&
        (plant->mState==STATE_SCAREDYSHROOM_LOWERING || plant->mState==STATE_SCAREDYSHROOM_RAISING))
    {
        const bool lower=plant->mState==STATE_SCAREDYSHROOM_LOWERING;
        state=lower?"scared":"scaredgrow";
        elapsed=(std::max)(0,(lower?fear.lowering:fear.raising)-plant->mStateCountdown)*.01f;
        return true;
    }
    if (p->family==FusionBatchActionFamily::Doom || p->family==FusionBatchActionFamily::Jalapeno) next="explode";
    else if (p->family==FusionBatchActionFamily::Scaredy && plant->mState==STATE_SCAREDYSHROOM_SCARED) next="scaredidle";
    else if (p->family==FusionBatchActionFamily::ManualFume && d->shootSeconds<0 && plant->mLaunchCounter>0) next="rest";
    else if (p->family==FusionBatchActionFamily::Squash)
    {
        if (plant->mState==STATE_SQUASH_LOOK) next=plant->mTargetX<plant->mX?"lookleft":"lookright";
        else if (plant->mState==STATE_SQUASH_PRE_LAUNCH || plant->mState==STATE_SQUASH_RISING) next="jump";
        else if (plant->mState==STATE_SQUASH_FALLING || plant->mState==STATE_SQUASH_DONE_FALLING) next="jumppop";
    }
    else if (d->shootSeconds>=0) { const auto* t=Timing(plant); if (t) next=t->visualState; }
    state=next; elapsed=d->shootSeconds>=0?d->shootSeconds:d->idleSeconds;
    if (p->family==FusionBatchActionFamily::Squash && plant->mState==STATE_SQUASH_RISING)
        elapsed+=.55f/d->animationSpeed; // AnimMove does not restart the source jump clip.
    return std::isfinite(elapsed) && elapsed>=0;
}
bool IsNativeBatchProjectile(const Projectile* p)
{
    const auto* d=GetNativeProjectileData(p); if (!d) return false;
    const bool batch=(d->sourceRevision41&&(d->kind==92||d->kind==155)) || d->kind==13 || (d->kind==9 && p->mMotionType==MOTION_STRAIGHT) ||
        (d->kind==0 && (d->specialType==kFusionThreeUpper || d->specialType==kFusionThreeLower));
    return batch && NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
}
bool GetNativeBatchProjectileCenter(const Projectile* p,float& x,float& y)
{
    if (!IsNativeBatchProjectile(p)) return false;
    x=p->mPosX+20; y=p->mPosY+p->mPosZ+20;
    return std::isfinite(x) && std::isfinite(y);
}
bool IsNativeSource41Projectile(const Projectile* p)
{ return Source41SunProjectile(p) || Source41ReplacementProjectile(p) || Source41ThreeProjectile(p) || Source41SharedSplitProjectile(p); }
bool MoveNativeSource41Projectile(Projectile* p)
{
    if (!IsNativeSource41Projectile(p)) return false;
    if (!Host(p) || p->mDead) return true;
    if (NativeBatchProjectileExpired(p)) { p->Die(); return true; }
    auto* board=p->mBoard;
    if (!Source41ThreeProjectile(p))
    {
        auto* data=GetNativeProjectileData(p);
        // Replacement preserves the native incoming trajectory. Split phases
        // retain the existing turn order: old velocity integrates this tick.
        if (data->specialType==1 || data->specialType==2)
        {
            p->mVelX=p->mMotionType==MOTION_BACKWARDS?-std::abs(p->mVelX):std::abs(p->mVelX);
            const double x=(p->mPosX+20-board->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
            uint8_t next=data->specialType;
            if (!TryAdvanceFusionSplitProjectilePhase(x,-10.0,data->specialType,next)) { p->Die(); return true; }
            if (next!=data->specialType)
            {
                if(data->sourceRevision41&&!ChangeNativeProjectileSourceMovingWay41(p,0)){p->Die();return true;}
                data->specialType=next; p->mMotionType=MOTION_STRAIGHT;
                const auto* trace=std::getenv("PVZ_COOP_SMOKE_FUSION_SOURCE110");
                if(data->kind==175&&trace&&trace[0]=='1'&&!trace[1])
                    LawnNet::NetTrace("SMOKE_SOURCE110_SPLIT_RETURN projectile=%u kind=%u report=%d phase=2 way=%u sourceX=%.9g minX=-10 oldVelocityX=%.9g tick=%d actualTurn=1",
                        p->mNetId,data->kind,data->sourceFromType41,data->sourceMovingWay41,x,p->mVelX,board->mMainCounter);
                // New source payload identity retains its conversion stamp.
                p->SyncFireballPresentationDirection();
            }
        }
        p->mPosX+=p->mVelX; p->mPosY+=p->mVelY; p->mShadowY+=p->mVelY;
        return true;
    }
    const float centerY=p->mPosY+p->mPosZ+20;
    const float pixelsY=float(GetNativeFusionPixelsY(board));
    const float landY=board->StageHasRoof()?GetNativeFusionRoofRowY350(board,p->mPosX+20,p->mRow):float(board->GridToPixelY(0,p->mRow));
    float step=0;
    const float sourceSpeed=GetNativeProjectileData(p)->sourceNormalSpeed41;
    if (!TryGetFusionSource41ThreeStep(landY+50-pixelsY,centerY,sourceSpeed,step)) { p->Die(); return true; }
    // MoveWay_right2.ShadowUpdate uses the old body position-.7, before this
    // FixedUpdate velocity is integrated. The native shadow keeps its actor.
    p->mShadowY=centerY+.7f*pixelsY;
    p->mVelX=float(sourceSpeed*kFusionBasePixelsX*.01); p->mVelY=step;
    p->mPosX+=p->mVelX; p->mPosY+=step;
    return true;
}

bool MoveNativeBatchProjectile(Projectile* p)
{
    if (!IsNativeBatchProjectile(p)) return false;
    if (!Host(p) || p->mDead) return true;
    if (NativeBatchProjectileExpired(p)) { p->Die(); return true; }
    auto* d=GetNativeProjectileData(p); float dy=0;
    if (d->specialType && TryGetFusionThreeVerticalStep(d->specialType,(std::max)(p->mProjectileAge-1,0),dy))
    {
        const int from=(std::max)(0,(std::min)(p->mRow,GetNativeFusionRowCount(p->mBoard)-2));
        const int pitch=p->mBoard->GridToPixelY(0,from+1)-p->mBoard->GridToPixelY(0,from);
        dy=static_cast<float>(double(dy)*pitch/100.);
    }
    p->mVelY=dy; p->mPosX+=p->mVelX; p->mPosY+=dy; p->mShadowY+=dy;
    return true;
}
bool UpdateNativeSourceSpread41(Plant* p)
{
    const auto*d=GetNativePlantData(p);if(!d||!FusionUsesSource41Plant(d->kind)||(d->kind!=1396&&d->kind!=1397))return false;
    if(!Host(p)||p->mDead)return true;
    auto* b=p->mBoard;auto* app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
    const int col=p->mPlantCol,row=p->mRow;const uint16_t main=d->kind==1396?7:9;
    const auto owner=d->owner;const auto packet=d->packetId;const bool random=d->randomOrigin;
    const auto same=[&]{const auto*c=app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial?GetNativeContext(b):nullptr;return c&&c->epoch==epoch;};
    p->Die(0);if(!same())return true;
    std::vector<uint32_t> old;Plant* q=nullptr;
    while(b->IteratePlants(q))if(!q->mDead&&q->mPlantCol==col&&q->mRow==row)if(const auto*n=GetNativePlantData(q);n&&n->kind==6)old.push_back(b->mPlants.DataArrayGetID(q));
    for(auto uid:old){if(!same())return true;if((q=b->mPlants.DataArrayTryToGet(uid))&&!q->mDead)q->Die(2);}
    FusionPuffSpread377Plan plan;
    if(TryPlanFusionPuffSpread377(6,main,old.size()+1,plan)){
        if(main==9){plan.count=0;const size_t count=old.size()+1;plan.children[plan.count++]={1,0};if(count==3)plan.children[plan.count++]={1,0};for(size_t i=1;i<count;++i)plan.children[plan.count++]={0,-1};for(size_t i=1;i<count;++i)plan.children[plan.count++]={0,1};}
        for(size_t i=0;i<plan.count;++i){if(!same())return true;NativePlantData child;child.kind=6;child.owner=owner;child.packetId=packet;child.randomOrigin=random;(void)TrySpawnNativeFusionPlant(b,col+plan.children[i].column,row+plan.children[i].row,child);}
    }
    if(same()){NativePlantData child;child.kind=main;child.owner=owner;child.packetId=packet;child.randomOrigin=random;(void)TrySpawnNativeFusionPlant(b,col,row,child);}
    return true;
}
bool ApplyNativeBatchProjectileImpact(Projectile* p,Zombie* z)
{
    const auto* source=GetNativeProjectileData(p);const bool black=source&&source->sourceRevision41&&source->kind==22;
    if (!black&&!IsNativeBatchProjectile(p)) return false;
    if(GetNativeProjectileData(p)->sourceRevision41&&(GetNativeProjectileData(p)->kind==92||black)){
        if(!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;const auto shot=*GetNativeProjectileData(p);
        auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b),epoch=uint64_t(GetNativeContext(b)->epoch);
        const auto uid=b->mProjectiles.DataArrayGetID(p),zuid=z?b->mZombies.DataArrayGetID(z):0;const auto*zd=GetNativeSourceZombieData(z);const auto token=zd?zd->instanceToken:0;
        if(z&&!ApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false))return true;
        if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return true;const auto*c=GetNativeContext(b);if(!c||c->epoch!=epoch)return true;
        p=b->mProjectiles.DataArrayTryToGet(uid);if(!p||p->mDead)return true;z=b->mZombies.DataArrayTryToGet(zuid);zd=GetNativeSourceZombieData(z);if(!zd||zd->instanceToken!=token)z=nullptr;
        if(black)(void)SpawnNativeSourceEffect269(b,26,p->mPosX+20,p->mPosY+p->mPosZ+20,p->mRenderOrder,true);else Particle(b,p->mPosX+20,p->mPosY+p->mPosZ+20,PARTICLE_PUFF_SPLAT);p->PlayImpactSound(z);p->Die();return true;
    }
    if (!Host(p) || p->mDead || (z && (!Normal(z) || NativeWater268ZombieCaptured(z) || z->mRow!=p->mRow))) return true;
    if (IsNativeHotProjectile(p)) return ApplyNativeFireImpact(p,z);
    const auto data=*GetNativeProjectileData(p);
    if (z && data.kind==13)
    {
        auto* action=GetOrCreateNativeZombieActionData(z); uint8_t after=0; bool control=false;
        if (!action || !TryAdvanceFusionPuffColors(action->colorMask,data.effectVariant,after,control)) return true;
        action->colorMask=after;
        if (control) { z->StopEating(); z->StartMindControlled(); z->TrySpawnLevelAward(); }
        else z->TakeDamage(data.damage,0U);
        LawnNet::NetTrace("Fusion native Batch color projectile=%u target=%u color=%u mask=%u hypnotize=%d",p->mNetId,z->mNetId,data.effectVariant,after,control?1:0);
    }
    else if (z)
    {
        const int body=z->mBodyHealth,helm=z->mHelmHealth,shield=z->mShieldHealth;
        z->TakeDamage(data.damage,0U);
        LawnNet::NetTrace("Fusion native Batch impact projectile=%u kind=%u target=%u row=%d pool=%d damage=%d body=%d->%d helm=%d->%d shield=%d->%d tick=%d",
            p->mNetId,data.kind,z->mNetId,z->mRow,z->mInPool?1:0,data.damage,body,z->mBodyHealth,helm,z->mHelmHealth,shield,z->mShieldHealth,p->mBoard->mMainCounter);
    }
    p->PlayImpactSound(z); Particle(p->mBoard,p->mPosX+20,p->mPosY+p->mPosZ+20,data.kind?PARTICLE_PUFF_SPLAT:PARTICLE_PEA_SPLAT); p->Die();
    return true;
}
bool GetNativeBatchProjectileRect(const Projectile* p,Sexy::Rect& rect)
{
    if (!IsNativeBatchProjectile(p)) return false;
    if(GetNativeProjectileData(p)->sourceRevision41&&(GetNativeProjectileData(p)->kind==92||GetNativeProjectileData(p)->kind==155)){
        const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20,px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
        rect=Sexy::Rect(int(std::floor(x-.16f*px)),int(std::floor(y-(.43096197f*.5f-.08048099f)*py)),int(std::ceil(.32f*px)),int(std::ceil(.43096197f*py)));return true;
    }
    if (GetNativeProjectileData(p)->kind==0) return false; // Reuse the existing native Pea collision rectangle.
    // Native collider adaptation; the existing logical40x40 centre is retained.
    FusionBaseRect r;
    if (!TryMakeFusionPuffRect(p->mPosX+20,p->mPosY+p->mPosZ+20,r)) { rect=Sexy::Rect(); return true; }
    const int x=static_cast<int>(std::floor(r.x)),y=static_cast<int>(std::floor(r.y));
    rect=Sexy::Rect(x,y,static_cast<int>(std::ceil(r.x+r.width))-x,static_cast<int>(std::ceil(r.y+r.height))-y); return true;
}
bool NativeBatchProjectileCanHit(const Projectile* p,Zombie* z)
{ return IsNativeBatchProjectile(p) && Normal(z) && !NativeWater268ZombieCaptured(z) && z->mBoard==p->mBoard && z->mRow==p->mRow; }
bool NativeBatchProjectileExpired(const Projectile* p)
{
    if ((!IsNativeBatchProjectile(p) && !IsNativeSource41Projectile(p)) || !Host(p)) return false;
    auto* b=p->mBoard;
    const double x=(p->mPosX+20-b->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
    const double pixelsY=GetNativeFusionPixelsY(b);
    const double y=2.3-(p->mPosY+p->mPosZ+20-(b->GridToPixelY(0,0)+50))/pixelsY;
    const double bottom=2.3-(b->GridToPixelY(0,GetNativeFusionRowCount(b)-1)-b->GridToPixelY(0,0))/pixelsY-.6;
    const auto* data=GetNativeProjectileData(p);
    if(Source41SharedSplitProjectile(p))return NativeTimedPeaProjectileExpired(p);
    if (Source41ReplacementProjectile(p) && (data->specialType==1 || data->specialType==2))
        return FusionStraightProjectileExpired(*FindFusionStraightProjectileProfile(1),x,y,p->mProjectileAge,
            -10,1.35*(b->GetColumnCount()-1)-4.8+1.85,bottom,6.5,data->specialType);
    return FusionCherryProjectileExpired(x,y,p->mProjectileAge,-10,1.35*(b->GetColumnCount()-1)-4.8+1.85,bottom,6.5);
}
#include "FusionSourceBigSpike1487_41.inc"

}
