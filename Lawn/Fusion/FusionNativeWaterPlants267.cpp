#include "FusionSourcePlantShootEvent41Rules.h"
#include "FusionNativeVisual.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionPlantTags41.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include <string>
#include <vector>
#include "FusionNativeWaterPlants267.h"
#include "FusionWaterPlants267Rules.h"
#include "FusionNative.h"
#include "FusionNativePlacement.h"
#include "FusionDefenderRules.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
namespace LawnFusion
{
namespace
{
bool Current(const Plant* p)
{const auto* d=GetNativePlantData(p);return p&&p->mBoard&&p->mApp&&p->mApp->mBoard==p->mBoard&&IsNativeFusionBoard(p->mBoard)&&d&&FusionLily267PlantKind(d->kind)&&p->mIsOnBoard;}
bool Host(const Plant* p)
{return Current(p)&&!p->mDead&&!p->mNetGhost&&!p->mApp->NetIsClient()&&!p->mBoard->mPaused&&p->mApp->mGameScene==SCENE_PLAYING;}
bool Alive(Plant* p){return p&&!p->mDead&&p->mIsOnBoard&&p->mPlantHealth>0;}
bool Support(uint16_t kind)
{const auto* profile=FindFusionDefenderProfile(kind);return FusionLily267PlantKind(kind)||(profile&&profile->layer==FusionDefenderLayer::Under);}
}
bool InitializeNativeWater267(Plant* p)
{
    if(!Current(p)||p->mDead||p->mNetGhost||p->mApp->NetIsClient())return false;auto* d=GetNativePlantData(p);const auto* definition=FusionFindPlant(d->kind);if(!definition||!definition->hasStats)return false;
    p->mPlantHealth=p->mPlantMaxHealth=definition->maxHealth;p->mLaunchCounter=kFusionLily267CycleTicks;p->mDoSpecialCountdown=0;p->mShootingCounter=0;
    d->shootSeconds=-1;d->animationSpeed=1;d->batchMode=0;d->batchShotCount=0;d->batchRageTicks=0;d->batchBagCount=65535;d->productionTicks=0;d->pendingProductionTicks=0;return true;
}

bool NativeBrownLily41(const Plant* p)
{return Current(p)&&FusionUsesSource41Plant(GetNativePlantData(p)->kind)&&GetNativePlantData(p)->batchBagCount==11;}
bool CanCreateNativeBrownLily41(Board* b,int col,int row)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||!IsNativeFusionBoard(b)||b->mApp->NetIsClient()||
    !FusionUsesSource41Plant(12)||!b->IsValidGridCell(col,row)||!b->IsPoolSquare(col,row)||
    b->mPlants.mSize>=b->mPlants.mMaxSize)return false;
 std::string error;return EnsureNativePlantVisuals(b,12,&error);
}
bool CreateNativeBrownLily41(Board* b,int col,int row)
{
 if(!CanCreateNativeBrownLily41(b,col,row))return false;
 auto* app=b->mApp;const auto* context=GetNativeContext(b);const auto epoch=context->epoch;
 std::vector<NativePlant41Key> victims;Plant* p=nullptr;
 while(b->IteratePlants(p))if(p->mIsOnBoard&&p->mPlantCol==col&&p->mRow==row){NativePlant41Key key;if(TryBindNativePlant41(p,key))victims.push_back(key);}
 for(const auto& key:victims){if(app->mBoard!=b||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;if(auto* live=ResolveNativeAttributePlant41(key))live->Die(0);}
 if(app->mBoard!=b||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
 NativePlantData birth;birth.kind=12;birth.owner=LawnNet::NET_SHARED_OWNER;
 auto* lily=TrySpawnNativeFusionPlant(b,col,row,birth);return lily&&SetNativeLilyType267(lily,11);
}
namespace {
bool UpdateSourceLily41(Plant* p)
{
 auto* d=GetNativePlantData(p);
 if(d->kind==950){
  // SolarPad overrides MixUpdate: only the serialized colliders change. The
  // original flying-category predicate and each prefab isLily bool are distinct.
  bool covered=false;Plant*other=nullptr;
  while(p->mBoard->IteratePlants(other)){const auto*od=GetNativePlantData(other);
   if(!od||other==p||other->mDead||!other->mIsOnBoard||other->mRow!=p->mRow)continue;
   if(other->mPlantCol==p->mPlantCol&&!SourcePot41FlyingType(od->kind)&&!SourcePot41SerializedIsLily(od->kind)){covered=true;break;}
   if(other->mPlantCol+1==p->mPlantCol){uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(other,tags))return false;
    if(tags&Source41Generated::Tag41_doubleBoxPlant){covered=true;break;}}
  }
  d->batchMode=covered?1:0;return true;
 }
 const bool brown=d->batchBagCount==11;bool cover=brown;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 std::vector<NativePlant41Key> destroy;Plant* other=nullptr;
 while(p->mBoard->IteratePlants(other))
 {
  const auto* od=GetNativePlantData(other);if(other==p||!Alive(other)||!od||other->mRow!=p->mRow)continue;
  uint32_t tags=0;TryGetNativeSourcePlantTags41(other,tags);
  if(p->mPlantCol>0&&other->mPlantCol==p->mPlantCol-1&&(tags&Source41Generated::Tag41_doubleBoxPlant)){cover=true;continue;}
  if(other->mPlantCol!=p->mPlantCol||(tags&Source41Generated::Tag41_flyingPlant)||Support(od->kind))continue;
  // Actual TypeConfiguration CursePlants, separate from mutable PlantTag.
  if(brown&&od->kind!=11&&od->kind!=3500&&od->kind!=3501&&od->kind!=3502){NativePlant41Key victim;if(TryBindNativePlant41(other,victim))destroy.push_back(victim);continue;}
  if(!brown&&d->batchBagCount!=od->kind&&SourceLily41CanMimic(od->kind))SetNativeLilyType267(p,od->kind);
  cover=true;
 }
 d->batchMode=cover?1:0;
 for(const auto& victim:destroy){if(auto* plant=ResolveNativeAttributePlant41(victim))plant->Die(0);p=ResolveNativeAttributePlant41(key);if(!p)return true;}
 d=GetNativePlantData(p);if(d->batchBagCount==65535)return true;
 if(d->batchBagCount==11)
 {
  // DoomUpdate: await90 seconds, then one Random.value per second. Its
  // denominator counts the actual same-kind board actors, not ready timers.
  if(d->pendingProductionTicks>0){--d->pendingProductionTicks;return true;}
  if(--p->mLaunchCounter>0)return true;p->mLaunchCounter=100;
  int count=0;other=nullptr;while(p->mBoard->IteratePlants(other))if(NativeBrownLily41(other))++count;
  if(!count||!(RandRangeFloat(0.f,1.f)<.005f/float(count)))return true;
 }
 else {if(NativeSourceIndestructible45World41(p->mBoard))return true;if(--p->mLaunchCounter>0)return true;p->mLaunchCounter=kFusionLily267CycleTicks;}
 NativePlantData gift;gift.kind=d->batchBagCount;gift.owner=LawnNet::NET_SHARED_OWNER;
 TrySpawnNativeFusionPlant(p->mBoard,p->mPlantCol,p->mRow,gift);return true;
}
}

bool SetNativeLilyType267(Plant* p,uint16_t kind)
{
    if(Current(p)&&GetNativePlantData(p)->kind==950)return kind==65535;
    if(!Host(p)||(kind!=65535&&!(FusionUsesSource41Plant(GetNativePlantData(p)->kind)?SourceLily41CanMimic(kind):FusionLily267CanMimic(kind))))return false;
    if(NativeBrownLily41(p)&&kind!=11)return false;
    if(FusionUsesSource41Plant(GetNativePlantData(p)->kind)&&kind==11&&GetNativePlantData(p)->batchBagCount!=11){GetNativePlantData(p)->pendingProductionTicks=9000;GetNativePlantData(p)->batchMode=1;p->mLaunchCounter=100;}
    GetNativePlantData(p)->batchBagCount=kind;return true;
}
bool UpdateNativeWater267(Plant* p)
{
    if(!Current(p))return false;if(!Host(p))return true;if(FusionUsesSource41Plant(GetNativePlantData(p)->kind))return UpdateSourceLily41(p);auto* d=GetNativePlantData(p);bool cover=false;Plant* other=nullptr;
    while(p->mBoard->IteratePlants(other))
    {
        const auto* od=GetNativePlantData(other);if(other==p||!Alive(other)||!od||other->mRow!=p->mRow)continue;
        // Source checks the left cell for a double-box plant covering this cell.
        if(p->mPlantCol>0&&other->mPlantCol==p->mPlantCol-1&&FusionLily267DoubleBoxKind(od->kind)){cover=true;continue;}
        if(other->mPlantCol!=p->mPlantCol||IsFusionSourceFlyingKind(od->kind)||Support(od->kind))continue;
        cover=true;if(d->batchBagCount!=od->kind&&FusionLily267CanMimic(od->kind))SetNativeLilyType267(p,od->kind);
    }
    d->batchMode=cover?1:0;
    if(d->batchBagCount==65535)return true;
    if(--p->mLaunchCounter<=0)
    {
        p->mLaunchCounter=kFusionLily267CycleTicks;
        NativePlantData gift;gift.kind=d->batchBagCount;gift.owner=LawnNet::NET_SHARED_OWNER;
        auto* child=TrySpawnNativeFusionPlant(p->mBoard,p->mPlantCol,p->mRow,gift);
        LawnNet::NetTrace("Fusion native Lily267 mimic plant=%u kind=%u child=%u tick=%d",p->mNetId,gift.kind,child?child->mNetId:0,p->mBoard->mMainCounter);
    }
    return true;
}
bool UpdateNativeWater267Phase(Plant* p)
{if(!Current(p))return false;if(Host(p))GetNativePlantData(p)->idleSeconds+=.01f;return true;}
bool NativeLily267Covered(const Plant* p)
{return Current(p)&&(GetNativePlantData(p)->batchMode==1||NativeBrownLily41(p));}
}
