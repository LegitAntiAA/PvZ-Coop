#include "FusionNativeAnimatorRoot41.h"
#include "FusionSourcePortalCornHole41Rules.h"
#include "NativeSpecialZombie269.h"
#include "FusionNativeSourceDirect362.h"
#include "FusionMiasmaCollision41.h"
#include "../Net/NetPresentation.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativeHostileProjectile.h"
#include "FusionNativeObstacle313.h"
#include "FusionNativeProjection313.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeZombiePreflight280.h"
#include "FusionNextZombie343Rules.h"
#include "FusionNativeZombieVisual.h"
#include "FusionAnimation.h"
#include "FusionWaterBridge321Rules.h"
#include <cstring>
#include "FusionBasePlantRules.h"
#include "FusionNative.h"
#include "FusionNativeZombies.h"
#include "FusionNativeDayZombie273.h"
#include "FusionNativeDayZombie273Bridge.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeGarlic.h"
#include "FusionNativeWater268.h"
#include "FusionNativeVisual.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionNativeEffects269.h"
#include "../Zombie.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../Board.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/Reanimator.h"
#include "../../Sexy.TodLib/Attachment.h"
#include "../../Sexy.TodLib/TodFoley.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include <cmath>
#include <limits>
#include <vector>
namespace LawnFusion
{
namespace
{
bool Host(Zombie* z)
{return IsNativeSpecialZombie269(z)&&!z->mDead&&!z->mNetGhost&&!z->mApp->NetIsClient()&&
    z->mApp->mBoard==z->mBoard&&!z->mBoard->mPaused&&CanApplyNativeFusionGameplay(z->mBoard);}
bool Paper(const Zombie* z)
{const auto* d=GetNativeSourceZombieData(z);return d&&SpecialZombie269PaperKind(d->kind);}
int SubmarineStatus31341(const NativeSourceZombieData*d)
{return FusionUsesSource41Zombie(d->kind)?d->sourceBaseStatus41:d->sourceStatusLevel;}
void SetSubmarineStatus31341(NativeSourceZombieData*d,int status)
{if(FusionUsesSource41Zombie(d->kind))d->sourceBaseStatus41=uint8_t(status);else d->sourceStatusLevel=status;}
void StoreSpecialBaseStatus41(Zombie*z,int status)
{
 auto*d=GetNativeSourceZombieData(z);if(!d||!FusionUsesSource41Zombie(d->kind)||z->mNetGhost||z->mApp->NetIsClient())return;
 d->sourceBaseStatus41=uint8_t(d->kind==242&&status==4?0:d->kind==104&&status!=6?0:status);
}
int PaperStatus(const Zombie* z)
{return z->mZombiePhase==PHASE_NEWSPAPER_MADDENING?5:z->mZombiePhase==PHASE_NEWSPAPER_MAD?6:4;}
Reanimation* Body(const Zombie* z)
{return z&&z->mApp?z->mApp->ReanimationTryToGet(z->mBodyReanimID):nullptr;}
NativeSourceZombieCursor* Cursor(Zombie* z)
{auto* c=GetNativeContext(z->mBoard);return c?&c->sourceZombieCursors[z->mBoard->mZombies.DataArrayGetID(z)]:nullptr;}
bool ReadPhase(const Reanimation* body,float duration,FusionZombieClipPosition& p)
{
    if(!body||body->mDead||body->mLoopCount<0||!std::isfinite(body->mAnimTime)||body->mAnimTime<0||body->mAnimTime>1)return false;
    p={uint32_t(body->mLoopCount),body->mAnimTime*duration};return true;
}

bool TryNativeSubmarine343Delta(uint16_t kind,FusionZombieClipPosition a,FusionZombieClipPosition b,bool right,double projection,double& out)
{
 if(FusionSourceDriverA41Kind(kind))
 {if(!std::isfinite(projection)||a.seconds<0||b.seconds<0||a.seconds>2||b.seconds>2||b.loop<a.loop||(b.loop==a.loop&&b.seconds<a.seconds))return false;
  out=double(3.686f-4.89f)*(.5*(b.seconds-a.seconds)+double(b.loop-a.loop))*.25*projection*(right?-1:1);return std::isfinite(out);}
 if(kind==313)
 {if(!std::isfinite(projection)||a.seconds<0||b.seconds<0||a.seconds>1.0166667f||b.seconds>1.0166667f||b.loop<a.loop||(b.loop==a.loop&&b.seconds<a.seconds))return false;
  out=-2.4950002*(double(b.loop-a.loop)+(std::min)(double(b.seconds),1.)-(std::min)(double(a.seconds),1.))*.8*projection*(right?-1:1);return std::isfinite(out);}
 if(FusionSubmarineA41Kind(kind))
 {if(!std::isfinite(projection)||projection<=0||a.seconds<0||b.seconds<0||a.seconds>1||b.seconds>1||b.loop<a.loop||(b.loop==a.loop&&b.seconds<a.seconds))return false;
  // All three actual move clips are linear X -.18 -> -4.2825003,
  // on the prefab root scale .8; same native body loop owns the clock.
  out=-4.1025003*(double(b.loop-a.loop)+b.seconds-a.seconds)*.8*projection*(right?-1:1);return std::isfinite(out);}
 if(kind==14)return TryGetSpecialZombie269SubmarineRootDelta(a,b,right,.9*projection,out);
 const auto* g=FindFusionSourceGraph343(kind);if(!g||!std::isfinite(projection)||projection<=0)return false;
 for(uint8_t i=0;i<g->stateCount;++i)if(!std::strcmp(g->states[i].name,"walk")){double raw=0;if(!SourceRootDelta343(kind,i,{a.loop,a.seconds},{b.loop,b.seconds},raw))return false;out=raw*projection*(right?-1:1);return std::isfinite(out);}return false;
}
bool Factor(Zombie* z,float& factor)
{
    const auto* garlic=GetNativeZombieGarlicData(z);
    // Both paper classes inherit ordinary Zombie.MoveUpdate status factors.
    if(!TryGetNativeSourceZombieStatusSpeedFactor41(z,0,z->mChilledCounter>0,z->mIceTrapCounter>0,z->mButteredCounter>0,
        garlic&&FusionGarlicStopsWalking(*garlic),factor))return false;
    factor*=GetNativeWater268GrapSpeedFactor(z);return true;
}
bool EatingBlocked(Zombie* z)
{const auto* g=GetNativeZombieGarlicData(z);return z->IsImmobilizied()||(g&&FusionGarlicPreventsEating(*g));}
Plant* LockedPlant(Zombie* z,const NativeSourceZombieData& d)
{
    if(d.targetEntity!=NativeZombieTargetEntity::Plant||z->mMindControlled)return nullptr;
    auto* p=z->mBoard->mPlants.DataArrayTryToGet(d.targetGeneration);
    return p&&p->mNetId==d.targetId&&!p->mDead&&p->mIsOnBoard&&!p->mSquished&&p->mPlantHealth>0&&p->mRow==z->mRow&&
        !NativeNecroflame228_41(p)&&!NativeBatchPlantUntargetable(p)&&!NativeFireActionUntargetable(p)&&GetRectOverlap(z->GetZombieAttackRect(),p->GetPlantRect())>0?p:nullptr;
}
Zombie* LockedZombie(Zombie* z,const NativeSourceZombieData& d)
{
    if(d.targetEntity!=NativeZombieTargetEntity::Zombie)return nullptr;
    auto* t=z->mBoard->mZombies.DataArrayTryToGet(d.targetGeneration);
    return t&&t!=z&&t->mNetId==d.targetId&&!t->mDead&&!t->IsDeadOrDying()&&GetNativeFusionZombieHealth(t)>0&&
        t->mMindControlled!=z->mMindControlled&&t->mRow==z->mRow&&!t->IsFlying()&&!NativeWater268ZombieCaptured(t)&&
        GetRectOverlap(z->GetZombieAttackRect(),t->GetZombieRect())>0?t:nullptr;
}
void ClearTarget(Zombie* z)
{
    auto* d=GetNativeSourceZombieData(z);d->targetEntity=NativeZombieTargetEntity::None;d->targetId=0;d->targetGeneration=0;
    if(auto* c=Cursor(z))c->attackValid=false;z->StopEating();
}
}
bool IsNativeSpecialZombie269(const Zombie* z)
{const auto* d=GetNativeSourceZombieData(z);return z&&d&&FindSpecialZombie269Profile(d->kind)&&
    z->mBoard&&IsNativeFusionBoard(z->mBoard)&&z->mApp;}
namespace {
bool ReinforceSourcePaper41(Zombie* owner,uint8_t tier,bool commit)
{
    if(!owner||tier<1||tier>2||!FusionUsesSource41Zombie(82))return false;
    std::vector<uint32_t> targets;Zombie* z=nullptr;
    while(owner->mBoard->IterateZombies(z))
    {
        const auto* d=GetNativeSourceZombieData(z);
        if(z->mDead||z->mMindControlled||z->mRow!=owner->mRow||!d||!SpecialZombie269PaperModifierRecipient41(d->kind))continue;
        if(!FusionUsesSource41Zombie(d->kind)||d->sourcePaperArmor41>2)return false;
        const float next=(std::max)(0.f,d->sourceArmor41+float(50*int(tier)-50*int(d->sourcePaperArmor41)));
        if(!std::isfinite(next)||next>1000000)return false;
        targets.push_back(owner->mBoard->mZombies.DataArrayGetID(z));
    }
    if(commit)for(auto uid:targets)
    {auto* d=GetNativeSourceZombieData(owner->mBoard->mZombies.DataArrayTryToGet(uid));if(!d)return false;
     d->sourceArmor41=(std::max)(0.f,d->sourceArmor41+float(50*int(tier)-50*int(d->sourcePaperArmor41)));d->sourcePaperArmor41=tier;}
    return true;
}
bool CoachSourceBirthReady41(Zombie* owner)
{
    const auto* d=GetNativeSourceZombieData(owner);if(!d||d->kind!=81||owner->mMindControlled)return true;
    std::string why;return CanSpawnNativeGrassZombie284(owner->mBoard,3,&why);
}
void CoachSourceBirth41(Zombie* owner)
{
    if(owner->mMindControlled)return;
    NativeSourceZombieSpawnRequest r;r.kind=3;r.row=owner->mRow;r.fromWave=owner->mFromWave;r.positioned=true;
    r.shadowX=owner->mBoard->GetCellCenterX(0,r.row)+float((9.9+4.8)*kFusionBasePixelsX);
    if(auto* child=SpawnNativeSourceZombie(owner->mBoard,r))
    {if(auto* d=GetNativeSourceZombieData(child))d->originSpeed*=2.f;UpdateNativeDayZombie273Animation(child);}
}
}
float NativeSourceCoachPush41(const Zombie* target)
{
    const auto* d=GetNativeSourceZombieData(target);const auto* s=GetNativeDayZombie273(target);
    if(!d||!s||!FusionUsesSource41Zombie(d->kind)||!FusionDayZombie273Pole(d->kind)||s->status!=3||target->mMindControlled)return 0;
    float push=0;Zombie* z=nullptr;
    while(target->mBoard->IterateZombies(z))
    {const auto* c=GetNativeSourceZombieData(z);if(!c||c->kind!=81||!FusionUsesSource41Zombie(81)||z->mDead||z->IsDeadOrDying()||z->mMindControlled||z->mRow!=target->mRow)continue;
     push=(std::min)(push,PaperStatus(z)==6?-1.125f:-.5f);}
    return push;
}
namespace {
Plant* Submarine313Target(Zombie* owner)
{
    float ox=0,oy=0;if(!GetNativeSourceZombie269NodePoint(owner,"Shadow",ox,oy))return nullptr;
    // Actual SearchPlant enumerates cells from the left, then their source
    // plant list, and requires only a non-invisible plant left of the owner.
    // Reuse current native visibility projection; no plant/collider enable gate.
    for(int col=0;col<owner->mBoard->GetColumnCount();++col)
    {Plant* p=nullptr;while(owner->mBoard->IteratePlants(p))
     {if(p->mDead||!p->mIsOnBoard||p->mRow!=owner->mRow||p->mPlantCol!=col||!GetNativePlantData(p)||NativeNecroflame228_41(p)||NativeBatchPlantUntargetable(p)||NativeFireActionUntargetable(p))continue;
      float x=0,y=0;if(GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&x<ox)return p;}}
    return nullptr;
}
void Submarine313Phase(Zombie* z,uint8_t phase)
{
    auto* d=GetNativeSourceZombieData(z);d->submarinePhase313=phase;
    z->PlayZombieReanim("anim_drive",REANIM_LOOP,0,0);
    if(auto* c=Cursor(z))c->motionValid=false;
}
void Submarine313Shoot(Zombie* z)
{
    auto* d=GetNativeSourceZombieData(z);if(z->mMindControlled||SubmarineStatus31341(d)!=0)return;
    auto* target=Submarine313Target(z);if(!target)return;
    float tx=0,ty=0;if(!GetNativeSourcePlantNodePoint(target,"Shadow",tx,ty))return;
    const uint16_t pair[]={60,60};if(!CanAllocateNativeSourceZombieBatch280(z->mBoard,pair))return;
    const char* muzzle[]={"body/Submarine_damage/cannon_left/Shoot1","body/Submarine_damage/cannon_right/Shoot2"};
    auto* app=z->mApp;auto* b=z->mBoard;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
    for(unsigned n=0;n<2;++n)
    {
        float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,muzzle[n],x,y))return;
        const double dx=(tx+(n?.5:-.5)*kFusionBasePixelsX-x)/kFusionBasePixelsX;
        // Actual Lawnf.CalculateProjectileWithGravity B14CA0 takes a
        // flightTime, not an initial vertical velocity. Target velocity is0.
        const double dy=(y-ty)/GetNativeFusionPixelsY(b),t=2.5,g=-5;
        const double vx=dx/t,vy=(dy-g*.5*t*t)/t;
        if(!std::isfinite(vx)||!std::isfinite(vy))return;
        if(!SpawnNativeSourceProjectile60(b,z->mRow,x,y,float(vx),float(vy),0,-5))return;
        if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return;
    }
}
void UpdateSubmarine313(Zombie* z)
{
    auto* d=GetNativeSourceZombieData(z);auto& c=GetNativeContext(z->mBoard)->nextZombies343[d->instanceToken];
    if(!c.initialized||c.attributeTick==z->mBoard->mMainCounter||z->mBoard->mTimeStopCounter>0)return;
    c.attributeTick=z->mBoard->mMainCounter;float factor=0;if(!Factor(z,factor))return;
    // Source FixedUpdate changes status/rise only inside the last cell's X.
    if(!(z->mBoard->mMainCounter%2))
    {float x=0,y=0;if(GetNativeSourceZombie269NodePoint(z,"Shadow",x,y)&&x<z->mBoard->GetCellCenterX(z->mBoard->GetColumnCount()-1,z->mRow))
     {const int status=!z->mMindControlled&&Submarine313Target(z)?0:7;
      if(status!=SubmarineStatus31341(d)){SetSubmarineStatus31341(d,status);Submarine313Phase(z,status==0?1:3);}}}
    if((d->submarinePhase313==1||d->submarinePhase313==3))
        if(auto* body=Body(z);body&&body->mLoopCount>0)Submarine313Phase(z,d->submarinePhase313==1?2:0);
    const bool was=d->submarineShooting313;
    if(was)
    {
        const float before=d->submarineShootSeconds313;
        d->submarineShootSeconds313=(std::min)(1.f,before+.01f*2*d->originSpeed*factor);
        if(before<.5f&&d->submarineShootSeconds313>=.5f)Submarine313Shoot(z);
        if(d->submarineShootSeconds313>=1.f){d->submarineShooting313=false;d->submarineShootSeconds313=0;}
    }
    if(c.attributeCountdown>0)
    {c.attributeCountdown-=.01f;if(c.attributeCountdown<=0)
     {c.attributeCountdown=1.5f;if(SubmarineStatus31341(d)==0){d->submarineShooting313=true;d->submarineShootSeconds313=0;}}}
    UpdateNativeSpecialZombie269VehicleAnimation(z);
}
}
bool InitializeNativeSpecialZombie269(Zombie* z)
{
    if(!IsNativeSpecialZombie269(z))return false;if(!Host(z))return true;
    const auto kind=GetNativeSourceZombieData(z)->kind;
    if(kind==311){auto& c=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];c={};c.initialized=true;c.attributeCountdown=1.5f;}
    if(kind==313){auto* d=GetNativeSourceZombieData(z);SetSubmarineStatus31341(d,7);auto& c=GetNativeContext(z->mBoard)->nextZombies343[d->instanceToken];c={};c.initialized=true;c.attributeCountdown=1.5f;}
    if(Paper(z)){z->mZombiePhase=PHASE_NEWSPAPER_READING;StoreSpecialBaseStatus41(z,4);z->mSummonCounter=0;z->mBossHeadCounter=0;StartNativeSpecialZombie269Walk(z,0);}
    if(SourceGatlingPaper41Kind(kind)&&FusionUsesSource41Zombie(kind))
    {auto& c=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];c={};c.initialized=true;c.attributeCountdown=kind==300?1.f:1.5f;}
    if(kind==242&&FusionUsesSource41Zombie(242))
    {auto& clock=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];clock={};clock.initialized=true;}
    if(kind==82&&FusionUsesSource41Zombie(82)&&!ReinforceSourcePaper41(z,1,true))return false;
    if(FusionSourceDriverA41Kind(kind))LawnNet::NetPlaySourceSound284(z->mApp,76,.5f);
    if(FusionSubmarine343Kind(kind)||FusionSourceDriverA41Kind(kind)||kind==18)StartNativeSpecialZombie269Vehicle(z);
    return true;
}
bool BeginNativeSpecialZombie269PaperFall(Zombie* z)
{
    if(!IsNativeSpecialZombie269(z)||!Paper(z))return false;
    if(!Host(z)||z->IsDeadOrDying())return true;
    auto* body=Body(z);if(!body||!body->TrackExists("anim_gasp"))return true;
    if(GetNativeSourceZombieData(z)->kind==5&&!PlayNativeSourceZombieArmor284(z,false))return true;
    z->StopEating();z->mShieldType=SHIELDTYPE_NONE;z->mShieldHealth=0;z->mHasObject=false;
    z->mApp->PlayFoley(FOLEY_NEWSPAPER_RIP);
    z->mZombiePhase=PHASE_NEWSPAPER_MADDENING;StoreSpecialBaseStatus41(z,5);
    z->PlayZombieReanim("anim_gasp",REANIM_PLAY_ONCE_AND_HOLD,0,0);
    UpdateNativeSpecialZombie269Animation(z);
    return true; // Suppress stock DropShield particles and its end-of-clip Angry.
}
bool UpdateNativeSpecialZombie269Animation(Zombie* z)
{
    if(IsNativeSpecialZombie269Vehicle(z))return UpdateNativeSpecialZombie269VehicleAnimation(z);
    if(!IsNativeSpecialZombie269(z)||!Paper(z))return false;
    if(!Host(z)||z->IsDeadOrDying())return true;
    auto* body=Body(z);SpecialZombie269PaperClip clip;
    const auto* d=GetNativeSourceZombieData(z);float statusFactor=0;
    if(!body||body->mFrameCount<=0||!TryGetSpecialZombie269PaperClip(d->kind,PaperStatus(z),z->mIsEating,clip)||
       !Factor(z,statusFactor))return true;
    z->mOriginalAnimRate=body->mFrameCount*clip.speed*d->originSpeed*statusFactor*(d->sourcePaperReturning59?4.f:1.f)/clip.duration;
    body->mAnimRate=z->mOriginalAnimRate;return true;
}
bool HandleNativeReturningPaper59BoardEdge(Zombie* z)
{
    const auto* d=GetNativeSourceZombieData(z);
    if(!d||d->kind!=59||!FusionUsesSource41Zombie(59))return false;
    if(!Host(z)||z->IsDeadOrDying())return true;
    float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return true;
    const double sourceX=(x-z->mBoard->GetCellCenterX(0,z->mRow))/kFusionBasePixelsX-4.8;
    const double right=1.35*(z->mBoard->GetColumnCount()-1)-4.8+4;
    if(sourceX>right&&!z->mMindControlled)
    {
        const uint16_t child[]={59};
        if(!CanAllocateNativeSourceZombieBatch280(z->mBoard,child)||!CanRetireNativeSourceZombie313(z,2))return true;
        auto* app=z->mApp;auto* board=z->mBoard;const auto uid=board->mZombies.DataArrayGetID(z);
        const auto serial=GetNativeContextLifetimeSerial41(board);const auto epoch=GetNativeContext(board)->epoch;
        NativeSourceZombieSpawnRequest request;request.kind=59;request.row=z->mRow;request.fromWave=z->mFromWave;
        request.positioned=true;request.shadowX=float(board->GetCellCenterX(0,request.row)+(9.9+4.8)*kFusionBasePixelsX);request.withEffect=false;
        // Actual680950 births its real fresh self first, then Die2. Defaults
        // restore720body/720paper; this is not a teleport/health reset alias.
        if(!SpawnNativeSourceZombie(board,request))return true;
        if(app->mBoard==board&&GetNativeContextLifetimeSerial41(board)==serial&&GetNativeContext(board)&&GetNativeContext(board)->epoch==epoch)
            if(auto* live=board->mZombies.DataArrayTryToGet(uid);live&&!live->mDead)RetireNativeSourceZombie313(live,2);
        return true;
    }
    if(sourceX>right||sourceX< -10)
    {RetireNativeSourceZombie313(z,2);return true;}
    // Returning/MC branches use source deadRight, not stock backward x850.
    // Ordinary leftward reading retains the native house/lawnmower policy.
    return NativeSourceFacingRight41(z);
}
bool UpdateNativeSpecialZombie269(Zombie* z)
{
    if(!IsNativeSpecialZombie269(z))return false;if(!Host(z)||z->IsDeadOrDying())return true;
    if(Paper(z)&&z->mZombiePhase==PHASE_NEWSPAPER_MADDENING)
    {
        const auto* body=Body(z);
        if(body&&SpecialZombie269PaperAngryDue(body->mAnimTime))
        {
            // Actual losePaper event1.9166666, Paper.AngrySound35A050→status6.
            const auto kind=GetNativeSourceZombieData(z)->kind;
            if(kind==81&&FusionUsesSource41Zombie(81)&&!CoachSourceBirthReady41(z))return true;
            if(kind==82&&FusionUsesSource41Zombie(82)&&!z->mMindControlled&&!ReinforceSourcePaper41(z,2,false))return true;
            if(kind==242&&FusionUsesSource41Zombie(242))
            {auto& clock=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];clock.attributeCountdown=.1f;z->mSummonCounter=10;}
            if(kind==59&&FusionUsesSource41Zombie(59)){GetNativeSourceZombieData(z)->sourcePaperReturning59=true;(void)SetNativeSourceFacing41(z,true);}
            z->mZombiePhase=PHASE_NEWSPAPER_MAD;StoreSpecialBaseStatus41(z,6);z->mApp->PlayFoley(FOLEY_NEWSPAPER_RARRGH);
            if(kind==82&&FusionUsesSource41Zombie(82)&&!z->mMindControlled)(void)ReinforceSourcePaper41(z,2,true);
            if(kind==81&&FusionUsesSource41Zombie(81))CoachSourceBirth41(z);
            StartNativeSpecialZombie269Walk(z,0);UpdateNativeSpecialZombie269Animation(z);
        }
    }

    if(GetNativeSourceZombieData(z)->kind==311)
    {
        auto* d=GetNativeSourceZombieData(z);auto& c=GetNativeContext(z->mBoard)->nextZombies343[d->instanceToken];
        if(c.initialized&&c.attributeTick!=z->mBoard->mMainCounter&&z->mBoard->mTimeStopCounter<=0)
        {
            c.attributeTick=z->mBoard->mMainCounter;
            if(d->submarineShooting311)
            {
                const float before=d->submarineShootSeconds311;d->submarineShootSeconds311=(std::min)(.5f,before+.01f);
                if(before<.25f&&d->submarineShootSeconds311>=.25f&&!z->mMindControlled)
                {
                    float x=0,y=0,gx=0,gy=0;
                    if(GetNativeSourceZombie269NodePoint(z,"body/cannon_b/Shoot",x,y)&&NativeSourceGroundAnchor313(z,gx,gy))
                    {
                        FusionSourceObstacle313Spawn q;q.kind=FusionSourceObstacle313Kind::SpiderWeapon;q.ownerId=z->mNetId;q.ownerToken=d->instanceToken;
                        q.row=z->mRow;q.centerX=x;q.centerY=y;q.groundY=gy;q.renderOrder=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,z->mRow,0);q.spiderSubmarine311=true;
                        if(CanSpawnNativeSourceObstacle313(z->mBoard,q))
                        {const float vx=RandRangeFloat(-5.f,-4.f)+c.submarineVelocityX41,vy=RandRangeFloat(2.f,4.f);
                         if(auto* p=SpawnNativeSourceObstacle313(z->mBoard,q)){p->mVelX=vx*float(kFusionBasePixelsX*.01);p->mVelY=-vy*float(GetNativeFusionPixelsY(z->mBoard)*.01);}}
                    }
                }
                if(d->submarineShootSeconds311>=.5f){d->submarineShooting311=false;d->submarineShootSeconds311=0;}
            }
            c.attributeCountdown-=.01f;if(c.attributeCountdown<=0){c.attributeCountdown=1.5f;if(!z->mMindControlled){d->submarineShooting311=true;d->submarineShootSeconds311=0;}}
        }
    }
    if(GetNativeSourceZombieData(z)->kind==313)UpdateSubmarine313(z);
    if(GetNativeSourceZombieData(z)->kind==314&&FusionUsesSource41Zombie(314))
    {
        auto& timer=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];
        if(timer.initialized&&timer.attributeTick!=z->mBoard->mMainCounter&&z->mBoard->mTimeStopCounter<=0)
        {
            timer.attributeTick=z->mBoard->mMainCounter;timer.attributeCountdown-=.01f;
            if(timer.attributeCountdown<=0)
            {
                timer.attributeCountdown=.3f;
                if(!z->mMindControlled)
                {
                    float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return true;
                    Zombie* target=nullptr;
                    while(z->mBoard->IterateZombies(target))
                    {
                        auto* d=GetNativeSourceZombieData(target);if(!d||target->mDead||target->mMindControlled||d->originSpeed>=4.f)continue;
                        std::array<MiasmaPoint41,8> points{};uint8_t n=0;bool enabled=false,hit=false;
                        if(!QueryNativeMiasmaRootCollider41(target,points,n,enabled)||!enabled)continue;
                        for(unsigned i=0;i<n;++i){points[i].x=float((points[i].x-x)/kFusionBasePixelsX);points[i].y=float((points[i].y-y)/GetNativeFusionPixelsY(z->mBoard));}
                        if(!TryMiasmaCirclePolygon41(0,0,2,{points.data(),n},hit)||!hit)continue;
                        d->originSpeed+=d->originSpeed;d->sourceSpeedAura41=true;target->UpdateAnimSpeed();
                    }
                }
            }
        }
    }
    if(GetNativeSourceZombieData(z)->kind==211)
    {auto* d=GetNativeSourceZombieData(z);float hp=0;if(TryApplyFusionLandSubmarine343Drain(d->health,z->mBodyMaxHealth,z->mMindControlled,.01f,hp)){d->health=hp;z->mBodyHealth=NativeSourceZombieLivenessHealth(hp);}}
    return Paper(z)||IsNativeSpecialZombie269Vehicle(z); // Vehicle hooks suppress stock Zamboni AI.
}
bool GetNativeSpecialZombie269Presentation(const Zombie* z,const char*& clip,float& phase)
{
    if(!IsNativeSpecialZombie269(z))return false;const auto* body=Body(z);
    if(!body||!std::isfinite(body->mAnimTime)||body->mAnimTime<0||body->mAnimTime>1)return false;
    const auto kind=GetNativeSourceZombieData(z)->kind;
    if(const_cast<Zombie*>(z)->IsDeadOrDying())clip="die";
    else if(Paper(z))
    {SpecialZombie269PaperClip p;if(!TryGetSpecialZombie269PaperClip(kind,PaperStatus(z),z->mIsEating,p))return false;clip=p.name;}
    else if(kind==313){const auto phase=GetNativeSourceZombieData(z)->submarinePhase313;clip=phase==1?"rise":phase==2?"raised":phase==3?"sub":"move";}
    else if(FusionSourceDriverA41Kind(kind))clip=z->mFlatTires?"die":"walk";
    else clip=FusionSubmarine343Kind(kind)?"walk":z->mFlatTires?"die":GetNativeSourceZombieData(z)->health<float(z->mBodyMaxHealth)/3?"shake":"idle";
    phase=body->mAnimTime;return true;
}
bool GetNativeSpecialZombie269BodyStage(const Zombie* z,uint8_t& stage)
{const auto* d=GetNativeSourceZombieData(z);return d&&TryGetSpecialZombie269BodyStage(d->kind,d->health,z->mBodyMaxHealth,stage);}
bool GetNativeSpecialZombie269Status(const Zombie* z,int& status)
{if(!IsNativeSpecialZombie269(z))return false;
 if(const auto*d=GetNativeSourceZombieData(z);d&&FusionUsesSource41Zombie(d->kind)){status=z->mDead||const_cast<Zombie*>(z)->IsDeadOrDying()?1:d->sourceBaseStatus41;return true;}
 if(IsNativeSpecialZombie269Vehicle(z)){const auto* d=GetNativeSourceZombieData(z);status=z->mDead?1:d->kind==313?SubmarineStatus31341(d):0;return true;}
 if(!Paper(z))return false;
 status=const_cast<Zombie*>(z)->IsDeadOrDying()?1:
    GetNativeSourceZombieData(z)->kind==242?(PaperStatus(z)==4?0:PaperStatus(z)):
    GetNativeSourceZombieData(z)->kind==104?(PaperStatus(z)==6?6:0):PaperStatus(z);
 return true;}
bool StartNativeSpecialZombie269Walk(Zombie* z,int blend)
{
    if(!IsNativeSpecialZombie269(z)||!Paper(z))return false;if(!Host(z)||z->IsDeadOrDying())return true;
    if(z->mZombiePhase==PHASE_NEWSPAPER_MADDENING)return true;
    auto* body=Body(z);const char* track=PaperStatus(z)==6?"anim_walk_nopaper":"anim_walk";
    if(!body||!body->TrackExists(track))return true;
    z->PlayZombieReanim(track,REANIM_LOOP,blend,0);UpdateNativeSpecialZombie269Animation(z);
    if(auto* c=Cursor(z))
    {SpecialZombie269PaperClip clip;TryGetSpecialZombie269PaperClip(GetNativeSourceZombieData(z)->kind,PaperStatus(z),false,clip);
     c->motionValid=ReadPhase(body,clip.duration,c->motion);c->motionFrameStart=body->mFrameStart;c->attackValid=false;}
    return true;
}
bool MoveNativeSpecialZombie269Paper(Zombie* z)
{
    if(!IsNativeSpecialZombie269(z)||!Paper(z))return false;if(!Host(z))return true;
    if(z->IsDeadOrDying()){PublishNativeAnimatorRootPixels41(z,0,false);return true;}
    auto* c=Cursor(z);auto* body=Body(z);const auto* d=GetNativeSourceZombieData(z);SpecialZombie269PaperClip clip;
    if(!c||!body||!TryGetSpecialZombie269PaperClip(d->kind,PaperStatus(z),z->mIsEating,clip))return true;
    FusionZombieClipPosition now;if(!ReadPhase(body,clip.duration,now))return true;
    const bool walking=!z->mIsEating&&PaperStatus(z)!=5&&z->mHasHead&&!NativeWater268ZombieMovementHeld(z);
    double delta=0;const bool sampled=c->motionFrameStart==body->mFrameStart&&
       TryGetSpecialZombie269PaperRootDelta(d->kind,PaperStatus(z),c->motion,now,z->IsWalkingBackwards(),
           .26*kFusionBasePixelsX*z->mScaleZombie,delta);
    if(walking&&c->motionValid&&sampled&&std::isfinite(z->mPosX+delta))z->mPosX+=float(delta);
    PublishNativeAnimatorRootPixels41(z,delta,sampled&&!z->mIsEating&&NativeAnimatorRoot41TrackMatches(z,PaperStatus(z)==6?"anim_walk_nopaper":"anim_walk"));
    c->motion=now;c->motionFrameStart=body->mFrameStart;c->motionValid=walking;return true;
}
bool UpdateNativeSpecialZombie269PaperAttack(Zombie* z)
{
    if(!IsNativeSpecialZombie269(z)||!Paper(z))return false;if(!Host(z)||z->IsDeadOrDying())return true;
    auto* d=GetNativeSourceZombieData(z);auto* c=Cursor(z);auto* body=Body(z);
    if(!c||!body)return true;
    if(PaperStatus(z)==5||!z->mHasHead||NativeWater268ZombieMovementHeld(z)){ClearTarget(z);return true;}
    if(d->targetEntity==NativeZombieTargetEntity::None)
    {
        if(EatingBlocked(z))return true;
        if(auto* target=z->FindZombieTarget())
        {d->targetEntity=NativeZombieTargetEntity::Zombie;d->targetId=target->mNetId;d->targetGeneration=z->mBoard->mZombies.DataArrayGetID(target);}
        else if(!z->mMindControlled)if(auto* p=z->FindPlantTarget(ATTACKTYPE_CHEW))
        {d->targetEntity=NativeZombieTargetEntity::Plant;d->targetId=p->mNetId;d->targetGeneration=z->mBoard->mPlants.DataArrayGetID(p);}
        if(d->targetEntity==NativeZombieTargetEntity::None)return true;
        z->StartEating();UpdateNativeSpecialZombie269Animation(z);c->attackValid=ReadPhase(body,2,c->attack);
        c->attackFrameStart=body->mFrameStart;c->motionValid=false;return true;
    }
    if(!LockedPlant(z,*d)&&!LockedZombie(z,*d)){ClearTarget(z);return true;}
    FusionZombieClipPosition now;if(!ReadPhase(body,2,now))return true;uint32_t count=0;
    if(c->attackValid&&c->attackFrameStart==body->mFrameStart)TryCountSpecialZombie269PaperBites(d->kind,c->attack,now,count);
    c->attack=now;c->attackFrameStart=body->mFrameStart;c->attackValid=true;
    if(EatingBlocked(z))return true;
    for(uint32_t i=0;i<count;++i)
    {
        if(auto* p=LockedPlant(z,*d)){if(!HandleNativeBatchPlantEaten(z,p))z->EatPlant(p);}
        else if(auto* target=LockedZombie(z,*d))z->EatZombie(target);
        else {ClearTarget(z);break;}
        z->mApp->PlayFoley(FOLEY_CHOMP);
        if(!z->mIsEating||!z->mHasHead||EatingBlocked(z))break;
    }
    return true;
}
bool InitializeNativeSpecialZombie269PaperAddon(Zombie* z)
{
    if(!IsNativeSpecialZombie269(z)||(GetNativeSourceZombieData(z)->kind!=104&&GetNativeSourceZombieData(z)->kind!=242&&!SourceGatlingPaper41Kind(GetNativeSourceZombieData(z)->kind)))return false;
    if(z->mApp->ReanimationTryToGet(z->mSpecialHeadReanimID))return true;
    auto* body=Body(z);if(!body||!body->TrackExists("anim_head1"))return false;
    auto* head=z->mApp->AddReanimation(0,0,0,REANIM_PEASHOOTER);if(!head)return false;
    head->PlayReanim("anim_shooting",REANIM_PLAY_ONCE_AND_HOLD,0,0);head->mAnimTime=head->mLastFrameTime=1;head->mLoopCount=1;
    z->mSpecialHeadReanimID=z->mApp->ReanimationGetID(head);
    auto* track=body->GetTrackInstanceByName("anim_head1");
    if(!AttachReanim(track->mAttachmentID,head,0,0))
    {z->mApp->RemoveReanimation(z->mSpecialHeadReanimID);z->mSpecialHeadReanimID=REANIMATIONID_NULL;return false;}
    return true; // An actual attached native clock; source model supplies ALL visible art.
}
Projectile* CreateNativeSpecialZombie269PaperShot(Zombie* z,NativeSpecialZombie269NodeQuery query)
{
    if(!Host(z)||GetNativeSourceZombieData(z)->kind!=104||!query||z->IsDeadOrDying()||!z->mHasHead||z->mButteredCounter)return nullptr;
    float x=0,y=0;if(!query(z,"Zombie_head/Shoot",x,y)||!std::isfinite(x)||!std::isfinite(y))return nullptr;
    NativeProjectileData data;data.kind=3;data.damage=300;data.specialType=z->mMindControlled?0:9;data.isZombieBullet=!z->mMindControlled;
    if(FusionUsesSource41Zombie(104)){if(!PrepareNativeProjectileSource41(data,-1,z->mMindControlled?0:6))return nullptr;
      data.specialType=0;data.sourceShootByZombie41=true;}
    const auto motion=data.sourceRevision41?MOTION_STRAIGHT:z->mMindControlled?MOTION_STRAIGHT:MOTION_BACKWARDS;
    if(!NativeProjectileMetadataValid(data,PROJECTILE_PEA,motion)||!EnsureNativeProjectileVisuals(z->mBoard,3)||
       z->mBoard->mProjectiles.mSize>=z->mBoard->mProjectiles.mMaxSize)return nullptr;
    x+=float(.1*kFusionBasePixelsX);y+=float(.1*GetNativeFusionPixelsY(z->mBoard));
    auto* p=z->mBoard->AddProjectile(int(x-20),int(y-20),z->mRenderOrder-1,z->mRow,PROJECTILE_PEA);if(!p)return nullptr;
    p->mMotionType=motion;p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=0;p->mShadowY=y;
    p->mVelX=float((z->mMindControlled?1:-1)*.06*kFusionBasePixelsX);p->mVelY=p->mVelZ=p->mAccZ=0;
    p->mRotation=p->mRotationSpeed=0;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
    if(!AttachNativeProjectile(z->mBoard,p,data)){p->Die();return nullptr;}
    z->mApp->PlayFoley(FOLEY_THROW);
    LawnNet::NetTrace("Fusion Paper269 shot source=%u token=%u projectile=%u kind=3 way=%u hostile=%d damage=300",z->mNetId,GetNativeSourceZombieData(z)->instanceToken,p->mNetId,data.specialType,data.isZombieBullet?1:0);
    return p;
}
bool UpdateNativeSpecialZombie269PaperShoot(Zombie* z,NativeSpecialZombie269NodeQuery query)
{
    if(IsNativeSpecialZombie269(z)&&SourceGatlingPaper41Kind(GetNativeSourceZombieData(z)->kind)&&FusionUsesSource41Zombie(GetNativeSourceZombieData(z)->kind))
    {
        if(!Host(z)||z->IsDeadOrDying()||!query)return true;
        auto* data=GetNativeSourceZombieData(z);const auto kind=data->kind;
        auto* head=z->mApp->ReanimationTryToGet(z->mSpecialHeadReanimID);if(!head)return true;
        auto& c=GetNativeContext(z->mBoard)->nextZombies343[data->instanceToken];
        float factor=0;if(!Factor(z,factor))return true;const float speed=data->originSpeed*factor;
        head->mAnimRate=head->mFrameCount*3.f*speed/1.8333334f;
        if(c.initialized&&c.attributeTick!=z->mBoard->mMainCounter&&z->mBoard->mTimeStopCounter<=0)
        {
            c.attributeTick=z->mBoard->mMainCounter;
            if(c.paperGunEvent41)c.paperGunSeconds41+=.01f*3.f*speed;
            c.attributeCountdown-=.01f;
            if(c.attributeCountdown<=0)
            {
                const int status=PaperStatus(z);c.attributeCountdown=kind==300?.5f:status==6?.5f:1.5f;
                if((kind==300?status==6:status!=5))
                {head->PlayReanim("anim_shooting",REANIM_PLAY_ONCE_AND_HOLD,0,head->mAnimRate);z->mBossHeadCounter=1;}
                if(kind==302&&status==6){c.paperGunSeconds41=0;c.paperGunEvent41=1;}
            }
            z->mSummonCounter=int(std::ceil(c.attributeCountdown*100.f));
        }
        constexpr float events[]={.6666667f,1.f,1.3333334f,1.6666666f};
        while(z->mBossHeadCounter>=1&&z->mBossHeadCounter<=4&&head->mAnimTime>=events[z->mBossHeadCounter-1]/1.8333334f)
        {
            ++z->mBossHeadCounter;float x=0,y=0;
            if((kind!=300||PaperStatus(z)==6)&&!data->beforeDying&&!z->mButteredCounter&&query(z,"Zombie_head/Shoot",x,y))
                CreateNativeSourceNpcCherry41(z,z->mRow,x,y,kind==300?300:1000,0);
        }
        if(head->mLoopCount>0)z->mBossHeadCounter=0;
        if(kind==302&&c.paperGunEvent41==1&&c.paperGunSeconds41>=.16666667f)
        {
            c.paperGunEvent41=2;float x=0,y=0;
            if(!data->beforeDying&&!z->mButteredCounter&&query(z,"Zombie_paper_body/gun/Shoot2",x,y))CreateNativeSourceNpcCherry41(z,z->mRow,x,y,1800,6);
        }
        if(c.paperGunEvent41&&c.paperGunSeconds41>=.33333334f)c.paperGunEvent41=0;
        return true;
    }
    if(IsNativeSpecialZombie269(z)&&GetNativeSourceZombieData(z)->kind==242&&FusionUsesSource41Zombie(242))
    {
        if(!Host(z)||z->IsDeadOrDying())return true;
        auto* head=z->mApp->ReanimationTryToGet(z->mSpecialHeadReanimID);if(!head||!query)return true;
        auto* data=GetNativeSourceZombieData(z);auto& timer=GetNativeContext(z->mBoard)->nextZombies343[data->instanceToken];
        float factor=0;if(!Factor(z,factor))return true;
        head->mAnimRate=head->mFrameCount*2.f*data->originSpeed*factor/.8333333f;
        if(timer.initialized&&timer.attributeTick!=z->mBoard->mMainCounter&&z->mBoard->mTimeStopCounter<=0)
        {
            timer.attributeTick=z->mBoard->mMainCounter;
            if(timer.attributeCountdown>0)
            {
                timer.attributeCountdown-=.01f;
                if(timer.attributeCountdown<=0)
                {
                    timer.attributeCountdown=0;
                    if(!data->beforeDying)
                    {timer.attributeCountdown=.5f;head->PlayReanim("anim_shooting",REANIM_PLAY_ONCE_AND_HOLD,0,head->mAnimRate);z->mBossHeadCounter=1;}
                }
            }
            z->mSummonCounter=int(std::ceil(timer.attributeCountdown*100.f));
        }
        constexpr float events[]={.25f,.41666666f,.5833333f,.75f};
        while(z->mBossHeadCounter>=1&&z->mBossHeadCounter<=4&&head->mAnimTime>=events[z->mBossHeadCounter-1]/.8333333f)
        {
            ++z->mBossHeadCounter;
            // Sourcetransform remains queryable even when the normal gun
            // subtree is inactive after defaultAction; no active-node test.
            float x=0,y=0;
            if(!data->beforeDying&&!z->mButteredCounter&&query(z,"Zombie_head/GatlingPea_head/GatlingPea_mouth_overlay_1",x,y))
            {
                const int attack=GetNativeSourceZombieBiteDamage(z,400);const float scaled=float(attack)*2.5f;
                if(std::isfinite(scaled)&&scaled>=0&&double(scaled)<=2147483647.0)
                    CreateNativeSourceNpcDoom41(z,194,z->mRow,x,y,int(scaled));
            }
        }
        if(head->mLoopCount>0)z->mBossHeadCounter=0;
        return true;
    }
    if(!IsNativeSpecialZombie269(z)||GetNativeSourceZombieData(z)->kind!=104)return false;
    if(!Host(z)||z->IsDeadOrDying())return true;
    auto* head=z->mApp->ReanimationTryToGet(z->mSpecialHeadReanimID);if(!head||!query)return true;
    float factor=0;if(!Factor(z,factor))return true;
    const float speed=3*GetNativeSourceZombieData(z)->originSpeed*factor;
    head->mAnimRate=head->mFrameCount*speed;
    if(StepSpecialZombie269PaperShootCounter(z->mSummonCounter,PaperStatus(z)==6,z->mBoard->mTimeStopCounter>0,!z->mHasHead))
    {head->PlayReanim("anim_shooting",REANIM_PLAY_ONCE_AND_HOLD,0,head->mAnimRate);z->mBossHeadCounter=1;}
    // Callback follows the real additive clip even if base state changes.
    if(z->mBossHeadCounter==1&&head->mAnimTime>=.6666667f)
    {z->mBossHeadCounter=2;CreateNativeSpecialZombie269PaperShot(z,query);}
    if(head->mLoopCount>0)z->mBossHeadCounter=0;
    return true;
}
bool GetNativeSpecialZombie269AddonPose(const Zombie* z,const char*& clip,float& phase)
{
    if(const auto* d=GetNativeSourceZombieData(z);d&&d->kind==311){if(!d->submarineShooting311)return false;clip="shoot";phase=d->submarineShootSeconds311/.5f;return true;}
    if(const auto* d=GetNativeSourceZombieData(z);d&&d->kind==313){if(!d->submarineShooting313)return false;clip="shoot";phase=d->submarineShootSeconds313;return true;}
    if(!IsNativeSpecialZombie269(z)||(GetNativeSourceZombieData(z)->kind!=104&&GetNativeSourceZombieData(z)->kind!=242&&!SourceGatlingPaper41Kind(GetNativeSourceZombieData(z)->kind))||z->mBossHeadCounter<1||z->mBossHeadCounter>((GetNativeSourceZombieData(z)->kind==242||SourceGatlingPaper41Kind(GetNativeSourceZombieData(z)->kind))?5:2))return false;
    const auto* head=z->mApp->ReanimationTryToGet(z->mSpecialHeadReanimID);
    if(!head||!std::isfinite(head->mAnimTime)||head->mAnimTime<0||head->mAnimTime>1)return false;
    clip="shoot";phase=head->mAnimTime;return true;
}
void NativeSpecialZombie269Removing(Zombie* z)
{
    if(!IsNativeSpecialZombie269(z)||(GetNativeSourceZombieData(z)->kind!=104&&GetNativeSourceZombieData(z)->kind!=242&&!SourceGatlingPaper41Kind(GetNativeSourceZombieData(z)->kind)))return;
    z->mApp->RemoveReanimation(z->mSpecialHeadReanimID);z->mSpecialHeadReanimID=REANIMATIONID_NULL;
}
bool ApplyNativeSpecialZombie269CrashPlant(Zombie* z,Plant* p,bool caltrop,bool defended,int defense)
{
    const auto* d=GetNativePlantData(p);SpecialZombie269CrashPlan plan;
    if(!Host(z)||!p||!d||p->mBoard!=z->mBoard||p->mDead||!p->mIsOnBoard||p->mRow!=z->mRow||z->mMindControlled||
       !TryPlanSpecialZombie269Crash(GetNativeSourceZombieData(z)->kind,d->kind,caltrop,defended,defense,plan))return false;
    if(plan.action==SpecialZombie269CrashAction::Ignore)return true;
    if(plan.killByCaltrop&&!HandleNativeSpecialZombie269DriverCaltrop(z))return false;
    const bool sourceDriver=FusionSourceDriverA41Kind(GetNativeSourceZombieData(z)->kind);
    if(plan.action==SpecialZombie269CrashAction::Crush)p->Squish(z);
    else {ApplyNativeSourcePlantDamage(p,sourceDriver?int(uint32_t(GetNativeSourceZombieData(z)->sourceLevel41)*500U):plan.damage,sourceDriver?20:0);if(plan.knockRight)z->mPosX+=float(kFusionBasePixelsX)*(sourceDriver?.5f:1.f);}
    return true;
}
bool ApplyNativeSpecialZombie269CrashZombie(Zombie* z,Zombie* target)
{
    if(!Host(z)||!target||target->mBoard!=z->mBoard||target->mDead||target->IsDeadOrDying()||
       !SpecialZombie269CrashZombieAllowed(target->mRow==z->mRow,target->mMindControlled==z->mMindControlled,GetNativeFusionZombieStatus(target)))return false;
    if(FusionSourceDriverA41Kind(GetNativeSourceZombieData(z)->kind))return ApplyNativeSourceTypedDamage41(target,4,20*GetNativeSourceZombieData(z)->sourceLevel41,268,false);
    return ApplyNativeSpecialZombie269VehicleDamage4(target,20);
}
bool ApplyNativeSpecialZombie269VehicleDamage4(Zombie* target,int damage)
{
    if(!target||damage<0||!target->mApp||!target->mBoard||target->mDead||target->mNetGhost||
       target->mApp->NetIsClient()||!IsNativeFusionBoard(target->mBoard)||
       !CanApplyNativeFusionGameplay(target->mBoard))return false;
    // Zombie.TakeDamage38A5A0 case4 bypasses second armor, then applies first
    // armor/body normally. This is native1U, NOT source squash11's instant kill.
    target->TakeDamage(damage,1U);return true;
}
bool HandleNativeSpecialZombie269DriverCaltrop(Zombie* z)
{
    if(!Host(z))return false;
    if(FusionSubmarine343Kind(GetNativeSourceZombieData(z)->kind))return true; // Source base slot50=30F780 is empty.
    auto* data=GetNativeSourceZombieData(z);
    if(FusionSourceDriverA41Kind(data->kind))
    {
        if(data->health>=float(z->mBodyMaxHealth/3))return ApplyNativeSourceTypedDamage41(z,4,z->mBodyMaxHealth/3,-1,false);
        if(data->beforeDying)return true;
        if(z->mZombieAge>(std::numeric_limits<int>::max)()-200||!CanRetireNativeSourceZombie313(z,2))return false;
        data->beforeDying=true;z->mFlatTires=true;z->mVelX=0;z->mSummonCounter=z->mZombieAge+200;
        if(auto* body=Body(z);body&&body->TrackExists("anim_wheelie1"))z->PlayZombieReanim("anim_wheelie1",REANIM_PLAY_ONCE_AND_HOLD,0,0);
        UpdateNativeSpecialZombie269VehicleAnimation(z);return true;
    }
    if(data->kind!=18)return false;
    if(z->mFlatTires)return true;
    SpecialZombie269CaltropPlan plan;
    if(!TryPlanSpecialZombie269DriverCaltrop(GetNativeSourceZombieData(z)->health,z->mBodyMaxHealth,plan))return false;
    if(plan.damage)z->TakeDamage(plan.damage,0U);
    else
    {
        if(z->mZombieAge>(std::numeric_limits<int>::max)()-200)return false;
        // Source keeps its positive HP/head, disables the collider, and invokes
        // DieAndExplode in2s even if its animation is buttered. Native actor age
        // is the only clock; mPhaseCounter is not repurposed or double-ticked.
        z->mFlatTires=true;z->mVelX=0;z->mPhaseCounter=0;z->mSummonCounter=z->mZombieAge+200;
        z->mZombiePhase=PHASE_ZAMBONI_FLAT;
        if(auto* body=Body(z);body&&body->TrackExists("anim_wheelie1"))
            z->PlayZombieReanim("anim_wheelie1",REANIM_PLAY_ONCE_AND_HOLD,0,0);
        UpdateNativeSpecialZombie269VehicleAnimation(z);
    }
    return true;
}
bool MoveNativeSpecialZombie269Driver(Zombie* z,float currentSpeed,bool behind)
{
    if(!Host(z)||GetNativeSourceZombieData(z)->kind!=18)return false;float vx=0;
    if(!TryGetSpecialZombie269DriverVelocity(z->mMindControlled,z->mFlatTires,behind,currentSpeed,vx))return false;
    // Normal-D2 has no sloping source Board. Caller skips stock walking and
    // UpdateZamboni: its speed/ice-anchor law differs from source35E530.
    z->mVelX=std::abs(vx)*float(kFusionBasePixelsX)*.01f;
    z->mPosX+=vx*float(kFusionBasePixelsX)*.01f;z->mX=int(z->mPosX);return true;
}

bool IsNativeSpecialZombie269Vehicle(const Zombie* z)
{const auto* d=GetNativeSourceZombieData(z);return IsNativeSpecialZombie269(z)&&d&&(FusionSubmarine343Kind(d->kind)||FusionSourceDriverA41Kind(d->kind)||d->kind==18);}
bool NativeSubmarine343SourceInWater(const Zombie* z)
{const auto* d=GetNativeSourceZombieData(z);return d&&FusionSubmarine343Kind(d->kind);}
bool NativeSpecialZombie269VehicleTerrainValid(const Zombie* z)
{
    if(!IsNativeSpecialZombie269Vehicle(z)||z->mRow<0||z->mRow>=GetNativeFusionRowCount(z->mBoard))return false;
    const auto kind=GetNativeSourceZombieData(z)->kind;const auto terrain=z->mBoard->mPlantRow[z->mRow];
    if((kind==14||kind==200||FusionSubmarineA41Kind(kind))&&UseNativeSourceDirect362(z->mBoard))
        return terrain==PLANTROW_NORMAL||terrain==PLANTROW_POOL;
    return terrain==((kind==14||kind==200||FusionSubmarineA41Kind(kind))?PLANTROW_POOL:PLANTROW_NORMAL);
}
bool NativeSpecialZombie269VehicleColliderEnabled(const Zombie* z)
{return IsNativeSpecialZombie269Vehicle(z)&&!z->mDead&&!((GetNativeSourceZombieData(z)->kind==18||FusionSourceDriverA41Kind(GetNativeSourceZombieData(z)->kind))&&z->mFlatTires);}
bool StartNativeSpecialZombie269Vehicle(Zombie* z)
{
    if(!IsNativeSpecialZombie269Vehicle(z))return false;if(!Host(z)||!NativeSpecialZombie269VehicleTerrainValid(z))return true;
    auto* body=Body(z);if(!body||!body->TrackExists("anim_drive"))return true;
    if(z->mFlatTires)return true; // A walk request cannot cancel source Invoke("DieAndExplode",2).
    z->mIsEating=false;z->mZombiePhase=PHASE_ZOMBIE_NORMAL;z->mZombieHeight=HEIGHT_ZOMBIE_NORMAL;
    z->mInPool=z->mBoard->mPlantRow[z->mRow]==PLANTROW_POOL;
    z->PlayZombieReanim("anim_drive",REANIM_LOOP,0,0);UpdateNativeSpecialZombie269VehicleAnimation(z);
    if(auto* c=Cursor(z))
    {SpecialZombie269PaperClip clip;if(!TryGetSpecialZombie269VehicleClip(GetNativeSourceZombieData(z)->kind,false,clip))return true;c->motionFrameStart=body->mFrameStart;c->motionValid=ReadPhase(body,clip.duration,c->motion);c->attackValid=false;}
    return true;
}
bool UpdateNativeSpecialZombie269VehicleAnimation(Zombie* z)
{
    if(!IsNativeSpecialZombie269Vehicle(z))return false;if(!Host(z))return true;
    auto* body=Body(z);const auto* d=GetNativeSourceZombieData(z);SpecialZombie269PaperClip clip;float factor=0;
    if(!body||body->mFrameCount<=0||!TryGetSpecialZombie269VehicleClip(d->kind,z->mFlatTires,clip,d->health<float(z->mBodyMaxHealth)/3))return true;
    if(d->kind==313){const auto p=d->submarinePhase313;clip={p==1?"rise":p==2?"raised":p==3?"sub":"move",p==0?1.0166667f:2.f,p==1||p==3?2.f:p==2?1.f:.5f};}
    if(!TryGetNativeSourceZombieStatusSpeedFactor41(z,0,FusionSubmarine343Kind(d->kind)&&z->mChilledCounter>0,FusionSubmarine343Kind(d->kind)&&z->mIceTrapCounter>0,
        z->mButteredCounter>0,false,factor))return true;
    factor*=GetNativeWater268GrapSpeedFactor(z);
    z->mOriginalAnimRate=body->mFrameCount*clip.speed*d->originSpeed*factor*((d->kind==312||d->kind==314)?2.f:1.f)/clip.duration;body->mAnimRate=z->mOriginalAnimRate;
    return true;
}
bool NativeSpecialZombie269VehicleTouchesRect(const Zombie* z,NativeSpecialZombie269NodeQuery query,
    double left,double top,double width,double height)
{
    if(!NativeSpecialZombie269VehicleColliderEnabled(z)||!query)return false;float x=0,y=0;
    if(!query(z,"",x,y))return false;

    const auto kind=GetNativeSourceZombieData(z)->kind;
    if(kind==200||kind==211||FusionSubmarineA41Kind(kind)||FusionSourceDriverA41Kind(kind))
    {FusionAnimationBoxCollider303 box;if(!GetNativeSourceZombieBox313(z,box)||!box.enabled||!box.nodeActive)return false;
     FusionContactQuad321 q;for(size_t i=0;i<4;++i)q[i]={x+60*z->mScaleZombie*box.corners[i][0],y-60*z->mScaleZombie*box.corners[i][1]};
     const float l=float(left),t=float(top),r=float(left+width),bottom=float(top+height);return FusionContactQuads321(q,{{{l,t},{r,t},{r,bottom},{l,bottom}}});}
    return SpecialZombie269VehicleTouchesRect(GetNativeSourceZombieData(z)->kind,x,y,z->mScaleZombie,z->mMindControlled,
        kFusionBasePixelsX,GetNativeFusionPixelsY(z->mBoard),left,top,width,height);
}
bool MoveNativeSpecialZombie269Vehicle(Zombie* z,NativeSpecialZombie269NodeQuery query)
{
    if(!IsNativeSpecialZombie269Vehicle(z))return false;if(!Host(z)||!NativeSpecialZombie269VehicleTerrainValid(z))return true;
    const auto* d=GetNativeSourceZombieData(z);
    if(FusionSourceDriverA41Kind(d->kind)&&d->beforeDying){z->mVelX=0;if(auto* c=Cursor(z))c->motionValid=false;return true;}
    if(d->kind==313&&d->submarinePhase313!=0){PublishNativeAnimatorRootPixels41(z,0,false);if(auto* c=Cursor(z))c->motionValid=false;return true;}
    if(d->kind==18)
    {
        if(z->mFlatTires){z->mVelX=0;return true;}
        float frontX=0,frontY=0;if(!query||!query(z,"Zombie_zamboni_wheel_1",frontX,frontY)||!std::isfinite(frontX))return true;
        // Source Board.Update resets an absent ice road to sourceX35. Native
        // BOARD_ICE_START is a different integer renderer boundary.
        const float boundary=z->mBoard->mIceTimer[z->mRow]>0?float(z->mBoard->mIceMinX[z->mRow]):
            float(z->mBoard->GetCellCenterX(0,0)+(35+4.8)*kFusionBasePixelsX);
        return MoveNativeSpecialZombie269Driver(z,.8f,frontX<boundary);
    }
    auto* c=Cursor(z);auto* body=Body(z);if(!c||!body)return true;FusionZombieClipPosition now;
    SpecialZombie269PaperClip clip;if(!TryGetSpecialZombie269VehicleClip(d->kind,false,clip)||!ReadPhase(body,clip.duration,now))return true;
    double delta=0;
    if(d->kind==311)GetNativeContext(z->mBoard)->nextZombies343[d->instanceToken].submarineVelocityX41=0;
    const bool sampled=c->motionFrameStart==body->mFrameStart&&TryNativeSubmarine343Delta(d->kind,c->motion,now,z->mMindControlled,kFusionBasePixelsX*z->mScaleZombie,delta);
    if(c->motionValid&&!NativeWater268ZombieMovementHeld(z)&&sampled&&std::isfinite(z->mPosX+delta))
    {z->mPosX+=float(delta);if(d->kind==311)GetNativeContext(z->mBoard)->nextZombies343[d->instanceToken].submarineVelocityX41=float(delta/(.01*kFusionBasePixelsX));}
    PublishNativeAnimatorRootPixels41(z,delta,sampled&&NativeAnimatorRoot41TrackMatches(z,"anim_drive"));
    // Existing source-root native projection, not an unmeasured assertion of
    // Unity's builtin root-motion world-scale parity. No visual root translation.
    c->motion=now;c->motionFrameStart=body->mFrameStart;c->motionValid=true;z->mX=int(z->mPosX);return true;
}
bool UpdateNativeSpecialZombie269VehicleContacts(Zombie* z,NativeSpecialZombie269NodeQuery query,NativeSpecialZombie269PlantTraits traits)
{
    if(!IsNativeSpecialZombie269Vehicle(z))return false;if(!Host(z)||!NativeSpecialZombie269VehicleTerrainValid(z)||
        !NativeSpecialZombie269VehicleColliderEnabled(z)||!query)return true;
    // Source OnTriggerStay is a physics callback (.02s), not every native.01s
    // Update. The existing actor age supplies that cadence without a new clock.
    if(z->mBoard->mMainCounter%2)return true;
    if(!z->mMindControlled)
    {
        std::vector<uint32_t> hits;Plant* p=nullptr;
        while(z->mBoard->IteratePlants(p))if(!p->mDead&&p->mIsOnBoard&&GetNativePlantData(p)&&p->mRow==z->mRow&&NativeSourcePlantColliderEnabled(p))
        {const auto r=p->GetPlantRect();if(NativeSpecialZombie269VehicleTouchesRect(z,query,r.mX,r.mY,r.mWidth,r.mHeight))hits.push_back(z->mBoard->mPlants.DataArrayGetID(p));}
        for(auto id:hits)if((p=z->mBoard->mPlants.DataArrayTryToGet(id))&&!p->mDead)
        {
            bool caltrop=false,nut=false;int level=0;
            if(!traits||!traits(p,caltrop,nut,level))continue; // Unavailable source traits cannot fall back to stock crushing.
            ApplyNativeSpecialZombie269CrashPlant(z,p,caltrop,nut,level);
            if(!NativeSpecialZombie269VehicleColliderEnabled(z))break;
        }
    }
    if(NativeSpecialZombie269VehicleColliderEnabled(z))
    {
        std::vector<uint32_t> hits;Zombie* t=nullptr;
        while(z->mBoard->IterateZombies(t))if(t!=z&&!t->mDead&&!t->IsDeadOrDying()&&t->mRow==z->mRow&&
            t->mMindControlled!=z->mMindControlled&&!NativeWater268ZombieCaptured(t))
        {const auto r=t->GetZombieRect();if(NativeSpecialZombie269VehicleTouchesRect(z,query,r.mX,r.mY,r.mWidth,r.mHeight))hits.push_back(z->mBoard->mZombies.DataArrayGetID(t));}
        for(auto id:hits)if((t=z->mBoard->mZombies.DataArrayTryToGet(id))&&!t->mDead)ApplyNativeSpecialZombie269CrashZombie(z,t);
    }
    return true;
}
bool DieNativeSpecialZombie269Vehicle(Zombie* z,NativeSpecialZombie269VehicleFx effect)
{
    if(!IsNativeSpecialZombie269Vehicle(z))return false;if(!Host(z))return true;
    if(FusionSubmarineA41Kind(GetNativeSourceZombieData(z)->kind)||FusionSourceDriverA41Kind(GetNativeSourceZombieData(z)->kind)){RetireNativeSourceZombie313(z,2);return true;}
    float x=0,y=0;if(!effect||!z->GetShadowCenter(x,y))return true;
    const uint16_t particle=FusionSubmarine343Kind(GetNativeSourceZombieData(z)->kind)?35:36;
    if(!effect(z,particle,x,y-float(.6*GetNativeFusionPixelsY(z->mBoard))))return true;
    z->mVelX=0;z->mSummonCounter=0;
    // Shared native retirement runs existing tags, parent links and wave counts.
    // Source900 children are MC: source DropItem/GardenRNG branches are skipped.
    // Enemy native DropLoot is the same bounded adaptation as existing source
    // walkers; full source DropItem/Garden/strength accounting is not claimed.
    if(z->mMindControlled)z->DieNoLoot();else z->DieWithLoot();return true;
}
bool UpdateNativeSpecialZombie269VehiclePendingDeath(Zombie* z,NativeSpecialZombie269VehicleFx effect)
{
    if(!IsNativeSpecialZombie269Vehicle(z)||(GetNativeSourceZombieData(z)->kind!=18&&!FusionSourceDriverA41Kind(GetNativeSourceZombieData(z)->kind))||!z->mFlatTires)return false;
    if(!Host(z))return true;
    if(z->mSummonCounter>0&&z->mZombieAge>=z->mSummonCounter)DieNativeSpecialZombie269Vehicle(z,effect);
    return true;
}
bool ApplyNativeSpecialZombie269VehicleBodyDamage(Zombie* z,int damage,NativeSpecialZombie269VehicleFx effect)
{
    if(!IsNativeSpecialZombie269Vehicle(z))return false;
    if(!Host(z)||damage<0)return true;
    auto* d=GetNativeSourceZombieData(z);const float before=d->health,after=before-float(damage);if(!std::isfinite(after))return true;
    d->health=after;z->mBodyHealth=NativeSourceZombieLivenessHealth(after);z->mJustGotShotCounter=25;
    if(d->kind==18&&after<=0)DieNativeSpecialZombie269Vehicle(z,effect);
    else if(d->kind==18&&after<float(z->mBodyMaxHealth)/3&&before>=float(z->mBodyMaxHealth)/3)
    {
        if(auto* body=Body(z);body&&body->TrackExists("anim_wheelie1"))z->PlayZombieReanim("anim_wheelie1",REANIM_LOOP,0,0);
        UpdateNativeSpecialZombie269VehicleAnimation(z);
    }
    // Submarine.BodyTakeDamage only subtracts and changes children. Its inherited
    // Update checks (int)HP<1 on the next real update, without native limb loss.
    return true;
}
bool CreateNativeSpecialZombie269IceRoad(Zombie* z,NativeSpecialZombie269NodeQuery query)
{
    if(!IsNativeSpecialZombie269Vehicle(z)||GetNativeSourceZombieData(z)->kind!=18)return false;
    if(!Host(z)||!NativeSpecialZombie269VehicleTerrainValid(z)||!query)return true;
    float x=0,y=0;if(!query(z,"Zombie_zamboni_4",x,y)||!std::isfinite(x))return true;
    // Source inherited event355730: lower the boundary and refresh30s. Native
    // Board.UpdateIce owns the only timer and peer serialization of this road.
    if(x<z->mBoard->mIceMinX[z->mRow])z->mBoard->mIceMinX[z->mRow]=int(std::floor(x));
    z->mBoard->mIceTimer[z->mRow]=3000;return true;
}

}
