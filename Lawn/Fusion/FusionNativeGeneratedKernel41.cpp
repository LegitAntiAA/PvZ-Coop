#include "FusionSourceCabbageFume1369_41.h"
#include "FusionNativePortal41.h"
#include "FusionNativeGeneratedKernel41.h"
#include "FusionGeneratedKernel41Rules.h"
#include "FusionGeneratedProjectile41Callbacks.h"
#include "FusionNative.h"
#include "FusionNativeLobber.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeZombies.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionNativeCold.h"
#include "FusionNativeButter.h"
#include "FusionNativePoison.h"
#include "FusionNativeAction266.h"
#include "FusionNativeEffects269.h"
#include <limits>
#include "../Board.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../Net/NetPresentation.h"
#include "../Net/NetFusionOrdinary7Smoke.h"
#include "../../LawnApp.h"
namespace LawnFusion {
bool EnsureNativeGeneratedKernel41Effects(Board* b,uint16_t kind)
{return kind==55||kind==113||kind==140?EnsureNativeSourceEffect269(b,44):kind==226?EnsureNativeSourceEffect269(b,27):kind==202?EnsureNativeSourceEffect269(b,24):FindGeneratedKernel41(kind)!=nullptr;}
bool IsNativeGeneratedKernel41(const Projectile* p)
{const auto* d=GetNativeProjectileData(p);return p&&d&&d->sourceRevision41&&FindGeneratedKernel41(d->kind)&&
 NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
namespace {
struct KernelFacade41 {
 LawnApp* app=nullptr;Board* board=nullptr;uint64_t serial=0;uint32_t epoch=0,uid=0,zuid=0;uint16_t id=0,zid=0;int damage=0,report=-1;uint16_t kind=0;float effectX=0,effectY=0;int effectOrder=0;bool target=false;
 KernelFacade41(Projectile* p,Zombie* z):app(p->mApp),board(p->mBoard),serial(GetNativeContextLifetimeSerial41(board)),
 epoch(GetNativeContext(board)->epoch),uid(board->mProjectiles.DataArrayGetID(p)),zuid(z?board->mZombies.DataArrayGetID(z):0),id(p->mNetId),zid(z?z->mNetId:0),
 damage(GetNativeProjectileData(p)->damage),report(GetNativeProjectileData(p)->sourceFromType41),kind(GetNativeProjectileData(p)->kind),target(z!=nullptr)
 {effectX=p->mPosX+20;effectY=p->mPosY+p->mPosZ+20;effectOrder=Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,z?z->mRow:p->mRow,0);}
 bool SameBoard()const{return app&&board&&app->mBoard==board&&serial&&GetNativeContextLifetimeSerial41(board)==serial&&GetNativeContext(board)&&GetNativeContext(board)->epoch==epoch;}
 Projectile* P()const{if(!SameBoard())return nullptr;auto* p=board->mProjectiles.DataArrayTryToGet(uid);return p&&p->mNetId==id&&!p->mDead?p:nullptr;}
 Zombie* Z(bool retiring=false)const{if(!SameBoard()||!zuid)return nullptr;auto* z=board->mZombies.DataArrayTryToGet(zuid);return z&&z->mNetId==zid&&(retiring||!z->mDead)?z:nullptr;}
 bool Source41Origin()const{return SameBoard();}
 bool LiveFullUid()const{auto* p=P();return p&&!app->NetIsClient()&&!p->mNetGhost&&!board->mPaused&&CanApplyNativeFusionGameplay(board);}
 bool BindingsReady()const{
  auto* p=P();auto* z=Z();
  if(!p||!NativeSourceDamage41WorldSupported(board)||!EnsureNativeGeneratedKernel41Effects(board,kind))return false;
  if(!target)return true;
  if(!z)return false;
  const auto* d=GetNativeSourceZombieData(z);if(!d)return false;
  const auto known=[&](FusionControlOperation41 op){return FusionZombieControlPolicy41(d->kind,op)!=FusionControlVirtual41::Held;};
  if((kind==55||kind==226||((kind==113||kind==140)&&NativeSource41ZombieIsSmall(z)))&&!known(FusionControlOperation41::Buttered))return false;
  if((kind==113||kind==140)&&!NativeSource41ZombieIsSmall(z)&&!CanApplyNativeSource41ZombieBeSmall(z,.7f))return false;
  if((kind==225||kind==226)&&!CanSetNativeSourceEmbered41(z))return false;
  if(kind==201||kind==202){if(!known(FusionControlOperation41::SetCold)||!known(FusionControlOperation41::SetFreeze)||FrozenDamage()<0)return false;}
  if(kind==220&&!CanApplyNativeSource41Jala(z))return false;
  return CanApplyNativeSourceProjectileDamage41(p,z,(kind==201||kind==202)?5:4,(kind==201||kind==202)?FrozenDamage():damage,report,false);
 }
 int FrozenDamage()const{auto* z=Z();const int64_t raw=int64_t(damage)*(z&&z->mIceTrapCounter>0?4:1);return raw>=0&&raw<=(std::numeric_limits<int>::max)()?int(raw):-1;}
 void SourceFixedSound(int sound){if(LiveFullUid())LawnNet::NetPlaySourceSound284(app,uint16_t(sound),.5f,1.f);}
 void SourceEffect(int source){if(SameBoard()&&!app->NetIsClient())(void)SpawnNativeSourceEffect269(board,uint16_t(source),effectX,effectY,effectOrder,true);}
 void Butter(int ticks,bool visible){if(SameBoard()&&!app->NetIsClient())if(auto*z=Z(true)){NativePoisonRecipient41 ref;if(CaptureNativePoisonRecipient41(z,ref))(void)ApplyNativeSourceButterAllocated41(ref,ticks,visible);}}
 void FreezeLevel(int level){if(LiveFullUid())if(auto* z=Z())(void)AddNativeColdLevel(z,level,0);}
 void SetFreeze(int ticks,int level){if(LiveFullUid())if(auto* z=Z())(void)ApplyNativeColdFreeze(z,ticks,level);}
 void Jalaed(){if(LiveFullUid())if(auto* z=Z())ApplyNativeAction266Jalaed(z,true);}
 int CapturedDamage()const{return damage;}int CapturedReportType()const{return report;}
 void SourceSoundRange(int first,int last){if(LiveFullUid())LawnNet::NetPlaySourceSound284(app,uint16_t(first+Sexy::Rand(last-first)),.5f,1.f);}
 void Damage(int raw,int type,int from,bool fix){if(!LiveFullUid())return;auto*z=Z();if(!z)return;
  const bool smoke=LawnNet::NetSmokeOrdinary7Enabled(app);uint32_t token=0;float before=0;const bool prefrozen=z->mIceTrapCounter>0;
  if(smoke)if(const auto*s=GetNativeSourceZombieData(z)){token=s->instanceToken;before=s->health+float(z->mHelmHealth)+float(z->mShieldHealth);}
  const bool applied=ApplyNativeSourceProjectileDamage41(P(),z,type,raw,from,fix);z=Z(true);
  if(applied&&smoke&&token&&P()&&z)if(const auto*s=GetNativeSourceZombieData(z);s&&s->instanceToken==token){
   LawnNet::NetSmokeObserveOrdinary7Damage(P(),zid,token,raw,type==4?1U:2U,before,s->health+float(z->mHelmHealth)+float(z->mShieldHealth));
   if((kind==201||kind==202)&&prefrozen&&int64_t(raw)==int64_t(damage)*4)LawnNet::NetTrace("SMOKE_KERNEL_G3_FROZEN kind=%u projectile=%u target=%u token=%u base=%d raw=%d prefrozen=1 multiplier=4 actualCall=1",kind,id,zid,token,damage,raw);
  }
 }
 void SmallButter(){if(!SameBoard()||app->NetIsClient())return;if(auto*z=Z(true)){NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return;
  if(NativeSource41ZombieIsSmall(z))(void)ApplyNativeSourceButterAllocated41(ref,150,true);
  else (void)ApplyNativeSource41ZombieBeSmallAllocated41(ref,.7f);}}
 void EmberAfterRetirement(){if(SameBoard()&&!app->NetIsClient())if(auto*z=Z())SetNativeSourceEmbered41(z,false);}
 void RetireFullUid(){if(auto* p=P())p->Die();}
};
}
bool ApplyNativeGeneratedKernel41Impact(Projectile* p,Zombie* z)
{
 if(NativeSourceCabbageFume1369HitBlocked41(p,z))return true;
 NativeSourceThrowHit1369Scope41 cabbageFumeScope41(p,z);

 const auto* data=GetNativeProjectileData(p);
 if(!data||!data->sourceRevision41||!FindGeneratedKernel41(data->kind))return false;
 if(p->mDead||data->hitLatched||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||!GetNativeContext(p->mBoard))return true;
 if(!IsNativeGeneratedKernel41(p)||p->mBoard->mPaused||!CanApplyNativeFusionGameplay(p->mBoard))return true;
 if(z&&(z->mBoard!=p->mBoard||z->mDead))return true;
 KernelFacade41 n(p,z);
 // Refusal is consumed, never retried through the old2.3 Kernel callback.
 if(!n.BindingsReady())return true;
 GetNativeProjectileData(p)->hitLatched=true;
 if(n.kind==113||n.kind==140){
  if(z){n.SourceFixedSound(100);n.SourceEffect(44);n.Damage(n.damage,4,n.report,false);n.SmallButter();n.RetireFullUid();}
  else (void)LawnFusionGenerated41::Projectile55Land(n);
 }else if(n.kind==225||n.kind==226){
  if(n.kind==226){n.SourceFixedSound(100);n.SourceEffect(27);}
  else n.SourceSoundRange(98,100);
  if(z){n.Damage(n.damage,4,n.report,false);if(n.kind==226)n.Butter(400,true);}
  n.RetireFullUid();if(z)n.EmberAfterRetirement();
 }else if(z)(void)LawnFusionGenerated41::DispatchGeneratedKernel41Hit(n.kind,n);
 else(void)LawnFusionGenerated41::DispatchGeneratedKernel41Land(n.kind,n);
 return true;
}
bool CanInvokeNativeSourceGeneratedKernelLand41(const Projectile*source)
{auto*p=const_cast<Projectile*>(source);if(!IsNativeGeneratedKernel41(p)||p->mDead||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||p->mBoard->mPaused||!CanApplyNativeFusionGameplay(p->mBoard))return false;
 KernelFacade41 n(p,nullptr);return n.BindingsReady();}
bool InvokeNativeSourceGeneratedKernelLand41(Projectile*p)
{if(!CanInvokeNativeSourceGeneratedKernelLand41(p))return false;return ApplyNativeGeneratedKernel41Impact(p,nullptr);}
bool NativeGeneratedKernel41Contact(Projectile* p)
{
 if(!IsNativeGeneratedKernel41(p))return false;
 const auto* d=GetNativeProjectileData(p);
 GeneratedKernel41Rect box{};
 if(!TryGeneratedKernel41Rect(d->kind,p->mPosX+20,p->mPosY+p->mPosZ+20,kFusionLobberPixelsX,GetNativeFusionPixelsY(p->mBoard),box))return true;
 Zombie* z=nullptr;Zombie* first=nullptr;
 while(p->mBoard->IterateZombies(z))
 {
  const auto* zd=GetNativeSourceZombieData(z);
  if(!zd||z->mDead||!GeneratedKernel41Target(zd->kind,GetNativeFusionZombieStatus(z),z->mRow-p->mRow,z->mMindControlled,GetNativeFusionZombieHealth(z)>0))continue;
  std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool active=false;
  if(!QueryNativeMiasmaRootCollider41(z,points,count,active)||!active||!GeneratedKernel41Touches(box,std::span<const MiasmaPoint41>(points.data(),count)))continue;
  if(!first||z->mPosX<first->mPosX)first=z;
 }
 // Same source trigger filter/status and source Throw.HitLand .5 threshold.
 if(first)p->DoImpact(first);
 else if(FusionSource41LobberGroundHit(p->mPosZ,p->mVelZ,GetNativeFusionPixelsY(p->mBoard))){NativeSourceThrowLandEvent17Scope41 landed(p);p->DoImpact(nullptr);}
 return true;
}
}
