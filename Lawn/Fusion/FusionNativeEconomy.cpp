#include "FusionNativeEconomy.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeVisual.h"
#include "FusionNativeEffects269.h"
#include "FusionNative.h"
#include "FusionNativeProducer.h"
#include "FusionNativeDefender.h"
#include "../Plant.h"
#include "../Board.h"
#include "../Net/NetCommon.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/TodCommon.h"
namespace LawnFusion
{
namespace
{
NativePlantData* Host(Plant* p)
{
    auto* d=GetNativePlantData(p);
    return d&&IsFusionEconomyBatchKind(d->kind)&&p->mApp&&!p->mApp->NetIsClient()&&!p->mNetGhost&&
        p->mApp->mBoard==p->mBoard&&!p->mDead&&p->mIsOnBoard?d:nullptr;
}
}
namespace {
bool GoldSunflowerAttribute41(const NativePlant41Key&key){
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);d->sourceAttributeCount41=(std::min)(200,d->sourceAttributeCount41+1);
 SourceAttributeClock41 next;if(TryAssignSourceAttributeCountdown41(d->sourceAttribute41,1,next))d->sourceAttribute41=next;return true;
}
void GoldSunflowerContinue41(Plant*p){
 auto*d=GetNativePlantData(p);if(d->sourceAttributeCount41<=0){d->sourceGoldSunflowerWait41=-1;return;}
 LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(3+Sexy::Rand(2)),.3f,1);
 EmitNativeSourceSun(p,1,false);--d->sourceAttributeCount41;d->sourceGoldSunflowerWait41=.1f;
}
}
bool UpdateNativeSourceGoldSunflower41(Plant*p){
 const auto*d0=GetNativePlantData(p);if(!d0||d0->kind!=1188||!FusionUsesSource41Plant(1188))return false;
 auto*d=Host(p);if(!d||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(d->sourceSkillRemaining41>0)d->sourceSkillRemaining41=(std::max)(0.f,d->sourceSkillRemaining41-.01f);
 if(d->sourceGoldSunflowerWait41>=0){d->sourceGoldSunflowerWait41-=.01f;if(d->sourceGoldSunflowerWait41<=0)GoldSunflowerContinue41(p);}
 if(!(p=ResolveNativeAttributePlant41(key)))return true;
 if(!NativePlantDisabled363(p))AdvanceNativeAttributeClock41(p,.01f,GoldSunflowerAttribute41);
 if((p=ResolveNativeAttributePlant41(key)))GetNativePlantData(p)->idleSeconds+=.01f;return true;
}
bool InitializeNativeEconomyPlant(Plant* p)
{
    const auto* current=GetNativePlantData(p);
    if(!current||!IsFusionEconomyBatchKind(current->kind))return false;
    auto* d=Host(p);if(!d)return true;
    if(d->kind==1188&&FusionUsesSource41Plant(1188)){
        d->animationSpeed=RandRangeFloat(.9f,1.1f);d->sourceAttribute41={true,5.f,-1.f,0,false,0};d->sourceAttributeCount41=0;d->sourceSkillRemaining41=0;d->sourceGoldSunflowerWait41=-1;
        p->mLaunchCounter=p->mLaunchRate=p->mStateCountdown=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);d->productionTicks=d->pendingProductionTicks=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->batchMode=0;d->idleSeconds=0;d->shootSeconds=-1;return true;
    }
    if(IsNativeDefender(p))InitializeNativeDefender(p);
    d->animationSpeed=RandRangeFloat(.9f,1.1f);
    InitializeNativeProducer(p);
    d->batchShotCount=0;d->batchRageTicks=d->batchBagCount=0;d->batchMode=0;
    p->SetSleeping(false);p->mWakeUpCounter=0;p->mDoSpecialCountdown=0;
    if(d->kind==1031)
    {
        p->mStateCountdown=kFusionSunShroomGrowthTicks;
        p->mState=STATE_SUNSHROOM_SMALL;
    }
    else if(d->kind==1188)
    {
        p->mStateCountdown=kFusionGoldSunflowerInitialTicks;
        p->mLaunchCounter=0;p->mLaunchRate=0;p->mTargetX=-1;
        d->productionTicks=p->mStateCountdown;d->pendingProductionTicks=0;
    }
    LawnNet::NetTrace("Fusion native Economy init plant=%u kind=%u attribute=%d producer=%d tick=%d",
        p->mNetId,d->kind,p->mStateCountdown,d->productionTicks,p->mBoard->mMainCounter);
    return true;
}
bool UpdateNativeEconomyPlant(Plant* p)
{
    if(UpdateNativeSourceGoldSunflower41(p))return true;
    const auto* current=GetNativePlantData(p);
    if(!current||!IsFusionEconomyBatchKind(current->kind))return false;
    auto* d=Host(p);
    if(!d||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING||p->mPlantHealth<=0||p->mSquished)return true;
    // Plant::Update has already advanced the actual attribute countdown once.
    if(d->kind==1031&&d->batchMode==0&&p->mStateCountdown==0)
    {
        d->batchMode=1;d->shootSeconds=0;p->mState=STATE_SUNSHROOM_BIG;
        if(FusionUsesSource41Plant(1031)&&LawnNet::NetSourceSound284Ready(p->mApp,56))
            LawnNet::NetPlaySourceSound284(p->mApp,56,.5f,1.f);
        LawnNet::NetTrace("Fusion native Economy grew plant=%u kind=1031 tick=%d",p->mNetId,p->mBoard->mMainCounter);
    }
    if(d->kind!=1188){UpdateNativeProducer(p);return true;}
    if(p->mStateCountdown==0)
    {
        if(d->batchShotCount<kFusionGoldSunflowerMaximumCharges)++d->batchShotCount;
        p->mStateCountdown=kFusionGoldSunflowerCycleTicks;
        LawnNet::NetTrace("Fusion native Economy charged plant=%u count=%u tick=%d",p->mNetId,d->batchShotCount,p->mBoard->mMainCounter);
    }
    // The command can start this native countdown earlier in the same Board
    // tick. Advance at most once on each subsequent simulation tick.
    if(d->batchMode&&p->mTargetX!=p->mBoard->mMainCounter)
    {
        p->mTargetX=p->mBoard->mMainCounter;
        if(p->mLaunchCounter>0)--p->mLaunchCounter;
        if(!p->mLaunchCounter)
        {
            if(!d->batchShotCount)d->batchMode=0;
            else if(EmitNativeSourceSun(p,1)){--d->batchShotCount;p->mLaunchCounter=10;}
            else p->mLaunchCounter=1;
        }
    }
    d->productionTicks=p->mStateCountdown;d->pendingProductionTicks=p->mLaunchCounter;
    return true;
}
bool TryActivateNativeEconomySkill(Plant* p)
{
    auto* d=Host(p);
    if(d&&d->kind==1188&&FusionUsesSource41Plant(1188)){
        if(d->sourceSkillRemaining41>0||!CanApplyNativeFusionGameplay(p->mBoard))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
        float x=0,y=0;if(GetNativeSourcePlantNodePoint(p,"",x,y))SpawnNativeSourceEffect269(p->mBoard,69,x,y-float(.75*GetNativeFusionPixelsY(p->mBoard)),p->mRenderOrder,true);
        RecoverNativeSourcePlant41(p,p->mPlantMaxHealth);p=ResolveNativeAttributePlant41(key);if(!p)return true;LawnNet::NetPlaySourceSound284(p->mApp,66,.5f,1);
        GoldSunflowerContinue41(p);if((p=ResolveNativeAttributePlant41(key)))GetNativePlantData(p)->sourceSkillRemaining41=float(GetNativePlantData(p)->sourceAttributeCount41)*.1f;return true;
    }
    if(!d||(d->kind!=1188&&d->kind!=1137)||p->mEatenFlashCountdown>0||
        !CanApplyNativeFusionGameplay(p->mBoard))return false;
    if(d->kind==1188&&d->batchShotCount&&
        !FusionProducerCanFitCallback(p->mBoard->mCoins.mSize,p->mBoard->mCoins.mMaxSize,1))return false;
    p->mPlantHealth=p->mPlantMaxHealth;
    if(d->kind==1137)p->mEatenFlashCountdown=200;
    else
    {
        if(d->batchShotCount)
        {
            if(!EmitNativeSourceSun(p,1))return false;
            --d->batchShotCount;d->batchMode=1;p->mLaunchCounter=10;
            p->mTargetX=p->mBoard->mMainCounter;
        }
        p->mEatenFlashCountdown=static_cast<int>(d->batchShotCount)*10;
        d->pendingProductionTicks=p->mLaunchCounter;
    }
    LawnNet::NetTrace("Fusion native Economy skill plant=%u kind=%u charges=%u pending=%d flash=%d tick=%d",
        p->mNetId,d->kind,d->batchShotCount,p->mLaunchCounter,p->mEatenFlashCountdown,p->mBoard->mMainCounter);
    return true;
}
bool UpdateNativeEconomyPhase(Plant* p)
{
    const auto* current=GetNativePlantData(p);
    if(!current||!IsFusionEconomyBatchKind(current->kind))return false;
    auto* d=Host(p);if(!d)return true;
    d->idleSeconds+=.01f;
    if(d->kind==1031&&d->shootSeconds>=0)
    {
        d->shootSeconds+=.01f;
        if(d->shootSeconds>=.5f/d->animationSpeed)d->shootSeconds=-1;
    }
    return true;
}
bool GetNativeEconomyVisualPose(const Plant* p,const char*& state,float& seconds)
{
    const auto* d=GetNativePlantData(p);
    if(!d||d->kind!=1031)return false;
    state=d->batchMode?"idle2":"idle";seconds=d->idleSeconds;
    if(d->batchMode&&d->shootSeconds>=0&&d->shootSeconds<.5f/d->animationSpeed)
    {state="grow";seconds=d->shootSeconds;}
    return true;
}
}
