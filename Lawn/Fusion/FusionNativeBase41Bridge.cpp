#include "FusionNativeSourceDamage315.h"
#include "FusionNativeSuperFurnace1234_41.h"
#include "FusionNativeBloverRemainder41.h"
#include "FusionNativeSolarLunar41.h"
#include "FusionNativePuffChomper1459_41.h"
#include "FusionNativeElementWallNut41.h"
#include "FusionNativePotMove41.h"
#include "FusionNativePlantwalker41.h"
#include "FusionNativeLantern41.h"
#include "FusionNativeDefender.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeBlackHoleTorch313_41.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeCornUmbrella41.h"
#include "FusionNativeLobber.h"
#include "FusionNative.h"
#include "FusionNativeAdventure273.h"
#include "FusionNativeVisual.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionBaseFixed41.generated.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../../LawnApp.h"
#include <cmath>
#include <algorithm>

namespace LawnFusion
{
bool NativeSourcePlantActiveOrdinary41(const Plant*p)
{
 const auto*d=GetNativePlantData(p);
 return p&&d&&FusionUsesSource41Plant(d->kind)&&p->mApp&&p->mApp->mBoard==p->mBoard&&
  !p->mDead&&NativeSourceDamage41WorldSupported(p->mBoard)&&!NativeSourcePlantAnimatorStopped36341(p);
}
namespace
{
bool Scope(const LawnApp* app,const Board* board)
{
    if(!app||app->mBoard!=board||!board||board->mApp!=app||!IsNativeFusionBoard(board))return false;
    const auto* context=GetNativeContext(board);
    return context&&(IsNativeSourceAdventure273(board)||context->validation);
}
bool Host(const NativePlant41Key& key)
{return Scope(key.app,key.board)&&!key.app->NetIsClient();}
Plant* Resolve(const NativePlant41Key& key)
{
    // app/current-board validation precedes dereferencing a possibly old Board.
    if(!Scope(key.app,key.board)||!key.fullUid||!key.instanceToken)return nullptr;
    const auto* context=GetNativeContext(key.board);if(!context||context->epoch!=key.epoch)return nullptr;
    if(!key.lifetimeSerial||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial)return nullptr;
    auto* plant=key.board->mPlants.DataArrayTryToGet(key.fullUid);
    if(!plant||plant->mApp!=key.app||plant->mBoard!=key.board)return nullptr;
    const auto* data=GetNativePlantData(plant);
    return data&&data->instanceToken==key.instanceToken&&data->kind==key.kind&&
        FusionUsesSource41Plant(data->kind)?plant:nullptr;
}
}

bool TryBindNativePlant41(const Plant* source,NativePlant41Key& out)
{
    if(!source||!Scope(source->mApp,source->mBoard))return false;
    const auto* data=GetNativePlantData(source);
    if(!data||!data->instanceToken||!FusionUsesSource41Plant(data->kind))return false;
    // GameObject initializes Row=-1; do not read uninitialized Plant fields
    // before the real PlantInitialize has established its valid grid cell.
    if(source->mRow<0||!source->mBoard->IsValidGridCell(source->mPlantCol,source->mRow))return false;
    NativePlant41Key key{source->mApp,source->mBoard,
        source->mBoard->mPlants.DataArrayGetID(const_cast<Plant*>(source)),data->instanceToken,
        GetNativeContext(source->mBoard)->epoch,GetNativeContextLifetimeSerial41(source->mBoard),data->kind};
    if(Resolve(key)!=source)return false;
    out=key;return true;
}
bool TryReadNativePlant41(const NativePlant41Key& key,NativePlant41Facts& out)
{
    const auto* plant=Resolve(key);if(!plant)return false;
    NativePlant41Facts value;
    value.fullUid=key.fullUid;value.instanceToken=key.instanceToken;value.kind=key.kind;
    value.row=plant->mRow;value.column=plant->mPlantCol;
    value.health=plant->mPlantHealth;value.maxHealth=plant->mPlantMaxHealth;
    value.nativeOriginX=plant->mX;value.nativeOriginY=plant->mY;
    value.team=0; // The admitted native Adventure plant team is Player, regardless of owner slot.
    value.dead=plant->mDead;
    float x=0,y=0;
    if(GetNativeSourcePlantNodePoint(plant,"",x,y)&&std::isfinite(x)&&std::isfinite(y))
    {value.rootBoardPointAvailable=true;value.rootBoardX=x;value.rootBoardY=y;}
    // Pose/resource queries must not make a stale generation look current.
    if(Resolve(key)!=plant)return false;
    out=value;return true;
}
bool CaptureNativeSourcePlantListOrder41(Board* board,std::vector<NativePlant41Key>& out,bool listedOnly)
{
 if(!board||!Scope(board->mApp,board)||board->mApp->NetIsClient())return false;
 auto*context=GetNativeContext(board);if(!context||context->adventureTeardown)return false;
 const auto serial=GetNativeContextLifetimeSerial41(board);const auto epoch=context->epoch;
 std::erase_if(context->sourcePlantListOrder41,[&](uint32_t uid){
  auto*p=board->mPlants.DataArrayTryToGet(uid);return !p||p->mDead||!GetNativePlantData(p);
 });
 std::vector<NativePlant41Key> captured;
 for(auto uid:context->sourcePlantListOrder41){
  auto*p=board->mPlants.DataArrayTryToGet(uid);
  if(!p||p->mDead||(listedOnly&&(!p->mIsOnBoard||!NativeSourcePlantListed41(p))))continue;
  NativePlant41Key key;if(!TryBindNativePlant41(p,key)||key.fullUid!=uid||key.epoch!=epoch||key.lifetimeSerial!=serial)return false;
  captured.push_back(key);
 }
 out=std::move(captured);return true;
}
bool CaptureNativeSourcePlantGridCellOrder41(Board* board,int column,int row,std::vector<NativePlant41Key>& out)
{
 if(!board||!Scope(board->mApp,board)||board->mApp->NetIsClient()||!board->IsValidGridCell(column,row))return false;
 auto*c=GetNativeContext(board);if(!c||c->adventureTeardown)return false;
 const auto serial=GetNativeContextLifetimeSerial41(board);const auto epoch=c->epoch;
 std::erase_if(c->sourceGridPlantOrder41,[&](uint32_t uid){auto*p=board->mPlants.DataArrayTryToGet(uid);return !p||p->mDead||!GetNativePlantData(p);});
 std::vector<NativePlant41Key> keys;
 for(auto uid:c->sourceGridPlantOrder41){
  auto*p=board->mPlants.DataArrayTryToGet(uid);
  if(!p||p->mDead||!p->mIsOnBoard||NativeSourcePlantwalker41Moving(p)||!NativeSourcePlantListed41(p)||p->mPlantCol!=column||p->mRow!=row)continue;
  NativePlant41Key key;if(!TryBindNativePlant41(p,key)||key.fullUid!=uid||key.epoch!=epoch||key.lifetimeSerial!=serial)return false;keys.push_back(key);
 }
 out=std::move(keys);return true;
}
bool CaptureNativeSource3x3PlantOrder41(Board*b,int column,int row,std::vector<NativePlant41Key>&out)
{
 if(!b||!b->mApp||!Scope(b->mApp,b))return false;
 std::vector<NativePlant41Key>list;
 for(int col=column-1;col<=column+1;++col)for(int r=row-1;r<=row+1;++r){
  if(!b->IsValidGridCell(col,r))continue;std::vector<NativePlant41Key>cell;
  if(!CaptureNativeSourcePlantGridCellOrder41(b,col,r,cell))return false;
  list.insert(list.end(),cell.begin(),cell.end());
 }
 out=std::move(list);return true;
}
void NativeSourcePlantGridMoved41(Plant*p,int originalColumn,int originalRow)
{
 if(!p||p->mDead||!p->mApp||!Scope(p->mApp,p->mBoard)||p->mApp->NetIsClient()||
    (p->mPlantCol==originalColumn&&p->mRow==originalRow))return;
 auto*d=GetNativePlantData(p);auto*c=GetNativeContext(p->mBoard);if(!d||!c||!FusionUsesSource41Plant(d->kind))return;
 const auto uid=p->mBoard->mPlants.DataArrayGetID(p);if(!uid)return;
 std::erase(c->sourceGridPlantOrder41,uid);c->sourceGridPlantOrder41.push_back(uid);
 if(IsNativeSourceCherryBlover1244_41(p)){NativeSourceCherryBloverGridMoved1244_41(p);return;}
 (void)ApplyNativeSourcePotEffectsMoved41(p,originalColumn,originalRow);
 NativeSourceXXSPotMoved41(p,originalColumn,originalRow);
  NativeSourceSeaPot1460Moved41(p);
 (void)NativeSourceLantern41GridMoved(p,originalColumn,originalRow);
 (void)NativeSourceCornUmbrellaGridMoved41(p,originalColumn,originalRow);
 (void)RefreshNativeSourceSolarLunarPot41(p);
 NativeSourcePlantwalker41Moved(p);
 NativeSourcePuffChomper1459Moved41(p);
 NativeSourceSeaNut1293Moved41(p);
 NativeSourceSuperFurnace1234Moved41(p);
 NativeSourceBlackHoleTorch313Moved41(p);
 NativeSourceHypnoPumpkinMoved41(p); // Own OnMove clears the real captured Zombie reference.
 if(d->kind==990)d->batchMode=1; // Actual OnMove -> one PlayerLoop yield -> UpdateShield.
}
void RemoveNativeSourcePlantListOrder41(Plant* p)
{
 if(!p||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient())return;
 auto*context=GetNativeContext(p->mBoard);if(!context)return;
 const uint32_t uid=p->mBoard->mPlants.DataArrayGetID(p);std::erase(context->sourcePlantListOrder41,uid);std::erase(context->sourceGridPlantOrder41,uid);
}
bool TrySetNativePlantTeam41(const NativePlant41Key& key,int sourceTeam)
{
    auto* plant=Resolve(key);
    return plant&&Host(key)&&!plant->mNetGhost&&sourceTeam==0;
    // Team1 requires a real independent enemy-plant fact and native targeting
    // integration; never reinterpret owner slot or trigger MindControl here.
}
bool TryReadNativeZombieTeam41(const Zombie* source,int& out)
{
    if(!source||!Scope(source->mApp,source->mBoard))return false;
    const auto* data=GetNativeSourceZombieData(source);if(!data||!data->instanceToken)return false;
    auto* board=source->mBoard;
    const auto uid=board->mZombies.DataArrayGetID(const_cast<Zombie*>(source));
    const auto* current=board->mZombies.DataArrayTryToGet(uid);
    if(current!=source)return false;
    const auto* rebound=GetNativeSourceZombieData(current);
    if(!rebound||rebound->instanceToken!=data->instanceToken||rebound->kind!=data->kind)return false;
    out=current->mMindControlled?0:1;return true;
}

NativePlant41ConstructionPermit::NativePlant41ConstructionPermit(Board* board,uint32_t uid)
{
    if(!board||!Scope(board->mApp,board)||board->mApp->NetIsClient())return;
    auto* plant=board->mPlants.DataArrayTryToGet(uid);
    if(!plant||plant->mNetGhost||plant->mRow!=-1)return;
    const auto* data=GetNativePlantData(plant);
    if(!data||data->instanceToken!=uid||!FusionUsesSource41Plant(data->kind))return;
    mKey={board->mApp,board,uid,data->instanceToken,GetNativeContext(board)->epoch,GetNativeContextLifetimeSerial41(board),data->kind};
}
bool NativePlant41ConstructionPermit::Apply(const NativePlant41InitialFields& fields) const
{
    auto* plant=Resolve(mKey);
    if(!plant||!Host(mKey)||plant->mNetGhost||plant->mRow!=-1)return false;
    if(fields.setCell&&(fields.row<-1||fields.column<-1||!mKey.board->IsValidGridCell(
        fields.column<0?0:fields.column,fields.row<0?0:fields.row)))return false;
    if(fields.setVitals&&(fields.health<0||fields.maxHealth<0||fields.health>fields.maxHealth))return false;
    // Raw constructor stores only: no damage/Die/producer/nut-particle hooks.
    // PlantInitialize and source DataAsset application follow this phase.
    if(fields.setCell){plant->mRow=fields.row;plant->mPlantCol=fields.column;}
    if(fields.setVitals){plant->mPlantHealth=fields.health;plant->mPlantMaxHealth=fields.maxHealth;}
    return true;
}
bool NativePlant41ConstructionPermit::AppliesToSourceKind41(uint16_t kind) const
{return mKey.kind==kind&&Resolve(mKey)!=nullptr;}
bool NativePlant41ConstructionPermit::ApplySourceBaseCore41(NativePlant41CtorCoreResult& out) const
{
    auto* plant=Resolve(mKey);
    if(!plant||!Host(mKey)||plant->mNetGhost||plant->mRow!=-1||
       !NativeSourcePlantDamage41WorldSupported(mKey.board))return false;
    auto* data=GetNativePlantData(plant);
    // Typed metadata is attached before PlantInitialize. A reused/live actor
    // cannot enter this raw-constructor phase. Prefab/data initialization follows.
    if(!data||!data->sourceDamage41.ready||!NativePlantSourceDamage41Valid(*data)||
       data->sourceDamage41.defence!=1.f||data->sourceDamage41.shield!=0||data->sourceDamage41.undead||
       !data->disable363.empty()||data->productionTicks||data->pendingProductionTicks||
       data->damageStage||data->idleSeconds!=0.f||data->shootSeconds!=-1.f||
       data->sourceAbilityCooldown41||data->batchShotCount||data->batchRageTicks||data->batchMode||data->batchBagCount||
       data->producerRewardFlags||data->deathEventFlags||data->crushFlags366||data->waterTargetId||data->waterTargetToken)return false;
    for(float timer:data->sourceDamage41.timers)if(timer!=0.f)return false;
    // Source ctor stores300/300 before deserialization/DataAsset load. Do not
    // use Recover/TakeDamage or emit damage-stage/payout/death callbacks here.
    plant->mPlantHealth=300;plant->mPlantMaxHealth=300;
    data->animationSpeed=1.f;
    // firstParent/secondParent here are co-op acquisition metadata already
    // attached by Board. The ctor's raw -1 source fields must not erase them.
    NativePlant41CtorCoreResult result;
    result.nativeVitals=true;result.nativeAnimation=true;result.canonicalDamageDefaults=true;
    // No fake true: damageAdder/healthAdder/speedAdder/eveBuffs/zombieList,
    // source-only scalar reads and Entity refs require their own callback
    // bindings before a full-constructor/whole-actor certificate is admitted.
    out=result;return true;
}
bool ApplyNativeSource41BaseFixedBlood41(Plant* plant)
{
    const auto* scopeData=GetNativePlantData(plant);
    if(!scopeData||!SourceFixed41BloodEligible(scopeData->kind,FusionUsesSource41Plant(scopeData->kind)))return false;
    NativePlant41Key key;
    if(!TryBindNativePlant41(plant,key)||!Host(key)||plant->mNetGhost||plant->mDead||
       plant->mPlantHealth<=0||plant->mBoard->mPaused||plant->mApp->mGameScene!=SCENE_PLAYING||
       !NativeSourcePlantDamage41WorldSupported(plant->mBoard))return false;
    const auto* data=GetNativePlantData(plant);
    if(!data||!data->sourceDamage41.ready||!NativePlantSourceDamage41Valid(*data))return false;
    // TimeManager.asset FixedTimestep=.02; native simulationstep=.01.
    // Root's callsite must remain once-per-Plant-update, before timer stepping.
    if((plant->mBoard->mMainCounter&1)==0&&data->sourceDamage41.timers[2]>0.f)
    {
        ApplyNativeSourcePlantDamage(plant,1,0);
        // Resolve the full generation before touching the actor again.
        return Resolve(key)!=plant||plant->mDead;
    }
    return false;
}

}
