#include "FusionNativePortal41.h"
#include "FusionNativePoison.h"
#include "FusionNativeGarg41.h"
#include "FusionNative.h"
#include "FusionNativeZombies.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeSourceLifecycle313.h"
#include "../Board.h"
#include "../Zombie.h"
#include "../../LawnApp.h"
#include <limits>
namespace LawnFusion {
SourcePortalEffect41State* EditNativeSourcePortalEffect41(Zombie* z)
{auto* d=GetNativeSourceZombieData(z);return d?&d->sourcePortal41:nullptr;}
const SourcePortalEffect41State* ReadNativeSourcePortalEffect41(const Zombie* z)
{const auto* d=GetNativeSourceZombieData(z);return d?&d->sourcePortal41:nullptr;}
namespace {
bool Host(const Zombie* z)
{return z&&z->mApp&&z->mBoard&&z->mApp->mBoard==z->mBoard&&!z->mDead&&!z->mNetGhost&&
 !z->mApp->NetIsClient()&&!z->mBoard->mPaused&&CanApplyNativeFusionGameplay(z->mBoard)&&
 NativeSourceDamage41WorldSupported(z->mBoard)&&GetNativeSourceZombieData(z);}
}
bool CanSetNativeSourcePortaled41(const Zombie* z,float seconds)
{
 if(!Host(z)||!std::isfinite(seconds)||seconds<0)return false;
 const auto* d=GetNativeSourceZombieData(z);if(SourcePortalNoOp41(d->kind))return true;
 if(SourcePortalBoss41(d->kind))return CanApplyNativeSourceTypedDamage41(const_cast<Zombie*>(z),0,100,-1,false);
 const auto* s=ReadNativeSourcePortalEffect41(z);
 return s&&SourcePortalEffect41Valid(*s);
}
bool SetNativeSourcePortaled41(Zombie* z,float seconds)
{
 if(!CanSetNativeSourcePortaled41(z,seconds))return false;
 const auto kind=GetNativeSourceZombieData(z)->kind;
 if(SourcePortalNoOp41(kind))return true;
 // Zombie711660 boss branch, ordinary profile has no TravelUltimate41.
 if(SourcePortalBoss41(kind))return ApplyNativeSourceTypedDamage41(z,0,100,-1,false);
 auto* s=EditNativeSourcePortalEffect41(z);return s&&TryAttachSourcePortal41(*s,seconds);
}
bool SetNativeSourcePortaledAllocated41(const NativePoisonRecipient41&key,float seconds){
 auto*z=ResolveNativePoisonRecipient41(key);if(!z||!NativeSourceDamage41WorldSupported(key.board)||!std::isfinite(seconds)||seconds<0)return false;
 if(SourcePortalNoOp41(key.kind))return true;
 // Virtual SetPortaled56 on a boss routes to TakeDamage(100,type0). Its
 // existing dead receiver guard is retained; no actor is revived here.
 if(SourcePortalBoss41(key.kind))return z->mDead||ApplyNativeSourceTypedDamage41(z,0,100,-1,false);
 auto*s=EditNativeSourcePortalEffect41(z);return s&&TryAttachSourcePortal41(*s,seconds);
}
bool NativeSourcePortaled41(const Zombie* z)
{const auto* s=ReadNativeSourcePortalEffect41(z);return s&&s->present;}
void UpdateNativeSourcePortalEffect41(Zombie* z)
{
 if(!Host(z))return;auto* s=EditNativeSourcePortalEffect41(z);if(!s||!s->present)return;
 auto* board=z->mBoard;auto* app=z->mApp;const auto serial=GetNativeContextLifetimeSerial41(board);
 const auto epoch=GetNativeContext(board)->epoch,uid=board->mZombies.DataArrayGetID(z);
 const auto id=z->mNetId;const auto token=GetNativeSourceZombieData(z)->instanceToken;
 const auto live=[&]()->Zombie*{if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial)return nullptr;
  const auto* c=GetNativeContext(board);if(!c||c->epoch!=epoch)return nullptr;
  auto* q=board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(q);
  return q&&!q->mDead&&q->mNetId==id&&d&&d->instanceToken==token?q:nullptr;};
 // Source ZombieEffect.OnUpdate accumulates elapsed BEFORE the remaining step.
 s->elapsed+=.01f;s->remaining=(std::max)(0.f,s->remaining-.01f);
 const auto* d=GetNativeSourceZombieData(z);
 const int64_t total=int64_t(d->health)+int64_t(z->mHelmHealth)+int64_t(z->mShieldHealth);
 if(s->elapsed>float(total/30))
 {
  // Source OnUpdate -> virtual Die(reason1), without its OnRemove damage.
  if(!CanRetireNativeSourceZombie313(z,1))return;
  *s={};RetireNativeSourceZombie313(z,1);return;
 }
 if(s->remaining>0)return;
 const float value=s->elapsed*30.f;const int raw=value<float((std::numeric_limits<int>::max)())?int(value):(std::numeric_limits<int>::max)();
 // Base OnRemove first removes membership; recursive damage sees no Effect5.
 if(!CanApplyNativeSourceTypedDamage41(z,4,raw,-1,false))return;
 *s={};if(auto* q=live())ApplyNativeSourceTypedDamage41(q,4,raw,-1,false);
}
bool CanSetNativeSourceEmbered41(const Zombie* z)
{if(!Host(z))return false;return true;}
bool SetNativeSourceEmbered41(Zombie* z,bool ultimate)
{
 if(!CanSetNativeSourceEmbered41(z))return false;NativePoisonRecipient41 key;return CaptureNativePoisonRecipient41(z,key)&&SetNativeSourceEmberedAllocated41(key,ultimate);
}
bool SetNativeSourceEmberedAllocated41(const NativePoisonRecipient41&key,bool ultimate)
{
 auto*z=ResolveNativePoisonRecipient41(key);if(!z||!NativeSourceDamage41WorldSupported(key.board))return false;const auto k=key.kind;
 // Actual Iron38/39 and Projectile60 effective override is RET. Gold241 held.
 if(k==38||k==39||k==60||!NativeGarg41EmberAllowed(z))return true;
 auto*c=GetNativeContext(key.board);auto[it,inserted]=c->zombieActions.try_emplace(key.localUID);if(inserted)it->second.scale=z->mScaleZombie;auto*a=&it->second;
 a->sourceEmberActive41=true;a->sourceEmberRemaining41=1;
 if(ultimate)a->sourceUltiEmbered41=true;return true;
}
}
