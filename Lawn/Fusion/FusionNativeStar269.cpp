#include "FusionNativeSourceProjectileMotion41.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeBasePlants.h"
#include "FusionNativePlacement.h"
#include "FusionNativeSunStar1307_41.h"
#include "FusionPlantTags41.h"
#include "FusionNativeSeaLantern267.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeCold.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeProjectileBuff369.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeEffects269.h"
#include "FusionNativeStar269.h"
#include "FusionNativeUltimateTorch41.h"
#include "FusionNativeUltimateStar909_41.h"
#include "FusionNativeHolyStar311_41.h"
#include "FusionSourceHolyStar311_41Rules.h"
#include "FusionSourceDelayedAction41Rules.h"
#include "FusionSourceUltimateStar909_41Rules.h"
#include "FusionNativeObstacle313.h"
#include "FusionNativeLantern41.h"
#include "FusionNativeSummonPlants269.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeZombies.h"
#include "FusionSourceMine41Geometry.generated.h"
#include "FusionNativeBloverRemainder41.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionNativePoison.h"
#include "FusionNativeFire.h"
#include "FusionNative.h"
#include "FusionNativeAdventure273.h"
#include "FusionNativeVisual.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeWater268.h"
#include "FusionNativeDefender.h"
#include "FusionRecipientShooterRules.h"
#include "FusionFireActionBatchRules.h"
#include "FusionBasePlantRules.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include "../../Resources.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../Sexy.TodLib/TodFoley.h"
#include <algorithm>
#include <bit>
#include <cmath>
#include <limits>
#include <vector>
namespace LawnFusion
{
namespace SourceBloverFamily3Native41 {void ReleaseStar(Projectile*,uint16_t,bool);}
#include "FusionSourceStarHitFilters41.inc"
namespace
{
constexpr float delta=.01f;
bool Host(const GameObject* p)
{return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mNetGhost&&!p->mApp->NetIsClient()&&IsNativeFusionBoard(p->mBoard);}
bool Playing(const GameObject* p)
{return Host(p)&&!p->mBoard->mPaused&&p->mApp->mGameScene==SCENE_PLAYING;}
bool Storage(uint16_t kind){return kind==1084||kind==920;}
bool StarPayload(uint16_t kind){return FusionStar269ProjectileClass(kind);}
bool Sky(const Projectile* p){const auto* d=GetNativeProjectileData(p);return d&&d->kind==37&&d->specialType==8;}
bool Target(Zombie* z)
{return z&&!z->mDead&&!z->IsDeadOrDying()&&!z->mMindControlled&&GetNativeFusionZombieHealth(z)>0&&!NativeWater268ZombieCaptured(z);}
bool SourceStarPlant41(const Plant* p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&FindSourceStar41(d->kind);}
bool SourceStarProjectile41(const Projectile* p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&SourceStar41CoreProjectile(d->kind);}
void Position(Projectile*,FusionStar269Point);
#include "FusionSourceIceStar41.inc"
#include "FusionSourceStarDerived41.inc"
Zombie* SourceStarAcquire41(Plant* p)
{
    Zombie*derived=nullptr;if(StarDerivedTarget41(p,derived))return derived;
    float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return nullptr;const double py=GetNativeFusionPixelsY(p->mBoard);
    constexpr double dx[]={2,2,0,0,-1},dy[]={-1,1,-1,1,0};y-=float(.3*py);
    for(size_t ray=0;ray<5;++ray){Zombie*z=nullptr;while(p->mBoard->IterateZombies(z)){
        const auto*d=GetNativeSourceZombieData(z);if(!d||z->mDead||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||
            !FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,d->beforeDying)||GetNativeFusionZombieHealth(z)<=0||(ray==4&&z->mRow!=p->mRow))continue;
        std::array<MiasmaPoint41,8> points;uint8_t count=0;bool active=false;if(!QueryNativeMiasmaRootCollider41(z,points,count,active)||!active)continue;
        if(SourceStar41RayTouches(x,y,dx[ray]*kFusionBasePixelsX,dy[ray]*py,{points.data(),count}))return z;
    }}return nullptr;
}
bool SourceStarEmit41(Plant* plant,size_t index,bool scaredy=false)
{
    if(GetNativePlantData(plant)->kind==1457)return SourceIceStarEmit41(plant,index);
    const auto*d=GetNativePlantData(plant);const SourceStar41Profile solar{1307,39};const auto*profile=d->kind==1307?&solar:FindSourceStar41(d->kind);const auto*stats=FusionFindPlant(d->kind);auto*b=plant->mBoard;
    const uint16_t payload=d->kind==1081?(StarLight41(plant)>0?40:39):profile?profile->projectile:0xffff;
    if(!profile||!stats||!NativeSourceDamage41WorldSupported(b)||index>=5||!EnsureNativeProjectileVisuals(b,payload)||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return false;
    for(uint16_t sound:{3,4})if(!LawnNet::NetSourceSound284Ready(plant->mApp,sound))return false;
    char path[]="Shoot1";path[5]=char('1'+index);std::array<float,6> pose;if(!GetNativeSourcePlantNodeTransform(plant,path,pose))return false;
    const float angle=std::atan2(-pose[1],pose[0])+(!scaredy&&index==2?float(3.14159265358979323846):0.f),x=pose[4],y=pose[5];const uint8_t way=scaredy?5:index==2?6:5;
    auto*q=b->AddProjectile(int(x-20),int(y-20),plant->mRenderOrder-1,plant->mRow,PROJECTILE_PEA);if(!q)return false;
    int raw=0;if(!GetNativeSourceAttackDamage41(plant,raw)){q->Die();return false;}
    // SuperStar.SetBullet628780 reads the actual current attack/magnetCount.
    // Its upper bound is unchecked(raw*2), not the legacy fixed120 cap.
    if(d->kind==1104){const double scaled=(double(GetNativeStar269MagnetCount(plant))*.05+1.)*double(raw);
        const int amplified=scaled>=2147483648.||scaled< -2147483648.?INT32_MIN:int(scaled);
        const int twice=std::bit_cast<int32_t>(uint32_t(raw)*2u);raw=(std::min)(twice,amplified);}
    NativeProjectileData data;data.kind=payload;data.damage=raw;data.specialType=scaredy?2:index==2?9:2;
    q->mProjectileType=PROJECTILE_STAR;q->mMotionType=MOTION_STAR;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mShadowY=y;
    q->mVelX=float(6*std::cos(angle)*kFusionBasePixelsX*.01);q->mVelY=float(-6*std::sin(angle)*GetNativeFusionPixelsY(b)*.01);q->mVelZ=q->mAccZ=0;q->mRotation=angle;q->mRotationSpeed=0;
    q->mX=int(q->mPosX);q->mY=int(q->mPosY);q->mDamageRangeFlags=plant->GetDamageRangeFlags(WEAPON_PRIMARY);
    if(!PrepareNativeProjectileSource41(data,d->kind,way,q->mProjectileAge)){q->Die();return false;}
    if((d->kind==1081||d->kind==1104)&&StarLight41(plant)>2)data.sourceBulletStatus41=4;
    if(!AttachNativeTravelProjectile369(plant,q,data)){q->Die();return false;}
    LawnNet::NetTrace("Fusion sourceStar41 emit plant=%u token=%u kind=%u projectile=%u payload=%u from=%u way=%u damage=%d node=%s angle=%.9g",plant->mNetId,d->instanceToken,d->kind,q->mNetId,data.kind,d->kind,way,data.damage,path,angle);return true;
}
struct SourceStarCall41 {
    LawnApp* app;Board* board;uint64_t serial;uint32_t epoch,uid,zuid,ztoken;uint16_t id,zid,kind;int raw,report,row,order;uint8_t way;float x,y;bool backward;
    SourceStarCall41(Projectile*p,Zombie*z):app(p->mApp),board(p->mBoard),serial(GetNativeContextLifetimeSerial41(board)),epoch(GetNativeContext(board)->epoch),
        uid(board->mProjectiles.DataArrayGetID(p)),zuid(z?board->mZombies.DataArrayGetID(z):0),ztoken(z&&GetNativeSourceZombieData(z)?GetNativeSourceZombieData(z)->instanceToken:0),
        id(p->mNetId),zid(z?z->mNetId:0),kind(GetNativeProjectileData(p)->kind),raw(GetNativeProjectileData(p)->damage),report(GetNativeProjectileData(p)->sourceFromType41),
        row(z?z->mRow:p->mRow),order(Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,1)),way(GetNativeProjectileData(p)->sourceMovingWay41),x(p->mPosX+20),y(p->mPosY+p->mPosZ+20),
        backward(GetNativeStar269ProjectileState(p)&&GetNativeStar269ProjectileState(p)->backwardShot41){}
    bool Same()const {const auto*c=app&&app->mBoard==board&&GetNativeContextLifetimeSerial41(board)==serial?GetNativeContext(board):nullptr;return serial&&c&&c->epoch==epoch;}
    Projectile* P()const {if(!Same())return nullptr;auto*p=board->mProjectiles.DataArrayTryToGet(uid);const auto*d=GetNativeProjectileData(p);return p&&!p->mDead&&p->mNetId==id&&d&&d->kind==kind&&d->sourceRevision41?p:nullptr;}
    Zombie* Z(bool retired=false)const {if(!Same()||!zuid)return nullptr;auto*z=board->mZombies.DataArrayTryToGet(zuid);const auto*d=GetNativeSourceZombieData(z);return z&&(retired||!z->mDead)&&z->mNetId==zid&&d&&d->instanceToken==ztoken?z:nullptr;}
    uint16_t Effect()const{return kind==243?24:kind==41?17:kind==42?0:kind==246?57:kind==46?18:(kind==43||kind==199)?41:kind==44?45:kind==45?46:44;}
    uint16_t Resource()const{return Effect()==41?9041:Effect()==45?9045:Effect();}
    bool SoundPlan(FusionSource41ImpactSoundPlan& plan)const {if(!zuid){plan.groups=1;plan.first[0]=0;plan.count[0]=3;return true;}auto*z=Z(true);const auto*d=GetNativeSourceZombieData(z);FusionSource41ArmorFacts f;return d&&QueryNativeSource41ArmorFacts(z,f)&&TryPlanGarlic177ImpactSound41(d->kind,f,plan);}
    bool Ready()const {if(!P()||!NativeSourceDamage41WorldSupported(board))return false;if(Effect()&&!(Effect()==18||Effect()==46?EnsureNativeOrdinary7Effect41(board,Effect()):EnsureNativeSourceEffect269(board,Resource())))return false;for(uint16_t s:{0,1,2,12,13,14,15,43})if(!LawnNet::NetSourceSound284Ready(app,s))return false;return true;}
    void Finish(){if(!P())return;if(Effect()==18||Effect()==46)SpawnNativeOrdinary7Effect41(board,Effect(),x,y,order,true);else if(Effect())SpawnNativeSourceEffect269(board,Resource(),x,y,order,true);if(!Same())return;
        if(kind==43||kind==199)LawnNet::NetPlaySourceSound284(app,43,.2f,1.f);else{FusionSource41ImpactSoundPlan plan;if(SoundPlan(plan))for(uint8_t i=0;i<plan.groups;++i)LawnNet::NetPlaySourceSound284(app,uint16_t(plan.first[i]+Sexy::Rand(plan.count[i])),.5f,1.f);}if(auto*p=P())p->Die();}
};
bool SourceStarImpact41(Projectile*p,Zombie*z)
{
    if(!SourceStarProjectile41(p))return false;if(!Playing(p)||p->mDead)return true;SourceStarCall41 call(p,z);if(call.kind!=104&&call.kind!=146&&call.kind!=191&&!call.Ready())return true;
    if(z&&!StarCanHit41(p,z))return true;
    if(call.kind==104||call.kind==146||call.kind==191){if(z){p->mRow=z->mRow;(void)ApplyNativeSourceFireZombieDamage41(p,z,true,SourceStar41HitType(call.kind,call.way,call.backward));}
        else{LawnNet::NetPlaySourceSound284(call.app,uint16_t(59+Sexy::Rand(2)),.5f,1);/* Actual Particle33 Fire presentation is explicitly deferred. */}
        if(auto*q=call.P())q->Die();return true;}
    if(call.kind==243){
        if(z){
            if(!CanApplyNativeSourceProjectileDamage41(p,z,2,call.raw,call.report,false))return true;
            (void)AddNativeColdLevel(z,10,0);p=call.P();z=call.Z();if(!p||!z)return true;
            // Actual430C20 tests Freeze2 AFTER AddfreezeLevel, then passes Ice2.
            const int raw=z->mIceTrapCounter>0?int32_t(uint32_t(call.raw)*4u):call.raw;
            if(!ApplyNativeSourceProjectileDamage41(p,z,2,raw,call.report,false))return true;
        }
        call.Finish();return true;
    }
    if(call.kind==43||call.kind==199){std::vector<uint32_t> targets;Zombie*q=nullptr;
        while(call.board->IterateZombies(q)){const auto*d=GetNativeSourceZombieData(q);if(!d||q->mDead||q->mMindControlled||q->mRow!=call.row||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||!GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(q)))continue;
            std::array<MiasmaPoint41,8> points;uint8_t count=0;bool active=false,touch=false;if(!QueryNativeMiasmaRootCollider41(q,points,count,active)||!active)continue;
            for(uint8_t i=0;i<count;++i){points[i].x=float((points[i].x-call.x)/kFusionBasePixelsX);points[i].y=float((points[i].y-call.y)/GetNativeFusionPixelsY(call.board));}
            if(TryMiasmaCirclePolygon41(0,0,1.5,{points.data(),count},touch)&&touch){if(!CanApplyNativeSourceProjectileDamage41(p,q,10,call.raw,call.report,false))return true;targets.push_back(call.board->mZombies.DataArrayGetID(q));}}
        for(auto uid:targets){p=call.P();if(!p)return true;q=call.board->mZombies.DataArrayTryToGet(uid);if(q&&!q->mDead)(void)ApplyNativeSourceProjectileDamage41(p,q,10,call.raw,call.report,false);}
    }else if(z){FusionSource41ArmorFacts facts;int damage=0;
        if(call.kind==246){const int64_t enhanced=int64_t(call.raw)+int64_t(GetNativePoisonLevel(z))*5;if(enhanced>(std::numeric_limits<int>::max)())return true;call.raw=int(enhanced);}
        if(!QueryNativeSource41ArmorFacts(z,facts)||!TrySourceStar41Damage(call.kind,call.raw,facts.firstType,facts.secondType,z->mShieldHealth,damage)||
            !CanApplyNativeSourceProjectileDamage41(p,z,SourceStar41HitType(call.kind,call.way,call.backward),damage,call.report,false))return true;
        (void)ApplyNativeSourceProjectileDamage41(p,z,SourceStar41HitType(call.kind,call.way,call.backward),damage,call.report,false);
        if(call.kind==246)if(auto*target=call.Z(true))(void)AddNativePoisonLevel41(target);
    }
    call.Finish();return true;
}
bool SourceStarCollision41(Projectile*p)
{
    if(!SourceStarProjectile41(p))return false;if(!Playing(p)||p->mDead||!NativeStar269ProjectileColliderEnabled(p))return true;
    auto*b=p->mBoard;const auto data=*GetNativeProjectileData(p);Zombie*z=nullptr;
    while(b->IterateZombies(z)){const auto*d=GetNativeSourceZombieData(z);if(!d||!StarCanHit41(p,z))continue;
        std::array<MiasmaPoint41,8> points;uint8_t count=0;bool active=false,touch=false;if(!QueryNativeMiasmaRootCollider41(z,points,count,active)||!active)continue;
        if(SourceStar41Touches(p->mPosX+20,p->mPosY+p->mPosZ+20,p->mRotation,kFusionBasePixelsX,GetNativeFusionPixelsY(b),{points.data(),count},touch)&&touch){SourceStarImpact41(p,z);return true;}}
    return true;
}

FusionStar269Point Source(Board* b,float x,float y,float z=0)
{return {float((x-b->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8),float(2.3-(y-b->GridToPixelY(0,0)-50)/GetNativeFusionPixelsY(b)),float(z/GetNativeFusionPixelsY(b))};}
void Position(Projectile* p,FusionStar269Point source)
{
    auto* b=p->mBoard;const float x=float(b->GetCellCenterX(0,0)+(source.x+4.8)*kFusionBasePixelsX);
    const float y=float(b->GridToPixelY(0,0)+50+(2.3-source.y)*GetNativeFusionPixelsY(b));
    const float dy=y-(p->mPosY+p->mPosZ+20);
    p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=0;p->mShadowY+=dy;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
}
Projectile* Resolve(Board* b,NativeStar269Reference reference)
{
    if(!reference.id||!reference.token)return nullptr;Projectile* p=nullptr;
    while(b->IterateProjectiles(p))if(!p->mDead&&p->mNetId==reference.id)
    {const auto* s=GetNativeStar269ProjectileState(p);return s&&s->instanceToken==reference.token?p:nullptr;}
    return nullptr;
}
Plant* Owner(Projectile* p,const NativeStar269ProjectileState& state)
{
    Plant* owner=nullptr;while(p->mBoard->IteratePlants(owner))
    {const auto* d=GetNativePlantData(owner);if(!owner->mDead&&owner->mIsOnBoard&&d&&owner->mNetId==state.ownerId&&d->instanceToken==state.ownerToken)return owner;}
    return nullptr;
}
void Unlink(Projectile* p,NativeStar269ProjectileState& state)
{
    if(auto* owner=Owner(p,state))if(auto* s=EditNativeStar269PlantState(owner))
        if(state.ownerSlot<s->slots.size()&&s->slots[state.ownerSlot].id==p->mNetId&&s->slots[state.ownerSlot].token==state.instanceToken)s->slots[state.ownerSlot]={};
    state.ownerId=0;state.ownerToken=0;state.ownerSlot=0;
}
void Release(Projectile* p,uint16_t kind,bool death)
{
    auto* s=EditNativeStar269ProjectileState(p);auto* d=GetNativeProjectileData(p);if(!s||!d)return;
    if(d->sourceRevision41&&FusionUsesSource41Plant(kind)){SourceBloverFamily3Native41::ReleaseStar(p,kind,!death);return;}
    FusionStar269Dispatch plan;if(!TryMakeFusionStar269Dispatch(kind,death,d->damage,s->trackSpeed,plan))return;
    if(d->sourceRevision41&&!ChangeNativeProjectileSourceMovingWay41(p,3))return;
    if(kind==1084&&d->sourceRevision41)AddNativeSourceStarMissionCount41(p->mBoard,41);
    Unlink(p,*s);d->damage=plan.damage;d->specialType=plan.way;p->mMotionType=MOTION_HOMING;s->trackSpeed=plan.trackSpeed;s->colliderEnabled=true;
    LawnNet::NetTrace("Fusion Star269 release projectile=%u token=%u ownerKind=%u death=%d damage=%d speed=%.9g",p->mNetId,s->instanceToken,kind,death?1:0,d->damage,s->trackSpeed);
}
bool Pumpkin(Plant* p)
{
    Plant* other=nullptr;while(p->mBoard->IteratePlants(other))
    {const auto* d=GetNativePlantData(other);if(!other->mDead&&other->mIsOnBoard&&other->mPlantCol==p->mPlantCol&&other->mRow==p->mRow&&d&&d->kind==1089)return true;}
    return false;
}
void Blow(Plant* p)
{
    Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))
        if(!z->mDead&&FusionStar269StartupBlowTarget(GetNativeFusionZombieStatus(z)))z->mBlowingAway=true;
    p->mBoard->mFogBlownCountDown=4000;p->mApp->PlaySample(Sexy::SOUND_BLOVER);
}
}
#include "FusionSourceBloverFamily3_41.inc"
namespace {
Zombie* Acquire(Plant* p)
{
    if(SourceStarPlant41(p))return SourceStarAcquire41(p);
    const auto* d=GetNativePlantData(p);float x=0,y=0;if(!p->GetShadowCenter(x,y))return nullptr;
    const float vision=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
    if(d->kind==1082)
    {
        Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))
        {float zx=0,zy=0;if(Target(z)&&z->GetShadowCenter(zx,zy)&&FusionStar269CactusCanAcquire(GetNativeFusionZombieStatus(z),z->mMindControlled,z->mRow==p->mRow,x,zx,vision))return z;}
        return nullptr;
    }
    for(std::size_t ray=0;ray<5;++ray)
    {
        Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))if(Target(z)&&FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,z->IsDeadOrDying()))
        {const auto r=z->GetZombieRect();double distance=0;if(TryGetFusionStarAcquisitionDistance(ray,z->mRow==p->mRow,x,y-.3*GetNativeFusionPixelsY(p->mBoard),{double(r.mX),double(r.mY),double(r.mWidth),double(r.mHeight)},distance))return z;}
    }
    return nullptr;
}
bool Emit(Plant* plant,std::size_t index)
{
    if(SourceStarPlant41(plant))return SourceStarEmit41(plant,index);
    if(GetNativePlantData(plant)->kind==1082&&FusionUsesSource41Plant(1082)){int raw=0;float x=0,y=0;return GetNativeSourceAttackDamage41(plant,raw)&&GetNativeSourcePlantNodePoint(plant,"Shoot",x,y)&&CreateNativeSourceTrack41(plant,37,plant->mRow,raw,x,y,0,4);}
    auto* b=plant->mBoard;const auto* d=GetNativePlantData(plant);const auto* definition=FusionFindPlant(d->kind);
    int initial=0;if(const auto* timing=GetNativeStar269Timing(plant))if(TryGetFusionShooterShotCounter(*timing,d->animationSpeed,initial))GetNativePlantData(plant)->shootSeconds=(initial-plant->mShootingCounter)*.01f;
    FusionStar269Shot spec;if(!definition||!TryMakeFusionStar269Shot(d->kind,GetNativeFireLightLevel(plant),GetNativeStar269MagnetCount(plant),definition->damage,spec))return false;
    char node[8]="Shoot";if(d->kind!=1082){node[5]=char('1'+index);node[6]=0;}
    float x=0,y=0;if(!GetNativeSourcePlantNodePoint(plant,node,x,y)||!EnsureNativeProjectileVisuals(b,spec.projectile)||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return false;
    FusionRecipientEmissionSpec ray;if(!TryGetFusionRecipientEmission(d->kind==1082?21:23,index,ray))return false;
    auto* p=b->AddProjectile(int(x-20),int(y-20),plant->mRenderOrder-1,plant->mRow,d->kind==1082?PROJECTILE_SPIKE:PROJECTILE_PEA);if(!p)return false;
    p->mProjectileType=d->kind==1082?PROJECTILE_SPIKE:PROJECTILE_STAR;p->mMotionType=d->kind==1082?MOTION_STRAIGHT:MOTION_STAR;
    p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=0;p->mShadowY=y;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
    p->mVelX=float(ray.velocityX);p->mVelY=float(ray.velocityY/kFusionBasePixelsY*GetNativeFusionPixelsY(b));p->mVelZ=p->mAccZ=0;
    p->mRotation=std::atan2(float(-p->mVelY/GetNativeFusionPixelsY(b)),float(p->mVelX/kFusionBasePixelsX));p->mRotationSpeed=0;
    p->mDamageRangeFlags=plant->GetDamageRangeFlags(WEAPON_PRIMARY);
    NativeProjectileData data;data.kind=spec.projectile;data.damage=spec.damage;data.specialType=d->kind==1082?8:uint8_t(ray.sourceMovingWay);data.effectVariant=spec.special;
    if(!AttachNativeTravelProjectile369(plant,p,data)){p->Die();return false;}
    if(StarPayload(data.kind)&&!NativeStar269ProjectileCreated(p)){p->Die();return false;}
    LawnNet::NetTrace("Fusion Star269 shot plant=%u kind=%u projectile=%u payload=%u way=%u damage=%d light=%d",plant->mNetId,d->kind,p->mNetId,data.kind,data.specialType,data.damage,GetNativeFireLightLevel(plant));return true;
}
bool HomingEligible(Projectile* p,Zombie* z)
{
    if(const auto*d=GetNativeProjectileData(p);d&&d->sourceRevision41&&GetNativeStar269ProjectileState(p))return CanNativeSourceStarHitZombie41(p,z,true);
    if(!Target(z))return false;const auto* d=GetNativeProjectileData(p);const auto* s=GetNativeStar269ProjectileState(p);
    const int status=GetNativeFusionZombieStatus(z);
    if(d->kind==42){if(status!=10)return false;}
    else if(!(d->kind==49&&status==10)&&!FusionPlantSearchUniqueZombieAllowed(status,z->mMindControlled,z->IsDeadOrDying()))return false;
    const bool allRows=s->accelerated||d->effectVariant==4||((d->kind==40||d->kind==48)&&(d->effectVariant==1||(d->sourceRevision41&&d->sourceBulletStatus41==4)));
    if((d->kind==40||d->kind==48)&&!allRows&&z->mRow!=p->mRow)return false;
    float zx=0,zy=0;return z->GetShadowCenter(zx,zy)&&zx<float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,z->mRow)+1.85*kFusionBasePixelsX);
}
void Retarget(Projectile* p,NativeStar269ProjectileState& state)
{
    Zombie* nearest=nullptr;Zombie* z=nullptr;double best=0;const bool preferAir=GetNativeProjectileData(p)->kind==49;
    while(p->mBoard->IterateZombies(z))if(HomingEligible(p,z))
    {if(preferAir&&nearest&&nearest->IsFlying()&&!z->IsFlying())continue;const auto r=z->GetZombieRect();float cx=float(r.mX+r.mWidth*.5),cy=float(r.mY+r.mHeight*.5);if(GetNativeProjectileData(p)->sourceRevision41&&!StarTargetCenter41(z,cx,cy))continue;const auto a=Source(p->mBoard,p->mPosX+20,p->mPosY+p->mPosZ+20),t=Source(p->mBoard,cx,cy);const double dx=t.x-a.x,dy=t.y-a.y,dist=dx*dx+dy*dy;if(!nearest||(preferAir&&z->IsFlying()&&!nearest->IsFlying())||dist<best){nearest=z;best=dist;}}
    p->mTargetZombieID=nearest?p->mBoard->ZombieGetID(nearest):ZOMBIEID_NULL;
    state.targetZombieId=nearest?nearest->mNetId:0;state.targetZombieToken=nearest?p->mBoard->mZombies.DataArrayGetID(nearest):0;
}
void Track(Projectile* p,NativeStar269ProjectileState& s)
{
    if(TrackNativeSourceHolyStar249_41(p)||TrackNativeSourceUltimateStar41(p))return;
    const auto* d=GetNativeProjectileData(p);auto* z=p->mBoard->ZombieTryToGet(p->mTargetZombieID);
    if(d->sourceRevision41&&d->kind==48){
        // Bullet_superStar432E00 calls base TrackUpdate; it never disables its
        // collider when no target exists. A newly acquired target is used now.
        if(!z||!HomingEligible(p,z)){Retarget(p,s);z=p->mBoard->ZombieTryToGet(p->mTargetZombieID);}
        if(!z){p->mVelX=float(-s.trackSpeed/6*kFusionBasePixelsX*.01);p->mVelY=0;return;}
    }
    if(!z||z->mDead)
    {
        Retarget(p,s);
        if(d->kind==40||d->kind==42||d->kind==48||d->kind==49){p->mVelX=float(-s.trackSpeed/(d->kind==49?4:6)*kFusionBasePixelsX*.01);p->mVelY=0;s.colliderEnabled=false;}
        else {p->mVelX=float(std::cos(p->mRotation)*s.trackSpeed*kFusionBasePixelsX*.01);p->mVelY=float(-std::sin(p->mRotation)*s.trackSpeed*GetNativeFusionPixelsY(p->mBoard)*.01);}
        return;
    }
    // Source invalid-target path acquires now but retains velocity/collider until next update.
    const int status=GetNativeFusionZombieStatus(z);const bool lantern=d->kind==40||d->kind==42||d->kind==48||d->kind==49;
    const bool badStatus=lantern?status==1:status==1||status==7||status==12||status==16||(status>=21&&status<=24);
    if(!Target(z)||badStatus){Retarget(p,s);return;}
    const auto r=z->GetZombieRect();float cx=float(r.mX+r.mWidth*.5),cy=float(r.mY+r.mHeight*.5);if(d->sourceRevision41&&!StarTargetCenter41(z,cx,cy))return;const double dx=(cx-p->mPosX-20)/kFusionBasePixelsX,dy=-(cy-p->mPosY-p->mPosZ-20)/GetNativeFusionPixelsY(p->mBoard),length=std::hypot(dx,dy);
    s.colliderEnabled=true;if(length>1e-5){p->mVelX=float(dx/length*s.trackSpeed*kFusionBasePixelsX*.01);p->mVelY=float(-dy/length*s.trackSpeed*GetNativeFusionPixelsY(p->mBoard)*.01);}else p->mVelX=p->mVelY=0;
    p->mRotation=float(std::atan2(dy,dx));s.targetZombieId=z->mNetId;s.targetZombieToken=p->mBoard->mZombies.DataArrayGetID(z);
}
}

#include "FusionSourceUltimateStar41.inc"
#include "FusionSourceUltimateStar909_41.inc"
#include "FusionSourceHolyStar311_41.inc"
bool ConvertNativeSourceTorchStar41(Plant*t,Projectile*p)
{
    const auto*td=GetNativePlantData(t);const auto*d=GetNativeProjectileData(p);const auto*s=GetNativeStar269ProjectileState(p);
    if(!td||td->kind!=1197||!FusionUsesSource41Plant(1197)||!Playing(t)||t->mDead||!p||p->mDead||p->mBoard!=t->mBoard||!d||!s||!s->colliderEnabled||
        !d->sourceRevision41||!SourceStar41CoreProjectile(d->kind)||d->kind==43||d->kind==199||d->kind==104||d->kind==146||d->isZombieBullet||
        (d->lastTorchId==t->mNetId&&d->lastTorchToken==td->instanceToken)||!NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType,s)||
        d->damage>(std::numeric_limits<int>::max)()-20)return false;
    auto*b=t->mBoard;if(b->mProjectiles.mSize>=b->mProjectiles.mMaxSize||!EnsureNativeProjectileVisuals(b,104))return false;
    NativeProjectileData data;if(!CaptureNativeProjectileSource41(p,data))return false;
    const bool backward=s->backwardShot41;data.kind=104;data.damage+=20;data.fireState=1;data.lastTorchId=t->mNetId;data.lastTorchToken=td->instanceToken;
    data.sunOnHit=0;data.effectVariant=0;data.melonEnhanced=data.hitLatched=data.umbrellaed=data.goldAttracted=false;
    data.sourceUnmodifiedDamage369=0;
    if(data.sourceMovingWay41==11){data.sourceMovingWay41=3;data.specialType=6;}
    const auto motion=data.specialType==6?MOTION_HOMING:MOTION_STAR;
    if(!NativeStar269MetadataValid(data,PROJECTILE_STAR,motion))return false;
    auto*q=b->AddProjectile(int(p->mPosX),int(p->mPosY),p->mRenderOrder,p->mRow,PROJECTILE_PEA);if(!q)return false;
    q->mProjectileType=PROJECTILE_STAR;q->mMotionType=motion;q->mPosX=p->mPosX;q->mPosY=p->mPosY;q->mPosZ=p->mPosZ;q->mShadowY=p->mShadowY;
    q->mX=p->mX;q->mY=p->mY;q->mVelX=p->mVelX;q->mVelY=p->mVelY;q->mVelZ=p->mVelZ;q->mAccZ=p->mAccZ;
    q->mProjectileAge=p->mProjectileAge;q->mOnHighGround=p->mOnHighGround;q->mDamageRangeFlags=p->mDamageRangeFlags;
    const float angle=p->mRotation,angular=p->mRotationSpeed;
    if(!AttachNativeProjectile(b,q,data)||!InitializeNativeSource41ProjectileAnimation(q,104)){q->Die();return false;}
    if(auto*state=EditNativeStar269ProjectileState(q))state->backwardShot41=backward;
    q->mRotation=angle;q->mRotationSpeed=angular;
    LawnNet::NetPlaySourceSound284(t->mApp,61,.5f,1);p->Die();return true;
}

#include "FusionSourceSunStar1307_41.inc"
bool NativeSourceStar41WorldSupported(const Board* b)
{const auto*c=GetNativeContext(b);return NativeSourceDamage41WorldSupported(b)&&c&&c->sourceCampaign41Enabled&&FusionCampaign41OrdinaryActorMode(c->sourceCampaign41Key.mode)&&c->adventure.enabled&&!c->adventureTeardown;}
Zombie* FindNativeSourceStarTarget41(Plant*p){return p&&Playing(p)&&NativeSourceStar41WorldSupported(p->mBoard)?SourceStarAcquire41(p):nullptr;}
bool EmitNativeSourceScaredyStar41(Plant*p){const auto*d=GetNativePlantData(p);if(!d||d->kind!=1201||!SourceStarPlant41(p)||!Playing(p))return false;bool emitted=false;for(size_t i=0;i<5;++i)emitted=SourceStarEmit41(p,i,true)||emitted;LawnNet::NetPlaySourceSound284(p->mApp,57,.5f,1);return emitted;}
namespace {
bool CreateSourceStar39Body41(Board*b,int row,int order,float x,float y,int raw,int report,uint8_t way,float degrees,const NativePlant41Key*owner=nullptr)
{
 if(b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return false;
 auto*q=b->AddProjectile(int(x-20),int(y-20),order,row,PROJECTILE_STAR);if(!q)return false;
 const float angle=degrees*.017453292f;
 q->mMotionType=MOTION_STAR;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mShadowY=y;
 q->mVelX=float(6*std::cos(angle)*kFusionBasePixelsX*.01);q->mVelY=float(-6*std::sin(angle)*GetNativeFusionPixelsY(b)*.01);
 q->mVelZ=q->mAccZ=0;q->mRotation=angle;q->mRotationSpeed=0;q->mDamageRangeFlags=1;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 NativeProjectileData shot;shot.kind=39;shot.damage=raw;shot.specialType=way==6?9:2;
 if(!PrepareNativeProjectileSource41(shot,report,way,q->mProjectileAge)){q->Die();return false;}
 if(owner){if(!MarkNativeSourceCapturedAttackAllocated41(shot,*owner)){q->Die();return false;}}
 else shot.sourceCapturedAttack41=report!=-1; // Existing actual Fume/Hypno captured-report path.
 if(!AttachNativeProjectile(b,q,shot)){q->Die();return false;}return true;
}
bool EmitSourceStarFan41(Board*b,int row,int order,float x,float y,int raw,int report,const float(&degrees)[5],unsigned backwardIndex)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceStar41WorldSupported(b)||raw<0||!EnsureNativeProjectileVisuals(b,39))return false;
 auto*app=b->mApp;const auto lifetime=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;bool result=false;
 for(unsigned i=0;i<5;++i){
  if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=lifetime||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return result;
  if(b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return result;
  result=CreateSourceStar39Body41(b,row,order,x,y,raw,report,i==backwardIndex?6:5,degrees[i])||result;
 }return result;
}
}
bool EmitNativeSourceNutStars41(Board*b,int row,int order,float x,float y,int raw)
{
 constexpr float degrees[]={30,-30,180,90,-90};
 return EmitSourceStarFan41(b,row,order,x,y,raw,-1,degrees,2);
}
bool EmitNativeSourceTowerNutStar39_41(const NativePlant41Key&key,int raw,float x,float y,uint8_t way,float degrees)
{
 NativePlant41Facts facts;if(key.kind!=353||!TryReadNativePlant41(key,facts)||key.app->NetIsClient()||
  !NativeSourceStar41WorldSupported(key.board)||raw<0||(way!=5&&way!=6)||!std::isfinite(degrees)||
  !EnsureNativeProjectileVisuals(key.board,39)||key.board->mProjectiles.mSize>=key.board->mProjectiles.mMaxSize)return false;
 const auto*owner=key.board->mPlants.DataArrayTryToGet(key.fullUid);
 return CreateSourceStar39Body41(key.board,facts.row,owner->mRenderOrder,x,y,raw,-1,way,degrees,&key);
}

bool EmitNativeSourceFumeStars41(Board*b,int row,int order,float x,float y,int raw,int report)
{
 if(report!=1356||!FusionUsesSource41Plant(1356))return false;
 constexpr float degrees[]={30,-30,90,-90,180};
 return EmitSourceStarFan41(b,row,order,x,y,raw,report,degrees,4);
}
bool EmitNativeSourceHypnoStars41(Board*b,int row,int order,float x,float y,int raw,uint8_t volley)
{
 if(volley>=60||!FusionUsesSource41Plant(1365)||!b||b->mProjectiles.mMaxSize-b->mProjectiles.mSize<5)return false;
 const float degrees[]={20.f*float(volley),20.f*float(volley+3),20.f*float(volley+6),20.f*float(volley+9),20.f*float(volley+12)};
 return EmitSourceStarFan41(b,row,order,x,y,raw,1365,degrees,5); // All five actual MoveWay5.
}
// StarSniper.AttackZombie6228F0: Internal_FromEulerRad receives
// angle*pi/180 once, followed by local Translate(3,0,0).
bool EmitNativeSourceSniperStars41(Plant* p,int row,int order,float x,float y,int raw,uint32_t targetUid)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1429||!FusionUsesSource41Plant(1429)||!Playing(p)||raw<0||!EnsureNativeProjectileVisuals(p->mBoard,39))return false;
 auto*b=p->mBoard;const auto serial=GetNativeContextLifetimeSerial41(b);auto*app=p->mApp;bool emitted=false;
 constexpr float sourceRadiansPerDegree=.01745329238474369f;
 for(int degrees=-36;degrees<324;degrees+=72){
  if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return emitted;
  const float angle=float(degrees)*sourceRadiansPerDegree;
  const float sx=x+3.f*std::cos(angle)*float(kFusionBasePixelsX),sy=y-3.f*std::sin(angle)*float(GetNativeFusionPixelsY(b));
  auto*q=b->AddProjectile(int(sx-20),int(sy-20),order,row,PROJECTILE_STAR);if(!q)continue;
  q->mProjectileType=PROJECTILE_STAR;q->mMotionType=MOTION_HOMING;q->mPosX=sx-20;q->mPosY=sy-20;q->mPosZ=0;q->mShadowY=sy;
  q->mVelX=float(5.f*std::cos(angle)*kFusionBasePixelsX*.01);q->mVelY=float(-5.f*std::sin(angle)*GetNativeFusionPixelsY(b)*.01);q->mVelZ=q->mAccZ=0;q->mRotation=angle;q->mRotationSpeed=0;
  q->mX=int(q->mPosX);q->mY=int(q->mPosY);q->mDamageRangeFlags=1;
  NativeProjectileData shot;shot.kind=39;shot.damage=raw;shot.specialType=6;
  if(!PrepareNativeProjectileSource41(shot,1429,3,q->mProjectileAge)||!AttachNativeProjectile(b,q,shot)||!NativeStar269ProjectileCreated(q)){q->Die();continue;}
  auto*z=b->mZombies.DataArrayTryToGet(targetUid);q->mTargetZombieID=z?ZombieID(targetUid):ZOMBIEID_NULL;
  if(auto*state=EditNativeStar269ProjectileState(q)){state->targetZombieId=z?z->mNetId:0;state->targetZombieToken=z?targetUid:0;}
  emitted=true;
 }return emitted;
}
bool EmitNativeSourceJalaStar146_41(const NativePlant41Key&key,int raw,float x,float y,float angle,int row)
{
 auto*c=key.app&&key.app->mBoard==key.board?GetNativeContext(key.board):nullptr;
 if(!c||c->adventureTeardown||c->epoch!=key.epoch||c->lifetimeSerial!=key.lifetimeSerial||key.app->NetIsClient()||raw<0||!std::isfinite(x+y+angle)||row<0||row>=GetNativeFusionRowCount(key.board))return false;
 auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);
 if(!p||!d||d->kind!=1198||d->instanceToken!=key.instanceToken||!FusionUsesSource41Plant(1198)||!NativePlantSourceAttack41Valid(*d)||!EnsureNativeProjectileVisuals(key.board,146)||key.board->mProjectiles.mSize>=key.board->mProjectiles.mMaxSize)return false;
 NativeProjectileData shot;shot.kind=146;shot.damage=raw;shot.specialType=2;shot.sourceNormalSpeed41=9;
 if(!PrepareNativeProjectileSource41(shot,1198,5)||!MarkNativeSourceCapturedAttackAllocated41(shot,key)||!NativeProjectileMetadataValid(shot,PROJECTILE_STAR,MOTION_STAR))return false;
 auto*q=key.board->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,row,PROJECTILE_STAR);if(!q)return false;
 q->mMotionType=MOTION_STAR;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=0;q->mShadowY=y;q->mRotation=angle;q->mRotationSpeed=0;
 q->mVelX=float(9*std::cos(angle)*kFusionBasePixelsX*.01);q->mVelY=float(-9*std::sin(angle)*GetNativeFusionPixelsY(key.board)*.01);q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeTravelProjectile369(p,q,shot)||!NativeStar269ProjectileCreated(q)){q->Die();return false;}return true;
}
bool IsNativeStar269Plant(const Plant* p){const auto* d=GetNativePlantData(p);return d&&d->kind!=1201&&(IsNativeSourceCherryBlover1244_41(p)||IsNativeSourceBloverFamily3_41(p)||SourceStarPlant41(p)||FindFusionStar269Profile(d->kind));}
const FusionShooterTimingProfile* GetNativeStar269Timing(const Plant* p)
{const auto* d=GetNativePlantData(p);return d?(SourceStarPlant41(p)?(d->kind==1083&&d->sourceAttributeCount41>0?&sourceSeaStar41MatureTiming:FindFusionShooterTimingProfile(d->kind)):FindFusionStar269TimingProfile(d->kind)):nullptr;}
bool InitializeNativeStar269Plant(Plant* p)
{
    if(IsNativeSourceBloverFamily3_41(p))return InitializeNativeSourceBloverFamily3_41(p);
    if(IsNativeSourceCherryBlover1244_41(p))return InitializeNativeSourceCherryBlover1244_41(p);
    if(!IsNativeStar269Plant(p))return false;if(!Host(p))return true;auto* d=GetNativePlantData(p);
    if(SourceStarPlant41(p)&&!NativeSourceStar41WorldSupported(p->mBoard))return false;
    p->mState=STATE_NOTREADY;p->mStateCountdown=p->mDoSpecialCountdown=p->mShootingCounter=0;d->shootSeconds=-1;d->batchMode=0;
    if(Storage(d->kind))
    {auto* s=EditNativeStar269PlantState(p,true);if(!s)return false;*s={};d->animationSpeed=RandRangeFloat(.9f,1.1f);return BeginNativeShooterShot(p,*GetNativeStar269Timing(p));}
    if(d->kind==1089){InitializeNativeDefender(p);return true;}
    if(!InitializeNativeShooterTiming(p,*GetNativeStar269Timing(p),false))return false;
    if(StarWater41(p)){auto*c=EditNativeAttributeClock41(p);if(!c||c->ready)return false;c->ready=true;if(!TryAssignSourceAttributeCountdown41(*c,60,*c))return false;}
    if(d->kind==1082){if(FusionUsesSource41Plant(1082))StartNativeSourceCactusBlover41(p);else Blow(p);}return true;
}
bool UpdateNativeStar269Plant(Plant* p)
{
    if(UpdateNativeSourceBloverFamily3_41(p))return true;
    if(UpdateNativeSourceCherryBlover1244_41(p))return true;
    if(!IsNativeStar269Plant(p))return false;if(!Playing(p)||p->mDead)return true;auto* d=GetNativePlantData(p);
    if(SourceStarPlant41(p)&&(!NativeSourceStar41WorldSupported(p->mBoard)||NativePlantDisabled363(p)))return true;
    if(!StarDerivedUpdate41(p))return true;d=GetNativePlantData(p);
    if(d->kind==1104&&(SourceStarPlant41(p)?StarLight41(p):GetNativeFireLightLevel(p))>=4)TryActivateNativeStar269Meteorite(p);
    if(Storage(d->kind))
    {
        auto* s=EditNativeStar269PlantState(p);if(!s||!s->attracting)return true;
        float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Blover_head",x,y))return true;
        const auto center=Source(p->mBoard,x,y);const auto* profile=FindFusionStar269Profile(d->kind);
        std::array<uint32_t,240> occupied{};
        for(std::size_t i=0;i<profile->storageSlots;++i){if(auto* q=Resolve(p->mBoard,s->slots[i]))occupied[i]=p->mBoard->mProjectiles.DataArrayGetID(q);else s->slots[i]={};}
        Projectile* q=nullptr;while(p->mBoard->IterateProjectiles(q))
        {
            auto* qs=EditNativeStar269ProjectileState(q);auto* qd=GetNativeProjectileData(q);if(!qs||!qd||q->mDead||!qs->colliderEnabled)continue;
            const auto point=Source(p->mBoard,q->mPosX+20,q->mPosY+q->mPosZ+20);
            const bool nearby=FusionStar269CaptureTouches(center,point,q->mRotation);
            if(!FusionStar269CanCapture(s->attracting,StarPayload(qd->kind),qs->accelerated,qd->specialType,nearby))continue;
            std::size_t slot=0;if(!TryFindFusionStar269FreeSlot(d->kind,Pumpkin(p),occupied.data(),profile->storageSlots,slot))break;
            if(qd->sourceRevision41){const bool backward=qs->backwardShot41||qd->sourceMovingWay41==6;if(!ChangeNativeProjectileSourceMovingWay41(q,11))continue;qs->backwardShot41=backward;}
            s->slots[slot]={q->mNetId,qs->instanceToken};occupied[slot]=p->mBoard->mProjectiles.DataArrayGetID(q);
            if(qd->kind==243){qs->sourceIceSpiral41=false;qs->elapsed=0;}
            qs->ownerId=p->mNetId;qs->ownerToken=d->instanceToken;qs->ownerSlot=uint16_t(slot);qs->accelerated=true;qs->colliderEnabled=false;qd->specialType=10;q->mMotionType=MOTION_STAR;
            LawnNet::NetTrace("Fusion Star269 capture plant=%u token=%u projectile=%u token=%u slot=%zu capacity=%d",p->mNetId,d->instanceToken,q->mNetId,qs->instanceToken,slot,FusionStar269Capacity(d->kind,Pumpkin(p)));
        }
        return true;
    }
    const auto* clock=GetNativeStar269Timing(p);if(!clock)return true;
    if(AdvanceNativeSourceAttackCounter41(p)<=0){ResetNativeShooterLaunchCounter(p,*clock);if(d->shootSeconds<0&&(StarAuto41(p)||Acquire(p)))BeginNativeShooterShot(p,*clock);}return true;
}
void UpdateNativeStar269PlantPhase(Plant* p)
{if(IsNativeSourceBloverFamily3_41(p)||IsNativeSourceCherryBlover1244_41(p))return;if(IsNativeStar269Plant(p)&&Playing(p)&&!p->mDead&&(!SourceStarPlant41(p)||NativeSourceStar41WorldSupported(p->mBoard))){const auto* clock=GetNativeStar269Timing(p);if(clock)UpdateNativeShooterPhase(p,*clock);else GetNativePlantData(p)->idleSeconds+=.01f;}}
bool DispatchNativeStar269Shot(Plant* p)
{
    if(!IsNativeStar269Plant(p))return false;if(!Playing(p)||p->mDead)return true;
    const auto* d=GetNativePlantData(p);const auto* clock=GetNativeStar269Timing(p);if(!clock)return true;
    int events=0;if(!TryGetFusionShooterEventsAtCounter(*clock,d->animationSpeed,p->mShootingCounter,events)||!events)return true;
    if(Storage(d->kind)){if(auto* s=EditNativeStar269PlantState(p)){s->attracting=true;GetNativePlantData(p)->batchMode=1;Blow(p);}return true;}
    for(int e=0;e<events;++e){
        // One actual Shooter.AnimShoot publishes once, before its virtual73 fan.
        if(SourceStarPlant41(p)){
            NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!DispatchNativeSourcePlantOnShoot41(p))return true;
            p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
        }
        const std::size_t count=d->kind==1082?1:5;for(std::size_t i=0;i<count;++i)Emit(p,i);
        if(SourceStarPlant41(p))LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(3+Sexy::Rand(2)),.5f,1.f);
        else{(void)RandRangeInt(3,4);p->mApp->PlayFoley(FOLEY_THROW);}
        ++GetNativePlantData(p)->batchShotCount;
    }return true;
}
bool GetNativeStar269VisualPose(const Plant* p,const char*& state,float& seconds)
{
    if(!IsNativeStar269Plant(p))return false;const auto* d=GetNativePlantData(p);
    if(StarWater41(p)&&d->sourceStarGrowWait41>=0){state="grow";seconds=1.f/d->animationSpeed-d->sourceStarGrowWait41;return true;}
    if(Storage(d->kind)){state=d->shootSeconds>=0?"blow":d->batchMode?"blowloop":"idle";seconds=d->shootSeconds>=0?d->shootSeconds:d->idleSeconds;}
    else {state=d->shootSeconds>=0?(StarWater41(p)&&d->sourceAttributeCount41>0?"shoot2":"shoot"):StarWater41(p)&&d->sourceAttributeCount41>0?"idle2":d->kind==1082?"blowloop":"idle";seconds=d->shootSeconds>=0?d->shootSeconds:d->idleSeconds;}
    return std::isfinite(seconds)&&seconds>=0;
}
void NativeStar269PlantRemoving(Plant* p,int reason)
{
    if(IsNativeSourceBloverFamily3_41(p)){NativeSourceBloverFamily3Removing41(p);return;}
    if(!Host(p)||!IsNativeStar269Plant(p))return;const auto* d=GetNativePlantData(p);auto* s=EditNativeStar269PlantState(p);if(!s)return;
    for(auto& ref:s->slots){if(auto* q=Resolve(p->mBoard,ref)){if(reason!=255)Release(q,d->kind,true);else q->Die();}ref={};}s->attracting=false;
}
bool NativeStar269Invulnerable(const Plant* p)
{const auto* d=GetNativePlantData(p);return d&&(d->kind==1095||(d->kind==976&&FusionUsesSource41Plant(976)))&&IsNativeFusionBoard(p->mBoard);}
bool NativeStar269ProjectileCreated(Projectile* p)
{
    const auto* d=GetNativeProjectileData(p);if(!Host(p)||!d||!StarPayload(d->kind))return false;
    if(GetNativeStar269ProjectileState(p))return true;auto* s=EditNativeStar269ProjectileState(p,true);if(!s)return false;
    *s={};s->instanceToken=p->mBoard->mProjectiles.DataArrayGetID(p);if(SourceUltimateStarClass41(d->kind)||(d->sourceRevision41&&d->kind==249))s->trackSpeed=8;
    if(d->sourceRevision41){s->backwardShot41=d->sourceMovingWay41==6;if(d->kind==189)GetNativeProjectileData(p)->effectVariant=uint8_t(Sexy::Rand(2));}
    // Raw source child phase is independent of the root collider orientation.
    p->mRotation=std::atan2(float(-p->mVelY/GetNativeFusionPixelsY(p->mBoard)),float(p->mVelX/kFusionBasePixelsX));p->mRotationSpeed=0;
    if(d->sourceRevision41&&d->kind==243){
        const auto center=Source(p->mBoard,p->mPosX+20,p->mPosY+p->mPosZ+20);
        s->sourceIceSpiral41=d->sourceMovingWay41==5;s->targetX=center.x;s->targetY=center.y;
        s->angle=std::fmod(p->mRotation+float(2*3.14159265358979323846),float(2*3.14159265358979323846));
    }
    InitializeNativeSourceStarHitFilters41(p);return s->instanceToken!=0;
}
void NativeStar269ProjectileRemoving(Projectile* p)
{if(Host(p)){if(auto*c=GetNativeContext(p->mBoard))c->sourceStarTargetProjectiles41.erase(p->mBoard->mProjectiles.DataArrayGetID(p));if(auto* s=EditNativeStar269ProjectileState(p))Unlink(p,*s);}}
bool IsNativeStar269Projectile(const Projectile* p)
{const auto* d=GetNativeProjectileData(p);return d&&(Sky(p)||(StarPayload(d->kind)&&GetNativeStar269ProjectileState(p)));}
bool NativeStar269ProjectileColliderEnabled(const Projectile* p)
{const auto* s=GetNativeStar269ProjectileState(p);return !s||s->colliderEnabled;}
bool GetNativeStar269ProjectileCenter(const Projectile* p,float& x,float& y)
{if(!IsNativeStar269Projectile(p))return false;x=p->mPosX+20;y=p->mPosY+p->mPosZ+20;return std::isfinite(x+y);}
bool GetNativeStar269ProjectileRect(const Projectile* p,Sexy::Rect& result)
{
    if(const auto* d=GetNativeProjectileData(p);d&&(d->kind==41||d->kind==42)&&d->specialType!=6&&d->specialType!=10&&!d->goldAttracted)return false;
    if(!IsNativeStar269Projectile(p))return false;result={};if(!NativeStar269ProjectileColliderEnabled(p))return true;
    if(UltimateStar41Native::Kind(p)){FusionAnimationBoxCollider303 box;if(!GetNativeSourceProjectileBox41(p,box)||!box.enabled||!box.nodeActive)return true;float l=box.corners[0][0],r=l,t=box.corners[0][1],b=t;for(unsigned i=1;i<4;++i){l=(std::min)(l,box.corners[i][0]);r=(std::max)(r,box.corners[i][0]);t=(std::min)(t,box.corners[i][1]);b=(std::max)(b,box.corners[i][1]);}const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard)),x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;const int nx=int(std::floor(x+l*px)),ny=int(std::floor(y-b*py));result={nx,ny,int(std::ceil(x+r*px))-nx,int(std::ceil(y-t*py))-ny};return true;}
    FusionRecipientRect r;float vx=p->mVelX,vy=float(p->mVelY/GetNativeFusionPixelsY(p->mBoard)*kFusionBasePixelsY);
    if(vx==0&&vy==0)vx=1;
    if(!TryMakeFusionRecipientProjectileRect(Sky(p)?37:39,p->mPosX+20,p->mPosY+p->mPosZ+20,vx,vy,r))return true;
    // Shared Star root collider projects source Y to the actual current terrain pitch.
    const double cy=p->mPosY+p->mPosZ+20,ratio=GetNativeFusionPixelsY(p->mBoard)/kFusionBasePixelsY;
    r.y=cy+(r.y-cy)*ratio;r.height*=ratio;const int x=int(std::floor(r.x)),y=int(std::floor(r.y));result=Sexy::Rect(x,y,int(std::ceil(r.x+r.width))-x,int(std::ceil(r.y+r.height))-y);return true;
}
bool StepNativeSourceStarClass41(Projectile*p)
{
 if(UltimateStar41Native::Kind(p))return StepNativeSourceUltimateStar41(p);
 auto*d=GetNativeProjectileData(p);auto*s=EditNativeStar269ProjectileState(p);
 if(!d||!d->sourceRevision41||!s||!StarPayload(d->kind)||!Playing(p)||p->mDead)return false;
 float age=0;if(!SampleNativeProjectileSourceExist41(p,age))return true;
 // Every real star transition checks Unity blackHole-null. GoldMagneted does
 // not replace that check; the current movement may be overwritten by Update.
 if((d->kind==40||d->kind==42||d->kind==48||d->kind==49)&&d->sourceMovingWay41!=11&&d->sourceMovingWay41!=3&&age>.3f&&
    (d->kind==42||!ResolveNativeSourceProjectileBlackHole41(p))){
  if(d->kind==49)s->backwardShot41=d->sourceMovingWay41==6||s->backwardShot41;
  if(ChangeNativeProjectileSourceMovingWay41(p,3)){
   auto&filters=EditNativeStar269ProjectileState(p)->sourceHitFilters41;
   const auto remove=[&](uint8_t f){if(auto i=std::find(filters.begin(),filters.end(),f);i!=filters.end())filters.erase(i);};
   if(d->kind==42)remove(3);if(d->kind==48){remove(4);if(d->sourceBulletStatus41!=4)filters.push_back(0);}
   GetNativeProjectileData(p)->specialType=6;p->mMotionType=MOTION_HOMING;return true;}
 }
 p->mRotationSpeed=std::fmod(p->mRotationSpeed+float((std::max)(s->trackSpeed,1.f)*30*.01*3.14159265358979323846/180),float(2*3.14159265358979323846));
 return true;
}
bool StepNativeSourceIceStarSpiral41(Projectile*p)
{auto*s=EditNativeStar269ProjectileState(p);return s&&SourceIceStarSpiral41(p,*s);}
bool MoveNativeStar269Projectile(Projectile* p)
{
    if(!IsNativeStar269Projectile(p))return false;if(!Playing(p)||p->mDead)return true;
    if(SourceStarProjectile41(p)){float age=0;bool expired=false;if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(GetNativeProjectileData(p)->sourceMovingWay41,age,expired))return true;if(expired){p->Die();return true;}}
    if(Sky(p))
    {p->mPosX+=p->mVelX;const auto point=Source(p->mBoard,p->mPosX+20,p->mPosY+20);if(FusionStar269HomingOutsideX(point.x,-10,float(1.35*(p->mBoard->GetColumnCount()-1)-4.8+1.85)))p->Die();p->mX=int(p->mPosX);return true;}
    auto* s=EditNativeStar269ProjectileState(p);auto* d=GetNativeProjectileData(p);
    // Keep the proven Water268 straight/penetrating leaf until real capture or
    // its natural source tracking transition. No duplicate movement/spin.
    if((d->kind==41||d->kind==42)&&!d->sourceRevision41&&d->specialType!=6&&d->specialType!=10)return false;
    if(UltimateStar41Native::Kind(p)){UltimateStar41Native::Key key(p);(void)StepNativeSourceUltimateStar41(p);if(!(p=key.P()))return true;d=GetNativeProjectileData(p);s=EditNativeStar269ProjectileState(p);if(MoveNativeSourceLunarStar41(p))return true;}
    else p->mRotationSpeed=std::fmod(p->mRotationSpeed+float(s->trackSpeed*30*.01*3.14159265358979323846/180),float(2*3.14159265358979323846));
    if(SourceIceStarSpiral41(p,*s))return true;
    if(d->specialType==10)
    {
        if(d->sourceRevision41&&s->ownerId)return true;
        auto* owner=Owner(p,*s);if(!owner){if(d->sourceRevision41&&!ChangeNativeProjectileSourceMovingWay41(p,3))return true;Unlink(p,*s);d->specialType=6;p->mMotionType=MOTION_HOMING;s->colliderEnabled=true;}
        else
        {
            const auto* od=GetNativePlantData(owner);float after=0;bool release=false;
            if(!TryAdvanceFusionStar269Hold(od->kind,s->elapsed,delta,after,release))return true;
            if(release)Release(p,od->kind,false);
            else
            {
                float x=0,y=0;if(!GetNativeSourcePlantNodePoint(owner,"Blover_head",x,y))return true;s->elapsed=after;s->colliderEnabled=false;
                const auto center=Source(p->mBoard,x,y);auto point=Source(p->mBoard,p->mPosX+20,p->mPosY+p->mPosZ+20);
                if(s->movingToCircle)
                {const double dx=point.x-center.x,dy=point.y-center.y,length=std::hypot(dx,dy);s->targetX=center.x+(length>1e-5?float(dx/length*.8):0);s->targetY=center.y+(length>1e-5?float(dy/length*.8):0);TryAdvanceFusionStar269Approach(center,point,delta,point,s->movingToCircle,s->angle);}
                else TryAdvanceFusionStar269Orbit(center,delta,s->angularSpeed,s->angle,point);
                Position(p,point);return true;
            }
        }
    }
    float sourceAge=0;const bool seekAge=d->sourceRevision41&&d->kind==48?SampleNativeProjectileSourceExist41(p,sourceAge)&&sourceAge>.3f:p->mProjectileAge>30;
    if((d->kind==40||d->kind==48||d->kind==42)&&seekAge&&(!d->sourceRevision41||!d->goldAttracted)&&d->specialType!=6){if(d->sourceRevision41&&!ChangeNativeProjectileSourceMovingWay41(p,3))return true;d=GetNativeProjectileData(p);d->specialType=6;}
    p->mMotionType=d->specialType==6?MOTION_HOMING:MOTION_STAR;
    if(d->specialType==6)Track(p,*s);
    p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mShadowY+=p->mVelY;
    const auto point=Source(p->mBoard,p->mPosX+20,p->mPosY+p->mPosZ+20);
    const float maximum=float(1.35*(p->mBoard->GetColumnCount()-1)-4.8+1.85);
    const float minimumY=float(2.3-(GetNativeFusionRowCount(p->mBoard)-1)*(GetNativeFusionRowCount(p->mBoard)==6?1.45:1.67)-.6);
    if(FusionStar269HomingOutsideX(point.x,-10,maximum)||(d->specialType!=6&&(point.y<minimumY||point.y>6.5f)))p->Die();
    p->mX=int(p->mPosX);p->mY=int(p->mPosY+p->mPosZ);return true;
}
bool CanInvokeNativeSourceStarLand41(const Projectile*source)
{
 auto*p=const_cast<Projectile*>(source);if(!p||!CanAttractNativeSourceBullet41(p)||!GetNativeStar269ProjectileState(p))return false;
 const auto kind=GetNativeProjectileData(p)->kind;
 if(UltimateStar41Native::Kind(p)){
  const bool fire=kind==144||kind==254||kind==255||UltimateStar41Native::Torch(p);
  if(!fire&&(kind==249||kind==250)&&!EnsureNativeSourceEffect269(p->mBoard,44))return false;
  // Particle33 Fire and Particle50 StarSplat have only presentation/lifecycle.
  // Their exact resources are deferred; no native Fireball alias is admitted.
  for(uint16_t sound:fire?std::array<uint16_t,3>{59,60,59}:std::array<uint16_t,3>{0,1,2})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
  return true;
 }
 if(!SourceStarProjectile41(p))return false;
 if(kind==104||kind==146||kind==191)return LawnNet::NetSourceSound284Ready(p->mApp,59)&&LawnNet::NetSourceSound284Ready(p->mApp,60);
 SourceStarCall41 call(p,nullptr);return call.Ready();
}
bool InvokeNativeSourceStarLand41(Projectile*p)
{
 if(!CanInvokeNativeSourceStarLand41(p))return false;SourceStarCall41 call(p,nullptr);
 if(UltimateStar41Native::Kind(p)||call.kind==104||call.kind==146||call.kind==191){
  const bool fire=call.kind==104||call.kind==146||call.kind==191||call.kind==144||call.kind==254||call.kind==255||UltimateStar41Native::Torch(p);
  if(fire){
   // Actual fire branch: sound59/60 BEFORE Particle33, then base Die.
   LawnNet::NetPlaySourceSound284(call.app,uint16_t(RandRangeInt(59,60)),.5f,1.f);
  }else{
   if(call.kind==249||call.kind==250)(void)SpawnNativeSourceEffect269(call.board,44,call.x,call.y,call.order,true);
   // Other true ultimate stars use presentation-only Particle50 here.
   if(!call.P())return true;LawnNet::NetPlaySourceSound284(call.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
  }
  if(auto*q=call.P())q->Die();return true;
 }
 return SourceStarImpact41(p,nullptr);
}
bool ApplyNativeStar269ProjectileImpact(Projectile* p,Zombie* z)
{
    if(HitNativeSourceHolyStar249_41(p,z)||HitNativeSourceUltimateTorchProjectile41(p,z))return true;
    if(SourceStarImpact41(p,z))return true;
    if(const auto* d=GetNativeProjectileData(p);d&&(d->kind==41||d->kind==42)&&d->specialType!=6&&d->specialType!=10&&!d->goldAttracted)return false;
    if(!IsNativeStar269Projectile(p))return false;if(!Playing(p)||p->mDead||!NativeStar269ProjectileColliderEnabled(p))return true;
    const auto data=*GetNativeProjectileData(p);if(z&&!Target(z))return true;
    if(Sky(p)){if(z&&FusionStar269CanHitStatus(8,GetNativeFusionZombieStatus(z))){z->TakeDamage(data.damage,0U);p->PlayImpactSound(z);p->Die();}return true;}
    if(data.kind==41||data.kind==42||data.kind==46||data.kind==49)
    {
        if(!z)return true;int damage=data.damage;
        if(data.kind==46){if(z->mShieldHealth>(std::numeric_limits<int>::max)()-damage)return true;damage+=z->mShieldHealth;}
        bool broken=false;
        if(data.kind==49){const int kind=GetNativeFusionZombieKind(z);if((kind==26||kind==205||kind==206)&&!TryApplyNativeStar269UltimateRecipient(z,broken))return true;}
        if(!broken){z->TakeDamage(damage,0U);p->PlayImpactSound(z);}p->Die();return true;
    }
    const int first=z?(z->mHelmType==HELMTYPE_BUCKET?2:z->mHelmType==HELMTYPE_FOOTBALL?4:0):0;
    const int second=z?(z->mShieldType==SHIELDTYPE_DOOR?1:z->mShieldType==SHIELDTYPE_LADDER?3:0):0;
    FusionStar269Hit hit;if(!TryMakeFusionStar269Hit(data.kind,data.specialType,data.damage,first,second,hit))return true;
    if(hit.area)
    {
        std::vector<ZombieID> targets;Zombie* other=nullptr;const int row=z?z->mRow:p->mRow;
        while(p->mBoard->IterateZombies(other))if(Target(other)&&other->mRow==row&&!other->IsFlying())
        {const auto r=other->GetZombieRect();const double cy=p->mPosY+p->mPosZ+20,ratio=kFusionBasePixelsY/GetNativeFusionPixelsY(p->mBoard);if(FusionFireCircleTouchesRect(p->mPosX+20,cy,hit.radius,r.mX,cy+(r.mY-cy)*ratio,r.mWidth,r.mHeight*ratio))targets.push_back(p->mBoard->ZombieGetID(other));}
        // SmallBomb -> Bomb virtual TakeDamage(Explode10,...), source same row.
        for(auto id:targets)if((other=p->mBoard->ZombieTryToGet(id))&&Target(other))ApplyNativeSourceExplosionDamage(other,hit.damage);
    }
    else if(z)z->TakeDamage(hit.damage,hit.sourceDamageType==4?1U:0U);
    p->PlayImpactSound(z);p->mApp->AddTodParticle(p->mPosX+20,p->mPosY+p->mPosZ+20,p->mRenderOrder+1,data.kind==43?PARTICLE_POWIE:PARTICLE_PEA_SPLAT);
    LawnNet::NetBroadcastParticle(p->mApp,p->mPosX+20,p->mPosY+p->mPosZ+20,p->mRenderOrder+1,data.kind==43?PARTICLE_POWIE:PARTICLE_PEA_SPLAT);
    LawnNet::NetTrace("Fusion Star269 impact projectile=%u payload=%u target=%u damage=%d sourceType=%u",p->mNetId,data.kind,z?z->mNetId:0,hit.damage,hit.sourceDamageType);p->Die();return true;
}
bool HandleNativeStar269ProjectileCollision(Projectile* p)
{
    if(CollideNativeSourceUltimateStar41(p))return true;
    if(SourceStarCollision41(p))return true;
    if(const auto* d=GetNativeProjectileData(p);d&&(d->kind==41||d->kind==42)&&d->specialType!=6&&d->specialType!=10&&!d->goldAttracted)return false;
    if(!IsNativeStar269Projectile(p))return false;if(!Playing(p)||p->mDead||!NativeStar269ProjectileColliderEnabled(p))return true;
    const auto* d=GetNativeProjectileData(p);Sexy::Rect r;if(!GetNativeStar269ProjectileRect(p,r)||r.mWidth<=0||r.mHeight<=0)return true;
    Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))
    {
        const int status=GetNativeFusionZombieStatus(z);
        if(!Target(z)||!FusionStar269CanHitStatus(d->specialType,status)||(d->specialType==9&&z->mRow!=p->mRow))continue;
        const auto zr=z->GetZombieRect();const double cy=p->mPosY+p->mPosZ+20,ratio=kFusionBasePixelsY/GetNativeFusionPixelsY(p->mBoard);
        float vx=p->mVelX,vy=float(p->mVelY*ratio);if(vx==0&&vy==0)vx=1;
        if(FusionRecipientProjectileTouchesRect(Sky(p)?37:39,p->mPosX+20,cy,vx,vy,{double(zr.mX),cy+(zr.mY-cy)*ratio,double(zr.mWidth),zr.mHeight*ratio}))
        {ApplyNativeStar269ProjectileImpact(p,z);break;}
    }
    return true;
}
#include "FusionSourceCherryBlover1244_41.inc"

}
