#include "FusionNativeTools268.h"
#include "../../SexyAppFramework/DDInterface.h"
#include "FusionNativeCapturedSourcePlant314.h"
#include "FusionNativePainting210_41.h"
#include "FusionSourcePaintCanvas210_41.h"
#include "FusionNativePresentGift41.h"
#include "FusionSourceDelayedAction41Rules.h"
#include "FusionPlantAttack41Timeline.h"
#include "../Net/NetManager.h"
#include "../Widget/LawnDialog.h"
#include "../Widget/GameButton.h"
#include "../CursorObject.h"
#include "../MessageWidget.h"
#include "../../SexyAppFramework/MemoryImage.h"
#include "../../SexyAppFramework/SexyMatrix.h"
#include "../../Resources.h"
#include "../ModText.h"
#include "../../SexyAppFramework/Graphics.h"
#include <wincrypt.h>
#pragma comment(lib,"Advapi32.lib")
#include "FusionNativeWaterPlants267.h"
#include "FusionNativePotTail41.h"
#include "FusionNativeLittleSquash41.h"
#include "FusionNativeDroppedCards269.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativeTower41.h"
#include "../Net/NetPresentation.h"
#include "FusionNativeWorldRemainder269.h"
#include "FusionNativeProducer.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativeSeaLantern267.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeDefender.h"
#include "FusionNativeReactive41.h"
#include "FusionNativeCold.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeEquipment.h"
#include "FusionNativeEquipment268.h"
#include "FusionSourceBamboo41Rules.h"
#include "FusionShulk268Rules.h"
#include "FusionNativeVisual.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativePlacement.h"
#include "FusionMiasmaCollision41.h"
#include "../Zombie.h"
#include "../Projectile.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionNativeCannon268.h"
#include "FusionNativeEffects269.h"
#include "FusionNativeZombie313Dispatch.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include "FusionNativePlantDisable363.h"
#include "FusionNative.h"
#include "FusionNativeMoney.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Coin.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../Sexy.TodLib/TodFoley.h"

namespace LawnFusion
{
#include "FusionSourcePainting210_41.inc"
#include "FusionSourcePaintingMenu210_41.inc"
namespace
{
NativePlantData* HostData(Plant* plant)
{
    if (!plant || !plant->mApp || !plant->mBoard || plant->mApp->mBoard != plant->mBoard ||
        plant->mDead || plant->mNetGhost || plant->mApp->NetIsClient() || !plant->mIsOnBoard || !plant->IsInPlay()) return nullptr;
    auto* data = GetNativePlantData(plant);
    return data && IsNativeProducerKind(data->kind) && GetNativeSeedForPlant(data->kind) == plant->mSeedType ? data : nullptr;
}

bool Gameplay(Plant* plant)
{
    return CanApplyNativeFusionGameplay(plant->mBoard);
}

int& Counter(Plant* plant, NativePlantData& data)
{
    return data.kind == 1000 ? data.productionTicks : plant->mLaunchCounter;
}

}

bool EmitNativeSourceSun(Plant* plant, uint16_t sourceItem, bool sound)
{
    int value=0;
    if (!plant || !TryGetFusionSourceSunValue(sourceItem,value) || !plant->mBoard || !plant->mApp ||
        plant->mApp->mBoard!=plant->mBoard || plant->mApp->NetIsClient() || plant->mNetGhost ||
        !IsNativeFusionBoard(plant->mBoard) || plant->mDead || !plant->mIsOnBoard || !Gameplay(plant) ||
        !NativeSourceSunCoinCanFit41(plant->mBoard,1)) return false;
    if(NativeSourceSetCoinSunNull41(plant->mBoard)){if(sound)plant->mApp->PlayFoley(FOLEY_SPAWN_SUN);return true;}
    const CoinType type=value<25?COIN_SMALLSUN:value<50?COIN_SUN:COIN_LARGESUN;
    auto* coin=plant->mBoard->AddCoin(plant->mX,plant->mY,type,COIN_MOTION_FROM_PLANT,SEED_NONE,value);
    if (!coin || !AttachNativeCoinValue(plant->mBoard,coin,value)) return false;
    if(const auto*d=GetNativePlantData(plant);d&&FusionUsesSource41Plant(d->kind)){
        auto*c=GetNativeContext(plant->mBoard);const auto i=c->coinValues.find(plant->mBoard->mCoins.DataArrayGetID(coin));
        if(i!=c->coinValues.end())i->second.sourceSunItem41=sourceItem;
    }
    NativeSourceProducerSunBorn41(coin);
    if (sound) plant->mApp->PlayFoley(FOLEY_SPAWN_SUN);
    LawnNet::NetTrace("Fusion native Producer sourceSun plant=%u kind=%u coin=%u item=%u value=%d tick=%d",
        plant->mNetId,GetNativePlantData(plant)->kind,coin->mNetId,sourceItem,value,plant->mBoard->mMainCounter);
    return true;
}

bool EmitNativeSunBatch(Plant* plant, int count, bool sound)
{
    if (!plant || !plant->mBoard || !plant->mApp || plant->mApp->mBoard != plant->mBoard ||
        plant->mDead || plant->mNetGhost || plant->mApp->NetIsClient() || !plant->mIsOnBoard ||
        !plant->IsInPlay() || !Gameplay(plant)) return false;
    const auto* data = GetNativePlantData(plant);
    if (!data || GetNativeSeedForPlant(data->kind) != plant->mSeedType) return false;
    auto* board = plant->mBoard;
    if (!NativeSourceSunCoinCanFit41(board,count)) return false;
    for (int i = 0; i < count; ++i)
        board->AddCoin(plant->mX,plant->mY,COIN_SUN,COIN_MOTION_FROM_PLANT);
    if (sound) plant->mApp->PlayFoley(FOLEY_SPAWN_SUN);
    LawnNet::NetTrace("Fusion native Producer emit id=%u token=%u kind=%u count=%d value=25 sound=%d tick=%d nextDeadline=%d",
        plant->mNetId,data->instanceToken,data->kind,count,sound ? 1 : 0,board->mMainCounter,
        data->kind == 1000 ? data->productionTicks : plant->mLaunchCounter);
    return true;
}

bool IsNativeProducer(const Plant* plant)
{
    const auto* data = GetNativePlantData(plant);
    return data && IsNativeProducerKind(data->kind);
}

void InitializeNativeProducer(Plant* plant)
{
    const auto* source=GetNativePlantData(plant);
    if(source&&FusionUsesSource41Plant(source->kind)&&SourceProducer41Kind(source->kind)){(void)InitializeNativeSourceProducer41(plant);return;}
    auto* data = HostData(plant);
    const auto* profile = data ? FindFusionProducerProfile(data->kind) : nullptr;
    const auto* definition = data ? FusionFindPlant(data->kind) : nullptr;
    if (!profile || !FusionProducerProfileValid(*profile) || !definition || !definition->hasStats ||
        definition->maxHealth <= 0 || definition->productionIntervalSeconds != profile->intervalSeconds) return;
    int initial = 0;
    const float initialSeconds = RandRangeFloat(4,7);
    if (!TryGetFusionProducerInitialTicks(*profile,initialSeconds,initial)) return;
    plant->mPlantHealth = plant->mPlantMaxHealth = definition->maxHealth;
    Counter(plant,*data) = initial;
    if (data->kind != 1000) plant->mLaunchRate = static_cast<int>(profile->intervalSeconds*100);
    data->productionTicks = initial; // Pure producers mirror their actual native counter.
    data->pendingProductionTicks = 0;
    data->producerRewardFlags = 0;
    LawnNet::NetTrace("Fusion native Producer init id=%u token=%u kind=%u hp=%d initialSeconds=%.9g counter=%d interval=%.1f count=%d tick=%d",
        plant->mNetId,data->instanceToken,data->kind,plant->mPlantMaxHealth,initialSeconds,initial,
        profile->intervalSeconds,profile->periodicCoinCount,plant->mBoard->mMainCounter);
}

bool UpdateNativeProducer(Plant* plant)
{
    if (!IsNativeProducer(plant)) return false;
    if(const auto* d=GetNativePlantData(plant);d&&FusionUsesSource41Plant(d->kind)&&SourceProducer41Kind(d->kind))return UpdateNativeSourceProducer41(plant);
    auto* data = HostData(plant);
    if (!data || !Gameplay(plant) || plant->mBoard->mPaused || plant->mSquished || plant->mPlantHealth <= 0) return true;
    const auto& profile = *FindFusionProducerProfile(data->kind);
    // Invoke has already been scheduled: process it before the animator gate.
    if (AdvanceFusionProducerPending(data->pendingProductionTicks,FusionProducerMaximumPendingTicks(data->kind,FusionUsesSource41Plant(data->kind))))
    {
        const bool emitted = profile.mode == FusionProducerMode::Marigold ? EmitNativeMoneyCoins(plant,profile.periodicCoinCount) :
            data->kind==1136||data->kind==1137 ? EmitNativeMoneyItem(plant->mBoard,float(plant->mX+20),float(plant->mY+20),38) :
            data->kind==1184 ? EmitNativeSourceSun(plant,2) :
            data->kind==1031 ? EmitNativeSourceSun(plant,data->batchMode?0:2) : EmitNativeSunBatch(plant,profile.periodicCoinCount,true);
        if (!emitted)
        {
            data->pendingProductionTicks = 1;
            // Saturated native arrays retain the whole callback. Stall this
            // producer until it fits, rather than overwriting an older Invoke.
            return true;
        }
    }
    // Native nut cosmetic mAnimRate0 is not source Animator.speed0. Ordinary
    // source property1 is the supported baseline; future freezes need an
    // explicit gameplay status, not a test of the reanimation's art rate.
    if (!FusionProducerGateOpen(profile,true,plant->mApp->IsIZombieLevel(),NativePlantDisabled363(plant)?0.f:1.f)) return true;
    int& counter = Counter(plant,*data);
    if (AdvanceFusionProducerCounter(counter))
    {
        int cycle = 0;
        const bool valid = FusionProducerUsesSource41Cycle(profile) ? TryGetFusionProducerCycleTicks(profile,RandRangeFloat(.95f,1.05f),cycle) :
            profile.mode == FusionProducerMode::MoneyPot ? TryGetFusionProducerCycleTicks(profile,RandRangeFloat(.9f,1.1f),cycle) :
            profile.mode == FusionProducerMode::Marigold ? TryGetFusionProducerCycleTicks(profile,RandRangeFloat(-2,2),cycle) :
            TryGetFusionProducerCycleTicks(profile,RandRangeInt(-2,2),cycle);
        if (!valid) return true;
        counter = cycle;
        const int delay=FusionProducerMaximumPendingTicks(data->kind,FusionUsesSource41Plant(data->kind));
        data->pendingProductionTicks=delay;
        if (plant->mEatenFlashCountdown < delay)
            plant->mEatenFlashCountdown=delay;
        LawnNet::NetTrace("Fusion native Producer trigger id=%u token=%u kind=%u count=%d cycle=%d pending=%d tick=%d nextDeadline=%d",
            plant->mNetId,data->instanceToken,data->kind,profile.periodicCoinCount,cycle,delay,plant->mBoard->mMainCounter,cycle);
    }
    if (data->kind != 1000) data->productionTicks = counter;
    return true;
}

void NativeProducerHealthChanged(Plant* plant)
{
    auto* data = HostData(plant);
    if (!data || data->kind != 1006 || !Gameplay(plant)) return;
    int count = 0;
    if (!TryConsumeFusionSunNutReward(plant->mPlantHealth,plant->mApp->IsIZombieLevel(),data->producerRewardFlags,count) || !count) return;
    // Capacity is a bounded native adaptation: consume the threshold bit and
    // omit the complete synchronous callback, never emit a partial reward.
    if (!EmitNativeSunBatch(plant,count,true))
        LawnNet::NetTrace("Fusion native Producer threshold omitted capacity id=%u hp=%d flags=%u count=%d",
            plant->mNetId,plant->mPlantHealth,data->producerRewardFlags,count);
}

void NativeProducerDying(Plant* plant)
{
    auto* data = HostData(plant);
    if (!data || data->kind != 1006 || !Gameplay(plant) || plant->mApp->IsIZombieLevel()) return;
    // Lethal direct-health writers also cross the low band before source Die.
    // A bite-path health hook may already have consumed that same one-shot bit.
    NativeProducerHealthChanged(plant);
    if (!EmitNativeSunBatch(plant,2,false))
        LawnNet::NetTrace("Fusion native Producer death omitted capacity id=%u count=2",plant->mNetId);
}

namespace
{
struct ProducerWorld41
{
    LawnApp* app;Board* board;uint64_t serial;uint32_t epoch;
    explicit ProducerWorld41(Board* b):app(b->mApp),board(b),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch){}
    bool Same()const
    {if(!app||app->mBoard!=board||!serial||GetNativeContextLifetimeSerial41(board)!=serial)return false;const auto*c=GetNativeContext(board);return c&&c->epoch==epoch&&!c->adventureTeardown;}
};
struct ProducerPlant41
{
    ProducerWorld41 world;uint32_t uid,token;uint16_t kind;
    explicit ProducerPlant41(Plant* p):world(p->mBoard),uid(p->mBoard->mPlants.DataArrayGetID(p)),token(GetNativePlantData(p)->instanceToken),kind(GetNativePlantData(p)->kind){}
    Plant* Resolve()const
    {if(!world.Same())return nullptr;auto*p=world.board->mPlants.DataArrayTryToGet(uid);const auto*d=GetNativePlantData(p);return p&&!p->mDead&&d&&d->kind==kind&&d->instanceToken==token?p:nullptr;}
};
int ProducerI32(uint32_t bits){return bits&0x80000000u?int(int64_t(bits)-0x100000000LL):int(bits);}
int ProducerCvtt(float f)
{return !std::isfinite(f)||double(f)<-2147483648.||double(f)>=2147483648.?(std::numeric_limits<int32_t>::min)():int(f);}
NativeCoinData* SourceCoin41(Coin* coin)
{
    if(!coin||!coin->mBoard)return nullptr;auto*c=GetNativeContext(coin->mBoard);if(!c)return nullptr;
    auto it=c->coinValues.find(coin->mBoard->mCoins.DataArrayGetID(coin));return it==c->coinValues.end()?nullptr:&it->second;
}
bool SourceProducerSun41(Plant* plant,uint16_t item,int count=1,bool bind=false)
{
    int value=0;if(!plant||count<1||!TryGetFusionSourceSunValue(item,value)||
       !NativeSourceSunCoinCanFit41(plant->mBoard,count))return false;
    if(NativeSourceSetCoinSunNull41(plant->mBoard))return true;
    const ProducerPlant41 key(plant);
    for(int i=0;i<count;++i)
    {
        plant=key.Resolve();if(!plant)return false;
        const CoinType type=value<25?COIN_SMALLSUN:value<50?COIN_SUN:COIN_LARGESUN;
        NativeSourceSunBirth41Scope birth41(key.kind==1245?2:0);
        auto* coin=plant->mBoard->AddCoin(plant->mX,plant->mY,type,COIN_MOTION_FROM_PLANT,SEED_NONE,value);
        if(!key.world.Same()||!coin||!AttachNativeCoinValue(key.world.board,coin,value))return false;
        auto* data=SourceCoin41(coin);if(!data)return false;data->sourceSunItem41=item;
        if(bind&&key.kind!=1245){plant=key.Resolve();if(!plant||!BindNativeSourceProducerSun41(coin,plant))return false;}
    }
    return true;
}
bool SourceProducerClockEvent41(const NativePlant41Key& key)
{
    auto*p=ResolveNativeAttributePlant41(key);if(!p)return false;
    auto*d=GetNativePlantData(p);auto*s=EditNativeSourceProducer41(p);if(!s)return false;
    if(key.kind==230||key.kind==231||key.kind==232||key.kind==1446)
    {
        s->stage=key.kind==1446?1:0;
        LawnNet::NetPlaySourceSound284(key.app,56,.5f,1.f);return true;
    }
    if(key.kind==210)return NativeSourcePaintingAttribute210_41(p);
    //974 has its own nonempty AttributeEvent.
    return false;
}
bool SourceScaredyNear41(Plant* p,bool& hasNearbyZombie)
{
    hasNearbyZombie=false;if(GetNativeDefenderPotKind(p)==1200)return true;
    float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
    Zombie*z=nullptr;
    while(p->mBoard->IterateZombies(z))
    {
        if(z->mDead||z->mMindControlled)continue;const int status=GetNativeFusionZombieStatus(z);
        if(status==22||status==23||status==24||status==44)continue;
        std::array<MiasmaPoint41,8> points{};uint8_t n=0;bool active=false;
        if(!QueryNativeMiasmaRootCollider41(z,points,n,active))return false;if(!active)continue;
        SourceAttackPoint41 polygon[8];const double py=GetNativeFusionPixelsY(p->mBoard);
        for(unsigned j=0;j<n;++j)polygon[j]={(points[j].x-x)/kFusionBasePixelsX,(y-points[j].y)/py};
        bool hit=false;if(!TrySource1425NearBox41(0,0,polygon,n,hit))return false;if(hit){hasNearbyZombie=true;break;}
    }
    return true;
}
bool SourceDoomSeed41(Plant* p)
{
    const ProducerPlant41 key(p);std::vector<std::pair<int,int>> cells;
    for(int c=p->mPlantCol-1;c<=p->mPlantCol+1;++c)for(int r=p->mRow-1;r<=p->mRow+1;++r)
        if(p->mBoard->IsValidGridCell(c,r))cells.emplace_back(c,r);
    // Source retries another ORIGINAL cell only after its real SetPlant failed.
    while(!cells.empty())
    {
        const int draw=RandRangeInt(0,int(cells.size())-1);const auto cell=cells[size_t(draw)];
        NativePlantData incoming;incoming.kind=1249;incoming.owner=LawnNet::NET_SHARED_OWNER;
        if(!key.world.Same())return true;
        auto* child=TrySpawnNativeFusionPlant(key.world.board,cell.first,cell.second,incoming);
        if(!key.world.Same()||child)return true;cells.erase(cells.begin()+draw);
    }
    return true;
}
bool SourceConsumeProducerBullets41(Plant* p,bool makeSun,bool bindSun,int& count)
{
    count=0;float x=0,y=0;const auto kind=GetNativePlantData(p)->kind;
    const char* shoot=kind==1304?"SunFlower_head/flowers":"face";
    if(!GetNativeSourcePlantNodePoint(p,shoot,x,y))return false;
    const ProducerPlant41 key(p);struct Shot{uint32_t uid;uint16_t id;};std::vector<Shot> shots;Projectile*q=nullptr;
    while(p->mBoard->IterateProjectiles(q))
    {
        const auto*d=GetNativeProjectileData(q);
        if(q->mDead||!d||d->isZombieBullet||(kind!=1304&&d->kind==165))continue;
        // The native projectile's own admitted collider is the shared body
        // witness; no zombie AABB or invented source prefab shape is used.
        const auto r=q->GetProjectileRect();const double py=GetNativeFusionPixelsY(p->mBoard);
        const double dx=((std::max)(double(r.mX),(std::min)(double(x),double(r.mX+r.mWidth)))-x)/kFusionBasePixelsX;
        const double dy=((std::max)(double(r.mY),(std::min)(double(y),double(r.mY+r.mHeight)))-y)/py;
        if(dx*dx+dy*dy<=4.)shots.push_back({p->mBoard->mProjectiles.DataArrayGetID(q),q->mNetId});
    }
    if(makeSun&&!NativeSourceSunCoinCanFit41(key.world.board,int(shots.size()),kind==954))return false;
    for(auto ref:shots)
    {
        if(!(p=key.Resolve()))return true;q=key.world.board->mProjectiles.DataArrayTryToGet(ref.uid);const auto*d=GetNativeProjectileData(q);
        if(!q||q->mDead||q->mNetId!=ref.id||!d)continue;const int oldDamage=d->damage;
        const float px=q->mPosX+20,py=q->mPosY+q->mPosZ+20;
        (void)SpawnNativeSourceEffect269(key.world.board,33,px,py,q->mRenderOrder,true);
        if(!key.world.Same())return true;
        if(makeSun)
        {
            auto* coin=key.world.board->AddCoin(px-20,py-20,COIN_SMALLSUN,COIN_MOTION_FROM_PLANT,SEED_NONE,5,false,kind==954);
            if(!key.world.Same())return true;
            if(coin&&AttachNativeCoinValue(key.world.board,coin,5))
            {
                auto*c=SourceCoin41(coin);c->sourceSunItem41=13;
                if(bindSun&&(p=key.Resolve())&&BindNativeSourceProducerSun41(coin,p))c->sourceSunFollowValue41=oldDamage;
            }
        }
        if(!key.world.Same())return true;q=key.world.board->mProjectiles.DataArrayTryToGet(ref.uid);
        if(q&&!q->mDead&&q->mNetId==ref.id){q->Die();++count;}
    }
    return true;
}
bool SourceSolarTarget41(Plant* p,Zombie*z,float& x,float& y)
{
    const auto* source=GetNativeSourceZombieData(z);
    if(!z||!source||z->mDead||z->mMindControlled||source->beforeDying||GetNativeFusionZombieStatus(z)==1||
       !GetNativeSourceZombie269NodePoint(z,"",x,y))return false;
    const double sourceX=(x-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
    // Plant.Awake copies source Board.maxX+D8 into vision+178. The existing
    // native source board extends the same right edge for its tenth column.
    const double vision=10.+1.35*(p->mBoard->GetColumnCount()-9);return sourceX<vision;
}
bool SourceSolarCannon41(Plant* p,bool everyTarget)
{
    const ProducerPlant41 key(p);float x=0,y=0,rootX=0,rootY=0;int raw=0;
    if(!GetNativeSourcePlantNodePoint(p,"face",x,y)||!GetNativeSourcePlantNodePoint(p,"",rootX,rootY)||!GetNativeSourceAttackDamage41(p,raw))return false;
    struct Aim{uint32_t uid;float x,y;};std::vector<Aim> aims;Zombie*z=nullptr;double best=(std::numeric_limits<double>::max)();Aim closest{};
    while(p->mBoard->IterateZombies(z))
    {
        float tx=0,ty=0;if(!SourceSolarTarget41(p,z,tx,ty))continue;
        const Aim aim{p->mBoard->mZombies.DataArrayGetID(z),tx,ty};
        if(everyTarget)aims.push_back(aim);
        else {const double dx=(tx-rootX)/kFusionBasePixelsX,dy=(ty-rootY)/GetNativeFusionPixelsY(p->mBoard),distance=dx*dx+dy*dy;if(distance<best){best=distance;closest=aim;}}
    }
    if(!everyTarget&&closest.uid)aims.push_back(closest);
    if(aims.empty())return everyTarget||SourceProducerSun41(p,1);
    if(everyTarget)
    {
        int consumed=0;if(!SourceConsumeProducerBullets41(p,false,false,consumed))return false;
        raw=ProducerI32(uint32_t(raw)+uint32_t(ProducerCvtt(float(raw)*.02f*float(consumed))));
    }
    // Source changes only the newly created projectile's Y after SetBullet:
    // Board.rowCount+150 *1.5, NOT Board.maxY+DC or a second missile clock.
    const float bornY=float(key.world.board->GridToPixelY(0,0)+50+
        (2.3-GetNativeFusionRowCount(key.world.board)*1.5)*GetNativeFusionPixelsY(key.world.board));
    for(const auto& aim:aims)
    {
        if(!(p=key.Resolve()))return true;auto*q=SpawnNativeSourceSunCannon41(key.world.board,p->mRow,raw,x,bornY,aim.x,aim.y);
        if(!key.world.Same())return true;if(!q)return false;
        if(!everyTarget)
        {
            const auto uid=key.world.board->mProjectiles.DataArrayGetID(q);const auto id=q->mNetId;int consumed=0;
            if(!SourceConsumeProducerBullets41(p,false,false,consumed))return true;
            if(!key.world.Same())return true;q=key.world.board->mProjectiles.DataArrayTryToGet(uid);
            if(q&&!q->mDead&&q->mNetId==id)if(auto*d=GetNativeProjectileData(q))d->damage=ProducerI32(uint32_t(raw)+uint32_t(ProducerCvtt(float(raw)*.02f*float(consumed))));
        }
    }
    return true;
}
bool SourceIceSun41(Plant* p)
{
    const ProducerPlant41 key(p);auto*b=p->mBoard;
    // Source first emits its ordinary Sun, then one SmallSun for EACH frozen
    // source Zombie, including a controlled one. +114 is freezeSpeed, not age.
    struct Victim{uint32_t uid;int col,row;};std::vector<Victim> frozen;Zombie*z=nullptr;
    while(b->IterateZombies(z))if(!z->mDead&&z->mIceTrapCounter>0)
    {
        float x=0,y=0;if(!z->GetShadowCenter(x,y))continue;
        frozen.push_back({b->mZombies.DataArrayGetID(z),b->PixelToGridX(int(x),int(y)),z->mRow});
    }
    if(!SourceProducerSun41(p,0))return false;
    for(const auto& victim:frozen)
    {
        if(!(p=key.Resolve()))return true;z=b->mZombies.DataArrayTryToGet(victim.uid);if(!z||z->mDead)continue;
        const float x=float(b->GetCellCenterX(victim.col,victim.row)),y=float(b->GridToPixelY(victim.col,victim.row)+50);
        auto*c=b->AddCoin(x-20,y-20,COIN_SMALLSUN,COIN_MOTION_FROM_PLANT,SEED_NONE,15);
        if(!key.world.Same())return true;if(c&&AttachNativeCoinValue(b,c,15))SourceCoin41(c)->sourceSunItem41=2;
    }
    if(!(p=key.Resolve()))return true;auto*d=GetNativePlantData(p);d->sourceAttributeCount41=ProducerI32(uint32_t(d->sourceAttributeCount41)-1u);
    const int ticks=d->sourceAttributeCount41>0?0:400;float x=0,y=0;
    if(!GetNativeSourcePlantNodePoint(p,"",x,y))return true;
    if(ticks){p->Die(0);if(!key.world.Same())return true;}
    (void)ApplyNativeSourceGlobalFreeze41(b,x,y,ticks);return true;
}
}
SourceProducer41State* EditNativeSourceProducer41(Plant* p)
{
    auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceProducer41Kind(d->kind)?&d->sourceProducer41:nullptr;
}
const SourceProducer41State* GetNativeSourceProducer41(const Plant* p)
{return EditNativeSourceProducer41(const_cast<Plant*>(p));}
bool NativeSourceProducer41WorldSupported(const Board* b)
{return b&&b->mApp&&b->mApp->mBoard==b&&NativeSourceDamage41WorldSupported(b);}
bool InitializeNativeSourceProducer41(Plant* p)
{
    const auto*d=GetNativePlantData(p);if(!d||!FusionUsesSource41Plant(d->kind)||!SourceProducer41Kind(d->kind)||!NativeSourceProducer41WorldSupported(p->mBoard))return false;
    if(p->mNetGhost||p->mApp->NetIsClient())return true;
    auto*s=EditNativeSourceProducer41(p);if(!s)return false;if(s->ready)return true;
    if(d->kind==210)(void)RandRangeFloat(.9f,1.1f);
    if(!TryInitializeSourceProducer41(d->kind,RandRangeFloat(4,7),*s))return false;
    auto* edit=GetNativePlantData(p);edit->productionTicks=edit->pendingProductionTicks=0;
    p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;
    if(d->kind!=974)edit->sourceAttribute41={};edit->sourceAttributeCount41=0;
    if(d->kind==230||d->kind==231||d->kind==232){edit->sourceAttributeCount41=12;edit->sourceAttribute41={true,120,-1,0,false,0};}
    else if(d->kind==1446)edit->sourceAttribute41={true,120,-1,0,false,0};
    else if(d->kind==1325)edit->sourceAttributeCount41=3;
    else if(d->kind==210)edit->sourceAttribute41={true,5,-1,0,false,0};
    edit->shootSeconds=-1;return d->kind!=210||InitializeNativeSourcePainting210_41(p);
}
namespace {thread_local uint8_t sourceSunBirthMove41=0;}
NativeSourceSunBirth41Scope::NativeSourceSunBirth41Scope(uint8_t value):previous(sourceSunBirthMove41){sourceSunBirthMove41=value;}
NativeSourceSunBirth41Scope::~NativeSourceSunBirth41Scope(){sourceSunBirthMove41=previous;}
Coin* CreateNativeSourceSunItemAt41(Board*b,uint16_t item,float x,float y,uint8_t move,bool sourceFreeSet41)
{
 int value=0;if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||
    !std::isfinite(x)||!std::isfinite(y)||std::abs(x)>4096||std::abs(y)>4096||(move!=0&&move!=2)||
    !TryGetFusionSourceSunValue(item,value)||NativeSourceSetCoinSunNull41(b,sourceFreeSet41)||!NativeSourceSunCoinCanFit41(b,1,sourceFreeSet41))return nullptr;
 const ProducerWorld41 world(b);NativeSourceSunBirth41Scope birth(move);
 const CoinType type=value<25?COIN_SMALLSUN:value<50?COIN_SUN:COIN_LARGESUN;
 auto*c=b->AddCoin(int(x-20),int(y-20),type,COIN_MOTION_FROM_PLANT,SEED_NONE,value,false,sourceFreeSet41);
 if(!world.Same()||!c||!AttachNativeCoinValue(b,c,value))return nullptr;
 auto*d=SourceCoin41(c);if(!d)return nullptr;d->sourceSunItem41=item;return c;
}
bool BindNativeSourceProducerSun41(Coin* coin,Plant* p)
{
    const auto*d=GetNativePlantData(p);auto*c=SourceCoin41(coin);
    if(!coin||!p||!c||!d||coin->mBoard!=p->mBoard||p->mDead||p->mNetGhost||p->mApp->NetIsClient()||
       !FusionUsesSource41Plant(d->kind)||(d->kind!=1245&&d->kind!=351&&d->kind!=954)||!d->instanceToken||!p->mNetId)return false;
    c->sourceSunAction41=d->kind==1245||d->kind==351?1:2;c->sourceSunTargetId41=p->mNetId;c->sourceSunTargetToken41=d->instanceToken;return true;
}
void NativeSourceProducerSunBorn41(Coin* coin)
{
    if(!coin||sourceSunBirthMove41!=0||!coin->IsSun()||coin->mNetGhost||!coin->mApp||coin->mApp->NetIsClient()||
       !coin->mBoard||coin->mApp->mBoard!=coin->mBoard||!NativeSourceProducer41WorldSupported(coin->mBoard))return;
    auto*b=coin->mBoard;const int col=b->PixelToGridX(int(coin->mPosX+20),int(coin->mPosY+20));
    const int row=b->PixelToGridY(int(coin->mPosX+20),int(coin->mPosY+20));const auto*c=GetNativeContext(b);if(!c)return;
    const auto order=c->sourceGridPlantOrder41;
    // Actual Lawnf.GetRangePlants: ascending column, ascending row, existing
    // BoardGrid insertion order inside each cell. CoinSun.Start invokes every
    // real ISunCollector; each direct delegate assignment replaces the last.
    for(int x=(std::max)(0,col-2);x<=(std::min)(b->GetColumnCount()-1,col+2);++x)
     for(int y=(std::max)(0,row-2);y<=(std::min)(GetNativeFusionRowCount(b)-1,row+2);++y)
      for(auto uid:order){auto*p=b->mPlants.DataArrayTryToGet(uid);const auto*d=GetNativePlantData(p);
        if(!p||p->mDead||!d||(d->kind!=1245&&d->kind!=351)||!FusionUsesSource41Plant(d->kind)||p->mPlantCol!=x||p->mRow!=y)continue;
        if(!SourceCoin41(coin)&&!AttachNativeCoinValue(b,coin,coin->GetSunValue()))return;
        (void)BindNativeSourceProducerSun41(coin,p);
      }
}

bool UpdateNativeSourceProducerSun41(Coin* coin)
{
    auto*c=SourceCoin41(coin);if(!c||!c->sourceSunAction41)return false;
    if(coin->mDead||coin->mNetGhost||!coin->mApp||coin->mApp->NetIsClient())return true;
    auto*b=coin->mBoard;if(!b||coin->mApp->mBoard!=b||b->mPaused||b->mTimeStopCounter||!NativeSourceProducer41WorldSupported(b))return true;
    if(!c->sourceSunTargetId41){coin->Die();return true;}
    Plant*target=nullptr,*p=nullptr;while(b->IteratePlants(p))if(const auto*d=GetNativePlantData(p);d&&
        !p->mDead&&p->mNetId==c->sourceSunTargetId41&&d->instanceToken==c->sourceSunTargetToken41&&
        (c->sourceSunAction41==1?(d->kind==1245||d->kind==351):d->kind==954)){target=p;break;}
    if(!target){coin->Die();return true;}
    float x=0,y=0;
    // Actual1245 Plant.shoot+B0 -> FumeShroom_head/Shoot.954 target path is
    // resolved by its own source binding when that callback is activated.
    if(!GetNativeSourcePlantNodePoint(target,c->sourceSunAction41==1?"FumeShroom_head/Shoot":"face",x,y))return true;
    const double dx=(x-(coin->mPosX+20))/kFusionBasePixelsX,dy=(y-(coin->mPosY+20))/GetNativeFusionPixelsY(b);
    ++coin->mCoinAge; // Owns the one existing native Coin age, never another clock.
    coin->mPosX+=(x-(coin->mPosX+20))*.05f;coin->mPosY+=(y-(coin->mPosY+20))*.05f;
    if(dx*dx+dy*dy<=1.)
    {
        coin->mScale+=(0.f-coin->mScale)*.03f;
        if(coin->mScale<=.3f)coin->ScoreCoin();
    }
    return true;
}
bool DispatchNativeSourceProducerSun41(Coin* coin,int value)
{
    auto*c=SourceCoin41(coin);if(!c||!c->sourceSunAction41)return false;
    // A typed claimed tombstone prevents a repeated callback. Coin::ScoreCoin
    // already marked the actual generation dead; its metadata still exists.
    const auto saved=*c;if(!saved.sourceSunTargetId41)return true;
    if(!coin->mApp||coin->mApp->mBoard!=coin->mBoard||coin->mApp->NetIsClient()||coin->mNetGhost)return true;
    c->sourceSunTargetId41=0;c->sourceSunTargetToken41=0;
    Plant*p=nullptr;
    while(coin->mBoard->IteratePlants(p))
    {
        const auto*d=GetNativePlantData(p);
        if(d&&p->mNetId==saved.sourceSunTargetId41&&d->instanceToken==saved.sourceSunTargetToken41&&(saved.sourceSunAction41==1?(d->kind==1245||d->kind==351):d->kind==954)&&!p->mDead)
        {const int actual=saved.sourceSunFollowValue41== -1?value:saved.sourceSunFollowValue41;if(d->kind==351)(void)ChargeNativeSourceTower351_41(p,actual);else (void)ChargeNativeSourceProducer41(p,actual);break;}
    }
    return true; // Actual action replaces Board.AddSun; no dead-owner redirect.
}
bool ChargeNativeSourceProducer41(Plant* p,int value)
{
    auto*d=GetNativePlantData(p);if(!d||!NativeSourceProducer41WorldSupported(p->mBoard)||!SourceProducer41Kind(d->kind)||p->mDead||p->mNetGhost||p->mApp->NetIsClient())return false;
    if(d->kind==1245)
    {const int delta=ProducerCvtt(float(value)* -1.3f);d->sourceAttributeCount41=ProducerI32(uint32_t(d->sourceAttributeCount41)-uint32_t(delta));return true;}
    if(d->kind==954)
    {
        auto*s=EditNativeSourceProducer41(p);int damage=0;if(!s||!GetNativeSourceAttackDamage41(p,damage))return false;
        const ProducerPlant41 key(p);
        d->sourceAttributeCount41=ProducerI32(uint32_t(d->sourceAttributeCount41)+uint32_t(value)*(s->stage?2u:1u));
        if(!s->stage&&d->sourceAttributeCount41>=damage)
        {
            d->sourceAttributeCount41=ProducerI32(uint32_t(d->sourceAttributeCount41)-uint32_t(damage));
            (void)SpawnNativeSourceUltimateSun41(p,damage);
        }
        if(!(p=key.Resolve()))return true;d=GetNativePlantData(p);
        const int limit=ProducerI32(uint32_t(damage)*4u);
        if(d->sourceAttributeCount41>limit)
        {d->sourceAttributeCount41=limit;p->mBoard->AddSunMoney(1);}
        return true;
    }
    return false;
}
bool ApplyNativeSourceProducerCallback41(Plant* p)
{
    auto*d=GetNativePlantData(p);auto*s=EditNativeSourceProducer41(p);
    if(!d||!s||!s->ready||p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!NativeSourceProducer41WorldSupported(p->mBoard))return false;
    const ProducerPlant41 key(p);const auto kind=d->kind;
    if(kind==230||kind==231||kind==232||kind==210||kind==1245||kind==1246||kind==1248||kind==1304||kind==1325||kind==1326||kind==974)
        LawnNet::NetPlaySourceSound284(p->mApp,static_cast<uint16_t>(RandRangeInt(3,4)),.3f,1.f);
    else if(kind==1446||kind==1447)LawnNet::NetPlaySourceSound284(p->mApp,97,.5f,1.f);
    if(kind==950){
        // Actual SetCoin(col,row,35), SetCoin(...0), SetCoin(...0), in that order.
        if(!EmitNativeMoneyItem(p->mBoard,float(p->mX+20),float(p->mY+20),35))return false;
        if(!(p=key.Resolve()))return true;if(!SourceProducerSun41(p,0))return false;
        if(!(p=key.Resolve()))return true;return SourceProducerSun41(p,0);
    }
    if(kind==1324){
        LawnNet::NetPlaySourceSound284(p->mApp,static_cast<uint16_t>(RandRangeInt(3,4)),.3f,1.f);
        if(!SourceProducerSun41(p,0))return false;if(!(p=key.Resolve()))return true;
        const int col=p->mPlantCol,row=p->mRow;std::vector<SourceProducerRepairTarget41> refs;Plant*q=nullptr;
        while(key.world.board->IteratePlants(q))if(!q->mDead&&q->mPlantCol==col&&q->mRow==row){const auto*data=GetNativePlantData(q);if(data)refs.push_back({q->mNetId,data->instanceToken});}
        for(auto ref:refs){if(!key.world.Same())return true;q=nullptr;while(key.world.board->IteratePlants(q))if(!q->mDead&&q->mNetId==ref.id){const auto*data=GetNativePlantData(q);if(data&&data->instanceToken==ref.token)(void)AddNativeSourcePlantShield41(q,150.f);break;}}
        return true;
    }
    if(kind==230||kind==231||kind==232)return SourceProducerSun41(p,s->stage?54:53);
    if(kind==210)return SourceProducerSun41(p,0,2);
    if(kind==1304)
    {
        if(!SourceProducerSun41(p,0))return false;if(!(p=key.Resolve()))return true;
        LawnNet::NetPlaySourceSound284(p->mApp,61,.5f,1.f);int count=0;return SourceConsumeProducerBullets41(p,true,false,count);
    }
    if(kind==304)return SourceSolarCannon41(p,false);
    if(kind==954)
    {
        if(!SourceProducerSun41(p,1))return false;if(!(p=key.Resolve()))return true;
        int consumed=0;return SourceConsumeProducerBullets41(p,true,true,consumed);
    }


    if(kind==1246||kind==1326||kind==974)return SourceProducerSun41(p,0);
    if(kind==1248){if(!SourceProducerSun41(p,0))return false;if((p=key.Resolve()))return SourceDoomSeed41(p);return true;}
    if(kind==1325)return SourceIceSun41(p);
    if(kind==1446)return EmitNativeMoneyItem(p->mBoard,float(p->mX+20),float(p->mY+20),s->stage?35:34);
    if(kind==1245)
    {
        if(!SourceProducerSun41(p,0,1,true)||!(p=key.Resolve()))return false;
        p=key.Resolve();if(!p)return true;d=GetNativePlantData(p);
        if(d->sourceAttributeCount41>25)do
        {
            if(!SourceProducerSun41(p,0,1,true))return false;p=key.Resolve();if(!p)return true;d=GetNativePlantData(p);
            d->sourceAttributeCount41=ProducerI32(uint32_t(d->sourceAttributeCount41)-25u);
        }while(d->sourceAttributeCount41>=25);
        return true;
    }
    if(kind==1447)
    {
        for(int i=0;i<3;++i){if(!(p=key.Resolve()))return true;if(!EmitNativeMoneyItem(p->mBoard,float(p->mX+20),float(p->mY+20),35))return false;}
        if(!(p=key.Resolve()))return true;d=GetNativePlantData(p);int i=0;
        if(d->sourceAttributeCount41/1000>=0)do
        {
            if(!EmitNativeMoneyItem(p->mBoard,float(p->mX+20),float(p->mY+20),36))return false;
            if(!(p=key.Resolve()))return true;d=GetNativePlantData(p);d->sourceAttributeCount41=ProducerI32(uint32_t(d->sourceAttributeCount41)-1000u);++i;
        }while(i<=d->sourceAttributeCount41/1000);
        return true;
    }
    // No unknown producer callback is replaced by an ordinary Sun output.
    return false;
}
namespace
{
Plant* SourceRepairRecipient41(const ProducerWorld41& world,const SourceProducerRepairTarget41& ref)
{
    if(!world.Same())return nullptr;
    Plant* p=nullptr;while(world.board->IteratePlants(p))if(!p->mDead&&p->mNetId==ref.id)
    {const auto*d=GetNativePlantData(p);return d&&d->instanceToken==ref.token?p:nullptr;}return nullptr;
}
void StepSourceRepairJob41(const ProducerPlant41& ownerKey,size_t index,bool immediate)
{
    auto* owner=ownerKey.Resolve();auto*s=EditNativeSourceProducer41(owner);
    if(!s||index>=s->repairJobs.size())return;
    auto job=s->repairJobs[index];const uint32_t tick=uint32_t(owner->mBoard->mMainCounter);
    if(!immediate)
    {
        if(job.initialNativeTick==tick)return;
        if(job.remaining>0){job.remaining-=.01f;if(job.remaining>0){s->repairJobs[index]=std::move(job);return;}job.remaining=0;}
    }
    Plant* target=nullptr;
    // Destroyed Unity references are skipped without yielding or redirecting.
    while(job.cursor<job.recipients.size()&&!(target=SourceRepairRecipient41(ownerKey.world,job.recipients[job.cursor])))++job.cursor;
    if(!target){s->repairJobs.erase(s->repairJobs.begin()+index);return;}
    const ProducerPlant41 targetKey(target);++job.cursor;
    bool item=false;
    if(target->mPlantHealth>=target->mPlantMaxHealth&&target!=owner)
    {const int old=job.remainingItems;job.remainingItems=ProducerI32(uint32_t(old)-1u);item=old>0;}
    job.remaining=.1f;job.initialNativeTick=tick;
    // Commit the cursor before arbitrary native factory/Recover callbacks.
    s->repairJobs[index]=job;
    if(item)
    {
        // Actual742C90 list order differs from the base SunMagnet output list.
        constexpr FusionEquipmentType pool[]={FusionEquipmentType::Bucket,FusionEquipmentType::Helmet,
            FusionEquipmentType::Pickaxe,FusionEquipmentType::Jackbox,FusionEquipmentType::PortalHeart,FusionEquipmentType::Machine};
        const auto type=pool[RandRangeInt(0,5)];float x=0,y=0;
        if(GetNativeSourcePlantNodePoint(target,"",x,y))
            (void)CreateNativeEquipment(ownerKey.world.board,type,x,y-.5f*float(GetNativeFusionPixelsY(ownerKey.world.board)));
    }
    else if(target->mPlantHealth<target->mPlantMaxHealth||target==owner)
    {
        if(NativeSourcePlantRecoveryAllowed41(target))
        {target->mPlantHealth=int((std::min)(int64_t(target->mPlantMaxHealth),int64_t(target->mPlantHealth)+500));NativePlantHealthChanged(target,500,true,false);}
    }
    if(!ownerKey.world.Same())return;
    if((target=targetKey.Resolve()))
        if(!AddNativeSourceSunRepairLease31_41(target))
            LawnNet::NetTrace("Fusion Source974 repair modifier unavailable recipient=%u token=%u",target->mNetId,targetKey.token);
}
}
bool StartNativeSourceSunRepair41(Plant* p)
{
    const auto*d=GetNativePlantData(p);auto*s=EditNativeSourceProducer41(p);
    if(!d||d->kind!=974||!s||!s->ready||p->mDead||p->mNetGhost||p->mApp->NetIsClient()||
       !NativeSourceProducer41WorldSupported(p->mBoard)||p->mBoard->mPaused||s->repairJobs.size()==65535)return false;
    std::vector<Plant*> members;if(!QueryNativeSourceMagnetRecipients41(p,members)||members.size()>1024)return false;
    const ProducerPlant41 key(p);SourceProducerRepair41 job;int sameKind=0;
    for(auto* q:members)
    {
        const auto* md=GetNativePlantData(q);if(!md||!q->mNetId||!md->instanceToken)return false;
        if(md->kind==974)++sameKind;
        job.recipients.push_back({q->mNetId,md->instanceToken});
    }
    // Actual b__3_0 compares Plant.kind, not health or damaged-recipient count.
    job.remainingItems=(GetNativeEquipmentGraphCount(p)/4)/(std::max)(1,sameKind)+3;
    job.initialNativeTick=uint32_t(p->mBoard->mMainCounter);
    s->repairJobs.push_back(std::move(job));
    StepSourceRepairJob41(key,s->repairJobs.size()-1,true);return true;
}
#include "FusionSourceSolarPad950_41.inc"
bool UpdateNativeSourceProducer41(Plant* p)
{
    auto*s=EditNativeSourceProducer41(p);if(!s)return false;
    if(p->mNetGhost||p->mApp->NetIsClient())return true;
    if(!s->ready||p->mApp->mGameScene!=SCENE_PLAYING||!NativeSourceProducer41WorldSupported(p->mBoard)||p->mBoard->mPaused||p->mBoard->mTimeStopCounter||
       !CanApplyNativeFusionGameplay(p->mBoard)||p->mDead||p->mSquished||!p->mIsOnBoard)return true;
    const ProducerPlant41 key(p);const uint16_t kind=key.kind;
    if(kind==950)return SolarPad950Update41(p);
    if(kind==210){if(!UpdateNativeSourcePainting210_41(p))return false;if(!(p=key.Resolve()))return true;s=EditNativeSourceProducer41(p);}
    if(kind==974)
    {
        const size_t jobs=s->repairJobs.size();
        for(size_t i=jobs;i>0;--i)
        {StepSourceRepairJob41(key,i-1,false);if(!(p=key.Resolve()))return true;s=EditNativeSourceProducer41(p);}
    }
    if(kind==1246)
    {
        if(!(p->mBoard->mMainCounter&1)){bool hasNearbyZombie=false;if(SourceScaredyNear41(p,hasNearbyZombie)&&hasNearbyZombie)s->interval=25.f;}
        if(s->interval>10.f)s->interval-=.01f*.5f;
    }
    if(kind==230||kind==231||kind==232||kind==1446||kind==210)
    {
        (void)AdvanceNativeAttributeClock41(p,.01f,SourceProducerClockEvent41);
        if(!(p=key.Resolve()))return true;s=EditNativeSourceProducer41(p);
    }
    if((kind==230||kind==231||kind==232)&&!NativePlantDisabled363(p)&&s->changeRemaining>0)
    {
        // PlantUpdate reads actual BoardGrid.lightLevel+18 (constructor0),
        // plus the existing admitted light contributors. No day=1 invention.
        s->changeRemaining-=.01f*float(GetNativeFireLightLevel(p));
        if(s->changeRemaining<0)
        {
            s->changeRemaining=0;
            if(kind!=232)
            {
                const auto oldAttribute=GetNativePlantData(p)->sourceAttribute41;
                const int col=p->mPlantCol,row=p->mRow;
                p->Die(0);if(!key.world.Same())return true;
                NativePlantData incoming;incoming.kind=uint16_t(kind+1);incoming.owner=LawnNet::NET_SHARED_OWNER;
                auto* child=TrySpawnNativeFusionPlant(key.world.board,col,row,incoming);
                if(!key.world.Same()||!child)return true;
                auto* cd=GetNativePlantData(child);SourceAttributeClock41 next;
                if(cd&&TryAssignSourceAttributeCountdown41(cd->sourceAttribute41,oldAttribute.remaining,next))cd->sourceAttribute41=next;
                return true;
            }
        }
    }
    bool callback=false,schedule=false;
    if(!TryStepSourceProducer41(*s,.01f,kind==210?NativeSourcePlantActiveOrdinary41(p):!NativePlantDisabled363(p),callback,schedule))return true;
    if(schedule){s->remaining=s->interval*RandRangeFloat(.95f,1.05f);s->pending=.5f;p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,50);}
    if(callback){if(!ApplyNativeSourceProducerCallback41(p))LawnNet::NetTrace("Fusion SourceProducer41 callbackRefused kind=%u uid=%u",kind,key.uid);}
    return true;
}
bool TryActivateNativeSourceProducer41(Plant* p)
{
    auto*d=GetNativePlantData(p);auto*s=EditNativeSourceProducer41(p);
    if(!d||!s||d->kind==950||!s->ready||!NativeSourceProducer41WorldSupported(p->mBoard)||p->mDead||p->mNetGhost||p->mApp->NetIsClient()||p->mBoard->mPaused||!NativeSourcePlantFlashSkillReady41(p))return false;
    if(d->kind==304)
    {
        const ProducerPlant41 key(p);float x=0,y=0;
        if(GetNativeSourcePlantNodePoint(p,"",x,y))(void)SpawnNativeSourceEffect269(key.world.board,69,x,y-.75f*float(GetNativeFusionPixelsY(key.world.board)),p->mRenderOrder,true);
        if(!(p=key.Resolve()))return true;
        (void)RecoverNativeSourcePlantTyped41(p,p->mPlantMaxHealth,0);
        if((p=key.Resolve()))return SourceSolarCannon41(p,true);return true;
    }
    if(d->kind==954)
    {
        const ProducerPlant41 key(p);float x=0,y=0;
        if(GetNativeSourcePlantNodePoint(p,"",x,y))(void)SpawnNativeSourceEffect269(key.world.board,69,x,y-.75f*float(GetNativeFusionPixelsY(key.world.board)),p->mRenderOrder,true);
        if(!(p=key.Resolve()))return true;
        (void)RecoverNativeSourcePlantTyped41(p,p->mPlantMaxHealth,0);
        if(!(p=key.Resolve()))return true;
        LawnNet::NetPlaySourceSound284(p->mApp,66,.5f,1.f);
        s=EditNativeSourceProducer41(p);d=GetNativePlantData(p);
        s->stage=s->stage?0:1;
        if(!s->stage){int damage=0;if(GetNativeSourceAttackDamage41(p,damage)&&d->sourceAttributeCount41>=damage)
            {const int bank=d->sourceAttributeCount41;d->sourceAttributeCount41=0;(void)SpawnNativeSourceUltimateSun41(p,bank);}}
        return true;
    }
    if(d->kind!=1447)return false;
    const ProducerPlant41 key(p);d->sourceAttributeCount41=ProducerI32(uint32_t(d->sourceAttributeCount41)+1250u);
    std::vector<uint32_t> peers;Plant*q=nullptr;while(p->mBoard->IteratePlants(q))if(!q->mDead)if(const auto* t=GetNativePlantData(q);t&&t->kind==1447)peers.push_back(p->mBoard->mPlants.DataArrayGetID(q));
    for(uint32_t uid:peers){if(!key.world.Same())return true;q=key.world.board->mPlants.DataArrayTryToGet(uid);if(q&&!q->mDead)if(auto*t=EditNativeSourceProducer41(q))t->remaining=s->interval;}
    return true;
}

namespace
{
bool ProducerSunShot41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==165&&d->sourceMovingWay41==0;}
struct ProducerSunShotKey41
{
    ProducerWorld41 world;uint32_t uid;uint16_t netId;
    explicit ProducerSunShotKey41(Projectile*p):world(p->mBoard),uid(p->mBoard->mProjectiles.DataArrayGetID(p)),netId(p->mNetId){}
    Projectile* Resolve()const
    {if(!world.Same())return nullptr;auto*p=world.board->mProjectiles.DataArrayTryToGet(uid);return p&&!p->mDead&&p->mNetId==netId&&ProducerSunShot41(p)?p:nullptr;}
};
bool ProducerSunVictim41(Zombie*z)
{
    const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&!z->mMindControlled&&d&&
        d->collisionLayer41==MiasmaSourceLayer41::Zombie&&SourceBamboo41LandStatus(GetNativeFusionZombieStatus(z));
}
bool ProducerSunCircle41(Board*b,Zombie*z,float x,float y,double radius)
{
    std::array<MiasmaPoint41,8> polygon{};uint8_t n=0;bool active=false;
    if(!QueryNativeMiasmaRootCollider41(z,polygon,n,active)||!active)return false;
    const double py=GetNativeFusionPixelsY(b);
    for(unsigned i=0;i<n;++i){polygon[i].x=float((polygon[i].x-x)/kFusionBasePixelsX);polygon[i].y=float((y-polygon[i].y)/py);}
    bool hit=false;return TryMiasmaCirclePolygon41(0,0,radius,{polygon.data(),n},hit)&&hit;
}
}
Projectile* SpawnNativeSourceUltimateSun41(Plant*p,int damage)
{
    const auto*d=GetNativePlantData(p);float x=0,y=0;
    if(!d||d->kind!=954||!FusionUsesSource41Plant(954)||p->mDead||p->mNetGhost||p->mApp->NetIsClient()||
       damage<0||!NativeSourceProducer41WorldSupported(p->mBoard)||!GetNativeSourcePlantNodePoint(p,"face",x,y))return nullptr;
    // Source6589F0 makes both float RNG draws before its fresh SetBullet.
    x+=RandRangeFloat(-.5f,.5f)*float(kFusionBasePixelsX);y-=RandRangeFloat(-.5f,.5f)*float(GetNativeFusionPixelsY(p->mBoard));
    NativeProjectileData born;born.kind=165;born.damage=damage;
    if(!PrepareNativeProjectileSource41(born,-1,0))return nullptr;
    auto*q=p->mBoard->AddProjectile(x-20,y-20,p->mRenderOrder,p->mRow,PROJECTILE_PEA);
    if(!q)return nullptr;q->mMotionType=MOTION_STRAIGHT;q->mVelX=float(6.f*.01f*kFusionBasePixelsX);q->mVelY=q->mVelZ=q->mAccZ=0;
    q->mPosZ=0;q->mNumPierced=0;
    if(!AttachNativeProjectile(p->mBoard,q,born)){q->Die();return nullptr;}return q;
}
bool ApplyNativeSourceProducerProjectile41(Projectile*p,Zombie*)
{
    if(!ProducerSunShot41(p))return false;
    if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!NativeSourceProducer41WorldSupported(p->mBoard))return true;
    auto*d=GetNativeProjectileData(p);if(d->hitLatched)return true;
    const ProducerSunShotKey41 key(p);const int raw=d->damage;const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;
    struct Victim{uint32_t uid;uint16_t id;};std::vector<Victim> victims;Zombie*z=nullptr;
    while(p->mBoard->IterateZombies(z))if(ProducerSunVictim41(z)&&ProducerSunCircle41(p->mBoard,z,x,y,1.5))
    {
        if(!CanApplyNativeSourceProjectileDamage41(p,z,10,raw,-1,false))return true;
        victims.push_back({p->mBoard->mZombies.DataArrayGetID(z),z->mNetId});
    }
    d->hitLatched=true;
    (void)SpawnNativeSourceEffect269(key.world.board,117,x,y,p->mRenderOrder,true);
    for(auto ref:victims)
    {
        p=key.Resolve();if(!p)return true;z=key.world.board->mZombies.DataArrayTryToGet(ref.uid);
        if(z&&!z->mDead&&z->mNetId==ref.id)(void)ApplyNativeSourceProjectileDamage41(p,z,10,raw,-1,false);
    }
    if(!key.world.Same())return true;
    auto*c=key.world.board->AddCoin(x-20,y-20,COIN_SMALLSUN,COIN_MOTION_FROM_PLANT,SEED_NONE,15);
    if(!key.world.Same())return true;if(c&&AttachNativeCoinValue(key.world.board,c,15))SourceCoin41(c)->sourceSunItem41=2;
    LawnNet::NetPlaySourceSound284(key.world.app,40,.2f,1.f);
    if((p=key.Resolve()))p->Die();return true;
}
bool UpdateNativeSourceProducerProjectile41(Projectile*p)
{
    if(!ProducerSunShot41(p))return false;
    if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||p->mBoard->mPaused||p->mBoard->mTimeStopCounter||
       p->mApp->mGameScene!=SCENE_PLAYING||!NativeSourceProducer41WorldSupported(p->mBoard))return true;
    ++p->mProjectileAge;
    // Same real native Projectile body, source ordinary MoveWay0 velocity6.
    // No private actor/map/age. Other movement ways/status9 are not admitted.
    p->mPosX+=p->mVelX;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
    const double right=p->mBoard->GetCellCenterX(0,0)+(10.+1.35*(p->mBoard->GetColumnCount()-9)+4.8)*kFusionBasePixelsX;
    if(p->mProjectileAge>2000||p->mPosX+20>right){p->Die();return true;}
    const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;Zombie*z=nullptr;
    // Actual165 static root BoxCollider61709867586078768: prefabSHAf0d9752d,
    // scale.2,size3.5,offset0,identity rotation -> half-size.35 source units.
    const double px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(p->mBoard);
    while(p->mBoard->IterateZombies(z))if(ProducerSunVictim41(z)&&z->mRow==p->mRow)
    {
        std::array<MiasmaPoint41,8> polygon{};uint8_t n=0;bool active=false;
        if(!QueryNativeMiasmaRootCollider41(z,polygon,n,active)||!active)continue;
        for(unsigned i=0;i<n;++i){polygon[i].x=float((polygon[i].x-x)/px);polygon[i].y=float((y-polygon[i].y)/py);}
        bool hit=false;if(FusionShulkBoxPolygon41(-.35,-.35,.35,.35,{polygon.data(),n},hit)&&hit)
            return ApplyNativeSourceProducerProjectile41(p,z);
    }
    return true;
}
namespace {
bool SourceFireFlyCurrent41(Zombie*z)
{return z&&z->mBoard&&z->mApp&&z->mApp->mBoard==z->mBoard&&!z->mDead&&!z->mNetGhost&&!z->mApp->NetIsClient()&&NativeSourceProducer41WorldSupported(z->mBoard)&&GetNativeSourceZombieData(z);}
void EmitSourceFireFlySun41(Zombie*z,int count)
{
    if(!SourceFireFlyCurrent41(z)||count<=0)return;
    float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return;
    const ProducerWorld41 world(z->mBoard);y-=.5f*float(GetNativeFusionPixelsY(world.board));
    for(int i=0;i<count&&world.Same();++i)
    {
        // CoinType.SmallBlueSun54 has actual sourceStart price20.
        auto*c=world.board->AddCoin(x-20,y-20,COIN_SMALLSUN,COIN_MOTION_FROM_PLANT,SEED_NONE,20);
        if(!world.Same())return;if(c&&AttachNativeCoinValue(world.board,c,20))SourceCoin41(c)->sourceSunItem41=54;
    }
}
}
bool AddNativeSourceFireFly41(Zombie*z,int count)
{
    if(!SourceFireFlyCurrent41(z)||count<0)return false;
    auto*d=GetNativeSourceZombieData(z);const int64_t sum=int64_t(d->sourceFireFlyCount41)+count;
    // The real source writers supply positive counts; no status/damage alias.
    if(sum>(std::numeric_limits<int32_t>::max)())return false;
    d->sourceFireFlyCount41=uint8_t((std::min)(int64_t(20),sum));return true;
}
void NativeSourceFireFly41TakingDamage(Zombie*z)
{
    if(!SourceFireFlyCurrent41(z))return;auto*d=GetNativeSourceZombieData(z);
    if(d->sourceFireFlyCount41){--d->sourceFireFlyCount41;EmitSourceFireFlySun41(z,1);}
}
void NativeSourceFireFly41Dying(Zombie*z)
{
    if(!SourceFireFlyCurrent41(z))return;auto*d=GetNativeSourceZombieData(z);
    const int count=d->sourceFireFlyCount41;d->sourceFireFlyCount41=0;EmitSourceFireFlySun41(z,count);
}
void NativeSourceProducer41PlantRemoving(Plant*p,int reason)
{
    const auto*d=GetNativePlantData(p);
    if(p&&d&&d->kind==950&&FusionUsesSource41Plant(950)&&reason==7&&!p->mDead&&!p->mNetGhost&&!p->mApp->NetIsClient()&&NativeSourceProducer41WorldSupported(p->mBoard)){
        float x=0,y=0;if(GetNativeSourcePlantNodePoint(p,"",x,y)&&CanCreateNativeDroppedCard269(p->mBoard,936,0))
            (void)CreateNativeDroppedCard269(p->mBoard,936,0,x,y,true);
        return;
    }
    if(p&&d&&d->kind==1326&&FusionUsesSource41Plant(1326)&&reason!=255&&!p->mDead&&!p->mNetGhost&&!p->mApp->NetIsClient()&&NativeSourceProducer41WorldSupported(p->mBoard))
    {
        int raw=0;float x=0,y=0;
        if(GetNativeSourceAttackDamage41(p,raw)&&GetNativeSourcePlantNodePoint(p,"",x,y))
            (void)CreateNativeSourceJumpSun41(p->mBoard,x,y,p->mRow,raw);
        return;
    }
    if(!p||!d||d->kind!=232||!FusionUsesSource41Plant(232)||reason==255||p->mDead||p->mNetGhost||p->mApp->NetIsClient()||
       !NativeSourceProducer41WorldSupported(p->mBoard)||d->sourceAttributeCount41<1)return;
    const ProducerWorld41 world(p->mBoard);const int count=d->sourceAttributeCount41,order=p->mRenderOrder;
    const auto*s=GetNativeSourceProducer41(p);if(!s)return;
    float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return;
    y-=.3f*float(GetNativeFusionPixelsY(p->mBoard));const double radius=s->stage==0?2.5:1.5;
    struct Ref{uint32_t uid;uint16_t id;};std::vector<Ref> refs;Zombie*z=nullptr;
    while(p->mBoard->IterateZombies(z))if(ProducerSunVictim41(z)&&ProducerSunCircle41(p->mBoard,z,x,y,radius))
        refs.push_back({p->mBoard->mZombies.DataArrayGetID(z),z->mNetId});
    for(auto ref:refs)
    {
        if(!world.Same())return;z=world.board->mZombies.DataArrayTryToGet(ref.uid);
        if(z&&!z->mDead&&z->mNetId==ref.id)(void)AddNativeSourceFireFly41(z,count);
    }
    if(world.Same())(void)SpawnNativeSourceEffect269(world.board,118,x,y,order,true);
}

#include "FusionSourcePotTail41.inc"

}
