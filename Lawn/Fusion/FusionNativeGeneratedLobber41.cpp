#include "FusionNativeUltimatePortalNut945_41.h"
#include "FusionNativeSourceProjectileMotion41.h"
#include "FusionSourceCabbageFume1369_41.h"
#include "FusionNativePeaPult41.h"
#include "FusionNativeUltimateMelon914_41.h"
#include "FusionSourceUltimateMelon914_41Rules.h"
#include "FusionNativeFireOcean41.h"
#include "FusionNativeKinematics41.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativeReactive41.h"
#include "FusionNativeLotusAloes1227_41.h"
#include "FusionNativeSummonPlants269.h"
#include "FusionNativeExtendedZombie313Bridge.h"
#include "FusionSourceWinterMelon41Rules.h"
#include "FusionSourceSquashResidue41Rules.h"
#include "FusionSourceLittleCabbage41Rules.h"
#include "FusionSourcePortalCornHole41Rules.h"
#include "FusionNativeWorldRemainder269.h"
#include "FusionNativeSourceClock313.h"
#include "../GridItem.h"
#include "FusionNativePortal41.h"
#include "FusionPlantKind41Rules.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativeShooterTiming.h"
#include "../Plant.h"
#include "FusionNativeMoney.h"
#include "FusionNativeGeneratedLobber41.h"
#include "FusionGeneratedLobber41Rules.h"
#include "FusionNative.h"
#include "FusionNativeLobber.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeVisual.h"
#include "FusionNativeZombies.h"
#include "FusionNativeEffects269.h"
#include "FusionNativeCold.h"
#include "FusionNativeButter.h"
#include "FusionNativePoison.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeFire.h"
#include "FusionNativeAction266.h"
#include "FusionRollingProjectileRules.h"
#include "FusionMiasmaCollision41.h"
#include "../Board.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../Net/NetPresentation.h"
#include "../Net/NetFusionOrdinary7Smoke.h"
#include "../../LawnApp.h"
#include <algorithm>
#include <vector>
#include <limits>

namespace LawnFusion {
namespace {
bool SourceGeneratedLobberClass41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return p&&d&&d->sourceRevision41&&FindGeneratedLobber41(d->kind)&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
}
bool IsNativeGeneratedLobber41(const Projectile* p)
{
 const auto* d=GetNativeProjectileData(p);
 return p&&d&&d->sourceRevision41&&(d->kind!=58||NativeSourceProjectilePhysicalMode41(*d)||(!d->specialType&&!d->sourceShootByZombie41&&!d->isZombieBullet))&&(d->sourceMovingWay41==8||NativeSourceProjectilePhysicalMode41(*d)||(NativeSourceHamburger243ProjectileTuple41(*d)&&d->sourceMovingWay41==0&&SourceHamburger243MelonPayload41(d->kind)))&&FindGeneratedLobber41(d->kind)&&
  NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
}
namespace {
bool WideLobber41Kind(uint16_t k){switch(k){case 56:case 57:case 70:case 74:case 75:case 76:case 77:case 78:case 79:case 81:case 82:return true;default:return false;}}
bool EnsureWideLobberEffects41(Board* b,uint16_t k)
{
 if(k==58)return true;
 if(k==135)return EnsureNativeSourceEffect269(b,24)&&LawnNet::NetSourceSound284Ready(b->mApp,0)&&LawnNet::NetSourceSound284Ready(b->mApp,1)&&LawnNet::NetSourceSound284Ready(b->mApp,2);
 if(k==169)return EnsureNativeLobberEffect41(b,0);
 if(k==170)return PrepareGeneratedLobber41Sounds(k,[&](uint16_t sound){return LawnNet::NetSourceSound284Ready(b->mApp,sound);}); // Actual PS111 is proven pure PS, explicitly deferred.
 if(k==188)return true; // Shared genuine Cherry2 owns its own effects/sound.
 if(k==222)return EnsureWideLobberEffects41(b,111); // Actual PS150 is a proven pure cosmetic tail.
 if(SourceUltimatePuffCold41(k))return PrepareGeneratedLobber41Sounds(k,[&](uint16_t sound){return LawnNet::NetSourceSound284Ready(b->mApp,sound);})&&EnsureNativeSourceEffect269(b,24);
 if(SourceUltimateMelon914Payload41(k))return PrepareGeneratedLobber41Sounds(k,[&](uint16_t sound){return LawnNet::NetSourceSound284Ready(b->mApp,sound);})&&EnsureNativeLobberEffect41(b,(k==72||k==252)?58:57);
 if(k==111)return LawnNet::NetSourceSound284Ready(b->mApp,40)&&LawnNet::NetSourceSound284Ready(b->mApp,59)&&LawnNet::NetSourceSound284Ready(b->mApp,60);
 if(k==137)return EnsureNativeSourceEffect269(b,24)&&EnsureNativeLobberEffect41(b,0);
 if(k==141)return EnsureNativeWorldRemainder269Assets(b,NativeWorldRemainder269Family::PortalCornBlackHole41,1);
 if(k==120)return EnsureNativeWorldRemainder269Assets(b,NativeWorldRemainder269Family::PortalCornBlackHole41,0);
 if(k==203)return EnsureNativeWorldRemainder269Assets(b,NativeWorldRemainder269Family::LittleCabbageSquash41,0);
 if(k==260)return EnsureNativeSourceEffect269(b,97);
 if(k==186)return PrepareNativeGeneratedLobber41(b,59);
 if(k==196||k==197)return true; // Actual flatten/corpse-only tail; no butter gameplay callback.
 if(k==200)return EnsureNativeSourceEffect269(b,24);
 if(k==242)return PrepareNativeGeneratedLobber41(b,52)&&EnsureNativeLobberEffect41(b,0);
 if(k==176)return EnsureNativeLobberEffect41(b,56);
 if(k==158)return true; // Source112 uses the explicit native visual adapter below.
 if(k==71)return EnsureNativeLobberEffect41(b,55)&&EnsureNativeLobberEffect41(b,60);
 if(k==174)return EnsureNativeSourceEffect269(b,125);
 if(k==223)return EnsureNativeSourceEffect269(b,27);
 if(k==211)return EnsureNativeSourceEffect269(b,116);
 if(k==157)return EnsureNativeLobberEffect41(b,0);
 if(k==219)return EnsureNativeSourceEffect269(b,27);
 if(k==221)return EnsureNativeSourceEffect269(b,44);
 if(k==103)return EnsureNativeLobberEffect41(b,55);
 if(!WideLobber41Kind(k))return EnsureNativeLobberProjectileEffects41(b,k);
 //44 already has exact source4.1 resource parity.67/70/71 deliberately retain
 // their concrete native cabbage/melon particle visual in this main port.
 if(k==56||k==57||k==75||k==79)return EnsureNativeSourceEffect269(b,44);
 if(k==70)return EnsureNativeLobberEffect41(b,55);
 return true;
}
void SpawnWideLobberEffect41(Board* b,uint16_t source,float x,float y,int order,bool broadcast)
{
 if(source==24||source==97||source==116||source==27||source==125||source==44){(void)SpawnNativeSourceEffect269(b,source,x,y,order,broadcast);return;}
 // Source112 retains an explicit native visual adapter; gameplay identity remains158.
 if(source==112){b->mApp->AddTodParticle(x,y,order,PARTICLE_MIND_CONTROL);if(broadcast)LawnNet::NetBroadcastParticle(b->mApp,x,y,order,PARTICLE_MIND_CONTROL);return;}
 if(source==67||source==70||source==71){
  const auto native=source==67?PARTICLE_CABBAGE_SPLAT:PARTICLE_MELONSPLASH;
  b->mApp->AddTodParticle(x,y,order,native);if(broadcast)LawnNet::NetBroadcastParticle(b->mApp,x,y,order,native);return;
 }
 (void)SpawnNativeLobberEffect41(b,source,x,y,order,broadcast);
}
}

bool EnsureNativeGeneratedLobber41Effects(Board* b,uint16_t kind){return EnsureWideLobberEffects41(b,kind);}
bool PrepareNativeGeneratedLobber41(Board* b,uint16_t kind)
{return b&&FindGeneratedLobber41(kind)&&NativeSourceDamage41WorldSupported(b)&&
 EnsureNativeProjectileVisuals(b,kind)&&EnsureWideLobberEffects41(b,kind);}
namespace {
struct Ref41 {uint32_t uid=0;uint16_t id=0;};
struct LobberOps41 {
 LawnApp* app;Board* board;uint64_t serial;uint32_t epoch,uid;uint16_t id,kind;
 Ref41 target;bool hasTarget,ready=false;int base,report,prior=0;
 float x,y;int row,targetRow;bool enhanced;uint8_t capturedWay;
 LobberOps41(Projectile* p,Zombie* z):app(p->mApp),board(p->mBoard),serial(GetNativeContextLifetimeSerial41(board)),
  epoch(GetNativeContext(board)->epoch),uid(board->mProjectiles.DataArrayGetID(p)),id(p->mNetId),kind(GetNativeProjectileData(p)->kind),
  target{z?board->mZombies.DataArrayGetID(z):0,z?z->mNetId:uint16_t(0)},hasTarget(z!=nullptr),
  base(GetNativeProjectileData(p)->damage),report(GetNativeProjectileData(p)->sourceFromType41),
  x(p->mPosX+20),y(p->mPosY+p->mPosZ+20),row(p->mRow),targetRow(z?z->mRow:p->mRow),enhanced(GetNativeProjectileData(p)->melonEnhanced),capturedWay(GetNativeProjectileData(p)->sourceMovingWay41){}
 bool Same()const
 {if(!app||app->mBoard!=board||!serial||GetNativeContextLifetimeSerial41(board)!=serial)return false;
  const auto* c=GetNativeContext(board);return c&&c->epoch==epoch;}
 Projectile* P()const
 {if(!Same())return nullptr;auto* p=board->mProjectiles.DataArrayTryToGet(uid);return p&&p->mNetId==id&&!p->mDead?p:nullptr;}
 Zombie* Z(Ref41 ref,bool retiring=false)const
 {if(!Same()||!ref.uid)return nullptr;auto* z=board->mZombies.DataArrayTryToGet(ref.uid);return z&&z->mNetId==ref.id&&(retiring||!z->mDead)?z:nullptr;}
 Zombie* Z(bool retiring=false)const{return Z(target,retiring);}
 bool Playing()const{return P()&&!app->NetIsClient()&&!P()->mNetGhost&&!board->mPaused&&CanApplyNativeFusionGameplay(board);}
 bool Ready()const{return ready&&Playing();}
 int Base()const{return base;}
 int PoisonDamage(int factor)const{return GeneratedLobber41PoisonDamage(base,GetNativePoisonLevel(Z(true)),factor);}
 int FrozenDamage()const{return Z(true)&&Z(true)->mIceTrapCounter>0?int(int64_t(base)*4):base;}
 bool Gather(std::vector<Ref41>& all,double radius=1.5,double sourceDown=.5)const
 {
  if(!P())return false;all.clear();Zombie* z=nullptr;
  const double px=kFusionLobberPixelsX,py=GetNativeFusionPixelsY(board),cy=y+sourceDown*py;
  while(board->IterateZombies(z))
  {
   if(z->mDead)continue;const auto* source=GetNativeSourceZombieData(z);
   if(!source||!MiasmaSourceLayerValid41(source->collisionLayer41))return false;
   if(source->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
   std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool active=false;
   if(!QueryNativeSourceRawRootCollider41(z,points,count,active))return false;
   if(!active)continue;
   for(unsigned i=0;i<count;++i){points[i].x=float((points[i].x-x)/px);points[i].y=float((points[i].y-cy)/py);}
   bool touches=false;if(!TryMiasmaCirclePolygon41(0,0,radius,{points.data(),count},touches))return false;
   if(touches){all.push_back({board->mZombies.DataArrayGetID(z),z->mNetId});
    if(kind!=70&&kind!=174&&kind!=219&&kind!=223&&all.size()==kGeneratedLobber41OverlapCapacity)break;}
  }
  return true;
 }
 bool SplashTarget(const Zombie* z)const
 {return z&&GeneratedLobber41SplashTarget(GetNativeFusionZombieStatus(z),z->mRow-row,z->mMindControlled);}
 bool CheckTarget(Zombie* z,int type,int raw)const
 {
  if(!z||raw<0||!P()||!CanApplyNativeSourceProjectileDamage41(P(),z,type,raw,report,false))return false;
  if(kind>=61&&kind<=64){FusionPoison41Inputs input;if(!QueryNativePoison41Inputs(z,input))return false;}
  return true;
 }
 bool Preflight()
 {
  if(!Playing()||!SourceGeneratedLobberClass41(P())||!NativeSourceDamage41WorldSupported(board)||
   !std::isfinite(x)||!std::isfinite(y)||base<0||!EnsureWideLobberEffects41(board,kind))return false;
  const auto* profile=FindGeneratedLobber41(kind);
  if(kind==158){FusionSourceDeathBudget319 peak;if(!PrepareNativeSourceMindControl313(board,peak)||!CanAllocateNativeSourceBudget319(board,peak))return false;}
  if(hasTarget)
  {
   auto* z=Z();if(!z)return false;int raw=base;
   if(kind>=61&&kind<=64){raw=PoisonDamage(20);if(raw<0)return false;}
   if(kind==60){if(z->mIceTrapCounter>0&&base>(std::numeric_limits<int>::max)()/4)return false;raw=FrozenDamage();}
   if(kind!=174&&kind!=221&&kind!=223&&!CheckTarget(z,profile->damageType,raw))return false;
   if(kind==221&&!CanApplyNativeSource41Jala(z))return false;
   if(kind==221&&FusionZombieControlPolicy41(GetNativeSourceZombieData(z)->kind,FusionControlOperation41::Buttered)==FusionControlVirtual41::Held)return false;
   if(kind==157&&GetNativeProjectileData(P())->effectVariant&&!NativeSource41ZombieIsSmall(z)&&!CanApplyNativeSource41ZombieBeSmall(z,.7f))return false;
   if((kind==86||kind==211)&&!CanApplyNativeSource41Jala(z))return false;
   if(kind==52||kind==53||kind==56||kind==57||kind==74||kind==75||kind==211||kind==157){FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan sound;
    const auto* source=GetNativeSourceZombieData(z);if(!source||!QueryNativeSource41ArmorFacts(z,facts))return false;
    if(GetNativeProjectileData(P())->sourceMovingWay41==8)facts.secondType=0;if(!TryPlanGarlic177ImpactSound41(source->kind,facts,sound))return false;}
  }
  if(kind==223&&!DoomMelonReady())return false;
  if(kind==174||kind==219){std::vector<Ref41> all;if(!Gather(all))return false;
   for(auto ref:all)if(auto*z=Z(ref);z&&WideGround(z)){
    if(!CheckTarget(z,1,kind==219?base/3:base))return false;
    if(kind==174&&!CanSetNativeSourcePortaled41(z,1.5f))return false;
   }}
  if(kind==221&&!CanApplyNativeSourceJala41(board,row,base,report))return false;
  // Validate capabilities before the first primary side effect. The source
  // overlap list itself is queried AGAIN at Splash, after primary callbacks.
  if(profile->splashMode!=255)
  {
   std::vector<Ref41> all;if(!Gather(all))return false;
   for(auto ref:all)if(auto* z=Z(ref);z&&SplashTarget(z)&&ref.uid!=target.uid)
   {
    int raw=base;
    if(kind==64){raw=GeneratedLobber41PoisonDamage(base,GetNativePoisonLevel(z),5);if(raw<0)return false;}
    if(kind==60){if(base>(std::numeric_limits<int>::max)()/4)return false;raw=base*4;}
    if(!CheckTarget(z,kind==60?3:1,raw))return false;
    if(profile->splashMode==3&&!CanApplyNativeSource41Jala(z))return false;
   }
  }
  if((kind==78||kind==79)&&!NativeSourceSunCoinCanFit41(board,1))return false;
  ready=true;return true;
 }
 void Sound(int first,int count)
 {if(Same()&&ready&&count>0)LawnNet::NetPlaySourceSound284(app,uint16_t(first+(count==1?0:Sexy::Rand(count))),.5f,1.f);}
 void MaterialSound()
 {
  if(!Same()||!ready)return;auto* z=Z(true);FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan plan;
  const auto* source=GetNativeSourceZombieData(z);
  if(!source||!QueryNativeSource41ArmorFacts(z,facts))return;
  const auto*live=GetNativeProjectileData(P());if((live?live->sourceMovingWay41:capturedWay)==8)facts.secondType=0; // Actual way0 preserves second armor.
  if(TryPlanGarlic177ImpactSound41(source->kind,facts,plan))for(unsigned i=0;i<plan.groups;++i)Sound(plan.first[i],plan.count[i]);
 }
 void Effect(uint16_t source)
 {
  if(!Same()||!ready)return;
  const auto* z=Z(true);const int effectRow=hasTarget&&kind!=52&&kind!=72&&kind!=252&&kind!=159&&kind!=216&&kind!=135&&kind!=169&&kind!=170?(z?z->mRow:targetRow):row;
  SpawnWideLobberEffect41(board,source,x,y+(kind==86?.3f*float(GetNativeFusionPixelsY(board)):0),
   Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,effectRow,1),true);
 }
 void Sun()
 {
  if(!Same()||!ready)return;
  if(board->mCoins.mSize<board->mCoins.mMaxSize)
   board->AddCoin(int(x-20),int(y-20),COIN_SMALLSUN,COIN_MOTION_FROM_PLANT,SEED_NONE,5);
  else LawnNet::NetTrace("Fusion Lobber41 sourceSun13 capacity omitted projectile=%u",id);
 }
 void Damage(int type,int raw)
 {
  if(!Playing())return;auto* z=Z();if(!z)return;
  const bool smoke=LawnNet::NetSmokeOrdinary7Enabled(app);uint32_t token=0;float before=0;
  if(smoke)if(const auto* s=GetNativeSourceZombieData(z))
   {token=s->instanceToken;before=s->health+float(z->mHelmHealth)+float(z->mShieldHealth);}
  const bool applied=ApplyNativeSourceProjectileDamage41(P(),z,type,raw,report,false);
  z=Z(true);
  if(applied&&smoke&&token&&P()&&z)if(const auto* s=GetNativeSourceZombieData(z);s&&s->instanceToken==token)
   LawnNet::NetSmokeObserveOrdinary7Damage(P(),target.id,token,raw,type==4?1U:2U,before,s->health+float(z->mHelmHealth)+float(z->mShieldHealth));
 }
 void Cold(int amount){if(Playing())if(auto* z=Z(true))AddNativeColdLevel(z,amount);}
 void PoisonAdd(){if(Playing())if(auto* z=Z(true))(void)AddNativePoisonLevel41(z);}
 void PoisonSet(){if(Playing())if(auto* z=Z(true))(void)SetNativePoison41(z,10.f);}
 void Butter(float seconds,bool sprite){if(Playing())if(auto*z=Z(true)){if(kind==221){NativePoisonRecipient41 ref;if(CaptureNativePoisonRecipient41(z,ref))(void)ApplyNativeSourceButterAllocated41(ref,int(seconds*100),sprite);}else ApplyNativeFusionButter(z,int(seconds*100),sprite);}}
 void Jala(){if(Playing())if(auto* z=Z(true))ApplyNativeAction266Jalaed(z,true);}
 void Money(uint16_t item){if(Playing())(void)EmitNativeMoneyItem(board,x,y,item);}
 void HalfBounce(){if(auto* p=P();p&&p->mVelZ>0&&(kind==70||prior<3)){p->mVelX*=.5f;p->mVelZ*= -.5f;}}
 void Bounce(){if(auto* p=P())TryGeneratedLobber41NativeBounce(prior,p->mVelX,p->mVelZ);}
 void ExtendForPoison()
 {if(P()&&GetNativePoisonLevel(Z(true))>0){auto& limit=GetNativeContext(board)->lobberPierceLimits[uid];if(limit<(std::numeric_limits<int>::max)())++limit;if(auto*d=GetNativeProjectileData(P());d&&d->sourceRevision41&&d->sourcePierceMaxHits41)d->sourcePierceMaxHits41=limit;}}
 void Hypno(Ref41 ref)
 {
  if(!Playing())return;auto*z=Z(ref,true);const auto*d=GetNativeSourceZombieData(z);if(!z||!d)return;
  // Actual CurrentFirstHealth = body+armor1, TotalFirstHealth = maxBody+maxArmor1.
  const int64_t current=int64_t(d->health)+int64_t(z->mHelmHealth);
  const int64_t maximum=int64_t(z->mBodyMaxHealth)+int64_t(z->mHelmMaxHealth);
  if(current<maximum/2&&RandRangeInt(0,3)==0)z->StartMindControlled();
 }
 void Splash(int mode)
 {
  if(!Playing())return;std::vector<Ref41> all;if(!Gather(all)||all.empty())return;
  if(mode==5){
   all.erase(std::remove_if(all.begin(),all.end(),[&](const Ref41& ref){auto* z=Z(ref);return !z||ref.uid==target.uid||!SplashTarget(z);}),all.end());
   if(all.empty())return;
  }
  int damage=0;if(!(mode==5?TryGeneratedLobber41CabbageSplash(base,int(all.size()),enhanced,damage):TryGeneratedLobber41Splash(base,int(all.size()),enhanced,damage)))return;
  float butter=0;if(mode==1&&!TryGeneratedLobber41ButterSeconds(int(all.size()),butter))return;
  for(auto ref:all)
  {
   if(!Playing())return;auto* z=Z(ref);
   if(!z||ref.uid==target.uid||!SplashTarget(z))continue;
   int raw=mode==2?GeneratedLobber41PoisonDamage(damage,GetNativePoisonLevel(z),5):damage;
   if(mode==4){AddNativeColdLevel(z,5);z=Z(ref);if(!z)continue;
    if(z->mIceTrapCounter>0){if(raw>(std::numeric_limits<int>::max)()/4)continue;raw*=4;}}
   (void)ApplyNativeSourceProjectileDamage41(P(),z,mode==4?3:1,raw,report,false);
   z=Z(ref,true);if(!z)continue;
   if(mode==1)ApplyNativeFusionButter(z,int(butter*100),true);
   else if(mode==2)(void)AddNativePoisonLevel41(z);
   else if(mode==3&&Playing())ApplyNativeAction266Jalaed(z,true);
   else if(mode==6)Hypno(ref);
  }
 }
 bool BigBombTarget(const Zombie*z)const
 {if(!z||z->mMindControlled||std::abs(z->mRow-row)>2)return false;
  switch(GetNativeFusionZombieStatus(z)){case 1:case 7:case 10:case 12:case 16:case 20:case 21:case 22:case 23:case 24:case 44:return false;default:return true;}}
 bool DoomMelonUsesPit(int& col)const
 {
  col=board->PixelToGridX(int(x),int(y));if(!board->IsValidGridCell(col,row)||board->IsPoolSquare(col,row))return false;
  GridItem*g=nullptr;while(board->IterateGridItems(g))if(!g->mDead&&g->mGridItemType==GRIDITEM_CRATER&&g->mGridX==col&&g->mGridY==row)return false;
  return true;
 }
 bool DoomMelonReady()const
 {
  if(hasTarget)return true; // Source target contact is deliberately not a blast.
  int col=0;if(DoomMelonUsesPit(col))return CanApplyNativeSourceDoom41(board,x,y,col,row,true,false,base,report);
  if(!board->IsValidGridCell(col,row))return false;
  std::vector<Ref41> all;if(!Gather(all,enhanced?2:1.5,-.7))return false;
  for(auto r:all)if(auto*z=Z(r);BigBombTarget(z)&&!CanApplyNativeSourceTypedDamage41(z,10,base/18,report,false))return false;
  return true;
 }
 void DoomMelon()
 {
  if(!Playing())return;int col=0;
  if(DoomMelonUsesPit(col)){
   if(ApplyNativeSourceDoom41(board,x,y,col,row,true,false,base,report)&&Same())
    (void)SetNativeSourceCraterEmbered41(board,col,row,true);
   return;
  }
  Effect(27);std::vector<Ref41> all;if(!Gather(all,enhanced?2:1.5,-.7))return;
  for(auto r:all){if(!Playing())return;if(auto*z=Z(r);BigBombTarget(z))ApplyNativeSourceTypedDamage41(z,10,base/18,report,false);}
  Sound(70,1);
 }
 bool WideGround(const Zombie*z)const
 {const int status=GetNativeFusionZombieStatus(z);return status!=3&&status!=44&&
  (status<9||status>24||status==11||status==14||status==15||status==17||status==18||status==19||status==22);}
 void FireCabbageChildren()
 {
  auto*p=P();if(!p||!Playing()||GetNativeProjectileData(p)->sourceBulletStatus41!=0)return;
  auto*z=Z(true);if(!z)return;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return;
  const int centerCol=board->PixelToGridX(int(zx),int(zy)),sourceRow=row;
  const float originalBaseline=p->mPosY+20;
  // Source loops rows before columns; every valid cell gets one literal .8s
  // throw with zero target velocity, childStatus9 and raw/3. No RNG here.
  for(int dr=-1;dr<=1;++dr)for(int dc=-1;dc<=1;++dc){
   if(!Playing())return;const int r=sourceRow+dr,c=centerCol+dc;if(!board->IsValidGridCell(c,r))continue;
   const float baseline=originalBaseline+float(board->GridToPixelY(c,r)-board->GridToPixelY(c,sourceRow));
   FusionLobberLaunch launch;const FusionLobberPoint spawn{x,y-.3*GetNativeFusionPixelsY(board)};
   const FusionLobberPoint destination{double(board->GetCellCenterX(c,r)),double(board->GridToPixelY(c,r)+50)};
   if(!TryMakeFusionLobberVelocityLaunch(spawn,destination,{},.8,nullptr,launch,GetNativeFusionPixelsY(board)))continue;
   auto*child=EmitNativeSource41LobberChild(board,r,baseline,launch,211,base/3,report);
   if(child)if(auto*d=GetNativeProjectileData(child))d->sourceBulletStatus41=9;
   // Source changes ONLY child0.localScale to.5. The root collider stays the
   // real211 shape; exact child visual override is deferred with presentation.
  }
 }
 void SmallCabbagePrefix()
 {
  if(!Playing())return;auto*z=Z();if(!z)return;auto*d=GetNativeProjectileData(P());
  // Actual private bool160 remembers that this projectile touched a small
  // victim. It is the existing157 effectVariant0/1 wire projection.
  if(NativeSource41ZombieIsSmall(z))d->effectVariant=1;
  else if(d->effectVariant)ApplyNativeSource41ZombieBeSmall(z,.7f);
 }
 void SuperMelonChildren()
 {
  auto*p=P();if(!p||!Playing())return;
  const int chance=GetNativeProjectileData(p)->sourceMelonButterP41;
  const float baseY=p->mPosY+20,gravity=p->mAccZ,vx=p->mVelX,vz=p->mVelZ;
  const int outputRow=targetRow;
  FusionLobberLaunch a;a.spawn={x,y-.3*GetNativeFusionPixelsY(board)};a.accelerationY=gravity;
  a.velocityX=vx*.5f;a.velocityY=-std::abs(vz)*.5f;
  auto*first=EmitNativeSource41LobberChild(board,outputRow,baseY,a,70,80,report);
  if(first)GetNativeProjectileData(first)->melonEnhanced=enhanced;
  if(!Playing())return;
  const bool butter=chance<=0||Sexy::Rand(chance)==0;
  a.velocityX=vx*.3f;a.velocityY=-std::abs(vz)*.3f;
  auto*second=EmitNativeSource41LobberChild(board,outputRow,baseY,a,butter?67:66,butter?160:140,report);
  if(second)GetNativeProjectileData(second)->melonEnhanced=enhanced;
 }
 void PortalMelon()
 {
  if(!Playing())return;std::vector<Ref41> all;if(!Gather(all))return;
  all.erase(std::remove_if(all.begin(),all.end(),[&](Ref41 r){auto*z=Z(r);return !z||!WideGround(z)||z->mMindControlled||std::abs(z->mRow-row)>1;}),all.end());
  // Actual FirstOrDefault(z=>z.HasBuff(5)) must exist before spreading Portal.
  bool any=false;for(auto r:all)if(auto*z=Z(r);z&&NativeSourcePortaled41(z)){any=true;break;}
  int left=enhanced?6:3;
  if(any)for(auto r:all){if(!Playing())return;if(auto*z=Z(r))SetNativeSourcePortaled41(z,1.5f);if(left--<=0)break;}
  for(auto r:all){if(!Playing())return;if(auto*z=Z(r))ApplyNativeSourceProjectileDamage41(P(),z,1,base,report,false);}
 }
 void DoomCabbage()
 {
  if(!Playing())return;const auto*z=Z(true);const auto*a=GetNativeZombieActionData(z);
  const bool ember=a&&a->sourceEmberActive41;Effect(27);if(!ember)return;
  std::vector<Ref41> all;if(!Gather(all))return;
  // B01920 contains Abs(0), not a row-distance test. Source layer filtering
  // remains in Gather; never insert a new adjacency/HP-derived predicate.
  for(auto r:all){if(!Playing())return;auto*q=Z(r);if(!q||r.uid==target.uid||!WideGround(q))continue;
   ApplyNativeSourceProjectileDamage41(P(),q,1,base/3,report,false);}
 }
 void JalaRow()
 {
  if(!Playing())return;int plantsRow=hasTarget?targetRow:row;
  if(!ApplyNativeSourceJala41(board,row,base,report)||!Playing())return;
  if(kind==221&&hasTarget){auto*retained=Z(true);if(!retained)return;plantsRow=retained->mRow;}
  struct PlantRef {uint32_t uid,token;uint16_t id;};std::vector<PlantRef> plants;Plant*q=nullptr;
  while(board->IteratePlants(q)){const auto*d=GetNativePlantData(q);if(!q->mDead&&q->mIsOnBoard&&q->mRow==plantsRow&&d)plants.push_back({board->mPlants.DataArrayGetID(q),d->instanceToken,q->mNetId});}
  for(const auto&r:plants){if(!Playing())return;q=board->mPlants.DataArrayTryToGet(r.uid);const auto*d=GetNativePlantData(q);
   if(!q||q->mDead||q->mNetId!=r.id||!d||d->instanceToken!=r.token)continue;
   uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(q,tags)||!(tags&(1u<<18)))continue;
   AddNativeSourceJalaCornLease41(q,SourceIsUltiPlant41(d->kind)&&GetNativeProjectileData(P())->sourceBulletStatus41!=9?3.f:6.f);
  }
 }
 void Retire(){if(auto* p=P())p->Die();}
};
}
bool ApplyNativeSourceSnowBall41LandingSplash(Projectile* p)
{
 const auto*d=GetNativeProjectileData(p);
 if(!p||!d||!d->sourceRevision41||d->kind!=101||d->sourceMovingWay41!=8||d->isZombieBullet||
    p->mDead||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||!GetNativeContext(p->mBoard)||!NativeSourceDamage41WorldSupported(p->mBoard))return false;
 LobberOps41 n(p,nullptr);n.Splash(4);return true; // Actual Bullet_melon.AttackOtherZombie's shared IceAll branch.
}
#include "FusionSourceWinterMelon176_41.inc"
#include "FusionSourceSquashResidue41.inc"
#include "FusionSourceLittleCabbage41.inc"
#include "FusionSourcePortalCornHole41.inc"
#include "FusionSourceGoldBlackHole141_41.inc"
#include "FusionSourceLobber8Leaf41.inc"
#include "FusionSourcePeaCabbage266Receiver41.inc"
#include "FusionSourceSpringMelon111_41.inc"
#include "FusionSourceCabbageSdk1417_41.inc"
#include "FusionSourceUltimateMelon914Projectiles41.inc"
bool ApplyNativeGeneratedLobber41ImpactCore(Projectile* p,Zombie* z,bool explicitVirtualLand)
{
 if(NativeSourceCabbageFume1369HitBlocked41(p,z))return true;
 NativeSourceThrowHit1369Scope41 cabbageFumeScope41(p,z);

 const auto* data=GetNativeProjectileData(p);
 if(!data||!data->sourceRevision41||!FindGeneratedLobber41(data->kind))return false;
 if(SourceUltimateMelon914Payload41(data->kind))return Ultimate914Impact41(p,z);
 if(data->kind==222){if(z)return Spring111Impact41(p,z);return CabbageSdk222Land41(p);}
 if(SourceCabbageSdk1417Simple41(data->kind)&&(NativeSourceProjectilePhysicalMode41(*data)||!data->specialType&&!data->sourceShootByZombie41&&!data->isZombieBullet))return CabbageSdk1417Impact41(p,z);
 if(data->kind==141){LobberOps41 n(p,z);return GoldBlackHole141Impact41(n);}
 if(data->kind==111)return Spring111Impact41(p,z);
 if(data->kind==137&&!z)return ApplyNativeSourceLotusRecover137Land41(p);
 if(data->kind==266)return PeaCabbage266Impact41(p,z);
 if(data->kind==176)return Winter176Impact41(p,z);
 if(Lobber8Leaf41Kind(data->kind))return Lobber8Leaf41Impact(p,z);
 if(p->mDead||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||!GetNativeContext(p->mBoard)||data->hitLatched)return true;
 if(!IsNativeGeneratedLobber41(p)&&!explicitVirtualLand)return true;LobberOps41 n(p,z);
 if(!n.Preflight())return true;
 const bool pierce=FindGeneratedLobber41(n.kind)->pierces;
 if(pierce&&z)
 {
  auto* c=GetNativeContext(n.board);const auto found=c->lobberPierceLimits.find(n.uid);
  if(found==c->lobberPierceLimits.end()||found->second<2)return true;
  n.prior=int(FusionProjectileHitCount(c->rollingHits,n.uid));
  if(n.prior>=found->second){p->Die();return true;}
  if(!RememberFusionRollingHit(c->rollingHits,n.uid,n.target.uid))return true;
 }
 GetNativeProjectileData(p)->hitLatched=true;
 if(z)(void)RunGeneratedLobber41Hit(n.kind,n);else(void)RunGeneratedLobber41Land(n.kind,n);
 // Source BulletHelper increments hitCount and checks capacity AFTER callback.
 if(auto* live=n.P())
 {
  GetNativeProjectileData(live)->hitLatched=false;
  if(pierce&&z){const auto* c=GetNativeContext(n.board);const auto limit=c->lobberPierceLimits.find(n.uid);
   bool retire=false;if(limit==c->lobberPierceLimits.end()||!TryGeneratedLobber41AfterCallback(n.prior,limit->second,retire)||retire)live->Die();}
 }
 return true;
}
bool ApplyNativeGeneratedLobber41Impact(Projectile*p,Zombie*z)
{return ApplyNativeGeneratedLobber41ImpactCore(p,z,false);}
bool CanInvokeNativeSourceGeneratedLobberLand41(const Projectile*source)
{auto*p=const_cast<Projectile*>(source);if(!SourceGeneratedLobberClass41(p))return false;LobberOps41 n(p,nullptr);return n.Preflight();}
bool InvokeNativeSourceGeneratedLobberLand41(Projectile*p)
{if(!CanInvokeNativeSourceGeneratedLobberLand41(p))return false;return ApplyNativeGeneratedLobber41ImpactCore(p,nullptr,true);}
bool CanInvokeNativeSourceMelonClassLand41(const Projectile*source)
{
 auto*p=const_cast<Projectile*>(source);const auto*d=GetNativeProjectileData(p);
 if(!p||!d||!d->sourceRevision41||(d->kind!=101&&d->kind!=224&&d->kind!=172&&d->kind!=173)||
  !NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType)||!NativeSourceDamage41WorldSupported(p->mBoard))return false;
 LobberOps41 n(p,nullptr);if(!n.Playing())return false;
 if(d->kind==101||d->kind==224){if(!EnsureNativeSourceEffect269(p->mBoard,24))return false;for(uint16_t s:{0,1,2})if(!LawnNet::NetSourceSound284Ready(p->mApp,s))return false;}
 else{if(!EnsureNativeOrdinary7Effect41(p->mBoard,d->kind==172?123:124))return false;for(uint16_t s:{104,105})if(!LawnNet::NetSourceSound284Ready(p->mApp,s))return false;}
 return n.P()!=nullptr;
}
bool InvokeNativeSourceMelonClassLand41(Projectile*p)
{
 if(!CanInvokeNativeSourceMelonClassLand41(p))return false;const auto shot=*GetNativeProjectileData(p);LobberOps41 n(p,nullptr);n.ready=true;
 if(shot.kind==101||shot.kind==224){
  n.Effect(24);if(!n.P())return true;n.Sound(0,3);
  if(!shot.isZombieBullet)n.Splash(4); // Source42B0D0 tests actual Team0, not shootByZombie.
 }else if(shot.kind==172){n.Splash(0);if(!n.P())return true;(void)SpawnNativeOrdinary7Effect41(n.board,123,n.x,n.y,Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,n.row,1),true);if(!n.P())return true;n.Sound(104,2);}
 else{(void)SpawnNativeOrdinary7Effect41(n.board,124,n.x,n.y,Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,n.row,1),true);if(!n.P())return true;n.Splash(0);if(!n.P())return true;n.Sound(104,2);}
 n.Retire();return true;
}
bool NativeGeneratedLobber41Contact(Projectile* p)
{
 if(!IsNativeGeneratedLobber41(p))return false;
 if(GetNativeProjectileData(p)->kind==176)return Winter176Contact41(p);
 if(Lobber8Leaf41Kind(GetNativeProjectileData(p)->kind))return Lobber8Leaf41Contact(p);
 const auto* data=GetNativeProjectileData(p);GeneratedKernel41Rect rect{};
 const float headScale=SourceUltimateMelon914Bullet41(data->kind)?data->sourceProjectileScale41/((data->kind==159||data->kind==216)?.3f:.4f):(data->kind==265||data->kind==267)?(std::max)(data->sourcePultSprite41.x,data->sourcePultSprite41.y):1.f;
 if(!TryGeneratedLobber41Rect(data->kind,p->mPosX+20,p->mPosY+p->mPosZ+20,kFusionLobberPixelsX,GetNativeFusionPixelsY(p->mBoard),rect,headScale))return true;
 const uint32_t uid=p->mBoard->mProjectiles.DataArrayGetID(p);auto* c=GetNativeContext(p->mBoard);
 std::vector<std::pair<float,Ref41>> targets;Zombie* z=nullptr;
 while(p->mBoard->IterateZombies(z))
 {
  const auto* source=GetNativeSourceZombieData(z);
  if(!source||source->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mDead||
   !GeneratedKernel41Target(source->kind,GetNativeFusionZombieStatus(z),z->mRow-p->mRow,z->mMindControlled,GetNativeFusionZombieHealth(z)>0))continue;
  const uint32_t zuid=p->mBoard->mZombies.DataArrayGetID(z);
  const auto prior=c->rollingHits.find(uid);if(prior!=c->rollingHits.end()&&prior->second.count(zuid))continue;
  std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool active=false;
  if(!QueryNativeSourceRawRootCollider41(z,points,count,active)||!active)continue;
  if(const auto*shape=FindGeneratedLobber41Shape(data->kind);shape&&shape->circleRadius>0){
   for(uint8_t i=0;i<count;++i)points[i]={(points[i].x-p->mPosX-20)/float(kFusionLobberPixelsX),(points[i].y-p->mPosY-p->mPosZ-20)/float(GetNativeFusionPixelsY(p->mBoard))};
   bool hit=false;if(!TryMiasmaCirclePolygon41(0,0,shape->circleRadius*headScale,{points.data(),count},hit)||!hit)continue;
  }else if(!GeneratedKernel41Touches(rect,std::span<const MiasmaPoint41>(points.data(),count)))continue;
  targets.push_back({z->mPosX,{zuid,z->mNetId}});
 }
 std::sort(targets.begin(),targets.end(),[](const auto& a,const auto& b){return a.first<b.first||(a.first==b.first&&a.second.uid<b.second.uid);});
 const auto app=p->mApp;auto* board=p->mBoard;const auto serial=GetNativeContextLifetimeSerial41(board);const uint16_t id=p->mNetId;
 for(const auto& ref:targets)
 {
  if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial)return true;
  auto* live=board->mProjectiles.DataArrayTryToGet(uid);auto* target=board->mZombies.DataArrayTryToGet(ref.second.uid);
  if(!live||live->mNetId!=id||live->mDead)return true;
  if(target&&target->mNetId==ref.second.id&&!target->mDead)live->DoImpact(target);
 }
 if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial)return true;
 auto* live=board->mProjectiles.DataArrayTryToGet(uid);
 if(live&&!live->mDead&&FusionSource41LobberGroundHit(live->mPosZ,live->mVelZ,GetNativeFusionPixelsY(board))){NativeSourceThrowLandEvent17Scope41 landed(live);live->DoImpact(nullptr);}
 return true;
}
}
