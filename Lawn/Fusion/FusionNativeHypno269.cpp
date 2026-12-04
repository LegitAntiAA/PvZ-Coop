#include "FusionNativeShooterBatch.h"
#include "FusionNativeTower41.h"
#include "FusionNativePainting210_41.h"
#include "FusionNativeElementWallNut41.h"
#include "FusionNativeHypnoBite41.h"
#include "FusionNativeWallNutWeapons41.h"
#include "FusionNativeCornUmbrella41.h"
#include "FusionNativeCold.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeDefender.h"
#include "FusionNativeMoney.h"
#include "FusionNativeStar269.h"
#include "FusionNativeEffects269.h"
#include "FusionNativeZombiePreflight280.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeProjectileBuff369.h"
#include "FusionNativeHypno269.h"
#include "FusionNative.h"
#include "FusionBasePlantRules.h"
#include "FusionNativeEquipment.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativeVisual.h"
#include "FusionNativeWater268.h"
#include "FusionNativeFire.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeDayZombie273.h"
#include "FusionNativeZombies.h"
#include "FusionNativeZombieVisual.h"
#include "../Net/NetPresentation.h"
#include "../Board.h"
#include "../Coin.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../Sexy.TodLib/TodFoley.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>
namespace LawnFusion
{
namespace
{
bool Host(const GameObject* o)
{return o&&o->mApp&&o->mBoard&&o->mApp->mBoard==o->mBoard&&!o->mNetGhost&&!o->mApp->NetIsClient()&&IsNativeFusionBoard(o->mBoard);}
bool Playing(const GameObject* o)
{return Host(o)&&!o->mBoard->mPaused&&o->mApp->mGameScene==SCENE_PLAYING;}
bool Target(Zombie* z)
{return z&&!z->mDead&&!z->IsDeadOrDying()&&GetNativeFusionZombieHealth(z)>0&&!z->mMindControlled&&!NativeWater268ZombieCaptured(z);}
void HitSound(Projectile* p,Zombie* z)
{
    // Bullet.PlaySound precedes damage/MC RNG. Source cone/football plays
    // both flesh and plastic samples; metal and ordinary flesh use one draw.
    if(!z)(void)RandRangeInt(0,2);
    else if(z->mShieldType!=SHIELDTYPE_NONE)(void)RandRangeInt(14,15);
    else if(z->mHelmType==HELMTYPE_TRAFFIC_CONE||z->mHelmType==HELMTYPE_FOOTBALL)
    {(void)RandRangeInt(0,2);(void)RandRangeInt(12,13);}
    else if(z->mHelmType!=HELMTYPE_NONE)(void)RandRangeInt(14,15);
    else(void)RandRangeInt(0,2);
    if(z)p->PlayImpactSound(z);else p->mApp->PlayFoley(FOLEY_SPLAT);
}
bool Acquire(Plant* p)
{
    float x=0,y=0;if(!p->GetShadowCenter(x,y))return false;
    const double right=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX;
    Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))
    {
        float zx=0,zy=0;
        if(Target(z)&&z->GetShadowCenter(zx,zy)&&zx>x&&zx<right&&
            FusionPuffLove269CanHit(GetNativeFusionZombieStatus(z),z->mRow==p->mRow,false,false))return true;
    }
    return false;
}
void Emit(Plant* plant)
{
    auto* d=GetNativePlantData(plant);auto* b=plant->mBoard;uint16_t payload=0;int damage=0;
    int actualAttack=80;if(FusionUsesSource41Plant(d->kind)&&!GetNativeSourceAttackDamage41(plant,actualAttack))return;
    if(!TryGetFusionHypno269Projectile(d->kind,actualAttack,GetNativeHypno269PlantLevel(plant),payload,damage)||
        b->mProjectiles.mSize>=b->mProjectiles.mMaxSize||!EnsureNativeProjectileVisuals(b,payload))return;
    float x=0,y=0;if(!GetNativeSourcePlantNodePoint(plant,"Shoot",x,y))return;x+=float(.1*kFusionBasePixelsX);
    NativeProjectileData data;data.kind=payload;data.damage=damage;data.specialType=0;
    if(FusionUsesSource41Plant(d->kind)&&(!PrepareNativeProjectileSource41(data,d->kind,0)||!MarkNativeSourceCapturedAttack41(data,plant)))return;
    const auto type=NativeProjectileMetadataType(data);const auto motion=NativeProjectileMetadataMotion(data);
    if(!NativeProjectileMetadataValid(data,type,motion))return;
    auto* projectile=b->AddProjectile(int(x-20),int(y-20),plant->mRenderOrder-1,plant->mRow,type);if(!projectile)return;
    projectile->mMotionType=motion;projectile->mPosX=x-20;projectile->mPosY=y-20;
    projectile->mPosZ=0;projectile->mX=int(projectile->mPosX);projectile->mY=int(projectile->mPosY);
    projectile->mVelX=float(6*kFusionBasePixelsX*.01);projectile->mVelY=projectile->mVelZ=projectile->mAccZ=0;
    projectile->mShadowY=y;projectile->mRotation=projectile->mRotationSpeed=0;
    projectile->mDamageRangeFlags=plant->GetDamageRangeFlags(WEAPON_PRIMARY);
    if(!AttachNativeTravelProjectile369(plant,projectile,data)){projectile->Die();return;}
    if(d->batchShotCount<uint32_t((std::numeric_limits<int>::max)()))++d->batchShotCount;
    if(FusionUsesSource41Plant(d->kind))LawnNet::NetPlaySourceSound284(plant->mApp,57,.5f,1);else plant->mApp->PlayFoley(FOLEY_THROW);
    LawnNet::NetTrace("Fusion Hypno269 emit source=%u token=%u kind=%u projectile=%u payload=14 damage=%d status=%u shotStatus=%u x=%.9g y=%.9g tick=%d",
        plant->mNetId,d->instanceToken,d->kind,projectile->mNetId,damage,d->batchMode,d->batchBagCount,x,y,b->mMainCounter);
}
}
bool IsNativeHypno269Plant(const Plant* p)
{const auto* d=GetNativePlantData(p);return d&&FindFusionHypno269TimingProfile(d->kind);}
const FusionShooterTimingProfile* GetNativeHypno269Timing(const Plant* p)
{
    const auto* d=GetNativePlantData(p);return d?FindFusionHypno269TimingProfile(d->kind,
        d->shootSeconds>=0?int(d->batchBagCount):int(d->batchMode)):nullptr;
}
bool InitializeNativeHypno269Plant(Plant* p)
{
    if(!IsNativeHypno269Plant(p)||!Host(p))return false;auto* d=GetNativePlantData(p);
    if(!InitializeNativeShooterTiming(p,*FindFusionHypno269TimingProfile(d->kind),true))return false;
    p->mPlantHealth=p->mPlantMaxHealth=300;p->mState=STATE_READY;p->mShootingCounter=0;
    p->mStateCountdown=d->kind==924&&!FusionUsesSource41Plant(924)?-100:0;d->productionTicks=p->mStateCountdown;
    if(d->kind==924&&FusionUsesSource41Plant(924)){d->sourceAttribute41={true,0,-1,0,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};}
    d->pendingProductionTicks=0;d->batchMode=0;d->batchBagCount=0;d->batchShotCount=d->batchRageTicks=0;return true;
}
void UpdateNativeHypno269Phase(Plant* p)
{
    if(!IsNativeHypno269Plant(p)||!Playing(p)||p->mDead)return;auto* d=GetNativePlantData(p);
    if(d->kind==924&&!FusionUsesSource41Plant(924)&&p->mStateCountdown==0){d->batchMode=0;p->mStateCountdown=-100;}
    d->productionTicks=d->kind==924?p->mStateCountdown:0;
    if(const auto* profile=GetNativeHypno269Timing(p))UpdateNativeShooterPhase(p,*profile);
}
namespace {
bool SourceUltimateHypnoExpired41(const NativePlant41Key&key)
{auto*p=ResolveNativeAttributePlant41(key);if(!p)return false;GetNativePlantData(p)->batchMode=0;return true;}
}
bool UpdateNativeHypno269Plant(Plant* p)
{
    if(!IsNativeHypno269Plant(p))return false;if(!Playing(p)||p->mDead)return true;auto* d=GetNativePlantData(p);
    if(d->kind==924&&FusionUsesSource41Plant(924)){NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;AdvanceNativeAttributeClock41(p,.01f,SourceUltimateHypnoExpired41);p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);}
    if(AdvanceNativeSourceAttackCounter41(p)<0)
    {
        auto cycle=*FindFusionHypno269TimingProfile(d->kind);
        cycle.attackIntervalSeconds=float(p->mLaunchRate)*.01f;
        ResetNativeShooterLaunchCounter(p,cycle);
        if(Acquire(p))
        {
            d->batchBagCount=d->batchMode;
            if(const auto* profile=GetNativeHypno269Timing(p))BeginNativeShooterShot(p,*profile);
        }
    }
    // UltimateHypno.Update invokes Shooter.Update before applying Travel19.
    if(d->kind==924){const bool ultimate=HasNativeHypno269Ultimate(p,19);if(ultimate)d->batchMode=5;p->mLaunchRate=ultimate?100:200;}
    return true;
}
bool DispatchNativeHypno269Shot(Plant* p)
{
    if(!IsNativeHypno269Plant(p))return false;if(!Playing(p)||p->mDead)return true;
    const auto* d=GetNativePlantData(p);const auto* profile=GetNativeHypno269Timing(p);int count=0;
    if(d->shootSeconds>=0&&profile&&TryGetFusionShooterEventsAtCounter(*profile,d->animationSpeed,p->mShootingCounter,count))
        for(int i=0;i<count;++i){
            if(FusionUsesSource41Plant(GetNativePlantData(p)->kind)){
                NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!DispatchNativeSourcePlantOnShoot41(p))return true;
                p=ResolveNativeAttributePlant41(key);if(!p)return true;
            }
            Emit(p);
        }
    return true;
}
bool CanUseNativeHypno269Item(const Plant* p)
{
    const auto* d=GetNativePlantData(p);if(d&&d->kind==924&&FusionUsesSource41Plant(924))return Host(p)&&!p->mDead&&NativePlantSourceAttribute41Valid(*d)&&(d->batchMode==0||d->batchMode==4||d->batchMode==5)&&std::isfinite(d->sourceAttribute41.remaining+30.f);
    return Host(p)&&!p->mDead&&d&&d->kind==924&&
        (d->batchMode==0||d->batchMode==4||d->batchMode==5)&&(p->mStateCountdown==-100||p->mStateCountdown>=0)&&
        p->mStateCountdown<=(std::numeric_limits<int>::max)()-3000;
}
bool TryUseNativeHypno269Item(Plant* p,Coin* item)
{
    if(!CanUseNativeHypno269Item(p))return false;
    if(item&&(item->mBoard!=p->mBoard||!ConsumeNativeEquipment(item)))return false;
    auto* d=GetNativePlantData(p);
    if(FusionUsesSource41Plant(924)){SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,d->sourceAttribute41.remaining+30.f,next))return false;d->sourceAttribute41=next;d->batchMode=d->batchMode?5:4;return true;}
    d->batchMode=d->batchMode?5:4;p->mStateCountdown+=3000;d->productionTicks=p->mStateCountdown;
    LawnNet::NetTrace("Fusion Hypno269 charge source=%u token=%u status=%u attributeTicks=%d tick=%d",p->mNetId,d->instanceToken,d->batchMode,p->mStateCountdown,p->mBoard->mMainCounter);return true;
}
bool GetNativeHypno269ChargeNodes(const Plant* p,bool& first,bool& second)
{
    const auto* d=GetNativePlantData(p);if(!d||d->kind!=924)return false;
    first=d->batchMode==4||d->batchMode==5;second=d->batchMode==5;return true;
}
bool GetNativeHypno269VisualLayers(const Plant* p,std::array<NativeHypno269Layer,3>& layers,int& count)
{
    if(!IsNativeHypno269Plant(p))return false;layers={};count=0;const auto* d=GetNativePlantData(p);
    if(d->shootSeconds>=0){const auto* profile=GetNativeHypno269Timing(p);if(!profile)return false;layers[count++]={profile->visualState,d->shootSeconds,1};}
    bool first=false,second=false;if(GetNativeHypno269ChargeNodes(p,first,second))
    {if(first)layers[count++]={"magnet",d->idleSeconds,2};if(second)layers[count++]={"magnet",d->idleSeconds,3};}
    return true;
}
bool IsNativeHypno269Projectile(const Projectile* p)
{
    const auto* d=GetNativeProjectileData(p);if(d&&d->sourceRevision41&&d->kind==14)return NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);return d&&FusionHypno269ProjectileMetadataValid(d->kind,NativeProjectileValidationDamage369(*d),d->specialType)&&
        p->mProjectileType==PROJECTILE_PUFF&&p->mMotionType==MOTION_STRAIGHT;
}
bool MoveNativeHypno269Projectile(Projectile* p)
{
    if(!IsNativeHypno269Projectile(p))return false;if(!Playing(p)||p->mDead)return true;
    auto* b=p->mBoard;const double py=GetNativeFusionPixelsY(b),x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;
    if(x<b->GetCellCenterX(0,0)-7.2*kFusionBasePixelsX||x>b->GetCellCenterX(b->GetColumnCount()-1,p->mRow)+3.85*kFusionBasePixelsX||
        y<b->GridToPixelY(0,0)+50-4.2*py||y>b->GridToPixelY(0,GetNativeFusionRowCount(b)-1)+50+.6*py){p->Die();return true;}
    p->mPosX+=p->mVelX;p->mX=int(p->mPosX);return true;
}
bool GetNativeHypno269ProjectileRect(const Projectile* p,Sexy::Rect& rect)
{
    if(!IsNativeHypno269Projectile(p))return false;
    // PuffLove enabled root Box, scale1: offset(0,-.08048099), size(.32,.43096197).
    const double px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(p->mBoard),cx=p->mPosX+20,cy=p->mPosY+p->mPosZ+20+.08048099*py;
    const int x=int(std::floor(cx-.16*px)),y=int(std::floor(cy-.215480985*py));
    rect=Sexy::Rect(x,y,int(std::ceil(cx+.16*px))-x,int(std::ceil(cy+.215480985*py))-y);return true;
}
bool NativeHypno269ProjectileCanHit(const Projectile* p,Zombie* z)
{return IsNativeHypno269Projectile(p)&&Target(z)&&p->mBoard==z->mBoard&&FusionPuffLove269CanHit(GetNativeFusionZombieStatus(z),p->mRow==z->mRow,z->mMindControlled,NativeWater268ZombieCaptured(z));}
bool SourceHypnoPea41Impact(Projectile*p,Zombie*z)
{
    const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||(d->kind!=153&&d->kind!=154))return false;
    if(!Playing(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
    const auto shot=*d;auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b),epoch=uint64_t(GetNativeContext(b)->epoch);
    const auto uid=b->mProjectiles.DataArrayGetID(p),zuid=z?b->mZombies.DataArrayGetID(z):0;const auto*zd=GetNativeSourceZombieData(z);const auto token=zd?zd->instanceToken:0;
    const bool pending=zd&&zd->beforeDying;const int64_t hp=zd?zd->health:0;const int row=z?z->mRow:p->mRow;
    const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;const int order=p->mRenderOrder;
    const auto same=[&](){const auto*c=app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial?GetNativeContext(b):nullptr;return c&&c->epoch==epoch;};
    const auto projectile=[&](){auto*q=same()?b->mProjectiles.DataArrayTryToGet(uid):nullptr;return q&&!q->mDead?q:nullptr;};
    const auto target=[&](){auto*q=same()?b->mZombies.DataArrayTryToGet(zuid):nullptr;const auto*a=GetNativeSourceZombieData(q);return q&&a&&a->instanceToken==token?q:nullptr;};
    if(z&&(!zd||!CanApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false)))return true;
    if(z){if(shot.kind==154)(void)ApplyNativeSourceFireZombieDamage41(p,z,true);else (void)ApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false);}
    if(!same())return true;z=target();
    if(shot.kind==153){
        FusionSource41ImpactSoundPlan sound;FusionSource41ArmorFacts facts;const auto*a=GetNativeSourceZombieData(z);
        if(z&&a&&QueryNativeSource41ArmorFacts(z,facts)&&TryPlanGarlic177ImpactSound41(a->kind,facts,sound))for(uint8_t i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(app,uint16_t(sound.first[i]+Sexy::Rand(sound.count[i])),.5f,1);
        else if(!z)LawnNet::NetPlaySourceSound284(app,uint16_t(Sexy::Rand(3)),.5f,1);
    }
    if(shot.kind==154&&!z){LawnNet::NetPlaySourceSound284(app,uint16_t(Sexy::Rand(3)),.5f,1);app->AddTodParticle(x,y,order+1,PARTICLE_FIREBALL_DEATH);LawnNet::NetBroadcastParticle(app,x,y,order+1,PARTICLE_FIREBALL_DEATH);}
    if(auto*q=projectile())q->Die();if(!same())return true;
    if(shot.kind==153){app->AddTodParticle(x,y,order+1,zuid?PARTICLE_MIND_CONTROL:PARTICLE_PEA_SPLAT);LawnNet::NetBroadcastParticle(app,x,y,order+1,zuid?PARTICLE_MIND_CONTROL:PARTICLE_PEA_SPLAT);}
    z=target();zd=GetNativeSourceZombieData(z);
    // Exact beforeDying0x14D transition OR body health crossing zero; MC is unrelated.
    if(z&&zd&&((!pending&&zd->beforeDying)||(hp>0&&zd->health<=0&&!zd->beforeDying))){
        float zx=0,zy=0;if(z->GetShadowCenter(zx,zy)&&!b->IsPoolSquare(b->PixelToGridX(int(zx),int(zy)),row)){
            NativeSourceZombieSpawnRequest request;request.kind=100;request.row=row;request.positioned=request.friendly=true;request.shadowX=zx;
            if(auto*born=SpawnNativeSourceZombie(b,request))(void)SetNativeSourceHypnoPea41(born,true);
            if(same()){app->AddTodParticle(zx,zy-float(.5*GetNativeFusionPixelsY(b)),order+1,PARTICLE_MIND_CONTROL);LawnNet::NetBroadcastParticle(app,zx,zy-float(.5*GetNativeFusionPixelsY(b)),order+1,PARTICLE_MIND_CONTROL);}
        }}
    return true;
}

namespace {
bool SourcePuffLoveImpact41(Projectile*p,Zombie*primary,bool directLand=false)
{
    const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->kind!=14)return false;
    if(!Playing(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
    const auto shot=*d;auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto uid=b->mProjectiles.DataArrayGetID(p);const auto epoch=GetNativeContext(b)->epoch;const auto net=p->mNetId;
    const auto current=[&](){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return static_cast<Projectile*>(nullptr);auto*q=b->mProjectiles.DataArrayTryToGet(uid);const auto*data=GetNativeProjectileData(q);return q&&!q->mDead&&q->mNetId==net&&data&&data->sourceRevision41&&data->kind==14?q:nullptr;};
    const int row=primary?primary->mRow:p->mRow;std::vector<uint32_t> ids;Zombie*z=nullptr;
    while(b->IterateZombies(z)){
        const auto*a=GetNativeSourceZombieData(z);const int status=GetNativeFusionZombieStatus(z);
        if(z->mDead||!a||a->collisionLayer41!=MiasmaSourceLayer41::Zombie||status==44||!FusionPuffLove269CanSplash(status,z->mRow-row,z->mMindControlled,false)||!NativeSourceProjectileCircle41Touches(p,z,1.5f))continue;
        if(!CanApplyNativeSourceProjectileDamage41(p,z,1,shot.damage,shot.sourceFromType41,false))return true;ids.push_back(b->mZombies.DataArrayGetID(z));
    }
    FusionSource41ImpactSoundPlan sound;FusionSource41ArmorFacts facts;const auto*pd=GetNativeSourceZombieData(primary);
    if(!primary){sound.groups=1;sound.first[0]=0;sound.count[0]=3;}
    else if(!pd||!QueryNativeSource41ArmorFacts(primary,facts)||!TryPlanGarlic177ImpactSound41(pd->kind,facts,sound))sound.groups=0;
    for(uint8_t i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(app,uint16_t(sound.first[i]+Sexy::Rand(sound.count[i])),.5f,1);
    const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;
    if(!directLand){app->AddTodParticle(x,y,p->mRenderOrder+1,PARTICLE_MIND_CONTROL);LawnNet::NetBroadcastParticle(app,x,y,p->mRenderOrder+1,PARTICLE_MIND_CONTROL);} // Direct virtual Land retains exact pure CreateParticle22 as deferred.
    for(auto zid:ids){if(!(p=current()))return true;z=b->mZombies.DataArrayTryToGet(zid);const auto*a=GetNativeSourceZombieData(z);if(!z||z->mDead||!a)continue;const auto token=a->instanceToken;
        (void)ApplyNativeSourceProjectileDamage41(p,z,1,shot.damage,shot.sourceFromType41,false);if(!(p=current()))return true;z=b->mZombies.DataArrayTryToGet(zid);a=GetNativeSourceZombieData(z);if(!z||(!directLand&&z->mDead)||!a||a->instanceToken!=token)continue;
        const float maximum=float(int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth);
        if(!directLand&&maximum<=0)continue;float ratio=(float(int64_t(a->health)+int64_t(z->mHelmHealth)))/maximum;
        if(ratio<0)ratio=0;if(ratio>1)ratio=1;float chance=1.f-std::sqrt(ratio/.6f);if(chance>.25f)chance=.25f;
        // Actual source consumes one Random.Range even when chance is negative.
        if(RandRangeFloat(0,1)<chance){if(!directLand)z->StopEating();z->StartMindControlled();}
    }
    if(auto*q=current())q->Die();return true;
}
}
bool CanInvokeNativeSourcePuffLoveLand41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return p&&d&&d->sourceRevision41&&d->kind==14&&!p->mDead&&Playing(p)&&NativeSourceDamage41WorldSupported(p->mBoard)&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType)&&LawnNet::NetSourceSound284Ready(p->mApp,0)&&LawnNet::NetSourceSound284Ready(p->mApp,1)&&LawnNet::NetSourceSound284Ready(p->mApp,2);}
bool InvokeNativeSourcePuffLoveLand41(Projectile*p)
{if(!CanInvokeNativeSourcePuffLoveLand41(p))return false;return SourcePuffLoveImpact41(p,nullptr,true);}
bool ApplyNativeHypno269ProjectileImpact(Projectile* p,Zombie* primary)
{
    if(SourcePuffLoveImpact41(p,primary))return true;
    if(SourceHypnoPea41Impact(p,primary))return true;
    if(!IsNativeHypno269Projectile(p))return false;if(!Playing(p)||p->mDead)return true;
    if(primary&&!NativeHypno269ProjectileCanHit(p,primary))return true;
    HitSound(p,primary);
    const auto data=*GetNativeProjectileData(p);auto* b=p->mBoard;std::vector<ZombieID> targets;
    const double px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(b),x=(p->mPosX+20)/px,y=(p->mPosY+p->mPosZ+20)/py;
    Zombie* z=nullptr;while(b->IterateZombies(z))
    {
        if(!Target(z)||!FusionPuffLove269CanSplash(GetNativeFusionZombieStatus(z),z->mRow-p->mRow,z->mMindControlled,NativeWater268ZombieCaptured(z)))continue;
        const auto rect=z->GetZombieRect();
        if(FusionPuffLove269CircleTouchesRect(x,y,rect.mX/px,rect.mY/py,rect.mWidth/px,rect.mHeight/py))targets.push_back(b->ZombieGetID(z));
    }
    for(auto id:targets)if(auto* target=b->ZombieTryToGet(id))
    {
        target->TakeDamage(data.damage,0U);float threshold=0;
        const bool attempt=TryGetFusionPuffLove269Threshold(GetNativeFusionZombieHealth(target),target->mHelmHealth,
            target->mBodyMaxHealth,target->mHelmMaxHealth,HasNativeHypno269ProjectileUltimate(p,18),threshold);
        const float draw=attempt?RandRangeFloat(0,1):-1;
        if(attempt&&draw>=threshold&&!target->mDead){target->StopEating();target->StartMindControlled();target->TrySpawnLevelAward();}
        LawnNet::NetTrace("Fusion Hypno269 area projectile=%u target=%u damage=%d body=%d helm=%d threshold=%.9g draw=%.9g mc=%d tick=%d",
            p->mNetId,target->mNetId,data.damage,target->mBodyHealth,target->mHelmHealth,threshold,draw,target->mMindControlled?1:0,b->mMainCounter);
    }
    p->Die();return true;
}
bool HandleNativeHypno269ProjectileCollision(Projectile* p)
{
    if(!IsNativeHypno269Projectile(p))return false;if(!Playing(p)||p->mDead)return true;
    Sexy::Rect rect;if(!GetNativeHypno269ProjectileRect(p,rect))return true;
    Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))
        if(NativeHypno269ProjectileCanHit(p,z)&&rect.Intersects(z->GetZombieRect())){ApplyNativeHypno269ProjectileImpact(p,z);break;}
    return true;
}
#include "FusionNativeHypnoBite41.inc"

}
