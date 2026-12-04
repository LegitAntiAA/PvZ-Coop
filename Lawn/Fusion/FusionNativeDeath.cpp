#include "FusionNativePainting210_41.h"
#include "FusionNativeLaserUmbrella937_41.h"
#include "FusionNativeUltimatePortalNut945_41.h"
#include "FusionNativeVector219_41.h"
#include "FusionNativeMagnetNut1279_41.h"
#include "FusionNativeUltimateGatling927_41.h"
#include "FusionNativeSuperMachineNut1151_41.h"
#include "FusionNativeCattailLour926_41.h"
#include "FusionNativeSquashRemainder41.h"
#include "FusionNativeMagnetSquashNut5008_41.h"
#include "FusionNativeThreeSquash1047_41.h"
#include "FusionNativeCabbageCaltrop1417_41.h"
#include "FusionNativeCornCaltrop1337_41.h"
#include "FusionNativeCaltropPot1372_41.h"
#include "FusionNativeKelpMine1232_41.h"
#include "FusionNativePotTail41.h"
#include "FusionSourceSnowBird4001_41.h"
#include "FusionNativeElementWallNut41.h"
#include "FusionNativeTemporalWallNut41.h"
#include "FusionNativePotMove41.h"
#include "FusionNativeCornUmbrella41.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeDefender.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeEffects269.h"
#include "FusionNativeVisual.h"
#include "FusionNativeReactive41.h"
#include "FusionNativeSummonPlants269.h"
#include "FusionNativeDeath.h"
#include "FusionNativeBasePlants.h"
#include "FusionNativeSeaLantern267.h"
#include "FusionNativeLantern41.h"
#include "FusionNativeFurnace41.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNative.h"
#include "FusionNativeAbyssSword300_41.h"
#include "FusionNativeGoldTorch932_41.h"
#include "FusionNativeBlackHoleTorch313_41.h"
#include "FusionNativePudding218_41.h"
#include "FusionNativeUltimateTorch41.h"
#include "FusionNativeLastPlants269.h"
#include "FusionNativeCompanions269.h"
#include "FusionNativeWorldActors269.h"
#include "FusionNativeLaserConnections269.h"
#include "FusionNativeRemainingPlants269.h"
#include "FusionNativePlacement.h"
#include "FusionCherryRules.h"
#include "FusionPotatoRules.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativeAction266.h"
#include "FusionNativeWater268.h"
#include "FusionNativeEquipment268.h"
#include "FusionNativeExtras268.h"
#include "FusionNativeSummon269.h"
#include "FusionNativeStar269.h"
#include "FusionNativeDoom269.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../GridItem.h"
#include "../Net/NetCommon.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include "../../Resources.h"
#include "../../Sexy.TodLib/TodFoley.h"
#include "../../Sexy.TodLib/TodParticle.h"

namespace LawnFusion
{
namespace
{
bool HostCanonicalBoard(Board* board)
{
    const auto* context = GetNativeContext(board);
    return context && board->mApp && board->mApp->mBoard == board && !board->mApp->NetIsClient() &&
        board->mApp->mGameScene == SCENE_PLAYING && context->selection.State().phase == FusionBankPhase::Playing &&
        NativeFusionBackgroundValid(static_cast<uint8_t>(board->mBackground)) && board->mBoardFadeOutCounter < 0 &&
        !board->mApp->GetDialog(DIALOG_ALMANAC);
}
bool HostGameplay(Board* board)
{ return HostCanonicalBoard(board) && !board->HasLevelAwardDropped(); }
NativePlantData* HostPlant(Plant* plant, bool removing)
{
    if (!plant || !HostCanonicalBoard(plant->mBoard) || plant->mApp != plant->mBoard->mApp ||
        plant->mNetGhost || !plant->mIsOnBoard || plant->mDead != removing ||
        !plant->mBoard->IsValidGridCell(plant->mPlantCol,plant->mRow)) return nullptr;
    auto* data = GetNativePlantData(plant); // Validates the actual DataArray generation, even after mDead.
    return data && GetNativeSeedForPlant(data->kind) == plant->mSeedType ? data : nullptr;
}
bool MakeBlast(Plant* plant, uint16_t kind, bool threshold, NativeBlastSpec& spec)
{
    return TryMakeFusionDeathBlast(kind,plant->mBoard->GetCellCenterX(plant->mPlantCol,plant->mRow),
        plant->mBoard->GridToPixelY(plant->mPlantCol,plant->mRow)+50,plant->mRow,threshold,spec);
}
void BlastEffects(Board* board, const NativeBlastSpec& spec)
{
    const bool cherry = spec.policy == FusionDeathBlastPolicy::Cherry;
    const auto effect = cherry ? PARTICLE_POWIE : PARTICLE_POTATO_MINE;
    const int order = cherry ? static_cast<int>(RENDER_LAYER_TOP) :
        Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,spec.row,0);
    const float x = static_cast<float>(spec.centerX), y = static_cast<float>(spec.centerY);
    board->mApp->AddTodParticle(x,y,order,effect);
    LawnNet::NetBroadcastParticle(board->mApp,x,y,order,effect);
    if (cherry)
    {
        board->mApp->PlayFoley(FOLEY_CHERRYBOMB);
        board->mApp->PlayFoley(FOLEY_JUICY);
    }
    else board->mApp->PlaySample(Sexy::SOUND_POTATO_MINE);
    if (spec.shake) board->ShakeBoard(3,-4);
}
}

void HealNativeCherryNutFromBlast(Board* board, double centerX, double centerY, int row)
{
    NativeBlastSpec spec;
    spec.centerX = centerX; spec.centerY = centerY; spec.row = row;
    // This is a continuation, also used by source2 after its zombie-damage loop.
    // A last kill may already have awarded the level; accepted healing still runs.
    if (!HostCanonicalBoard(board) || !FusionDeathBlastValid(spec) || spec.row>=GetNativeFusionRowCount(board)) return;
    Plant* receiver = nullptr;
    while (board->IteratePlants(receiver))
    {
        auto* data = HostPlant(receiver,false);
        if (!data || data->kind != 1003 || receiver->mPlantHealth <= 0) continue;
        const int overlaps = FusionCherryNutHealOverlapCount(spec,
            board->GetCellCenterX(receiver->mPlantCol,receiver->mRow),
            board->GridToPixelY(receiver->mPlantCol,receiver->mRow)+50,receiver->mRow);
        for (int i = 0; i < overlaps; ++i)
        {
            const int before = receiver->mPlantHealth;
            int after = before;
            if (!TryApplyFusionDeathHeal(before,receiver->mPlantMaxHealth,1000,after)) break;
            receiver->mPlantHealth = after;
            // Native nut/source art consumes the real HP; no independent health or visual clock.
            LawnNet::NetTrace("Fusion native Death heal id=%u token=%u kind=1003 collider=%d before=%d after=%d max=%d tick=%d",
                receiver->mNetId,data->instanceToken,i,before,after,receiver->mPlantMaxHealth,board->mMainCounter);
        }
    }
}

void ApplyNativeFusionBlast(Board* board, const NativeBlastSpec& spec)
{
    if (CanStartNativeFusionBlast(board,spec)) ContinueNativeFusionBlast(board,spec);
}

bool CanStartNativeFusionBlast(Board* board, const NativeBlastSpec& spec)
{
    return HostGameplay(board) && FusionDeathBlastValid(spec) && spec.row<GetNativeFusionRowCount(board);
}

void ContinueNativeFusionBlast(Board* board, const NativeBlastSpec& spec)
{
    if (!HostCanonicalBoard(board) || !FusionDeathBlastValid(spec) || spec.row>=GetNativeFusionRowCount(board)) return;
    Zombie* zombie = nullptr;
    while (board->IterateZombies(zombie))
    {
        if (zombie->mDead || zombie->mNetGhost || NativeWater268ZombieCaptured(zombie) || !IsNativeFusionGroundZombie(zombie) ||
            zombie->mMindControlled || !FusionDeathBlastAffectsRow(spec,zombie->mRow)) continue;
        const auto rect = zombie->GetZombieRect();
        if (!FusionDeathBlastRectOverlaps(spec,rect.mX,rect.mY,rect.mWidth,rect.mHeight)) continue;
        if (spec.policy == FusionDeathBlastPolicy::Cherry) ApplyNativeFusionCherryDamage(zombie);
        else if (FusionPotatoCanDamage(zombie->IsFlying() ? 10 : zombie->IsDeadOrDying() ? 1 : 0,
            zombie->mRow == spec.row,zombie->mMindControlled)) ApplyNativeFusionPotatoDamage(zombie,spec.damage);
    }
    if (spec.policy == FusionDeathBlastPolicy::Cherry)
    {
        const FusionCherryArea area{spec.centerX,spec.centerY};
        GridItem* item = nullptr;
        while (board->IterateGridItems(item))
            if (!item->mDead && item->mGridItemType == GRIDITEM_LADDER &&
                board->IsValidGridCell(item->mGridX,item->mGridY) && FusionDeathBlastAffectsRow(spec,item->mGridY) &&
                FusionCherryLadderOverlaps(area,board->GetCellCenterX(item->mGridX,item->mGridY),
                    board->GridToPixelY(item->mGridX,item->mGridY)+50)) item->GridItemDie();
        HealNativeCherryNutFromBlast(board,spec.centerX,spec.centerY,spec.row);
    }
    BlastEffects(board,spec);
    LawnNet::NetTrace("Fusion native Death blast policy=%d row=%d center=%.6f,%.6f damage=%d shake=%d tick=%d awarded=%d",
        static_cast<int>(spec.policy),spec.row,spec.centerX,spec.centerY,spec.damage,spec.shake ? 1 : 0,
        board->mMainCounter,board->HasLevelAwardDropped() ? 1 : 0);
}

void NativePlantHealthChangedForDeath(Plant* plant)
{
    if (!plant || !HostGameplay(plant->mBoard)) return;
    auto* data = HostPlant(plant,false);
    if (!data || (data->kind != 1010 && data->kind != 1190)) return;
    if((data->kind==1010||data->kind==1190)&&FusionUsesSource41Plant(data->kind)){
        int raw=0;if(!TryConsumeFusionPotatoNutThreshold(plant->mPlantHealth,plant->mPlantMaxHealth,data->deathEventFlags,raw)||!raw)return;
        float x=0,y=0;if(GetNativeSourcePlantNodePoint(plant,"",x,y)){
            (void)ApplyNativeSourcePotatoArea41(plant->mBoard,x,y,plant->mRow,raw,data->kind);
            SpawnNativeSourceEffect269(plant->mBoard,8,x,y,plant->mRenderOrder,true);
            LawnNet::NetPlaySourceSound284(plant->mApp,47,.5f,1.f);
        }return;
    }
    NativeBlastSpec spec;
    if (!MakeBlast(plant,data->kind,true,spec)) return;
    int damage = 0;
    if (!TryConsumeFusionPotatoNutThreshold(plant->mPlantHealth,plant->mPlantMaxHealth,data->deathEventFlags,damage) || !damage) return;
    // Consume before the synchronous effect; lethal low500 precedes the later death1800.
    LawnNet::NetTrace("Fusion native Death threshold id=%u token=%u kind=1010 hp=%d flags=%u damage=%d tick=%d",
        plant->mNetId,data->instanceToken,plant->mPlantHealth,data->deathEventFlags,damage,plant->mBoard->mMainCounter);
    ApplyNativeFusionBlast(plant->mBoard,spec);
}

void NativePlantRemoving(Plant* plant, int sourceReason)
{
    RemoveNativeSourcePaintingTarget210_41(plant);
    RetainNativeSourcePortalNut945Owner41(plant);
    RemoveNativeSourceVector219_41(plant); // Vector.DieEventMustExecute, every removal reason.
    RetainNativeSourceAbyssSword300Damage41(plant);
    RemoveNativeSourceCattailLour926_41(plant);
    NativeSourceFlyingThree962Removing41(plant,sourceReason);
    RemoveNativeSourceUltimateTorch41(plant);
    RemoveNativeSourcePudding218_41(plant);
    RemoveNativeSourceBlackHoleTorch313_41(plant);
    RemoveNativeSourceGoldTorch932_41(plant);
    RemoveNativeSourceSquashRemainder41(plant);
    RemoveNativeSourceMagnetNut1279_41(plant);
    RemoveNativeSourceMagnetNut5008_41(plant);
    RemoveNativeSourceCaltropPot1372_41(plant);
    RemoveNativeSourceCornCaltrop1337_41(plant);
    RemoveNativeSourceCabbageCaltrop1417_41(plant);
    SourceSnowBird4001Removing41(plant,sourceReason);
    RemoveNativeSourceElementWallNut41(plant);
    RemoveNativeSourceTemporalWallNut41(plant);
    NativeSourcePotTailRemoving41(plant,sourceReason);
    ApplyNativeSourcePotEffectsRemoving41(plant); // Actual unconditional Pot.Must54, including existing relocation/Mix removal.
    RemoveNativeSourceSeaPot1460_41(plant); // Actual SeaPot.Must invokes base Pot first, then removes water.
    RemoveNativeSourceBloverMine1426_41(plant); // Actual unconditional Must removes Event19 listener.
    NativeSourceDeathMine983Removing41(plant,sourceReason);
    NativeSourcePotatoPuff1170Removing41(plant,sourceReason);
    RemoveNativeSourceKelpMine1232_41(plant);
    NativeSourcePeaMine1007Removing41(plant,sourceReason);
    NativeSourceGraveRemoving41(plant,sourceReason);
    NativeSourceCornUmbrellaRemoving41(plant);
    NativeSourceLanternPea41Removing(plant);
    RemoveNativeSourceBigSniper946Lines41(plant);
    RemoveNativeSourceBigNutFixedKnockBack41(plant);
    RemoveNativeSourcePlantDamageDictionary41(plant);
    RemoveNativeSourcePlantListOrder41(plant);
    RemoveNativeSourceUltimateGatling927_41(plant);
    RemoveNativeSourcePlantShootListener41(plant,sourceReason);
    NativeSourceSPThree41Removing(plant,sourceReason); // Actual virtual53 then virtual54; Board-lifetime tails survive owner retirement.
    NativeSourceDrone939DieEvent41(plant,sourceReason);
    NativeSourcePeaMineGatling41Removing(plant,sourceReason); // Own virtual53, including source shovel7.
    NativeSourceBloverGatling41Removing(plant); // Own unconditional Must54 clears only its reciprocal followed reference.
    NativeSourceDragonPotDeath41(plant,sourceReason);
    NativeSourceSuperMachineNut1151DeathMust41(plant);
    NativeSourceIfvPumpkinDeathMust41(plant,sourceReason); // Actual unconditional slot54, before reason-dependent effects.
    NativeSourceHypnoPumpkinDeathMust41(plant,sourceReason);
    if(const auto*d=GetNativePlantData(plant);d&&FusionUsesSource41Plant(d->kind)&&SourcePlainPlant41Kind(d->kind))return;

    NativeSourceUltimatePlantern949Removing41(plant,sourceReason); // Actual virtual53 before Plantern.Must54 removes its footprint.
    RemoveNativeSourceLantern41(plant);
    NativeReactive41Removing(plant,sourceReason);
    NativeSourceChomper41Removing(plant,sourceReason);
    // Identity cleanup is unconditional; source damage/release effects retain
    // the same explicit removal-reason policy as the existing death families.
    RemoveNativeSourceScaredyPot41(plant);
    NativeSourceTangle41Removing(plant);
    NativeFurnace41Removing(plant);
    if(const auto* data=GetNativePlantData(plant);data&&data->kind==900)
        NativeLastPlants269Removing(plant,sourceReason);
    NativeSummon269PlantRemoving(plant);
    NativeSummonPlants269Removing(plant,sourceReason);
    NativeRemaining269PlantRemoving(plant,sourceReason);
    NativeFertilize269PlantRemoving(plant);
    NativeCompanions269PlantRemoving(plant,sourceReason);
    NativeSourceLaser937Removing41(plant);
    DisconnectNativeLaser269(plant);
    NativeLaserConnections269PlantRemoving(plant);
    NativeStar269PlantRemoving(plant,FusionDeathReasonHasEffects(sourceReason)?sourceReason:255);
    NativeDoom269PlantRemoving(plant,sourceReason);
    if (plant) NativeEquipmentPlantRemoving(plant,sourceReason);
    if(NativeSourceSquashLeafRemoving41(plant,sourceReason))return;
    if (!FusionDeathReasonHasEffects(sourceReason) || !plant || !HostGameplay(plant->mBoard)) return;
    NativeWater268PlantRemoving(plant,sourceReason);
    NativeExtras268PlantRemoving(plant,sourceReason);
    NativeFireActionPlantRemoving(plant,sourceReason);
    NativeBatchPlantRemoving(plant,sourceReason);
    const auto* data = HostPlant(plant,true);
    // Source ContactMine only invokes its concrete continuation after a
    // real contact Die0. Ordinary death must not inherit legacy spawn/blast.
    if(data&&FusionUsesSource41Plant(data->kind)&&(data->kind==1170||SourceContactMine41Kind(data->kind)))return;
    if(data&&FusionUsesSource41Plant(data->kind)&&(data->kind==1003||data->kind==1010||data->kind==1190||data->kind==1236||data->kind==234)){
        float x=0,y=0;if(!GetNativeSourcePlantNodePoint(plant,"",x,y))return;
        const auto kind=data->kind;const int row=plant->mRow,col=plant->mPlantCol,order=plant->mRenderOrder;
        auto* board=plant->mBoard;auto* app=plant->mApp;
        if(kind==234){
            if(auto*c=GetNativeContext(board)){const float next=c->sourcePoints+500.f;if(std::isfinite(next))c->sourcePoints=next;}
            SpawnNativeSourceEffect269(board,106,x,y,order,true);LawnNet::NetPlaySourceSound284(app,125,.5f,1.f);
        }else if(kind==1003){
            y-=float(.5*GetNativeFusionPixelsY(board));
            (void)ApplyNativeSourceCherry269ExplosionAt(board,x,y,row,0,kind,1800);
            board->ShakeBoard(3,-4);LawnNet::NetPlaySourceSound284(app,40,.5f,1.f);
        }else if(kind==1010||kind==1190){
            (void)ApplyNativeSourcePotatoArea41(board,x,y,row,1800,kind);
            SpawnNativeSourceEffect269(board,8,x,y,order,true);if(kind==1010)board->ShakeBoard(3,-4);
            LawnNet::NetPlaySourceSound284(app,47,.5f,1.f);
        }else{const int raw=data->sourceAttack41.damage;
            (void)ApplyNativeSourceDoom41(board,x,y,col,row,false,false,raw,kind);}
        return;
    }
    const auto* profile = data ? FindFusionDeathProfile(data->kind) : nullptr;
    NativeBlastSpec spec;
    if (!profile || !MakeBlast(plant,data->kind,false,spec))
    { NativeAction266PlantRemoving(plant,sourceReason); return; }
    // Capture provenance before any nested world-factory allocation can rehash metadata.
    const auto provenance = *data;
    LawnNet::NetTrace("Fusion native Death remove id=%u token=%u kind=%u reason=%d tick=%d",
        plant->mNetId,provenance.instanceToken,provenance.kind,sourceReason,plant->mBoard->mMainCounter);
    ApplyNativeFusionBlast(plant->mBoard,spec);
    NativeAction266PlantRemoving(plant,sourceReason);
    if (!profile->createsMines) return;
    std::array<FusionDeathSpawnCell,9> cells;
    size_t count = 0;
    if (!TryGetFusionDeathSpawnCells(plant->mPlantCol,plant->mRow,plant->mBoard->GetColumnCount(),
        GetNativeFusionRowCount(plant->mBoard),cells,count)) return;
    NativePlantData incoming;
    // These are fresh source world mines, not the paid parent's card actor.
    incoming.kind = 4; incoming.owner = LawnNet::NET_SHARED_OWNER;
    for (size_t i = 0; i < count; ++i)
    {
        Plant* child = TrySpawnNativeFusionPlant(plant->mBoard,cells[i].column,cells[i].row,incoming);
        const auto* childData = GetNativePlantData(child);
        if (child && !child->mDead && childData && childData->kind == 4 && child->mSeedType == SEED_POTATOMINE)
            child->mStateCountdown = kFusionDeathMinePreparationTicks;
        LawnNet::NetTrace("Fusion native Death spawn source=%u column=%d row=%d success=%d child=%u kind=%u preparation=%d tick=%d",
            plant->mNetId,cells[i].column,cells[i].row,child ? 1 : 0,child ? child->mNetId : 0,
            childData ? childData->kind : 65535,childData && childData->kind == 4 ? child->mStateCountdown : -1,plant->mBoard->mMainCounter);
    }
}
}
