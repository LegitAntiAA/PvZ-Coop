#include "FusionSourceCabbageFume1369_41.h"
#include "FusionNativeCold.h"
#include "FusionNativeUltimateChomper41.h"
#include "FusionSourceUltimateChomper41Rules.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativeExtendedZombie313.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionSourceRandomRoster41.h"
#include "FusionNativeEffects269.h"
#include "FusionNativeDefender.h"
#include "FusionSourceChomper41Rules.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativeProjectileBuff369.h"
#include "FusionNativeChomper268.h"
#include "FusionNativeShooter267.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeZombieVisual.h"
#include "FusionSource41ArmorFacts.h"
#include "FusionNativeZombies.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionChomper268Rules.h"
#include "FusionShulk268Rules.h"
#include "FusionNative.h"
#include "FusionNativeTravelUltimate370.h"
#include "FusionNativeVisual.h"
#include "FusionNativeWater268.h"
#include "FusionWater268Rules.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativePoison.h"
#include "FusionNativeSpruce41.h"
#include <bit>
#include "FusionBasePlantRules.h"
#include "FusionRollingProjectileRules.h"
#include "FusionNativeRollingProjectile.h"
#include "../Plant.h"
#include "../Board.h"
#include "../Zombie.h"
#include "../Projectile.h"
#include "../Net/NetCommon.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>
namespace LawnFusion
{
namespace
{
bool Current(const Plant* p)
{return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&p->mIsOnBoard&&IsNativeFusionBoard(p->mBoard)&&GetNativePlantData(p)&&!(GetNativePlantData(p)->kind==951&&FusionUsesSource41Plant(951));}
bool Host(const Plant* p)
{return Current(p)&&!p->mDead&&!p->mNetGhost&&!p->mApp->NetIsClient()&&CanApplyNativeFusionGameplay(p->mBoard);}
bool Target(Zombie* z)
{return z&&!z->mDead&&z->mBodyHealth>0&&!z->mMindControlled&&!NativeWater268ZombieCaptured(z);}
bool Box(Plant* p,Zombie* z,double ox,double oy,double w,double h)
{
    float x=0,y=0;if(!p->GetShadowCenter(x,y))return false;const double py=GetNativeFusionPixelsY(p->mBoard);
    x+=float(ox*kFusionBasePixelsX);y-=float(oy*py);const auto r=z->GetZombieRect();
    return x+w*.5*kFusionBasePixelsX>=r.mX&&x-w*.5*kFusionBasePixelsX<=r.mX+r.mWidth&&y+h*.5*py>=r.mY&&y-h*.5*py<=r.mY+r.mHeight;
}
bool ShulkTarget(Plant* p,Zombie* z)
{return z&&FusionShulk268Target(GetNativeFusionZombieStatus(z),z->mRow-p->mRow,z->mMindControlled,!NativeWater268ZombieCaptured(z),!z->mDead&&z->mBodyHealth>0);}
bool SourceShulk41(const Plant* p)
{const auto* d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&FusionShulkCore41Kind(d->kind);}

bool SourceLeaf41(const Projectile* p)
{const auto* d=GetNativeProjectileData(p);return p&&d&&d->sourceRevision41&&d->kind==94;}
bool SourceLeafTarget41(Zombie* z)
{const auto* d=GetNativeSourceZombieData(z);return z&&d&&!z->mDead&&FusionShulkLeaf41Target(GetNativeFusionZombieStatus(z),z->mMindControlled,d->beforeDying,GetNativeFusionZombieHealth(z)>0);}
bool SourceLeafCanHit41(Projectile* p,Zombie* z)
{const auto* d=GetNativeSourceZombieData(z);const auto* shot=GetNativeProjectileData(p);
 return z&&d&&shot&&!z->mDead&&FusionShulkLeaf41CanHit(GetNativeFusionZombieStatus(z),z->mMindControlled,d->beforeDying,GetNativeFusionZombieHealth(z)>0,
    shot->sourceMovingWay41==12,p->mBoard->ZombieTryToGet(p->mTargetZombieID)==z);}
bool LeafRoot41(Zombie* z,float& x,float& y,float& cx,float& cy)
{
    std::array<MiasmaPoint41,8> polygon;uint8_t n=0;bool active=false;
    if(!GetNativeSourceZombie269NodePoint(z,"",x,y)||!QueryNativeMiasmaRootCollider41(z,polygon,n,active)||!active||n<3)return false;
    float left=polygon[0].x,right=left,top=polygon[0].y,bottom=top;
    for(unsigned i=1;i<n;++i){left=(std::min)(left,polygon[i].x);right=(std::max)(right,polygon[i].x);top=(std::min)(top,polygon[i].y);bottom=(std::max)(bottom,polygon[i].y);}
    cx=(left+right)*.5f;cy=(top+bottom)*.5f;return true; // Collider2D.bounds.center7129D0.
}
Zombie* SourceLeafNearest41(Projectile* p)
{
    Zombie* best=nullptr,*z=nullptr;double nearest=(std::numeric_limits<double>::max)();const double py=GetNativeFusionPixelsY(p->mBoard);
    while(p->mBoard->IterateZombies(z))if(SourceLeafTarget41(z)){
        float x=0,y=0,cx=0,cy=0;if(!LeafRoot41(z,x,y,cx,cy))continue;
        const double dx=(x-p->mPosX-20)/kFusionBasePixelsX,dy=(y-p->mPosY-20)/py,dist=dx*dx+dy*dy;
        if(dist<nearest){nearest=dist;best=z;}}
    return best;
}
bool SourceLeafImpact41(Projectile* p,Zombie* z)
{
    if(!SourceLeaf41(p))return false;
    if(p->mDead||p->mNetGhost||p->mApp->NetIsClient())return true;
    if(!z){for(uint16_t s:{0,1,2})if(!LawnNet::NetSourceSound284Ready(p->mApp,s))return true;
        LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(Sexy::Rand(3)),.5f,1.f);p->Die();return true;}
    if(!SourceLeafCanHit41(p,z))return true;
    const auto data=*GetNativeProjectileData(p);auto* app=p->mApp;auto* board=p->mBoard;const auto serial=GetNativeContextLifetimeSerial41(board);
    const auto epoch=GetNativeContext(board)->epoch,uid=uint32_t(board->mProjectiles.DataArrayGetID(p)),zuid=uint32_t(board->mZombies.DataArrayGetID(z));
    const auto pid=p->mNetId,zid=z->mNetId;const auto* zd=GetNativeSourceZombieData(z);if(!zd)return true;const auto token=zd->instanceToken;
    FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan sound;
    if(!CanApplyNativeSourceProjectileDamage41(p,z,0,data.damage,data.sourceFromType41,false)||!QueryNativeSource41ArmorFacts(z,facts)||!TryPlanGarlic177ImpactSound41(zd->kind,facts,sound))return true;
    for(uint16_t s:{0,1,2,12,13,14,15})if(!LawnNet::NetSourceSound284Ready(app,s))return true;
    // Bullet.Ignore=true (3EE010:B001C3) makes Physics2D.IgnoreCollision
    // permanent for this piercing collider pair before the source callback.
    if(!RememberFusionRollingHit(GetNativeContext(board)->rollingHits,uid,zuid))return true;
    (void)ApplyNativeSourceProjectileDamage41(p,z,0,data.damage,data.sourceFromType41,false);
    if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||!GetNativeContext(board)||GetNativeContext(board)->epoch!=epoch)return true;
    p=board->mProjectiles.DataArrayTryToGet(uid);if(!p||p->mNetId!=pid||p->mDead)return true;
    z=board->mZombies.DataArrayTryToGet(zuid);zd=z?GetNativeSourceZombieData(z):nullptr;
    if(z&&z->mNetId==zid&&zd&&zd->instanceToken==token&&QueryNativeSource41ArmorFacts(z,facts)&&TryPlanGarlic177ImpactSound41(zd->kind,facts,sound))
        for(uint8_t i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(app,uint16_t(sound.first[i]+Sexy::Rand(sound.count[i])),.5f,1.f);
    if(GetNativeProjectileData(p)->sourceMovingWay41==12){
        if(!ChangeNativeProjectileSourceMovingWay41(p,5))return true;
        GetNativeProjectileData(p)->specialType=2;p->mMotionType=MOTION_STAR;
    }
    return true;
}
bool UpdateSourceLeaf41(Projectile* p)
{
    if(!SourceLeaf41(p))return false;
    if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!CanApplyNativeFusionGameplay(p->mBoard))return true;
    auto* d=GetNativeProjectileData(p);const double py=GetNativeFusionPixelsY(p->mBoard);
    float age=0;bool expired=false;
    if(!NativeSourceDamage41WorldSupported(p->mBoard)||!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,age,expired))return true;
    if(expired){p->Die();return true;}
    // Source Rigidbody/FixedUpdate is50Hz, native Board100Hz. mAccZ is the
    // source angleVelocity integrator only for this planar source94 branch.
    if(!(p->mBoard->mMainCounter&1)){
        if(d->sourceMovingWay41==12){
            auto* z=p->mBoard->ZombieTryToGet(p->mTargetZombieID);
            if(!SourceLeafTarget41(z)){z=SourceLeafNearest41(p);p->mTargetZombieID=z?p->mBoard->ZombieGetID(z):ZOMBIEID_NULL;}
            if(z){float x=0,y=0,cx=0,cy=0;if(!LeafRoot41(z,x,y,cx,cy))return true;
                float degrees=0,velocity=0;const float target=float(std::atan2(-(cy-p->mPosY-20)/py,(cx-p->mPosX-20)/kFusionBasePixelsX)*180./3.14159265358979323846);
                if(!TryStepFusionShulkSmooth41(p->mRotation*float(180./3.14159265358979323846),target,p->mAccZ,.02f,degrees,velocity))return true;
                p->mRotation=degrees*float(3.14159265358979323846/180.);p->mAccZ=velocity;}
            p->mVelX=float(std::cos(p->mRotation)*8*kFusionBasePixelsX*.01);p->mVelY=float(-std::sin(p->mRotation)*8*py*.01);
        }
        p->mRotationSpeed=std::fmod(p->mRotationSpeed+float((p->mVelX>0?-1:1)*600*.02*3.14159265358979323846/180),float(2*3.14159265358979323846));
    }
    p->mShadowY=p->mPosY+20+float(.7*py); // Actual ShadowUpdate(-.7), before physics position.
    p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
    const double sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
    const double sy=2.3-(p->mPosY+20-(p->mBoard->GridToPixelY(0,0)+50))/py;
    if(sx< -12||sx>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||sy<2.3-(p->mBoard->GridToPixelY(0,GetNativeFusionRowCount(p->mBoard)-1)-p->mBoard->GridToPixelY(0,0))/py-.6||sy>6.5){p->Die();return true;}
    auto* c=GetNativeContext(p->mBoard);const auto uid=uint32_t(p->mBoard->mProjectiles.DataArrayGetID(p));std::vector<ZombieID> entered;Zombie* z=nullptr;
    while(p->mBoard->IterateZombies(z))if(SourceLeafCanHit41(p,z)){
        std::array<MiasmaPoint41,8> polygon;uint8_t n=0;bool active=false;bool hit=false;
        if(!QueryNativeMiasmaRootCollider41(z,polygon,n,active)||!active||!FusionShulkLeaf41Touches(p->mPosX+20,p->mPosY+20,p->mRotation,py,{polygon.data(),n},hit)||!hit)continue;
        const auto zid=p->mBoard->ZombieGetID(z);entered.push_back(zid);}
    auto* app=p->mApp;auto* board=p->mBoard;const auto serial=GetNativeContextLifetimeSerial41(board),epoch=uint64_t(c->epoch);const auto id=p->mNetId;
    for(auto zid:entered){z=board->ZombieTryToGet(zid);if(z)(void)SourceLeafImpact41(p,z);
        if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||!GetNativeContext(board)||GetNativeContext(board)->epoch!=epoch)return true;
        p=board->mProjectiles.DataArrayTryToGet(uid);if(!p||p->mNetId!=id||p->mDead)return true;}
    return true;
}

bool SourceShulkWorld41(const Plant* p)
{return p&&NativeShulk41WorldSupported(p->mBoard);}
bool SourceShulkTouches41(Plant* p,Zombie* z,double ox,double width,bool& touches)
{
    std::array<MiasmaPoint41,8> points;uint8_t count=0;bool active=false;float x=0,y=0;
    if(!GetNativeSourcePlantNodePoint(p,"",x,y)||!QueryNativeMiasmaRootCollider41(z,points,count,active))return false;
    if(!active){touches=false;return true;}
    const auto* d=GetNativeSourceZombieData(z);
    if(!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie){touches=false;return d!=nullptr;}
    const double py=GetNativeFusionPixelsY(p->mBoard),cx=x+ox*kFusionBasePixelsX,cy=y-.5*py;
    return FusionShulkBoxPolygon41(cx-width*.5*kFusionBasePixelsX,cy-py,cx+width*.5*kFusionBasePixelsX,cy+py,{points.data(),count},touches);
}

#include "FusionSourceStrongChomper41.inc"
Zombie* ChomperTarget(Plant* p)
{
    Zombie* z=nullptr;
    // Source gives priority to the actual Zombie currently eating this actor.
    while(p->mBoard->IterateZombies(z))if(!z->mDead&&z->mIsEating&&z->FindPlantTarget(ATTACKTYPE_CHEW)==p)return z;
    Zombie* best=nullptr;float bestX=(std::numeric_limits<float>::max)();z=nullptr;
    while(p->mBoard->IterateZombies(z))
    {
        if(!Target(z)||!FusionStrongChomperTarget(GetNativeFusionZombieStatus(z),z->mRow-p->mRow,z->mMindControlled,z->IsDeadOrDying(),!NativeWater268ZombieCaptured(z))||!Box(p,z,1.5,.5,1.5,1.5))continue;
        float x=0,y=0;if(z->GetShadowCenter(x,y)&&x<bestX){best=z;bestX=x;}
    }
    return best;
}
void Bite(Plant* p)
{
    auto* z=p->mBoard->ZombieTryToGet(p->mTargetZombieID);if(!Target(z))return;
    auto* d=GetNativePlantData(p);const auto* profile=FindFusionStrongChomperProfile(d->kind);
    const bool armor=z->mHelmHealth>0&&z->mHelmType!=HelmType::HELMTYPE_NONE;
    const bool heavy=armor||z->mBodyHealth>float(profile->attackDamage)*2.5f;
    FusionStrongChomperBite plan;
    if(!TryPlanFusionStrongChomperBite(d->kind,float(z->mBodyHealth),armor,(std::max)(0,z->mHelmHealth),!p->mLaunchCounter,d->kind==1013&&heavy?RandRangeInt(4,5):0,plan))return;
    PlanNativeTravelUltimate370Bite(p,z,plan);
    z->TakeDamage(plan.sourceDamage,2U); // Source NormalAll1, not Real6.
    RecoverNativeChomper268(p,plan.recovery);if(plan.rechargeTicks)p->mLaunchCounter=plan.rechargeTicks;
    if(d->kind==1013)d->batchBagCount=plan.nextShotKind;
    LawnNet::NetTrace("Fusion native Chomper268 bite plant=%u source=%u target=%u damage=%d recovery=%d health=%d charge=%d stored=%u tick=%d",p->mNetId,d->kind,z->mNetId,plan.sourceDamage,plan.recovery,p->mPlantHealth,p->mLaunchCounter,d->batchBagCount,p->mBoard->mMainCounter);
    p->mTargetZombieID=ZOMBIEID_NULL;
}
Projectile* Emit(Plant* p,uint16_t kind,uint8_t way,int damage,const char* path)
{
    float x=0,y=0;auto* b=p->mBoard;
    if(SourceShulk41(p)&&kind==94)for(uint16_t sound:{0,1,2,3,4,12,13,14,15})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return nullptr;
    if(!GetNativeSourcePlantNodePoint(p,path,x,y)||!EnsureNativeProjectileVisuals(b,kind)||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return nullptr;
    auto* q=b->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)return nullptr;
    NativeProjectileData d;d.kind=kind;d.damage=damage;d.specialType=way;
    const bool leaf41=kind==94&&SourceShulk41(p);
    if(leaf41&&!PrepareNativeProjectileSource41(d,GetNativePlantData(p)->kind,12,q->mProjectileAge)){q->Die();return nullptr;}
    q->mMotionType=way==16?MOTION_HOMING:MOTION_STRAIGHT;
    if(!AttachNativeTravelProjectile369(p,q,d)){q->Die();return nullptr;}
    q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mVelY=q->mVelZ=q->mAccZ=0;q->mShadowY=y;q->mRotation=q->mRotationSpeed=0;
    q->mVelX=float(6*kFusionBasePixelsX*.01);
    if(way==1&&!InitializeNativeChomperBlockMotion(p,q,y)){q->Die();return nullptr;}
    if(kind==94)
    {if(leaf41)q->mRotation=float(RandRangeInt(170,189)*3.14159265358979323846/180.);
     q->mVelX=float(-2*kFusionBasePixelsX*.01);q->mVelY=-RandRangeFloat(.5f,1.f)*float(GetNativeFusionPixelsY(b)*.01);q->mTargetZombieID=ZOMBIEID_NULL;}
    q->mX=int(q->mPosX);q->mY=int(q->mPosY+q->mPosZ);
    if(leaf41)LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(3+Sexy::Rand(2)),.5f,1.f);
    LawnNet::NetTrace("Fusion native Chomper268 emit plant=%u source=%u token=%u projectile=%u kind=%u way=%u damage=%d x=%.9g y=%.9g tick=%d",p->mNetId,GetNativePlantData(p)->kind,GetNativePlantData(p)->instanceToken,q->mNetId,kind,way,damage,x,y,b->mMainCounter);
    return q;
}
bool SearchShulk(Plant* p)
{
    auto* d=GetNativePlantData(p);Zombie* z=nullptr;bool found=false;
    while(p->mBoard->IterateZombies(z)){
        if(SourceShulk41(p)){
            if(z->mDead||!FusionFumeOrdinaryTarget41(GetNativeFusionZombieStatus(z),true,z->mMindControlled,0,1))continue;
            bool hit=false;if(!SourceShulkTouches41(p,z,1,2,hit))return false;if(hit){found=true;break;}
        }else if(ShulkTarget(p,z)&&Box(p,z,1,.5,2,2)){found=true;break;}}

    d->batchBagCount=found?1:0;
    if(found&&!d->batchMode){d->batchMode=1;TryGetFusionShulk268PhaseTicks(d->kind,1,p->mDoSpecialCountdown);}
    else if(!found&&d->batchMode==2){d->batchMode=3;TryGetFusionShulk268PhaseTicks(d->kind,3,p->mDoSpecialCountdown);}
    else if(!found&&d->batchMode==1){d->batchMode=4;TryGetFusionShulk268PhaseTicks(d->kind,4,p->mDoSpecialCountdown);}
    return true;
}
bool SourceShulkAttribute41(const NativePlant41Key& key)
{
    auto* p=ResolveNativeAttributePlant41(key);if(!p||!SourceShulkWorld41(p))return false;
    if(!SearchShulk(p))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;
    auto* d=GetNativePlantData(p);int shield=0;
    if(!d->sourceDamage41.ready||!TryFusionShulkShield41(d->sourceDamage41.shield,p->mPlantMaxHealth,false,shield)||shield<0)return false;
    auto* clock=EditNativeAttributeClock41(p);SourceAttributeClock41 next;
    if(!clock||!TryAssignSourceAttributeCountdown41(*clock,.5f,next))return false;*clock=next;
    d->sourceDamage41.shield=shield;return true;
}
void SourceShulkAttack41(Plant* p)
{
    NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!SourceShulkWorld41(p))return;
    std::vector<ZombieID> hits;Zombie* z=nullptr;
    while(p->mBoard->IterateZombies(z)){
        if(!z||z->mDead||!FusionFumeOrdinaryTarget41(GetNativeFusionZombieStatus(z),true,z->mMindControlled,0,1))continue;
        bool hit=false;if(!SourceShulkTouches41(p,z,.6,1.1,hit))return;if(hit)hits.push_back(p->mBoard->ZombieGetID(z));}
    if(hits.empty())return;int currentDamage=0,damage=0;
    if(!GetNativeSourceAttackDamage41(p,currentDamage))return;
    const bool water=key.kind==1218,charged=water&&GetNativePlantData(p)->sourceAttributeCount41>0;
    if(charged)currentDamage=std::bit_cast<int32_t>(uint32_t(currentDamage)*2u);
    if(!TryFusionShulkMelee41(currentDamage,int(hits.size()),false,damage))return;
    for(auto id:hits){p=ResolveNativeAttributePlant41(key);if(!p)return;z=key.board->ZombieTryToGet(id);if(z&&!z->mDead&&!CanApplyNativeSourceTypedDamage41(z,0,damage,key.kind,false))return;}
    for(auto id:hits){p=ResolveNativeAttributePlant41(key);if(!p)return;z=key.board->ZombieTryToGet(id);if(!z||z->mDead)continue;
        NativePoisonRecipient41 victim;if(!CaptureNativePoisonRecipient41(z,victim))continue;
        (void)ApplyNativeSourceTypedDamage41(z,0,damage,key.kind,false);
        if(!ResolveNativeAttributePlant41(key))return;
        if(charged){if((z=ResolveNativePoisonRecipient41(victim)))(void)ApplyNativeColdSlowFor41(z,1500,1,true);
            if(!ResolveNativeAttributePlant41(key))return;
            if((z=ResolveNativePoisonRecipient41(victim)))(void)AddNativeColdLevel(z,1,0,true);}
    }
    p=ResolveNativeAttributePlant41(key);if(!p||!water||Sexy::Rand(3)!=0)return;
    float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return;
    const bool ice=GetNativePlantData(p)->sourceAttributeCount41>0;
    SpawnNativeSourceEffect269(key.board,ice?24:32,x,y,p->mRenderOrder+1,true);
    if(!(p=ResolveNativeAttributePlant41(key)))return;
    if(ice&&Sexy::Rand(3)==0)--GetNativePlantData(p)->sourceAttributeCount41;
}
void SourceThornsShulkAfterAttack41(Plant*p)
{
 auto*d=GetNativePlantData(p);if(!d||d->kind!=1416||!SourceShulk41(p))return;
 d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)+1u);
 if(d->sourceAttributeCount41<10)return;
 const float ratio=(std::clamp)(float(d->sourceDamage41.shield)/float(p->mPlantMaxHealth),0.f,1.f);
 d->sourceAttributeCount41=int(float(ratio*5.f));
 const float old=d->sourceThornsShulkAngle1416_41;
 const bool hostile=!((old>=0&&old<90)||(old>270&&old<360));
 float next=old+15.f;if(next>=360)next-=360;d->sourceThornsShulkAngle1416_41=next;
 int raw=0;if(!hostile&&!GetNativeSourceAttackDamage41(p,raw))return;
 if(!hostile)raw=std::bit_cast<int32_t>(uint32_t(raw)*4u);
 (void)EmitNativeSourceThornsShulk1416_41(p,hostile,next*.01745329238474369f,raw);
}
}
bool ChargeNativeSourceShulk41(Plant*p)
{
 if(!Host(p)||!SourceShulk41(p))return false;auto*d=GetNativePlantData(p);
 d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)+1u);return true;
}
void InfluenceNativeSourceShulk1218ByIce41(Plant*p)
{
 if(!Host(p)||!SourceShulk41(p)||GetNativePlantData(p)->kind!=1218)return;
 auto*d=GetNativePlantData(p);d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)+14u);
 DisableNativePlant363(p,100);
}
bool NativeShulk41WorldSupported(const Board* board)
{const auto* c=GetNativeContext(board);return NativeSourcePlantDamage41WorldSupported(board)&&c&&c->sourceCampaign41Enabled&&FusionCampaign41OrdinaryActorMode(c->sourceCampaign41Key.mode)&&c->adventure.enabled&&!c->adventureTeardown;}
bool IsNativeChomper268Kind(uint16_t k){return FindFusionStrongChomperProfile(k)||IsFusionShulk268Kind(k);}
bool TryCapNativeChomper268IncomingDamage(const Plant* p,int incoming,int& damage)
{if(Current(p)&&(StrongSource41(p)||IsNativeSourceUltimateChomper41(p))){damage=(std::min)(incoming,p->mPlantMaxHealth/3);return incoming>=0;}return Current(p)&&TryCapFusionStrongChomperDamage(GetNativePlantData(p)->kind,NativeTravelUltimate370ChomperCap(p,incoming),damage);}
void NativeChomper268HealthChanged(Plant* p)
{
    if(!Host(p))return;if(IsNativeSourceUltimateChomper41(p)){NativeSourceUltimateChomper41HealthChanged(p);return;}auto* d=GetNativePlantData(p);if(!FindFusionStrongChomperProfile(d->kind)||p->mPlantHealth<=0)return;
    int hp=0;if(StrongSource41(p))p->mPlantHealth=(std::min)(p->mPlantHealth,int(int64_t(p->mPlantMaxHealth)*4));else if(TryCapFusionStrongChomperHealth(d->kind,p->mPlantHealth,hp))p->mPlantHealth=hp;
    uint8_t stage=d->damageStage;if(TryAdvanceFusionStrongChomperStage(d->kind,p->mPlantHealth,stage,stage))d->damageStage=stage;
}
bool RecoverNativeChomper268(Plant* p,int amount)
{
    if(!Host(p)||amount<0||!FindFusionStrongChomperProfile(GetNativePlantData(p)->kind))return false;
    if(StrongSource41(p)||IsNativeSourceUltimateChomper41(p))return RecoverNativeSourcePlant41(p,amount);
    if(!NativeSourcePlantRecoveryAllowed41(p))return true;
    p->mPlantHealth=int((std::min)(int64_t((std::numeric_limits<int>::max)()),int64_t(p->mPlantHealth)+NativeTravelUltimate370Recovery(p,amount)));NativeSourcePlantHealthEvent41(p,amount,true,false);NativeChomper268HealthChanged(p);return true;
}
bool InitializeNativeChomper268Plant(Plant* p)
{
    if(IsNativeSourceUltimateChomper41(p))return InitializeNativeSourceUltimateChomper41(p);
    if(!Current(p)||!IsNativeChomper268Kind(GetNativePlantData(p)->kind))return false;if(!Host(p))return true;
    auto* d=GetNativePlantData(p);const auto* stats=FusionFindPlant(d->kind);if(!stats)return false;
    if(SourceShulk41(p)&&!SourceShulkWorld41(p))return false;
    if(SourceShulk41(p))(void)RandRangeFloat(.9f,1.1f); // Source Plant.Awake originSpeed; separate native captured plantSpeed below.
    p->mPlantHealth=p->mPlantMaxHealth=stats->maxHealth;p->mTargetZombieID=ZOMBIEID_NULL;p->mShootingCounter=p->mDoSpecialCountdown=p->mDisappearCountdown=0;
    d->damageStage=d->batchMode=0;d->batchRageTicks=0;d->batchShotCount=0;d->batchBagCount=d->kind==1013?(StrongSource41(p)?4:6):0;
    d->animationSpeed=1;d->shootSeconds=-1;d->idleSeconds=0;
    p->mLaunchCounter=0;p->mStateCountdown=FindFusionStrongChomperProfile(d->kind)?1:51;
    if(const auto* profile=FindFusionShulk268Timing(d->kind))InitializeNativeShooterTiming(p,*profile,true);
    else d->animationSpeed=RandRangeFloat(.9f,1.1f);
    d->productionTicks=FindFusionStrongChomperProfile(d->kind)?0:p->mStateCountdown;
    d->pendingProductionTicks=FindFusionStrongChomperProfile(d->kind)?p->mStateCountdown:0;
    if(StrongSource41(p)){auto*c=EditNativeAttributeClock41(p);if(!c||c->ready)return false;*c={};c->ready=true;}
    if(SourceShulk41(p)){
        auto* clock=EditNativeAttributeClock41(p);if(!clock||clock->ready||!d->sourceDamage41.ready)return false;
        clock->ready=true;if(!TryAssignSourceAttributeCountdown41(*clock,.5f,*clock))return false;
        p->mStateCountdown=0;d->productionTicks=0;
    }return true;
}
bool UpdateNativeChomper268Plant(Plant* p)
{
    if(!Current(p)||!IsNativeChomper268Kind(GetNativePlantData(p)->kind))return false;if(!Host(p)||p->mSquished)return true;
    auto* d=GetNativePlantData(p);
    if(UpdateNativeSourceUltimateChomper41(p)||UpdateStrongSource41(p))return true;
    if(FindFusionStrongChomperProfile(d->kind))
    {
        if(p->mLaunchCounter>0)--p->mLaunchCounter;
        if(!p->mStateCountdown){p->mStateCountdown=101;int hp=0;if(TryDecayFusionStrongChomperHealth(d->kind,p->mPlantHealth,hp)){p->mPlantHealth=hp;NativeChomper268HealthChanged(p);}}
        if(d->batchMode&&!p->mShootingCounter){d->batchMode=0;d->shootSeconds=-1;}
        if(!d->batchMode)if(auto* z=ChomperTarget(p)){p->mTargetZombieID=p->mBoard->ZombieGetID(z);d->batchMode=1;TryGetFusionStrongChomperBiteTicks(d->animationSpeed,p->mShootingCounter);d->shootSeconds=0;}
    }
    else
    {
        if(SourceShulk41(p)){
            if(!SourceShulkWorld41(p)||NativePlantDisabled363(p))return true;
            const auto advanced=AdvanceNativeAttributeClock41(p,.01f,SourceShulkAttribute41);
            if(advanced!=NativeAttributeStep41Result::Advanced)return true;
        }else if(!p->mStateCountdown){p->mStateCountdown=51;SearchShulk(p);}
        if(d->batchMode==1&&!p->mDoSpecialCountdown)
        {if(d->batchBagCount){d->batchMode=2;d->idleSeconds=0;}else {d->batchMode=4;TryGetFusionShulk268PhaseTicks(d->kind,4,p->mDoSpecialCountdown);}}
        else if((d->batchMode==3||d->batchMode==4)&&!p->mDoSpecialCountdown)
        {d->batchMode=0;if(d->batchBagCount){d->batchMode=1;TryGetFusionShulk268PhaseTicks(d->kind,1,p->mDoSpecialCountdown);}}
        // Unity FixedUpdate is one global50Hz physics clock, projected on the native100Hz Board.
        if((d->batchMode==2||d->batchMode==3)&&!(p->mBoard->mMainCounter&1))
        {if(SourceShulk41(p)){
            NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;SourceShulkAttack41(p);
            p=ResolveNativeAttributePlant41(key);if(!p)return true;SourceThornsShulkAfterAttack41(p);
            p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
        }else {std::vector<ZombieID> ids;Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))if(ShulkTarget(p,z)&&Box(p,z,.6,.5,1.1,2))ids.push_back(p->mBoard->ZombieGetID(z));for(auto id:ids)if((z=p->mBoard->ZombieTryToGet(id)))z->TakeDamage(5,0U);}}
        if(d->kind==1177&&--p->mLaunchCounter<=0)
        {
            const auto* t=FindFusionShulk268Timing(d->kind);ResetNativeShooterLaunchCounter(p,*t);
            Zombie* z=nullptr;const float vision=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,0)+1.85*kFusionBasePixelsX);
            if(p->mShootingCounter<=0)while(p->mBoard->IterateZombies(z))
            {const int s=GetNativeFusionZombieStatus(z);float x=0,y=0;
                if(SourceShulk41(p)){
                    if(z->mDead||!FusionFumeOrdinaryTarget41(s,true,z->mMindControlled,0,1)||!GetNativeSourceZombie269NodePoint(z,"",x,y)||x>=vision)continue;
                }else if(!Target(z)||!FusionShulk268Target(s,0,z->mMindControlled,true,true)||!z->GetShadowCenter(x,y)||x>=vision)continue;
                BeginNativeShooterShot(p,*t);break;}
        }
    }
    return true;
}
bool ApplyNativeChomper268Special(Plant* p)
{return Current(p)&&IsFusionShulk268Kind(GetNativePlantData(p)->kind);}
bool UpdateNativeChomper268Phase(Plant* p)
{
    if(IsNativeSourceUltimateChomper41(p))return true;
    if(!Current(p)||!IsNativeChomper268Kind(GetNativePlantData(p)->kind))return false;if(!Host(p))return true;auto* d=GetNativePlantData(p);
    if(FindFusionStrongChomperProfile(d->kind))
    {d->idleSeconds+=.01f;int total=0;TryGetFusionStrongChomperBiteTicks(d->animationSpeed,total);d->shootSeconds=d->batchMode?float(total-p->mShootingCounter)*.01f:-1;d->productionTicks=p->mLaunchCounter;d->pendingProductionTicks=p->mStateCountdown;}
    else
    {if(const auto* t=FindFusionShulk268Timing(d->kind))UpdateNativeShooterPhase(p,*t);else d->idleSeconds+=.01f;d->productionTicks=p->mStateCountdown;d->pendingProductionTicks=p->mDoSpecialCountdown;}
    return true;
}
bool DispatchNativeChomper268Events(Plant* p)
{
    if(IsNativeSourceUltimateChomper41(p))return true;
    if(!Current(p)||!IsNativeChomper268Kind(GetNativePlantData(p)->kind))return false;if(!Host(p))return true;auto* d=GetNativePlantData(p);
    if(FindFusionStrongChomperProfile(d->kind))
    {
        if(StrongSource41(p)){NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;if(FusionStrongChomperEventDue(d->animationSpeed,p->mShootingCounter,false))StrongSourceBite41(p);p=ResolveNativeAttributePlant41(key);if(p&&FusionStrongChomperEventDue(GetNativePlantData(p)->animationSpeed,p->mShootingCounter,true))StrongSourceShoot41(p);return true;}
        if(FusionStrongChomperEventDue(d->animationSpeed,p->mShootingCounter,false))Bite(p);
        if(FusionStrongChomperEventDue(d->animationSpeed,p->mShootingCounter,true))
        {uint16_t k=0;uint8_t way=0;int damage=0;if(TryGetFusionStrongChomperShot(d->kind,d->batchBagCount,k,way,damage)&&Emit(p,k,way,damage,"Shoot"))++d->batchShotCount;}
    }
    else if(d->kind==1177)
    {bool due=false;if(TryGetFusionShooterEventAtCounter(*FindFusionShulk268Timing(1177),d->animationSpeed,p->mShootingCounter,0,due)&&due&&Emit(p,94,16,SourceShulk41(p)?16:10,"SunFlower_head/SunFlower_head_1/flower"))++d->batchShotCount;}
    return true;
}
bool GetNativeChomper268VisualPose(const Plant* p,const char*& state,float& seconds)
{
    if(IsNativeSourceUltimateChomper41(p)){SourceAttackTimelinePose41 pose;if(!GetNativeSourceUltimateChomper41Pose(p,pose))return false;state=pose.state;seconds=pose.seconds;return true;}
    if(!Current(p)||!IsNativeChomper268Kind(GetNativePlantData(p)->kind))return false;const auto* d=GetNativePlantData(p);state="idle";seconds=d->idleSeconds;
    if(FindFusionStrongChomperProfile(d->kind)){if(d->batchMode){state="bite";seconds=d->shootSeconds;}return true;}
    if(d->batchMode==1){int total=0;TryGetFusionShulk268PhaseTicks(d->kind,1,total);state=d->kind!=1177?"shoot":"shoot1";seconds=float(total-d->pendingProductionTicks)*.01f;}
    else if(d->batchMode==2||d->batchMode==3){state=d->kind!=1177?"shoot_loop":"shoot1_loop";seconds=d->idleSeconds;}
    return true;
}
bool GetNativeShulk268HeadVisualPose(const Plant* p,const char*& state,float& seconds)
{if(!Current(p)||GetNativePlantData(p)->kind!=1177)return false;const auto* d=GetNativePlantData(p);state=d->shootSeconds>=0?"shoot2":"head1";seconds=d->shootSeconds>=0?d->shootSeconds:d->idleSeconds;return true;}
bool IsNativeChomper268Projectile(const Projectile* p)
{const auto* d=GetNativeProjectileData(p);if(IsNativeSourceUltimateChomperProjectile41(p))return true;if(SourceLeaf41(p))return NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
 return d&&FusionChomper268ProjectileMetadataValid(d->kind,NativeProjectileValidationDamage369(*d),d->specialType)&&
    (d->kind==89?p->mMotionType==MOTION_STRAIGHT:d->specialType==16?p->mMotionType==MOTION_HOMING:p->mMotionType==MOTION_STAR);}
bool GetNativeChomper268ProjectileRect(const Projectile* p,Sexy::Rect& rect)
{
    if(!IsNativeChomper268Projectile(p))return false;FusionRecipientRect r;
    if(IsNativeSourceUltimateChomperProjectile41(p)){
        const bool garlic=GetNativeProjectileData(p)->kind==89;const float scale=garlic?.276256f:.25f,cx=garlic?-.003484249f:0,cy=garlic?-.07547948f:-.56675196f,w=garlic?2.2239718f:2.13f,h=garlic?1.7006075f:3.013503f;
        const float cosine=std::cos(p->mRotation),sine=std::sin(p->mRotation),x=p->mPosX+20+(cx*cosine-cy*sine)*scale*float(kFusionBasePixelsX),y=p->mPosY+20-(cx*sine+cy*cosine)*scale*float(GetNativeFusionPixelsY(p->mBoard));
        const float width=(std::abs(w*cosine)+std::abs(h*sine))*scale*float(kFusionBasePixelsX),height=(std::abs(w*sine)+std::abs(h*cosine))*scale*float(GetNativeFusionPixelsY(p->mBoard));
        rect=Sexy::Rect(int(std::floor(x-width*.5f)),int(std::floor(y-height*.5f)),int(std::ceil(width)),int(std::ceil(height)));return true;
    }
    if(SourceLeaf41(p)){if(!TryMakeFusionShulkLeaf41Rect(p->mPosX+20,p->mPosY+20,p->mRotation,GetNativeFusionPixelsY(p->mBoard),r))return false;}
    else if(!TryMakeFusionChomper268ProjectileRect(GetNativeProjectileData(p)->kind,p->mPosX+20,p->mPosY+20,p->mRotation,GetNativeFusionPixelsY(p->mBoard),r))return false;
    rect=Sexy::Rect(int(std::floor(r.x)),int(std::floor(r.y)),int(std::ceil(r.width)),int(std::ceil(r.height)));return true;
}
namespace
{
bool Retained(Zombie* z)
{return Target(z)&&FusionWater268HomingTarget(GetNativeFusionZombieStatus(z),z->mMindControlled,!NativeWater268ZombieCaptured(z),z->mBodyHealth>0,true);}
Zombie* Nearest(Projectile* p)
{
    Zombie* best=nullptr;Zombie* z=nullptr;bool flying=false;double distance=0;const double py=GetNativeFusionPixelsY(p->mBoard);
    const double vision=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,0)+1.85*kFusionBasePixelsX;
    while(p->mBoard->IterateZombies(z))
    {
        const bool air=z->IsFlying();if(!Target(z)||!FusionWater268HomingTarget(GetNativeFusionZombieStatus(z),z->mMindControlled,true,z->mBodyHealth>0,air)||(flying&&!air))continue;
        float x=0,y=0;if(!z->GetShadowCenter(x,y)||x>=vision)continue;const auto r=z->GetZombieRect();
        const double dx=(r.mX+r.mWidth*.5-p->mPosX-20)/kFusionBasePixelsX,dy=(r.mY+r.mHeight*.5-p->mPosY-20)/py,d=dx*dx+dy*dy;
        if(!best||(air&&!flying)||d<distance){best=z;flying=air;distance=d;}
    }
    return best;
}
bool CanHit(Projectile* p,Zombie* z)
{
    if(!Target(z)||z->mBoard!=p->mBoard)return false;const auto* d=GetNativeProjectileData(p);const int s=GetNativeFusionZombieStatus(z);
    if(d->kind==94&&d->specialType==16)
    {
        if(p->mBoard->ZombieTryToGet(p->mTargetZombieID)==z&&Retained(z))return true;
        return z->mRow==p->mRow&&s!=3&&s!=7&&s!=9&&s!=12&&s!=13&&s!=16&&s!=20&&s!=21;
    }
    return FusionWater268ProjectileCanHit(d->specialType,s,z->mRow-p->mRow,z->mMindControlled,true,z->mBodyHealth>0);
}
void GarlicBomb(Projectile* p)
{
    const auto* d=GetNativeProjectileData(p);const double x=p->mPosX+20,y=p->mPosY+20,py=GetNativeFusionPixelsY(p->mBoard);Zombie* z=nullptr;std::vector<ZombieID> ids;
    while(p->mBoard->IterateZombies(z))
    {
        const int s=GetNativeFusionZombieStatus(z);
        if(!Target(z)||std::abs(z->mRow-p->mRow)>=2||s==1||s==7||s==10||s==12||s==16||s>=20)continue;
        const auto r=z->GetZombieRect();const double dx=((std::max)(double(r.mX),(std::min)(x,double(r.mX+r.mWidth)))-x)/kFusionBasePixelsX,dy=((std::max)(double(r.mY),(std::min)(y,double(r.mY+r.mHeight)))-y)/py;
        if(dx*dx+dy*dy<=2.25)ids.push_back(p->mBoard->ZombieGetID(z));
    }
    for(auto id:ids)if((z=p->mBoard->ZombieTryToGet(id)))
    {z->TakeDamage(d->damage,2U);if(!z->mDead)SetNativePoison(z,1000);}
    LawnNet::NetTrace("Fusion native Chomper268 bomb89 id=%u damage=%d targets=%zu tick=%d",p->mNetId,d->damage,ids.size(),p->mBoard->mMainCounter);
}
}
bool UpdateNativeChomper268Projectile(Projectile* p)
{
    if(UpdateNativeSourceUltimateChomperProjectile41(p)||UpdateSourceLeaf41(p))return true;
    if(!IsNativeChomper268Projectile(p))return false;if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!CanApplyNativeFusionGameplay(p->mBoard))return true;
    auto* d=GetNativeProjectileData(p);const double py=GetNativeFusionPixelsY(p->mBoard);
    if(d->kind==94&&d->specialType==16)
    {
        auto* z=p->mBoard->ZombieTryToGet(p->mTargetZombieID);const bool noTarget=p->mTargetZombieID==ZOMBIEID_NULL;
        if(!Retained(z))
        {
            z=Nearest(p);p->mTargetZombieID=z?p->mBoard->ZombieGetID(z):ZOMBIEID_NULL;
            if(noTarget){float vx=0,vy=0;TryStepFusionShulk268Steering(p->mVelX/kFusionBasePixelsX,-p->mVelY/py,std::cos(p->mRotation),std::sin(p->mRotation),false,vx,vy);p->mVelX=vx*float(kFusionBasePixelsX*.01);p->mVelY=-vy*float(py*.01);}
        }
        else
        {
            const auto r=z->GetZombieRect();const double dx=(r.mX+r.mWidth*.5-p->mPosX-20)/kFusionBasePixelsX,dy=-(r.mY+r.mHeight*.5-p->mPosY-20)/py;float vx=0,vy=0;
            TryStepFusionShulk268Steering(p->mVelX/kFusionBasePixelsX,-p->mVelY/py,dx,dy,true,vx,vy);p->mVelX=vx*float(kFusionBasePixelsX*.01);p->mVelY=-vy*float(py*.01);p->mRotation=float(std::atan2(dy,dx));
        }
    }
    else if(d->kind==94)
    {p->mVelX=float(std::cos(p->mRotation)*6*kFusionBasePixelsX*.01);p->mVelY=float(-std::sin(p->mRotation)*6*py*.01);}
    p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mShadowY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
    //94's field stores the actual integrated child angle: velocity can reverse,
    // so multiplying the current spin sign by total age would jump the sprite.
    if(d->kind==94)p->mRotationSpeed=std::fmod(p->mRotationSpeed+float((p->mVelX>0?-1:1)*600*.01*3.14159265358979323846/180),float(2*3.14159265358979323846));
    const double sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8,sy=2.3-(p->mPosY+20-(p->mBoard->GridToPixelY(0,0)+50))/py,pitch=GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
    if(p->mProjectileAge>2000||sx< -12||sx>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||sy<2.3-pitch/py*(GetNativeFusionRowCount(p->mBoard)-1)-.6||sy>6.5){p->Die();return true;}
    Zombie* z=nullptr;
    while(p->mBoard->IterateZombies(z))
    {
        if(!CanHit(p,z))continue;const auto r=z->GetZombieRect();
        if(!FusionChomper268ProjectileTouchesRect(d->kind,p->mPosX+20,p->mPosY+20,p->mRotation,py,{double(r.mX),double(r.mY),double(r.mWidth),double(r.mHeight)}))continue;
        ApplyNativeChomper268ProjectileImpact(p,z);if(p->mDead)break;
    }
    return true;
}
bool ApplyNativeChomper268ProjectileImpact(Projectile* p,Zombie* z)
{
    if(HitNativeSourceUltimateChomperProjectile41(p,z)||SourceLeafImpact41(p,z))return true;
    if(!IsNativeChomper268Projectile(p)||p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!CanHit(p,z))return false;auto* d=GetNativeProjectileData(p);
    if(d->kind==89){GarlicBomb(p);p->Die();return true;}
    auto* c=GetNativeContext(p->mBoard);if(!c||!RememberFusionRollingHit(c->rollingHits,p->mBoard->mProjectiles.DataArrayGetID(p),p->mBoard->ZombieGetID(z)))return true;
    z->TakeDamage(10,0U);p->PlayImpactSound(z);d->specialType=2;p->mMotionType=MOTION_STAR;
    LawnNet::NetTrace("Fusion native Shulk268 leaf hit id=%u target=%u damage=10 way=2 tick=%d",p->mNetId,z->mNetId,p->mBoard->mMainCounter);return true;
}
#include "FusionSourceUltimateChomper41.inc"
#include "FusionSourceUltimateChomperProjectiles41.inc"
}
