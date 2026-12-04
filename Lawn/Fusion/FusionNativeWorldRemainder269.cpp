#include "FusionNativeAdventure273.h"
#include "../MessageWidget.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeDayZombie273.h"
#include "FusionNativeVector219_41.h"
#include "FusionNativeAbyssSword300_41.h"
#include "FusionNativeIFVBlover961_41.h"
#include "FusionNativeUltimateStar909_41.h"
#include "FusionNativeCattailLour926_41.h"
#include "FusionNativeDefender.h"
#include "FusionNativeSolarLunar41.h"
#include "FusionNativeSquashPumpkin1202_41.h"
#include "FusionSourceSquashPumpkin1202_41Rules.h"
#include "FusionNativeFinish363.h"
#include "FusionNativeSquashRemainder41.h"
#include "FusionNativeMagnetSquashNut5008_41.h"
#include "FusionNativeGoldSquashShadow41.h"
#include "FusionSourceSquash41Rules.h"
#include "FusionShulk268Rules.h"
#include "FusionNativeCold.h"
#include "FusionNativeFireOcean41.h"
#include "FusionNativeUltimateExplodeCannon953_41.h"
#include "FusionNativeSubMelon41.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativeButter.h"
#include "FusionNativeLittleSquash41.h"
#include "FusionNativeKinematics41.h"
#include "FusionPlantAttack41Timeline.h"
#include "FusionNativeGeneratedLobber41.h"
#include "FusionNativeLoonNut41.h"
#include "FusionGeneratedKernel41Rules.h"
#include "FusionNativeProducer.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativeSourceClock313.h"
#include "FusionSourceMine41Geometry.generated.h"
#include "FusionAnimation.h"
#include "FusionNativeIceSword14341.h"
#include "FusionNativePoison.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativeProjection313.h"
#include "FusionNativeExtendedZombie313Bridge.h"
#include "FusionSourceSniper41Rules.h"
#include "FusionSourceZombieBaseStatus41.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeEffects269.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeLobber.h"
#include "FusionNativePortal41.h"
#include "FusionNativeZombies.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativeSummonPlants269.h"
#include "FusionNativeTravelConsumers369.h"
#include "FusionNativeWorldRemainder269.h"
#include "FusionNativeWire.h"
#include "FusionNativePlacement.h"
#include "FusionNative.h"
#include "FusionNativeVisual.h"
#include "FusionNativeStar269.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeWater268.h"
#include "FusionFireActionBatchRules.h"
#include "FusionMiasmaCollision41.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionBasePlantRules.h"
#include "FusionRecipientShooterRules.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../Sexy.TodLib/TodFoley.h"
#include <algorithm>
#include <cmath>
#include <limits>
namespace LawnFusion
{
namespace
{
constexpr float pi=3.14159265358979323846f;
bool Host(const Board* b)
{return b&&b->mApp&&b->mApp->mBoard==b&&!b->mApp->NetIsClient()&&IsNativeFusionBoard(b)&&GetNativeContext(b)&&!GetNativeContext(b)->adventureTeardown;}
bool Host(const GameObject* p)
{return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mNetGhost&&!p->mApp->NetIsClient()&&IsNativeFusionBoard(p->mBoard);}
bool Playing(const GameObject* p)
{return Host(p)&&!p->mBoard->mPaused&&CanApplyNativeFusionGameplay(p->mBoard);}
bool Live(const Plant* p){return p&&!p->mDead&&p->mIsOnBoard&&p->mPlantHealth>0;}
bool Live(Zombie* z)
{return z&&!z->mDead&&!z->IsDeadOrDying()&&GetNativeFusionZombieHealth(z)>0&&!NativeWater268ZombieCaptured(z);}
NativeWorldRemainder269Reference Ref(const Plant* p)
{const auto* d=GetNativePlantData(p);return d?NativeWorldRemainder269Reference{p->mNetId,d->instanceToken}:NativeWorldRemainder269Reference{};}
Plant* Resolve(Board* b,NativeWorldRemainder269Reference ref)
{if(!ref.id||!ref.token)return nullptr;Plant* p=nullptr;while(b->IteratePlants(p))if(Live(p)&&p->mNetId==ref.id&&Ref(p).token==ref.token)return p;return nullptr;}
int Count(Board* b,uint16_t kind)
{int count=0;Plant* p=nullptr;while(b->IteratePlants(p)){const auto* d=GetNativePlantData(p);if(Live(p)&&d&&d->kind==kind)++count;}return count;}
void SummonPose(Board* b,uint16_t kind)
{Plant* p=nullptr;while(b->IteratePlants(p)){const auto* d=GetNativePlantData(p);if(Live(p)&&d&&d->kind==kind)p->mDoSpecialCountdown=253;}}
void Position(Projectile* p,float x,float y)
{const float dy=y-p->mPosY-p->mPosZ-20;p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=0;p->mX=int(p->mPosX);p->mY=int(p->mPosY);p->mShadowY+=dy;}
float BoardY(Board* b,float sourceY)
{return float(b->GridToPixelY(0,0)+50+(2.3-sourceY)*GetNativeFusionPixelsY(b));}
float BoardX(Board* b,float sourceX)
{return float(b->GetCellCenterX(0,0)+(sourceX+4.8)*kFusionBasePixelsX);}
bool Acquire(Plant* p)
{
    const auto kind=GetNativePlantData(p)->kind;Zombie* z=nullptr;float x=0,y=0;
    if(!p->GetShadowCenter(x,y))return false;
    if(kind==926)while(p->mBoard->IterateZombies(z))
    {
        float zx=0,zy=0;const float vision=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
        if(!Live(z)||!z->GetShadowCenter(zx,zy)||zx>=vision)continue;
        if(FusionWorldRemainder269CattailTarget(GetNativeFusionZombieStatus(z),z->mMindControlled,true))return true;
    }
    if(kind==909)for(size_t ray=0;ray<5;++ray)
    {
        z=nullptr;while(p->mBoard->IterateZombies(z))
        {
            if(!Live(z)||!FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,z->IsDeadOrDying()))continue;
            const auto r=z->GetZombieRect();double distance=0;
            if(TryGetFusionStarAcquisitionDistance(ray,z->mRow==p->mRow,x,y-.3*GetNativeFusionPixelsY(p->mBoard),{double(r.mX),double(r.mY),double(r.mWidth),double(r.mHeight)},distance))return true;
        }
    }
    return false;
}
Projectile* Emit(Board* b,int row,float x,float y,uint16_t kind,uint8_t way,int damage,float vx,float vy,NativeWorldRemainder269Reference owner={},uint8_t special=0)
{
    if(!EnsureNativeProjectileVisuals(b,kind)||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return nullptr;
    auto* q=b->AddProjectile(int(x-20),int(y-20),0,row,kind==91?PROJECTILE_SPIKE:PROJECTILE_STAR);if(!q)return nullptr;
    q->mProjectileType=kind==91?PROJECTILE_SPIKE:PROJECTILE_STAR;
    q->mMotionType=way==6?MOTION_HOMING:kind==91?MOTION_STRAIGHT:MOTION_STAR;
    Position(q,x,y);q->mShadowY=y;q->mVelX=vx;q->mVelY=vy;q->mVelZ=q->mAccZ=0;
    q->mRotation=float(std::atan2(-vy/GetNativeFusionPixelsY(b),vx/kFusionBasePixelsX));q->mRotationSpeed=0;
    NativeProjectileData data;data.kind=kind;data.damage=damage;data.specialType=way;data.effectVariant=special;
    if(!AttachNativeProjectile(b,q,data)){q->Die();return nullptr;}
    if(kind==91)
    {auto* s=EditNativeWorldRemainder269ShotState(q,true);if(!s){q->Die();return nullptr;}*s={owner,0};}
    return q;
}
bool EmitParent(Plant* p)
{
    const auto* d=GetNativePlantData(p);float x=0,y=0;
    if(d->kind==926)
    {
        if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
        const int damage=FusionFindPlant(926)->damage*(HasNativeWorldRemainder269Trait(p->mBoard,NativeWorldRemainder269Trait::Advanced34)?5:1);
        return Emit(p->mBoard,p->mRow,x,y,91,6,damage,float(.06*kFusionBasePixelsX),0,Ref(p))!=nullptr;
    }
    int damage=0;
    if(!TryGetFusionWorldRemainder269StarDamage(FusionFindPlant(909)->damage,GetNativeFireLightLevel(p),GetNativeStar269MagnetCount(p),HasNativeWorldRemainder269Trait(p->mBoard,NativeWorldRemainder269Trait::Ultimate9),damage))return false;
    bool emitted=false;
    for(size_t index=0;index<5;++index)
    {
        char node[]="Shoot1";node[5]=char('1'+index);FusionRecipientEmissionSpec ray;
        if(!GetNativeSourcePlantNodePoint(p,node,x,y)||!TryGetFusionRecipientEmission(23,index,ray))continue;
        emitted=Emit(p->mBoard,p->mRow,x,y,49,uint8_t(ray.sourceMovingWay),damage,float(ray.velocityX),float(ray.velocityY/kFusionBasePixelsY*GetNativeFusionPixelsY(p->mBoard)))||emitted;
    }
    return emitted;
}
bool Rings(Projectile* p,const NativeWorldRemainder269AuxState& s)
{
    const uint16_t kind=s.type==1?48:(s.type==2||s.type==5)?49:39;
    const int damage=(s.type==5?200:s.type==2?100:s.type==1?60:20)*(s.sun&&!FusionUsesSource41Plant(934)?2:1);
    const float x=p->mPosX+20,y=p->mPosY+20;
    bool complete=true;
    for(int ring=1;ring<=5;++ring)for(int direction=0;direction<36;++direction)
    {
        const float angle=float(direction)*pi/18,radius=float(ring)*.5f;
        auto* q=Emit(p->mBoard,2,x+std::cos(angle)*radius*float(kFusionBasePixelsX),y-std::sin(angle)*radius*float(GetNativeFusionPixelsY(p->mBoard)),kind,2,damage,float(std::cos(angle)*.06*kFusionBasePixelsX),float(-std::sin(angle)*.06*GetNativeFusionPixelsY(p->mBoard)),{},s.type==1?4:0);
        if(!q)complete=false;
    }
    return complete;
}
bool ImpactSourceSniperMeteorite41(Projectile* p,NativeWorldRemainder269AuxState& state)
{
 if(!state.sourceSniperMeteorite41)return false;
 if(state.impacted)return true;state.impacted=true;const auto shot=state;
 auto*b=p->mBoard;auto*app=p->mApp;const uint64_t serial=GetNativeContextLifetimeSerial41(b);const uint32_t uid=b->mProjectiles.DataArrayGetID(p),epoch=GetNativeContext(b)->epoch;
 const auto same=[&](){const auto*c=app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial?GetNativeContext(b):nullptr;return c&&c->epoch==epoch;};
 const auto carrier=[&]()->Projectile*{if(!same())return nullptr;auto*q=b->mProjectiles.DataArrayTryToGet(uid);return q&&!q->mDead?q:nullptr;};
 const float x=p->mPosX+20,y=p->mPosY+20;const int row=p->mRow,amount=shot.parentDamage*18;
 if(shot.sun)(void)EmitNativeWorldRemainder269MeteoriteSun(b,x,y,10);if(!carrier())return true;std::vector<uint32_t> targets;Zombie*z=nullptr;
 while(b->IterateZombies(z)){
  if(z->mDead||z->mMindControlled||GetNativeFusionZombieStatus(z)==1)continue;
  std::array<MiasmaPoint41,8> polygon{};uint8_t count=0;bool active=false,hit=false;
  if(!QueryNativeMiasmaRootCollider41(z,polygon,count,active)||!active)continue;
  for(unsigned i=0;i<count;++i){polygon[i].x=float((polygon[i].x-x)/kFusionBasePixelsX);polygon[i].y=float((polygon[i].y-y)/GetNativeFusionPixelsY(b));}
  if(TryMiasmaCirclePolygon41(0,0,5,{polygon.data(),count},hit)&&hit){if(!CanApplyNativeSourceTypedDamage41(z,10,amount,shot.sourceMeteoriteFromType41,false))return true;targets.push_back(b->mZombies.DataArrayGetID(z));}
 }
 for(auto target:targets){if(!carrier())return true;z=b->mZombies.DataArrayTryToGet(target);if(z&&!z->mDead)(void)ApplyNativeSourceTypedDamage41(z,10,amount,shot.sourceMeteoriteFromType41,false);}
 if(!carrier())return true;(void)CreateNativeWorldRemainder269ImpactEffect(b,49,x,y,row);
 if(!carrier())return true;LawnNet::NetPlaySourceSound284(app,41,1.f,1.f);
 // Actual native CreateStars49FE00..4A00C7: 5x36, radii .5..2.5, angles
 // 0..350 step10, row2, supplied kind39/way5, Nullable damage and fromType.
 for(int ring=1;ring<=5;++ring)for(int direction=0;direction<36;++direction){
  if(!carrier())return true;const float angle=float(direction*10)*.01745329238474369f,radius=float(ring)*.5f;
  const float sx=x+std::cos(angle)*radius*float(kFusionBasePixelsX),sy=y-std::sin(angle)*radius*float(GetNativeFusionPixelsY(b));
  auto*q=b->AddProjectile(int(sx-20),int(sy-20),0,2,PROJECTILE_STAR);if(!q)continue;
  q->mProjectileType=PROJECTILE_STAR;q->mMotionType=MOTION_STAR;Position(q,sx,sy);q->mShadowY=sy;q->mVelX=float(std::cos(angle)*.06*kFusionBasePixelsX);q->mVelY=float(-std::sin(angle)*.06*GetNativeFusionPixelsY(b));q->mVelZ=q->mAccZ=0;q->mRotation=angle;q->mRotationSpeed=0;
  NativeProjectileData data;data.kind=39;data.damage=shot.parentDamage;data.specialType=2;
  if(!PrepareNativeProjectileSource41(data,shot.sourceMeteoriteFromType41,5,q->mProjectileAge)||!AttachNativeProjectile(b,q,data)||!NativeStar269ProjectileCreated(q))q->Die();
 }
 if(auto*q=carrier())q->Die();return true;
}
bool ImpactSourceDoomMeteorite41(Projectile*,NativeWorldRemainder269AuxState&);
bool ImpactSourceUltimateMeteorite909_41(Projectile*,NativeWorldRemainder269AuxState&);
bool ImpactSourceSuperStarMeteorite41(Projectile*,NativeWorldRemainder269AuxState&);
void Impact(Projectile* p,NativeWorldRemainder269AuxState& s)
{
    if(ImpactSourceUltimateMeteorite909_41(p,s))return;
    if(ImpactSourceDoomMeteorite41(p,s))return;
    if(ImpactSourceSuperStarMeteorite41(p,s))return;
    if(ImpactSourceSniperMeteorite41(p,s))return;
    if(s.impacted)return;s.impacted=true; // Set before callbacks which can retire actors.
    const auto snapshot=s;const float x=p->mPosX+20,y=p->mPosY+20;
    const int stars=Count(p->mBoard,909)+Count(p->mBoard,920),solar=Count(p->mBoard,934);
    double amount=1800+(HasNativeWorldRemainder269Trait(p->mBoard,NativeWorldRemainder269Trait::Advanced19)?300.*stars:0);
    if(s.type==5)amount=(1+.2*solar)*(amount+1800.*stars);
    if(amount>(std::numeric_limits<int>::max)()){p->Die();return;}
    Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))
    {
        if(!Live(z)||z->mMindControlled||GetNativeFusionZombieStatus(z)==1)continue;
        const auto rect=z->GetZombieRect();const double ratio=kFusionBasePixelsY/GetNativeFusionPixelsY(p->mBoard);
        if(s.type==5||FusionFireCircleTouchesRect(x,y,11,rect.mX,y+(rect.mY-y)*ratio,rect.mWidth,rect.mHeight*ratio))ApplyNativeSourceExplosionDamage(z,int(amount));
    }
    const uint16_t effect=snapshot.type==2?51:snapshot.type==5?98:49;
    (void)CreateNativeWorldRemainder269ImpactEffect(p->mBoard,effect,x,y,p->mRow);
    // Source sun births are real native coins; values/canonical sourceItem0 are
    // attached by the common source-sun adapter (Root callback below).
    if(snapshot.type==5||snapshot.sun)EmitNativeWorldRemainder269MeteoriteSun(p->mBoard,x,y,snapshot.type==5?50:10);
    p->mApp->PlayFoley(FOLEY_CHERRYBOMB);
    (void)Rings(p,snapshot);p->Die();
}
}
#include "FusionSourceDoomMeteorite41.inc"
#include "FusionSourceSuperStarMeteorite41.inc"
#include "FusionSourceUltimateMeteorite909_41.inc"
bool IsNativeWorldRemainder269Plant(const Plant* p)
{const auto* d=GetNativePlantData(p);return d&&IsNativeFusionBoard(p->mBoard)&&((d->kind==909&&!FusionUsesSource41Plant(909))||(d->kind==926&&!FusionUsesSource41Plant(926))||d->kind==918);}
bool InitializeNativeWorldRemainder269Plant(Plant* p)
{
    if(!IsNativeWorldRemainder269Plant(p))return false;if(!Host(p))return true;
    auto* d=GetNativePlantData(p);p->mState=STATE_NOTREADY;p->mStateCountdown=p->mDoSpecialCountdown=p->mShootingCounter=0;d->shootSeconds=-1;d->idleSeconds=0;
    if(d->kind==918){d->animationSpeed=RandRangeFloat(.9f,1.1f);p->mLaunchCounter=0;return true;}
    return InitializeNativeShooterTiming(p,*FindFusionWorldRemainder269Timing(d->kind),false);
}
bool UpdateNativeWorldRemainder269Plant(Plant* p)
{
    if(!IsNativeWorldRemainder269Plant(p))return false;if(!Playing(p)||p->mDead)return true;auto* d=GetNativePlantData(p);
    if(d->kind==918)return true;
    if(AdvanceNativeSourceAttackCounter41(p)<=0)
    {
        const auto* timing=FindFusionWorldRemainder269Timing(d->kind);
        if(d->kind==909)p->mLaunchCounter=HasNativeWorldRemainder269Trait(p->mBoard,NativeWorldRemainder269Trait::Ultimate8)||NativeWorldRemainder269ShootingBoard(p->mBoard)?50:150;
        else ResetNativeShooterLaunchCounter(p,*timing);
        if(d->shootSeconds<0&&Acquire(p))BeginNativeShooterShot(p,*timing);
    }
    return true;
}
void UpdateNativeWorldRemainder269PlantPhase(Plant* p)
{if(IsNativeWorldRemainder269Plant(p)&&Playing(p)&&!p->mDead){auto* d=GetNativePlantData(p);const auto* t=FindFusionWorldRemainder269Timing(d->kind);if(t)UpdateNativeShooterPhase(p,*t);else d->idleSeconds+=.01f;d->pendingProductionTicks=d->kind==909?p->mDoSpecialCountdown:0;}}
bool DispatchNativeWorldRemainder269Shot(Plant* p)
{
    if(!IsNativeWorldRemainder269Plant(p))return false;if(!Playing(p)||p->mDead)return true;
    const auto* t=FindFusionWorldRemainder269Timing(GetNativePlantData(p)->kind);if(!t)return true;
    int initial=0;if(TryGetFusionShooterShotCounter(*t,GetNativePlantData(p)->animationSpeed,initial)&&p->mShootingCounter>0&&p->mShootingCounter<=initial)
        GetNativePlantData(p)->shootSeconds=(initial-p->mShootingCounter)*.01f;
    int events=0;if(TryGetFusionShooterEventsAtCounter(*t,GetNativePlantData(p)->animationSpeed,p->mShootingCounter,events))
        while(events-->0)if(EmitParent(p)){(void)RandRangeInt(3,4);p->mApp->PlayFoley(FOLEY_THROW);}
    return true;
}
bool GetNativeWorldRemainder269VisualPose(const Plant* p,const char*& base,float& seconds,const char*& additive,float& additiveSeconds)
{
    if(!IsNativeWorldRemainder269Plant(p))return false;const auto* d=GetNativePlantData(p);
    base=d->shootSeconds<0?"idle":"shoot";seconds=d->shootSeconds<0?d->idleSeconds:d->shootSeconds;additive=nullptr;additiveSeconds=0;
    GetNativeWorldRemainder269SummonPose(p,additive,additiveSeconds);
    return true;
}
bool GetNativeWorldRemainder269SummonPose(const Plant* p,const char*& state,float& seconds)
{
    const auto* d=GetNativePlantData(p);if(!d||(d->kind!=909&&d->kind!=1104)||p->mDoSpecialCountdown<=0||p->mDoSpecialCountdown>253)return false;
    state="summon";seconds=(253-p->mDoSpecialCountdown)*.01f;return true;
}
bool InitializeNativeWorldRemainder269Board(Board* b)
{
    if(!b||!b->mApp||b->mApp->NetIsClient()||!IsNativeFusionBoard(b))return false;
    auto* s=EditNativeWorldRemainder269BoardState(b,true);if(!s)return false;if(s->initialized)return true;
    *s={};s->initialized=true;s->passiveDeadline=b->mMainCounter+5000;s->activeDeadline=b->mMainCounter;s->ultimateDeadline=b->mMainCounter+1500;return true;
}
void UpdateNativeWorldRemainder269Board(Board* b)
{
    UpdateNativeSourceSolarLunarBoard41(b);
    PruneNativeSourcePortalCornHoleContacts41(b);
    if(!b||!b->mApp||b->mApp->NetIsClient()||b->mPaused||!IsNativeFusionBoard(b)||!CanApplyNativeFusionGameplay(b))return;
    if(!InitializeNativeWorldRemainder269Board(b))return;auto* s=EditNativeWorldRemainder269BoardState(b);const int now=b->mMainCounter;
    if(HasNativeWorldRemainder269Trait(b,NativeWorldRemainder269Trait::Advanced19))
    {if(s->passiveDeadline>now)--s->passiveDeadline;if(s->activeDeadline>now)--s->activeDeadline;if(s->ultimateDeadline>now)--s->ultimateDeadline;}
    if(HasNativeWorldRemainder269Trait(b,NativeWorldRemainder269Trait::Debuff19))
    {if(s->passiveDeadline>now)--s->passiveDeadline;if(s->activeDeadline>now)--s->activeDeadline;if(s->ultimateDeadline>now)--s->ultimateDeadline;}
    if(now>=s->passiveDeadline)
    {const int count=Count(b,1104);s->passiveDeadline=now+int(FusionWorldRemainder269PassiveSeconds(count)*100);if(count){SummonPose(b,1104);s->pending.push_back({now+50,0});}}
    if(now>=s->ultimateDeadline)
    {s->ultimateDeadline=now+1500;
     if(FusionUsesSource41Plant(909)&&NativeSourceStar41WorldSupported(b)){
      // Actual PassiveUltimateMeteorite47BC80 visits PlantList in order;
      // every live909 receives its own summon trigger. Ordinary skin0.
      std::vector<NativePlant41Key>plants;bool found=false;
      if(CaptureNativeSourcePlantListOrder41(b,plants))for(const auto&key:plants)if(key.kind==909){NativePlant41Facts facts;
       auto*p=TryReadNativePlant41(key,facts)&&!facts.dead?b->mPlants.DataArrayTryToGet(key.fullUid):nullptr;
       if(p){(void)TriggerNativeSourceUltimateStar909Summon41(p);found=true;}}
      if(found){s=EditNativeWorldRemainder269BoardState(b);s->pending.push_back({now+50,2});LawnNet::NetPlaySourceSound284(b->mApp,83,.5f,1.f);}
     }else if(Count(b,909)){SummonPose(b,909);const bool special=HasNativeWorldRemainder269Trait(b,NativeWorldRemainder269Trait::Advanced45)&&Count(b,909)+Count(b,920)>9&&Count(b,934)>9;s->pending.push_back({now+50,uint8_t(special?5:2)});}}
    for(size_t i=0;i<s->pending.size();)
    {const auto pending=s->pending[i];if(pending.deadline<=now&&CreateNativeWorldRemainder269Meteorite(b,pending.type)){s=EditNativeWorldRemainder269BoardState(b);s->pending.erase(s->pending.begin()+i);}else ++i;}
}
bool ActivateNativeWorldRemainder269Meteorite(Board* b)
{
    if(!b||!b->mApp||b->mApp->NetIsClient()||b->mPaused||!CanApplyNativeFusionGameplay(b)||!InitializeNativeWorldRemainder269Board(b))return false;
    auto* s=EditNativeWorldRemainder269BoardState(b);if(b->mMainCounter<s->activeDeadline||!Count(b,1104)||!EnsureNativeWorldRemainder269Assets(b,NativeWorldRemainder269Family::Meteorite,1))return false;
    s->activeDeadline=b->mMainCounter+5000;s->pending.push_back({b->mMainCounter+50,1});SummonPose(b,1104);
    if(FusionUsesSource41Plant(1104))LawnNet::NetPlaySourceSound284(b->mApp,83,1.f,1.f);return true;
}
Projectile* CreateNativeWorldRemainder269Meteorite(Board* b,uint8_t type)
{
    bool sun=false;if(!b||!b->mApp||b->mApp->NetIsClient()||!IsNativeFusionBoard(b)||(type!=0&&type!=1&&type!=2&&type!=5)||!EnsureNativeWorldRemainder269Assets(b,NativeWorldRemainder269Family::Meteorite,type)||!QueryNativeWorldRemainder269Solar(b,sun))return nullptr;
    const int rows=GetNativeFusionRowCount(b);float minY=rows%2?float(b->GridToPixelY(0,rows/2)+50):float((b->GridToPixelY(0,rows/2-1)+b->GridToPixelY(0,rows/2))*.5+50);
    const bool ultimateSource=type==2&&FusionUsesSource41Plant(909)&&NativeSourceStar41WorldSupported(b);
    if((FusionUsesSource41Plant(1104)&&type<=1)||ultimateSource)minY-=.5f*float(GetNativeFusionPixelsY(b));
    auto* p=CreateNativeAuxiliary269Carrier(b,rows/2,BoardX(b,-5.7f),BoardY(b,9));if(!p)return nullptr;
    auto* s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
    *s={};s->family=NativeWorldRemainder269Family::Meteorite;s->instanceToken=b->mProjectiles.DataArrayGetID(p);s->targetY=minY;s->type=type;s->sun=sun;
    p->mVelX=float(.07*kFusionBasePixelsX);p->mVelY=0;p->mVelZ=p->mAccZ=0;p->mRotation=0;p->mRotationSpeed=-pi*.01f;
    if(ultimateSource)s->sourceMeteoriteFromType41=909; // Actual BigStar.fromType50 writer476E60.
    if((FusionUsesSource41Plant(1104)&&type<=1)||ultimateSource)LawnNet::NetPlaySourceSound284(b->mApp,95,1.f,1.f);return p;
}
bool CanCreateNativeSourceSniperMeteorite41(Board*b,int damage)
{
 bool solar=false;return b&&Host(b)&&damage>=0&&damage<=(std::numeric_limits<int>::max)()/18&&NativeSourceDamage41WorldSupported(b)&&
  b->mProjectiles.mSize<b->mProjectiles.mMaxSize&&LawnNet::NetSourceSound284Ready(b->mApp,41)&&EnsureNativeWorldRemainder269Assets(b,NativeWorldRemainder269Family::Meteorite,0)&&
  QueryNativeWorldRemainder269Solar(b,solar);
}
Projectile* CreateNativeSourceSniperMeteorite41(Board*b,int damage,int report)
{
 if(report!=1429||!CanCreateNativeSourceSniperMeteorite41(b,damage))return nullptr;
 auto*p=CreateNativeWorldRemainder269Meteorite(b,0);if(!p)return nullptr;
 auto*s=EditNativeWorldRemainder269AuxState(p);if(!s){p->Die();return nullptr;}
 s->sourceSniperMeteorite41=true;s->sourceMeteoriteFromType41=report;s->parentDamage=damage;return p;
}
bool SummonNativeWorldRemainder269LourFly(Plant* p)
{
    if(!Live(p)||!Playing(p)||GetNativePlantData(p)->kind!=926||!EnsureNativeWorldRemainder269Assets(p->mBoard,NativeWorldRemainder269Family::LourFly,0))return false;
    float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"FlyPos",x,y))return false;
    auto* q=CreateNativeAuxiliary269Carrier(p->mBoard,p->mRow,x,BoardY(p->mBoard,4));if(!q)return false;
    auto* s=EditNativeWorldRemainder269AuxState(q,true);if(!s){q->Die();return false;}
    *s={};s->family=NativeWorldRemainder269Family::LourFly;s->instanceToken=p->mBoard->mProjectiles.DataArrayGetID(q);s->parent=Ref(p);s->targetX=x;s->targetY=y;s->parentDamage=GetNativeTravelPlantAttack369(p,FusionFindPlant(926)->damage);return true;
}
namespace {
struct JumpWorld41 {
    Board*b;LawnApp*app;uint64_t serial;uint32_t epoch,uid;uint16_t netId;
    explicit JumpWorld41(Projectile*p):b(p->mBoard),app(p->mApp),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),
        uid(b->mProjectiles.DataArrayGetID(p)),netId(p->mNetId){}
    bool Same()const {return app&&app->mBoard==b&&serial==GetNativeContextLifetimeSerial41(b)&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch;}
    Projectile* Get()const {if(!Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeWorldRemainder269AuxState(p);
        return p&&!p->mDead&&p->mNetId==netId&&s&&s->family==NativeWorldRemainder269Family::JumpSun41?p:nullptr;}
};
Zombie* JumpTarget41(Board*b,const NativeWorldRemainder269Reference& ref)
{
    Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&z->mNetId==ref.id)
    {const auto*d=GetNativeSourceZombieData(z);return d&&d->instanceToken==ref.token?z:nullptr;}return nullptr;
}
void JumpSunCoin41(const JumpWorld41& key,float x,float y,bool isSmallSun)
{
    if(!key.Same())return;const int value=isSmallSun?15:25;
    auto*c=key.b->AddCoin(x-20,y-20,isSmallSun?COIN_SMALLSUN:COIN_SUN,COIN_MOTION_FROM_PLANT,SEED_NONE,value);
    if(key.Same()&&c)(void)AttachNativeCoinValue(key.b,c,value);
}
void EndJumpSun41(Projectile*p)
{
    auto*s=EditNativeWorldRemainder269AuxState(p);if(!s||s->impacted)return;
    const JumpWorld41 key(p);const float x=p->mPosX+20,y=p->mPosY+20;s->impacted=true;
    // ActualJumpSun.Die4BD910 destroys this generation then emitsSmallSun2.
    p->Die();if(key.Same())JumpSunCoin41(key,x,y,true);
}
bool UpdateJumpSun41(Projectile*p)
{
    if(!NativeSourceDamage41WorldSupported(p->mBoard))return true;
    const JumpWorld41 key(p);auto*s=EditNativeWorldRemainder269AuxState(p);if(!s||s->impacted)return true;
    Zombie*z=nullptr;
    // ActualSource destroys removed references; preserve the original sorted list.
    while(s->jumpCursor41<s->jumpTargets41.size()&&!(z=JumpTarget41(p->mBoard,s->jumpTargets41[s->jumpCursor41])))++s->jumpCursor41;
    if(!z){EndJumpSun41(p);return true;}
    float tx=0,ty=0;if(!GetNativeSourceZombie269NodePoint(z,"",tx,ty))return true;
    ty-=.5f*float(GetNativeFusionPixelsY(p->mBoard));
    const double px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(p->mBoard),dx=(tx-p->mPosX-20)/px,dy=(ty-p->mPosY-20)/py,d=std::hypot(dx,dy);
    const double step=s->jumpSpeed41*.01,part=d>step?step/d:1.;
    Position(p,float(p->mPosX+20+dx*part*px),float(p->mPosY+20+dy*part*py));
    const double left=std::hypot((tx-p->mPosX-20)/px,(ty-p->mPosY-20)/py);
    if(left>=.1)return true;
    const auto target=s->jumpTargets41[s->jumpCursor41];const bool friendly=z->mMindControlled;const int raw=friendly?s->parentDamage:s->parentDamage/2,row=z->mRow;
    if(!CanApplyNativeSourceTypedDamage41(z,4,raw,1326,false))return true;
    ++s->jumpCursor41;if(s->jumpLive41)--s->jumpLive41;
    const float x=p->mPosX+20,y=p->mPosY+20;const int order=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,1);
    ApplyNativeSourceTypedDamage41(z,4,raw,1326,false);
    if(!key.Same())return true;
    JumpSunCoin41(key,x,y,!friendly);if(!key.Same())return true;
    LawnNet::NetPlaySourceSound284(key.app,16,.5f,1.f);
    LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
    (void)SpawnNativeSourceEffect269(key.b,84,x,y,order,true);
    p=key.Get();if(!p)return true;s=EditNativeWorldRemainder269AuxState(p);
    if(!s->jumpLive41)EndJumpSun41(p);return true;
}
}
Projectile* CreateNativeSourceJumpSun41(Board*b,float x,float y,int row,int raw)
{
    if(!b||!b->mApp||b->mApp->NetIsClient()||b->mPaused||raw<0||!NativeSourceDamage41WorldSupported(b)||!FusionUsesSource41Plant(1326))return nullptr;
    std::vector<Zombie*> targets;Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&GetNativeSourceZombieData(z))targets.push_back(z);
    // ExactStart4BDA00 OrderByDescending(MindControl), stable within each group.
    std::stable_sort(targets.begin(),targets.end(),[](const Zombie*a,const Zombie*b){return int(a->mMindControlled)>int(b->mMindControlled);});
    if(targets.size()>65535)return nullptr;
    auto*p=CreateNativeAuxiliary269Carrier(b,row,x,y);if(!p)return nullptr;
    auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
    *s={};s->family=NativeWorldRemainder269Family::JumpSun41;s->instanceToken=b->mProjectiles.DataArrayGetID(p);s->parentDamage=raw;
    // ActualreferencedSmallSun.prefab305e2dec: serializedlive10/speed6 (ctor4 is overwritten).
    s->jumpLive41=10;s->jumpSpeed41=6.f;
    for(auto* target:targets){const auto*d=GetNativeSourceZombieData(target);s->jumpTargets41.push_back({target->mNetId,d->instanceToken});}
    return p;
}
bool IsNativeWorldRemainder269Aux(const Projectile* p)
{return p&&IsNativeFusionBoard(p->mBoard)&&GetNativeWorldRemainder269AuxState(p);}
bool MoveNativeWorldRemainder269GenericHoming(Projectile* p,float speed)
{
    if(!Playing(p)||speed<=0||!std::isfinite(speed))return false;
    auto acquire=[&]()
    {
        Zombie* best=nullptr;double nearest=0;const float limit=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
        for(int pass=0;pass<2&&!best;++pass)
        {
            Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))
            {
                const int status=GetNativeFusionZombieStatus(z);float zx=0,zy=0;
                if(!Live(z)||z->mMindControlled||status<0||!z->GetShadowCenter(zx,zy)||zx>=limit)continue;
                if(pass==0?status!=10:status==1||status==3||status==7||status==9||status==10||status==12||status==16||(status>=20&&status<=24))continue;
                const auto r=z->GetZombieRect();const double dx=(r.mX+r.mWidth*.5-p->mPosX-20)/kFusionBasePixelsX,dy=(r.mY+r.mHeight*.5-p->mPosY-p->mPosZ-20)/GetNativeFusionPixelsY(p->mBoard),distance=dx*dx+dy*dy;
                if(!best||distance<nearest){best=z;nearest=distance;}
            }
        }
        p->mTargetZombieID=best?p->mBoard->ZombieGetID(best):ZOMBIEID_NULL;
    };
    auto* z=p->mBoard->ZombieTryToGet(p->mTargetZombieID);
    if(!z||z->mDead)
    {
        acquire();p->mVelX=float(std::cos(p->mRotation)*speed*.01*kFusionBasePixelsX);p->mVelY=float(-std::sin(p->mRotation)*speed*.01*GetNativeFusionPixelsY(p->mBoard));
    }
    else
    {
        const int status=GetNativeFusionZombieStatus(z);
        if(!Live(z)||z->mMindControlled||status==1||status==7||status==12||status==16||(status>=21&&status<=24))acquire(); // Retain this tick's velocity.
        else
        {
            const auto r=z->GetZombieRect();const double dx=(r.mX+r.mWidth*.5-p->mPosX-20)/kFusionBasePixelsX,dy=-(r.mY+r.mHeight*.5-p->mPosY-p->mPosZ-20)/GetNativeFusionPixelsY(p->mBoard),length=std::hypot(dx,dy);
            if(length>1e-5){p->mVelX=float(dx/length*speed*.01*kFusionBasePixelsX);p->mVelY=float(-dy/length*speed*.01*GetNativeFusionPixelsY(p->mBoard));}
            else p->mVelX=p->mVelY=0;p->mRotation=float(std::atan2(dy,dx));
        }
    }
    Position(p,p->mPosX+20+p->mVelX,p->mPosY+p->mPosZ+20+p->mVelY);return true;
}
#include "FusionSourceNuclear41.inc"
#include "FusionSourceConnectPortal41.inc"
#include "FusionSourceWinterCloud41.inc"
#include "FusionSourceTentacle960_41.inc"
#include "FusionSourceFlyingDragon979_41.inc"
#include "FusionSourcePotatoSeed41.inc"
#include "FusionSourceLoonNut41.inc"
#include "FusionSourceLittleSquash41.inc"
#include "FusionSourceSubMelon41.inc"
#include "FusionSourceFireOcean41.inc"
#include "FusionSourceCannonExplodeSplat41.inc"
#include "FusionSourceSolarLunarWorld41.inc"
#include "FusionSourceCattailLour926World41.inc"
#include "FusionSourceGoldSquashShadow41.inc"
#include "FusionSourceBigSword300_41.inc"
#include "FusionSourceVector219_41.inc"
bool UpdateNativeWorldRemainder269Aux(Projectile* p)
{
    if(!IsNativeWorldRemainder269Aux(p))return false;if(!Playing(p)||p->mDead)return true;auto* s=EditNativeWorldRemainder269AuxState(p);s->ageTicks=p->mProjectileAge;
    if(s->family==NativeWorldRemainder269Family::UmbrellaSquashProjectile1495_41)return UpdateNativeSourceUmbrellaSquash1495Projectile41(p);
    if(s->family==NativeWorldRemainder269Family::MagnetSquashNutVisual5008_41)return UpdateNativeSourceMagnetNutVisual5008_41(p);
    if(s->family==NativeWorldRemainder269Family::Corner219_41)return true; // Actual empty Mono: no Bullet.Update/renderer/lifetime.
    if(s->family==NativeWorldRemainder269Family::BigSword300_41)return UpdateNativeSourceBigSword300_41(p);
    if(s->family==NativeWorldRemainder269Family::IFVWingman961_41)return UpdateNativeSourceIFVWingman961_41(p);
    if(s->family==NativeWorldRemainder269Family::CattailLourFly41)return UpdateNativeSourceCattailLourFly926_41(p);
    if(s->family==NativeWorldRemainder269Family::SolarLunar41)return UpdateNativeSourceSolarLunarAux41(p);
    if(s->family==NativeWorldRemainder269Family::CannonExplodeSplat41)return UpdateNativeSourceCannonExplodeSplat41(p);
    if(s->family==NativeWorldRemainder269Family::FireOcean41)return UpdateNativeSourceFireOcean41(p);
    if(s->family==NativeWorldRemainder269Family::GoldSquashShadow41)return UpdateNativeSourceGoldSquashShadow41(p);
    if(s->family==NativeWorldRemainder269Family::SubMelon41)return UpdateNativeSourceSubMelon41(p);
    if(s->family==NativeWorldRemainder269Family::LittleSquash41)return UpdateNativeSourceLittleSquash41(p);
    if(s->family==NativeWorldRemainder269Family::LoonNut41)return UpdateNativeSourceLoonNut41(p);
    if(s->family==NativeWorldRemainder269Family::PotatoSeed41)return UpdateNativeSourcePotatoSeed41(p);
    if(s->family==NativeWorldRemainder269Family::JumpSun41)return UpdateJumpSun41(p);
    if(s->family==NativeWorldRemainder269Family::Radiation41)return UpdateSourceRadiation41(p);
    if(s->family==NativeWorldRemainder269Family::ConnectPortal41)return UpdateSourceConnectPortal41(p);
    if(s->family==NativeWorldRemainder269Family::WinterCloud41)return UpdateSourceWinterCloud41(p);
    if(s->family==NativeWorldRemainder269Family::SquashResidue41)return UpdateNativeSourceSquashResidue41(p);
    if(s->family==NativeWorldRemainder269Family::LittleCabbageSquash41)return UpdateNativeSourceLittleCabbage41(p);
    if(s->family==NativeWorldRemainder269Family::PortalCornBlackHole41)return UpdateNativeSourcePortalCornHole41(p);
    if(s->family==NativeWorldRemainder269Family::FlyingDragon979_41)return UpdateNativeSourceFlyingDragon979_41(p);
    if(s->family==NativeWorldRemainder269Family::Tentacle960_41)return UpdateNativeSourceTentacle960_41(p);
    if(s->family==NativeWorldRemainder269Family::Meteorite)
    {
        if(s->impacted)return true;p->mVelY+=float(.00098*GetNativeFusionPixelsY(p->mBoard));Position(p,p->mPosX+20+p->mVelX,p->mPosY+20+p->mVelY);p->mRotation=std::fmod(p->mRotation-pi*.01f,2*pi);
        if(p->mPosY+20>s->targetY)Impact(p,*s);return true;
    }
    if(!s->ready)
    {
        const float x=p->mPosX+20,y=p->mPosY+20;const double distance=std::hypot((s->targetX-x)/kFusionBasePixelsX,(s->targetY-y)/GetNativeFusionPixelsY(p->mBoard));
        const float nx=x+(s->targetX-x)*.03f,ny=y+(s->targetY-y)*.03f;
        if(distance<.1)s->ready=true;Position(p,distance<.01||ny>s->targetY?s->targetX:nx,distance<.01||ny>s->targetY?s->targetY:ny);
        s->nextShotAge=p->mProjectileAge;return true;
    }
    if(p->mProjectileAge<=s->nextShotAge)return true;
    if(auto* owner=Resolve(p->mBoard,s->parent))s->parentDamage=FusionFindPlant(GetNativePlantData(owner)->kind)->damage;
    float x=0,y=0;if(!GetNativeWorldRemainder269AuxNodePoint(p,"Pos",x,y))return true;
    if(p->mBoard->mProjectiles.mMaxSize-p->mBoard->mProjectiles.mSize<3||!EnsureNativeProjectileVisuals(p->mBoard,91))return true;
    const auto reference=s->parent;const int damage=s->parentDamage*(HasNativeWorldRemainder269Trait(p->mBoard,NativeWorldRemainder269Trait::Advanced35)?3:1);
    auto* a=Emit(p->mBoard,p->mRow,x,y,91,0,damage,float(.06*kFusionBasePixelsX),0,reference);
    auto* b=Emit(p->mBoard,p->mRow,x,y,91,10,damage,float(-.01*kFusionBasePixelsX),float(-.01*GetNativeFusionPixelsY(p->mBoard)),reference);
    auto* c=Emit(p->mBoard,p->mRow,x,y,91,10,damage,float(-.01*kFusionBasePixelsX),float(.01*GetNativeFusionPixelsY(p->mBoard)),reference);
    s=EditNativeWorldRemainder269AuxState(p);s->nextShotAge=p->mProjectileAge+int(std::floor(RandRangeFloat(.95f,1.05f)*10));
    if(a&&b&&c)s->shots=uint8_t(s->shots+3);if(s->shots>59)p->Die();return true;
}
bool MoveNativeWorldRemainder269Source91(Projectile* p)
{
    if(NativeSourceCattailLour926Projectile41(p))return UpdateNativeSourceCattailLour926Projectile41(p);
    const auto* d=GetNativeProjectileData(p);if(!d||d->kind!=91)return false;if(!Playing(p)||p->mDead)return true;
    auto* s=EditNativeWorldRemainder269ShotState(p);if(!s)return true;
    const double py=GetNativeFusionPixelsY(p->mBoard),x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;
    // Source Bullet.MoveDieUpdate bounds, shared with the existing water/PuffLove adapters.
    if(x<p->mBoard->GetCellCenterX(0,0)-7.2*kFusionBasePixelsX||
       x>p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+3.85*kFusionBasePixelsX||
       y<p->mBoard->GridToPixelY(0,0)+50-4.2*py||
       y>p->mBoard->GridToPixelY(0,GetNativeFusionRowCount(p->mBoard)-1)+50+.6*py){p->Die();return true;}
    const bool homing=d->specialType==6;
    if(homing){if(!MoveNativeWorldRemainder269GenericHoming(p,5))return true;}
    else Position(p,p->mPosX+20+p->mVelX,p->mPosY+p->mPosZ+20+p->mVelY);
    s->ageTicks=p->mProjectileAge;
    if(d->specialType==10&&p->mProjectileAge>20)
    {GetNativeProjectileData(p)->specialType=0;p->mMotionType=MOTION_STRAIGHT;p->mVelX=float(.06*kFusionBasePixelsX);p->mVelY=0;}
    return true;
}
bool ApplyNativeWorldRemainder269Source91Impact(Projectile* p,Zombie* z)
{
    if(NativeSourceCattailLour926Projectile41(p))return ApplyNativeSourceLourCactus91Hit41(p,z);
    const auto* d=GetNativeProjectileData(p);if(!d||d->kind!=91)return false;if(!Playing(p)||p->mDead||!Live(z)||z->mMindControlled)return true;
    const auto* state=GetNativeWorldRemainder269ShotState(p);if(!state)return true;const auto parent=state->parent;
    const int before=GetNativeFusionZombieHealth(z);const bool dying=z->IsDeadOrDying();z->TakeDamage(d->damage,0U);p->PlayImpactSound(z);
    if(!dying&&(z->IsDeadOrDying()||(before>0&&GetNativeFusionZombieHealth(z)<=0)))if(auto* owner=Resolve(p->mBoard,parent))SummonNativeWorldRemainder269LourFly(owner);
    p->Die();return true;
}
}
