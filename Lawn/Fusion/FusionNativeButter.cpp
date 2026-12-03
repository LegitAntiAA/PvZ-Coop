#include "FusionNativeSourceDamage315.h"
#include "FusionNativePoison.h"
#include "FusionNativeButter.h"
#include "FusionButterRules.h"
#include "FusionNative.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeAdventure273.h"
#include "FusionNativeCold.h"
#include "FusionNativeZombie313Dispatch.h"
#include "../Board.h"
#include "../Zombie.h"
#include "../../LawnApp.h"

namespace LawnFusion
{
namespace {
bool ApplyNativeButterCore41(Zombie*zombie,int ticks,bool showSprite,const NativePoisonRecipient41*allocated)
{
    const auto* before = GetNativeZombieButterData(zombie);
    const int beforeTicks = zombie->mButteredCounter;
    // An untracked native butter effect was visible; an expired record is not.
    const bool beforeVisible = beforeTicks > 0 && (!before || before->visible);
    bool visible = false;
    if (!TryPrepareFusionButter(beforeTicks, beforeVisible, ticks, visible,showSprite)) return false;
    auto* data = allocated?&GetNativeContext(zombie->mBoard)->butterZombies.try_emplace(allocated->localUID).first->second:GetOrCreateNativeZombieButterData(zombie);
    if (!data) return false;

    auto*b=zombie->mBoard;auto*app=zombie->mApp;const auto epoch=GetNativeContext(b)->epoch;
    const auto serial=GetNativeContextLifetimeSerial41(b);const auto uid=b->mZombies.DataArrayGetID(zombie);
    const auto*source=GetNativeSourceZombieData(zombie);const auto token=source?source->instanceToken:0;
    zombie->ApplyButter(ticks); // Existing native counter and genuine source virtual override.
    if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
    zombie=allocated?ResolveNativePoisonRecipient41(*allocated):b->mZombies.DataArrayTryToGet(uid);source=GetNativeSourceZombieData(zombie);
    if(!zombie||(!allocated&&zombie->mDead)||(token&&(!source||source->instanceToken!=token)))return true;
    data=allocated?&GetNativeContext(b)->butterZombies.try_emplace(allocated->localUID).first->second:GetOrCreateNativeZombieButterData(zombie);if(!data)return true;
    if(source&&FusionUsesSource41Zombie(source->kind))AddNativeSourceStarMissionCount41(b,51);
    if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
    zombie=allocated?ResolveNativePoisonRecipient41(*allocated):b->mZombies.DataArrayTryToGet(uid);source=GetNativeSourceZombieData(zombie);
    if(!zombie||(!allocated&&zombie->mDead)||(token&&(!source||source->instanceToken!=token)))return true;
    data=allocated?&GetNativeContext(b)->butterZombies.try_emplace(allocated->localUID).first->second:GetOrCreateNativeZombieButterData(zombie);if(!data)return true;
    data->ticks = zombie->mButteredCounter; // Snapshot mirror only; no second ticking.
    data->visible = visible;
    return true;
}
}
bool ApplyNativeFusionButter(Zombie* zombie, int ticks, bool showSprite)
{
    if (!zombie || !zombie->mApp || !zombie->mBoard || zombie->mApp->mBoard != zombie->mBoard ||
        zombie->mApp->NetIsClient() || zombie->mNetGhost || zombie->mDead ||
        !IsNativeFusionBoard(zombie->mBoard) || !NativeFusionBackgroundValid(static_cast<uint8_t>(zombie->mBoard->mBackground)) ||
        !IsNativeFusionGroundZombie(zombie) || zombie->IsDeadOrDying() || zombie->mBodyHealth <= 0 ||
        zombie->mMindControlled) return false;
    bool source313=false;
    if(HasNativeSource41Controls(zombie))
    {if(!NativeSource41ControlAllowed(zombie,FusionControlOperation41::Buttered))return false;}
    else if(NativeZombie313StatusTarget(zombie,FusionExtendedEffect313::Butter,source313)){if(!source313)return false;}
    else if(!zombie->mHasHead||!zombie->CanBeFrozen()||zombie->IsTangleKelpTarget()||zombie->IsBobsledTeamWithSled()||zombie->IsFlying())return false;

    return ApplyNativeButterCore41(zombie,ticks,showSprite,nullptr);
}

bool ApplyNativeSourceButterAllocated41(const NativePoisonRecipient41&key,int ticks,bool showSprite)
{
 auto*z=ResolveNativePoisonRecipient41(key);const auto*d=GetNativeSourceZombieData(z);
 if(!z||!d||!key.app||key.app->NetIsClient()||z->mNetGhost||!FusionUsesSource41Zombie(d->kind)||!NativeSourceDamage41WorldSupported(key.board)||ticks<=0)return false;
 bool source313=false;
 if(HasNativeSource41Controls(z)){if(!NativeSource41ControlAllowed(z,FusionControlOperation41::Buttered))return true;}
 else if(NativeZombie313StatusTarget(z,FusionExtendedEffect313::Butter,source313)&&!source313)return true;
 return ApplyNativeButterCore41(z,ticks,showSprite,&key);
}

bool SetNativeSourceButterSpeed41(Zombie* z,float value)
{
 if(!z||!z->mApp||!z->mBoard||z->mApp->mBoard!=z->mBoard||z->mApp->NetIsClient()||z->mNetGhost||!NativeSourceDamage41WorldSupported(z->mBoard)||!SourceButterSpeed41Valid(true,value))return false;
 auto*d=GetNativeSourceZombieData(z);const auto uid=z->mBoard->mZombies.DataArrayGetID(z);
 if(!d||!FusionUsesSource41Zombie(d->kind)||!uid||d->instanceToken!=uid||z->mBoard->mZombies.DataArrayTryToGet(uid)!=z)return false;
 d->sourceButterSpeed41=value;return true;
}

bool ShouldDrawNativeButter(const Zombie* zombie)
{
    if (!zombie || !IsNativeFusionBoard(zombie->mBoard)) return true;
    const auto* data = GetNativeZombieButterData(zombie);
    return !data || data->visible;
}
}
