#include "FusionNativeEffects269.h"
#include "FusionNativeAdventure273.h"
#include "FusionNativeUltimateCattail958_41.h"
#include "FusionNativeTravelPlantActions369.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeHeavyZombie313BBridge.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeDefender.h"
#include "FusionNativeFrozenPlant41.h"
#include "FusionNativeShooterBatch.h"
#include "FusionAnimation.h"
#include "FusionSourceMine41Geometry.generated.h"
#include "FusionNativeSummonPlants269.h"
#include "FusionNativeProducer.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativeZombiePreflight280.h"
#include "FusionNativeReactive41.h"
#include "FusionNativeZombies.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionMiasmaCollision41.h"
#include "FusionBasePlantRules.h"
#include "FusionFireActionBatchRules.h"
#include "FusionNative.h"
#include "FusionNativeSummon269.h"
#include "FusionNativeEquipment.h"
#include "FusionNativeEquipment268.h"
#include "FusionAction266Rules.h"
#include "FusionNativeMoney.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeVisual.h"
#include "FusionNativeCold.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeChomper268.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativeGoldMagnet1150_41.h"
#include "FusionNativeSourceProjectileMotion41.h"
#include <bit>
#include "FusionNativeStar269.h"
#include "FusionNativeWater268.h"
#include "FusionDefenderRules.h"
#include "FusionFireRules.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../Coin.h"
#include "../Projectile.h"
#include "../Board.h"
#include "../GridItem.h"
#include "../Net/NetCommon.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../Sexy.TodLib/TodFoley.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>
namespace LawnFusion
{
namespace
{
bool Host(const GameObject* o){return o&&o->mApp&&o->mBoard&&o->mApp->mBoard==o->mBoard&&!o->mNetGhost&&!o->mApp->NetIsClient()&&IsNativeFusionBoard(o->mBoard);}
bool Playing(const GameObject* o){return Host(o)&&!o->mBoard->mPaused&&o->mApp->mGameScene==SCENE_PLAYING;}
bool Wet(const Plant* p){return p->mBoard->mPlantRow[p->mRow]==PLANTROW_POOL;}
void Heal(Plant* p,int amount)
{if(amount<=0||!NativeSourcePlantRecoveryAllowed41(p)||RecoverNativeChomper268(p,amount))return;p->mPlantHealth=int((std::min)(int64_t(p->mPlantMaxHealth),int64_t(p->mPlantHealth)+amount));NativePlantHealthChanged(p,amount,true,false);}
bool Summon(Plant* p,FusionSummon269Choice choice,int row=-1,float x=std::numeric_limits<float>::quiet_NaN())
{
    float px=0,py=0;if(!p->GetShadowCenter(px,py))return false;
    auto* z=TrySpawnNativeSummon269(p,choice,row<0?p->mRow:row,std::isfinite(x)?x:px);
    if(!z){LawnNet::NetTrace("Fusion SummonPlants269 BLOCKED parent=%u kind=%u requiredNPC=%u",p->mNetId,GetNativePlantData(p)->kind,choice.kind);return false;}
    ++GetNativePlantData(p)->batchShotCount;return true;
}
Coin* Weapon(const Plant* p)
{
    Coin* c=nullptr;const auto* pd=GetNativePlantData(p);if(!pd)return nullptr;
    while(p->mBoard->IterateCoins(c))if(const auto* d=GetNativeEquipmentData(c))
        if(!c->mDead&&d->weapon&&d->sourcePlantId==p->mNetId&&d->sourcePlantToken==pd->instanceToken)return c;
    return nullptr;
}
Plant* Parent(Coin* c)
{
    const auto* d=GetNativeEquipmentData(c);if(!d)return nullptr;Plant* p=nullptr;
    while(c->mBoard->IteratePlants(p))if(const auto* pd=GetNativePlantData(p))
        if(!p->mDead&&pd->kind==1166&&p->mNetId==d->sourcePlantId&&pd->instanceToken==d->sourcePlantToken)return p;
    return nullptr;
}
void RetargetWeapon(Plant* p,Coin* c)
{
    auto* d=GetNativeEquipmentData(c);Zombie* chosen=nullptr;Zombie* z=nullptr;double best=0;float x=0,y=0;if(!(FusionUsesSource41Plant(1166)?GetNativeSourcePlantNodePoint(p,"",x,y):p->GetShadowCenter(x,y)))return;
    while(p->mBoard->IterateZombies(z))if(!z->mDead&&z->mRow==p->mRow&&(FusionUsesSource41Plant(1166)?SourceGloomStatus41(GetNativeFusionZombieStatus(z),z->mMindControlled):(!z->IsDeadOrDying()&&!z->mMindControlled&&!NativeWater268ZombieCaptured(z))))
    {float zx=0,zy=0;if(!(FusionUsesSource41Plant(1166)?GetNativeSourceZombie269NodePoint(z,"",zx,zy):z->GetShadowCenter(zx,zy)))continue;const double at=std::hypot((zx-x)/kFusionBasePixelsX,(zy-y)/GetNativeFusionPixelsY(p->mBoard));
     if(!chosen||at<best){chosen=z;best=at;}}
    if(chosen){
      if(FusionUsesSource41Plant(1166)){
        std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool active=false;
        if(!QueryNativeMiasmaRootCollider41(chosen,points,count,active)||!active)return;
        float lx=points[0].x,hx=lx,ly=points[0].y,hy=ly;
        for(unsigned i=1;i<count;++i){lx=(std::min)(lx,points[i].x);hx=(std::max)(hx,points[i].x);ly=(std::min)(ly,points[i].y);hy=(std::max)(hy,points[i].y);}
        d->pullEndX=(lx+hx)*.5f;d->pullEndY=(ly+hy)*.5f;
      }else {const auto r=chosen->GetZombieRect();d->pullEndX=float(r.mX+r.mWidth*.5);d->pullEndY=float(r.mY+r.mHeight*.5);}
      GetNativePlantData(p)->batchBagCount=uint16_t(chosen->mRow);
    }
}
void CherryImpact(Plant* p,float x,float y,int row)
{
    if(FusionUsesSource41Plant(GetNativePlantData(p)->kind)){int raw=0;if(GetNativeSourceAttackDamage41(p,raw))ApplyNativeSourceCherry269ExplosionAt(p->mBoard,x,y,row,2,GetNativePlantData(p)->kind,raw);}
    else ApplyNativeSourceCherry269ExplosionAt(p->mBoard,x,y,row,2);
}
void GoldCapture(Plant* p)
{
    auto* pd=GetNativePlantData(p);Projectile* q=nullptr;
    while(p->mBoard->IterateProjectiles(q))
    {
        if(q->mDead)continue;
        auto* d=GetNativeProjectileData(q);
        // The ordinary native Peashooter emits an untyped source0 body.
        // Adopt that same actor before applying the shared Fusion conversion.
        if(!d&&q->mProjectileType==PROJECTILE_PEA&&q->mMotionType==MOTION_STRAIGHT&&
           q->GetProjectileDef().mDamage==20&&
           FusionGoldMagnet269Eligible(q->mProjectileType,q->mMotionType,0,false,q->mRow-p->mRow,q->mVelY))
        {
            if(!EnsureNativeProjectileVisuals(p->mBoard,0)||!AttachNativeProjectile(p->mBoard,q,NativeProjectileData{}))continue;
            // As in Torchwood adoption, preserve the stock pea's effective
            // 3.33px/tick; its untyped body kept mVelX at zero.
            q->mVelX=3.33f;
            d=GetNativeProjectileData(q);
        }
        if(!d)continue;
        if(q->mDead||!FusionGoldMagnet269Eligible(q->mProjectileType,q->mMotionType,d->specialType,d->goldAttracted,q->mRow-p->mRow,q->mVelY))continue;
        d->specialType=q->mRow<p->mRow?5:4;d->goldAttracted=true;q->mRow=p->mRow;q->mProjectileAge=0;q->mMotionType=MOTION_THREEPEATER;
        if(pd->batchShotCount<uint32_t((std::numeric_limits<int>::max)()))++pd->batchShotCount;
    }
}
bool CherryMagnetProtection(Plant* p)
{
    std::vector<Plant*> component{p};Plant* candidate=nullptr;
    for(size_t i=0;i<component.size();++i)
    {
        candidate=nullptr;
        while(p->mBoard->IteratePlants(candidate))if(const auto* d=GetNativePlantData(candidate))
            if(!candidate->mDead&&FusionEquipmentMagnetMember(d->kind)&&
               std::find(component.begin(),component.end(),candidate)==component.end()&&
               FusionEquipmentGraphAdjacent(component[i]->mPlantCol,component[i]->mRow,candidate->mPlantCol,candidate->mRow))component.push_back(candidate);
    }
    for(auto* q:component){const auto* d=GetNativePlantData(q);if(d&&(d->kind==935||d->kind==1097))return true;}return false;
}
}
namespace {
struct HypnoWorld41 {
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch;
 explicit HypnoWorld41(Board*board):b(board),app(board->mApp),serial(GetNativeContextLifetimeSerial41(board)),epoch(GetNativeContext(board)->epoch){}
 bool Same()const{return app->mBoard==b&&serial&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch;}
};
bool HypnoDoomReady41(Zombie*z,void*)
{return z&&GetNativeSourceZombieData(z)&&GetNativeContext(z->mBoard)&&std::isfinite(GetNativeFusionZombieHealth(z));}
void HypnoDoomEffect41(Zombie*z,void*context)
{
 auto&w=*static_cast<HypnoWorld41*>(context);if(!w.Same()||z->mDead)return;
 const auto uid=w.b->mZombies.DataArrayGetID(z);const auto net=z->mNetId;
 const int64_t current=int64_t(GetNativeFusionZombieHealth(z))+z->mHelmHealth+z->mShieldHealth;
 const int64_t total=int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth+z->mShieldMaxHealth;
 const auto*old=GetNativeZombieActionData(z);const bool doomed=old&&old->doomOnDeath;
 if(current<total/2||(doomed&&current<(total*3)/4))z->StartMindControlled();
 if(!w.Same())return;z=w.b->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead||z->mNetId!=net)return;
 if(auto*a=GetOrCreateNativeZombieActionData(z))a->doomOnDeath=true; // Source doomWithPit=false is the existing death-tag contract.
}
bool SourceHypnoDoomExplode41(Plant*p)
{
 if(!FusionUsesSource41Plant(928)||GetNativePlantData(p)->kind!=928)return false;
 auto*b=p->mBoard;if(!GetNativeContext(b))return true;HypnoWorld41 world(b);
 int raw=0;float rootX=0,rootY=0;if(!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,"",rootX,rootY))return true;
 const int row=p->mRow,col=p->mPlantCol;const uint16_t child=43;
 if(!EnsureNativeSourceZombieClosure280(b,{&child,1})||!CanAllocateNativeSourceZombieBatch280(b,{&child,1}))return true;
 const float x=float(b->GetCellCenterX(col,row)-.3*kFusionBasePixelsX);
 const float y=float(b->GetPosYBasedOnRow(x,row)+50-.2*GetNativeFusionPixelsY(b));
 const NativeSourceBlastAfter41 after{HypnoDoomReady41,HypnoDoomEffect41,&world};
 if(!CanApplyNativeSourceDoom41(b,x,y,col,row,true,false,raw,928,&after))return true;
 p->Die(0);if(!world.Same())return true;
 if(!ApplyNativeSourceDoom41(b,x,y,col,row,true,false,raw,928,&after)||!world.Same())return true;
 NativeSourceZombieSpawnRequest request;request.kind=child;request.row=row;request.positioned=true;request.shadowX=rootX;request.friendly=true;request.withEffect=false;
 (void)SpawnNativeSourceZombie(b,request);return true;
}
bool SourceHypnoSummoner41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&(d->kind==900||d->kind==917);}
bool TriggerSourceHypnoSummon41(Plant*p)
{
    if(!SourceHypnoSummoner41(p)||!Playing(p)||p->mDead)return false;
    if(!BeginNativeShooterShot(p,*FindFusionSummonPlants269Timing(GetNativePlantData(p)->kind)))return false;
    LawnNet::NetPlaySourceSound284(p->mApp,83,.5f,1);return true;
}
bool SourceHypnoNutAttribute41(const NativePlant41Key& key)
{
    auto* p=ResolveNativeAttributePlant41(key);if(!p)return true;
    float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
    FusionSummon269Choice choice;choice.kind=Wet(p)?12:105;choice.friendly=choice.withEffect=true;
    (void)Summon(p,choice,p->mRow,x);
    if((p=ResolveNativeAttributePlant41(key)))GetNativePlantData(p)->sourceAttribute41.remaining=45.f;
    return true;
}
bool SourceHypnoAttribute41(const NativePlant41Key&key)
{
    auto*p=ResolveNativeAttributePlant41(key);if(!p)return false;auto*d=GetNativePlantData(p);d->sourceAttribute41.remaining=30;
    return TriggerSourceHypnoSummon41(p);
}
void SourceHypnoSummon41(Plant*p)
{
    NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return;
    const uint16_t kind=GetNativePlantData(p)->kind;const bool water=Wet(p);uint16_t child=14;
    if(!water){constexpr uint16_t ordinary[]={15,118,35,104};child=kind==917?104:ordinary[RandRangeInt(0,3)];}
    FusionSummon269Choice choice;choice.kind=child;choice.friendly=choice.withEffect=true;
    if(child==104)choice.post=FusionSummon269Post::BreakSecondArmor;
    (void)TrySpawnNativeSummon269(p,choice,p->mRow,x); // Real source factory, MC and post-armor callback.
}
}

#include "FusionSourceHypnoMagnet1157_41.inc"
#include "FusionSourceGoldMagnet1150_41.inc"
bool IsNativeSummonPlants269(const Plant* p){const auto* d=GetNativePlantData(p);return d&&IsFusionSummonPlants269Kind(d->kind);}
bool InitializeNativeSummonPlants269(Plant* p)
{
    if(!IsNativeSummonPlants269(p)||!Host(p))return false;auto* d=GetNativePlantData(p);const auto* definition=FusionFindPlant(d->kind);if(!definition)return false;
    if(IsNativeSourceGoldMagnet1150_41(p))return InitializeNativeSourceGoldMagnet1150_41(p);
    if(SourceHypnoMagnet1157_41(p))return HypnoMagnet1157Initialize41(p);
    p->mPlantHealth=p->mPlantMaxHealth=definition->maxHealth;p->SetSleeping(false);p->mWakeUpCounter=0;p->mState=STATE_NOTREADY;
    p->mShootingCounter=p->mLaunchCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;
    d->animationSpeed=RandRangeFloat(.9f,1.1f);d->idleSeconds=0;d->shootSeconds=-1;d->productionTicks=d->pendingProductionTicks=0;
    d->batchMode=0;d->batchRageTicks=d->batchBagCount=0;d->batchShotCount=0;
    if(d->kind==917){d->batchBagCount=5;p->mStateCountdown=3000;}
    if(SourceHypnoSummoner41(p)){d->batchBagCount=5;p->mStateCountdown=0;d->sourceAttribute41={true,30,-1,0,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};}
    if(d->kind==1147){p->mStateCountdown=4500;
        if(FusionUsesSource41Plant(1147)){p->mStateCountdown=0;d->sourceAttribute41={true,45,-1,0,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};}}

    if(d->kind==1150)p->mStateCountdown=250;
    if(d->kind==1166){p->mLaunchCounter=100;p->mTargetX=0;if(FusionUsesSource41Plant(1166)){d->sourceAttribute41={true,0,-1,0,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};}}
    if(d->kind==928){d->batchMode=1;BeginNativeShooterShot(p,*FindFusionSummonPlants269Timing(928));if(FusionUsesSource41Plant(928))LawnNet::NetPlaySourceSound284(p->mApp,39,.5f,1);}
    d->productionTicks=p->mStateCountdown;return true;
}
void UpdateNativeSummonPlants269Phase(Plant* p)
{
    if(!IsNativeSummonPlants269(p)||!Playing(p)||p->mDead)return;auto* d=GetNativePlantData(p);
    if(SourceHypnoMagnet1157_41(p)||IsNativeSourceGoldMagnet1150_41(p))return;
    if(const auto* t=FindFusionSummonPlants269Timing(d->kind))UpdateNativeShooterPhase(p,*t);
    else
    {d->idleSeconds+=.01f;if(d->kind==1166&&d->shootSeconds>=0)
      {const float duration=FusionSummonPlants269MaximumDuration(1166,d->animationSpeed);const int initial=int(std::ceil(duration*100))+1;
       d->shootSeconds=float(initial-p->mShootingCounter)*.01f;if(d->shootSeconds>=duration)d->shootSeconds=-1;}}
    d->productionTicks=d->kind==1166?p->mTargetX:p->mStateCountdown;
}
bool UpdateNativeSummonPlants269(Plant* p)
{
    if(IsNativeSourceGoldMagnet1150_41(p))return UpdateNativeSourceGoldMagnet1150_41(p);
    if(SourceHypnoMagnet1157_41(p)&&Playing(p)&&!p->mDead)return HypnoMagnet1157Update41(p);
    if(!IsNativeSummonPlants269(p))return false;if(!Playing(p)||p->mDead)return true;auto* d=GetNativePlantData(p);
    if(SourceHypnoSummoner41(p)){
        if(!d->batchBagCount){p->Die(0);return true;}
        (void)AdvanceNativeAttributeClock41(p,.01f,SourceHypnoAttribute41);return true;
    }
    if(d->kind==1147&&FusionUsesSource41Plant(1147)){
        AdvanceNativeAttributeClock41(p,.01f,SourceHypnoNutAttribute41);return true;
    }
    if(d->kind==917&&d->batchBagCount==0){p->Die();return true;}
    if((d->kind==917||d->kind==1150||d->kind==1147)&&p->mStateCountdown==0)
    {
        p->mStateCountdown=d->kind==917?3000:d->kind==1150?500:4500;d->productionTicks=p->mStateCountdown;
        if(d->kind==1147){FusionSummon269Choice c;TryChooseFusionNut269(false,Wet(p),c);Summon(p,c);}
        else BeginNativeShooterShot(p,*FindFusionSummonPlants269Timing(d->kind));
    }
    if(d->kind==1150&&d->batchMode==1)GoldCapture(p);
    if(d->kind==1166)
    {
        const bool source=FusionUsesSource41Plant(1166);
        NativePlant41Key sourceKey;if(source){if(!TryBindNativePlant41(p,sourceKey))return true;UpdateNativeEquipmentPlant(p);if(!(p=ResolveNativeAttributePlant41(sourceKey)))return true;d=GetNativePlantData(p);}
        auto* weapon=Weapon(p);
        if(!weapon)
        {
            // Root registers1166 as the same proven Magnet capture profile.
            // Its existing TargetX is the sole inherited cooldown clock.
            if(!source&&!UpdateNativeEquipmentPlant(p)&&p->mTargetX>0)--p->mTargetX;
            if(d->shootSeconds==0&&p->mShootingCounter==0)p->mShootingCounter=int(std::ceil(FusionSummonPlants269MaximumDuration(1166,d->animationSpeed)*100))+1;
            if(auto* item=GetNativeEquipmentHeldBy(p))if(const auto* e=GetNativeEquipmentData(item))
                if(!e->weapon&&e->phase==NativeEquipmentPhase::Attached)CommitNativeCherryMagnet269Capture(p,item);
            weapon=Weapon(p);
        }
        else if(!source&&p->mTargetX>0)--p->mTargetX;
        if(weapon){if(--p->mLaunchCounter<0){p->mLaunchCounter=300;RetargetWeapon(p,weapon);}}
        else p->mLaunchCounter=100;
        d->productionTicks=p->mTargetX;
    }
    return true;
}
bool DispatchNativeSummonPlants269Events(Plant* p)
{
    if(!IsNativeSummonPlants269(p))return false;if(!Playing(p)||p->mDead)return true;auto* d=GetNativePlantData(p);
    if(SourceHypnoMagnet1157_41(p)||IsNativeSourceGoldMagnet1150_41(p))return true;
    const auto* timing=FindFusionSummonPlants269Timing(d->kind);if(!timing||d->shootSeconds<0)return true;
    for(size_t i=0;i<timing->eventClipSeconds.size();++i)
    {
        bool due=false;if(!TryGetFusionShooterEventAtCounter(*timing,d->animationSpeed,p->mShootingCounter,i,due)||!due)continue;
        if(d->kind==928)
        {if(SourceHypnoDoomExplode41(p))return true;std::vector<NativeSourceZombieSpawnRequest> children;
         if(!PrepareNativeHypnoDoom369(p,children))return true;
         float x=0,y=0;p->GetShadowCenter(x,y);auto* b=p->mBoard;const int col=p->mPlantCol,row=p->mRow;
         p->Die();ApplyNativeBatchDoomAt(b,x,y,col,row,1800,true,false);CommitNativeHypnoDoom369(b,children);return true;}
        if(SourceHypnoSummoner41(p)){SourceHypnoSummon41(p);continue;}
        if(d->kind==917){FusionSummon269Choice c;TryChooseFusionHypno269(917,Wet(p),false,false,false,0,c);Summon(p,c);}
        if(d->kind==1157){FusionSummon269Choice c;if(TryChooseFusionMagnet269(uint8_t(d->batchBagCount),RandRangeInt(0,2),Wet(p),c))Summon(p,c);d->batchMode=0;}
        if(d->kind==1150)
        {if(i==0){d->batchMode=1;d->batchShotCount=0;}else{d->batchMode=0;for(uint32_t n=0;n<(std::min)(20U,d->batchShotCount);++n)EmitNativeMoneyItem(p->mBoard,float(p->mX+20),float(p->mY+20),38);}}
    }
    return true;
}
bool GetNativeSummonPlants269VisualPose(const Plant* p,const char*& state,float& seconds)
{if(!IsNativeSummonPlants269(p))return false;const auto* d=GetNativePlantData(p);const auto* t=FindFusionSummonPlants269Timing(d->kind);
 state=d->shootSeconds>=0?(t?t->visualState:d->kind==1166?"attrack":"idle"):d->kind==1166&&Weapon(p)?"idle2":"idle";seconds=d->shootSeconds>=0?d->shootSeconds:d->idleSeconds;return std::isfinite(seconds)&&seconds>=0;}
int NativeSummonPlants269VisualLayer(const Plant* p)
{const auto* d=GetNativePlantData(p);return d&&(d->kind==917||SourceHypnoSummoner41(p))&&d->shootSeconds>=0?1:0;}
bool CanUseNativeSummonPlants269Item(const Plant* p,FusionEquipmentType type,const Coin* item)
{
    const auto* d=GetNativePlantData(p);if(!d||!Playing(p)||p->mDead||!p->mIsOnBoard||p->mPlantHealth<=0||!FusionEquipmentTypeValid(int(type)))return false;
    if(d->kind==1166)
    {const auto* coin=GetNativeEquipmentData(item);return !Weapon(p)&&(FusionUsesSource41Plant(d->kind)?d->sourceAttribute41.ready&&d->sourceAttribute41.remaining==0:d->productionTicks==0)&&
        (!item||(!item->mDead&&item->mBoard==p->mBoard&&coin&&!coin->weapon));}
    if(d->kind!=1157)return false;
    if(SourceHypnoMagnet1157_41(p)){for(unsigned draw=0;draw<3;++draw){const auto kind=HypnoMagnet1157Choice41(unsigned(type),draw,p->mBoard->GetGridSquareTypeAt(p->mPlantCol,p->mRow)==GRIDSQUARE_POOL);if(!FindFusionZombieProfile(kind)||!EnsureNativeSourceZombieVisuals(p->mBoard,kind))return false;}return true;}
    for(int draw=0;draw<3;++draw){FusionSummon269Choice c;if(!TryChooseFusionMagnet269(uint8_t(type),draw,Wet(p),c)||!FindFusionZombieProfile(c.kind)||!EnsureNativeSourceZombieVisuals(p->mBoard,c.kind))return false;}
    return true;
}
bool TryUseNativeSummonPlants269Item(Plant* p,FusionEquipmentType type,Coin* item)
{
    if(!CanUseNativeSummonPlants269Item(p,type,item))return false;auto* d=GetNativePlantData(p);
    if(SourceHypnoMagnet1157_41(p)){if(item&&(item->mBoard!=p->mBoard||!ConsumeNativeEquipment(item)))return false;d->batchBagCount=uint16_t(type);d->batchMode=2;d->sourceAttack41.timeline.shootQueued=true;return true;}
    if(d->kind==1157)
    {if(item&&(item->mBoard!=p->mBoard||!ConsumeNativeEquipment(item)))return false;d->batchBagCount=uint16_t(type);d->batchMode=2;return BeginNativeShooterShot(p,*FindFusionSummonPlants269Timing(1157));}
    if(!item)return true; // Source null Bucket succeeds without creating a weapon.
    if(!CommitNativeCherryMagnet269Capture(p,item))return false;p->mTargetX=1500;
    if(FusionUsesSource41Plant(d->kind)){auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;if(c&&TryAssignSourceAttributeCountdown41(*c,15,next))*c=next;p->mTargetX=0;}
    item->mVelX=float(RandRangeFloat(-4,-2)*kFusionBasePixelsX*.01);item->mVelY=float(-RandRangeFloat(-1,1)*GetNativeFusionPixelsY(p->mBoard)*.01);
    d->productionTicks=p->mTargetX;return true;
}
bool CommitNativeCherryMagnet269Capture(Plant* p,Coin* item)
{
    auto* pd=GetNativePlantData(p);auto* d=GetNativeEquipmentData(item);
    if(!pd||pd->kind!=1166||!Playing(p)||p->mDead||!item||item->mBoard!=p->mBoard||!d||d->weapon||Weapon(p))return false;
    float cx=0,cy=0;if(!GetNativeSourcePlantNodePoint(p,"Pos",cx,cy))return false;
    float dx=float((cx-item->mPosX-20)/kFusionBasePixelsX),dy=float(-(cy-item->mPosY-20)/GetNativeFusionPixelsY(p->mBoard));
    const float length=std::sqrt(dx*dx+dy*dy);if(length>1e-5f){dx/=length;dy/=length;}else dx=dy=0;
    NativeEquipmentCoinRemoving268(item);ClearNativeEquipmentLease(p->mBoard,item->mNetId,d->instanceToken);
    d->weapon=true;d->phase=NativeEquipmentPhase::Attached;d->sourcePlantId=p->mNetId;d->sourcePlantToken=pd->instanceToken;
    d->claimSlot=255;d->disappear=false;d->gravity=0;d->pullEndX=d->pullEndY=0;
    constexpr float a=.2617994f;item->mVelX=float((std::cos(a)*dx-std::sin(a)*dy)*kFusionBasePixelsX*.01);
    item->mVelY=float(-(std::cos(a)*dy+std::sin(a)*dx)*GetNativeFusionPixelsY(p->mBoard)*.01);
    pd->batchMode=1;pd->batchBagCount=uint16_t(p->mRow);pd->batchShotCount=0;
    if(FusionUsesSource41Plant(pd->kind)){auto*state=GetNativeEquipmentPlantState(p);state->targetItemId=item->mNetId;state->targetItemToken=d->instanceToken;}
    if(pd->shootSeconds<0){p->mShootingCounter=int(std::ceil(FusionSummonPlants269MaximumDuration(1166,pd->animationSpeed)*100))+1;pd->shootSeconds=0;}return true;
}
bool NativeGoldMagnet269CanTrigger(const Plant* source)
{
    if(!source||!IsNativeFusionBoard(source->mBoard))return false;Plant* p=nullptr;
    while(source->mBoard->IteratePlants(p))if(const auto* d=GetNativePlantData(p))
        if(!p->mDead&&d->kind==1150&&d->batchMode==1&&std::abs(p->mRow-source->mRow)==1)return true;
    return false;
}
bool HandleNativeSummonPlants269Eaten(Zombie* z,Plant* p)
{
    auto* d=GetNativePlantData(p);if(!d||(d->kind!=917&&d->kind!=1041&&!(d->kind==1333&&FusionUsesSource41Plant(1333))&&!(d->kind==900&&SourceHypnoSummoner41(p))))return false;
    if(SourceHypnoSummoner41(p)){
        if(!Playing(p)||p->mDead||!z||z->mBoard!=p->mBoard||z->mDead)return true;
        NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
        z->StopEating();z->StartMindControlled();if((p=ResolveNativeAttributePlant41(key))){auto*current=GetNativePlantData(p);if(current->batchBagCount)--current->batchBagCount;}return true;
    }
    if(!Playing(p)||p->mDead||!z||z->mBoard!=p->mBoard||z->mDead)return true;
    if(d->kind==917){z->StopEating();z->StartMindControlled();if(d->batchBagCount)--d->batchBagCount;return true;}
    if((d->kind==1041||d->kind==1333)&&FusionUsesSource41Plant(d->kind)){
        const bool ice=d->kind==1041;
        auto*b=p->mBoard;if(!GetNativeContext(b))return true;HypnoWorld41 world(b);NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
        const auto uid=b->mZombies.DataArrayGetID(z);const auto net=z->mNetId;const int row=z->mRow,kind=GetNativeFusionZombieKind(z);
        const bool retire=kind!=218&&kind!=220&&kind!=230;
        float x=0,y=0,zx=0,zy=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y)||!GetNativeSourceZombie269NodePoint(z,"",zx,zy))return true;
        const uint16_t child=b->IsPoolSquare(b->PixelToGridXKeepOnBoard(int(zx),int(zy)),row)?13:(ice?111:102);
        if((ice&&!CanApplyNativeSourceGlobalFreeze41(b,x,y,400))||(retire&&!CanRetireNativeSourceZombie313(z,2))||
           !EnsureNativeSourceZombieClosure280(b,{&child,1})||!CanAllocateNativeSourceZombieBatch280(b,{&child,1}))return true;
        if(ice)ApplyNativeSourceGlobalFreeze41(b,x,y,400);if(!world.Same())return true;
        if((p=ResolveNativeAttributePlant41(key)))p->Die(0);if(!world.Same())return true;
        if(retire){z=b->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead&&z->mNetId==net)RetireNativeSourceZombie313(z,2);if(!world.Same())return true;}
        NativeSourceZombieSpawnRequest request;request.kind=child;request.row=row;request.positioned=true;request.shadowX=zx;request.friendly=true;request.withEffect=true;
        (void)SpawnNativeSourceZombie(b,request);return true;
    }
    float x=0,y=0,zx=0,zy=0;p->GetShadowCenter(x,y);z->GetShadowCenter(zx,zy);const int row=z->mRow;
    ApplyNativeColdBoardFreeze(p->mBoard,x,y);p->Die();const int kind=GetNativeFusionZombieKind(z);if(kind!=218&&kind!=220)z->DieWithLoot();
    FusionSummon269Choice c;TryChooseFusionIceHypno269(p->mBoard->mPlantRow[row]==PLANTROW_POOL,c);Summon(p,c,row,zx);return true;
}
bool ReceiveNativeHypnoNut269Color(Plant* p,Projectile* q)
{
    auto* d=GetNativePlantData(p);const auto* b=GetNativeProjectileData(q);if(!d||d->kind!=1147||!b||b->kind!=16)return false;
    if(!Playing(p)||p->mDead||q->mDead||q->mBoard!=p->mBoard)return true;uint16_t after=0;bool rainbow=false;
    if(!TryReceiveFusionHypnoNut269Color(d->batchRageTicks,b->effectVariant,after,rainbow))return true;
    if(FusionUsesSource41Plant(1147)){
        NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
        q->Die();if(!(p=ResolveNativeAttributePlant41(key)))return true;
        p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,10);Heal(p,100);
        if(!(p=ResolveNativeAttributePlant41(key)))return true;GetNativePlantData(p)->batchRageTicks=after;
        if(rainbow){float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return true;
            FusionSummon269Choice c;c.kind=Wet(p)?13:110;c.friendly=c.withEffect=true;
            (void)Summon(p,c,p->mRow,x);if((p=ResolveNativeAttributePlant41(key)))Heal(p,p->mPlantMaxHealth);
        }return true;
    }
    q->Die();Heal(p,100);d->batchRageTicks=after;if(rainbow){FusionSummon269Choice c;TryChooseFusionNut269(true,Wet(p),c);Summon(p,c);Heal(p,p->mPlantMaxHealth);}return true;
}
Plant* NativeSummonPlants269EatingCover(Zombie* z,Plant* target)
{
    if(!z||!target||!z->mIsEating||z->mRow!=target->mRow)return target;Plant* p=nullptr;
    while(z->mBoard->IteratePlants(p))if(const auto* d=GetNativePlantData(p))
        if(!p->mDead&&d->kind==1164&&p->mPlantCol==target->mPlantCol&&p->mRow==target->mRow)return p;
    return target;
}
bool IsNativeSummonPlants269Weapon(const Coin* c){const auto* d=GetNativeEquipmentData(c);return d&&d->weapon;}
bool UpdateNativeSummonPlants269Coin(Coin* c)
{
    if(!IsNativeSummonPlants269Weapon(c))return false;if(!Playing(c)||c->mDead)return true;auto* p=Parent(c);if(!p){RetireNativeEquipment(c,false);return true;}
    auto* d=GetNativeEquipmentData(c);auto* pd=GetNativePlantData(p);float cx=0,cy=0;
    if(!GetNativeSourcePlantNodePoint(p,"Pos",cx,cy))return true;
    const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(c->mBoard));
    FusionCherryMagnet269Point velocity{c->mVelX/(px*.01f),-c->mVelY/(py*.01f)},after;
    const bool target=d->pullEndX!=0||d->pullEndY!=0;bool impact=false;
    if(!TryStepFusionCherryMagnet269({(c->mPosX+20)/px,-(c->mPosY+20)/py},{cx/px,-cy/py},
        {d->pullEndX/px,-d->pullEndY/py},target,velocity,after,impact))return true;
    c->mVelX=after.x*px*.01f;c->mVelY=-after.y*py*.01f;
    c->mPosX+=c->mVelX;c->mPosY+=c->mVelY;c->mX=c->mY=0;
    if(impact)
    {const float x=d->pullEndX,y=d->pullEndY;const int row=pd->batchBagCount;
     NativePlant41Key key;const bool source=FusionUsesSource41Plant(pd->kind);int raw=0;
     if(source&&(!TryBindNativePlant41(p,key)||!LawnNet::NetSourceSound284Ready(key.app,40)||!GetNativeSourceAttackDamage41(p,raw)||!CanApplyNativeSourceCherry269ExplosionAt(c->mBoard,x,y,row,2,pd->kind,raw)))return true;
     const auto coinId=c->mNetId;const auto token=d->instanceToken;d->pullEndX=d->pullEndY=0;
     CherryImpact(p,x,y,row);
     if(source){if(!(p=ResolveNativeAttributePlant41(key)))return true;c=ResolveNativeEquipment(key.board,coinId,token);if(!c)return true;pd=GetNativePlantData(p);LawnNet::NetPlaySourceSound284(key.app,40,.5f,1);}
     ++pd->batchShotCount;
     if(pd->batchShotCount>=5){pd->batchShotCount=0;pd->batchMode=0;
       if(source){auto*clock=EditNativeAttributeClock41(p);SourceAttributeClock41 next;if(clock&&clock->remaining>.5f&&TryAssignSourceAttributeCountdown41(*clock,.5f,next))*clock=next;}
       else {p->mTargetX=(std::min)(p->mTargetX,50);pd->productionTicks=p->mTargetX;}
       RetireNativeEquipment(c,false);}}
    return true;
}
bool MoveNativeGoldMagnet269Projectile(Projectile* q)
{
    auto* d=GetNativeProjectileData(q);if(!d||!d->goldAttracted)return false;if(!Playing(q)||q->mDead)return true;
    if((d->kind==40||d->kind==48)&&(d->specialType==4||d->specialType==5)&&q->mProjectileAge>30)
    {d->specialType=6;q->mMotionType=MOTION_HOMING;return false;}
    float vy=0;if(!TryStepFusionGoldMagnet269(d->specialType,d->isZombieBullet,q->mProjectileAge,vy))return false;
    q->mVelY=float(-vy*GetNativeFusionPixelsY(q->mBoard)*.01);q->mPosX+=q->mVelX;q->mPosY+=q->mVelY;q->mShadowY+=q->mVelY;
    q->mX=int(q->mPosX);q->mY=int(q->mPosY+q->mPosZ);
    if(const auto* s=GetNativeStar269ProjectileState(q))q->mRotationSpeed=std::fmod(q->mRotationSpeed+float(s->trackSpeed*30*.01*3.14159265358979323846/180),float(2*3.14159265358979323846));
    return true;
}
void NativeSummonPlants269Removing(Plant* p,int reason)
{
    if(!IsNativeSummonPlants269(p)||!Host(p))return;const auto* d=GetNativePlantData(p);
    if(d->kind==1166)if(auto* coin=Weapon(p))RetireNativeEquipment(coin,false);
    if(SourceHypnoSummoner41(p)&&reason>=0&&reason<=7){
        auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const uint16_t wanted=d->kind==900?917:900;
        std::vector<uint32_t> peers;Plant*q=nullptr;while(b->IteratePlants(q))if(!q->mDead&&GetNativePlantData(q)&&GetNativePlantData(q)->kind==wanted&&FusionUsesSource41Plant(wanted)&&std::abs(q->mRow-p->mRow)<=1&&std::abs(q->mPlantCol-p->mPlantCol)<=1)peers.push_back(b->mPlants.DataArrayGetID(q));
        for(auto uid:peers){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return;if((q=b->mPlants.DataArrayTryToGet(uid))&&!q->mDead)(void)TriggerSourceHypnoSummon41(q);}return;
    }
    if(d->kind==917&&reason>=0&&reason<=7)
    {Plant* q=nullptr;while(p->mBoard->IteratePlants(q))if(const auto* qd=GetNativePlantData(q))if(!q->mDead&&qd->kind==900&&std::abs(q->mRow-p->mRow)<=1&&std::abs(q->mPlantCol-p->mPlantCol)<=1)
      LawnNet::NetTrace("Fusion SummonPlants269 BLOCKED death recipient900 controller parent=%u target=%u",p->mNetId,q->mNetId);}
}
void NativeSummonPlants269HealthChanged(Plant* p)
{
    auto* d=GetNativePlantData(p);if(!d||!Host(p)||(d->kind!=1147&&d->kind!=1164))return;
    uint8_t stage=0;if(TryGetFusionDefenderDamageStage(p->mPlantHealth,p->mPlantMaxHealth,d->damageStage,stage))d->damageStage=stage;
}
namespace {
struct CherryRef41 {uint32_t uid;uint16_t id;};
bool CherryPlantKind41(uint16_t k){return k==903||k==922||k==1003||k==1164||k==1169||k==1243||k==5005;}
bool CherryPlantCircle41(Plant*p,float x,float y,double radius,bool& hit) {
 std::vector<FusionAnimationBoxCollider303> boxes;if(!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
 hit=false;for(const auto&box:boxes)if(box.enabled&&box.nodeActive){std::array<MiasmaPoint41,4> points;
  for(unsigned i=0;i<4;++i)points[i]={float((box.corners[i][0]-x)/kFusionBasePixelsX),float((box.corners[i][1]-y)/GetNativeFusionPixelsY(p->mBoard))};
  bool touching=false;if(!TryMiasmaCirclePolygon41(0,0,radius,points,touching))return false;hit|=touching;
 }return true;
}
struct CherryArea41 {
 Board* board;LawnApp* app;uint64_t serial;uint32_t epoch;int variant,report,damage,row;float x,y;
 float radius=-1;int rowRange=-1;
 std::vector<CherryRef41> zombies;std::vector<NativePlant41Key> plants;
 std::vector<CherryRef41> grids;
 bool Same()const {return app&&app->mBoard==board&&serial&&GetNativeContextLifetimeSerial41(board)==serial&&GetNativeContext(board)&&GetNativeContext(board)->epoch==epoch;}
 Zombie* Resolve(CherryRef41 ref)const {if(!Same())return nullptr;auto* z=board->mZombies.DataArrayTryToGet(ref.uid);return z&&!z->mDead&&z->mNetId==ref.id?z:nullptr;}
};
bool CherryLand41(int status) {
 // AoeDamage.InLandAoeRange84FD00 + exact PE jump table84FD50.
 if(status<0)return false;switch(status){case 1:case 7:case 10:case 12:case 16:case 20:case 21:case 22:case 23:case 24:case 44:return false;default:return true;}
}
bool GatherCherryArea41(CherryArea41& a,const NativeSourceBlastAfter41* after=nullptr) {
 if(after&&(!after->ready||(!after->apply&&!after->beforeDamage)))return false;
 if(!a.Same()||a.app->NetIsClient()||!NativeSourceDamage41WorldSupported(a.board)||
    a.report< -1||a.report>=65535||(a.report!=-1&&(!FusionUsesSource41Plant(uint16_t(a.report))||!FusionFindPlant(a.report)))||
    !std::isfinite(a.x)||!std::isfinite(a.y)||a.row<0||a.row>=GetNativeFusionRowCount(a.board)+(a.board->StageHasRoof()?1:0)||
    (a.variant!=0&&a.variant!=1&&a.variant!=2&&a.variant!=3&&a.variant!=5)||a.damage<0)return false;
 if(!std::isfinite(a.radius)||(a.radius<0&&a.radius!=-1)||a.rowRange< -1)return false;
 const double radius=a.radius<0?((a.variant==2||a.variant==5)?1.5:2.):a.radius,px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(a.board);const int rows=a.rowRange<0?1:a.rowRange;
 Zombie* z=nullptr;
 while(a.board->IterateZombies(z)) {
  if(z->mDead||z->mMindControlled||std::abs(z->mRow-a.row)>rows)continue;
  const auto* d=GetNativeSourceZombieData(z);if(!d)return false;
  const bool half=d->kind==107;
  if(a.variant==2&&!half&&!CherryLand41(GetNativeFusionZombieStatus(z)))continue;
  if(a.variant==5&&!CherryLand41(GetNativeFusionZombieStatus(z))&&GetNativeFusionZombieStatus(z)!=10)continue;
  std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool active=false;
  if(!QueryNativeSourceRawRootCollider41(z,points,count,active))return false;if(!active)continue;
  for(unsigned i=0;i<count;++i){points[i].x=float((points[i].x-a.x)/px);points[i].y=float((points[i].y-a.y)/py);}
  bool hit=false;if(!TryMiasmaCirclePolygon41(0,0,radius,{points.data(),count},hit))return false;if(!hit)continue;
  const int amount=half?a.damage/2:a.damage;
  if(a.variant==3&&!(after&&after->overrideDefaultCallback)&&!GetNativeColdPolicy(z).freezeImplemented)return false;
  if(d->sourceTimeBomb41.present&&int64_t(d->sourceTimeBomb41.damage)+amount/4>(std::numeric_limits<int>::max)())return false;
  if(a.variant==0||a.variant==1||a.variant==3){if(!CanApplyNativeSourceCharred315(z,amount,nullptr,a.report))return false;}
  else if(!CanApplyNativeSourceTypedDamage41(z,10,amount,a.report,false))return false;
  if(after&&!after->ready(z,after->context))return false;
  a.zombies.push_back({a.board->mZombies.DataArrayGetID(z),z->mNetId});
 }
 // Capture existing recipients before damage callbacks can create new plants.
 // Source HandlePlants uses the exact root colliders and typed Recover200.
 Plant* p=nullptr;while(a.board->IteratePlants(p))if(const auto* d=GetNativePlantData(p))
  if(!p->mDead&&NativeSourcePlantColliderEnabled(p)&&std::abs(p->mRow-a.row)<=rows&&
     (CherryPlantKind41(d->kind)||(d->kind==996&&FusionUsesSource41Plant(996)))) {
   bool hit=false;
   if(FusionUsesSource41Plant(d->kind)){if(!CherryPlantCircle41(p,a.x,a.y,radius,hit))return false;}
   else {const auto r=p->GetPlantRect();const double ratio=kFusionBasePixelsY/py;hit=FusionFireCircleTouchesRect(a.x,a.y,radius,r.mX,a.y+(r.mY-a.y)*ratio,r.mWidth,r.mHeight*ratio);}
   if(hit){
    if(d->kind==1243&&!CanApplyNativeSourceCherryPotRecovery41(p))return false;
    if(d->kind==5005&&!CanApplyNativeSourcePotFire41(p))return false;
    NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;a.plants.push_back(key);
   }
  }
 if(a.variant==0||a.variant==1||a.variant==3){GridItem*g=nullptr;while(a.board->IterateGridItems(g))
  if(!g->mDead&&std::abs(g->mGridY-a.row)<=rows&&(g->mGridItemType==GRIDITEM_LADDER||g->mGridItemType==GRIDITEM_FUSION_FREEZED)){
   bool hit=false;
   if(g->mGridItemType==GRIDITEM_FUSION_FREEZED){if(!NativeSourceFrozenPlant41CircleHit(g,a.x,a.y,float(radius),hit))return false;}
   else {
    const float cx=float(a.board->GetCellCenterX(g->mGridX,g->mGridY)+.3*px),cy=float(a.board->GridToPixelY(g->mGridX,g->mGridY)+50-.6*py);
    const double ratio=kFusionBasePixelsY/py;hit=FusionFireCircleTouchesRect(a.x,a.y,radius,cx-.98*.7*px*.5,a.y+(cy-a.y)*ratio-2.09*.7*kFusionBasePixelsY*.5,.98*.7*px,2.09*.7*kFusionBasePixelsY);
   }
   if(hit)a.grids.push_back({a.board->mGridItems.DataArrayGetID(g),g->mNetId});
  }
 }
 return true;
}
CherryArea41 CherryAreaArgs41(Board* b,float x,float y,int row,int variant,int report,int raw,float radius=-1,int rowRange=-1) {
 return {b,b?b->mApp:nullptr,b?GetNativeContextLifetimeSerial41(b):0,
  b&&GetNativeContext(b)?GetNativeContext(b)->epoch:0,variant,report,raw<0?(variant==2?300:1800):raw,row,x,y,radius,rowRange,{},{},{}};
}
}
bool CanApplyNativeSourceCherry269ExplosionAt(Board* b,float x,float y,int row,int variant,int report,int raw,bool sourceAnonymous,const NativeSourceBlastAfter41* after,float sourceRadius,int sourceRowRange) {
 if(raw<-1||(report==-1&&(!sourceAnonymous||raw<0)))return false;auto area=CherryAreaArgs41(b,x,y,row,variant,report,raw,sourceRadius,sourceRowRange);return GatherCherryArea41(area,after);
}
bool ApplyNativeSourceCherry269ExplosionAt(Board* b,float x,float y,int row,int variant,int sourceFromType,int capturedDamage,bool sourceAnonymous,const NativeSourceBlastAfter41* after,float sourceRadius,int sourceRowRange)
{
    if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!IsNativeFusionBoard(b)||
       !std::isfinite(x)||!std::isfinite(y)||row<0||(variant!=0&&variant!=1&&variant!=2&&variant!=3&&variant!=5))return false;
    if(sourceAnonymous&&capturedDamage<0)return false;
    if(sourceFromType!=-1||sourceAnonymous) {
        if(capturedDamage<-1)return false;auto area=CherryAreaArgs41(b,x,y,row,variant,sourceFromType,capturedDamage,sourceRadius,sourceRowRange);
        if(!GatherCherryArea41(area,after))return false;
        for(auto ref:area.zombies) {
            auto* z=area.Resolve(ref);if(!area.Same())return true;if(!z)continue;
            const auto* source=GetNativeSourceZombieData(z);if(!source)continue;
            const int damage=source->kind==107?area.damage/2:area.damage;
            // Exact BombCherry: onZombie callback, then TimeBomb.Charge,
            // then damage dispatch. IceCherry's callback is virtual SetFreeze10.
            if(variant==3&&!(after&&after->overrideDefaultCallback)){(void)ApplyNativeColdFreeze(z,1000,0);if(!area.Same())return true;z=area.Resolve(ref);if(!z)continue;}
            if(after&&after->beforeDamage){after->beforeDamage(z,after->context);if(!area.Same())return true;z=area.Resolve(ref);if(!z)continue;}
            if(GetNativeSourceZombieData(z)->sourceTimeBomb41.present){(void)ChargeNativeSourceTimeBomb41(z,damage);if(!area.Same())return true;z=area.Resolve(ref);if(!z)continue;}
            if(variant==1){
                // Actual449D3D creates one ordinary Sun at the blast position BEFORE Charred, even when the target survives.
                auto*c=b->AddCoin(int(x-20),int(y-20),COIN_SUN,COIN_MOTION_FROM_PLANT,SEED_NONE,25);
                if(c&&AttachNativeCoinValue(b,c,25)){auto*ctx=GetNativeContext(b);auto i=ctx->coinValues.find(b->mCoins.DataArrayGetID(c));if(i!=ctx->coinValues.end())i->second.sourceSunItem41=0;NativeSourceProducerSunBorn41(c);}
                if(!area.Same())return true;z=area.Resolve(ref);if(!z)continue;
            }
            if(variant==0||variant==1||variant==3)ApplyNativeSourceCharred315(z,damage,sourceFromType);
            else ApplyNativeSourceTypedDamage41(z,10,damage,sourceFromType,false);
            if(!area.Same())return true;
            if(after&&after->apply){z=b->mZombies.DataArrayTryToGet(ref.uid);if(z&&z->mNetId==ref.id)after->apply(z,after->context);if(!area.Same())return true;}
        }
        if(!area.Same())return true;
        for(auto key:area.plants){
            if(!area.Same())return true;auto*p=ResolveNativeAttributePlant41(key);if(!p)continue;
            if(key.kind==958)(void)ChargeNativeSourceUltimateCattail958_41(p,60);
            else if(key.kind==996)(void)ChargeNativeSourceFireSea996_41(p,60);
            else if(key.kind==1243)(void)ApplyNativeSourceCherryPotRecovery41(p,false);
            else if(key.kind==5005)(void)ApplyNativeSourceDragonPotRecovery41(p,false);
            else {
                // HandlePlants: virtual Recover200/type15;1164's
                // ChargeByCherry200 calls precisely that same virtual receiver.
                (void)RecoverNativeSourcePlantTyped41(p,200,15);if(!area.Same())return true;
                if(key.kind!=1164)if((p=ResolveNativeAttributePlant41(key)))p->mRecentlyEatenCountdown=20; // Cosmetic FlashOnce(.2).
            }
        }
        if(!area.Same())return true;
        for(auto ref:area.grids){
            if(!area.Same())return true;auto*g=b->mGridItems.DataArrayTryToGet(ref.uid);if(!g||g->mDead||g->mNetId!=ref.id)continue;
            if(g->mGridItemType==GRIDITEM_LADDER)g->GridItemDie();
            else if(g->mGridItemType==GRIDITEM_FUSION_FREEZED)(void)DamageNativeFrozenPlant41(g,area.damage,false);
        }
        // Keep the existing shared Cherry-area presentation; no new PS proof is claimed.
        b->mApp->AddTodParticle(x,y,static_cast<int>(RENDER_LAYER_TOP),PARTICLE_POWIE);
        LawnNet::NetBroadcastParticle(b->mApp,x,y,static_cast<int>(RENDER_LAYER_TOP),PARTICLE_POWIE);
        if(variant==5)LawnNet::NetPlaySourceSound284(b->mApp,40,.2f,1.f);else b->mApp->PlayFoley(FOLEY_CHERRYBOMB);if(variant==0)b->ShakeBoard(3,-4);
        return true;
    }
    if(sourceRadius!=-1||sourceRowRange!=-1||row>=GetNativeFusionRowCount(b)||capturedDamage!=-1||variant==3||variant==5)return false; // Classic rows retain their existing board bound.
    const double ratio=kFusionBasePixelsY/GetNativeFusionPixelsY(b),radius=variant==2?1.5:2.;
    std::vector<ZombieID> hits;Zombie* z=nullptr;
    while(b->IterateZombies(z))if(!z->mDead&&!z->IsDeadOrDying()&&!z->mMindControlled&&!NativeWater268ZombieCaptured(z)&&std::abs(z->mRow-row)<2)
    {
        if(variant==2&&!FusionPuffLove269CanSplash(GetNativeFusionZombieStatus(z),z->mRow-row,false,false))continue;
        const auto r=z->GetZombieRect();if(FusionFireCircleTouchesRect(x,y,radius,r.mX,y+(r.mY-y)*ratio,r.mWidth,r.mHeight*ratio))hits.push_back(b->ZombieGetID(z));
    }
    for(auto id:hits)if((z=b->ZombieTryToGet(id)))
    {if(GetNativeFusionZombieKind(z)==107)ApplyNativeSourceExplosionDamage(z,150);else if(variant==2)ApplyNativeSourceExplosionDamage(z,300);else ApplyNativeFusionCherryDamage(z);}
    // Friendly Explode heals its specific Cherry recipients; the hostile
    // ZombieExplode/PlantTakeDamage path below is a separate source callback.
    Plant* p=nullptr;while(b->IteratePlants(p))if(const auto* d=GetNativePlantData(p))
        if(!p->mDead&&NativeSourcePlantColliderEnabled(p)&&std::abs(p->mRow-row)<2&&
           (d->kind==903||d->kind==922||d->kind==1003||d->kind==1164||d->kind==1169))
        {const auto r=p->GetPlantRect();if(FusionFireCircleTouchesRect(x,y,radius,r.mX,y+(r.mY-y)*ratio,r.mWidth,r.mHeight*ratio))Heal(p,variant==0?1000:100);}
    if(variant==0)
    {GridItem* item=nullptr;while(b->IterateGridItems(item))if(!item->mDead&&item->mGridItemType==GRIDITEM_LADDER&&std::abs(item->mGridY-row)<2)
        {const float cx=float(b->GetCellCenterX(item->mGridX,item->mGridY)+.3*kFusionBasePixelsX),cy=float(b->GridToPixelY(item->mGridX,item->mGridY)+50-.6*GetNativeFusionPixelsY(b));
         if(FusionFireCircleTouchesRect(x,y,2,cx-.98*.7*kFusionBasePixelsX*.5,y+(cy-y)*ratio-2.09*.7*kFusionBasePixelsY*.5,.98*.7*kFusionBasePixelsX,2.09*.7*kFusionBasePixelsY))item->GridItemDie();}}
    b->mApp->AddTodParticle(x,y,static_cast<int>(RENDER_LAYER_TOP),PARTICLE_POWIE);
    LawnNet::NetBroadcastParticle(b->mApp,x,y,static_cast<int>(RENDER_LAYER_TOP),PARTICLE_POWIE);
    b->mApp->PlayFoley(FOLEY_CHERRYBOMB);if(variant==0)b->ShakeBoard(3,-4);
    LawnNet::NetTrace("Fusion SourceCherry269 variant=%d row=%d x=%.9g y=%.9g radius=%.9g targets=%u tick=%d",variant,row,x,y,radius,unsigned(hits.size()),b->mMainCounter);return true;
}
void ApplyNativeSummonPlants269CherryArea(Board* b,float x,float y,int row)
{
    if(!b||!IsNativeFusionBoard(b)||b->mApp->NetIsClient())return;const double ratio=kFusionBasePixelsY/GetNativeFusionPixelsY(b);
    Plant* p=nullptr;std::vector<uint32_t> hits;
    while(b->IteratePlants(p))if(!p->mDead&&NativeSourcePlantColliderEnabled(p)&&std::abs(p->mRow-row)<2)
    {const auto r=p->GetPlantRect();if(FusionFireCircleTouchesRect(x,y,1.5,r.mX,y+(r.mY-y)*ratio,r.mWidth,r.mHeight*ratio))hits.push_back(b->mPlants.DataArrayGetID(p));}
    for(auto id:hits)if((p=b->mPlants.DataArrayTryToGet(id)))if(const auto* d=GetNativePlantData(p))
    {
        if(d->kind==903||d->kind==922||d->kind==1164||d->kind==1169||d->kind==1003){Heal(p,200);continue;}
        if(d->kind==921||d->kind==1095)continue;
        bool protectedCell=false;Plant* cover=nullptr;while(b->IteratePlants(cover))if(const auto* cd=GetNativePlantData(cover))
          if(!cover->mDead&&cover->mRow==p->mRow&&cover->mPlantCol==p->mPlantCol&&(cd->kind==922||cd->kind==1164||cd->kind==1169))protectedCell=true;
        bool half=false;
        for(uint16_t k:{935,1020,1028,1029,1096,1097,1129,1151,1152,1159,1160})if(d->kind==k)half=true;
        if(d->kind==911&&CherryMagnetProtection(p))half=true;
        if(!protectedCell&&p->mSeedType!=SEED_LILYPAD&&!Plant::IsFlying(p->mSeedType)&&p->mSeedType!=SEED_SPIKEWEED&&p->mSeedType!=SEED_SPIKEROCK)ApplyNativeSourcePlantDamage(p,half?500:1000,1);
    }
}
}
