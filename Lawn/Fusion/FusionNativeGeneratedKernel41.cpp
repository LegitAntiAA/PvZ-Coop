#include "FusionNativeGeneratedKernel41.h"
#include "FusionGeneratedKernel41Rules.h"
#include "FusionGeneratedProjectile41Callbacks.h"
#include "FusionNative.h"
#include "FusionNativeLobber.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeZombies.h"
#include "FusionNativeProjectileMetadata.h"
#include "../Board.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
namespace LawnFusion {
bool IsNativeGeneratedKernel41(const Projectile* p)
{const auto* d=GetNativeProjectileData(p);return p&&d&&d->sourceRevision41&&FindGeneratedKernel41(d->kind)&&
 NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
namespace {
struct KernelFacade41 {
 LawnApp* app=nullptr;Board* board=nullptr;uint64_t serial=0;uint32_t epoch=0,uid=0,zuid=0;uint16_t id=0,zid=0;int damage=0,report=-1;bool target=false;
 KernelFacade41(Projectile* p,Zombie* z):app(p->mApp),board(p->mBoard),serial(GetNativeContextLifetimeSerial41(board)),
 epoch(GetNativeContext(board)->epoch),uid(board->mProjectiles.DataArrayGetID(p)),zuid(z?board->mZombies.DataArrayGetID(z):0),id(p->mNetId),zid(z?z->mNetId:0),
 damage(GetNativeProjectileData(p)->damage),report(GetNativeProjectileData(p)->sourceFromType41),target(z!=nullptr){}
 bool SameBoard()const{return app&&board&&app->mBoard==board&&serial&&GetNativeContextLifetimeSerial41(board)==serial&&GetNativeContext(board)&&GetNativeContext(board)->epoch==epoch;}
 Projectile* P()const{if(!SameBoard())return nullptr;auto* p=board->mProjectiles.DataArrayTryToGet(uid);return p&&p->mNetId==id&&!p->mDead?p:nullptr;}
 Zombie* Z()const{if(!SameBoard()||!zuid)return nullptr;auto* z=board->mZombies.DataArrayTryToGet(zuid);return z&&z->mNetId==zid&&!z->mDead?z:nullptr;}
 bool Source41Origin()const{return SameBoard();}
 bool LiveFullUid()const{auto* p=P();return p&&!app->NetIsClient()&&!p->mNetGhost&&!board->mPaused&&CanApplyNativeFusionGameplay(board);}
 bool BindingsReady()const{auto* p=P();return p&&NativeSourceDamage41WorldSupported(board)&&(!target||(Z()&&CanApplyNativeSourceProjectileDamage41(p,Z(),4,damage,report,false)));}
 int CapturedDamage()const{return damage;}int CapturedReportType()const{return report;}
 void SourceSoundRange(int first,int last){if(LiveFullUid())LawnNet::NetPlaySourceSound284(app,uint16_t(first+Sexy::Rand(last-first)),.5f,1.f);}
 void Damage(int raw,int type,int from,bool fix){if(LiveFullUid())if(auto* z=Z())(void)ApplyNativeSourceProjectileDamage41(P(),z,type,raw,from,fix);}
 void RetireFullUid(){if(auto* p=P())p->Die();}
};
}
bool ApplyNativeGeneratedKernel41Impact(Projectile* p,Zombie* z)
{
 const auto* data=GetNativeProjectileData(p);
 if(!data||!data->sourceRevision41||!FindGeneratedKernel41(data->kind))return false;
 if(p->mDead||data->hitLatched||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||!GetNativeContext(p->mBoard))return true;
 if(!IsNativeGeneratedKernel41(p)||p->mBoard->mPaused||!CanApplyNativeFusionGameplay(p->mBoard))return true;
 if(z&&(z->mBoard!=p->mBoard||z->mDead))return true;
 KernelFacade41 n(p,z);
 // Refusal is consumed, never retried through the old2.3 Kernel callback.
 if(!n.BindingsReady())return true;
 GetNativeProjectileData(p)->hitLatched=true;
 if(z)(void)LawnFusionGenerated41::Projectile54Hit(n);else(void)LawnFusionGenerated41::Projectile54Land(n);
 return true;
}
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
 if(first||FusionSource41LobberGroundHit(p->mPosZ,p->mVelZ,GetNativeFusionPixelsY(p->mBoard)))p->DoImpact(first);
 return true;
}
}
