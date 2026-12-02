#include "FusionNativeSourceLaunch41.h"
#include "FusionNative.h"
#include "FusionNativeZombies.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeExtendedZombie313Bridge.h"
#include "FusionNativeFireActionBatch.h"
#include "../Zombie.h"
#include "../Board.h"
#include "../../LawnApp.h"
namespace LawnFusion {
namespace {
bool HostLaunch41(const Zombie* z)
{return z&&z->mApp&&z->mBoard&&z->mApp->mBoard==z->mBoard&&!z->mApp->NetIsClient()&&!z->mNetGhost&&GetNativeSourceZombieData(z);}
bool AliveLaunch41(const Zombie* z)
{const auto* d=GetNativeSourceZombieData(z);return z&&d&&!z->mDead&&!d->beforeDying&&GetNativeFusionZombieStatus(z)!=1&&d->health>0;}
}
bool CanApplyNativeSourceLaunch41(Zombie* z)
{
 if(!HostLaunch41(z)||!NativeSourceDamage41WorldSupported(z->mBoard))return false;
 const auto policy=SourceLaunch41Policy(GetNativeSourceZombieData(z)->kind);
 if(policy==SourceLaunch41Disposition::Ignore||!AliveLaunch41(z))return true;
 if(policy==SourceLaunch41Disposition::Unsupported)return false;
 if(policy==SourceLaunch41Disposition::Imp){
  const auto*imp=GetNativeExtendedZombie313(z);const auto&hooks=GetNativeExtendedZombie313Hooks();
  return imp&&imp->initialized&&!imp->failed&&hooks.setVelocity&&CanAttachNativeSourceBlow41(z);
 }
 const auto* state=GetNativeZombieActionData(z);
 return (!state||SourceLaunch41StateValid(state->launch41))&&std::isfinite(z->mAltitude);
}
bool ApplyNativeSourceLaunch41(Zombie* z)
{
 if(!CanApplyNativeSourceLaunch41(z))return false;
 const auto policy=SourceLaunch41Policy(GetNativeSourceZombieData(z)->kind);
 if(policy==SourceLaunch41Disposition::Ignore||!AliveLaunch41(z))return true;
 if(policy==SourceLaunch41Disposition::Imp){
  auto*imp=EditNativeExtendedZombie313(z);if(!imp)return false;
  // Actual AddComponent<Blow> metadata34CDDB8. The folded3ED770 body
  // reads Vector2.zero; its MousePositionDebug alias is not an input read.
  imp->sourceStatus=16;
  if(!AttachNativeSourceBlow41(z))return false;
  GetNativeSourceZombieData(z)->originSpeed=0;
  return GetNativeExtendedZombie313Hooks().setVelocity(z,0,0);
 }
 auto* data=GetOrCreateNativeZombieActionData(z);if(!data)return false;
 if(data->launch41.active)return true; // Source does not cover an existing effect12.
 SourceLaunch41State next;if(!TryBeginSourceLaunch41(policy,z->mAltitude,next))return false;
 data->launch41=next;return true;
}
void ClearNativeSourceLaunch41(Zombie* z)
{
 auto* data=GetNativeZombieActionData(z);if(!data||!data->launch41.active)return;
 z->mAltitude=data->launch41.baseAltitude;data->launch41={};
}
void UpdateNativeSourceLaunch41(Zombie* z)
{
 if(!HostLaunch41(z)||z->mBoard->mPaused||z->mApp->mGameScene!=SCENE_PLAYING)return;
 auto* data=GetNativeZombieActionData(z);if(!data||!data->launch41.active)return;
 if(!AliveLaunch41(z)){ClearNativeSourceLaunch41(z);return;}
 const float baseline=data->launch41.baseAltitude;
 SourceLaunch41State next;bool landed=false;
 if(!TryStepSourceLaunch41(data->launch41,.01f,next,landed)){ClearNativeSourceLaunch41(z);return;}
 data->launch41=next;
 z->mAltitude=landed?baseline:baseline+next.height*float(GetNativeFusionPixelsY(z->mBoard));
}
bool NativeSourceLaunch41BlocksHorizontal(const Zombie* z)
{const auto* data=GetNativeZombieActionData(z);return data&&data->launch41.active;}
bool NativeSourceLaunch41HideAxisRenderer(const Zombie* z)
{return NativeSourceLaunch41BlocksHorizontal(z);}
}
