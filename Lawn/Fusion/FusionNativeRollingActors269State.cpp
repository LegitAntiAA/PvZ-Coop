#include "FusionNativeRollingActors269.h"
#include "FusionSourceWheat41Pools.generated.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeDroppedCards269.h"
#include "FusionNativeEffects269.h"
#include "FusionPlantTags41.h"
#include "FusionNativeFire.h"
#include <cmath>
#include <limits>
#include "FusionNative269RemainderCallbacks.h"
#include "FusionNative.h"
#include "FusionNativePlacement.h"
#include "FusionNativeVisual.h"
#include "FusionEquipmentRules.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include "../../Resources.h"
#include "../../Sexy.TodLib/TodFoley.h"
#include <algorithm>
#include <vector>
namespace LawnFusion
{
namespace
{
bool Current(const Board* b)
{return b&&b->mApp&&b->mApp->mBoard==b&&IsNativeFusionBoard(b);}
bool Host(const Board* b){return Current(b)&&!b->mApp->NetIsClient();}
bool Host(const Plant* p){return p&&Host(p->mBoard)&&!p->mNetGhost;}
bool Present(const Plant* p)
{return p&&!p->mDead&&p->mIsOnBoard&&GetNativePlantData(p);}
template<class T>T* FindState(std::unordered_map<uint32_t,T>& states,uint32_t generation,bool create)
{
    if(!generation)return nullptr;auto found=states.find(generation);
    if(found!=states.end())return &found->second;
    return create?&states.try_emplace(generation).first->second:nullptr;
}
bool GraphHasColdImmunity(Plant* source)
{
    std::vector<Plant*> nodes;Plant* p=nullptr;
    while(source->mBoard->IteratePlants(p))
        if(Present(p)&&FusionEquipmentMagnetMember(GetNativePlantData(p)->kind))nodes.push_back(p);
    const auto at=std::find(nodes.begin(),nodes.end(),source);if(at==nodes.end())return false;
    std::vector<bool> connected(nodes.size());const size_t first=size_t(at-nodes.begin());connected[first]=true;
    std::vector<size_t> pending{first};for(size_t next=0;next<pending.size();++next)
    {
        const size_t i=pending[next];const auto kind=GetNativePlantData(nodes[i])->kind;if(kind==935||kind==1098)return true;
        for(size_t j=0;j<nodes.size();++j)
            if(!connected[j]&&FusionEquipmentGraphAdjacent(nodes[i]->mPlantCol,nodes[i]->mRow,nodes[j]->mPlantCol,nodes[j]->mRow))
            {connected[j]=true;pending.push_back(j);}
    }
    return false;
}
bool ColdImmunity(Plant* victim)
{
    // Source Plant.TakeDamage468FB0 checks ALL actual same-cell layers before
    // virtual Instead (BigWallNut.Instead35B050 always returns false).
    Plant* p=nullptr;while(victim->mBoard->IteratePlants(p))
    {
        if(!Present(p)||p->mPlantCol!=victim->mPlantCol||p->mRow!=victim->mRow)continue;
        const auto kind=GetNativePlantData(p)->kind;
        if(kind==935||kind==1098||kind==1169)return true;
        if((kind==911||kind==922)&&GraphHasColdImmunity(p))return true;
    }
    return false;
}
}
NativeRollingActor269State* EditNativeRollingActor269State(Plant* p,bool create)
{
    auto* context=GetNativeContext(p?p->mBoard:nullptr);const auto* data=GetNativePlantData(p);
    if(!context||!data||!FindFusionRollingActor269Profile(data->kind))return nullptr;
    auto* state=FindState(context->rollingPlants269,p->mBoard->mPlants.DataArrayGetID(p),create&&Host(p)&&!p->mDead);
    if(state&&state->instanceToken&&state->instanceToken!=data->instanceToken)return nullptr;
    return state;
}
const NativeRollingActor269State* GetNativeRollingActor269State(const Plant* p)
{return EditNativeRollingActor269State(const_cast<Plant*>(p));}
NativeWheat269State* EditNativeWheat269State(Plant* p,bool create)
{
    auto* context=GetNativeContext(p?p->mBoard:nullptr);
    if(!context||!GetNativePlantData(p))return nullptr;
    return FindState(context->wheatPlants269,p->mBoard->mPlants.DataArrayGetID(p),create&&Host(p)&&!p->mDead);
}
const NativeWheat269State* GetNativeWheat269State(const Plant* p)
{return EditNativeWheat269State(const_cast<Plant*>(p));}
bool CanCreateNativeRollingActor269(Board* b,uint16_t factory)
{
    if(!Host(b)||!CanApplyNativeFusionGameplay(b)||!FindFusionRollingActor269Profile(factory)||
       b->mPlants.mSize>=b->mPlants.mMaxSize||GetNativeSeedForPlant(255)!=SEED_WALLNUT)return false;
    // Only the existing native Day/Pool/Fog foundation is admitted. Source
    // RoofEntity cannot be approximated by a terrain offset on a flat board.
    if(!NativeFusionBackgroundValid(static_cast<uint8_t>(b->mBackground)))return false;
    return (!(factory==255||factory==251)||!FusionUsesSource41Plant(factory)||CanCreateNativeSourceBigWallNut255_41(b))&&EnsureNativePlantVisuals(b,factory)&&EnsureNativePlantVisuals(b,255);
}
Plant* CreateNativeRollingActor269Plant(Board* b,uint16_t factory,int column,int row)
{
    if(!CanCreateNativeRollingActor269(b,factory)||column<0||column>=b->GetColumnCount()||row<0||row>=GetNativeFusionRowCount(b))return nullptr;
    Plant* target=nullptr;
    if(!((factory==255||factory==251)&&FusionUsesSource41Plant(factory))&&(!ResolveNativeFusionPlacementTarget(b,column,row,255,target,true)||target))return nullptr; // Actual SetPlant(...,isFreeSet:true) may share1423 cell.
    NativePlantData fresh;fresh.kind=FusionRollingActor269PhysicalKind(factory);fresh.owner=LawnNet::NET_SHARED_OWNER;
    // One real native body, with authoritative NetID/typed data installed by
    // Board.AddPlant before OnCreate. No fake parents or copied packet lease.
    auto* p=b->AddPlant(column,row,SEED_WALLNUT,SEED_NONE,&fresh);if(!p)return nullptr;
    auto* data=GetNativePlantData(p);
    if(!data||data->kind!=fresh.kind||!data->instanceToken||!p->mNetId||
       (!IsNativeRollingActor269(p)&&!InitializeNativeRollingActor269(p,factory)))
    {p->Die(255);return nullptr;}
    // Source251 keeps its actual requested kind. Legacy factory251 retains255.
    // Board.AddPlant has already run this body's genuine Awake/Start once.
    auto* state=EditNativeRollingActor269State(p);if(!state){p->Die(255);return nullptr;}
    state->factoryKind=factory;
    LawnNet::NetTrace("Fusion RollingActor269 factory requested=%u physical=%u id=%u token=%u worldShared=1",factory,data->kind,p->mNetId,data->instanceToken);
    return p;
}
void NativeRollingActor269Started(Plant* p)
{
    if(!Host(p))return;
    p->mApp->PlaySample(Sexy::SOUND_BOWLING);
    LawnNet::NetTrace("Fusion RollingActor269 audio id=%u nativeCompatibility=bowling source53VolumePitchNotClaimed=1",p->mNetId);
}
void NativeRollingActor269Entered(Plant* p)
{
    if(!Host(p))return;
    p->mApp->PlayFoley(FOLEY_BOWLINGIMPACT);
    LawnNet::NetTrace("Fusion RollingActor269 impact id=%u nativeCompatibility=bowlingImpact source54_55VolumePitchAndShakeNotClaimed=1",p->mNetId);
}
void NativeRollingActor269Achievement(Board* b,int achievement)
{
    if(Host(b))LawnNet::NetTrace("Fusion RollingActor269 sourceAchievement=%d NotAvailable nativeAchievementNotInvented=1",achievement);
}
void DestroyNativeRollingActor269Plant(Plant* p)
{
    if(!Host(p)||p->mDead||!IsNativeRollingActor269(p))return;
    p->Die(255); // Explicit direct destroy; Root Die hook permits internal255.
}
bool ResolveNativeRollingActor269IncomingDamage(Plant* p,int input,int type,int& actual)
{
    if(!Host(p)||!CanApplyNativeFusionGameplay(p->mBoard)||!Present(p)||!IsNativeRollingActor269(p))return false;
    if(type==2&&ColdImmunity(p)){actual=0;return true;}
    // Exact admitted normalD2: source Advanced33/isConnected and timers[1]
    // are globally inactive (same Native269World trait gates). Future Travel
    // half/triple damage must use the common source GetDamage adapter here.
    actual=(std::max)(1,input);return true;
}
bool NativeWheat269SpecialMode(const Board*)
{return false;} // WheatProtection/SuperRandom board modes are not yet ported.
bool NativeWheat269CanAdvance(const Plant* p)
{
    if(!Host(p)||!CanApplyNativeFusionGameplay(p->mBoard)||!Present(p))return false;
    // Source PlantUpdate checks Board.enermyCount, not source theWave.
    // Normal-D2 native pause/time-stop/animation guards retain the same gate.
    Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))
        if(!z->mDead&&!z->IsDeadOrDying()&&!z->mMindControlled&&GetNativeFusionZombieHealth(z)>0)return true;
    return false;
}
bool NativeWheat269ReplacementReady(const Board* b)
{return NativeEve269PoolReady(const_cast<Board*>(b));}
Plant* NativeWheat269Replace(Plant* p)
{
    bool committed=false;
    return ReplaceNativeEve269Plant(p,committed); // Shared transaction already marks a real offspring once.
}
void NativeWheat269ApplyMaterial(Plant* p)
{
    if(Host(p))LawnNet::NetTrace("Fusion Wheat269 material NotAvailable id=%u sourceWheatColorModeGated=1",p->mNetId);
}

namespace
{
struct WheatWorld41
{
    LawnApp* app;Board* board;uint64_t serial;uint32_t epoch;
    explicit WheatWorld41(Board* b):app(b->mApp),board(b),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch){}
    bool Same()const
    {
        if(!app||app->mBoard!=board||!serial||GetNativeContextLifetimeSerial41(board)!=serial)return false;
        const auto* c=GetNativeContext(board);return c&&c->epoch==epoch&&!c->adventureTeardown;
    }
};
struct WheatPlant41
{
    WheatWorld41 world;uint32_t uid,token;uint16_t kind;
    explicit WheatPlant41(Plant* p):world(p->mBoard),uid(p->mBoard->mPlants.DataArrayGetID(p)),
        token(GetNativePlantData(p)->instanceToken),kind(GetNativePlantData(p)->kind){}
    Plant* Resolve()const
    {
        if(!world.Same())return nullptr;auto* p=world.board->mPlants.DataArrayTryToGet(uid);const auto* d=GetNativePlantData(p);
        return p&&!p->mDead&&d&&d->kind==kind&&d->instanceToken==token?p:nullptr;
    }
};
bool SourceWheatRunning41(Plant* p)
{
    return Host(p)&&Present(p)&&!p->mBoard->mPaused&&!p->mBoard->mTimeStopCounter&&
        p->mApp->mGameScene==SCENE_PLAYING&&CanApplyNativeFusionGameplay(p->mBoard)&&NativeSourceWheat41WorldSupported(p->mBoard);
}
bool SourceWheatEnemies41(const Plant* p)
{
    const auto* c=GetNativeContext(p->mBoard);
    // The existing source Adventure ledger counts actual birth/death/MC, not
    // HP or a wave timer. Validation boards use their real native population.
    if(c->sourceCampaign41Enabled)return c->adventureEnemyCount>0;
    return NativeWheat269CanAdvance(p);
}
Plant* WheatFactory41(const WheatWorld41& world,int col,int row,uint16_t kind)
{
    if(!world.Same())return nullptr;
    NativePlantData incoming;incoming.kind=kind;incoming.owner=LawnNet::NET_SHARED_OWNER;
    // Source SetPlant creates a fresh world actor. There is no packet debit,
    // forged paid lineage, inherited health, or filtered second RNG draw.
    Plant* child=TrySpawnNativeFusionPlant(world.board,col,row,incoming);
    if(child)return child;
    if(!world.Same())return nullptr;
    const float x=float(world.board->GetCellCenterX(col,row));
    const float y=float(world.board->GridToPixelY(col,row)+50);
    auto* card=CreateNativeDroppedCard269(world.board,kind,0,x,y);
    LawnNet::NetTrace("Fusion SourceWheat41 selectedFactoryUnavailable kind=%u cardCreated=%d noReroll=1",kind,card?1:0);
    return nullptr;
}
bool WheatPosition41(Plant* p,float& x,float& y)
{return GetNativeSourcePlantNodePoint(p,"",x,y);}
bool SourceWheatTransform41(Plant* p,NativeWheat269State state)
{
    const auto pool=SourceWheat41Pool(state.wheatType41);
    float x=0,y=0;if(pool.empty()||!WheatPosition41(p,x,y)||!EnsureNativeSourceEffect269(p->mBoard,11))return false;
    const WheatPlant41 parent(p);const int col=p->mPlantCol,row=p->mRow,order=p->mRenderOrder;
    // Actual WheatUpdate4D5CB0: virtual Die1, direct FX11, then the SINGLE
    // uniform draw from the complete loader-ordered source pool.
    p->Die(1);
    if(!parent.world.Same())return true;
    (void)SpawnNativeSourceEffect269(parent.world.board,11,x,y-float(.5*GetNativeFusionPixelsY(parent.world.board)),order,true);
    if(!parent.world.Same())return true;
    const int draw=RandRangeInt(0,int(pool.size())-1);const uint16_t kind=pool[size_t(draw)];
    auto* child=WheatFactory41(parent.world,col,row,kind);
    if(!child||!parent.world.Same())return true;
    const WheatPlant41 born(child);auto* next=EditNativeWheat269State(child,true);
    if(!next)return true;
    // SetPlant/Start has already run on this actual child. Preserve its own
    // initial time (e.g. a fresh ObsidianWheat's30), then copy ONLY wheatType.
    next->source41=true;next->wheatType41=state.wheatType41;next->isFromWheat=true;
    if(born.Resolve())NativeWheat269ApplyMaterial(child);
    LawnNet::NetTrace("Fusion SourceWheat41 transform source=%u token=%u type=%u draw=%d pool=%u chosen=%u child=%u sourceMain=%d",
        parent.uid,parent.token,unsigned(state.wheatType41),draw,unsigned(pool.size()),kind,born.uid,FusionUsesSource41Plant(kind)?1:0);
    return true;
}
int SourceImitateHealth41(int before,float factor)
{
    const float f=float(before)*factor;
    const int add=!std::isfinite(f)||double(f)<-2147483648.||double(f)>=2147483648.?
        (std::numeric_limits<int32_t>::min)():int(f);
    const int64_t sum=int64_t(before)+add;
    return sum>2147483647?int(sum-4294967296LL):sum< -2147483648LL?int(sum+4294967296LL):int(sum);
}
bool SourceImitateTransform41(Plant* p,const NativeWheat269State state)
{
    auto* b=p->mBoard;const uint16_t oldKind=GetNativePlantData(p)->kind;
    std::vector<uint16_t> choices;Plant* q=nullptr;
    // Actual Get1x1Plants list order, WITHOUT a native-readiness filter.
    while(b->IteratePlants(q))
    {
        const auto* d=GetNativePlantData(q);
        if(!q||q->mDead||!q->mIsOnBoard||!d||q->mPlantCol!=p->mPlantCol||q->mRow!=p->mRow||d->kind==oldKind)continue;
        uint32_t tags=0;int attack=0;
        if(!TryGetNativeSourcePlantTags41(q,tags)||!GetNativeSourceAttackDamage41(q,attack))
            return false; // Unknown live mutable facts refuse the operation before RNG.
        const uint32_t excluded=Source41Generated::Tag41_flyingPlant|Source41Generated::Tag41_waterPlant|
            Source41Generated::Tag41_pumpkinPlant|Source41Generated::Tag41_potPlant;
        if((q->mPlantMaxHealth>300||attack!=0)&&!(tags&excluded))choices.push_back(d->kind);
    }
    if(choices.empty()){if(auto* s=EditNativeWheat269State(p))s->effect100Remaining41=3.f;return false;}
    float x=0,y=0;if(!EnsureNativeSourceEffect269(b,11)||!WheatPosition41(p,x,y)||state.count41==(std::numeric_limits<int32_t>::max)())return false;
    const WheatPlant41 parent(p);const int col=p->mPlantCol,row=p->mRow,order=p->mRenderOrder;
    // Source3F1BE0 draws a real same-cell kind BEFORE Die1/SetPlant.
    const int draw=RandRangeInt(0,int(choices.size())-1);const uint16_t kind=choices[size_t(draw)];
    p->Die(1);if(!parent.world.Same())return true;
    auto* child=WheatFactory41(parent.world,col,row,kind);if(!child||!parent.world.Same())return true;
    const WheatPlant41 born(child);
    // key18 belongs to the transformed child's actual class, not to303.
    // Explicit unsupported non-source child logic is not relabelled Source41.
    if(!SetNativeSourceImitateWheat18_41(child,state.count41))
    {LawnNet::NetTrace("Fusion SourceImitate41 selectedChildModifierUnavailable kind=%u uid=%u noReroll=1",kind,born.uid);return true;}
    if(!(child=born.Resolve()))return true;
    const float factor=.5f+float(state.count41)*.1f;
    child->mPlantMaxHealth=SourceImitateHealth41(child->mPlantMaxHealth,factor);
    child->mPlantHealth=SourceImitateHealth41(child->mPlantHealth,factor);
    auto* next=EditNativeWheat269State(child,true);if(!next)return true;
    next->source41=true;next->effect100Remaining41=30.f;next->count41=state.count41+1;
    NativeWheat269ApplyMaterial(child);if(!(child=born.Resolve()))return true;
    if(WheatPosition41(child,x,y))
        (void)SpawnNativeSourceEffect269(parent.world.board,11,x,y-float(.5*GetNativeFusionPixelsY(parent.world.board)),order,true);
    LawnNet::NetTrace("Fusion SourceImitate41 transform source=%u token=%u draw=%d chosen=%u child=%u count=%d key18=%.9g",
        parent.uid,parent.token,draw,kind,born.uid,state.count41+1,1.f+float(state.count41)*.3f);
    return true;
}
}
bool SourceWheat41Kind(uint16_t kind){return kind==240||kind==253||kind==303;}
bool NativeSourceWheat41WorldSupported(const Board* b)
{return Current(b)&&NativeSourceDamage41WorldSupported(b);}
bool InitializeNativeSourceWheat41(Plant* p)
{
    const auto* d=GetNativePlantData(p);
    if(!d||!FusionUsesSource41Plant(d->kind)||!SourceWheat41Kind(d->kind)||!NativeSourceWheat41WorldSupported(p->mBoard))return false;
    if(!Host(p))return true;
    const auto* def=FusionFindPlant(d->kind);if(!def||!def->hasStats)return false;
    if(auto* existing=EditNativeWheat269State(p);existing&&existing->source41)return true;
    auto* s=EditNativeWheat269State(p,true);if(!s)return false;*s={};s->source41=true;
    if(d->kind==303)s->effect100Remaining41=3.f;
    else {s->wheatType41=d->kind==240?2:1;s->isFromWheat=true;s->wheatTime=d->kind==240?30.f:0.f;}
    // Actual240 prefab recover=false. Ordinary profile excludes the separate
    // BoardGame1/WheatProtection fast-start branches, never guessed from waves.
    p->mPlantHealth=p->mPlantMaxHealth=def->maxHealth;p->SetSleeping(false);p->mWakeUpCounter=0;
    p->mLaunchCounter=p->mStateCountdown=p->mShootingCounter=p->mDoSpecialCountdown=0;p->mState=STATE_NOTREADY;
    auto* edit=GetNativePlantData(p);edit->animationSpeed=RandRangeFloat(.9f,1.1f);edit->idleSeconds=0;edit->shootSeconds=-1;
    edit->productionTicks=edit->pendingProductionTicks=0;return true;
}
bool UpdateNativeSourceWheat41(Plant* p)
{
    auto* s=EditNativeWheat269State(p);if(!s||!s->source41||!NativeWheat269StateValid(*s))return false;
    if(!SourceWheatRunning41(p)||s->lastTick==p->mBoard->mMainCounter)return false;
    s->lastTick=p->mBoard->mMainCounter;
    // Effect100.OnUpdate is independent of the wheat/enemy/Animator gate.
    if(s->effect100Remaining41>=0)
    {
        const float remaining=s->effect100Remaining41-.01f;
        s->effect100Remaining41=(std::max)(0.f,remaining);
        if(remaining<0&&SourceImitateTransform41(p,*s))return true;
    }
    if(p->mDead)return true;
    // A failed query consumed no actor/RNG; reacquire because no map reference
    // is allowed to outlive a recursive factory/death callback.
    s=EditNativeWheat269State(p);if(!s||!s->source41)return false;
    if(s->wheatType41&&GetNativePlantData(p)->animationSpeed>0&&SourceWheatEnemies41(p))
    {
        s->wheatTime=s->wheatTime+.01f;
        if(s->wheatTime>31.f)
        {
            s->wheatTime=(std::min)(32.f,s->wheatTime);
            return SourceWheatTransform41(p,*s);
        }
    }
    return false;
}
}
