#include "FusionNativeUltimatePortalNut945_41.h"
#include "FusionNativeFinish363.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativePlantDamage.h"
#include "FusionSourceJala41Rules.h"
#include "FusionNativeEffects269.h"
#include "FusionMiasmaCollision41.h"
#include "../../Sexy.TodLib/TodFoley.h"
#include "FusionNativeTravelConsumers369.h"
#include <limits>
#include <bit>
#include "FusionNativeProjectileBuff369.h"
#include "FusionNativeFire.h"
#include "FusionNativeGoldTorch932_41.h"
#include "FusionNativeBlackHoleTorch313_41.h"
#include "FusionNativeSourceFreshBulletClass41.h"
#include "FusionNativePudding218_41.h"
#include "FusionNativeUltimateTorch41.h"
#include "FusionNativeThrowLandEvent17_41.h"
#include "FusionSourceSmoothTrack12_41Rules.h"
#include "FusionNativeProducer.h"
#include "FusionNativeSourceProjectileMotion41.h"
#include "FusionNativeCardCost41.h"
#include "FusionNativeShooterBatch.h"
#include "FusionGeneratedKernel41Rules.h"
#include "FusionNativeRemaining6_41.h"
#include "FusionNativePortal41.h"
#include "FusionNativeGarg41.h"
#include "FusionSourceTorch41Rules.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativeReactive41.h"
#include "FusionNativeShooterTiming.h"
#include "FusionSourceCaltrop41Rules.h"
#include "FusionNativeZombie313Dispatch.h"
#include "FusionShulk268Rules.h"
#include "NativeSpecialZombie269.h"
#include "FusionNativePlacement.h"
#include "FusionNativeCompanions269.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeCold.h"
#include "FusionNativePoison.h"
#include "FusionNativeWorldActors269.h"
#include "FusionNativeWater268.h"
#include "FusionNativeZombies.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeZombieVisual.h"
#include "FusionFireRules.h"
#include "FusionNative.h"
#include "FusionNativeAdventure273.h"
#include "FusionNativeMorePlants269Backend.h"
#include "FusionNativeCherryShooter.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeBasePlants.h"
#include "FusionNativeVisual.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionDeathRules.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../Board.h"
#include "../Net/NetCommon.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../Sexy.TodLib/TodParticle.h"
#include <algorithm>
#include <vector>
#include <cmath>

namespace LawnFusion
{
namespace
{
bool HostObject(const GameObject* object)
{
    return object && object->mApp && !object->mApp->NetIsClient() && !object->mNetGhost &&
        IsNativeFusionBoard(object->mBoard) && NativeFusionBackgroundValid(static_cast<uint8_t>(object->mBoard->mBackground));
}
bool AllocatedNormal(Zombie* target)
{
    if (!HostObject(target) || !IsNativeFusionGroundZombie(target)) return false;
    const auto id = target->mBoard->mZombies.DataArrayGetID(target);
    return id && target->mBoard->mZombies.DataArrayTryToGet(id) == target;
}
bool LiveNormal(Zombie* target)
{
    return AllocatedNormal(target) && !target->IsDeadOrDying() && target->mBodyHealth > 0 &&
        !target->mMindControlled && !target->IsFlying() &&
        (!GetNativeSourceZombieData(target) ||
            (!target->mOnHighGround && target->mZombiePhase == PHASE_ZOMBIE_NORMAL));
}
bool BlockedShield(const Zombie* target)
{
    return target->mShieldType == SHIELDTYPE_DOOR || target->mShieldType == SHIELDTYPE_LADDER;
}
bool GetIncoming(Projectile* projectile, NativeProjectileData& data, bool& legacyPea)
{
    legacyPea = false;
    if (const auto* existing = GetNativeProjectileData(projectile))
    {
        data = *existing;
        return (data.sourceCapturedAttack41&&NativeProjectileMetadataValid(data,projectile->mProjectileType,projectile->mMotionType))||NativeSource1425ProjectileMetadata41(data,projectile->mProjectileType,projectile->mMotionType)||FusionFireProjectileMetadataValid(data.kind,NativeProjectileValidationDamage369(data),data.sunOnHit,data.fireState,
            data.lastTorchId,data.lastTorchToken,projectile->mProjectileType,data.kind==0&&data.effectVariant==1);
    }
    // Current native-Fusion factory invariant: the only untyped friendly PEA
    // is source0. Other supported PEA-backed payloads are already typed. Fail
    // closed for every other motion/type; new factories must revisit this rule.
    if (projectile->mProjectileType != PROJECTILE_PEA || projectile->mMotionType != MOTION_STRAIGHT ||
        projectile->GetProjectileDef().mDamage != 20) return false;
    data = {};
    legacyPea = true;
    return true;
}
bool SourceFirePeasCore41(Board* board,uint16_t torchId,uint32_t torchToken,Projectile* original,const NativeProjectileData& incoming,
    const FusionTorchConversion& plan)
{
    // Legacy DTOs did not retain the source way/report/clock. Never infer
    // those facts from an ambiguous native phase while upgrading a payload.
    if(!incoming.sourceRevision41)return false;
    NativeProjectileData data;
    if(!CaptureNativeProjectileSource41(original,data))return false;
    float copiedRootScale=0;if(SourceUltimateTorchFlat41(plan.kind)&&!GetNativeSourceProjectileUniformRootScale41(original,copiedRootScale))return false;
    // Actual FirePeas copies normalSpeed, replacing only an exact0 by6.
    data.sourceNormalSpeed41=incoming.sourceNormalSpeed41==0.f?6.f:incoming.sourceNormalSpeed41;
    const int64_t actual=int64_t(incoming.damage)*plan.sourceDamageMultiplier+plan.sourceDamageAddition;
    if (actual<0 || actual>(std::numeric_limits<int>::max)()) return false;
    data.kind=plan.kind;if(SourceUltimateTorchFlat41(data.kind))data.sourceProjectileScale41=copiedRootScale;if(data.kind==124||data.kind==125)data.sourceBulletStatus41=6; data.damage=int(actual);data.sourceCapturedAttack41=incoming.sourceCapturedAttack41&&plan.sourceDamageMultiplier!=0; data.sunOnHit=plan.kind==109?0:plan.sunOnHit; data.fireState=plan.fireState;
    data.sourceUnmodifiedDamage369=data.damage==plan.damage?0:plan.damage;
    data.effectVariant=0;
    data.lastTorchId=torchId; data.lastTorchToken=torchToken;
    const auto type=NativeProjectileMetadataType(data);
    if (!NativeProjectileMetadataValid(data,type,original->mMotionType) ||
        board->mProjectiles.mSize>=board->mProjectiles.mMaxSize || !EnsureNativeProjectileVisuals(board,data.kind)) return false;
    auto* fresh=board->AddProjectile(int(original->mPosX),int(original->mPosY),original->mRenderOrder,original->mRow,type);
    if (!fresh) return false;
    if (!fresh->mNetId) fresh->mNetId=board->NetAllocId();
    if (!fresh->mNetId) { fresh->Die(); return false; }
    fresh->mPosX=original->mPosX; fresh->mPosY=original->mPosY; fresh->mPosZ=original->mPosZ;
    fresh->mX=original->mX; fresh->mY=original->mY; fresh->mShadowY=original->mShadowY;
    fresh->mVelX=original->mVelX; fresh->mVelY=original->mVelY; fresh->mVelZ=original->mVelZ; fresh->mAccZ=original->mAccZ;
    fresh->mMotionType=original->mMotionType; fresh->mOnHighGround=original->mOnHighGround;
    fresh->mRotation=original->mRotation; fresh->mRotationSpeed=original->mRotationSpeed;
    fresh->mProjectileAge=original->mProjectileAge;
    fresh->mDamageRangeFlags=original->mDamageRangeFlags;
    fresh->mOverrideColor=original->mOverrideColor; fresh->mFilterEffect=original->mFilterEffect;
    if (!AttachNativeProjectile(board,fresh,data)) { fresh->Die(); return false; }
    if (!InitializeNativeSource41ProjectileAnimation(fresh,data.kind)) { fresh->Die(); return false; }
    if (plan.sourceSound) board->mApp->PlayFoley(FOLEY_FIREPEA);
    // Primary BoardAction.FirePeas invokes the old payload's conversion hook,
    // then retires it only after the complete replacement has been created.
    original->Die();
    return true;
}

bool SourceFirePeas41(Plant* torch,Projectile* original,const NativeProjectileData& incoming,const FusionTorchConversion& plan)
{return SourceFirePeasCore41(torch->mBoard,torch->mNetId,GetNativePlantData(torch)->instanceToken,original,incoming,plan);}

bool ReplaceProjectile(Plant* torch, Projectile* original, const NativeProjectileData& incoming,
    const FusionTorchConversion& plan)
{
    if (plan.source41) return SourceFirePeas41(torch,original,incoming,plan);
    Board* board = torch->mBoard;
    NativeProjectileData melted;
    melted.kind=plan.kind;melted.damage=plan.damage;melted.specialType=incoming.specialType;
    if(incoming.sourceUnmodifiedDamage369&&plan.damage==incoming.sourceUnmodifiedDamage369)
    {melted.sourceUnmodifiedDamage369=plan.damage;melted.damage=incoming.damage;}
    melted.lastTorchId=torch->mNetId;melted.lastTorchToken=GetNativePlantData(torch)->instanceToken;
    if(!NativeProjectileMetadataValid(melted,PROJECTILE_PEA,original->mMotionType))return false;
    if (board->mProjectiles.mSize >= board->mProjectiles.mMaxSize ||
        !EnsureNativeProjectileVisuals(board,plan.kind)) return false;
    auto* fresh = board->AddProjectile(static_cast<int>(original->mPosX),static_cast<int>(original->mPosY),
        original->mRenderOrder,original->mRow,PROJECTILE_PEA);
    if (!fresh) return false;
    if (!fresh->mNetId) fresh->mNetId = board->NetAllocId();
    if (!fresh->mNetId) { fresh->Die(); return false; }
    fresh->mPosX=original->mPosX; fresh->mPosY=original->mPosY; fresh->mPosZ=original->mPosZ;
    fresh->mX=original->mX; fresh->mY=original->mY; fresh->mShadowY=original->mShadowY;
    fresh->mVelX=original->mVelX; fresh->mVelY=original->mVelY; fresh->mVelZ=original->mVelZ; fresh->mAccZ=original->mAccZ;
    fresh->mMotionType=original->mMotionType; fresh->mOnHighGround=original->mOnHighGround;
    fresh->mRotation=original->mRotation; fresh->mRotationSpeed=original->mRotationSpeed;
    fresh->mDamageRangeFlags=original->mDamageRangeFlags;
    fresh->mOverrideColor=original->mOverrideColor; fresh->mFilterEffect=original->mFilterEffect;
    fresh->mExtraAdditiveColor=original->mExtraAdditiveColor; fresh->mEnableExtraAdditiveDraw=original->mEnableExtraAdditiveDraw;
    const auto* plant = GetNativePlantData(torch);
    if (!AttachNativeProjectile(board,fresh,melted)) { fresh->Die(); return false; }
    // IceTorch copies source theExistTime (Bullet+0x48), retaining a Three or
    // Rage trajectory's phase. Ordinary Torchwood melting starts a fresh age.
    if(plant->kind==1182)fresh->mProjectileAge=original->mProjectileAge;
    LawnNet::NetTrace("Fusion native Torchwood melt torch=%u token=%u old=%u new=%u damage=%d age=%d motion=%d special=%u",
        torch->mNetId,plant->instanceToken,original->mNetId,fresh->mNetId,melted.damage,fresh->mProjectileAge,
        fresh->mMotionType,melted.specialType);
    original->Die();
    return true;
}
}

bool IsNativeHotProjectile(const Projectile* projectile)
{
    const auto* data = GetNativeProjectileData(projectile);
    return data && data->fireState > 0 && data->kind != 8 &&
        ((data->sourceCapturedAttack41&&NativeProjectileMetadataValid(*data,projectile->mProjectileType,projectile->mMotionType))||NativeSource1425ProjectileMetadata41(*data,projectile->mProjectileType,projectile->mMotionType)||IsNativeMore269Projectile(projectile)||FusionFireProjectileMetadataValid(data->kind,NativeProjectileValidationDamage369(*data),data->sunOnHit,
        data->fireState,data->lastTorchId,data->lastTorchToken,projectile->mProjectileType,data->kind==0&&data->effectVariant==1));
}
bool TryConvertNativeTorchProjectile(Plant* torch,Projectile* projectile,uint16_t sourceTorchKind,bool& counted)
{
    counted=false;
    const auto* plant=GetNativePlantData(torch);
    if(!plant||plant->kind!=sourceTorchKind||!HostObject(torch)||torch->mDead||!torch->mNetId||!plant->instanceToken||
       !HostObject(projectile)||projectile->mDead||projectile->mBoard!=torch->mBoard)return false;
    NativeProjectileData candidate;bool legacyPea=false;
    if(!GetIncoming(projectile,candidate,legacyPea))return false;
    FusionTorchConversion plan;
    if(!TryResolveFusionTorchConversion(sourceTorchKind,candidate.kind,NativeProjectileValidationDamage369(candidate),candidate.sunOnHit,
        candidate.fireState,candidate.specialType,projectile->mRow==torch->mRow,
        sourceTorchKind==1056&&candidate.isZombieBullet,projectile->mMotionType,
        candidate.lastTorchId,candidate.lastTorchToken,torch->mNetId,plant->instanceToken,plan,
        candidate.kind==0&&candidate.effectVariant==1,FusionUsesSource41Plant(sourceTorchKind),
        NativeSource1425ProjectileMetadata41(candidate,projectile->mProjectileType,projectile->mMotionType)?candidate.sourceFromType41:-2,candidate.sourceCapturedAttack41))return false;
    if(plan.action==FusionTorchConversionAction::ThreeYellow)
    {
        if(!EmitNativeFireThree(torch,plan.source41?&candidate:nullptr))return false;
        projectile->Die();counted=true;return true;
    }
    if(plan.replace)
    {
        if(!ReplaceProjectile(torch,projectile,candidate,plan))return false;
        NativeFireConversionCommitted(torch);counted=true;return true;
    }
    const auto before369=candidate;
    candidate.kind=plan.kind;candidate.damage=plan.damage;candidate.sourceUnmodifiedDamage369=0;
    if(before369.sourceUnmodifiedDamage369)
    {
        int64_t actual=plan.damage;
        if((candidate.kind==0||candidate.kind==10)&&(before369.kind==0||before369.kind==10||before369.kind==15||before369.kind==97))
            actual=int64_t(before369.damage)+plan.damage-before369.sourceUnmodifiedDamage369;
        else if((candidate.kind==8||candidate.kind==1)&&plan.damage%before369.sourceUnmodifiedDamage369==0)
            actual=int64_t(before369.damage)*(plan.damage/before369.sourceUnmodifiedDamage369);
        if(actual<=0||actual>(std::numeric_limits<int>::max)())return false;
        if(actual!=plan.damage){candidate.sourceUnmodifiedDamage369=plan.damage;candidate.damage=int(actual);}
    }
    candidate.fireState=plan.fireState;candidate.sunOnHit=plan.sunOnHit;
    if(candidate.kind==0)candidate.effectVariant=plan.smallProjectile?1:0;
    if(plan.stamp){candidate.lastTorchId=torch->mNetId;candidate.lastTorchToken=plant->instanceToken;}
    const auto type=plan.action==FusionTorchConversionAction::Sun?PROJECTILE_PEA:PROJECTILE_FIREBALL;
    if (!(candidate.sourceCapturedAttack41&&NativeProjectileMetadataValid(candidate,type,projectile->mMotionType))&&!NativeSource1425ProjectileMetadata41(candidate,type,projectile->mMotionType)&&!FusionFireProjectileMetadataValid(candidate.kind,NativeProjectileValidationDamage369(candidate),candidate.sunOnHit,candidate.fireState,
        candidate.lastTorchId,candidate.lastTorchToken,type,candidate.kind==0&&candidate.effectVariant==1)) return false;
    if(!NativeProjectileMetadataValid(candidate,type,projectile->mMotionType))return false;
    // Column is only a legacy cosmetic guard, not the source identity.
    projectile->mHitTorchwoodGridX=-1;
    if(type==PROJECTILE_FIREBALL&&projectile->mProjectileType!=PROJECTILE_FIREBALL)
        projectile->ConvertToFireball(torch->mPlantCol);
    if (legacyPea) projectile->mVelX=3.33f; // Materialize its old effective native motion, formerly a constant.
    if (!AttachNativeProjectile(torch->mBoard,projectile,candidate)) { projectile->Die(); return false; }
    NativeFireConversionCommitted(torch);
    LawnNet::NetTrace("Fusion native Torchwood yellow torch=%u token=%u projectile=%u damage=%d vx=%.9g age=%d special=%u",
        torch->mNetId,plant->instanceToken,projectile->mNetId,candidate.damage,projectile->mVelX,
        projectile->mProjectileAge,candidate.specialType);
    counted=true;return true;
}
bool ConvertNativeSourceBloverSnow97_41(Board*b,Projectile*p,uint16_t kind,uint16_t id,uint32_t token)
{
    const auto*d=GetNativeProjectileData(p);
    if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!id||!token||
       (kind!=363&&kind!=1276)||!FusionUsesSource41Plant(kind)||!NativeSourceDamage41WorldSupported(b)||
       !p||p->mBoard!=b||p->mDead||p->mNetGhost||!d||!d->sourceRevision41||d->kind!=15||d->isZombieBullet||
       !NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType))return false;
    FusionTorchConversion plan;plan.source41=plan.replace=true;plan.kind=97;plan.damage=NativeProjectileValidationDamage369(*d);plan.sourceSound=false;
    return SourceFirePeasCore41(b,id,token,p,*d,plan);
}
bool ConvertNativeSourceKelpTorch41(Plant*torch,Projectile*p)
{
    const auto*t=GetNativePlantData(torch);const auto*d=GetNativeProjectileData(p);
    if(!t||t->kind!=1056||!FusionUsesSource41Plant(1056)||!HostObject(torch)||torch->mDead||!torch->mNetId||!t->instanceToken||
       !p||p->mBoard!=torch->mBoard||p->mDead||p->mNetGhost||!d||!d->sourceRevision41||d->isZombieBullet||
       !NativeSourceDamage41WorldSupported(torch->mBoard)||!NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType)||
       (d->lastTorchId==torch->mNetId&&d->lastTorchToken==t->instanceToken)||
       (d->sourceMovingWay41!=5&&p->mRow!=torch->mRow))return false;
    // Actual KelpTorch.OnTriggerEnter: same Team, source way5 or same row.
    // Bullet C4 remains independent of Team and is retained by FirePeas.
    FusionTorchConversion plan;plan.source41=plan.replace=true;
    if(d->kind==0&&!d->fireState){plan.kind=0;plan.fireState=1;}
    else if(d->kind==10&&!d->fireState){plan.kind=10;plan.fireState=1;}
    else if(d->kind==15&&!d->fireState){plan.kind=0;}
    else if(d->kind==29&&!d->fireState){plan.kind=30;plan.fireState=1;}
    else return false;
    plan.sourceDamageAddition=d->kind==15?0:20;
    const int64_t nominal=int64_t(NativeProjectileValidationDamage369(*d))+plan.sourceDamageAddition;
    if(nominal<0||nominal>(std::numeric_limits<int>::max)())return false;plan.damage=int(nominal);
    return SourceFirePeasCore41(torch->mBoard,torch->mNetId,t->instanceToken,p,*d,plan);
}

bool SourceTorch41Plant(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceTorch41MainKind(d->kind);}
bool SourceTorch41Touches(Plant*p,Projectile*q)
{
    std::array<float,6> m;if(!GetNativeSourcePlantNodeTransform(p,"",m))return false;
    const auto r=q->GetProjectileRect();const std::array<MiasmaPoint41,4> shot={MiasmaPoint41{float(r.mX),float(r.mY)},MiasmaPoint41{float(r.mX+r.mWidth),float(r.mY)},MiasmaPoint41{float(r.mX+r.mWidth),float(r.mY+r.mHeight)},MiasmaPoint41{float(r.mX),float(r.mY+r.mHeight)}};
    for(const auto&box:kSourceTorch41Boxes)if(box.kind==GetNativePlantData(p)->kind){std::array<MiasmaPoint41,4> points;
        for(unsigned i=0;i<4;++i){const float x=box.x+(i==0||i==3?-.5f:.5f)*box.w,y=box.y+(i<2?-.5f:.5f)*box.h;points[i]={m[0]*x+m[2]*y+m[4],m[1]*x+m[3]*y+m[5]};}
        if(SourceMine41PolygonsTouch(points,shot))return true;
    }return false;
}
bool SourceTorch41Summon(Plant*p)
{
    NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;const auto*d=GetNativePlantData(p);const uint16_t child=d->kind==1059?1057:d->kind==1282?1283:1289;
    NativePlantData request;request.kind=child;request.owner=d->owner;
    for(int col=p->mPlantCol+1;col<p->mBoard->GetColumnCount();++col)if(auto*born=TrySpawnNativeFusionPlant(p->mBoard,col,p->mRow,request)){
        NativeCompanions269BirthEffect(born,born->mRow);if((p=ResolveNativeAttributePlant41(key)))GetNativePlantData(p)->batchShotCount=0;return true;}
    return false;
}
void SourceTorchRootChild41(Plant*p,uint16_t child)
{
    NativePlantData request;request.kind=child;request.owner=GetNativePlantData(p)->owner;
    for(int col=p->mPlantCol+1;col<p->mBoard->GetColumnCount();++col)if(auto*born=TrySpawnNativeFusionPlant(p->mBoard,col,p->mRow,request)){NativeCompanions269BirthEffect(born,born->mRow);return;}
}
void SourceCaltropTorchFire41(Plant*p)
{
    NativePlant41Key key;float x=0,y=0;int raw=0;if(!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"",x,y)||!GetNativeSourceAttackDamage41(p,raw))return;
    std::vector<uint32_t> ids;Zombie*z=nullptr;
    while(key.board->IterateZombies(z))if(!z->mDead&&!z->mMindControlled&&z->mRow==p->mRow){
        const auto*d=GetNativeSourceZombieData(z);std::array<MiasmaPoint41,8> points;uint8_t n=0;bool active=false,touch=false;
        if(!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||!QueryNativeMiasmaRootCollider41(z,points,n,active)||!active)continue;
        const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.board));
        if(FusionShulkBoxPolygon41(x-.5f*px,y-.5f*py,x+.5f*px,y+.5f*py,{points.data(),n},touch)&&touch)ids.push_back(key.board->mZombies.DataArrayGetID(z));
    }
    for(auto uid:ids){if(!(p=ResolveNativeAttributePlant41(key)))return;z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d)continue;const auto token=d->instanceToken;
        LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(59+Sexy::Rand(2)),.5f,1);
        if(SourceCaltrop41Driver(d->kind)&&GetNativeFusionZombieStatus(z)!=1){
            if(d->kind==18)HandleNativeSpecialZombie269DriverCaltrop(z);else NativeZombie313Caltrop(z);
        }else{
            (void)ApplyNativeSourceTypedDamage41(z,1,raw,1061,false);if(!(p=ResolveNativeAttributePlant41(key)))return;
            z=key.board->mZombies.DataArrayTryToGet(uid);d=GetNativeSourceZombieData(z);if(z&&d&&d->instanceToken==token)NativeWarmAfterDamage(z);
        }
    }
}
void SourceTorchSeaSummon41(Plant*p)
{
    const int col=p->mPlantCol+1,row=p->mRow;if(col>=p->mBoard->GetColumnCount())return;
    Plant*q=nullptr;
    while(p->mBoard->IteratePlants(q))if(!q->mDead&&q->mIsOnBoard&&q->mPlantCol==col&&q->mRow==row){
        const auto*d=GetNativePlantData(q);if(d&&d->kind==1431){(void)GrowNativeSourceSeaShroom41(q);return;}}
    NativePlantData request;request.kind=1431;request.owner=GetNativePlantData(p)->owner;
    if(auto*born=TrySpawnNativeFusionPlant(p->mBoard,col,row,request))NativeCompanions269BirthEffect(born,born->mRow);
}
bool SourceTorchFumeInLand41(int s)
{
    if(s>=3&&s<=13)return s==4||s==5||s==6||s==8||s==11;
    if(s>=16&&s<=24)return s==17||s==18||s==19||s==22;
    return s!=44;
}
void SourceTorchFumePulse41(const NativePlant41Key&key)
{
    auto*p=ResolveNativeAttributePlant41(key);if(!p)return;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return;
    std::vector<uint32_t> ids;Zombie*z=nullptr;
    while(key.board->IterateZombies(z))if(!z->mDead&&!z->mMindControlled&&z->mRow==p->mRow&&GetNativeSourceZombieData(z)&&SourceTorchFumeInLand41(GetNativeFusionZombieStatus(z))){
        float zx=0,zy=0;if(GetNativeSourceZombie269NodePoint(z,"",zx,zy)&&zx>x&&zx<x+float(7*kFusionBasePixelsX))ids.push_back(key.board->mZombies.DataArrayGetID(z));}
    for(auto uid:ids){p=ResolveNativeAttributePlant41(key);if(!p)return;z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d)continue;const auto token=d->instanceToken;
        if(!ApplyNativeSourceTypedDamage41(z,1,GetNativePlantData(p)->sourceAttributeCount41,1389,false))continue;
        if(!(p=ResolveNativeAttributePlant41(key)))return;z=key.board->mZombies.DataArrayTryToGet(uid);d=GetNativeSourceZombieData(z);if(z&&d&&d->instanceToken==token)NativeWarmAfterDamage(z);}
    if((p=ResolveNativeAttributePlant41(key)))GetNativePlantData(p)->sourceAttributeCount41=0;
}
void SourceTorchFumeStep41(Plant*p)
{
    NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
    auto*d=GetNativePlantData(p);auto&s=d->sourceTorchFume41;
    // Actual UniTask.Delay(150), three awaits, uses scaled game time even
    // when the Plant Animator is disabled. Destruction cancels its generation.
    for(auto& pulse:s.pending)pulse.elapsed+=.01f;
    for(size_t i=0;i<GetNativePlantData(p)->sourceTorchFume41.pending.size();){
        auto&v=GetNativePlantData(p)->sourceTorchFume41.pending[i];
        if(v.elapsed+1.e-6f<float(v.event+1)*.15f){++i;continue;}
        const bool hit=v.event==0,last=v.event==2;++v.event;
        if(last){GetNativePlantData(p)->sourceTorchFume41.trigger=false;GetNativePlantData(p)->sourceTorchFume41.pending.erase(GetNativePlantData(p)->sourceTorchFume41.pending.begin()+i);}else ++i;
        if(hit)SourceTorchFumePulse41(key);p=ResolveNativeAttributePlant41(key);if(!p)return;
        LawnNet::NetPlaySourceSound284(p->mApp,61,.5f,1);
    }
    d=GetNativePlantData(p);if(NativePlantDisabled363(p))return;auto&state=d->sourceTorchFume41;
    if(!state.phase){if(!state.trigger)return;state.phase=1;state.seconds=0;}
    const float before=state.seconds;state.seconds+=.01f*d->animationSpeed;
    if(state.phase==1&&before<.35f&&state.seconds>=.35f){
        state.pending.push_back({});float x=0,y=0;if(GetNativeSourcePlantNodePoint(p,"Shoot",x,y)){
            p->mApp->AddTodParticle(x,y,p->mRenderOrder+1,PARTICLE_FUMECLOUD);LawnNet::NetBroadcastParticle(p->mApp,x,y,p->mRenderOrder+1,PARTICLE_FUMECLOUD);}
        LawnNet::NetPlaySourceSound284(p->mApp,61,.5f,1);}
    if(state.phase==1&&state.seconds>=.75f){state.phase=2;state.seconds=0;}
    else if(state.phase==2&&state.seconds>=.25f){state.phase=0;state.seconds=0;}
}

bool CanChargeNativeSourceDoomTorch41(const Plant*p,float seconds)
{
    const auto*d=GetNativePlantData(p);return p&&d&&d->kind==1199&&FusionUsesSource41Plant(1199)&&HostObject(p)&&!p->mDead&&
        !p->mBoard->mPaused&&NativeSourceDamage41WorldSupported(p->mBoard)&&NativePlantSourceAttribute41Valid(*d)&&
        std::isfinite(seconds)&&seconds>=0&&std::isfinite(d->sourceAttribute41.remaining+seconds);
}
bool ChargeNativeSourceDoomTorch41(Plant*p,float seconds)
{
    if(!CanChargeNativeSourceDoomTorch41(p,seconds))return false;auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
    if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,(std::min)(600.f,d->sourceAttribute41.remaining+seconds),next))return false;
    // Source status0->18 triggers charge only once; repeat charges extend it.
    if(d->batchMode==0)d->productionTicks=int(std::ceil(.8333333/d->animationSpeed*100));
    d->sourceAttribute41=next;d->batchMode=18;return true;
}
bool InitializeNativeSourceDoomTorch41(Plant*p)
{
    auto*d=GetNativePlantData(p);if(!d||d->kind!=1199||!FusionUsesSource41Plant(1199)||!HostObject(p)||d->sourceAttribute41.ready)return false;
    d->sourceAttribute41.ready=true;return ChargeNativeSourceDoomTorch41(p,60.f);
}
namespace {
bool SourceDoomTorchExpired41(const NativePlant41Key&key)
{
    auto*p=ResolveNativeAttributePlant41(key);if(!p)return false;auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
    if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,0,next))return false;d->sourceAttribute41=next;d->batchMode=0;return true;
}
}
void UpdateNativeSourceDoomTorchCharge41(Plant*p)
{
    const auto*d=GetNativePlantData(p);if(d&&d->kind==1199&&FusionUsesSource41Plant(1199))
        (void)AdvanceNativeAttributeClock41(p,.01f,SourceDoomTorchExpired41);
}
#include "FusionSourceGoldTorch932_41.inc"
#include "FusionSourceBlackHoleTorch313_41.inc"
#include "FusionSourcePudding218_41.inc"
#include "FusionSourceUltimateTorchConverted41.inc"
#include "FusionSourceUltimateTorch41.inc"
bool UpdateNativeSourceTorch41(Plant*p)
{
    if(!SourceTorch41Plant(p))return false;
    if(!HostObject(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
    NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
    if(GetNativePlantData(p)->kind==1389){SourceTorchFumeStep41(p);p=ResolveNativeAttributePlant41(key);if(!p)return true;}
    if(GetNativePlantData(p)->kind==1061&&!NativePlantDisabled363(p)&&p->mLaunchCounter>0&&!--p->mLaunchCounter){
        p->mLaunchCounter=int(std::ceil(100./GetNativePlantData(p)->animationSpeed));SourceCaltropTorchFire41(p);p=ResolveNativeAttributePlant41(key);if(!p)return true;
    }
    if(GetNativePlantData(p)->kind==1199){UpdateNativeSourceDoomTorchCharge41(p);p=ResolveNativeAttributePlant41(key);if(!p)return true;if(GetNativePlantData(p)->productionTicks>0)--GetNativePlantData(p)->productionTicks;}
    GetNativePlantData(p)->idleSeconds+=.01f;
    if(GetNativePlantData(p)->kind==932)return UpdateNativeSourceGoldTorch932_41(p);
    std::vector<uint32_t> ids;Projectile*q=nullptr;while(p->mBoard->IterateProjectiles(q))if(!q->mDead)ids.push_back(p->mBoard->mProjectiles.DataArrayGetID(q));
    for(auto uid:ids){p=ResolveNativeAttributePlant41(key);if(!p)return true;q=key.board->mProjectiles.DataArrayTryToGet(uid);const auto*d=GetNativeProjectileData(q);const auto*t=GetNativePlantData(p);
        if(!q||q->mDead||q->mNetGhost||!d||!d->sourceRevision41||d->isZombieBullet||(d->lastTorchId==p->mNetId&&d->lastTorchToken==t->instanceToken)||
            !NativeProjectileMetadataValid(*d,q->mProjectileType,q->mMotionType)||!SourceTorch41Touches(p,q))continue;
        if(t->kind==1197){(void)ConvertNativeSourceTorchStar41(p,q);continue;}
        // Actual TorchWood.CheckFire5902D0: same Team and ways3/5/12/16 or row.
        const auto way=d->sourceMovingWay41;
        if(t->kind==1199){
            if(way!=3&&way!=5&&way!=12&&way!=16&&q->mRow!=p->mRow)continue;
            const int source=d->kind==0&&d->fireState?24+d->fireState:d->kind;
            const bool charged=t->batchMode==18;
            const bool doom=charged&&(source==23||source==123)&&d->sourceBulletStatus41==0;
            const bool pea=source==0||(charged&&source>=25&&source<=27),snow=source==15;
            if(!pea&&!snow&&!doom)continue;
            FusionTorchConversion plan;plan.source41=plan.replace=true;plan.kind=doom?(source==23?125:124):pea&&charged?110:0;
            plan.fireState=!charged&&pea?1:0;plan.sourceDamageMultiplier=doom?(source==23?6:2):1;plan.sourceDamageAddition=doom?0:pea?(charged?30:20):0;
            const int64_t raw=int64_t(NativeProjectileValidationDamage369(*d))*plan.sourceDamageMultiplier+plan.sourceDamageAddition;if(raw>(std::numeric_limits<int>::max)())continue;plan.damage=int(raw);
            NativeProjectileData input=*d;if(doom)input.sourceBulletStatus41=6;
            if(!SourceFirePeasCore41(key.board,p->mNetId,t->instanceToken,q,input,plan))continue;
            if(!(p=ResolveNativeAttributePlant41(key)))return true;auto*w=GetNativePlantData(p);
            if(doom){SourceAttributeClock41 next;if(TryAssignSourceAttributeCountdown41(w->sourceAttribute41,(std::max)(0.f,w->sourceAttribute41.remaining-10.f),next)){w->sourceAttribute41=next;if(next.remaining==0)w->batchMode=0;}}
            else if(!snow){w->sourceAttributeCount41=int32_t(uint32_t(w->sourceAttributeCount41)+1u);if(!charged&&w->sourceAttributeCount41>60){(void)ChargeNativeSourceDoomTorch41(p,60);GetNativePlantData(p)->sourceAttributeCount41=0;}}continue;
        }
        if(t->kind==1061||t->kind==1421){
            if(way!=5&&q->mRow!=p->mRow)continue;
            const bool nut=d->kind==2&&!d->fireState,puff=d->kind==10&&!d->fireState,spore=t->kind==1421&&d->kind==7;
            if(!nut&&!puff&&!spore)continue;
            FusionTorchConversion plan;plan.source41=plan.replace=true;plan.kind=nut?232:puff?10:0;plan.fireState=nut?0:1;plan.sourceDamageMultiplier=nut?2:1;plan.sourceDamageAddition=nut?0:20;
            const int64_t raw=int64_t(NativeProjectileValidationDamage369(*d))*plan.sourceDamageMultiplier+plan.sourceDamageAddition;if(raw>(std::numeric_limits<int>::max)())continue;plan.damage=int(raw);
            if(!SourceFirePeasCore41(key.board,p->mNetId,t->instanceToken,q,*d,plan))continue;
            if(!(p=ResolveNativeAttributePlant41(key)))return true;auto*w=GetNativePlantData(p);w->batchShotCount+=spore?8:1;
            if(int32_t(w->batchShotCount)>100){w->batchShotCount=0;SourceTorchRootChild41(p,w->kind==1061?1155:1422);}continue;
        }
        if(way!=3&&way!=5&&way!=12&&way!=16&&q->mRow!=p->mRow)continue;
        if(t->kind==1430){
            const bool snow=d->kind==15&&!d->fireState;
            if(!snow&&(d->fireState||(d->kind!=0&&d->kind!=10&&d->kind!=29)))continue;
            FusionTorchConversion plan;plan.source41=plan.replace=true;plan.kind=snow?0:d->kind==29?30:d->kind;
            plan.fireState=snow?0:1;plan.sourceDamageAddition=snow?0:20;
            const int64_t raw=int64_t(NativeProjectileValidationDamage369(*d))+plan.sourceDamageAddition;
            if(raw>(std::numeric_limits<int>::max)())continue;plan.damage=int(raw);
            if(!SourceFirePeasCore41(key.board,p->mNetId,t->instanceToken,q,*d,plan))continue;
            if(!(p=ResolveNativeAttributePlant41(key)))return true;auto*w=GetNativePlantData(p);
            if(++w->batchShotCount>50){w->batchShotCount=0;SourceTorchSeaSummon41(p);}continue;
        }
        if(t->kind==1389&&d->kind==0&&!d->fireState){const int raw=d->damage;q->Die();if(!(p=ResolveNativeAttributePlant41(key)))return true;auto*w=GetNativePlantData(p);w->sourceAttributeCount41=int((std::min)(int64_t(300),int64_t(w->sourceAttributeCount41)+raw));w->sourceTorchFume41.trigger=true;continue;}
        if(t->kind==1394&&d->sourceShootByZombie41)continue;
        if(t->kind==1389&&d->kind!=15)continue;
        if(t->kind==1178&&d->kind==3){const int raw=d->damage;if(TrySummonNativeSourceCherryTorch41(p,raw)){q=key.board->mProjectiles.DataArrayTryToGet(uid);if(q&&!q->mDead)q->Die();}continue;}
        const bool hypno=t->kind==1394&&d->kind==153&&!d->fireState;
        const bool pea=d->kind==0&&!d->fireState,snow=d->kind==15&&!d->fireState,garlic=t->kind==1391&&d->kind==177&&!d->fireState;if(t->kind==1391?(!pea&&!garlic):t->kind==1394?(!pea&&!snow&&!hypno):(!pea&&!snow))continue;
        FusionTorchConversion plan;plan.source41=plan.replace=true;plan.kind=0;plan.fireState=pea?1:0;plan.sourceDamageAddition=pea?20:0;
        if(t->kind==1391){plan.kind=pea?177:206;plan.fireState=garlic?1:0;plan.sourceDamageAddition=pea?10:d->damage;}
        if(hypno){plan.kind=154;plan.fireState=1;plan.sourceDamageAddition=30;}
        const int64_t nominal=int64_t(NativeProjectileValidationDamage369(*d))+plan.sourceDamageAddition;if(nominal>(std::numeric_limits<int>::max)())continue;plan.damage=int(nominal);
        if(!SourceFirePeasCore41(key.board,p->mNetId,t->instanceToken,q,*d,plan))continue;
        p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*w=GetNativePlantData(p);if(w->kind==1391||w->kind==1389)continue;
        if(w->kind==1394){w->batchShotCount+=hypno?4:1;if(int32_t(w->batchShotCount)>60){w->batchShotCount=0;float x=0,y=0;if(GetNativeSourcePlantNodePoint(p,"",x,y)){NativeSourceZombieSpawnRequest request;request.kind=p->mBoard->IsPoolSquare(p->mPlantCol,p->mRow)?12:130;request.row=p->mRow;request.positioned=request.friendly=true;request.shadowX=x;if(SpawnNativeSourceZombie(p->mBoard,request))if((p=ResolveNativeAttributePlant41(key)))NativeCompanions269BirthEffect(p,p->mRow);}}continue;}
        ++w->batchShotCount;if(w->kind==1178){if(int32_t(w->batchShotCount)>30)(void)TrySummonNativeSourceCherryTorch41(p,300);continue;}
        // Failed real factory attempts retain the source count; success alone resets.
        if(int32_t(w->batchShotCount)>50)SourceTorch41Summon(p);
    }return true;
}

bool HandleNativeTorchwood(Plant* torch)
{
    const auto* plant = GetNativePlantData(torch);
    if (!plant || !FusionFireTorchKind(plant->kind)) return false;
    if (!HostObject(torch) || torch->mDead || !torch->mNetId || !plant->instanceToken) return true;
    const auto area = torch->GetPlantAttackRect(WEAPON_PRIMARY);
    // Capture actual generations before a melt allocates another native actor.
    std::vector<uint32_t> projectiles;
    Projectile* projectile = nullptr;
    while (torch->mBoard->IterateProjectiles(projectile))
        if (!projectile->mDead) projectiles.push_back(torch->mBoard->mProjectiles.DataArrayGetID(projectile));
    for (const auto id : projectiles)
    {
        projectile = torch->mBoard->mProjectiles.DataArrayTryToGet(id);
        if (!HostObject(projectile) || projectile->mDead) continue;
        if(GetRectOverlap(area,projectile->GetProjectileRect())<10)continue;
        bool counted=false;TryConvertNativeTorchProjectile(torch,projectile,plant->kind,counted);
    }
    return true;
}
void NativeWarmAfterDamage(Zombie* target)
{
    // Damage may already have made the still-allocated primary dead/dying.
    if (!AllocatedNormal(target)) return;
    WarmNativePoison(target);
    auto* data = GetNativeZombieColdData(target);
    if (data)
    {
        FusionColdState warmed;
        if (!TryWarmFusionColdState({data->level,data->threshold,target->mChilledCounter,target->mIceTrapCounter},warmed,GetNativeColdPolicy(target).simulation)) return;
        data->level=warmed.level; // Persistent threshold is deliberately unchanged.
        data->chilledTicks=data->frozenTicks=0;
    }
    target->SetColdCounters(0,0);
}
void HealNativeCherryNutFromCircle(Board* board,double x,double y,int row,int amount,double radius)
{
    if(!board||!board->mApp||board->mApp->mBoard!=board||board->mApp->NetIsClient()||
        board->mApp->mGameScene!=SCENE_PLAYING||board->mPaused||!IsNativeFusionBoard(board)||
        !NativeFusionBackgroundValid(static_cast<uint8_t>(board->mBackground))||amount<0||!std::isfinite(x+y+radius)||radius<=0)return;
    Plant* receiver=nullptr;
    while(board->IteratePlants(receiver))
    {
        auto* data=GetNativePlantData(receiver);
        if(!data||data->kind!=1003||receiver->mDead||receiver->mNetGhost||!receiver->mIsOnBoard||
            receiver->mPlantHealth<=0)continue;
        const int overlaps=FusionFireCherryNutHealOverlapCount(x,y,row,
            board->GetCellCenterX(receiver->mPlantCol,receiver->mRow),
            board->GridToPixelY(receiver->mPlantCol,receiver->mRow)+50,receiver->mRow,radius);
        for(int i=0;i<overlaps;++i)
        {
            const int before=receiver->mPlantHealth;int after=before;
            if(!TryApplyFusionDeathHeal(before,receiver->mPlantMaxHealth,amount,after))break;
            receiver->mPlantHealth=after;
            receiver->mEatenFlashCountdown=(std::max)(receiver->mEatenFlashCountdown,25);
            NativePlantHealthChanged(receiver,amount,true,false);
            LawnNet::NetTrace("Fusion native Fire circleHeal id=%u token=%u kind=1003 collider=%d before=%d after=%d amount=%d radius=%.3f tick=%d",
                receiver->mNetId,data->instanceToken,i,before,after,amount,radius,board->mMainCounter);
        }
    }
}
namespace {
void SourcePurpleEmber41(Zombie*z)
{
    const auto*d=GetNativeSourceZombieData(z);if(!d||z->mDead||d->kind==38||d->kind==39||d->kind==60)return;
    (void)SetNativeSourceEmbered41(z,false);
}
}
bool ApplyNativeSourcePurple110Impact41(Projectile*p,Zombie*z)
{
    const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->kind!=110)return false;
    if(!HostObject(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
    const auto shot=*d;auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto uid=b->mProjectiles.DataArrayGetID(p);
    const auto current=[&](){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return static_cast<Projectile*>(nullptr);auto*q=b->mProjectiles.DataArrayTryToGet(uid);return q&&!q->mDead?q:nullptr;};
    const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;const int row=z?z->mRow:p->mRow;
    if(shot.damage>(std::numeric_limits<int>::max)()/2)return true; // Source int32 multiply overflow is outside the admitted ordinary payload range.
    if(z&&(!CanApplyNativeSourceProjectileDamage41(p,z,1,(shot.damage*2)/3,shot.sourceFromType41,false)||!CanApplyNativeSourcePotatoArea41(b,x,y,row,shot.damage/3,shot.sourceFromType41)))return true;
    LawnNet::NetPlaySourceSound284(app,uint16_t(z?59+Sexy::Rand(2):Sexy::Rand(3)),.5f,1);
    app->AddTodParticle(x,y,p->mRenderOrder+1,PARTICLE_FIREBALL_DEATH);LawnNet::NetBroadcastParticle(app,x,y,p->mRenderOrder+1,PARTICLE_FIREBALL_DEATH);
    if(z){(void)ApplyNativeSourceProjectileDamage41(p,z,1,(shot.damage*2)/3,shot.sourceFromType41,false);if(!current())return true;
        (void)ApplyNativeSourcePotatoArea41(b,x,y,row,shot.damage/3,shot.sourceFromType41,SourcePurpleEmber41);}
    if(auto*q=current())q->Die();return true;
}
bool ApplyNativeSourceFireZombieDamage41(Projectile*p,Zombie*z,bool warm,int primarySourceType)
{
    const auto*d=GetNativeProjectileData(p);if(!p||!z||!d||!d->sourceRevision41||!HostObject(p)||p->mDead||
        !CanApplyNativeSourceProjectileDamage41(p,z,primarySourceType,d->damage,d->sourceFromType41,false))return false;
    const auto shot=*d;auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b),epoch=uint64_t(GetNativeContext(b)->epoch);
    NativePoisonRecipient41 warmTarget;if(warm&&!CaptureNativePoisonRecipient41(z,warmTarget))return false;
    const auto uid=b->mProjectiles.DataArrayGetID(p),zuid=b->mZombies.DataArrayGetID(z);const auto*zd=GetNativeSourceZombieData(z);if(!zd)return false;const auto token=zd->instanceToken;
    const auto same=[&](){const auto*c=app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial?GetNativeContext(b):nullptr;return c&&c->epoch==epoch;};
    const auto projectile=[&](){auto*q=same()?b->mProjectiles.DataArrayTryToGet(uid):nullptr;return q&&!q->mDead?q:nullptr;};
    const auto target=[&](){auto*q=same()?b->mZombies.DataArrayTryToGet(zuid):nullptr;const auto*a=GetNativeSourceZombieData(q);return q&&a&&a->instanceToken==token?q:nullptr;};
    (void)ApplyNativeSourceProjectileDamage41(p,z,primarySourceType,shot.damage,shot.sourceFromType41,false);
    if(!(p=projectile())||!(z=target()))return true;
    if(warm){(void)WarmNativeSourceZombieAllocated41(warmTarget);if(!(p=projectile())||!(z=target()))return true;}
    if(!NativeSourceFireSputter41Allowed(z)){if(warm){FusionSource41ImpactSoundPlan sound;FusionSource41ArmorFacts facts;const auto*a=GetNativeSourceZombieData(z);if(a&&QueryNativeSource41ArmorFacts(z,facts)&&TryPlanGarlic177ImpactSound41(a->kind,facts,sound))for(uint8_t i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(app,uint16_t(sound.first[i]+Sexy::Rand(sound.count[i])),.5f,1);}return true;}
    if(warm){LawnNet::NetPlaySourceSound284(app,uint16_t(59+Sexy::Rand(2)),.5f,1);
        const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;app->AddTodParticle(x,y,p->mRenderOrder+1,PARTICLE_FIREBALL_DEATH);LawnNet::NetBroadcastParticle(app,x,y,p->mRenderOrder+1,PARTICLE_FIREBALL_DEATH);}
    std::vector<uint32_t> ids;Zombie*q=nullptr;const int row=p->mRow;
    while(b->IterateZombies(q))if(q!=z&&!q->mDead&&!q->mMindControlled&&q->mRow==row&&NativeSourceFireSputter41Allowed(q)&&NativeSourceProjectileCircle41Touches(p,q,1))ids.push_back(b->mZombies.DataArrayGetID(q));
    if(!ids.empty()){int raw=shot.damage/int(ids.size());if(!raw)raw=1;raw=(std::min)(raw,int(float(shot.damage)*.33f));
        for(auto id:ids){if(!(p=projectile()))return true;q=b->mZombies.DataArrayTryToGet(id);const auto*a=GetNativeSourceZombieData(q);if(!q||q->mDead||!a)continue;const auto qt=a->instanceToken;
            NativePoisonRecipient41 warmOther;if(warm&&!CaptureNativePoisonRecipient41(q,warmOther))continue;
            if(!ApplyNativeSourceProjectileDamage41(p,q,0,raw,shot.sourceFromType41,false))continue;
            if(!same())return true;q=b->mZombies.DataArrayTryToGet(id);a=GetNativeSourceZombieData(q);if(warm&&q&&a&&a->instanceToken==qt)(void)WarmNativeSourceZombieAllocated41(warmOther);}}
    return true;
}

bool SourceFireGarlic206Impact41(Projectile*p,Zombie*z)
{
    const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->kind!=206)return false;
    if(!HostObject(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
    const auto shot=*d;auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b),epoch=uint64_t(GetNativeContext(b)->epoch);
    const auto uid=b->mProjectiles.DataArrayGetID(p),zuid=z?b->mZombies.DataArrayGetID(z):0;const auto*zd=GetNativeSourceZombieData(z);const auto ztoken=zd?zd->instanceToken:0;
    const auto same=[&](){const auto*c=app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial?GetNativeContext(b):nullptr;return c&&c->epoch==epoch;};
    const auto projectile=[&](){auto*q=same()?b->mProjectiles.DataArrayTryToGet(uid):nullptr;return q&&!q->mDead?q:nullptr;};
    const auto target=[&](){auto*q=same()?b->mZombies.DataArrayTryToGet(zuid):nullptr;const auto*a=GetNativeSourceZombieData(q);return q&&a&&a->instanceToken==ztoken?q:nullptr;};
    if(z){FusionPoison41Inputs poison;if(!zd||!QueryNativePoison41Inputs(z,poison)||!CanApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false))return true;}
    const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;const int order=p->mRenderOrder;
    LawnNet::NetPlaySourceSound284(app,uint16_t(z?59+Sexy::Rand(2):Sexy::Rand(3)),.5f,1);
    app->AddTodParticle(x,y,order+1,PARTICLE_FIREBALL_DEATH);LawnNet::NetBroadcastParticle(app,x,y,order+1,PARTICLE_FIREBALL_DEATH);
    if(z){
        // Actual Bullet.FireZombie(target,false): primary+same-row radius1
        // sputter, with NO Warm on either primary or secondary recipients.
        (void)ApplyNativeSourceFireZombieDamage41(p,z,false);
        if(!same())return true;z=target();
        if(z){(void)SetNativePoison41(z,10.f);if(!same())return true;z=target();float sx=0,sy=0;
            if(z&&z->GetShadowCenter(sx,sy))(void)SpawnNativeNormalMiasma41(b,z->mRow,sx,sy);}
    }
    if((p=projectile()))p->Die();return true;
}

bool ApplyNativeFireImpact(Projectile* projectile, Zombie* primary)
{
    if(HitNativeSourceUltimateTorchConverted41(projectile,primary))return true;
    if(SourceFireGarlic206Impact41(projectile,primary))return true;
    const auto* source369=GetNativeProjectileData(projectile);
    const bool money369=source369&&(source369->kind==98||source369->kind==99)&&HasNativeTravelAdvanced369(projectile->mBoard,42);
    if (!IsNativeHotProjectile(projectile)&&!money369) return false;
    if (!HostObject(projectile) || projectile->mDead) return true;
    if (primary && (!LiveNormal(primary) || primary->mBoard != projectile->mBoard || primary->mRow != projectile->mRow)) return true;
    const int damage = GetNativeProjectileData(projectile)->damage;
    float x = projectile->mPosX+20.0f, y = projectile->mPosY+projectile->mPosZ+20.0f;
    projectile->PlayImpactSound(primary);
    if (primary)
    {
        primary->TakeDamage(damage,0U); // Hot way9 is still Normal0, never vanilla rear bypass.
        NativeWarmAfterDamage(primary);
        std::vector<ZombieID> targets;
        // Evaluate armor after the primary hit. Native death alone does not
        // suppress source AllowSputter; its status1 is not excluded.
        if (FusionFireAllowsSputter(0,BlockedShield(primary)))
        {
            Zombie* target = nullptr;
            while (projectile->mBoard->IterateZombies(target))
            {
                if (target == primary || !LiveNormal(target) || target->mRow != projectile->mRow ||
                    !FusionFireAllowsSputter(0,BlockedShield(target))) continue;
                const auto rect = target->GetZombieRect();
                if (FusionFireAreaTouchesRect(x,y,{static_cast<double>(rect.mX),static_cast<double>(rect.mY),
                    static_cast<double>(rect.mWidth),static_cast<double>(rect.mHeight)})) targets.push_back(projectile->mBoard->ZombieGetID(target));
            }
        }
        int splash = 0;
        if (!targets.empty() && TryGetFusionFireSplashDamage(GetNativeProjectileData(projectile)->kind,damage,static_cast<int>(targets.size()),splash))
            for (const auto id : targets)
                if (auto* target = projectile->mBoard->ZombieTryToGet(id))
                {
                    if (!LiveNormal(target)) continue;
                    target->TakeDamage(splash,0U);
                    NativeWarmAfterDamage(target);
                }
        LawnNet::NetTrace("Fusion native hot impact projectile=%u primary=%u damage=%d secondaryCount=%zu secondaryDamage=%d shieldAfter=%d",
            projectile->mNetId,primary->mNetId,damage,targets.size(),splash,primary->mShieldType);
    }
    projectile->mApp->AddTodParticle(x,y,projectile->mRenderOrder+1,PARTICLE_FIREBALL_DEATH);
    LawnNet::NetBroadcastParticle(projectile->mApp,x,y,projectile->mRenderOrder+1,PARTICLE_FIREBALL_DEATH);
    projectile->Die();
    return true;
}
#include "FusionSourceJala41.inc"
void ApplyNativeFireSourceExplosion(Zombie* source,int damage,bool warm)
{
    if(const auto*d=GetNativeSourceZombieData(source);d&&FusionUsesSource41Zombie(d->kind)){
        NativePoisonRecipient41 key;
        if(CaptureNativePoisonRecipient41(source,key))(void)ApplyNativeSourceJalaedExplosion41(key,damage,warm);
        return;
    }
    if(!AllocatedNormal(source)||source->mMindControlled||damage<0)return;
    float x=0,y=0;if(!GetNativeBaseZombieGroundAnchor(source,x,y))return;
    y-=static_cast<float>(.7*(100.0/1.67));
    auto* board=source->mBoard;std::vector<ZombieID> ids;Zombie* target=nullptr;
    while(board->IterateZombies(target))
    {
        // The source tests the originating MC flag, not each secondary's flag.
        if(target==source||!AllocatedNormal(target)||target->mDead||target->IsDeadOrDying()||
            target->IsFlying()||target->mInPool||std::abs(target->mRow-source->mRow)>1)continue;
        const auto r=target->GetZombieRect();
        if(FusionFireCircleTouchesRect(x,y,1,r.mX,r.mY,r.mWidth,r.mHeight))ids.push_back(board->ZombieGetID(target));
    }
    for(auto id:ids)if((target=board->ZombieTryToGet(id))&&AllocatedNormal(target)&&!target->mDead&&!target->IsDeadOrDying())
    {target->TakeDamage(damage,1U);if(warm)NativeWarmAfterDamage(target);}
    source->mApp->AddTodParticle(x,y,RENDER_LAYER_TOP,PARTICLE_FIREBALL_DEATH);
    LawnNet::NetBroadcastParticle(source->mApp,x,y,RENDER_LAYER_TOP,PARTICLE_FIREBALL_DEATH);
    LawnNet::NetTrace("Fusion native Fire sourceExplosion source=%u hits=%zu damage=%d warm=%d",source->mNetId,ids.size(),damage,warm?1:0);
}
}
