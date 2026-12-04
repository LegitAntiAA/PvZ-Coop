#include "FusionNativeAttributeClock41.h"
#include "FusionNativeLaserUmbrella937_41.h"
#include "FusionNativeOrdinaryCurse3500_41.h"
#include "FusionNativeUltimatePortalNut945_41.h"
#include "FusionNativeApple223_41.h"
#include "FusionNativeSuperMachineNut1151_41.h"
#include "FusionNativeUltimateGloom910_41.h"
#include "FusionNativePuffSquash1370_41.h"
#include "FusionNativeSquashRemainder41.h"
#include "FusionNativePuffChomper1459_41.h"
#include "FusionNativeSquashTail4_41.h"
#include "FusionNativeUltimateChomper41.h"
#include "FusionSourceSnowBird4001_41.h"
#include "FusionNativeElementWallNut41.h"
#include "FusionNativeTemporalWallNut41.h"
#include "FusionNativeWallNut41.h"
#include "FusionNativeWallNutWeapons41.h"
#include "FusionNativeCornUmbrella41.h"
#include "FusionSourceSetPlant41Data.h"
#include "FusionNativePlantwalker41.h"
#include "FusionNativeBamboo41.h"
#include "FusionNativeTower41.h"
#include "FusionSourceSwordShield1467_41Rules.h"
#include "FusionSourcePumpkin41Rules.h"
#include "FusionMiasmaCollision41.h"
#include "FusionSourceCherryRunner41Rules.h"
#include "FusionNativeFrozenPlant41.h"
#include "FusionNativeNpcCherry41.h"
#include "FusionNativeVisual.h"
#include "FusionSourceMine41Geometry.generated.h"
#include "FusionAnimation.h"
#include "FusionNativeEffects269.h"
#include "../Net/NetPresentation.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeVisualPlantPair41.h"
#include "FusionNativeCornFume41.h"
#include "FusionNativeReactive41.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeShooter267.h"
#include "FusionNativeZombies.h"
#include "FusionNativeObstacle313.h"
#include "FusionDrown343Rules.h"
#include "../Projectile.h"
#include "FusionNative.h"
#include "FusionNativeAdventure273.h"
#include "FusionNativePlacement.h"
#include "FusionNativeTravelUltimate370.h"
#include "FusionNativeCompanions269.h"
#include "FusionNativeWorldActors269.h"
#include "FusionNativeRemainingPlants269.h"
#include "FusionNativeAction267.h"
#include "FusionNativeUmbrellaBatch.h"
#include "FusionNativeWaterPlants267.h"
#include "FusionWaterPlants267Rules.h"
#include "FusionDefenderRules.h"
#include "FusionNativeDefender.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeChomper268.h"
#include "FusionNativeExtras268.h"
#include "FusionNativeStar269.h"
#include "FusionNativeDoom269.h"
#include "../Plant.h"
#include "../Board.h"
#include "../Zombie.h"
#include "../GridItem.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include <algorithm>

namespace LawnFusion
{
bool NativeSourcePlantDamage41WorldSupported(const Board* board)
{
    // Bound at the ordinary native Adventure boot. Other source worlds need
    // their own resolved Travel/jigsaw/Star environment facts.
    return NativeSourceDamage41WorldSupported(board);
}
bool NativeSourcePlantHasGetDamageOverride41(uint16_t kind)
{return (kind==937||kind==1048||kind==931||kind==1349||kind==1470||kind==945)&&FusionUsesSource41Plant(kind);}
namespace
{
bool BoundPlantDamage41(const Plant* p)
{
    if(!p||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||
        p->mDead||!p->mIsOnBoard||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return false;
    const auto* data=GetNativePlantData(p);
    return data&&data->sourceDamage41.ready&&NativePlantSourceDamage41Valid(*data);
}
bool SourceIronCurtain41(const Plant* p)
{
    return BoundPlantDamage41(p)&&GetNativePlantData(p)->sourceDamage41.timers[3]>0;
}
bool FinishPlantDamage41(Plant* p,int& damage)
{
    if(!BoundPlantDamage41(p))return false;
    auto* data=GetNativePlantData(p);auto state=data->sourceDamage41;
    SourcePlantDamage41Facts facts;
    facts.health=p->mPlantHealth;facts.maximum=p->mPlantMaxHealth;
    facts.shield=state.shield;facts.defence=state.defence;
    facts.potKind=GetNativeDefenderPotKind(p);
    facts.timer1=state.timers[1]>0;facts.timer6=state.timers[6]>0;
    facts.jigsaw3=(state.jigsawMask&(1u<<3))!=0;
    facts.hasEffect101=state.hasEffect101;facts.effect101=state.effect101;
    // This profile has rogueShooting=false and no Travel data. The source212
    // predicate is isMindControlled, not existence alone.
    Zombie* other=nullptr;
    while(p->mBoard->mZombies.IterateNext(other))
        if(!other->mDead&&other->mMindControlled)
            if(const auto* source=GetNativeSourceZombieData(other);source&&source->kind==212)
            {facts.aura212=true;break;}
    // CaltropNut.GetDamage first halves for exactsamecell kind1372, then
    // delegates to Plant.GetDamage. No HP/team/layer/disabled filter isadded.
    if(FusionUsesSource41Plant(data->kind)&&(data->kind==1048||data->kind==931))
    {
        bool present=false;Plant* otherPlant=nullptr;
        while(p->mBoard->IteratePlants(otherPlant))
        {
            const auto* otherData=GetNativePlantData(otherPlant);
            if(otherPlant->mDead||!otherPlant->mIsOnBoard||otherPlant->mPlantCol!=p->mPlantCol||
               otherPlant->mRow!=p->mRow||!otherData||otherData->kind!=1372)continue;
            present=true;break;
        }
        damage=SourceCaltropNutDamageInput41(damage,present);
    }
    if(const auto*d=GetNativePlantData(p);d&&d->kind==1266&&FusionUsesSource41Plant(1266)&&BoundPlantDamage41(p)){
        const float n=float(d->sourceAttributeCount41),factor=1.f-n/float(d->sourceAttributeCount41+10);
        const float scaled=float(damage)*factor;
        damage=!std::isfinite(scaled)||double(scaled)<-2147483648.||double(scaled)>=2147483648.?(std::numeric_limits<int>::min)():int(scaled);
    }
    damage=NativeSourcePortalNut945DamageInput41(p,damage);
    if(data->kind==1470&&FusionUsesSource41Plant(1470))damage=SourceWaterShield1470Damage41(damage,data->sourceAttributeCount41);
    if(data->kind==1349&&FusionUsesSource41Plant(1349))damage=SourcePuffPumpkinDamage41(damage,p->mPlantHealth,p->mPlantMaxHealth);
    int resolved=0;size_t used=0;
    bool skipBase=false;(void)GetNativeSourceSea960DamageInput41(p,damage,skipBase);
    if(skipBase)resolved=damage;else if(!TrySourcePlantGetDamage41(damage,facts,{},resolved,used))return false;
    if(IsNativeSourceLaserUmbrella937_41(p)){NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!ApplyNativeSourceLaser937GetDamage41(p,resolved))return true;NativePlant41Facts current;if(!TryReadNativePlant41(key,current))return true;p=key.board->mPlants.DataArrayTryToGet(key.fullUid);data=GetNativePlantData(p);state=data->sourceDamage41;}
    // Overflow-indefinite is represented by the pure arithmetic contract;
    // an invalid negative shield is never committed to native metadata.
    if(resolved<1){SaveNativeSourceMelonNutDamage41(p,0);return true;}
    const int absorbed=(std::min)(state.shield,resolved);
    state.shield-=absorbed;damage=resolved-absorbed;
    if(state.undead&&SourcePlantDamage41Subtract(p->mPlantHealth,damage)<=0)
    {state.undead=false;damage=p->mPlantHealth-1;}
    state.lastTakeDamageTime=0;data->sourceDamage41=state;
    if(!NativeSourcePortalNut945ShieldDecreased41(p,absorbed))return true;
    SaveNativeSourceMelonNutDamage41(p,damage);
    if(damage>0)return false;
    p->mRecentlyEatenCountdown=50;NativePlantHealthChanged(p);return true;
}
}

namespace {
bool Frozen41Host(const GridItem* g) {
 return g&&g->mApp&&g->mApp->mBoard==g->mBoard&&!g->mApp->NetIsClient()&&!g->mNetGhost&&
   !g->mDead&&g->mGridItemType==GRIDITEM_FUSION_FREEZED&&NativeSourcePlantDamage41WorldSupported(g->mBoard);
}
}
bool CanFreezeNativeSourcePlant41(const Plant* p,bool fire) {
 const auto*d=GetNativePlantData(p);uint32_t tags=0;
 if(!d||!BoundPlantDamage41(p)||(d->kind>=4000&&d->kind<5000)||(fire&&d->kind==1151)||!TryGetNativeSourcePlantTags41(p,tags))return false;
 const uint32_t blocked=(1u<<0)|(1u<<14)|(1u<<4)|(1u<<15)|(1u<<2)|(1u<<(fire?18:3));
 return !(tags&blocked);
}
bool AddNativeSourcePlantCryo41(Plant* p,int amount) {
 if(!p||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||p->mDead||!p->mIsOnBoard||amount<0)return false;
 auto*d=GetNativePlantData(p);if(!d||d->instanceToken!=p->mBoard->mPlants.DataArrayGetID(p)||d->sourceCryo41<0||d->sourceCryo41>=100)return false;
 const int64_t next=int64_t(d->sourceCryo41)+amount;d->sourceCryo41=next>=100?0:int32_t(next);
 if(next>=100)FreezeNativeSourcePlant41(p,false);return true;
}
bool HasNativeFrozenPlant41(const Board* b,int col,int row) {
 if(!b||!IsNativeFusionBoard(b))return false;GridItem* g=nullptr;
 while(const_cast<Board*>(b)->mGridItems.IterateNext(g))if(!g->mDead&&g->mGridItemType==GRIDITEM_FUSION_FREEZED&&g->mGridX==col&&g->mGridY==row)return true;
 return false;
}
GridItem* CreateNativeSourceFrozenPlant41(Board* b,int col,int row,uint16_t kind,bool fire) {
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourcePlantDamage41WorldSupported(b)||
   !b->IsValidGridCell(col,row)||!FusionFindPlant(kind)||b->mGridItems.mSize>=b->mGridItems.mMaxSize)return nullptr;
 uint32_t frozenOrder=0;GridItem*prior=nullptr;while(b->IterateGridItems(prior))if(!prior->mDead&&prior->mGridItemType==GRIDITEM_FUSION_FREEZED)frozenOrder=(std::max)(frozenOrder,prior->mFusionFrozen41.birthOrder);
 if(frozenOrder==UINT32_MAX)return nullptr; // Finite wire domain; never wrap or reorder surviving source entries.
 auto*g=b->mGridItems.DataArrayAlloc();if(!g)return nullptr;
 g->mBoard=b;g->mApp=b->mApp;g->mGridItemType=GRIDITEM_FUSION_FREEZED;g->mGridItemState=GRIDITEM_STATE_NORMAL;
 g->mGridX=col;g->mGridY=row;g->mPosX=float(b->GetCellCenterX(col,row));g->mPosY=float(b->GridToPixelY(col,row)+50);
 g->mRenderOrder=Board::MakeRenderOrder(RENDER_LAYER_PLANT,row,0);g->mNetId=b->NetAllocId();
 g->mFusionFrozen41={};auto& f=g->mFusionFrozen41;f.kind=kind;f.birthOrder=frozenOrder+1;f.fired=fire;f.team=fire?1:0;f.fireCount=fire?25:0;
 if(fire){Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead){const auto*d=GetNativeSourceZombieData(z);if(d&&d->kind==259){
   // Source uses the first259's Int64 maximum health, not its level.
   f.fireCount=(int(std::pow(float(z->mBodyMaxHealth),.33000001311302185f))+50)*5;break;
 }}}
 return g;
}
GridItem* FreezeNativeSourcePlant41(Plant* p,bool fire) {
 if(!CanFreezeNativeSourcePlant41(p,fire)||p->mBoard->mGridItems.mSize>=p->mBoard->mGridItems.mMaxSize)return nullptr;
 const auto d=*GetNativePlantData(p);Board*b=p->mBoard;LawnApp*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);
 const int col=p->mPlantCol,row=p->mRow,health=p->mPlantHealth,shield=d.sourceDamage41.shield,count=d.sourceAttributeCount41;
 float rootX=0,rootY=0;if(!GetNativeSourcePlantNodePoint(p,"",rootX,rootY))return nullptr;
 p->Die(9);if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return nullptr;
 auto*g=CreateNativeSourceFrozenPlant41(b,col,row,d.kind,fire);if(!g)return nullptr;
 g->mPosX=rootX;g->mPosY=rootY;auto&f=g->mFusionFrozen41;f.saved=true;f.savedHealth=health;f.savedShield=shield;f.savedCount=count;f.savedStage=d.sourcePlantStage41;f.savedStarUp=d.sourceStarUp41;
 f.owner=d.owner;f.packet=d.packetId;f.randomOrigin=d.randomOrigin;f.firstParent=d.firstParent;f.secondParent=d.secondParent;
 return g;
}
bool ThawNativeFrozenPlant41(GridItem* g,uint8_t team) {
 if(!Frozen41Host(g)||team>1||g->mFusionFrozen41.set)return false;
 auto&f=g->mFusionFrozen41;f.set=true;const auto saved=f;Board*b=g->mBoard;if(saved.deathTeam==0)AddNativeSourceStarMissionCount41(b,61);const int col=g->mGridX,row=g->mGridY;const float x=g->mPosX;
 if(NativeFrozenPlant41Bamboo(saved.kind))team=0;
 Plant*p=nullptr;while(b->IteratePlants(p))if(!p->mDead){const auto*d=GetNativePlantData(p);if(d&&(d->kind==1234||d->kind==5004)&&std::abs(p->mPlantCol-col)<=1&&std::abs(p->mRow-row)<=1){team=0;break;}}
 g->GridItemDie();
 if(team){NativeSourceZombieSpawnRequest request;request.kind=saved.fired?73:(Sexy::Rand(4)==0?85:55);request.row=row;request.positioned=true;request.shadowX=x;return SpawnNativeSourceZombie(b,request)!=nullptr;}
 NativePlantData data;data.kind=saved.kind;data.owner=saved.owner;data.packetId=saved.packet;data.randomOrigin=saved.randomOrigin;
 p=TrySpawnNativeFusionPlant(b,col,row,data);if(!p)return false;
 if(saved.saved){p->mPlantHealth=saved.savedHealth;if(auto*d=GetNativePlantData(p)){d->sourceDamage41.shield=saved.savedShield;d->sourceAttributeCount41=saved.savedCount;d->sourcePlantStage41=saved.savedStage;d->sourceStarUp41=saved.savedStarUp;d->firstParent=saved.firstParent;d->secondParent=saved.secondParent;}NativePlantHealthChanged(p);}
 return true;
}
bool NativeSourceFrozenPlant41CircleHit(const GridItem*g,float x,float y,float radius,bool&hit) {
 if(!Frozen41Host(g)||!std::isfinite(x+y+radius)||radius<0)return false;
 // Same actual FreezedPlant root BoxCollider used by the projectile receiver.
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(g->mBoard));
 const float cx=(g->mPosX-x)/px+.0006259203f,cy=(g->mPosY-y)/py-.51460497f;
 const float w=1.0536288f,h=1.2320547f;
 const std::array<MiasmaPoint41,4> box={{{cx-w*.5f,cy-h*.5f},{cx+w*.5f,cy-h*.5f},{cx+w*.5f,cy+h*.5f},{cx-w*.5f,cy+h*.5f}}};
 return TryMiasmaCirclePolygon41(0,0,radius,box,hit);
}
bool DamageNativeFrozenPlant41(GridItem* g,int raw,bool hostile) {
 if(!Frozen41Host(g)||(g->mFusionFrozen41.fired&&!hostile))return false;
 auto&f=g->mFusionFrozen41;f.deathTeam=hostile?1:0;f.flash=.2f;f.health-=float(raw);
 if(f.health<=0)ThawNativeFrozenPlant41(g,f.deathTeam);return true;
}
bool HitNativeFrozenPlant41(GridItem* g,Projectile* p) {
 if(!Frozen41Host(g)||!p||p->mDead||p->mBoard!=g->mBoard)return false;
 NativeProjectileData d;if(!CaptureNativeProjectileSource41(p,d)||!d.sourceRevision41)return false;
 auto&f=g->mFusionFrozen41;f.deathTeam=d.isZombieBullet?1:0;
 if(f.fired){LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(59+Sexy::Rand(2)),.5f,1.f);p->Die();--f.fireCount;f.flash=.2f;if(f.fireCount<=0)ThawNativeFrozenPlant41(g,f.deathTeam);return true;}
 // Base Bullet.HitBlock invokes its virtual Die. Area and piercing overrides
 // enter through their own source callback rather than native splash damage.
 p->Die();return DamageNativeFrozenPlant41(g,d.damage,d.isZombieBullet);
}
bool CheckNativeFrozenPlant41Collision(Projectile* p) {
 const auto*d=GetNativeProjectileData(p);if(!p||p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!d||!d->sourceRevision41)return false;
 const auto way=d->sourceMovingWay41;
 const bool sameRow=way==0||way==1||way==2||way==6||way==7||way==10||way==15;
 const bool npcCherryThrow=way==8&&IsNativeSourceNpcCherryClass41(p);
 if(!sameRow&&!npcCherryThrow&&way!=5&&way!=16)return false;
 FusionAnimationBoxCollider303 box;if(!GetNativeSourceProjectileBox41(p,box)||!box.enabled||!box.nodeActive)return false;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
 std::array<MiasmaPoint41,4> bullet;
 for(unsigned i=0;i<4;++i)bullet[i]={p->mPosX+20+box.corners[i][0]*px,p->mPosY+p->mPosZ+20-box.corners[i][1]*py};
 GridItem*g=nullptr;while(p->mBoard->IterateGridItems(g))if(!g->mDead&&g->mGridItemType==GRIDITEM_FUSION_FREEZED&&(!(sameRow||npcCherryThrow)||g->mGridY==p->mRow)){
  const float x=g->mPosX+.0006259203f*px,y=g->mPosY-.51460497f*py,w=1.0536288f*px,h=1.2320547f*py;
  const std::array<MiasmaPoint41,4> ice={{{x-w*.5f,y-h*.5f},{x+w*.5f,y-h*.5f},{x+w*.5f,y+h*.5f},{x-w*.5f,y+h*.5f}}};
  if(SourceMine41PolygonsTouch(bullet,ice))return HitNativeFrozenPlant41(g,p);
 }
 return false;
}
void UpdateNativeFrozenPlant41(GridItem* g) {
 if(!Frozen41Host(g)||g->mBoard->mPaused||g->mApp->mGameScene!=SCENE_PLAYING)return;
 g->mFusionFrozen41.flash=(std::max)(0.f,g->mFusionFrozen41.flash-.02f);
}

bool ApplyNativeSourcePlantRealDamage41(Plant*p,int raw)
{
 if(!BoundPlantDamage41(p))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 // RealTakeDamage's Event14(real=true) precedes its HP subtraction. A
 // subscriber may synchronously retire this object or replace the Board.
 NativeSourcePlantHealthEvent41(p,raw,false,true);p=ResolveNativeAttributePlant41(key);if(!p)return true;
 p->mPlantHealth=SourcePlantDamage41Subtract(p->mPlantHealth,raw);
 NativePlantHealthChanged(p);p=ResolveNativeAttributePlant41(key);if(!p)return true;
 GetNativePlantData(p)->sourceDamage41.lastTakeDamageTime=0;
 if(p->mPlantHealth<=0&&!TryNativeSourcePlantFatalHealthRescue41(p))p->Die(0);return true;
}
bool CanAddNativeSourcePlantFragile101_41(const Plant*p)
{
 const auto*d=GetNativePlantData(p);return BoundPlantDamage41(p)&&d&&FusionUsesSource41Plant(d->kind)&&
  std::isfinite(d->sourceDamage41.effect101)&&std::isfinite(d->sourceDamage41.effect101+.03f);
}
bool AddNativeSourcePlantFragile101_41(Plant*p)
{
 if(!CanAddNativeSourcePlantFragile101_41(p))return false;auto&s=GetNativePlantData(p)->sourceDamage41;
 // BombCherry's threshold chooses the increment; the effect constructor
 // itself adds values and preserves max(new duration, prior duration).
 const float increment=s.hasEffect101&&s.effect101>=3.f?0.f:.03f;
 s.effect101=(s.hasEffect101?s.effect101:0.f)+increment;s.hasEffect101=true;
 s.fragileRemaining101=(std::max)(15.f,s.fragileRemaining101);return true;
}
bool GrantNativeSourceIronCurtain41(Plant*p,float seconds)
{if(!BoundPlantDamage41(p)||!std::isfinite(seconds)||seconds<0)return false;auto&timer=GetNativePlantData(p)->sourceDamage41.timers[3];timer=(std::max)(timer,seconds);return true;}

bool CanSetNativeSourcePlantTimer41(const Plant* p,uint8_t slot)
{return (slot<2||slot==3||slot==7)&&BoundPlantDamage41(p);}
bool SetNativeSourcePlantTimer41(Plant* p,uint8_t slot,float seconds)
{
    if((slot>=2&&slot!=3&&slot!=7)||!std::isfinite(seconds)||seconds<0||!p||!p->mApp||!p->mBoard||p->mApp->mBoard!=p->mBoard||
       p->mApp->NetIsClient()||p->mNetGhost||p->mDead||!p->mIsOnBoard||!IsNativeFusionBoard(p->mBoard))return false;
    auto* d=GetNativePlantData(p);
    if(!d||d->instanceToken!=p->mBoard->mPlants.DataArrayGetID(p)||!d->sourceDamage41.ready||!NativePlantSourceDamage41Valid(*d))return false;
    d->sourceDamage41.timers[slot]=seconds;return true;
}
bool NativeSourcePlantInsteadAllowed41(const Plant* p)
{
    const auto*d=GetNativePlantData(p);
    // Plant.Instead's first operation returns false while its real timer7 is
    // positive. Derived GetDamage/TakeDamage callbacks remain independent.
    return !(d&&(d->kind==946||d->kind==1173)&&FusionUsesSource41Plant(d->kind))&&(!d||!d->sourceDamage41.ready||d->sourceDamage41.timers[7]<=0);
}
namespace {
bool RedirectNativeSourceGlobalProtector41(Plant*p,int raw)
{
 if(!BoundPlantDamage41(p)||!NativeSourcePlantInsteadAllowed41(p))return false;
 const auto*d=GetNativePlantData(p);const auto*profile=FindSourceSetPlantProfile41(d->kind);
 // Plant.Instead's actual early TorchPlants return precedes all protectors.
 // No Travel26 upgrade is enabled by the ordinary source world profile.
 if(!profile||(profile->categories&(1u<<6)))return false;
 std::vector<NativePlant41Key> order;
 if(!CaptureNativeSourcePlantListOrder41(p->mBoard,order,false))return true;
 // Actual <Instead>b__134_0 selects the first1173 OR310 in Board.PlantList.
 // It does not filter by proximity, current HP, animator speed, or team.
 for(const auto&key:order)if(key.kind==1173||key.kind==310){
  auto*target=ResolveNativeAttributePlant41(key);if(!target)return true;
  ApplyNativeSourcePlantDamage(target,raw,0);
  if((target=ResolveNativeAttributePlant41(key)))target->mEatenFlashCountdown=20;
  return true;
 }
 return false;
}
}
bool NativeSourcePlantRecoveryAllowed41(const Plant* p)
{
    const auto* d=GetNativePlantData(p);
    return !(d&&d->kind==228&&FusionUsesSource41Plant(228))&&(!d||!d->sourceDamage41.ready||d->sourceDamage41.timers[0]<=0);
}
bool HasNativeSourcePlantCurse41(const Plant* p)
{const auto* d=GetNativePlantData(p);return d&&d->sourceCurseValue41>0;}
bool SetNativeSourcePlantCurse41(Plant* p,float value,bool fixedValue)
{
    if(!p||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||p->mDead||!p->mIsOnBoard||
       !NativeSourcePlantDamage41WorldSupported(p->mBoard)||!std::isfinite(value)||value<0)return false;
    auto* d=GetNativePlantData(p);if(!d||d->instanceToken!=p->mBoard->mPlants.DataArrayGetID(p))return false;
    float amount=value;
    if(!fixedValue)
    {
        // Actual400B60 uses unchecked I32 sum /2, then MultiplyPercentB168E0
        // truncates(float(mean)*value*.01f); ordinary source clamps to >=1.
        const uint32_t sum=uint32_t(p->mPlantMaxHealth)+uint32_t(p->mPlantHealth);
        const int64_t signedSum=(sum&0x80000000u)?int64_t(sum)-0x100000000LL:int64_t(sum);
        const float percent=float(signedSum/2)*value*.01f;
        if(!std::isfinite(percent)||double(percent)>2147483647.0||double(percent)<-2147483648.0)return false;
        amount=float((std::max)(1,int(percent)));
    }
    const float next=d->sourceCurseValue41+amount;if(!std::isfinite(next))return false;
    d->sourceCurseValue41=next;return true;
}
bool ExplodeNativeSourcePlantCurse41(Plant*p)
{
 if(!BoundPlantDamage41(p))return false;const auto*d=GetNativePlantData(p);if(!d||d->sourceCurseValue41<=0)return true;
 const float value=d->sourceCurseValue41;if(!std::isfinite(value)||double(value)>INT_MAX||double(value)<INT_MIN)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!ApplyNativeSourcePlantRealDamage41(p,int(value)))return false;
 if((p=ResolveNativeAttributePlant41(key)))GetNativePlantData(p)->sourceCurseValue41=0;return true;
}
bool UpdateNativeSourcePlantCurse41(Plant* p)
{
    if(!p||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||p->mDead||
       !p->mIsOnBoard||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return false;
    auto* d=GetNativePlantData(p);if(!d||d->sourceCurseValue41<=0)return false;
    // Actual400790 checks the old value BEFORE its per-frame increment.
    // Actual virtual Die0 retains native plant reactions/component removal.
    if(p->mPlantHealth<=0||d->sourceCurseValue41/float(p->mPlantHealth)>=1.f)
    {d->sourceCurseValue41=0;p->Die(0);return true;}
    bool ladder=false;GridItem* item=nullptr;
    while(p->mBoard->mGridItems.IterateNext(item))
        if(!item->mDead&&item->mGridItemType==GRIDITEM_LADDER&&item->mFusionCurseLadder41&&
           item->mGridX==p->mPlantCol&&item->mGridY==p->mRow){ladder=true;break;}
    // Actual400A80 is GridLadder.isCurse in this cell; not a grave/plant-tag.
    // PE182A9CB94=100. Ordinary ladder is1 value/sec; cursed ladder100/sec.
    d->sourceCurseValue41+=.01f*(ladder?100.f:1.f);
    if(p->mPlantHealth==p->mPlantMaxHealth)
    {--p->mPlantHealth;NativePlantHealthChanged(p,1,false,true);} // Real HP write, not tint.
    return false;
}
bool NativeSourcePlantFlashSkillReady41(const Plant*p)
{
 const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourcePlantDamage41StateValid(d->sourceDamage41)&&d->sourceDamage41.flashCountDown<=0;
}
bool SetNativeSourcePlantFlashCountDown41(Plant*p,float seconds)
{
 const auto*d=GetNativePlantData(p);
 if(!p||!d||!FusionUsesSource41Plant(d->kind)||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||p->mDead||
    !NativeSourcePlantDamage41WorldSupported(p->mBoard)||!std::isfinite(seconds)||seconds<0||!SourcePlantDamage41StateValid(d->sourceDamage41))return false;
 GetNativePlantData(p)->sourceDamage41.flashCountDown=seconds;
 // The native integer is a presentation projection only. Never read it for
 // the source FlashCountDown gate or overwrite the separate flashTime state.
 const double ticks=std::ceil(double(seconds)*100.);
 const int visual=ticks>double((std::numeric_limits<int>::max)())?(std::numeric_limits<int>::max)():int(ticks);
 p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,visual);return true;
}
void UpdateNativeSourcePlantFlash41(Plant*p)
{
 const auto*d=GetNativePlantData(p);
 if(!p||!d||!FusionUsesSource41Plant(d->kind)||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||p->mDead||
    !p->mIsOnBoard||p->mPlantHealth<=0||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING||(p->mBoard->mMainCounter&1)||
    !NativeSourcePlantDamage41WorldSupported(p->mBoard))return;
 SourcePlantDamage41State next;if(!TryStepSourcePlantFlash41(d->sourceDamage41,.02f,next))return;
 GetNativePlantData(p)->sourceDamage41=next;
 if(next.flashCountDown>0){const double ticks=std::ceil(double(next.flashCountDown)*100.);
  const int visual=ticks>double((std::numeric_limits<int>::max)())?(std::numeric_limits<int>::max)():int(ticks);
  p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,visual);}
}
void UpdateNativePlantDamage41Timers(Plant* p)
{
    if(!BoundPlantDamage41(p)||p->mPlantHealth<=0)return;
    auto* data=GetNativePlantData(p);SourcePlantDamage41State next;bool expired=false;
    if(TryStepSourcePlantTimers41(data->sourceDamage41,.01f,next,expired))
        data->sourceDamage41=next;
    if(data->sourceDamage41.hasEffect101&&data->sourceDamage41.fragileRemaining101>0){
        auto&s=data->sourceDamage41;s.fragileRemaining101-=.01f;
        if(s.fragileRemaining101<=0){s.fragileRemaining101=0;s.effect101=0;s.hasEffect101=false;}
    }
    // A timed-effect writer also binds its renderer. Ordinary source births
    // have all eight timers zero, including IronCurtain's tint timer.
}
bool NativeSourcePlantColliderEnabled(const Plant* p)
{
    if(IsNativeRollingActor269(p))return p&&!p->mDead&&p->mIsOnBoard;
    const auto* data=GetNativePlantData(p);
    if(!data||p->mDead||p->mSquished||!p->mIsOnBoard||p->mPlantHealth<=0)return false;
    if(data->kind==4000&&FusionUsesSource41Plant(4000)&&data->sourcePlantwalker41.dying)return false;
    if(IsNativeSourcePuffSquash1370_41(p)&&data->sourcePuffSquash1370_41.ready&&!data->sourcePuffSquash1370_41.colliderEnabled)return false;
    if(NativeSourceSquashRemainderInvincible41(p))return false;
    if(IsNativeSourceSquashTail4_41(p)&&data->sourceSquashTail4_41.invincible)return false;
    if(data->kind==250&&FusionUsesSource41Plant(250))return false; // Own prefab has no Collider2D.
    if(data->kind==367&&FusionUsesSource41Plant(367)&&!NativeSourceTowerNut367ColliderEnabled41(p))return false;
    if(FusionLily267PlantKind(data->kind))return !NativeLily267Covered(p);
    if(data->kind==1473&&FusionUsesSource41Plant(1473)){bool enabled=false;return QueryNativeSourceSniperLilyCollider41(p,enabled)&&enabled;}
    const auto* profile=FindFusionDefenderProfile(data->kind);
    if(!profile||profile->layer!=FusionDefenderLayer::Under)return true;
    Plant* other=nullptr;
    while(p->mBoard->mPlants.IterateNext(other))
    {
        const auto* d=GetNativePlantData(other);
        if(other==p||other->mDead||!other->mIsOnBoard||other->mPlantHealth<=0||!d||other->mRow!=p->mRow)continue;
        if(other->mPlantCol==p->mPlantCol)
        {
            const auto* layer=FindFusionDefenderProfile(d->kind);
            if(!FusionLily267PlantKind(d->kind)&&!IsFusionSourceFlyingKind(d->kind)&&
                (!layer||layer->layer!=FusionDefenderLayer::Under))return false;
        }
        if(other->mPlantCol==p->mPlantCol-1&&FusionLily267DoubleBoxKind(d->kind))return false;
    }
    return true;
}
float GetNativeSourceAttackSpeedFactor41(const Plant* p)
{
    const auto* d=GetNativePlantData(p);if(!d||!FusionUsesSource41Plant(d->kind)||d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound)return 1.f;
    return (std::max)(0.f,1.f+d->sourceAttack41.speedAdder+(d->kind==1497?d->sourceShooterGroup41.selfSpeed:0.f));
}
float GetNativeSourceAttributeSpeedFactor41(const Plant* p)
{
    const auto* d=GetNativePlantData(p);if(!d||!FusionUsesSource41Plant(d->kind)||d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound)return 1.f;
    return (std::max)(0.f,d->sourceAttack41.attributeSpeed);
}
int AdvanceNativeSourceAttackCounter41(Plant* p)
{
    auto* d=GetNativePlantData(p);
    if(!d||!FusionUsesSource41Plant(d->kind))return --p->mLaunchCounter;
    const float whole=d->sourceAttackTickFraction41+GetNativeSourceAttackSpeedFactor41(p);
    const int ticks=int(whole);d->sourceAttackTickFraction41=whole-float(ticks);
    p->mLaunchCounter-=ticks;return p->mLaunchCounter;
}
bool SetNativeSourcePlantWet41(Plant* p,float seconds)
{
    if(!BoundPlantDamage41(p)||!std::isfinite(seconds)||seconds<=0||seconds>5||p->mBoard->mPaused)return false;
    auto*d=GetNativePlantData(p);
    if(d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound&&
       !InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
    d=GetNativePlantData(p);auto next=d->sourceAttack41;
    if(d->sourceWetContribution41&&!TryAddSourcePlantSpeed41(next,-d->sourceWetContribution41))return false;
    float contribution=-.25f;
    Zombie* z=nullptr;while(p->mBoard->IterateZombies(z)){
        const auto*n=GetNativeSourceZombieData(z);if(!z->mDead&&n&&n->kind==218){contribution-=.25f;break;}
    }
    Projectile* q=nullptr;while(p->mBoard->IterateProjectiles(q)){
        const auto*o=GetNativeSourceObstacle313(q);
        if(!q->mDead&&o&&o->kind==FusionSourceObstacle313Kind::DrownWeapon&&(o->variant&Drown343Big)){
            contribution-=.25f;break;
        }
    }
    if(!TryAddSourcePlantSpeed41(next,contribution))return false;
    d->sourceAttack41=std::move(next);d->sourceWetContribution41=contribution;d->sourceWetRemaining41=seconds;
    return true;
}
void UpdateNativeSourcePlantWet41(Plant* p)
{
    auto*d=GetNativePlantData(p);if(!d||!d->sourceWetRemaining41||!BoundPlantDamage41(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return;
    d->sourceWetRemaining41-=.01f;
    if(d->sourceWetRemaining41<=0){
        auto next=d->sourceAttack41;
        if(TryAddSourcePlantSpeed41(next,-d->sourceWetContribution41)){
            d->sourceAttack41=std::move(next);d->sourceWetRemaining41=0;d->sourceWetContribution41=0;
        }else d->sourceWetRemaining41=.01f;
    }
}
namespace {thread_local unsigned sourceNutDamageBaseDepth41=0;}
bool AdjustNativeSourcePlantDamage(Plant* p,int& damage,int sourceType)
{
    if(!sourceNutDamageBaseDepth41&&TryNativeSourceCursePumpkin3502Damage41(p,damage,sourceType))return true;
    if(!sourceNutDamageBaseDepth41&&TryNativeSourceVisualPlantDamage41(p,damage,sourceType))return true;
    if(!sourceNutDamageBaseDepth41&&TryNativeSourceUltimateGloom910Damage41(p,damage,sourceType))return true;
    if(!sourceNutDamageBaseDepth41&&TryNativeSourceUltimateBamboo980Damage41(p,damage,sourceType))return true;
    if(!sourceNutDamageBaseDepth41)if(const auto*d=GetNativePlantData(p);d&&d->kind==951&&FusionUsesSource41Plant(951))damage=(std::min)(damage,8000); // Actual594540 self maker/report-1/fixfalse; incoming DamageType is retained.
    if(!sourceNutDamageBaseDepth41)if(const auto*d=GetNativePlantData(p);d&&d->kind==33&&FusionUsesSource41Plant(33)&&BoundPlantDamage41(p)){
        // Actual Shulkflower.TakeDamage: raw positive amount only; no base HP debit.
        if(damage>0)AddNativeSourceStarMissionCount41(p->mBoard,63,damage);return true;
    }
    if(!sourceNutDamageBaseDepth41)if(const auto*d=GetNativePlantData(p);d&&SourceCornFume41Kind(d->kind)&&FusionUsesSource41Plant(d->kind)){
        (void)ActivateNativeSourceCornFume41(p); // Own TakeDamage calls virtual OnClicked(null) before explicit Plant.TakeDamage.
    }
    if(!sourceNutDamageBaseDepth41)if(const auto*d=GetNativePlantData(p);d&&d->kind==1372&&FusionUsesSource41Plant(1372)&&d->sourceAttribute41.remaining>0)return true; // Actual inherited Pot.TakeDamage.
    if(!sourceNutDamageBaseDepth41&&NativeSourcePuffChomper1459Started41(p))return true; // Own TakeDamage615CD0 after permanent startJump.
    if(!sourceNutDamageBaseDepth41&&NativeSourceUltimateCactusStopped41(p))return true;
    if(!sourceNutDamageBaseDepth41&&NativeSourceShield43Guarding41(p))damage=SourceShield43IncomingDamage41(damage);
    // ZombieEndoFlame.TakeDamage5D17F0 directly subtracts unchecked I32 raw.
    if(const auto*d=GetNativePlantData(p);d&&d->kind==228&&FusionUsesSource41Plant(228)&&BoundPlantDamage41(p)){p->mPlantHealth=SourcePlantDamage41Subtract(p->mPlantHealth,damage);return true;}
    if(!sourceNutDamageBaseDepth41)if(auto*d=GetNativePlantData(p);d&&d->kind==1467&&FusionUsesSource41Plant(1467)&&BoundPlantDamage41(p)&&d->sourceAttributeCount41>0){
        --d->sourceAttributeCount41;damage=SourceSwordShield1467Damage41(damage);
    }
    if(!sourceNutDamageBaseDepth41&&TryNativeSourceTowerNutDamage41(p,damage,sourceType))return true;
    // HypnoPumpkin's override runs before Plant.TakeDamage's IronCurtain/limit.
    if(PrefixNativeSourceHypnoPumpkinDamage41(p,damage))return true;
    if(const auto*d=GetNativePlantData(p);d&&FusionUsesSource41Plant(d->kind)&&(d->kind==901||d->kind==1005||d->kind==3000)&&sourceType==15)return true;
    if(!sourceNutDamageBaseDepth41)if(const auto*d=GetNativePlantData(p);d&&FusionUsesSource41Plant(d->kind)&&(d->kind==1004||d->kind==1295||d->kind==1312)){
        NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
        ApplyNativeSourcePlantBaseDamage41(p,damage,sourceType);
        if((p=ResolveNativeAttributePlant41(key)))NativeSourceShooter33HealthChanged41(p);
        return true;
    }
    if(!sourceNutDamageBaseDepth41)if(const auto*d=GetNativePlantData(p);d&&d->kind==970&&FusionUsesSource41Plant(970))return true; // Actual virtual TakeDamage RET; explicit base calls remain real.
    if(!sourceNutDamageBaseDepth41)if(const auto*d=GetNativePlantData(p);d&&d->kind==1257&&FusionUsesSource41Plant(1257)){
        ApplyNativeSourcePlantDamage(p,damage,sourceType);return true;
    }
    if(const auto*d=GetNativePlantData(p);d&&d->kind==1236&&FusionUsesSource41Plant(1236)&&(sourceType==15||sourceType==16||sourceType==18))return true;
    if(const auto*d=GetNativePlantData(p);d&&d->kind==308&&FusionUsesSource41Plant(308))return true; // Source BedRockTallNut.TakeDamage is RET, including fix=true.
    if(const auto*d=GetNativePlantData(p);d&&FusionUsesSource41Plant(d->kind)&&SourceCherryRunner41Kind(d->kind))return true; // Actual CherryJalapeno.TakeDamage RET.
    if(!sourceNutDamageBaseDepth41)PrefixNativeSourceUmbrellaFumeDamage41(p,damage);
    if(NativeSourceSquashRemainderInvincible41(p)||SourceIronCurtain41(p))return true;
    if(IsNativeSourceGatlingRage41(p)&&NativeShooterBatchInvulnerable(p))return true;
    if(const auto*d=GetNativePlantData(p);d&&d->kind==1310&&FusionUsesSource41Plant(1310)&&d->sourceScaredyNutNear41)damage/=2;
    // Actual Plant.TakeDamage slot70 clamps the incoming value before
    // virtual GetDamage/Instead/shield. Derived TakeDamage prefixes ran above.
    int limit=0;if(BoundPlantDamage41(p)&&TryGetNativeSourceLimitDamage41(p,limit))damage=(std::min)(damage,limit);
    if(NativeBamboo41UsesOwnDamage(p))return !BoundPlantDamage41(p)||FinishPlantDamage41(p,damage);
    if(ApplyNativeRollingActor269Damage(p,damage,sourceType)||NativeRemaining269Invulnerable(p))return true;
    if(!p||p->mDead||!p->mIsOnBoard||p->mPlantHealth<=0||p->mNetGhost||
        !GetNativePlantData(p)||!CanApplyNativeFusionGameplay(p->mBoard)||(damage<=0&&!BoundPlantDamage41(p)))return false;
    if(GetNativePlantData(p)->sourceDamage41.ready&&!NativeSourcePlantDamage41WorldSupported(p->mBoard))
    {
        // Ready source actors must not silently fall back to the legacy debit
        // if a later world modifier invalidates their explicit environment.
        if(auto* context=GetNativeContext(p->mBoard);context&&!context->sourcePlantDamageWorldRefused41)
        {
            context->sourcePlantDamageWorldRefused41=true;
            LawnNet::NetTrace("Fusion source41 Plant damage refused: unresolved world modifiers epoch=%u",context->epoch);
        }
        return true;
    }
    if(const auto*d=GetNativePlantData(p);d&&(d->kind==1349||d->kind==946||d->kind==1173)&&FusionUsesSource41Plant(d->kind))return FinishPlantDamage41(p,damage); // Own Instead405280 is false.
    if(NativeStar269Invulnerable(p)||TryHandleNativeDoom269Damage(p,damage,sourceType))return true;
    if(AdjustNativeCompanions269Damage(p,damage,sourceType))return true;
    AdjustNativeLaser269Damage(p,damage);if(damage<=0&&!BoundPlantDamage41(p))return true;
    if(NativeLily267Covered(p))return true;
    int capped=damage;
    if(TryCapNativeChomper268IncomingDamage(p,damage,capped))damage=capped;
    if(IsNativeSourceApple223_41(p))return InsteadNativeSourceApple223_41(p,damage)||FinishPlantDamage41(p,damage);
    // Source MachineNut.Instead is false: it cannot recurse into protectors.
    if(const auto*d=GetNativePlantData(p);d&&d->kind==1129&&FusionUsesSource41Plant(1129))return FinishPlantDamage41(p,damage);
    if(CapNativeRemaining269Damage(p,damage)||CapNativeMachine268Damage(p,damage))return FinishPlantDamage41(p,damage);
    if(RedirectNativeTravelUltimate370Damage(p,damage,sourceType))return true;
    if(TryNativeSourceSea960Instead41(p,damage))return true;
    if(TryHandleNativeDefender267Damage(p,damage,sourceType))return true;
    // UltimateTallNut.Instead405280 is false; shared type17 goes directly
    // through its actual GetDamage/shield/body continuation.
    if(const auto* d=GetNativePlantData(p);d&&FusionUsesSource41Plant(d->kind)&&(d->kind==913||d->kind==925||d->kind==1255||d->kind==310))
      return FinishPlantDamage41(p,damage);
    if(TryHandleNativeUmbrella267Damage(p,damage,sourceType))return true;
    if(TryRedirectNativeSourceSuperMachine1151Damage41(p,damage))return true;
    if(TryRedirectNativeMachine268Damage(p,damage))return true;
    if(RedirectNativeSourceGlobalProtector41(p,damage))return true;
    if(InsteadNativeSourceHypnoPumpkinDamage41(p,damage))return true;
    damage=NativeTravelUltimate370TurretIncoming(p,damage);
    return FinishPlantDamage41(p,damage);
}
bool TryNativeSourcePlantFatalHealthRescue41(Plant* p)
{
 const auto* d=GetNativePlantData(p);
 return p&&!p->mDead&&p->mPlantHealth<=0&&d&&FusionUsesSource41Plant(d->kind)&&(TryNativeSourceJalaPuffRescue41(p)||TryNativeSourceUltimateJalapenoRescue41(p));
}
static void ApplyNativeSourcePlantDamageCore41(Plant* p,int damage,int sourceType)
{
    // ZombieEndoFlame.TakeDamage5D17F0 subtracts raw and calls virtual
    // UpdateText26. It intentionally retains zero/negative HP and skips the
    // base damage limit, shields, Instead and death continuation.
    if(!sourceNutDamageBaseDepth41)if(const auto*d=GetNativePlantData(p);d&&d->kind==228&&FusionUsesSource41Plant(228)&&BoundPlantDamage41(p)){
        p->mPlantHealth=SourcePlantDamage41Subtract(p->mPlantHealth,damage);return;
    }
    if(ApplyNativeRollingActor269Damage(p,damage,sourceType)||NativeRemaining269Invulnerable(p))return;
    if(!p||p->mDead||!p->mIsOnBoard||p->mPlantHealth<=0||p->mNetGhost||
        !GetNativePlantData(p)||!CanApplyNativeFusionGameplay(p->mBoard)||(damage<=0&&!BoundPlantDamage41(p)))return;
    if(AdjustNativeSourcePlantDamage(p,damage,sourceType)||damage<=0)return;
    NativePlant41Key key;const bool bound=TryBindNativePlant41(p,key);
    const int before=p->mPlantHealth;
    p->mPlantHealth=BoundPlantDamage41(p)?SourcePlantDamage41Subtract(before,damage):(damage>=before?0:before-damage);
    p->mRecentlyEatenCountdown=50;
    NativePlantHealthChanged(p,damage,false,false);
    if(bound&&!(p=ResolveNativeAttributePlant41(key)))return;
    if(!sourceNutDamageBaseDepth41)NativeSourceUltimateChomper41AfterDamage(p);
    if(TryNativeSourcePlantFatalHealthRescue41(p))return;
    LawnNet::NetTrace("Fusion native source Plant damage id=%u type=%d input=%d hp=%d->%d tick=%d",
        p->mNetId,sourceType,damage,before,p->mPlantHealth,p->mBoard->mMainCounter);
    if(!p->mDead&&p->mPlantHealth<=0)p->Die();
}
void ApplyNativeSourcePlantBaseDamage41(Plant* p,int damage,int sourceType)
{
 ++sourceNutDamageBaseDepth41;ApplyNativeSourcePlantDamageCore41(p,damage,sourceType);--sourceNutDamageBaseDepth41;
}
void ApplyNativeSourcePlantDamage(Plant*p,int damage,int sourceType,Zombie*maker)
{
 if(TryNativeSourceCursePumpkin3502Damage41(p,damage,sourceType,maker))return;
 if(TryNativeSourceVisualPlantDamage41(p,damage,sourceType,maker))return;
 if(IsNativeSourceUltimateGloom910_41(p)){ApplyNativeSourcePlantDamage(p,damage,sourceType);return;} // Actual own virtual substitutes self before maker listeners.
 if(const auto*d=GetNativePlantData(p);d&&d->kind==980&&FusionUsesSource41Plant(980)){ApplyNativeSourcePlantDamage(p,damage,sourceType);return;} // Explicit self-maker override.
 if(const auto*d=GetNativePlantData(p);d&&d->kind==951&&FusionUsesSource41Plant(951)){ApplyNativeSourcePlantDamage(p,damage,sourceType);return;} // Own virtual replaces the external maker with self; no Zombie-maker callback.
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)){ApplyNativeSourcePlantDamage(p,damage,sourceType);return;}
 if(NativeSourceShield43Guarding41(p)){
  damage=SourceShield43IncomingDamage41(damage);
  if(!NativeSourceShield43Counter41(p,maker))return;
  if((p=ResolveNativeAttributePlant41(key)))ApplyNativeSourcePlantBaseDamage41(p,damage,sourceType);
  return;
 }
 if(!NativeSourcePlantwalker41DamageMaker(p,maker))return;
 if((p=ResolveNativeAttributePlant41(key)))ApplyNativeSourcePlantDamage(p,damage,sourceType);
}
void ApplyNativeSourcePlantDamage(Plant* p,int damage,int sourceType)
{
 if(const auto*d=GetNativePlantData(p);d&&SourceCornFume41Kind(d->kind)&&FusionUsesSource41Plant(d->kind)){
  NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;(void)ActivateNativeSourceCornFume41(p);
  if((p=ResolveNativeAttributePlant41(key)))ApplyNativeSourcePlantBaseDamage41(p,damage,sourceType);return;
 }
 if(SourceSnowBird4001Owned41(p)){
  NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
  GetNativePlantData(p)->sourceSnowBird4001Be41=true; // Own prefix runs even when inherited damage returns early.
  ApplyNativeSourcePlantDamageCore41(p,damage,sourceType);SourceSnowBird4001AfterDamage41(key);return;
 }
 if(TryNativeSourceElementWallNutDamage41(p,damage,sourceType))return;
 if(TryNativeSourceTemporalWallNutDamage41(p,damage,sourceType))return;
 if(TryNativeSourceWallNutWeaponDamage41(p,damage,sourceType))return;
 if(TryNativeSourceWallNutDamage41(p,damage,sourceType))return;
 // Own1407 TakeDamage calls ReplaceSprite after its inherited call, even
 // when invulnerability/IronCurtain returns early. Retain the full allocation.
 if(IsNativeSourceGatling41(p)&&GetNativePlantData(p)->kind==1407){
  NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
  ApplyNativeSourcePlantDamageCore41(p,damage,sourceType);
  const auto*c=key.app->mBoard==key.board?GetNativeContext(key.board):nullptr;
  if(c&&c->epoch==key.epoch&&c->lifetimeSerial==key.lifetimeSerial){
   auto*retained=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(retained);
   if(retained&&d&&d->kind==key.kind&&d->instanceToken==key.instanceToken)NativeSourceGatling41HealthChanged(retained);
  }return;
 }
 const auto*d=GetNativePlantData(p);
 if(!d||d->kind!=1257||!FusionUsesSource41Plant(1257)||!BoundPlantDamage41(p)){
    ApplyNativeSourcePlantDamageCore41(p,damage,sourceType);return;
 }
 Board*b=p->mBoard;LawnApp*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);
 const int row=p->mRow,order=p->mRenderOrder,raw=d->sourceAttack41.damage;float x=0,y=0;
 const bool shoot=GetNativeSourcePlantNodePoint(p,"Shoot",x,y);
 ++sourceNutDamageBaseDepth41;ApplyNativeSourcePlantDamageCore41(p,damage,sourceType);--sourceNutDamageBaseDepth41;
 if(shoot&&app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial)(void)EmitNativeSourceNutStars41(b,row,order,x,y,raw);
}

}
