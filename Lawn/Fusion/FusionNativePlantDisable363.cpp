#include "FusionNativeKelpRemainder41.h"
#include "FusionNativeThornsAloes1409_41.h"
#include "FusionNativeSolarLunar41.h"
#include "FusionNativePotMove41.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeFurnace41.h"
#include "FusionNativeCabbageCannon41.h"
#include "FusionNative.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativeProducer.h"
#include "FusionNativeFire.h"
#include "FusionNativeBasePlants.h"
#include "FusionNativeDefender.h"
#include "FusionShooterTiming.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeLobber.h"
#include "FusionNativeShooterBatch.h"
#include "../Net/NetCommon.h"
#include "FusionCatalog.h"
#include "../Plant.h"
#include "../Board.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/Reanimator.h"
#include <algorithm>
#include <cmath>
#include <utility>
namespace LawnFusion {namespace {
uint32_t UID(const Plant* p){return p&&p->mBoard?p->mBoard->mPlants.DataArrayGetID(const_cast<Plant*>(p)):0;}
bool World(const Plant* p){return p&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mDead&&p->mIsOnBoard&&GetNativePlantData(p)&&IsNativeSourceWorld313(p->mBoard);}
std::array<uint32_t,8> Clocks(const Plant* p)
{return {uint32_t(p->mBodyReanimID),uint32_t(p->mHeadReanimID),uint32_t(p->mHeadReanimID2),uint32_t(p->mHeadReanimID3),uint32_t(p->mBlinkReanimID),uint32_t(p->mLightReanimID),uint32_t(p->mSleepingReanimID),uint32_t(p->mSpecialReanimID)};}
void RestoreIntervals(Plant* p)
{
 if(IsNativeSourceKelpCore41(p)){(void)RestoreNativeSourceKelpCoreClock41(p);return;}
 if(auto*d=GetNativePlantData(p);d&&FusionUsesSource41Plant(d->kind)&&SourcePotPlainLobber41Kind(d->kind)&&d->sourceAttack41.policy==SourcePlantAttack41Policy::PlainPlant){
  const auto*t=FindFusionShooterTimingProfile(d->kind);if(t){auto live=*t;live.attackIntervalSeconds=d->sourceAttack41.interval;
   int ticks=0;if(TryGetFusionShooterCycleTicks(live,1.f,ticks))p->mLaunchCounter=ticks;}return;
 }
 if(!p->mIsOnBoard)if(auto*d=GetNativePlantData(p);d&&FusionUsesSource41Plant(d->kind)&&d->sourceAttack41.policy!=SourcePlantAttack41Policy::Unbound){
  auto next=d->sourceAttack41;if(TrySourceMutableAttackReenabled41(next))d->sourceAttack41=std::move(next);return;
 }
 if(auto*d=GetNativePlantData(p);d&&FusionUsesSource41Plant(d->kind)&&d->sourceAttack41.policy==SourcePlantAttack41Policy::Shooter){
  if(IsNativeSourceThornsAloes1409_41(p))(void)RestoreNativeSourceThornsAloes1409Clock41(p);
  if(IsNativeSourceSolarLunar41(p))(void)RestoreNativeSourceSolarLunarClock41(p);
  if(IsNativeSourceCabbageCannon41(p))(void)RestoreNativeSourceCabbageCannonClock41(p);
  else if(IsNativeSourceHamburger243Plant41(p))(void)RestoreNativeSourceHamburger243Clock41(p);
  else if(IsNativeSourceCactus4_41Plant(p))(void)RestoreNativeSourceCactus4_41Clock(p);
  else if(IsNativeSourceShooterGrowth3_41Plant(p))(void)RestoreNativeSourceShooterGrowth3_41Clock(p);
  else if(IsNativeSourceShooterTail5_41(p))(void)RestoreNativeSourceShooterTail5Clock41(p);
  else if(IsNativeSourceJalaGatling312_41(p))(void)RestoreNativeSourceJalaGatling312Clock41(p);
  else if(IsNativeSourceBambooDragon979_41(p))(void)RestoreNativeSourceBambooDragon979Clock41(p);
  else if(IsNativeSourceDirectTail8Plant41(p))(void)RestoreNativeSourceDirectTail8Clock41(p);
  else if(IsNativeSourceSniperLeaves41Plant(p))(void)RestoreNativeSourceSniperLeaves41Clock(p);
  else if(IsNativeSourceSeaMelee5Plant41(p))(void)RestoreNativeSourceSeaMelee5Clock41(p);
  else if(IsNativeSourceShooter33Plant41(p))(void)RestoreNativeSourceShooter33Clock41(p);
  else{auto next=d->sourceAttack41;if(TrySourceMutableAttackReenabled41(next))d->sourceAttack41=std::move(next);}
  return;
 }
 if(const auto*d=GetNativePlantData(p);d&&FusionUsesSource41Plant(d->kind)&&FindSourceThrower41(d->kind)){
  if(!RestoreNativeSourceThrower8_41AttackClock(p))LawnNet::NetTrace("Fusion source Thrower re-enable clock binding failed id=%u",p->mNetId);
  return;
 }
 if(auto*d=GetNativePlantData(p);d&&FusionUsesSource41Plant(d->kind)&&(d->kind==1350||d->kind==1007)){
  auto next=d->sourceAttack41;if(TrySourceMutableAttackReenabled41(next))d->sourceAttack41=std::move(next);
  return; // Actual plain Plant.TryBeActive copies interval to countdown.
 }
 if(IsNativeSource1425Plant41(p)||IsNativeSource930Plant41(p))
 {
  if(!RestoreNativeSource1425AttackClock41(p))LawnNet::NetTrace("Fusion source1425 re-enable clock binding failed id=%u",p->mNetId);
  return;
 }
 auto* d=GetNativePlantData(p);const auto* def=d?FusionFindPlant(d->kind):nullptr;if(!d||!def)return;
 // Preserve active animation/digest/special state. Reset only the existing
 // standard launch counter bound by its native initializer (no RNG call).
 if(p->mLaunchRate>0&&!IsNativeChomper(p))if(const auto* t=FindFusionShooterTimingProfile(d->kind);t&&t->attackIntervalSeconds>0)
 {int ticks=0;if(TryGetFusionShooterCycleTicks(*t,1.f,ticks))p->mLaunchCounter=ticks;}
 if(const auto* producer=FindFusionProducerProfile(d->kind))
 {int ticks=0;if(TryGetFusionProducerInitialTicks(*producer,producer->intervalSeconds,ticks)){if(d->kind==1000)d->productionTicks=ticks;else p->mLaunchCounter=ticks;d->productionTicks=ticks;}}
}
}
bool NativePlantDisabled363(const Plant* p)
{const auto* d=World(p)?GetNativePlantData(p):nullptr;return d&&(d->sourceManualDisableCount41>0||!d->disable363.empty());}
namespace {
bool ManualImmune363(const Plant*p)
{
 const auto*d=GetNativePlantData(p);uint32_t tags=0;
 if(!d||!TryGetNativeSourcePlantTags41(p,tags))return true;
 // Actual Plant.CheckOrActive: flying, ice, fire or these five source IDs.
 return (tags&((1u<<0)|(1u<<17)|(1u<<18)))||d->kind==222||d->kind==251||d->kind==255||d->kind==1179||d->kind==1459;
}
}
bool CanDisableNativeManualPlant363(const Plant*p)
{
 if(!World(p)||p->mNetGhost||p->mApp->NetIsClient())return false;
 const auto*d=GetNativePlantData(p);uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return false;
 return ManualImmune363(p)||(d->sourceManualDisableCount41>=0&&int64_t(d->sourceManualDisableCount41)+d->disable363.size()<INT32_MAX&&p->mApp->ReanimationTryToGet(p->mBodyReanimID));
}
bool DisableNativeManualPlant363(Plant*p)
{
 if(!CanDisableNativeManualPlant363(p))return false;
 if(ManualImmune363(p)){NativeSource41DefenderTryDisabled(p);return true;}auto*d=GetNativePlantData(p);auto*c=GetNativeContext(p->mBoard);if(!d||!c)return false;
 auto&state=c->plantDisables363[UID(p)];state.epoch=c->epoch;state.lastTick=p->mBoard->mMainCounter;state.clocks=Clocks(p);
 ++d->sourceManualDisableCount41;ApplyNativePlantDisable363Color(p);NativeSource41DefenderTryDisabled(p);return true;
}
bool ActivateNativeManualPlant363(Plant*p)
{
 // TriggerExit also reaches the still-allocated Plant after SetActive(false).
 // Preserve its actual counter while held, without requiring on-board render.
 if(!p||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!GetNativePlantData(p)||!IsNativeSourceWorld313(p->mBoard))return false;
 uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return false;
 // Actual TryBeActive first returns for CheckOrActive or Animator.speed1.
 if(ManualImmune363(p))return true;auto*d=GetNativePlantData(p);if(!d||d->sourceManualDisableCount41<=0)return true;
 --d->sourceManualDisableCount41;
 if(!d->sourceManualDisableCount41&&d->disable363.empty()){RestoreIntervals(p);ApplyNativePlantDisable363Color(p);}return true;
}
bool NativeSourcePlantAnimatorStopped36341(const Plant*p)
{return p&&!p->mDead&&GetNativePlantData(p)&&(NativePlantDisabled363(p)||p->mIsAsleep);}
bool ForceActivateNativeSourcePlant36341(Plant*p)
{
 if(!World(p)||p->mNetGhost||p->mApp->NetIsClient())return false;
 auto*d=GetNativePlantData(p);if(!FusionUsesSource41Plant(d->kind))return false;
 if(!NativeSourcePlantAnimatorStopped36341(p))return true;
 d->sourceManualDisableCount41=0;d->disable363.clear();
 if(p->mIsAsleep){p->SetSleeping(false);p->mWakeUpCounter=0;}
 RestoreIntervals(p);ApplyNativePlantDisable363Color(p);ReconcileNativePlantDisables363(p->mBoard);return true;
}
bool CanDisableNativePlant363(const Plant* p)
{
 if(!World(p)||p->mNetGhost||p->mApp->NetIsClient())return false;const auto* d=GetNativePlantData(p);
 if(IsNativeSourceThornsAloes1409_41(p)||FusionSourcePlantDisable363Immune(d->kind))return true;
 return FusionPlantDisable363ViewValid(d->disable363)&&d->disable363.size()<65535&&p->mApp->ReanimationTryToGet(p->mBodyReanimID)!=nullptr;
}
bool DisableNativePlant363(Plant* p,uint16_t ticks)
{
 NativeSource41DefenderTryDisabled(p); // Pot virtual TryBeDisable always resets AttributeCountdown after the base attempt.
 if(!ticks||ticks>kFusionSnowBallDisable363Ticks||!CanDisableNativePlant363(p))return false;(void)ChargeNativeSourceThornsAloes1409_41(p);auto* d=GetNativePlantData(p);if(IsNativeSourceThornsAloes1409_41(p)||FusionSourcePlantDisable363Immune(d->kind))return true;
 // Source TryBeDisable multiplies its delay by.25 when FindPineFunrce is true.
 if(FusionUsesSource41Plant(d->kind)&&NativeSourcePlantFurnaceProtected41(p))ticks=uint16_t((uint32_t(ticks)+3u)/4u);
 std::vector<uint16_t> next;if(!TryAddFusionPlantDisable363(d->disable363,next,ticks))return false;
 auto* c=GetNativeContext(p->mBoard);if(!c)return false;auto& state=c->plantDisables363[UID(p)];state.epoch=c->epoch;state.lastTick=p->mBoard->mMainCounter;state.clocks=Clocks(p);d->disable363=std::move(next);ApplyNativePlantDisable363Color(p);return true;
}
void ReconcileNativePlantDisables363(Board* b)
{
 auto* c=GetNativeContext(b);if(!c||!IsNativeSourceWorld313(b))return;
 for(auto i=c->plantDisables363.begin();i!=c->plantDisables363.end();)
 {auto* p=b->mPlants.DataArrayTryToGet(i->first);if(!NativePlantDisabled363(p)||i->second.epoch!=c->epoch){if(i->second.epoch==c->epoch&&World(p))ApplyNativePlantDisable363Color(p);i=c->plantDisables363.erase(i);}else{ i->second.clocks=Clocks(p);++i;}}
 Plant* p=nullptr;while(b->IteratePlants(p))if(NativePlantDisabled363(p))
 {auto& state=c->plantDisables363[UID(p)];state.epoch=c->epoch;state.clocks=Clocks(p);ApplyNativePlantDisable363Color(p);}
}
void UpdateNativePlantDisables363(Board* b)
{
 if(!b||!b->mApp||b->mApp->NetIsClient()||b->mPaused||b->mApp->mGameScene!=SCENE_PLAYING||!IsNativeSourceWorld313(b))return;
 ReconcileNativePlantDisables363(b);auto* c=GetNativeContext(b);if(!c)return;
 for(auto& [uid,state]:c->plantDisables363)
 {if(state.lastTick==b->mMainCounter)continue;state.lastTick=b->mMainCounter;auto* p=b->mPlants.DataArrayTryToGet(uid);auto* d=GetNativePlantData(p);if(!d||!NativePlantDisabled363(p))continue;
  bool active=false;if(!TickFusionPlantDisable363(d->disable363,active))continue;
  if(active&&!d->sourceManualDisableCount41){RestoreIntervals(p);ApplyNativePlantDisable363Color(p);}}
 ReconcileNativePlantDisables363(b);
}
bool NativePlantDisable363HoldsClock(const Reanimation* r)
{
 auto* b=gLawnApp?gLawnApp->mBoard:nullptr;const auto* c=GetNativeContext(b);if(!r||r->mDead||!c||!IsNativeSourceWorld313(b))return false;
 for(const auto& [uid,state]:c->plantDisables363)
 {const auto* p=b->mPlants.DataArrayTryToGet(uid);if(state.epoch!=c->epoch||!NativePlantDisabled363(p))continue;
  // A legitimate status/level callback may replace a native role between
  // Board reconciliation and the holder's update. Resolve its CURRENT full
  //R IDs here, so a fresh blink/head never advances one unheld frame.
  for(auto id:Clocks(p))if(id&&b->mApp->ReanimationTryToGet(ReanimationID(id))==r)return true;}
 return false;
}
void ApplyNativePlantDisable363Color(Plant* p)
{if(!World(p))return;const int gray=NativePlantDisabled363(p)?128:255;for(auto id:Clocks(p))if(id)if(auto* r=p->mApp->ReanimationTryToGet(ReanimationID(id)))r->mColorOverride=Sexy::Color(gray,gray,gray,r->mColorOverride.mAlpha);}
bool HandleNativeDisabledPlantAbilities363(Plant* p)
{
 if(!NativePlantDisabled363(p))return false;
 // Existing Producer class explicitly distinguishes AnimatorSpeed from
 // GameRunning/OutsideIZ; its already-scheduled Invoke still runs first.
 if(IsNativeProducer(p))UpdateNativeProducer(p);
 // Source Torch collision callbacks and its scheduled UniTask delays remain active.
 (void)UpdateNativeSourceTorch41(p);return true;
}
}
