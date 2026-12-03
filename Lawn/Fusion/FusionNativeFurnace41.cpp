#include "FusionNativeFurnace41.h"
#include "FusionNativeSuperFurnace1234_41.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeSnowBasic41.h"
#include "FusionNativeSpruce41.h"
#include "FusionNativeBamboo41.h"
#include "FusionNativeLobber.h"
#include "FusionNativeGeneratedLobber41.h"
#include "FusionNativeWorldActors269.h"
#include "FusionPlantTags41.h"
#include "../Projectile.h"
#include <bit>
#include "FusionNativeFrozenPlant41.h"
#include "../GridItem.h"
#include "FusionNative.h"
#include "FusionNativePlacement.h"
#include "FusionNativeVisual.h"
#include "FusionNativeProducer.h"
#include "FusionNativeGlove.h"
#include "FusionGloveRules.h"
#include "FusionNativePlantDamage.h"
#include "../Plant.h"
#include "../Board.h"
#include "../Net/NetCommon.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include <cmath>
#include <string>
namespace LawnFusion {
bool IsNativeSourceFurnace41Plant(const Plant* p)
{
    const auto* d=GetNativePlantData(p);
    return d&&FusionUsesSource41Plant(d->kind)&&FindSourceFurnace41Profile(d->kind);
}
bool NativeSourcePlantFurnaceProtected41(const Plant*p)
{
 if(!p||!p->mBoard||!GetNativePlantData(p))return false;
 Plant*q=nullptr;while(p->mBoard->IteratePlants(q)){
  const auto*d=GetNativePlantData(q);if(!q->mDead&&d&&FusionUsesSource41Plant(d->kind)){
   const auto*profile=FindSourceFurnace41Profile(d->kind);
   if(profile&&((profile->advanced&&std::abs(q->mPlantCol-p->mPlantCol)<=1&&std::abs(q->mRow-p->mRow)<=1)||
       (d->kind==35&&q->mPlantCol==p->mPlantCol&&q->mRow==p->mRow)))return true;
  }
 }
 return false;
}
int32_t* EditNativeAttributeCount41(Plant* p)
{
    NativePlant41Key key;
    if(!TryBindNativePlant41(p,key))return nullptr;
    auto* d=GetNativePlantData(p);
    return d&&FindSourceFurnace41Profile(d->kind)?&d->sourceAttributeCount41:nullptr;
}
SourceFurnace41State* EditNativeFurnace41State(Plant* p)
{
    NativePlant41Key key;
    if(!TryBindNativePlant41(p,key))return nullptr;
    auto* d=GetNativePlantData(p);
    return d&&FindSourceFurnace41Profile(d->kind)?&d->sourceFurnace41:nullptr;
}
bool NativeFurnace41EmptyFrozenSetSupported(const Board* board)
{
    if(!NativeSourcePlantDamage41WorldSupported(board))return false;
    const auto* context=GetNativeContext(board);
    if(!context||!context->adventure.enabled||!context->sourceCampaign41Enabled||
       !FusionCampaign41OrdinaryActorMode(context->sourceCampaign41Key.mode))return false;
    const auto* descriptor=FindFusionCampaign41(context->sourceCampaign41Key);
    if(!descriptor||descriptor->registeredLevelData||descriptor->scene>4)return false;
    // Actual FrozenPlant8 actors now share the real native GridItem pool.
    return true;
}
namespace {
bool BoardCurrent(const NativePlant41Key& k) {
    if(!k.app||!k.board||k.app->mBoard!=k.board)return false;
    const auto* c=GetNativeContext(k.board);
    return c&&c->epoch==k.epoch&&k.lifetimeSerial&&
        GetNativeContextLifetimeSerial41(k.board)==k.lifetimeSerial;
}
void Refuse(const NativePlant41Key& key,const char* reason) {
    if(!BoardCurrent(key))return;
    auto* c=GetNativeContext(key.board);
    // A source callback that already consumed actors is never retried through
    // legacy code or treated as an ordinary placement failure.
    if(c->adventure.enabled){c->adventure.schedulerFailed=true;c->adventureScheduler.failed=true;}
    LawnNet::NetTrace("Fusion Furnace41 refused kind=%u uid=%u token=%u reason=%s",key.kind,key.fullUid,key.instanceToken,reason);
}
void ReleaseMatchingHolds(const NativePlant41Key& key,FusionGloveIdentity captured) {
    if(!FusionGloveIdentityValid(captured))return;
    for(int slot=0;slot<static_cast<int>(kFusionBankPlayers);++slot) {
        if(!BoardCurrent(key))return;
        const auto* context=GetNativeContext(key.board);if(!context)return;
        const auto held=context->gloveHolds[slot]; // Copy before any callbacks.
        if(FusionGloveIdentityMatches({held.plantId,held.instanceToken},captured))
            CancelNativeGlove(key.board,slot); // Existing release, no source action.
    }
}
bool HostCurrent(Plant* p,NativePlant41Key& key) {
    return p&&TryBindNativePlant41(p,key)&&!p->mDead&&!p->mNetGhost&&!key.app->NetIsClient();
}
bool Fields(Plant* p,SourceAttributeClock41*& clock,int32_t*& count,SourceFurnace41State*& furnace) {
    clock=EditNativeAttributeClock41(p);count=EditNativeAttributeCount41(p);furnace=EditNativeFurnace41State(p);
    const auto* d=GetNativePlantData(p);
    return d&&clock&&count&&furnace&&clock->ready&&SourceAttributeClock41Valid(*clock)&&
        SourceFurnace41StateValid(d->kind,*furnace);
}
// Recipients can use an older admitted native ingredient backend. Their own
// source capability/admission remains independent; identity is never kind-only.
struct Recipient {uint32_t uid=0,token=0;uint16_t kind=0;};
Plant* ResolveRecipient(const NativePlant41Key& owner,const Recipient& r) {
    if(!BoardCurrent(owner))return nullptr;
    auto* p=owner.board->mPlants.DataArrayTryToGet(r.uid);
    const auto* d=GetNativePlantData(p);
    return p&&!p->mDead&&d&&d->instanceToken==r.token&&d->kind==r.kind?p:nullptr;
}
bool EmitAward(const NativePlant41Key& key) {
    auto* p=ResolveNativeAttributePlant41(key);if(!p)return false;
    if(!LawnNet::NetSourceSound284Ready(key.app,3)||!LawnNet::NetSourceSound284Ready(key.app,4))return false;
    if(!EmitNativeSourceSun(p,13,false))return false; // Real source5SUN coin.
    p=ResolveNativeAttributePlant41(key);if(!p)return false;
    const auto sound=static_cast<uint16_t>(RandRangeInt(3,4)); // Source Range(3,5).
    if(!LawnNet::NetPlaySourceSound284(key.app,sound,.5f,1.f))return false;
    return ResolveNativeAttributePlant41(key)!=nullptr;
}
bool PrepareSpawn(const NativePlant41Key& key,uint16_t result) {
    if(!BoardCurrent(key)||!FusionUsesSource41Plant(result)||GetNativeSeedForPlant(result)==SEED_NONE||
        !FindSourceFurnace41Profile(result)||key.board->mPlants.mSize>=key.board->mPlants.mMaxSize)return false;
    if(result!=35&&(key.board->mCoins.mSize>=key.board->mCoins.mMaxSize||
        !LawnNet::NetSourceSound284Ready(key.app,3)||!LawnNet::NetSourceSound284Ready(key.app,4)))return false;
    std::string error;
    return EnsureNativePlantVisuals(key.board,result,&error)&&BoardCurrent(key);
}
Plant* SpawnWorld(const NativePlant41Key& old,int column,int row,uint16_t result) {
    if(!BoardCurrent(old))return nullptr;
    NativePlantData fresh;fresh.kind=result;fresh.owner=LawnNet::NET_SHARED_OWNER;
    // Default packet/random/parents are the genuine free SetPlant form, not
    // paid input provenance. The incoming normal card was already paid once.
    auto* child=TrySpawnNativeFusionPlant(old.board,column,row,fresh);
    if(!BoardCurrent(old))return nullptr;
    NativePlant41Key key;
    if(!child||!TryBindNativePlant41(child,key)||key.kind!=result)return nullptr;
    const auto* d=GetNativePlantData(child);
    return d&&d->owner==LawnNet::NET_SHARED_OWNER&&!d->packetId&&!d->randomOrigin&&
        d->firstParent==kFusionNoPlant&&d->secondParent==kFusionNoPlant?child:nullptr;
}
bool StartAward(const NativePlant41Key& key) {
    auto* p=ResolveNativeAttributePlant41(key);if(!p)return false;
    const auto* state=EditNativeFurnace41State(p);SourceFurnace41State check;
    if(!state||!TryStartSourceFurnace41Award(key.kind,*state,
        static_cast<uint32_t>(key.board->mMainCounter),check))return false;
    if(!EmitAward(key))return false;
    p=ResolveNativeAttributePlant41(key);if(!p)return false;
    auto* destination=EditNativeFurnace41State(p);if(!destination)return false;
    SourceFurnace41State next;
    if(!TryStartSourceFurnace41Award(key.kind,*destination,
        static_cast<uint32_t>(key.board->mMainCounter),next))return false;
    *destination=next;return true;
}
bool AdvanceAward(const NativePlant41Key& key,float delta) {
    auto* p=ResolveNativeAttributePlant41(key);if(!p)return false;
    const auto* current=EditNativeFurnace41State(p);SourceFurnace41State next;bool due=false;
    if(!current||!TryStepSourceFurnace41Award(key.kind,*current,
        static_cast<uint32_t>(key.board->mMainCounter),delta,next,due))return false;
    auto* destination=EditNativeFurnace41State(p);if(!destination)return false;*destination=next;
    return !due||EmitAward(key);
}
bool HasSuperFurnace(const NativePlant41Key& key,int column,int row,bool& found) {
    if(!BoardCurrent(key))return false;found=false;
    Plant* p=nullptr;while(key.board->IteratePlants(p)) {
        const auto* d=GetNativePlantData(p);if(!d||p->mDead)continue;
        // The primary predicate is 'a is SuperFurnace', not PineNut1227.
        // All nine AdvancedFurnuce kinds are not SuperFurnace subclasses.
        if((d->kind==1234||d->kind==5004)&&std::abs(p->mPlantCol-column)<=1&&std::abs(p->mRow-row)<=1) {
            // A future1234 admission must supply its own concrete backend;
            // presence is refused until then rather than aliased by name.
            if(!FusionUsesSource41Plant(d->kind))return false;
            found=true;
        }
    }return true;
}
bool AttributeEvent(const NativePlant41Key& key) {
    auto* p=ResolveNativeAttributePlant41(key);if(!p)return false;
    SourceAttributeClock41* clock=nullptr;int32_t* count=nullptr;SourceFurnace41State* furnace=nullptr;
    if(!Fields(p,clock,count,furnace)){Refuse(key,"state");return false;}
    SourceAttributeClock41 reset;
    if(!TryAssignSourceAttributeCountdown41(*clock,3.f,reset)){Refuse(key,"reset");return false;}*clock=reset;
    if(!NativeFurnace41EmptyFrozenSetSupported(key.board)){Refuse(key,"frozen-world");return false;}
    const int column=p->mPlantCol,row=p->mRow;
    const auto* profile=FindSourceFurnace41Profile(key.kind);if(!profile){Refuse(key,"profile");return false;}
    std::vector<uint32_t> frozen;GridItem* ice=nullptr;
    while(key.board->IterateGridItems(ice))if(!ice->mDead&&ice->mGridItemType==GRIDITEM_FUSION_FREEZED&&
        SourceFurnace41HeatCell(key.kind,int64_t(ice->mGridX)-column,int64_t(ice->mGridY)-row,false))frozen.push_back(key.board->mGridItems.DataArrayGetID(ice));
    for(auto uid:frozen){if(!BoardCurrent(key))return false;ice=key.board->mGridItems.DataArrayTryToGet(uid);if(!ice||ice->mDead)continue;
        int32_t damage=0;if(!TrySourceFurnace41HeatDamage(ice->mFusionFrozen41.maxHealth,damage))return false;
        DamageNativeFrozenPlant41(ice,damage,false);
    }
    p=ResolveNativeAttributePlant41(key);if(!p||!Fields(p,clock,count,furnace))return false;
    if(profile->advanced) {
        bool superNearby=false;if(!HasSuperFurnace(key,column,row,superNearby)){Refuse(key,"super-capability");return false;}
        SourceFurnaceFuelPlan41 plan;
        if(!TryPlanSourceFurnace41Fuel(key.kind,*furnace,*count,superNearby,key.board->mSunMoney,plan))
        {Refuse(key,"fuel");return false;}
        *count=*count-1; // Actual source decrement precedes refill/reversion.
        if(plan.action==SourceFurnaceFuel41::Keep)return true;
        if(plan.action==SourceFurnaceFuel41::Refill) {
            if(!key.board->TakeSunMoney(plan.sunCost)){Refuse(key,"sun-debit");return false;}
            p=ResolveNativeAttributePlant41(key);if(!p)return false;
            count=EditNativeAttributeCount41(p);if(!count){Refuse(key,"fuel-commit");return false;}
            *count=plan.fuel;return true;
        }
        if(!PrepareSpawn(key,35)){Refuse(key,"revert-preflight");return false;}
        p=ResolveNativeAttributePlant41(key);if(!p)return false;p->Die(0);
        if(!SpawnWorld(key,column,row,35)){Refuse(key,"revert-factory");return false;}return true;
    }
    Recipient recipient;uint16_t result=0;unsigned eligible=0;
    Plant* other=nullptr;while(key.board->IteratePlants(other)) {
        if(other==p||other->mDead||other->mPlantCol!=column||other->mRow!=row)continue;
        const auto* data=GetNativePlantData(other);uint16_t candidate=0;
        if(!data||!TryGetSourceFurnace41Mix(data->kind,candidate))continue;
        ++eligible;recipient={key.board->mPlants.DataArrayGetID(other),data->instanceToken,data->kind};result=candidate;
    }
    if(!eligible)return true;
    // Ordinary mapped ingredients occupy one source Default plant layer. Do
    // not guess list order in malformed/multi-body source-adapter states.
    if(eligible!=1||!PrepareSpawn(key,result)){Refuse(key,"mix-preflight");return false;}
    int32_t fuel=0;if(!TryGetSourceFurnace41MixedFuel(recipient.kind,fuel)){Refuse(key,"mix-ingredient");return false;}
    other=ResolveRecipient(key,recipient);p=ResolveNativeAttributePlant41(key);
    if(!other||!p){Refuse(key,"mix-generation");return false;}
    // Autonomous source AttributeEvent can retire a live original while it is
    // referenced by a Glove. This is not a paid/manual placement permission.
    const FusionGloveIdentity consumed{other->mNetId,recipient.token};
    other->Die(2); // Exact source order: ingredient, Furnace, child factory.
    ReleaseMatchingHolds(key,consumed); // Never dereference 'other' after Die.
    p=ResolveNativeAttributePlant41(key);
    if(!p||p->mPlantCol!=column||p->mRow!=row){Refuse(key,"mix-callback-generation");return false;}
    p->Die(2);
    auto* child=SpawnWorld(key,column,row,result);NativePlant41Key childKey;
    if(!child||!TryBindNativePlant41(child,childKey)){Refuse(key,"mix-factory");return false;}
    count=EditNativeAttributeCount41(child);if(!count){Refuse(childKey,"mixed-count");return false;}*count=fuel;
    // Actual source starts MixAward BEFORE assigning AdvancedFurnuce.type.
    if(!StartAward(childKey)){Refuse(childKey,"mixed-award");return false;}
    child=ResolveNativeAttributePlant41(childKey);if(!child)return false;
    furnace=EditNativeFurnace41State(child);if(!furnace){Refuse(childKey,"mixed-type");return false;}
    furnace->consumedIngredient=recipient.kind;return true;
}
}
bool InitializeNativeFurnace41(Plant* p) {
    NativePlant41Key key;if(!HostCurrent(p,key)||!FindSourceFurnace41Profile(key.kind)||
        !NativeSourcePlantDamage41WorldSupported(key.board)||!NativeFurnace41EmptyFrozenSetSupported(key.board))return false;
    auto* clock=EditNativeAttributeClock41(p);auto* count=EditNativeAttributeCount41(p);auto* state=EditNativeFurnace41State(p);
    if(!clock||!count||!state||clock->ready)return false;
    SourceAttributeClock41 initial;initial.ready=true;SourceAttributeClock41 assigned;
    SourceFurnace41State furnace;int32_t attributeCount=0;
    if(!TryAssignSourceAttributeCountdown41(initial,3.f,assigned)||!TryInitSourceFurnace41(key.kind,furnace,attributeCount))return false;
    // CreatePlant.SetPlantAttributes +15C: the visual plantSpeed birth draw,
    // distinct from Plant.Awake's originSpeed+174 and attributeSpeed+16C.
    GetNativePlantData(p)->animationSpeed=RandRangeFloat(.9f,1.1f);
    *clock=assigned;*count=attributeCount;*state=furnace;return true;
}
void NativeFurnace41Removing(Plant* plant) {
    if(!plant||!plant->mApp||plant->mApp->NetIsClient()||plant->mNetGhost)return;
    NativePlant41Key key;
    // TryBind validates this allocated full generation even after mDead is set;
    // unlike ResolveNativeAttributePlant41, it does not require an alive actor.
    if(!TryBindNativePlant41(plant,key)||!FindSourceFurnace41Profile(key.kind))return;
    const FusionGloveIdentity removed{plant->mNetId,key.instanceToken};
    ReleaseMatchingHolds(key,removed);
}
bool UpdateNativeFurnaceAwards41(Board* board,float delta) {
    if(!board||!board->mApp||board->mApp->mBoard!=board||!IsNativeFusionBoard(board))return false;
    if(board->mApp->NetIsClient()||board->mPaused||board->mApp->mGameScene!=SCENE_PLAYING)return true;
    if(!std::isfinite(delta)||delta<0.f)return false;
    const auto* context=GetNativeContext(board);if(!context)return false;
    NativePlant41Key lifetime; lifetime.app=board->mApp;lifetime.board=board;
    lifetime.epoch=context->epoch;lifetime.lifetimeSerial=GetNativeContextLifetimeSerial41(board);
    if(!UpdateNativeSourceFurnaceEssenceWaits5004_41(board,delta)||!BoardCurrent(lifetime))return false;
    Plant* p=nullptr;
    while(BoardCurrent(lifetime)&&board->IteratePlants(p)) {
        const auto* data=GetNativePlantData(p);
        if(!data||p->mDead||!FusionUsesSource41Plant(data->kind)||!FindSourceFurnace41Profile(data->kind))continue;
        NativePlant41Key key;if(!TryBindNativePlant41(p,key)||p->mNetGhost||
            !NativeSourcePlantDamage41WorldSupported(board)||!NativeFurnace41EmptyFrozenSetSupported(board))return false;
        SourceAttributeClock41* clock=nullptr;int32_t* count=nullptr;SourceFurnace41State* state=nullptr;
        if(!Fields(p,clock,count,state)||!AdvanceAward(key,delta)){Refuse(key,"award-step");return false;}
    }
    return BoardCurrent(lifetime);
}
NativeFurnace41Result UpdateNativeFurnace41(Plant* p,const NativeFurnace41Frame& frame) {
    const auto* data=GetNativePlantData(p);if(!data||!FusionUsesSource41Plant(data->kind)||!FindSourceFurnace41Profile(data->kind))return NativeFurnace41Result::NotOwned;
    NativePlant41Key key;if(!TryBindNativePlant41(p,key))return NativeFurnace41Result::Refused;
    if(key.app->NetIsClient()||p->mNetGhost||key.board->mPaused||key.app->mGameScene!=SCENE_PLAYING)
        return NativeFurnace41Result::PausedOrGhost;
    if(!std::isfinite(frame.scaledDelta)||frame.scaledDelta<0.f||!std::isfinite(frame.attributeSpeed)||frame.attributeSpeed<0.f||
        !NativeSourcePlantDamage41WorldSupported(key.board)||!NativeFurnace41EmptyFrozenSetSupported(key.board))return NativeFurnace41Result::Refused;
    const float elapsed=frame.attributeSpeed*frame.scaledDelta;
    if(!std::isfinite(elapsed))return NativeFurnace41Result::Refused;
    SourceAttributeClock41* clock=nullptr;int32_t* count=nullptr;SourceFurnace41State* furnace=nullptr;
    if(!Fields(p,clock,count,furnace)){Refuse(key,"attribute-state");return NativeFurnace41Result::Refused;}
    p=ResolveNativeAttributePlant41(key);if(!p)return NativeFurnace41Result::Replaced;
    if(!frame.animatorRunning)return NativeFurnace41Result::Advanced;
    // Ordinary world explicitly excludes HoverGarden; sourceWorkSpeed=1.
    const auto result=AdvanceNativeAttributeClock41(p,elapsed,AttributeEvent);
    if(result==NativeAttributeStep41Result::CallbackRetired)return NativeFurnace41Result::Replaced;
    if(result==NativeAttributeStep41Result::Advanced)return NativeFurnace41Result::Advanced;
    return NativeFurnace41Result::Refused;
}
#include "FusionSourceSuperFurnace1234_41.inc"
#include "FusionSourceUltimateFurnace5004_41.inc"
}
