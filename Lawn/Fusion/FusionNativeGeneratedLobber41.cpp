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
bool IsNativeGeneratedLobber41(const Projectile* p)
{
 const auto* d=GetNativeProjectileData(p);
 return p&&d&&d->sourceRevision41&&d->sourceMovingWay41==8&&FindGeneratedLobber41(d->kind)&&
  NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
}
namespace {
bool WideLobber41Kind(uint16_t k){switch(k){case 56:case 57:case 70:case 74:case 75:case 76:case 77:case 78:case 79:case 81:case 82:return true;default:return false;}}
bool EnsureWideLobberEffects41(Board* b,uint16_t k)
{
 if(!WideLobber41Kind(k))return EnsureNativeLobberProjectileEffects41(b,k);
 //44 already has exact source4.1 resource parity.67/70/71 deliberately retain
 // their concrete native cabbage/melon particle visual in this main port.
 if(k==56||k==57||k==75||k==79)return EnsureNativeSourceEffect269(b,44);
 if(k==70)return EnsureNativeLobberEffect41(b,55);
 return true;
}
void SpawnWideLobberEffect41(Board* b,uint16_t source,float x,float y,int order,bool broadcast)
{
 if(source==44){(void)SpawnNativeSourceEffect269(b,44,x,y,order,broadcast);return;}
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
 float x,y;int row,targetRow;bool enhanced;
 LobberOps41(Projectile* p,Zombie* z):app(p->mApp),board(p->mBoard),serial(GetNativeContextLifetimeSerial41(board)),
  epoch(GetNativeContext(board)->epoch),uid(board->mProjectiles.DataArrayGetID(p)),id(p->mNetId),kind(GetNativeProjectileData(p)->kind),
  target{z?board->mZombies.DataArrayGetID(z):0,z?z->mNetId:uint16_t(0)},hasTarget(z!=nullptr),
  base(GetNativeProjectileData(p)->damage),report(GetNativeProjectileData(p)->sourceFromType41),
  x(p->mPosX+20),y(p->mPosY+p->mPosZ+20),row(p->mRow),targetRow(z?z->mRow:p->mRow),enhanced(GetNativeProjectileData(p)->melonEnhanced){}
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
 bool Gather(std::vector<Ref41>& all)const
 {
  if(!P())return false;all.clear();Zombie* z=nullptr;
  const double px=kFusionLobberPixelsX,py=GetNativeFusionPixelsY(board),cy=y+.5*py;
  while(board->IterateZombies(z))
  {
   if(z->mDead)continue;const auto* source=GetNativeSourceZombieData(z);
   if(!source||!MiasmaSourceLayerValid41(source->collisionLayer41))return false;
   if(source->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
   std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool active=false;
   if(!QueryNativeMiasmaRootCollider41(z,points,count,active))return false;
   if(!active)continue;
   for(unsigned i=0;i<count;++i){points[i].x=float((points[i].x-x)/px);points[i].y=float((points[i].y-cy)/py);}
   bool touches=false;if(!TryMiasmaCirclePolygon41(0,0,1.5,{points.data(),count},touches))return false;
   if(touches){all.push_back({board->mZombies.DataArrayGetID(z),z->mNetId});
    if(kind!=70&&all.size()==kGeneratedLobber41OverlapCapacity)break;}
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
  if(!Playing()||!IsNativeGeneratedLobber41(P())||!NativeSourceDamage41WorldSupported(board)||
   !std::isfinite(x)||!std::isfinite(y)||base<0||!EnsureWideLobberEffects41(board,kind))return false;
  const auto* profile=FindGeneratedLobber41(kind);
  if(hasTarget)
  {
   auto* z=Z();if(!z)return false;int raw=base;
   if(kind>=61&&kind<=64){raw=PoisonDamage(20);if(raw<0)return false;}
   if(kind==60){if(z->mIceTrapCounter>0&&base>(std::numeric_limits<int>::max)()/4)return false;raw=FrozenDamage();}
   if(!CheckTarget(z,profile->damageType,raw))return false;
   if(kind==86&&!CanApplyNativeSource41Jala(z))return false;
   if(kind==52||kind==53||kind==56||kind==57||kind==74||kind==75){FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan sound;
    const auto* source=GetNativeSourceZombieData(z);if(!source||!QueryNativeSource41ArmorFacts(z,facts))return false;
    facts.secondType=0;if(!TryPlanGarlic177ImpactSound41(source->kind,facts,sound))return false;}
  }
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
  if((kind==78||kind==79)&&board->mCoins.mSize>=board->mCoins.mMaxSize)return false;
  ready=true;return true;
 }
 void Sound(int first,int count)
 {if(Same()&&ready&&count>0)LawnNet::NetPlaySourceSound284(app,uint16_t(first+(count==1?0:Sexy::Rand(count))),.5f,1.f);}
 void MaterialSound()
 {
  if(!Same()||!ready)return;auto* z=Z(true);FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan plan;
  const auto* source=GetNativeSourceZombieData(z);
  if(!source||!QueryNativeSource41ArmorFacts(z,facts))return;
  facts.secondType=0; // Source PlaySound skips second armor for source way8.
  if(TryPlanGarlic177ImpactSound41(source->kind,facts,plan))for(unsigned i=0;i<plan.groups;++i)Sound(plan.first[i],plan.count[i]);
 }
 void Effect(uint16_t source)
 {
  if(!Same()||!ready)return;
  const auto* z=Z(true);const int effectRow=hasTarget&&kind!=52?(z?z->mRow:targetRow):row;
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
 void Butter(float seconds,bool sprite){if(Playing())if(auto* z=Z(true))ApplyNativeFusionButter(z,int(seconds*100),sprite);}
 void Jala(){if(Playing())if(auto* z=Z(true))ApplyNativeAction266Jalaed(z,true);}
 void Money(uint16_t item){if(Playing())(void)EmitNativeMoneyItem(board,x,y,item);}
 void HalfBounce(){if(auto* p=P();p&&p->mVelZ>0&&(kind==70||prior<3)){p->mVelX*=.5f;p->mVelZ*= -.5f;}}
 void Bounce(){if(auto* p=P())TryGeneratedLobber41NativeBounce(prior,p->mVelX,p->mVelZ);}
 void ExtendForPoison()
 {if(P()&&GetNativePoisonLevel(Z(true))>0){auto& limit=GetNativeContext(board)->lobberPierceLimits[uid];if(limit<(std::numeric_limits<int>::max)())++limit;}}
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
  }
 }
 void Retire(){if(auto* p=P())p->Die();}
};
}
bool ApplyNativeGeneratedLobber41Impact(Projectile* p,Zombie* z)
{
 const auto* data=GetNativeProjectileData(p);
 if(!data||!data->sourceRevision41||!FindGeneratedLobber41(data->kind))return false;
 if(p->mDead||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||!GetNativeContext(p->mBoard)||data->hitLatched)return true;
 if(!IsNativeGeneratedLobber41(p))return true;LobberOps41 n(p,z);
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
bool NativeGeneratedLobber41Contact(Projectile* p)
{
 if(!IsNativeGeneratedLobber41(p))return false;
 const auto* data=GetNativeProjectileData(p);GeneratedKernel41Rect rect{};
 if(!TryGeneratedLobber41Rect(data->kind,p->mPosX+20,p->mPosY+p->mPosZ+20,kFusionLobberPixelsX,GetNativeFusionPixelsY(p->mBoard),rect))return true;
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
  if(!QueryNativeMiasmaRootCollider41(z,points,count,active)||!active||!GeneratedKernel41Touches(rect,std::span<const MiasmaPoint41>(points.data(),count)))continue;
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
 if(live&&!live->mDead&&FusionSource41LobberGroundHit(live->mPosZ,live->mVelZ,GetNativeFusionPixelsY(board)))live->DoImpact(nullptr);
 return true;
}
}
