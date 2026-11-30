#include "FusionNativeBamboo41.h"
#include "FusionNativePlantDamage.h"
#include "FusionNative.h"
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
{return (kind==1048||kind==931)&&FusionUsesSource41Plant(kind);}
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
    if(NativeSourcePlantHasGetDamageOverride41(data->kind))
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
    int resolved=0;size_t used=0;
    if(!TrySourcePlantGetDamage41(damage,facts,{},resolved,used))return false;
    // Overflow-indefinite is represented by the pure arithmetic contract;
    // an invalid negative shield is never committed to native metadata.
    if(resolved<1)return true;
    const int absorbed=(std::min)(state.shield,resolved);
    state.shield-=absorbed;damage=resolved-absorbed;
    if(state.undead&&SourcePlantDamage41Subtract(p->mPlantHealth,damage)<=0)
    {state.undead=false;damage=p->mPlantHealth-1;}
    data->sourceDamage41=state;
    if(damage>0)return false;
    p->mRecentlyEatenCountdown=50;NativePlantHealthChanged(p);return true;
}
}
bool CanSetNativeSourcePlantTimer41(const Plant* p,uint8_t slot)
{return slot<2&&BoundPlantDamage41(p);}
bool SetNativeSourcePlantTimer41(Plant* p,uint8_t slot,float seconds)
{
    if(slot>=2||!std::isfinite(seconds)||seconds<0||!p||!p->mApp||!p->mBoard||p->mApp->mBoard!=p->mBoard||
       p->mApp->NetIsClient()||p->mNetGhost||p->mDead||!p->mIsOnBoard||!IsNativeFusionBoard(p->mBoard))return false;
    auto* d=GetNativePlantData(p);
    if(!d||d->instanceToken!=p->mBoard->mPlants.DataArrayGetID(p)||!d->sourceDamage41.ready||!NativePlantSourceDamage41Valid(*d))return false;
    d->sourceDamage41.timers[slot]=seconds;return true;
}
bool NativeSourcePlantRecoveryAllowed41(const Plant* p)
{
    const auto* d=GetNativePlantData(p);
    return !d||!d->sourceDamage41.ready||d->sourceDamage41.timers[0]<=0;
}
void UpdateNativePlantDamage41Timers(Plant* p)
{
    if(!BoundPlantDamage41(p)||p->mPlantHealth<=0)return;
    auto* data=GetNativePlantData(p);SourcePlantDamage41State next;bool expired=false;
    if(TryStepSourcePlantTimers41(data->sourceDamage41,.01f,next,expired))
        data->sourceDamage41=next;
    // A timed-effect writer also binds its renderer. Ordinary source births
    // have all eight timers zero, including IronCurtain's tint timer.
}
bool NativeSourcePlantColliderEnabled(const Plant* p)
{
    if(IsNativeRollingActor269(p))return p&&!p->mDead&&p->mIsOnBoard;
    const auto* data=GetNativePlantData(p);
    if(!data||p->mDead||p->mSquished||!p->mIsOnBoard||p->mPlantHealth<=0)return false;
    if(data->kind==12)return !NativeLily267Covered(p);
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
            if(d->kind!=12&&!IsFusionSourceFlyingKind(d->kind)&&
                (!layer||layer->layer!=FusionDefenderLayer::Under))return false;
        }
        if(other->mPlantCol==p->mPlantCol-1&&FusionLily267DoubleBoxKind(d->kind))return false;
    }
    return true;
}
bool AdjustNativeSourcePlantDamage(Plant* p,int& damage,int sourceType)
{
    if(SourceIronCurtain41(p))return true;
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
    if(NativeStar269Invulnerable(p)||TryHandleNativeDoom269Damage(p,damage,sourceType))return true;
    if(AdjustNativeCompanions269Damage(p,damage,sourceType))return true;
    AdjustNativeLaser269Damage(p,damage);if(damage<=0&&!BoundPlantDamage41(p))return true;
    if(NativeLily267Covered(p))return true;
    int capped=damage;
    if(TryCapNativeChomper268IncomingDamage(p,damage,capped))damage=capped;
    // Source MachineNut.Instead is false: it cannot recurse into protectors.
    if(CapNativeRemaining269Damage(p,damage)||CapNativeMachine268Damage(p,damage))return FinishPlantDamage41(p,damage);
    if(RedirectNativeTravelUltimate370Damage(p,damage,sourceType))return true;
    if(TryHandleNativeDefender267Damage(p,damage,sourceType))return true;
    // UltimateTallNut.Instead405280 is false; shared type17 goes directly
    // through its actual GetDamage/shield/body continuation.
    if(const auto* d=GetNativePlantData(p);d&&FusionUsesSource41Plant(d->kind)&&(d->kind==913||d->kind==925))
      return FinishPlantDamage41(p,damage);
    if(TryHandleNativeUmbrella267Damage(p,damage,sourceType))return true;
    if(TryRedirectNativeMachine268Damage(p,damage))return true;
    damage=NativeTravelUltimate370TurretIncoming(p,damage);
    return FinishPlantDamage41(p,damage);
}
void ApplyNativeSourcePlantDamage(Plant* p,int damage,int sourceType)
{
    if(ApplyNativeRollingActor269Damage(p,damage,sourceType)||NativeRemaining269Invulnerable(p))return;
    if(!p||p->mDead||!p->mIsOnBoard||p->mPlantHealth<=0||p->mNetGhost||
        !GetNativePlantData(p)||!CanApplyNativeFusionGameplay(p->mBoard)||(damage<=0&&!BoundPlantDamage41(p)))return;
    if(AdjustNativeSourcePlantDamage(p,damage,sourceType)||damage<=0)return;
    const int before=p->mPlantHealth;
    p->mPlantHealth=BoundPlantDamage41(p)?SourcePlantDamage41Subtract(before,damage):(damage>=before?0:before-damage);
    p->mRecentlyEatenCountdown=50;
    NativePlantHealthChanged(p);
    LawnNet::NetTrace("Fusion native source Plant damage id=%u type=%d input=%d hp=%d->%d tick=%d",
        p->mNetId,sourceType,damage,before,p->mPlantHealth,p->mBoard->mMainCounter);
    if(!p->mDead&&p->mPlantHealth<=0)p->Die();
}
}
