#include "FusionNativeSourceProjectileMotion41.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeThrowLandEvent17_41.h"
#include "FusionSourceCabbageFume1369_41.h"
#include "FusionNativeDefender.h"
#include "FusionNativePortalPea114.h"
#include "FusionNativeCursePea22941.h"
#include "FusionNativeIceSword14341.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeNpcCherry41.h"
#include "FusionNativeHostileProjectile.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativePortal41.h"
#include <bit>
#include "FusionNativeSnowGun363.h"
#include "FusionNativeGeneratedLobber41.h"
#include "FusionPlantTags41.h"
#include "FusionAnimation.h"
#include "FusionSourceMine41Geometry.generated.h"
#include "FusionNativeSpruce41.h"
#include "FusionNative.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativeCherryShooter.h"
#include "FusionNativeEffects269.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeSummon269.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeVisual.h"
#include "FusionNativeCold.h"
#include "FusionNativeProjectileBuff369.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionSource41ArmorFacts.h"
#include "FusionShulk268Rules.h"
#include "FusionMiasmaCollision41.h"
#include "FusionSourceBamboo41Rules.h"
#include "FusionNativeZombies.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <vector>

namespace LawnFusion {
namespace {
constexpr float pi=3.14159265358979323846f;
struct World {
    Board*b;LawnApp*app;uint64_t serial;uint32_t epoch;
    explicit World(Board*p):b(p),app(p->mApp),serial(GetNativeContextLifetimeSerial41(p)),epoch(GetNativeContext(p)->epoch){}
    bool Same()const {const auto*c=app&&app->mBoard==b&&serial==GetNativeContextLifetimeSerial41(b)?GetNativeContext(b):nullptr;return c&&c->epoch==epoch&&!c->adventureTeardown;}
};
struct PlantKey {
    World w;uint32_t uid,token;uint16_t id,kind;
    explicit PlantKey(Plant*p):w(p->mBoard),uid(w.b->mPlants.DataArrayGetID(p)),token(GetNativePlantData(p)->instanceToken),id(p->mNetId),kind(GetNativePlantData(p)->kind){}
    Plant* Get(bool dead=false)const {if(!w.Same())return nullptr;auto*p=w.b->mPlants.DataArrayTryToGet(uid);const auto*d=GetNativePlantData(p);return p&&(dead||!p->mDead)&&p->mNetId==id&&d&&d->kind==kind&&d->instanceToken==token?p:nullptr;}
};
struct ShotKey {
    World w;uint32_t uid,zuid,ztoken;uint16_t id,zid;NativeProjectileData data;
    ShotKey(Projectile*p,Zombie*z=nullptr):w(p->mBoard),uid(w.b->mProjectiles.DataArrayGetID(p)),zuid(z?w.b->mZombies.DataArrayGetID(z):0),
        ztoken(z&&GetNativeSourceZombieData(z)?GetNativeSourceZombieData(z)->instanceToken:0),id(p->mNetId),zid(z?z->mNetId:0),data(*GetNativeProjectileData(p)){}
    Projectile* P(bool dead=false)const {if(!w.Same())return nullptr;auto*p=w.b->mProjectiles.DataArrayTryToGet(uid);const auto*d=GetNativeProjectileData(p);return p&&(dead||!p->mDead)&&p->mNetId==id&&d&&d->kind==data.kind?p:nullptr;}
    Zombie* Z(bool dead=false)const {if(!w.Same()||!zuid)return nullptr;auto*z=w.b->mZombies.DataArrayTryToGet(zuid);const auto*d=GetNativeSourceZombieData(z);return z&&(dead||!z->mDead)&&z->mNetId==zid&&d&&d->instanceToken==ztoken?z:nullptr;}
    Plant* Parent()const {if(!w.Same()||!data.sourceParentId41||!data.sourceParentToken41)return nullptr;Plant*p=nullptr;
        while(w.b->IteratePlants(p)){const auto*d=GetNativePlantData(p);if(p->mNetId==data.sourceParentId41&&d&&d->instanceToken==data.sourceParentToken41&&!p->mDead)return p;}return nullptr;}
};
bool Host(Plant*p)
{return IsNativeSourceSpruce41(p)&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mDead&&p->mIsOnBoard&&!p->mNetGhost&&!p->mApp->NetIsClient()&&NativeSpruce41WorldSupported(p->mBoard);}
bool Active(Plant*p){return Host(p)&&p->mApp->mGameScene==SCENE_PLAYING&&!p->mBoard->mPaused&&!p->mBoard->mTimeStopCounter;}
void Heal(Plant*p,int amount)
{if(p&&!p->mDead&&amount>0)(void)RecoverNativeSourcePlant41(p,amount);}

void Fx(const ShotKey&k,uint16_t kind,int row=-1)
{if(auto*p=k.P())(void)SpawnNativeSourceEffect269(k.w.b,kind,p->mPosX+20,p->mPosY+p->mPosZ+20,Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row<0?p->mRow:row,0),true);}
void ImpactSound(const ShotKey&k)
{
    if(!k.w.Same())return;auto*z=k.Z(true);
    FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan plan;
    if(!z){LawnNet::NetPlaySourceSound284(k.w.app,uint16_t(Sexy::Rand(3)),.5f,1);return;}
    const auto*d=GetNativeSourceZombieData(z);if(!d||!QueryNativeSource41ArmorFacts(z,facts)||!TryPlanGarlic177ImpactSound41(d->kind,facts,plan))return;
    for(uint8_t i=0;i<plan.groups;++i)LawnNet::NetPlaySourceSound284(k.w.app,uint16_t(plan.first[i]+Sexy::Rand(plan.count[i])),.5f,1);
}
bool ShotHost(Projectile*p)
{return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mDead&&!p->mNetGhost&&!p->mApp->NetIsClient()&&NativeSpruce41WorldSupported(p->mBoard);}
bool Target(Projectile*p,Zombie*z)
{
 if(const auto*d=GetNativeProjectileData(p);d&&NativeSourceProjectilePhysicalMode41(*d))return NativeSourceCurrentMovementCanHit41(p,z);
    const auto*d=GetNativeSourceZombieData(z);const auto*s=GetNativeProjectileData(p);
    if(!z||!d||!s||z->mDead||z->mMindControlled!=s->isZombieBullet||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||GetNativeFusionZombieHealth(z)<=0)return false;
    if(s->sourceMovingWay41==12)return FusionShulkLeaf41CanHit(GetNativeFusionZombieStatus(z),false,d->beforeDying,true,true,p->mBoard->ZombieTryToGet(p->mTargetZombieID)==z);
    return GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z))&&(s->sourceMovingWay41==5||s->sourceMovingWay41==14||z->mRow==p->mRow);
}
bool Touches(Projectile*p,Zombie*z)
{
    const auto*box=FindSourceSpruce41Box(GetNativeProjectileData(p)->kind);if(!box)return false;
    std::array<MiasmaPoint41,8> poly{};uint8_t n=0;bool active=false;
    if(!QueryNativeMiasmaRootCollider41(z,poly,n,active)||!active)return false;
    const double px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(p->mBoard),cs=std::cos(p->mRotation),sn=std::sin(p->mRotation);
    // Project the actual polygon into the source box's rotated local frame;
    // then reuse the existing exact segment/containment box query.
    for(unsigned i=0;i<n;++i){const double x=(poly[i].x-p->mPosX-20)/px,y=-(poly[i].y-p->mPosY-20)/py;
        poly[i]={float(x*cs+y*sn),float(-x*sn+y*cs)};}
    const GeneratedKernel41Rect r{(box->x-box->w*.5)*box->sx,(box->y-box->h*.5)*box->sy,(box->x+box->w*.5)*box->sx,(box->y+box->h*.5)*box->sy};
    return GeneratedKernel41Touches(r,std::span<const MiasmaPoint41>(poly.data(),n));
}
Projectile* Birth(Plant*source,Board*b,uint16_t kind,int raw,int report,int row,float x,float y,uint8_t way=0,float angle=0,bool enemy=false,uint16_t parentId=0,uint32_t parentToken=0)
{
    if(!b||!b->mApp||b->mApp->NetIsClient()||!NativeSpruce41WorldSupported(b)||raw<0||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return nullptr;
    NativeProjectileData d;d.kind=kind;d.damage=raw;d.isZombieBullet=enemy;d.sourceNormalSpeed41=kind==101?6.f:12.f;
    if(source&&(kind==142||kind==151||kind==101||kind==224)){const auto*parent=GetNativePlantData(source);if(!parent)return nullptr;d.sourceParentId41=source->mNetId;d.sourceParentToken41=parent->instanceToken;}
    if(!source&&(kind==101||kind==224)){d.sourceParentId41=parentId;d.sourceParentToken41=parentToken;}
    if(!PrepareNativeProjectileSource41(d,report,way))return nullptr;
    d.specialType=way==12?16:way==5||way==14?2:0;
    auto*p=b->mProjectiles.DataArrayAlloc();if(!p)return nullptr;
    p->ProjectileInitialize(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_PEA);
    p->mMotionType=way==12?MOTION_HOMING:way==5||way==14?MOTION_STAR:MOTION_STRAIGHT;
    if(!(source?AttachNativeTravelProjectile369(source,p,d):AttachNativeProjectile(b,p,d))){p->Die();return nullptr;}
    p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=p->mVelZ=p->mAccZ=0;p->mProjectileAge=0;p->mNumPierced=0;p->mRotation=angle;p->mRotationSpeed=0;
    const float speed=kind==101?6.f:way==12?8.f:12.f;
    p->mVelX=way==14?0:way==12?-2.f*float(kFusionBasePixelsX)*.01f:std::cos(angle)*speed*float(kFusionBasePixelsX)*.01f;
    p->mVelY=way==14?0:way==12?RandRangeFloat(.5f,1.f)*float(GetNativeFusionPixelsY(b))*.01f:-std::sin(angle)*speed*float(GetNativeFusionPixelsY(b))*.01f;
    p->mShadowY=y+float(.7*GetNativeFusionPixelsY(b));p->mX=int(p->mPosX);p->mY=int(p->mPosY);return p;
}
void SetClock(Plant*p,float seconds)
{if(auto*c=EditNativeAttributeClock41(p)){SourceAttributeClock41 next;if(TryAssignSourceAttributeCountdown41(*c,seconds,next))*c=next;}}
void Begin(Plant*p,bool alternate=false)
{
    const auto*profile=FindSourceSpruce41Timing(GetNativePlantData(p)->kind,alternate);if(!profile)return;
    GetNativePlantData(p)->batchMode=alternate?1:0;BeginNativeShooterShot(p,*profile);
}
void RecoverLotus(Plant*p)
{
    PlantKey key(p);std::vector<PlantKey> targets;Plant*q=nullptr;
    while(key.w.b->IteratePlants(q))if(!q->mDead&&GetNativePlantData(q)&&q->mRow==p->mRow&&q->mPlantCol==p->mPlantCol)targets.emplace_back(q);
    for(const auto&ref:targets){if(!key.w.Same())return;if((q=ref.Get()))Heal(q,50);}
    if(!(p=key.Get()))return;float x=0,y=0;
    if(GetNativeSourcePlantNodePoint(p,"",x,y))(void)SpawnNativeSourceEffect269(key.w.b,85,x,y-.5f*float(GetNativeFusionPixelsY(key.w.b)),p->mRenderOrder+1,true);
    if(!(p=key.Get()))return;LawnNet::NetPlaySourceSound284(key.w.app,68,.5f,1);
    auto*d=GetNativePlantData(p);--d->sourceAttributeCount41;
    if(d->sourceAttributeCount41<=0){d->sourceAttributeCount41=0;d->sourceSpruce41.phase=0;d->shootSeconds=-1;p->mShootingCounter=0;}
}
bool Attribute(const NativePlant41Key&key)
{
    auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);
    d->sourceAttributeCount41=int32_t(uint32_t(d->sourceAttributeCount41)+1u);
    SetClock(p,key.kind==947?5.f:10.f);
    if(key.kind==1221&&d->sourceAttributeCount41>4&&!d->sourceSpruce41.phase){d->sourceSpruce41.phase=25;Begin(p);}
    if(key.kind==947&&d->sourceAttributeCount41>100){
        const PlantKey parent(p);std::vector<PlantKey> recipients;Plant*q=nullptr;
        while(key.board->IteratePlants(q)){
            const auto*qd=GetNativePlantData(q);if(q->mDead||!qd||q->mRow!=p->mRow||q->mPlantCol!=p->mPlantCol)continue;
            // Plant+194 is the inline PlantTag.flyingPlant bool. Query its
            // canonical mutable value; neither native seed type nor kind12 is it.
            uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(q,tags))continue;
            if(tags&1u)continue;recipients.emplace_back(q);
        }
        const float count=float(d->sourceAttributeCount41),n=float(recipients.size());
        const float heal=n?count*.7f/n:0;const int shield=n?int(count*.3f/n):0;
        for(const auto&ref:recipients){if(!parent.w.Same())return true;if((q=ref.Get())){
            (void)AddNativeSourcePlantShield41(q,float(shield));
            Heal(q,int(heal));}}
        if((p=parent.Get()))GetNativePlantData(p)->sourceAttributeCount41=0;
    }
    return true;
}
bool ApplyDamage(const ShotKey&k,int type,int raw)
{auto*p=k.P();auto*z=k.Z();return p&&z&&ApplyNativeSourceProjectileDamage41(p,z,type,raw,k.data.sourceFromType41,false);}
void Cold15(const ShotKey&k)
{if(auto*z=k.Z())ApplyNativeColdSlowFor41(z,1500,1,false);}
void BambooCrash(const ShotKey&shot)
{
    auto*p=shot.Parent();auto*z=shot.Z();const auto*zd=GetNativeSourceZombieData(z);
    if(!p||!zd||GetNativePlantData(p)->kind!=1260||p->mPlantHealth<=300||zd->kind==244)return;
    const PlantKey parent(p);const int64_t total=int64_t(GetNativeFusionZombieHealth(z))+z->mHelmHealth;
    if(total<=p->mPlantHealth){
        ApplyNativeSourcePlantDamage(p,int(total),0);
        if(!(z=shot.Z()))return;z->mBodyHealth=0;GetNativeSourceZombieData(z)->health=0;z->mHelmHealth=0;z->mShieldHealth=0;
        ApplyNativeSourceTypedDamage41(z,1,1,-1,false);
        if((z=shot.Z()))RetireNativeSourceZombie313(z,0);
    }else{
        const int raw=p->mPlantHealth-300;
        ApplyNativeSourceTypedDamage41(z,4,raw,parent.kind,false);
        if((p=parent.Get()))ApplyNativeSourcePlantDamage(p,p->mPlantHealth-300,0);
    }
}
void LotusArea(const ShotKey&k)
{
    auto*p=k.P();if(!p)return;const float x=p->mPosX+20,y=p->mPosY+20;const int row=p->mRow;const double py=GetNativeFusionPixelsY(k.w.b);
    struct Ref{uint32_t uid,token;uint16_t id;};std::vector<Ref> refs;Zombie*z=nullptr;
    while(k.w.b->IterateZombies(z)){
        const auto*d=GetNativeSourceZombieData(z);if(!d||z->mDead||z->mMindControlled||std::abs(z->mRow-row)>1||!SourceBamboo41LandStatus(GetNativeFusionZombieStatus(z)))continue;
        std::array<MiasmaPoint41,8> poly{};uint8_t n=0;bool active=false,hit=false;if(!QueryNativeMiasmaRootCollider41(z,poly,n,active)||!active)continue;
        for(unsigned i=0;i<n;++i){poly[i].x=float((poly[i].x-x)/kFusionBasePixelsX);poly[i].y=float((y-poly[i].y)/py);}
        if(TryMiasmaCirclePolygon41(0,0,2.,{poly.data(),n},hit)&&hit)refs.push_back({k.w.b->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId});
    }
    for(auto r:refs){if(!k.w.Same())return;z=k.w.b->mZombies.DataArrayTryToGet(r.uid);const auto*d=GetNativeSourceZombieData(z);
        if(!z||z->mDead||z->mNetId!=r.id||!d||d->instanceToken!=r.token)continue;
        ApplyNativeColdSlowFor41(z,1500,1,false);if(!k.w.Same())return;
        z=k.w.b->mZombies.DataArrayTryToGet(r.uid);if(!z||z->mDead)continue;ApplyNativeColdFreeze(z,400,1);if(!k.w.Same())return;
        z=k.w.b->mZombies.DataArrayTryToGet(r.uid);if(z&&!z->mDead)(void)ApplyNativeSourceTypedDamage41(z,1,k.data.damage,k.data.sourceFromType41,false);
    }
    Fx(k,85);
}
}

void EmitNativeSourceThornsRing41(Board*b,int raw,int report,int row,float x,float y,uint16_t parentId,uint32_t parentToken)
{
    World world(b);
    for(int i=0;i<8;++i){if(!world.Same())return;const bool hostile=i>=3&&i<=5;
        (void)Birth(nullptr,b,hostile?101:224,hostile?0:raw,report,row,x,y,5,float(i*45)*pi/180,hostile,parentId,parentToken);}
}
void EmitNativeSourceThornsBurst41(Board*b,int raw,int report,int row,float x,float y,uint16_t parentId,uint32_t parentToken)
{
    World world(b);
    // Thorns.AnimExplode589DB0: twelve shots in source angular order. The
    // unsigned (index-4)<=4 branch creates zero-damage hostile snowballs.
    for(unsigned i=0;i<12;++i){if(!world.Same())return;const bool hostile=i>=4&&i<=8;
        (void)Birth(nullptr,b,hostile?101:224,hostile?0:raw,report,row,x,y,5,float(i*30)*.01745329238474369f,hostile,parentId,parentToken);}
}
Projectile* EmitNativeSourceThornsShulk1416_41(Plant*p,bool hostile,float angle,int raw)
{
 const auto*d=GetNativePlantData(p);float x=0,y=0;
 if(!d||d->kind!=1416||!FusionUsesSource41Plant(1416)||!Host(p)||!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return nullptr;
 return Birth(p,p->mBoard,hostile?101:224,raw,1416,p->mRow,x,y,5,angle,hostile);
}
bool IsNativeSourceSpruce41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceSpruce41Kind(d->kind);}
SourceSpruce41State* EditNativeSourceSpruce41(Plant*p)
{auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceSpruce41Kind(d->kind)?&d->sourceSpruce41:nullptr;}
bool InitializeNativeSourceSpruce41(Plant*p)
{
    if(!IsNativeSourceSpruce41(p))return false;if(p->mNetGhost||p->mApp->NetIsClient())return true;
    if(!Host(p)){p->Die(255);return true;}auto*d=GetNativePlantData(p);auto*s=EditNativeSourceSpruce41(p);if(s->ready)return true;
    *s={};s->ready=true;d->sourceAttributeCount41=0;d->sourceFurnace41={};d->sourceSpruce41.phase=d->batchMode=0;
    if(SourceSpruce41Automatic(d->kind)){const auto*profile=FindSourceSpruce41Timing(d->kind);if(!profile||!InitializeNativeShooterTiming(p,*profile,false)){p->Die(255);return true;}}
    else {d->animationSpeed=RandRangeFloat(.9f,1.1f);d->idleSeconds=0;d->shootSeconds=-1;p->mShootingCounter=0;p->mLaunchCounter=0;}
    if(SourceSpruce41ClockKind(d->kind))d->sourceAttribute41={true,d->kind==947?5.f:10.f,-1.f,0,false,0};
    return true;
}
bool CreateNativeSourceSpruce41Shot(Plant*p,Projectile*provided)
{
    if(!IsNativeSourceSpruce41(p))return false;
    // Generic Plant::Fire has already allocated its carrier; it must not also
    // enter a stock Pea branch when this finite source callback owns the shot.
    if(!Active(p)){if(provided)provided->Die();return true;}
    const auto*d=GetNativePlantData(p);const uint16_t sourceKind=d->kind;const auto*profile=FindSourceSpruce41Timing(d->kind,d->kind==1254&&d->batchMode==1);
    int raw=0;float x=0,y=0;if(!profile||!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,profile->muzzleNodePath,x,y)){if(provided)provided->Die();return true;}
    uint16_t payload=profile->projectileKind;int report=d->kind;uint8_t way=d->kind==947?12:0;
    if(d->kind==1219&&d->sourceAttributeCount41>0){payload=135;--GetNativePlantData(p)->sourceAttributeCount41;}
    if(d->kind==1220&&d->sourceAttributeCount41>0){payload=138;--GetNativePlantData(p)->sourceAttributeCount41;raw=int(uint32_t(raw)*2u);}
    x+=profile->muzzleOffsetX*float(kFusionBasePixelsX);
    const PlantKey key(p);
    if(d->kind==1406){
        report=d->sourceSpruce41.thornsFromType;
        for(float angle:{10.f,0.f,-10.f})if((p=key.Get()))(void)Birth(p,key.w.b,224,raw,report,p->mRow,x,y,5,angle*pi/180);
        for(float angle:{135.f,225.f,180.f})if((p=key.Get()))(void)Birth(p,key.w.b,101,0,report,p->mRow,x,y,5,angle*pi/180,true);
    }else{
        float angle=way==12?float(RandRangeInt(170,189))*pi/180:0;
        // The caller's allocated object is reused by the normal generic route;
        // Birth otherwise allocates exactly one real native projectile.
        if(provided){
            NativeProjectileData shot;shot.kind=payload;shot.damage=raw;shot.sourceNormalSpeed41=12.f;if(payload==142||payload==151){shot.sourceParentId41=p->mNetId;shot.sourceParentToken41=d->instanceToken;}
            shot.specialType=way==12?16:0;
            if(!PrepareNativeProjectileSource41(shot,report,way)){provided->Die();return true;}
            provided->mMotionType=way==12?MOTION_HOMING:MOTION_STRAIGHT;
            if(!AttachNativeTravelProjectile369(p,provided,shot)){provided->Die();return true;}
            provided->mPosX=x-20;provided->mPosY=y-20;provided->mPosZ=provided->mVelZ=provided->mAccZ=0;
            provided->mRotation=angle;provided->mRotationSpeed=0;provided->mNumPierced=0;provided->mProjectileAge=0;
            provided->mVelX=way==12?-2.f*float(kFusionBasePixelsX)*.01f:12.f*float(kFusionBasePixelsX)*.01f;
            provided->mVelY=way==12?RandRangeFloat(.5f,1.f)*float(GetNativeFusionPixelsY(p->mBoard))*.01f:0;
            provided->mShadowY=y+float(.7*GetNativeFusionPixelsY(p->mBoard));provided->mX=int(provided->mPosX);provided->mY=int(provided->mPosY);
        }else (void)Birth(p,p->mBoard,payload,raw,report,p->mRow,x,y,way,angle);
    }
    if(provided&&sourceKind==1406)provided->Die();
    if(key.w.Same())LawnNet::NetPlaySourceSound284(key.w.app,sourceKind==1221?68:uint16_t(3+Sexy::Rand(2)),.5f,1);
    return true;
}
bool UpdateNativeSourceSpruce41(Plant*p)
{
    if(!IsNativeSourceSpruce41(p))return false;if(!Active(p))return true;
    PlantKey key(p);auto*d=GetNativePlantData(p);auto*s=EditNativeSourceSpruce41(p);if(!s||!s->ready)return true;
    if(SourceSpruce41ClockKind(d->kind)&&!NativePlantDisabled363(p)){AdvanceNativeAttributeClock41(p,.01f,Attribute);if(!(p=key.Get()))return true;d=GetNativePlantData(p);s=EditNativeSourceSpruce41(p);}
    if(d->kind==1221){
        if(d->sourceSpruce41.phase==25){s->lotusRecoverRemaining-=.01f;if(s->lotusRecoverRemaining<=0){s->lotusRecoverRemaining=1;RecoverLotus(p);}}
        if((p=key.Get())){d=GetNativePlantData(p);if(d->sourceSpruce41.phase==25&&p->mShootingCounter==0&&d->shootSeconds<0)Begin(p);}
    }else if(SourceSpruce41Automatic(d->kind)&&!NativePlantDisabled363(p)){
        AdvanceNativeSourceAttackCounter41(p); // Base PlantShootTimeUpdate precedes magazine logic.
        if(d->kind==1254&&s->magazine<=0){s->fillingRemaining-=.01f;if(s->fillingRemaining<=0){s->fillingRemaining=3;s->magazine=4;}}
        else if(p->mLaunchCounter<=0){
            const auto*profile=FindSourceSpruce41Timing(d->kind);ResetNativeShooterLaunchCounter(p,*profile);
            bool shootable=false;if(QueryNativeSourceScaredyShootable41(p,shootable)&&shootable){const bool alt=d->kind==1254&&Sexy::Rand(8)==0;
                Begin(p,alt);if(d->kind==1254)--s->magazine;}
        }
    }
    if((p=key.Get())){d=GetNativePlantData(p);const auto*profile=FindSourceSpruce41Timing(d->kind,d->kind==1254&&d->batchMode==1);UpdateNativeShooterPhase(p,*profile);if(d->kind==1406&&d->shootSeconds<0)d->sourceSpruce41.phase=0;}
    return true;
}
bool DispatchNativeSourceSpruce41(Plant*p)
{
    if(!IsNativeSourceSpruce41(p))return false;if(!Active(p)||NativePlantDisabled363(p))return true;
    const auto*d=GetNativePlantData(p);const auto*profile=FindSourceSpruce41Timing(d->kind,d->kind==1254&&d->batchMode==1);
    bool due=false;if(profile&&d->shootSeconds>=0&&TryGetFusionShooterEventAtCounter(*profile,d->animationSpeed,p->mShootingCounter,0,due)&&due)CreateNativeSourceSpruce41Shot(p,nullptr);
    return true;
}
bool GetNativeSourceSpruce41Pose(const Plant*p,const char*&state,float&seconds)
{
    if(!IsNativeSourceSpruce41(p))return false;const auto*d=GetNativePlantData(p);
    state=d->shootSeconds>=0?d->kind==1221?"recover":d->kind==1254&&d->batchMode==1?"shoot2":"shoot":"idle";
    seconds=d->shootSeconds>=0?d->shootSeconds:d->idleSeconds;return true;
}
void InfluenceNativeSourceSpruce41ByIce(Plant*p)
{
    if(!Host(p))return;auto*d=GetNativePlantData(p);if(d->kind!=947&&d->kind!=1219&&d->kind!=1220)return;
    d->sourceAttributeCount41=int32_t(uint32_t(d->sourceAttributeCount41)+14u);
    // +2B8 is actual slot24 TryBeDisable(1,false), not Recover.
    DisableNativePlant363(p,100);
}
bool ChargeNativeSourceLotus41(Plant*p)
{if(!Host(p)||GetNativePlantData(p)->kind!=1221)return false;auto*d=GetNativePlantData(p);++d->sourceAttributeCount41;if(d->sourceAttributeCount41>4&&!d->sourceSpruce41.phase){d->sourceSpruce41.phase=25;Begin(p);}return true;}
bool TriggerNativeSourceThornsSpruce41(Plant*p,const Projectile*incoming)
{
    if(!Active(p)||GetNativePlantData(p)->kind!=1406||!incoming||incoming->mBoard!=p->mBoard)return false;
    auto*d=GetNativePlantData(p);const auto*shot=GetNativeProjectileData(incoming);if(!shot||!shot->sourceRevision41||d->sourceSpruce41.phase==25)return false;
    d->sourceSpruce41.thornsFromType=shot->sourceFromType41;d->sourceSpruce41.phase=25;Begin(p);return true;
}
void NativeSourceSpruce41ColdStarting(Zombie*z,bool fromFreeze,int sourceControlLevel)
{
    if(fromFreeze||!z||z->mDead||z->mNetGhost||!z->mApp||z->mApp->NetIsClient()||!NativeSourceWaterSpray41Pending(z))return;
    if(HasNativeSource41Controls(z)&&!NativeSource41ControlAllowed(z,FusionControlOperation41::SetCold,sourceControlLevel))return;
    if(!HasNativeSource41Controls(z)&&NativeSummon269RejectCold(z))return;
    const World w(z->mBoard);const auto uid=w.b->mZombies.DataArrayGetID(z);const auto token=GetNativeSourceZombieData(z)->instanceToken;
    ApplyNativeColdFreeze(z,400,1);
    if(!w.Same())return;z=w.b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
    if(z&&!z->mDead&&d&&d->instanceToken==token)ActivateNativeSourceWaterSpray41(z);
}
bool IsNativeSourceSpruce41Projectile(const Projectile*p)
{
    const auto*d=GetNativeProjectileData(p);return IsNativeSourceSnowBall41Projectile(p)||(p&&d&&d->sourceRevision41&&
        (SourceSpruce41Projectile(d->kind)||(d->kind==94&&((d->sourceMovingWay41==14&&d->sourceFromType41==1217)||NativeSourceProjectilePhysicalMode41(*d)))||
         (d->kind==101&&d->sourceParentId41&&d->sourceMovingWay41==5))&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType));
}
bool CanInvokeNativeSourceLotus139Land41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return p&&d&&d->sourceRevision41&&d->kind==139&&ShotHost(const_cast<Projectile*>(p))&&NativeSourceDamage41WorldSupported(p->mBoard)&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
bool InvokeNativeSourceLotus139Land41(Projectile*p)
{if(!CanInvokeNativeSourceLotus139Land41(p))return false;ShotKey k(p,nullptr);LotusArea(k);if((p=k.P()))p->Die();return true;}
bool ApplyNativeSourceSpruce41Impact(Projectile*p,Zombie*z)
{
    if(IsNativeSourceSnowBall41Projectile(p))return ApplyNativeSourceSnowBall41Impact(p,z);
    if(!IsNativeSourceSpruce41Projectile(p))return false;if(!ShotHost(p))return true;
    ShotKey k(p,z);const auto kind=k.data.kind;const int prior=p->mNumPierced;const int targetRow=z?z->mRow:p->mRow;
    if(!z){if(kind==139)LotusArea(k);else if(kind==134)Fx(k,32);else if(kind==135)Fx(k,24);ImpactSound(k);if((p=k.P()))p->Die();return true;}
    if(!Target(p,z))return true;
    int type=kind==134?1:kind==135||kind==224?3:kind==136||kind==138||kind==94?0:4;
    int raw=k.data.damage;
    if(!CanApplyNativeSourceProjectileDamage41(p,z,type,raw,k.data.sourceFromType41,false))return true;
    if(kind==139){ImpactSound(k);LotusArea(k);if((p=k.P()))p->Die();return true;}
    const bool spin=k.data.sourceMovingWay41==14;
    if(kind==136||kind==138){
        ImpactSound(k);
        if(prior==0&&!spin){
            ApplyDamage(k,0,raw);
            if((p=k.P()))(void)Birth(nullptr,k.w.b,kind,raw,k.data.sourceFromType41,targetRow,p->mPosX+20+.5f*float(kFusionBasePixelsX),p->mPosY+20,14);
        }else{
            if(kind==136)ApplyDamage(k,0,raw);
        }
        if(kind==138&&(spin||prior!=0)){Fx(k,24,targetRow);ApplyDamage(k,4,raw);Cold15(k);if((z=k.Z()))AddNativeColdLevel(z,20);}
    }else{
        if(kind==150)Cold15(k);
        if(kind==135){if((z=k.Z()))AddNativeColdLevel(z,40);if((z=k.Z()))raw=int(uint32_t(raw)*(z->mIceTrapCounter>0?8u:2u));}
        if((p=k.P())&&(z=k.Z()))ApplyDamage(k,type,raw);
        if(kind==224){if((z=k.Z()))AddNativeColdLevel(z,20,1);if((z=k.Z()))ApplyNativeColdSlowFor41(z,1000,1,false);Fx(k,24,targetRow);if(k.w.Same())LawnNet::NetPlaySourceSound284(k.w.app,uint16_t(104+Sexy::Rand(2)),.5f,1);}
        else if(kind==135){Cold15(k);Fx(k,24);}
        else if(kind==134)Fx(k,32,targetRow);
        if(kind!=224&&kind!=142)ImpactSound(k);
        if((z=k.Z())){
            if(kind==148)AttachNativeSourceBallistaBomb41(z,k.data.damage,0,107);
            if(kind==149){SetNativeSourceWaterSpray41(z,5);AttachNativeSourceBallistaBomb41(z,k.data.damage,k.data.sourceFromType41,108);}
            if(kind==150)AttachNativeSourceBallistaBomb41(z,k.data.damage,k.data.sourceFromType41,108);
            if(kind==151)BambooCrash(k);
            if(kind==142){Cold15(k);if((z=k.Z()))AddNativeColdLevel(z,1);}
        }
        if(kind==142){ImpactSound(k);if(auto*parent=k.Parent();parent&&GetNativePlantData(parent)->kind==947)++GetNativePlantData(parent)->sourceAttributeCount41;}
        if(kind==128&&(p=k.P())&&prior==0){
            const float offset=p->mVelX<0?-.5f:.5f;
            (void)Birth(nullptr,k.w.b,94,(std::max)(1,k.data.damage/50),k.data.sourceFromType41,targetRow,p->mPosX+20+offset*float(kFusionBasePixelsX),p->mPosY+20,14);
        }
    }
    if(!(p=k.P()))return true;
    if(kind==101||kind==134||kind==135||kind==139||kind==224){p->Die();return true;}
    const int cap=spin?100000000:SourceSpruce41Cap(kind);if(p->mNumPierced<cap)++p->mNumPierced;if(p->mNumPierced>=cap)p->Die();return true;
}
bool ApplyNativeSourceSpruce41PlantImpact(Projectile*p,Plant*target)
{
    if(IsNativeSourceSnowBall41Projectile(p))return ApplyNativeSourceSnowBall41PlantImpact(p,target);
    if(!IsNativeSourceSpruce41Projectile(p))return false;if(!ShotHost(p)||!target||target->mDead||target->mBoard!=p->mBoard)return true;
    const auto shot=*GetNativeProjectileData(p);if(shot.kind!=101&&shot.kind!=224)return true;
    const auto*td=GetNativePlantData(target);if(!td)return true;
    // Source SnowBall.HitPlant first ignores the real parent and its report type.
    if(td->kind==shot.sourceFromType41||(target->mNetId==shot.sourceParentId41&&td->instanceToken==shot.sourceParentToken41)){p->mNumPierced=0;return true;}
    const ShotKey key(p);const PlantKey victim(target);const uint16_t kind=td->kind;
    if(kind==1406)TriggerNativeSourceThornsSpruce41(target,p);
    if(!(target=victim.Get())||!key.P())return true;
    ApplyNativeSourcePlantDamage(target,shot.damage,0);
    if(!key.w.Same())return true;
    const bool immune=kind==1179||kind==1495||kind==4000||kind==4001||kind==222||kind==251||kind==255;
    if(!immune){
        std::vector<PlantKey> cell;Plant*q=nullptr;target=victim.Get(true);if(target){
            while(key.w.b->IteratePlants(q)){const auto*d=GetNativePlantData(q);if(!q->mDead&&d&&q->mRow==target->mRow&&q->mPlantCol==target->mPlantCol){uint32_t tags=0;if(TryGetNativeSourcePlantTags41(q,tags)&&!(tags&1u))cell.emplace_back(q);}}}
        for(const auto&ref:cell){if(!key.w.Same())return true;if((q=ref.Get()))DisableNativePlant363(q,500);}
    }
    Fx(key,24);if(key.w.Same())LawnNet::NetPlaySourceSound284(key.w.app,uint16_t(Sexy::Rand(3)),.5f,1);
    if((p=key.P()))p->Die();return true;
}
bool ApplyNativeSourceSpruce41KeepHit(Projectile*p,Zombie*z)
{
    if(!IsNativeSourceSpruce41Projectile(p))return false;if(!ShotHost(p)||!z||!Target(p,z))return true;
    const ShotKey k(p,z);if(k.data.kind==138){Cold15(k);if((z=k.Z()))AddNativeColdLevel(z,1);}
    if((k.data.kind==136||k.data.kind==138)&&Sexy::Rand(3)==0)Fx(k,k.data.kind==138?24:32,z?z->mRow:-1);
    if(k.P()&&k.Z())ApplyDamage(k,1,k.data.damage);return true;
}
bool UpdateNativeSourceSpruce41Projectile(Projectile*p)
{
    if(IsNativeSourceSnowBall41Projectile(p))return UpdateNativeSourceSnowBall41Projectile(p);
    if(!IsNativeSourceSpruce41Projectile(p))return false;if(!ShotHost(p)||p->mBoard->mPaused||p->mBoard->mTimeStopCounter)return true;
    const auto*d=GetNativeProjectileData(p);const uint8_t way=d->sourceMovingWay41;float age=0;
    if(!SampleNativeProjectileSourceExist41(p,age))return true;
    if((way==14&&age>1.5f)||(d->kind==142&&age>5.f)||(way!=14&&d->kind!=142&&age>20.f)){p->Die();return true;}
    const double py=GetNativeFusionPixelsY(p->mBoard);
    if(way==12&&!(p->mBoard->mMainCounter&1)){
        Zombie*best=p->mBoard->ZombieTryToGet(p->mTargetZombieID),*z=nullptr;double distance=(std::numeric_limits<double>::max)();
        if(!best||best->mDead||best->mMindControlled){best=nullptr;while(p->mBoard->IterateZombies(z)){
            const auto*zd=GetNativeSourceZombieData(z);if(!zd||z->mDead||!FusionShulkLeaf41Target(GetNativeFusionZombieStatus(z),z->mMindControlled,zd->beforeDying,GetNativeFusionZombieHealth(z)>0))continue;
            float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))continue;const double dx=(x-p->mPosX-20)/kFusionBasePixelsX,dy=(y-p->mPosY-20)/py,dd=dx*dx+dy*dy;if(dd<distance){distance=dd;best=z;}}}
        p->mTargetZombieID=best?p->mBoard->ZombieGetID(best):ZOMBIEID_NULL;
        if(best){std::array<MiasmaPoint41,8> poly{};uint8_t n=0;bool active=false;
            if(QueryNativeMiasmaRootCollider41(best,poly,n,active)&&active&&n){float l=poly[0].x,r=l,t=poly[0].y,b=t;
                for(unsigned i=1;i<n;++i){l=(std::min)(l,poly[i].x);r=(std::max)(r,poly[i].x);t=(std::min)(t,poly[i].y);b=(std::max)(b,poly[i].y);}
                const float target=float(std::atan2(-((t+b)*.5-p->mPosY-20)/py,((l+r)*.5-p->mPosX-20)/kFusionBasePixelsX)*180/pi);float angle=0,velocity=0;
                if(TryStepFusionShulkSmooth41(p->mRotation*180/pi,target,p->mAccZ,.02f,angle,velocity)){p->mRotation=angle*pi/180;p->mAccZ=velocity;}}
        }
        p->mVelX=std::cos(p->mRotation)*8.f*float(kFusionBasePixelsX)*.01f;p->mVelY=-std::sin(p->mRotation)*8.f*float(py)*.01f;
    }
    if((way==12||way==14||d->kind==136||d->kind==138)&&!(p->mBoard->mMainCounter&1))p->mRotationSpeed=std::fmod(p->mRotationSpeed+(p->mVelX>0?-1:1)*600.f*.02f*pi/180,2*pi);
    p->mShadowY=p->mPosY+20+float(.7*py);p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
    const ShotKey key(p);
    if(d->isZombieBullet&&(d->kind==101||d->kind==224)){
        FusionAnimationBoxCollider303 shot;if(!GetNativeSourceProjectileBox41(p,shot)||!shot.enabled||!shot.nodeActive)return true;
        std::array<MiasmaPoint41,4> shotPoly;
        for(unsigned i=0;i<4;++i)shotPoly[i]={p->mPosX+20+shot.corners[i][0]*float(kFusionBasePixelsX),p->mPosY+p->mPosZ+20-shot.corners[i][1]*float(py)};
        std::vector<PlantKey> candidates;Plant* target=nullptr;
        while(key.w.b->IteratePlants(target))if(!target->mDead&&GetNativePlantData(target))candidates.emplace_back(target);
        for(const auto&ref:candidates){if(!(p=key.P()))return true;target=ref.Get();if(!target)continue;
            std::vector<FusionAnimationBoxCollider303> boxes;if(!GetNativeSourcePlantRootBoxes41(target,boxes))continue;
            bool hit=false;for(const auto&box:boxes){std::array<MiasmaPoint41,4> plantPoly;for(unsigned i=0;i<4;++i)plantPoly[i]={box.corners[i][0],box.corners[i][1]};
                if(SourceMine41PolygonsTouch(shotPoly,plantPoly)){hit=true;break;}}
            if(hit)(void)ApplyNativeSourceSpruce41PlantImpact(p,target);
        }return true;
    }
    std::vector<uint32_t> targets;Zombie*z=nullptr;
    while(key.w.b->IterateZombies(z)){const auto*zd=GetNativeSourceZombieData(z);if(zd&&!z->mDead&&zd->collisionLayer41==MiasmaSourceLayer41::Zombie&&Touches(p,z))targets.push_back(key.w.b->mZombies.DataArrayGetID(z));}
    for(auto uid:targets){if(!(p=key.P()))return true;z=key.w.b->mZombies.DataArrayTryToGet(uid);if(!z)continue;
        // Actual BulletHelper.OnTriggerStay2D435240 invokes HitZombie slot24.
        // Spin helper stays are sampled at source FixedUpdate50Hz; KeepHiting
        // slot20 is a separate virtual and is not invented as its replacement.
        if(key.data.sourceMovingWay41==14){if(key.w.b->mMainCounter&1)continue;}
        else if(SourceSpruce41Cap(key.data.kind)>1&&!RememberFusionRollingHit(GetNativeContext(key.w.b)->rollingHits,key.uid,uid))continue;
        ApplyNativeSourceSpruce41Impact(p,z);}
    if((p=key.P())){const double sx=(p->mPosX+20-key.w.b->GetCellCenterX(0,0))/kFusionBasePixelsX;
        if(!(key.data.kind==142&&key.w.b->ZombieTryToGet(p->mTargetZombieID))&&(sx< -12||sx>1.35*(key.w.b->GetColumnCount()-1)-4.8+3.85))p->Die();}
    return true;
}
#include "FusionSourceShieldReflection41.inc"
#include "FusionNativeSnowBall41.inc"
#include "FusionNativePortalPea114.inc"
#include "FusionNativeNpcCherry41.inc"
static constexpr float CursePeaShadow22941=.68f;
#include "FusionNativeCursePea22941.inc"
#include "FusionNativeIceSword14341.inc"
#include "FusionNativeLostMachineRed256.inc"
}
