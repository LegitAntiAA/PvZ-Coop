#include "../Net/NetPresentation.h"
#include "FusionNativeSeaLantern267.h"
#include "FusionNativeLantern41.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeReactive41.h"
#include "FusionNativePoison.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeSourceClock313.h"
#include "FusionSeaLantern267Rules.h"
#include "FusionNative.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeDefender.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeVisual.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeCold.h"
#include "FusionSourceBamboo41Rules.h"
#include "FusionNativeFire.h"
#include "FusionMiasmaCollision41.h"
#include "../Zombie.h"
#include <vector>
#include <bit>
#include <cmath>
#include <limits>
#include "../Plant.h"
#include "../Board.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/TodCommon.h"
namespace LawnFusion
{
namespace
{
bool Current(const Plant* p)
{
    const auto* d=GetNativePlantData(p);
    return p&&d&&(d->kind==1078||(FusionUsesSource41Plant(d->kind)&&SourceLantern41Kind(d->kind)))&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&
        IsNativeFusionBoard(p->mBoard)&&p->mIsOnBoard&&!p->mDead&&p->mPlantHealth>0&&
        p->mSeedType==GetNativeSeedForPlant(d->kind);
}
bool Host(const Plant* p){return Current(p)&&!p->mNetGhost&&!p->mApp->NetIsClient();}
}
bool IsNativeSourceLantern41Plant(const Plant* p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceLantern41Kind(d->kind);}

#include "FusionSourceLanternLight316_41.inc"
#include "FusionSourceUltimatePlantern949_41.inc"
namespace {
bool SourceLanternWorld41(const Plant* p)
{return p&&p->mBoard&&p->mApp&&p->mApp->mBoard==p->mBoard&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
bool SourceLanternTouch41(Plant* p,Zombie* z)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)return false;
 // Source1338 shoot Transform4025901758691103, prefab SHA7cae4f43...:
 // this field points at the body child, not a node named Shoot.
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Plantern_body/Plantern_body_1",x,y))return false;
 std::array<MiasmaPoint41,8> points{};uint8_t n=0;bool active=false;
 if(!QueryNativeMiasmaRootCollider41(z,points,n,active)||!active)return false;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
 for(unsigned i=0;i<n;++i){points[i].x=(points[i].x-x)/px;points[i].y=(points[i].y-y)/py;}
 bool hit=false;return TryMiasmaCirclePolygon41(0,0,1.5f,{points.data(),n},hit)&&hit;
}
bool SourceLanternAttribute41(const NativePlant41Key& key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);
 if(key.kind==1078){
  if(!(d->batchMode&1)){d->batchMode|=1;d->shootSeconds=0;LawnNet::NetPlaySourceSound284(key.app,56,.5f,1);}
  return true;
 }
 if(key.kind==1309){
  if(auto*c=EditNativeAttributeClock41(p)){SourceAttributeClock41 next;if(TryAssignSourceAttributeCountdown41(*c,15.f,next))*c=next;}
  int light=0;if(QueryNativeSourceTerrainLight41(key.board,p->mPlantCol,p->mRow,light)&&light>1){const int64_t amount=int64_t(light-1)*150;if(amount<=(std::numeric_limits<int>::max)())RecoverNativeDefender41(p,int(amount));}
  return true;
 }
 if(auto*c=EditNativeAttributeClock41(p)){SourceAttributeClock41 next;if(TryAssignSourceAttributeCountdown41(*c,key.kind==1341?3.f:1.f,next))*c=next;}
 if(key.kind==1341){
  std::vector<NativePlant41Key> receivers;Plant* q=nullptr;
  while(key.board->IteratePlants(q))if(!q->mDead&&std::abs(q->mPlantCol-p->mPlantCol)<=1&&std::abs(q->mRow-p->mRow)<=1){
   const auto* target=GetNativePlantData(q);if(!target||target->kind!=1199)continue;
   NativePlant41Key receiver;if(CanChargeNativeSourceDoomTorch41(q,3.f)&&TryBindNativePlant41(q,receiver))receivers.push_back(receiver);
  }
  for(auto ref:receivers){if(!ResolveNativeAttributePlant41(key))return true;if(auto*q=ResolveNativeAttributePlant41(ref))ChargeNativeSourceDoomTorch41(q,3.f);}
  return true;
 }
 if(key.kind!=1338)return true;
 auto* context=GetNativeContext(key.board);auto& seen=context->sourceIceLanternTargets41[key.fullUid];
 for(auto it=seen.begin();it!=seen.end();){auto*z=key.board->mZombies.DataArrayTryToGet(*it);if(!z||z->mDead)it=seen.erase(it);else ++it;}
 struct Victim {uint32_t uid,token;};std::vector<Victim> targets;Zombie*z=nullptr;
 while(key.board->IterateZombies(z)){
  const auto* zd=GetNativeSourceZombieData(z);
  if(!zd||z->mDead||z->mMindControlled||std::abs(z->mRow-p->mRow)>1||!SourceBamboo41LandStatus(GetNativeFusionZombieStatus(z))||!SourceLanternTouch41(p,z))continue;
  if(FusionZombieControlPolicy41(zd->kind,FusionControlOperation41::SetCold)==FusionControlVirtual41::Held||!CanApplyNativeSourceTypedDamage41(z,4,20,key.kind,false))continue;
  if(z->mIceTrapCounter>0&&!seen.count(key.board->mZombies.DataArrayGetID(z))&&FusionZombieControlPolicy41(zd->kind,FusionControlOperation41::SetFreeze)==FusionControlVirtual41::Held)continue;
  targets.push_back({key.board->mZombies.DataArrayGetID(z),zd->instanceToken});
 }
 for(auto ref:targets){
  if(!(p=ResolveNativeAttributePlant41(key)))return true;
  z=key.board->mZombies.DataArrayTryToGet(ref.uid);const auto* zd=GetNativeSourceZombieData(z);if(!z||z->mDead||!zd||zd->instanceToken!=ref.token)continue;
  ApplyNativeColdSlowFor41(z,150,0);
  if(!(p=ResolveNativeAttributePlant41(key)))return true;
  z=key.board->mZombies.DataArrayTryToGet(ref.uid);zd=GetNativeSourceZombieData(z);if(!z||z->mDead||!zd||zd->instanceToken!=ref.token)continue;
  if(z->mIceTrapCounter>0&&!GetNativeContext(key.board)->sourceIceLanternTargets41[key.fullUid].count(ref.uid)){
   ApplyNativeColdFreeze(z,500,0);
   if(!ResolveNativeAttributePlant41(key))return true;
   GetNativeContext(key.board)->sourceIceLanternTargets41[key.fullUid].insert(ref.uid);
  }
  if(!(p=ResolveNativeAttributePlant41(key)))return true;
  z=key.board->mZombies.DataArrayTryToGet(ref.uid);zd=GetNativeSourceZombieData(z);
  if(z&&!z->mDead&&zd&&zd->instanceToken==ref.token)ApplyNativeSourceTypedDamage41(z,4,20,key.kind,false);
 }
 return true;
}
bool InitializeSourceLantern41(Plant* p)
{
 if(!IsNativeSourceLantern41Plant(p))return false;if(p->mNetGhost||p->mApp->NetIsClient())return true;
 if(!SourceLanternWorld41(p))return true;auto*d=GetNativePlantData(p);
 if((d->kind==982||d->kind==949)&&!InitializeNativeSourcePlantLight31641(p))return false;
 if(d->kind==949&&!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0.f))return false;
 if(d->kind==1195||d->kind==1309)InitializeNativeDefender(p);else d->animationSpeed=RandRangeFloat(.9f,1.1f);d->idleSeconds=0;d->shootSeconds=-1;
 d->batchMode=2;d->batchShotCount=0;d->batchRageTicks=d->batchBagCount=0;
 d->productionTicks=d->pendingProductionTicks=0;d->sourceAttribute41={};d->sourceAttributeCount41=0;d->sourceFurnace41={};
 if(SourceLantern41ClockKind(d->kind))d->sourceAttribute41={true,d->kind==1078?30.f:d->kind==1309?15.f:d->kind==949?3.f:1.f,-1.f,0.f,false,0};
 p->mStateCountdown=d->kind==1195?50:0;p->mDoSpecialCountdown=p->mShootingCounter=p->mDisappearCountdown=0;p->mState=STATE_READY;
 p->SetSleeping(false);p->mWakeUpCounter=0;
 LawnNet::NetPlaySourceSound284(p->mApp,85,.5f,1);
 return true;
}
}
bool QueryNativeSourceTerrainLight41(const Board* b,int col,int row,int& out)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||!IsNativeFusionBoard(b)||!b->IsValidGridCell(col,row))return false;
 int64_t sum=0;Plant*p=nullptr;
 while(const_cast<Board*>(b)->IteratePlants(p)){
  const auto*d=GetNativePlantData(p);if(!d)continue;
  int radius=0,weight=0;
  if(FusionUsesSource41Plant(d->kind)&&d->kind==937&&d->sourceLaserUmbrella937_41.registered){radius=1;weight=1;}
  else if(FusionUsesSource41Plant(d->kind)&&SourceLantern41Kind(d->kind)){
   if(!(d->batchMode&2))continue;radius=d->kind==1195?0:d->kind==982||d->kind==1078&&(d->batchMode&1)?2:1;weight=d->kind==1379||d->kind==982?3:1;
  }else if(!p->mDead&&p->mIsOnBoard&&p->mPlantHealth>0){
   if(d->kind==20){radius=1;weight=1;}
   else if(d->kind==1078){radius=FusionSeaLantern267LightRadius(d->batchMode);weight=radius?1:0;}
  }
  if(weight&&std::abs(p->mPlantCol-col)<=radius&&std::abs(p->mRow-row)<=radius)sum+=weight;
 }
 if(sum>2147483647)return false;out=int(sum);return true;
}
void RemoveNativeSourceLantern41(Plant* p)
{
 if(!IsNativeSourceLantern41Plant(p)||p->mNetGhost||p->mApp->NetIsClient())return;
 if(auto*d=GetNativePlantData(p))d->batchMode&=uint8_t(~2u);
 if(auto*c=GetNativeContext(p->mBoard))c->sourceIceLanternTargets41.erase(p->mBoard->mPlants.DataArrayGetID(p));
}
bool ChargeNativeSourceDoomPlantern41(Plant* p,int value)
{
 if(!IsNativeSourceLantern41Plant(p)||GetNativePlantData(p)->kind!=1341||p->mNetGhost||p->mApp->NetIsClient()||!SourceLanternWorld41(p))return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||ResolveNativeAttributePlant41(key)!=p)return false;
 auto*d=GetNativePlantData(p);d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)+uint32_t(value));return true;
}

bool InitializeNativeSeaLantern267Plant(Plant* p)
{
    if(InitializeSourceLantern41(p))return true;
    if(!Current(p))return false;if(!Host(p))return true;
    auto* d=GetNativePlantData(p);const auto* definition=FusionFindPlant(1078);
    if(!definition||!definition->hasStats)return false;
    p->mPlantMaxHealth=p->mPlantHealth=definition->maxHealth;
    p->mStateCountdown=kFusionSeaLantern267GrowthTicks;p->mState=STATE_NOTREADY;
    p->mDoSpecialCountdown=p->mDisappearCountdown=p->mShootingCounter=0;
    p->SetSleeping(false);p->mWakeUpCounter=0;
    d->animationSpeed=RandRangeFloat(.9f,1.1f);d->shootSeconds=-1;d->idleSeconds=0;
    d->batchShotCount=0;d->batchRageTicks=d->batchBagCount=0;d->batchMode=0;
    d->productionTicks=p->mStateCountdown;d->pendingProductionTicks=0;
    LawnNet::NetTrace("Fusion native SeaLantern267 init plant=%u token=%u growth=%d radius=1 tick=%d sourceFX40=Pending",
        p->mNetId,d->instanceToken,p->mStateCountdown,p->mBoard->mMainCounter);
    return true;
}
bool UpdateNativeSeaLantern267Plant(Plant* p)
{
    if(!Current(p))return false;if(!Host(p)||!CanApplyNativeFusionGameplay(p->mBoard)||p->mSquished)return true;
    auto* d=GetNativePlantData(p);
    if(IsNativeSourceLantern41Plant(p)){if(SourceLanternWorld41(p)&&SourceLantern41ClockKind(d->kind))AdvanceNativeAttributeClock41(p,.01f,SourceLanternAttribute41);return true;}
    // Plant::Update already decremented the single native attribute countdown.
    if(!d->batchMode&&!p->mStateCountdown)
    {
        d->batchMode=1;d->shootSeconds=0;
        LawnNet::NetTrace("Fusion native SeaLantern267 grew plant=%u token=%u radius=2 tick=%d sourceFX40=Pending",
            p->mNetId,d->instanceToken,p->mBoard->mMainCounter);
    }
    d->productionTicks=p->mStateCountdown;return true;
}
bool UpdateNativeSeaLantern267Phase(Plant* p)
{
    if(!Current(p))return false;if(!Host(p)||!CanApplyNativeFusionGameplay(p->mBoard)||p->mSquished)return true;
    auto* d=GetNativePlantData(p);d->idleSeconds+=.01f;
    if(d->shootSeconds>=0)
    {d->shootSeconds+=.01f;if(d->shootSeconds>=1.f/d->animationSpeed)d->shootSeconds=-1;}
    return true;
}
bool GetNativeSeaLantern267VisualPose(const Plant* p,const char*& state,float& seconds)
{
    if(!Current(p))return false;const auto* d=GetNativePlantData(p);
    const bool grown=IsNativeSourceLantern41Plant(p)?d->kind==1078&&(d->batchMode&1):d->batchMode!=0;
    state=grown?"idle2":"idle";seconds=d->idleSeconds;
    if(grown&&d->shootSeconds>=0){state="grow";seconds=d->shootSeconds;}
    return true;
}
int NativeSeaLantern267LightRadius(const Plant* p)
{return Current(p)?(IsNativeSourceLantern41Plant(p)?(GetNativePlantData(p)->kind==1078&&(GetNativePlantData(p)->batchMode&1)?2:1):FusionSeaLantern267LightRadius(GetNativePlantData(p)->batchMode)):0;}
}
