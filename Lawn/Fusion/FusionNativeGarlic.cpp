#include "../Net/NetPresentation.h"
#include "FusionEatEffect41Rules.h"
#include "FusionNativeGarlic.h"
#include "FusionNativeProjection313.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNative.h"
#include "FusionNativeZombie313Dispatch.h"
#include "FusionNativeSummon269.h"
#include "FusionNativeDefender.h"
#include "FusionDefenderRules.h"
#include "FusionRecipe.h"
#include "FusionNativePoison.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeEffects269.h"
#include "FusionMiasmaCollision41.h"
#include "FusionBasePlantRules.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativePlacement.h"
#include "FusionNativeTools268.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../Sexy.TodLib/TodFoley.h"
#include <cmath>

namespace LawnFusion
{
namespace
{
int Rows(Board* board){return board->StageHas6Rows()?6:5;}
bool CurrentBoard(Board* board)
{
    if (!board || !board->mApp || board->mApp->mBoard != board || !IsNativeFusionBoard(board) ||
        !NativeFusionBackgroundValid(uint8_t(board->mBackground))) return false;
    // Use real native grass/pool rows; row transitions preserve terrain compatibility.
    for (int row = 0; row < Rows(board); ++row)
        if (board->mPlantRow[row] != PLANTROW_NORMAL && board->mPlantRow[row] != PLANTROW_POOL) return false;
    return true;
}
bool Source41CurrentZombie(Zombie* zombie)
{
    if(!zombie||!CurrentBoard(zombie->mBoard)||zombie->mApp!=zombie->mBoard->mApp||
        zombie->mDead||zombie->mBodyHealth<=0||zombie->IsDeadOrDying()||
        zombie->mRow<0||zombie->mRow>=Rows(zombie->mBoard)||
        !std::isfinite(zombie->mPosX)||!std::isfinite(zombie->mPosY))return false;
    const auto* source=GetNativeSourceZombieData(zombie);FusionGarlicNpcPolicy41 policy;
    return source&&TryGetFusionGarlicNpcPolicy41(source->kind,policy)&&!policy.driver13;
}
bool Source41HostZombie(Zombie* zombie)
{return Source41CurrentZombie(zombie)&&!zombie->mNetGhost&&!zombie->mApp->NetIsClient()&&zombie->mApp->mGameScene==SCENE_PLAYING;}
bool MachineRow(const Zombie* z,const GarlicActionState* state=nullptr)
{const auto* d=GetNativeSourceZombieData(z);if(!state)state=GetNativeZombieGarlicData(z);return d&&state&&FusionSourceMachineRowMoving323(d->kind,*state);}
bool CurrentZombie(Zombie* zombie,const GarlicActionState* movement=nullptr)
{
    return zombie && CurrentBoard(zombie->mBoard) && zombie->mApp == zombie->mBoard->mApp &&
        !zombie->mDead && !zombie->IsDeadOrDying() && zombie->mBodyHealth > 0 && zombie->mHasHead &&
        IsNativeFusionGroundZombie(zombie) && zombie->mZombiePhase == PHASE_ZOMBIE_NORMAL &&
        zombie->mZombieHeight == HEIGHT_ZOMBIE_NORMAL && (!zombie->mMindControlled||MachineRow(zombie,movement)) &&
        !zombie->mOnHighGround && zombie->mRow >= 0 && zombie->mRow < Rows(zombie->mBoard) &&
        std::isfinite(zombie->mPosX) && std::isfinite(zombie->mPosY);
}
bool HostZombie(Zombie* zombie)
{
    bool source313=false;
    if(MachineRow(zombie))return CurrentZombie(zombie)&&!zombie->mNetGhost&&!zombie->mApp->NetIsClient()&&zombie->mApp->mGameScene==SCENE_PLAYING;
    if(NativeZombie313StatusTarget(zombie,FusionExtendedEffect313::Garlic,source313))return source313&&CurrentZombie(zombie)&&
        !zombie->mMindControlled&&zombie->mApp->mGameScene==SCENE_PLAYING;
    return CurrentZombie(zombie) && !zombie->mNetGhost && !zombie->mApp->NetIsClient() &&
        zombie->mApp->mGameScene == SCENE_PLAYING;
}
void SortingRow(Zombie* zombie, int row)
{ zombie->mRenderOrder = Board::MakeRenderOrder(RENDER_LAYER_ZOMBIE,row,4); }
bool StartRow(Zombie* zombie,GarlicActionState& state,bool playSound)
{
        const int from = zombie->mRow;
        const auto compatible = [&](int row)
        {
            return row >= 0 && row < Rows(zombie->mBoard) && zombie->mBoard->RowCanHaveZombies(row) &&
                (zombie->mBoard->mPlantRow[row] == PLANTROW_POOL) == (zombie->mBoard->mPlantRow[from] == PLANTROW_POOL);
        };
        GarlicRowPlan plan;
        if (!TryPlanFusionGarlicRow(from,Rows(zombie->mBoard),compatible(from-1),compatible(from+1),state.certainRow,plan)) return false;
        zombie->StopEating();
        if(playSound)zombie->mApp->PlayFoley(FOLEY_YUCK); // Host-only sound; presentation restore is RNG-free.
        const int target = plan.randomZeroRow == plan.randomOneRow ? plan.randomZeroRow :
            (RandRangeInt(0,1) == 0 ? plan.randomZeroRow : plan.randomOneRow);
        const float targetY = zombie->GetPosYBasedOnRow(target);
        if (!TryStartFusionGarlicRow(state,Rows(zombie->mBoard),from,target,zombie->mPosY,targetY)) return false;
        zombie->SetRow(FusionGarlicLogicalRow(state,from));
        SortingRow(zombie,FusionGarlicSortingRow(state,from));
        LawnNet::NetTrace("Fusion native Garlic row zombie=%u from=%d target=%d startY=%.9g targetY=%.9g face=%u tick=%d",
            zombie->mNetId,from,target,zombie->mPosY,targetY,state.faceTicks,zombie->mBoard->mMainCounter);
        return true;
}

bool Source41RowStart(Zombie* zombie,GarlicActionState& state)
{
    const auto* data=GetNativeSourceZombieData(zombie);FusionGarlicNpcPolicy41 policy;
    if(!data||!TryGetFusionGarlicNpcPolicy41(data->kind,policy)||policy.changeRow31==FusionGarlicVirtual41::Unsupported)return false;
    const int from=zombie->mRow,status=GetNativeFusionZombieStatus(zombie);
    // DeLayGarliced clears eatGarlic before the separate virtual67 call.
    const bool garliced=FusionSource41GarlicedAllowed(policy,status,false,false);
    int target=from;bool change=false;
    if(garliced)
    {
        zombie->StopEating();
        (void)RandRangeInt(102,103);zombie->mApp->PlayFoley(FOLEY_YUCK);
        const auto compatible=[&](int row){return row>=0&&row<Rows(zombie->mBoard)&&
            (zombie->mBoard->mPlantRow[row]==PLANTROW_POOL)==(zombie->mBoard->mPlantRow[from]==PLANTROW_POOL);};
        GarlicRowPlan plan;if(!TryPlanFusionGarlicRow(from,Rows(zombie->mBoard),compatible(from-1),compatible(from+1),state.certainRow,plan))return false;
        target=plan.randomZeroRow==plan.randomOneRow?plan.randomZeroRow:(RandRangeInt(0,1)==0?plan.randomZeroRow:plan.randomOneRow);
        change=FusionSource41GarlicChangeRowAllowed(policy,status);
    }
    if(!TryCompleteFusionSource41GarlicWait(state,Rows(zombie->mBoard),garliced,change,from,target,
        zombie->mPosY,zombie->GetPosYBasedOnRow(target)))return false;
    if(garliced&&change&&target!=from){zombie->SetRow(target);SortingRow(zombie,target);}
    LawnNet::NetTrace("Fusion source41 Garlic virtual67 zombie=%u kind=%u allowed=%d change=%d from=%d target=%d tick=%d",
        zombie->mNetId,data->kind,garliced?1:0,change?1:0,from,target,zombie->mBoard->mMainCounter);
    return true;
}
bool Source41Update(Zombie* zombie,GarlicActionState& state)
{
    if(!Source41HostZombie(zombie))return false;GarlicActionStep step;
    if(FusionGarlicLogicalRow(state,zombie->mRow)!=zombie->mRow)return false;
    if(!TryAdvanceFusionSource41GarlicAction(state,Rows(zombie->mBoard),zombie->mBoard->mPaused,
        zombie->mPosY,zombie->GetPosYBasedOnRow(zombie->mRow),step))return false;
    if(step.positionChanged){zombie->mPosY=step.positionY;zombie->mY=static_cast<int>(step.positionY);}
    if(step.rowStartDue&&!Source41RowStart(zombie,state))return false;
    return RestoreNativeGarlicPresentation(zombie,state);
}

}
bool IsNativeGarlicPlant(const Plant* plant)
{
    if (!plant || !CurrentBoard(plant->mBoard) || plant->mApp != plant->mBoard->mApp) return false;
    const auto* data = GetNativePlantData(plant);
    // Root-class identity is not the bite operation: actual global EatEffect
    // gives Silver/GoldGarlic NoEffect, while29 and1130 retain Garlic.
    if(data&&FusionUsesSource41Plant(data->kind)){
        SourceEatReaction41 reaction;
        if(TryFindSourceEatReaction41(data->kind,false,reaction)&&reaction==SourceEatReaction41::NoEffect)return false;
    }
    return data && IsFusionGarlicKind(data->kind) && GetNativeSeedForPlant(data->kind) != SEED_NONE &&
        plant->mSeedType == GetNativeSeedForPlant(data->kind);
}
bool IsNativeSource41GarlicKind(uint16_t kind)
{
    GarlicBitePlan plan;
    return GetNativeSeedForPlant(kind)!=SEED_NONE&&
        TryGetFusionSource41GarlicBitePlan(kind,0,false,plan,FusionUsesSource41Plant(kind));
}
bool IsNativeSource41GarlicPlant(const Plant* plant)
{
    const auto* data=plant?GetNativePlantData(plant):nullptr;
    return data&&CurrentBoard(plant->mBoard)&&GetNativeSeedForPlant(data->kind)!=SEED_NONE&&
        plant->mSeedType==GetNativeSeedForPlant(data->kind)&&
        IsNativeSource41GarlicKind(data->kind);
}
bool IsNativeSource41GarlicTapPlant(const Plant* plant)
{
    const auto* data=plant?GetNativePlantData(plant):nullptr;
    return data&&(data->kind==1386||data->kind==1387)&&IsNativeSource41GarlicPlant(plant);
}
bool NativeSourceFreePeaTap41WorldSupported(const Board* board)
{
    if(!NativeSourcePlantDamage41WorldSupported(board))return false;
    const auto* c=GetNativeContext(board);
    return c&&c->sourceCampaign41Enabled&&FusionCampaign41OrdinaryActorMode(c->sourceCampaign41Key.mode)&&
        c->adventure.enabled&&!c->adventureTeardown&&FindFusionCampaign41(c->sourceCampaign41Key);
}
bool IsNativeSource41FreePeaTapPlant(const Plant* p)
{
    if(IsNativeSource41GarlicTapPlant(p))return true;
    const auto* d=GetNativePlantData(p);
    return d&&SourceFreePeaTap41Kind(d->kind)&&FusionUsesSource41Plant(d->kind)&&
        CurrentBoard(p->mBoard)&&p->mSeedType==GetNativeSeedForPlant(d->kind);
}
bool InitializeNativeSourceFreePeaTap41Clock(Plant* p)
{
    const auto* d=GetNativePlantData(p);
    if(!d||!SourceFreePeaTap41Kind(d->kind)||!FusionUsesSource41Plant(d->kind))return true;
    NativePlant41Key key;
    if(!TryBindNativePlant41(p,key)||p->mDead||p->mNetGhost||key.app->NetIsClient()||
        !NativeSourceFreePeaTap41WorldSupported(key.board))return false;
    auto* clock=EditNativeAttributeClock41(p);SourceAttributeClock41 initialized;
    if(!clock||!TryInitSourceFreePeaTap41Clock(*clock,initialized))return false;
    *clock=initialized;return true;
}
namespace {
bool EmptyFreePeaAttribute41(const NativePlant41Key& key)
{
    // Effective slot41 for all4 is exact source3ED8E0 bytes C2 00 00 (RET0).
    // No assumed callback/field write, and no pointer is retained by the caller.
    return ResolveNativeAttributePlant41(key)!=nullptr;
}
}
bool UpdateNativeSourceFreePeaTap41Clock(Plant* p,float delta)
{
    const auto* d=GetNativePlantData(p);
    if(!d||!SourceFreePeaTap41Kind(d->kind)||!FusionUsesSource41Plant(d->kind))return true;
    if(p->mNetGhost||p->mApp->NetIsClient()||p->mBoard->mPaused||NativePlantDisabled363(p)||
       p->mIsAsleep||p->mSquished||p->mOnBungeeState!=NOT_ON_BUNGEE)return true;
    if(!NativeSourceFreePeaTap41WorldSupported(p->mBoard))return false;
    const auto result=AdvanceNativeAttributeClock41(p,delta,EmptyFreePeaAttribute41);
    return result==NativeAttributeStep41Result::Advanced||result==NativeAttributeStep41Result::PausedOrGhost;
}
bool QueryNativeSourceFreePeaTap41Remaining(const Plant* p,float& seconds)
{
    if(!IsNativeSource41FreePeaTapPlant(p))return false;
    const auto* d=GetNativePlantData(p);
    if(SourceFreePeaTap41Kind(d->kind))
    {if(!SourceFreePeaTap41ClockValid(d->sourceAttribute41))return false;seconds=d->sourceAttribute41.remaining;}
    else {if(p->mStateCountdown<0||p->mStateCountdown>1500)return false;seconds=p->mStateCountdown*.01f;}
    return true;
}
bool TryActivateNativeSource41Garlic(Plant* p,int slot)
{return IsNativeSource41GarlicTapPlant(p)&&TryActivateNativeSource41FreePea(p,slot);}
bool TryActivateNativeSource41FreePea(Plant* plant,int slot)
{
    if(!IsNativeSource41FreePeaTapPlant(plant)||plant->mDead||plant->mNetGhost||
       plant->mApp->NetIsClient()||plant->mBoard->mPaused||plant->mApp->mGameScene!=SCENE_PLAYING||
       !plant->mIsOnBoard||plant->mPlantHealth<=0)return false;
    const auto* data=GetNativePlantData(plant);
    const bool floatClock=SourceFreePeaTap41Kind(data->kind);
    if(floatClock)
    {
        if(!NativeSourceFreePeaTap41WorldSupported(plant->mBoard)||!SourceFreePeaTap41Ready(data->sourceAttribute41))return false;
    }
    else if(plant->mStateCountdown!=0)return false;
    if(!NativePlantInteractionSlotActive(plant->mBoard,slot))return false;
    const auto* recipe=FindFusionRecipe(data->kind,0);
    uint16_t result=0;
    if(floatClock){if(!TryGetSourceFreePeaTap41Result(data->kind,result))return false;}
    else result=data->kind==1386?1387:1388;
    if(!FusionUsesSource41Plant(result))return false;
    if(!recipe||recipe->result!=result||GetNativeSeedForPlant(result)==SEED_NONE)return false;
    NativePlantData incoming;incoming.kind=0;incoming.packetId=data->packetId;
    incoming.owner=data->owner;incoming.randomOrigin=data->randomOrigin;
    const uint16_t oldId=plant->mNetId;const uint32_t oldToken=data->instanceToken;
    NativePlant41Key generation;
    if(floatClock&&!TryBindNativePlant41(plant,generation))return false;
    auto* app=plant->mApp;auto* board=plant->mBoard;
    const auto serial=GetNativeContextLifetimeSerial41(board);
    const auto epoch=GetNativeContext(board)->epoch;
    // The source mouse operation supplies virtual Pea0 to the same CheckMix
    // transaction. It consumes no SeedPacket and has no sun/coin debit.
    auto* child=TryPlaceNativeFusionPlant(board,plant->mPlantCol,plant->mRow,incoming,oldId,
        -1,oldToken); // Authored virtual input: no SeedPacket is spent, creator provenance stays intact.
    // Parent may have been retired by the shared transaction. Validate the
    // captured Board lifetime before inspecting its returned child or logging.
    if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||
       !GetNativeContext(board)||GetNativeContext(board)->epoch!=epoch)return false;
    NativePlant41Key childGeneration;
    if(!child||child->mDead||(floatClock&&(!TryBindNativePlant41(child,childGeneration)||childGeneration.kind!=result)))return false;
    const auto* bound=GetNativePlantData(child);
    if(floatClock)
    {
        float remaining=-1.f;
        if(!QueryNativeSourceFreePeaTap41Remaining(child,remaining))
        {const auto* target=GetNativePlantData(child);if(!target||SourceFreePeaTap41Kind(target->kind))return false;}
        LawnNet::NetTrace("Fusion FreePea41 tap old=%u token=%u child=%u token=%u kind=%u attributeRemaining=%.9g nativeCooldown=%d sun=%d coins=%d slot=%d",
            oldId,oldToken,child->mNetId,bound?bound->instanceToken:0,result,remaining,child->mStateCountdown,board->mSunMoney,GetNativeContext(board)->money,slot);
    }
    else LawnNet::NetTrace("Fusion Garlic41 tap old=%u token=%u child=%u token=%u kind=%u cooldown=%d sun=%d coins=%d slot=%d",
        oldId,oldToken,child->mNetId,bound?bound->instanceToken:0,result,child->mStateCountdown,board->mSunMoney,GetNativeContext(board)->money,slot);
    return true;
}
bool CanBeginNativeGarlicBite(Zombie* zombie, Plant* victim, const GarlicActionState& state)
{
    return IsNativeGarlicPlant(victim) && HostZombie(zombie) && !NativeSummon269RejectStatus(zombie) && zombie->mBoard == victim->mBoard &&
        !zombie->mBoard->mPaused && !zombie->IsImmobilizied() && !victim->mDead && !victim->mNetGhost &&
        victim->mIsOnBoard && victim->mPlantHealth > 0 && victim->mPlantCol >= 0 &&
        victim->mPlantCol < victim->mBoard->GetColumnCount() && victim->mRow == zombie->mRow &&
        ValidateFusionGarlicAction(state,Rows(zombie->mBoard)) &&
        (state.phase==GarlicActionPhase::Idle || (state.policy==FusionGarlicPolicy::Source41&&!state.waitTicks));
}
NativeGarlicBiteResult BeginNativeGarlicBite(Zombie* zombie, Plant* victim, GarlicActionState& state, int& damage)
{
    if (!IsNativeGarlicPlant(victim)) return NativeGarlicBiteResult::NotGarlic;
    if (!CanBeginNativeGarlicBite(zombie,victim,state)) return NativeGarlicBiteResult::HandledBlocked;
    const auto* data = GetNativePlantData(victim);
    if (!TryBeginFusionGarlicAction(data->kind,GetNativeDefenderPotKind(victim),Rows(zombie->mBoard),state,damage))
        return NativeGarlicBiteResult::HandledBlocked;
    LawnNet::NetTrace("Fusion native Garlic begin zombie=%u plant=%u kind=%u damage=%d certain=%d wait=%u tick=%d",
        zombie->mNetId,victim->mNetId,data->kind,damage,state.certainRow?1:0,state.waitTicks,zombie->mBoard->mMainCounter);
    return NativeGarlicBiteResult::Started;
}
NativeGarlicBiteResult BeginNativeSource41GarlicBite(Zombie* zombie,Plant* victim,int& damage,bool reduced,bool poisonAlreadyApplied)
{
    if(!IsNativeSource41GarlicPlant(victim))return NativeGarlicBiteResult::NotGarlic;
    const auto* plantData=GetNativePlantData(victim);
    // EatEffect708350: Poison10 precedes virtual66, even when that virtual
    // is a source empty override. Never substitute AddPoisonLevel.
    if(!poisonAlreadyApplied&&(plantData->kind==1278||plantData->kind==1323))
    {
        if(!zombie||!zombie->mApp||zombie->mApp->mBoard!=victim->mBoard||zombie->mBoard!=victim->mBoard||
           zombie->mNetGhost||zombie->mApp->NetIsClient()||zombie->mDead||victim->mDead||victim->mNetGhost||
           !victim->mIsOnBoard||zombie->mBoard->mPaused||!NativeSourcePlantDamage41WorldSupported(zombie->mBoard))return NativeGarlicBiteResult::HandledBlocked;
        auto* app=zombie->mApp;auto* board=zombie->mBoard;const auto serial=GetNativeContextLifetimeSerial41(board);
        const auto zuid=board->mZombies.DataArrayGetID(zombie),puid=board->mPlants.DataArrayGetID(victim);
        if(!SetNativePoison41(zombie,10.f))return NativeGarlicBiteResult::HandledBlocked;
        if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||
           board->mZombies.DataArrayTryToGet(zuid)!=zombie||board->mPlants.DataArrayTryToGet(puid)!=victim)return NativeGarlicBiteResult::HandledBlocked;
        plantData=GetNativePlantData(victim);if(!plantData)return NativeGarlicBiteResult::HandledBlocked;
    }
    if(!Source41HostZombie(zombie)||zombie->mBoard!=victim->mBoard||zombie->mBoard->mPaused||
        victim->mDead||victim->mNetGhost||!victim->mIsOnBoard||victim->mPlantHealth<=0||victim->mRow!=zombie->mRow||
        victim->mPlantCol<0||victim->mPlantCol>=victim->mBoard->GetColumnCount())return NativeGarlicBiteResult::HandledBlocked;
    const auto* source=GetNativeSourceZombieData(zombie);FusionGarlicNpcPolicy41 policy;
    const auto* existing=GetNativeZombieGarlicData(zombie);
    const bool changing=existing&&existing->policy==FusionGarlicPolicy::Reference231&&existing->phase==GarlicActionPhase::Moving;
    if(!TryGetFusionGarlicNpcPolicy41(source->kind,policy)||!FusionSource41EatGarlicAllowed(policy,
        GetNativeFusionZombieStatus(zombie),source->beforeDying,changing,existing&&existing->waitTicks))return NativeGarlicBiteResult::HandledBlocked;
    auto* state=GetOrCreateNativeZombieGarlicData(zombie,FusionGarlicPolicy::Source41);
    if(!state||!TryBeginFusionSource41GarlicAction(plantData->kind,GetNativeDefenderPotKind(victim),reduced,
        Rows(zombie->mBoard),*state,damage,true))return NativeGarlicBiteResult::HandledBlocked;
    (void)RandRangeInt(8,9);
    LawnNet::NetTrace("Fusion source41 Garlic virtual66 zombie=%u kind=%u plant=%u sourceKind=%u damage=%d wait=%u tick=%d",
        zombie->mNetId,source->kind,victim->mNetId,plantData->kind,damage,state->waitTicks,zombie->mBoard->mMainCounter);
    return NativeGarlicBiteResult::Started;
}
bool RestoreNativeGarlicPresentation(Zombie* zombie, const GarlicActionState& state)
{
    if(state.policy==FusionGarlicPolicy::Source41)
    {
        if(!Source41CurrentZombie(zombie)||!ValidateFusionGarlicAction(state,Rows(zombie->mBoard))||
            FusionGarlicLogicalRow(state,zombie->mRow)!=zombie->mRow||!zombie->mApp->ReanimationTryToGet(zombie->mBodyReanimID))return false;
        zombie->ShowYuckyFace(state.faceTicks!=0);SortingRow(zombie,zombie->mRow);return true;
    }
    if (!FusionGarlicActionActive(state))
    {
        if (!zombie || !zombie->mBoard || !ValidateFusionGarlicAction(state,Rows(zombie->mBoard)) || !zombie->mApp ||
            !IsNativeFusionBoard(zombie->mBoard) || !zombie->mApp->ReanimationTryToGet(zombie->mBodyReanimID)) return false;
        zombie->ShowYuckyFace(false);
        SortingRow(zombie,zombie->mRow);
        return true;
    }
    if (!CurrentZombie(zombie,&state) || !ValidateFusionGarlicAction(state,Rows(zombie->mBoard)) ||
        FusionGarlicLogicalRow(state,zombie->mRow) != zombie->mRow || !zombie->mApp->ReanimationTryToGet(zombie->mBodyReanimID)) return false;
    // The native mYuckyFace flag also stops movement/attacks. Source reaction
    // images are adopted directly so they cannot activate that Classic clock.
    zombie->ShowYuckyFace(state.faceTicks != 0);
    SortingRow(zombie,FusionGarlicSortingRow(state,zombie->mRow));
    return true;
}
bool BeginNativeGarlicEffect(Zombie* zombie,uint16_t waitTicks,bool certainRow)
{
    if (!HostZombie(zombie) || NativeSummon269RejectStatus(zombie) || zombie->mBoard->mPaused || zombie->IsImmobilizied()) return false;
    auto* state=GetOrCreateNativeZombieGarlicData(zombie);
    if (!state || !TryBeginFusionGarlicTimedAction(Rows(zombie->mBoard),waitTicks,certainRow,*state)) return false;
    zombie->StopEating();
    LawnNet::NetTrace("Fusion native Garlic skill zombie=%u wait=%u certain=%d tick=%d",zombie->mNetId,waitTicks,certainRow?1:0,zombie->mBoard->mMainCounter);
    return true;
}
bool BeginNativeSourceGarliced41(Zombie* zombie,bool certainRow)
{
    if(!zombie||!CurrentBoard(zombie->mBoard)||zombie->mDead||zombie->mNetGhost||
       zombie->mApp->NetIsClient()||zombie->mBoard->mPaused)return false;
    const auto*source=GetNativeSourceZombieData(zombie);FusionGarlicNpcPolicy41 policy;
    if(!source||!TryGetFusionGarlicNpcPolicy41(source->kind,policy)||
       (policy.garliced67==FusionGarlicVirtual41::Base&&policy.changeRow31==FusionGarlicVirtual41::Unsupported))return false;
    const auto*old=GetNativeZombieGarlicData(zombie);
    const bool changing=old&&(old->targetRow>=0||(old->policy==FusionGarlicPolicy::Reference231&&old->phase==GarlicActionPhase::Moving));
    if(!FusionSource41GarlicedAllowed(policy,GetNativeFusionZombieStatus(zombie),old&&old->waitTicks,changing))return true;
    if(!Source41HostZombie(zombie))return false;
    auto*state=GetOrCreateNativeZombieGarlicData(zombie,FusionGarlicPolicy::Source41);
    if(!state||!ValidateFusionGarlicAction(*state,Rows(zombie->mBoard)))return false;
    // Execute the existing source row continuation now, without advancing a wait clock.
    auto next=*state;next.policy=FusionGarlicPolicy::Source41;next.phase=GarlicActionPhase::Waiting;
    next.waitTicks=1;next.certainRow=certainRow;*state=next;
    return Source41RowStart(zombie,*state)&&RestoreNativeGarlicPresentation(zombie,*state);
}
bool BeginNativeGarliced(Zombie* zombie,bool certainRow)
{
    if(!HostZombie(zombie)||NativeSummon269RejectStatus(zombie)||zombie->mBoard->mPaused)return false;
    auto* state=GetOrCreateNativeZombieGarlicData(zombie);
    if(!state||!TryBeginFusionGarlicTimedAction(Rows(zombie->mBoard),1,certainRow,*state))return false;
    return StartRow(zombie,*state,false)&&RestoreNativeGarlicPresentation(zombie,*state);
}
bool UpdateNativeGarlicAction(Zombie* zombie, GarlicActionState& state, float speed)
{
    if(state.policy==FusionGarlicPolicy::Source41)return Source41Update(zombie,state);
    if (!HostZombie(zombie) || !std::isfinite(speed) || speed < 0 || !zombie->mApp->ReanimationTryToGet(zombie->mBodyReanimID)) return false;
    if (FusionGarlicLogicalRow(state,zombie->mRow) != zombie->mRow) return false;
    GarlicActionStep step;
    if (!TryAdvanceFusionGarlicAction(state,Rows(zombie->mBoard),zombie->mBoard->mPaused,
        zombie->IsImmobilizied()?0.0f:speed,step)) return false;
    if (step.rowStartDue)
    {if(!StartRow(zombie,state,true))return false;}
    else if (step.positionChanged)
    {
        zombie->mPosY = step.positionY; zombie->mY = static_cast<int>(step.positionY);
        if (step.rowFinished)
        {
            zombie->SetRow(step.targetRow);
            LawnNet::NetTrace("Fusion native Garlic moved zombie=%u row=%d y=%.9g face=%u tick=%d",
                zombie->mNetId,zombie->mRow,zombie->mPosY,state.faceTicks,zombie->mBoard->mMainCounter);
        }
    }
    return RestoreNativeGarlicPresentation(zombie,state);
}
bool BeginNativeSourceRowDuration313(Zombie* z,float seconds)
{
    // Source380C50/385130: same adjacent-row/terrain policy and coroutine,
    // with NO Garlic face, sound, waiting bite, or stock body-track changes.
    if(!z||!CurrentBoard(z->mBoard)||z->mDead||z->mNetGhost||z->mApp->NetIsClient()||z->mBoard->mPaused||
       !CanApplyNativeFusionGameplay(z->mBoard)||!std::isfinite(seconds)||seconds<=0||seconds>100)return false;
    auto* state=GetOrCreateNativeZombieGarlicData(z);const int rows=Rows(z->mBoard),from=z->mRow;
    if(!state||!ValidateFusionGarlicAction(*state,rows)||state->phase!=GarlicActionPhase::Idle||from<0||from>=rows)return false;
    const auto compatible=[&](int row){return row>=0&&row<rows&&
        (z->mBoard->mPlantRow[row]==PLANTROW_POOL)==(z->mBoard->mPlantRow[from]==PLANTROW_POOL);};
    GarlicRowPlan plan;if(!TryPlanFusionGarlicRow(from,rows,compatible(from-1),compatible(from+1),false,plan))return false;
    // Full validation precedes the sole actual native RNG draw.
    GarlicActionState probe=*state;
    if(!TryStartFusionSourceRowDuration313(probe,rows,from,plan.randomZeroRow,z->mPosY,z->mPosY,seconds))return false;
    const int target=plan.randomZeroRow==plan.randomOneRow?plan.randomZeroRow:
        (RandRangeInt(0,1)==0?plan.randomZeroRow:plan.randomOneRow);
    const float y=z->GetPosYBasedOnRow(target);
    if(!TryStartFusionSourceRowDuration313(*state,rows,from,target,z->mPosY,y,seconds))return false;
    z->SetRow(FusionGarlicLogicalRow(*state,from));SortingRow(z,FusionGarlicSortingRow(*state,from));return true;
}
bool MoveNativeSourceZombieToRow41(Zombie*z,int target)
{
 if(!z||!CurrentBoard(z->mBoard)||z->mDead||z->mNetGhost||z->mApp->NetIsClient()||!CanApplyNativeFusionGameplay(z->mBoard)||target<0||target>=Rows(z->mBoard)||!GetNativeSourceZombieData(z))return false;
 const auto*s=GetNativeZombieGarlicData(z);if(s&&s->phase!=GarlicActionPhase::Idle)return false;
 const int from=z->mRow;if(from<0||from>=Rows(z->mBoard)||(z->mBoard->mPlantRow[target]==PLANTROW_POOL)!=(z->mBoard->mPlantRow[from]==PLANTROW_POOL))return false;
 const float dy=z->GetPosYBasedOnRow(target)-z->GetPosYBasedOnRow(from);if(!std::isfinite(z->mPosY+dy))return false;z->mPosY+=dy;z->mY=int(z->mPosY);z->SetRow(target);SortingRow(z,target);return true;
}
bool MoveNativeSourceAdjacentRow41(Zombie* z,bool logicalOnly,bool terrainAtSourceColumn)
{
    if(!z||!CurrentBoard(z->mBoard)||z->mDead||z->mNetGhost||z->mApp->NetIsClient()||
       z->mBoard->mPaused||!CanApplyNativeFusionGameplay(z->mBoard)||!std::isfinite(z->mPosY))return false;
    const auto* source=GetNativeSourceZombieData(z);
    if(!source||!FusionUsesSource41Zombie(source->kind))return false;
    float axisX=0,axisY=0,shadowX=0,shadowY=0;if(terrainAtSourceColumn&&!NativeSourcePoint313(z,"Shadow",shadowX,shadowY))return false;
    const int column=terrainAtSourceColumn?int((shadowX+5.6f)/1.35f):0;
    if(logicalOnly&&(z->mZombieType!=ZOMBIE_NORMAL||!NativeSourcePoint313(z,"axis",axisX,axisY)))return false;
    const auto* state=GetNativeZombieGarlicData(z);const int rows=Rows(z->mBoard),from=z->mRow;
    // The source instant move owns no Garlic timer/face. A previously accepted
    // row coroutine is an explicit unsupported overlapping operation.
    if(from<0||from>=rows||(state&&(!ValidateFusionGarlicAction(*state,rows)||state->phase!=GarlicActionPhase::Idle)))return false;
    const auto water=[&](int row){return terrainAtSourceColumn?(column>=0&&column<z->mBoard->GetColumnCount()&&z->mBoard->IsPoolSquare(column,row)):z->mBoard->mPlantRow[row]==PLANTROW_POOL;};
    const auto compatible=[&](int row){return row>=0&&row<rows&&water(row)==water(from);};
    GarlicRowPlan plan;if(!TryPlanFusionGarlicRow(from,rows,compatible(from-1),compatible(from+1),false,plan))return false;
    const int target=plan.randomZeroRow==plan.randomOneRow?plan.randomZeroRow:
        (RandRangeInt(0,1)==0?plan.randomZeroRow:plan.randomOneRow);
    if(logicalOnly){if(target==from)return true;z->SetRow(target);SortingRow(z,target);return SetNativeSourceAxis313(z,axisX,axisY);}
    const float dy=z->GetPosYBasedOnRow(target)-z->GetPosYBasedOnRow(from);
    if(!std::isfinite(z->mPosY+dy))return false;
    z->mPosY+=dy;z->mY=int(z->mPosY);z->SetRow(target);SortingRow(z,target);return true;
}
#include "FusionSourceGarlicDoom41.inc"
void NativeGarlicHealthChanged(Plant* plant)
{
    if (!IsNativeGarlicPlant(plant) || plant->mDead || plant->mNetGhost || plant->mApp->NetIsClient()) return;
    auto* data = GetNativePlantData(plant);
    if (data->kind == 1130) return; //1130 retains its source pot appearance.
    uint8_t stage = data->damageStage;
    if (TryGetFusionDefenderDamageStage(plant->mPlantHealth,plant->mPlantMaxHealth,stage,stage)) data->damageStage = stage;
}
}
