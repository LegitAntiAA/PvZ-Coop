#include "FusionNativeBlackHoleTorch313_41.h"
#include "FusionNativePainting210_41.h"
#include "FusionNativeGlove.h"
#include "../Net/NetPresentation.h"
#include "FusionNativeTower41.h"
#include "FusionNativePumpinerChest41.h"
#include "../Widget/LawnDialog.h"
#include "../../SexyAppFramework/Graphics.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../Resources.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativePlacement.h"
#include <algorithm>
#include "FusionNativeTower41.h"
#include "../Widget/LawnDialog.h"
#include "../../SexyAppFramework/Graphics.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../Resources.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativePlacement.h"
#include <algorithm>
#include "../../LawnApp.h"
#include "../ModText.h"
#include "FusionNative.h"
#include "FusionNativeVisual.h"
#include "FusionPerf377.h"
#include "FusionWire.h"
#include "FusionNativeGloveUI.h"
#include "FusionNativeMoneyAction.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativeTools268.h"
#include "FusionNativeAdventure273.h"
#include "../Board.h"
#include "../CursorObject.h"
#include "../Plant.h"
#include "../Net/NetManager.h"
#include "../Widget/SeedChooserScreen.h"
#include "../Widget/GameButton.h"

namespace LawnFusion
{
#include "FusionSourceTowerMenu41.inc"
bool NativeFieldToggleAvailable277(const Board* board)
{return IsNativeFusionBoard(board)&&board->mBackground==BACKGROUND_1_DAY;}
void UpdateNativeFieldButton(Board* board)
{
    auto* context = GetNativeContext(board);
    if (!context) return;
    ReconcileNativeFusionField277(board);
    if (!board->mMenuButton) return;
    if (!context->fieldButton)
    {
        context->fieldButton = std::make_unique<GameButton>(-1);
        context->fieldButton->mParentWidget = board;
        context->fieldButton->mDrawStoneButton = true;
        context->fieldButton->SetLabel(LawnModText::Text("fusion.field"));
    }
    auto* button = context->fieldButton.get();
    auto* menu = board->mMenuButton;
    // The native stone borders overlap by four pixels, as in stacked menus.
    // The full46px native image ends above the first lawn row at y80.
    button->Resize(menu->mX, menu->mY + menu->mHeight - 4, menu->mWidth, menu->mHeight);
    const bool available=NativeFieldToggleAvailable277(board);
    button->mBtnNoDraw = !available || board->mApp->mGameScene != SCENE_PLAYING;
    button->mDisabled = !available || board->mApp->GetDialogCount() != 0 || !board->mApp->mNetManager;
    if(!available)context->fieldButtonReleasePending=false;
    if (button->mBtnNoDraw || button->mDisabled) context->fieldButtonPressed = false;
    button->Update();
    button->mIsDown = context->fieldButtonPressed;
}

bool HandleNativeFieldPointer(Board* board, bool down, int button, int x, int y)
{
    auto* context = GetNativeContext(board);
    if (!context || button != 1 || !context->fieldButton) return false;
    if(!NativeFieldToggleAvailable277(board))
    {context->fieldButtonPressed=context->fieldButtonReleasePending=false;return false;}
    auto* field = context->fieldButton.get();
    const bool enabled = board->mApp->mGameScene == SCENE_PLAYING &&
        board->mApp->GetDialogCount() == 0 && board->mApp->mNetManager;
    const auto parent = board->GetAbsPos();
    const bool inside = Sexy::Rect(field->mX, field->mY, field->mWidth, field->mHeight).Contains(x-parent.mX, y-parent.mY);
    if (down)
    {
        // A fresh press supersedes a release lost during a focus transition.
        context->fieldButtonPressed = context->fieldButtonReleasePending = false;
        if (!enabled || !inside || field->mDisabled || field->mBtnNoDraw ||
            (SDL_GetModState() & (SDL_KMOD_CTRL | SDL_KMOD_ALT))) return false;
        context->fieldButtonPressed = true;
        context->fieldButtonReleasePending = true;
        field->mIsDown = true;
        return true;
    }
    if (!context->fieldButtonReleasePending) return false;
    const bool clicked = context->fieldButtonPressed && enabled && inside;
    context->fieldButtonPressed = false;
    context->fieldButtonReleasePending = false;
    field->mIsDown = false;
    if (!clicked) return true;
    auto& config = board->mApp->mNetManager->mConfig;
    config.mFusionClassicField = !config.mFusionClassicField;
    if (!LawnNet::NetSaveConfig(config))
    {
        config.mFusionClassicField = !config.mFusionClassicField;
        field->SetLabel(LawnModText::Text("fusion.retry"));
        LawnNet::NetTrace("Fusion field preference save failed");
        return true;
    }
    field->SetLabel(LawnModText::Text("fusion.field"));
    LawnNet::NetTrace("Fusion field preference saved skin=%s localOnly=1 columns=%d pitch=%d",
        config.mFusionClassicField ? "native" : "fusion", board->GetColumnCount(), board->GetCellPitchX());
    board->MarkDirty();
    ReconcileNativeFusionField277(board);
    return true;
}
}

bool LawnApp::SubmitNativeFusionCommand(const LawnFusion::FusionCommand& command)
{
    const auto* context = LawnFusion::GetNativeContext(mBoard);
    if (!context) return false;
    auto intent = command;
    intent.epoch = context->epoch;
    if (mNetManager && mNetManager->IsActive()) return mNetManager->SubmitFusionCommand(intent);
    return LawnFusion::HandleNativeFusionCommand(mBoard, 0, intent);
}

bool LawnApp::NativeFusionPointerDown(int button, int x, int y)
{
    if (!LawnFusion::IsNativeFusionBoard(mBoard) || mGameScene != SCENE_PLAYING ||
        GetDialogCount() || !mBoard->mCursorObject) return false;
    x -= mBoard->mX + mDDInterface->mWideScreenOffsetX;
    y -= mBoard->mY + mDDInterface->mWideScreenOffsetY;
    if(LawnFusion::HandleNativeSourcePaintingPointer210_41(mBoard,button,x,y))return true;
    if(LawnFusion::HandleNativeSourcePumpinerChestPointer41(mBoard,button,x,y))return true;
    if (LawnFusion::HandleNativeTools268Pointer(mBoard,button,x,y)) return true;
    if (LawnFusion::HandleNativeSourceAdventurePointer273(mBoard,button,x,y)) return true;
    if(LawnFusion::HandleNativeTower41Pointer(mBoard,button,x,y))return true;
    if(LawnFusion::HandleNativeTower41Pointer(mBoard,button,x,y))return true;
    // Host Money/Glove retain their existing Board::MouseDown routing.
    if (!NetIsClient()) return false;
    if (LawnFusion::HandleNativeMoneyPointer(mBoard, button, x, y) ||
        LawnFusion::HandleNativeGlovePointer(mBoard, button, x, y)) return true;
    if (button > 0 && mBoard->mCursorObject->mCursorType == CURSOR_TYPE_NORMAL && !mBoard->mPaused)
    {
        HitResult actionHit; mBoard->MouseHitTest(x,y,&actionHit);
        if (actionHit.mObjectType == OBJECT_TYPE_PLANT)
        {
            auto* plant=static_cast<Plant*>(actionHit.mObject);
            if (LawnFusion::IsNativePlantActivationTarget(plant)) { plant->MouseDown(x,y,button); return true; }
        }
    }
    if (button <= 0 || mBoard->mCursorObject->mCursorType != CURSOR_TYPE_PLANT_FROM_BANK) return false;
    HitResult hit;
    mBoard->MouseHitTest(x, y, &hit);
    if (hit.mObjectType != OBJECT_TYPE_NONE && hit.mObjectType != OBJECT_TYPE_PLANT) return false;
    mBoard->MouseDownWithPlant(x, y, button);
    return true;
}

void LawnApp::NativeFusionTickNetwork()
{
    if (!LawnFusion::IsNativeFusionBoard(mBoard)) return;
    LawnFusion::Perf377::Scope perf377(LawnFusion::Perf377::Counter::NativeNetworkTick);
    const auto step=[&](size_t index,const char* name,auto function)
    {
        if(!LawnFusion::Perf377::Enabled()){function(mBoard);return;}
        const auto started=std::chrono::steady_clock::now();function(mBoard);
        const double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-started).count();
        static std::array<uint32_t,9> reported{};
        const uint32_t now=GetTickCount();
        if(ms>=8&&(!reported[index]||now-reported[index]>=1000))
        {
            reported[index]=now;
            LawnNet::NetTrace("FUSION_TICK_SLOW step=%s ms=%.3f tick=%d paused=%d",name,ms,mBoard?mBoard->mMainCounter:-1,mBoard?int(mBoard->mPaused):0);
        }
    };
    step(0,"painting",LawnFusion::UpdateNativeSourcePaintingUI210_41);
    step(1,"torchYields",LawnFusion::AdvanceNativeSourceBlackHoleTorch313Yields41);
    step(2,"chest",LawnFusion::ReconcileNativeSourcePumpinerChestMenu41);
    step(3,"fieldButton",LawnFusion::UpdateNativeFieldButton);
    step(4,"towerA",LawnFusion::UpdateNativeTower41Menu);
    step(5,"towerB",LawnFusion::UpdateNativeTower41Menu);
    step(6,"glove",LawnFusion::SyncNativeGloveCursors);
    step(7,"tools",LawnFusion::SyncNativeTools268Cursors);
    step(8,"visualPrewarm",LawnFusion::UpdateNativeVisualPrewarm);
    if(LawnFusion::Perf377::Enabled())
    {
        static DWORD reportedAt377=0;
        const DWORD now377=GetTickCount();
        if(!reportedAt377||now377-reportedAt377>=1000)
        {
            const DWORD window377=reportedAt377?now377-reportedAt377:0;
            reportedAt377=now377;
            using LawnFusion::Perf377::Counter;
            const auto stats377=LawnFusion::Perf377::Drain();
            const auto calls377=[&](Counter c){return static_cast<unsigned long long>(stats377[size_t(c)].calls);};
            const auto ms377=[&](Counter c){return stats377[size_t(c)].nanoseconds/1000000.0;};
            const auto* context377=LawnFusion::GetNativeContext(mBoard);
            LawnNet::NetTrace("FUSION_PERF377 role=%s epoch=%u tick=%d draws=%d npcs=%u projectiles=%u windowMs=%lu "
                "load=%llu/%.3fms portrait=%llu/%.3fms ensure=%llu cold=%llu/%.3fms "
                "release=%llu/%.3fms evicted=%llu sample=%llu/%.3fms world=%llu/%.3fms "
                "node=%llu/%.3fms box=%llu/%.3fms activity=%llu/%.3fms draw=%llu/%.3fms bundle=%llu/%.3fms "
                "modelEnsure=%llu/%.3fms plantCold=%llu/%.3fms projectileCold=%llu/%.3fms "
                "boardUpdate=%llu/%.3fms "
                "boardDraw=%llu/%.3fms "
                "gameObjects=%llu/%.3fms "
                "zombieUpdate=%llu/%.3fms "
                "zombieDraw=%llu/%.3fms "
                "sourceWorld=%llu/%.3fms "
                "nativeNetTick=%llu/%.3fms "
                "snapshot=%llu/%.3fms "
                "snapshotCapture=%llu/%.3fms "
                "snapshotValidate=%llu/%.3fms "
                "netUpdate=%llu/%.3fms "
                "netPump=%llu/%.3fms "
                "clientMessage=%llu/%.3fms "
                "snapshotRx=%llu/%.3fms "
                "snapshotApply=%llu/%.3fms "
                "snapshotDecode=%llu/%.3fms "
                "netDrain=%llu/%.3fms "
                "eventApply=%llu/%.3fms "
                "audioFoley=%llu/%.3fms "
                "audioLoad=%llu/%.3fms "
                "audioInstance=%llu/%.3fms "
                "audioPlay=%llu/%.3fms "
                "geometryBackend=%llu/%.3fms geometryPrepare=%llu/%.3fms geometrySubmit=%llu/%.3fms "
                "geometryTriangles=%llu meshScratchGrowths=%llu",
                NetIsClient()?"client":"host",context377?context377->epoch:0,mBoard->mMainCounter,mDrawCount,
                mBoard->mZombies.mSize,mBoard->mProjectiles.mSize,static_cast<unsigned long>(window377),
                calls377(Counter::VisualLoad),ms377(Counter::VisualLoad),calls377(Counter::PortraitBake),ms377(Counter::PortraitBake),
                calls377(Counter::ZombieEnsure),calls377(Counter::ZombieColdLoad),ms377(Counter::ZombieColdLoad),
                calls377(Counter::ZombieRelease),ms377(Counter::ZombieRelease),calls377(Counter::ZombieEviction),
                calls377(Counter::PoseSample),ms377(Counter::PoseSample),calls377(Counter::PoseWorld),ms377(Counter::PoseWorld),
                calls377(Counter::NodeQuery),ms377(Counter::NodeQuery),calls377(Counter::BoxQuery),ms377(Counter::BoxQuery),
                calls377(Counter::ActivityQuery),ms377(Counter::ActivityQuery),calls377(Counter::DrawQuery),ms377(Counter::DrawQuery),
                calls377(Counter::BundleQuery),ms377(Counter::BundleQuery),
                calls377(Counter::ModelEnsure),ms377(Counter::ModelEnsure),
                calls377(Counter::PlantColdLoad),ms377(Counter::PlantColdLoad),
                calls377(Counter::ProjectileColdLoad),ms377(Counter::ProjectileColdLoad),
                calls377(Counter::BoardUpdate),ms377(Counter::BoardUpdate),
                calls377(Counter::BoardDraw),ms377(Counter::BoardDraw),
                calls377(Counter::GameObjects),ms377(Counter::GameObjects),
                calls377(Counter::ZombieUpdate),ms377(Counter::ZombieUpdate),
                calls377(Counter::ZombieDraw),ms377(Counter::ZombieDraw),
                calls377(Counter::SourceWorld),ms377(Counter::SourceWorld),
                calls377(Counter::NativeNetworkTick),ms377(Counter::NativeNetworkTick),
                calls377(Counter::SnapshotAssembly),ms377(Counter::SnapshotAssembly),
                calls377(Counter::SnapshotCapture),ms377(Counter::SnapshotCapture),
                calls377(Counter::SnapshotValidate),ms377(Counter::SnapshotValidate),
                calls377(Counter::NetManagerUpdate),ms377(Counter::NetManagerUpdate),
                calls377(Counter::NetPump),ms377(Counter::NetPump),
                calls377(Counter::ClientMessage),ms377(Counter::ClientMessage),
                calls377(Counter::SnapshotRx),ms377(Counter::SnapshotRx),
                calls377(Counter::SnapshotApply),ms377(Counter::SnapshotApply),
                calls377(Counter::SnapshotDecode),ms377(Counter::SnapshotDecode),
                calls377(Counter::NetDrain),ms377(Counter::NetDrain),
                calls377(Counter::EventApply),ms377(Counter::EventApply),
                calls377(Counter::AudioFoley),ms377(Counter::AudioFoley),
                calls377(Counter::AudioLoad),ms377(Counter::AudioLoad),
                calls377(Counter::AudioInstance),ms377(Counter::AudioInstance),
                calls377(Counter::AudioPlay),ms377(Counter::AudioPlay),
                calls377(Counter::GeometryBackend),ms377(Counter::GeometryBackend),
                calls377(Counter::GeometryPrepare),ms377(Counter::GeometryPrepare),
                calls377(Counter::GeometrySubmit),ms377(Counter::GeometrySubmit),
                calls377(Counter::GeometryTriangles),calls377(Counter::MeshScratchGrowth));
            if(calls377(Counter::ZombieSampleUpdate))
                LawnNet::NetTrace("FUSION_ZOMBIE_SAMPLED377 role=%s epoch=%u tick=%d denominator=32 cohort=sourceHostNonGhost_netIdMod32eq0 scaleApplied=0 nestedInclusive=1 "
                    "update=%llu/%.3fms playing=%llu/%.3fms actions=%llu/%.3fms prey=%llu/%.3fms zombieTarget=%llu/%.3fms plantTarget=%llu/%.3fms animate=%llu/%.3fms reanim=%llu/%.3fms bodyReanim=%llu/%.3fms reanimColor=%llu/%.3fms",
                    NetIsClient()?"client":"host",context377?context377->epoch:0,mBoard->mMainCounter,
                    calls377(Counter::ZombieSampleUpdate),ms377(Counter::ZombieSampleUpdate),
                    calls377(Counter::ZombieSamplePlaying),ms377(Counter::ZombieSamplePlaying),
                    calls377(Counter::ZombieSampleActions),ms377(Counter::ZombieSampleActions),
                    calls377(Counter::ZombieSamplePrey),ms377(Counter::ZombieSamplePrey),
                    calls377(Counter::ZombieSampleZombieTarget),ms377(Counter::ZombieSampleZombieTarget),
                    calls377(Counter::ZombieSamplePlantTarget),ms377(Counter::ZombieSamplePlantTarget),
                    calls377(Counter::ZombieSampleAnimate),ms377(Counter::ZombieSampleAnimate),
                    calls377(Counter::ZombieSampleReanim),ms377(Counter::ZombieSampleReanim),
                    calls377(Counter::ZombieSampleBodyReanim),ms377(Counter::ZombieSampleBodyReanim),
                    calls377(Counter::ZombieSampleReanimColor),ms377(Counter::ZombieSampleReanimColor));
        }
    }
    if (NetIsClient()) return;
    Board* identity = mBoard;
    if (mNetManager && mNetManager->IsHosting())
    {
        uint8_t slot = 0;
        LawnFusion::FusionCommand command;
        for (int count = 0; count < LawnNet::NET_INPUT_APPLY_BUDGET && mBoard == identity &&
            mNetManager->PopFusionCommand(slot, command); ++count)
        {
            const int previousSlot = mNetManager->GetRawActingPlayerSlot();
            CursorObject* previousCursor = mBoard->mCursorObject;
            mNetManager->SetActingPlayerSlot(slot);
            if (slot < LawnNet::NET_MAX_PLAYERS && mBoard->mNetPlayerCursors[slot])
                mBoard->mCursorObject = mBoard->mNetPlayerCursors[slot];
            const bool accepted = mNetManager->CanApplyFusionCommand(slot) &&
                command.inputEpoch == mNetManager->GetInputEpoch() &&
                LawnFusion::HandleNativeFusionCommand(mBoard, slot, command);
            if(!accepted&&command.action==LawnFusion::FusionCommandKind::Choose&&CoopSmokeActive())
            {
                const auto* current=LawnFusion::GetNativeContext(mBoard);
                LawnNet::NetTrace("FUSION_CHOOSE_REJECT377 stage=dispatch slot=%u sequence=%u kind=%u extra=%d bankEpoch=%u expectedBankEpoch=%u inputEpoch=%u expectedInputEpoch=%u canApply=%d phase=%u",
                    slot,command.sequence,unsigned(command.kind),command.isExtra?1:0,command.epoch,current?current->epoch:0,
                    command.inputEpoch,mNetManager->GetInputEpoch(),mNetManager->CanApplyFusionCommand(slot)?1:0,
                    current?unsigned(current->selection.State().phase):255U);
            }
            if (command.action == LawnFusion::FusionCommandKind::Plant) mBoard->ClearCursor();
            mBoard->mCursorObject = previousCursor;
            mNetManager->SetActingPlayerSlot(previousSlot);
            LawnNet::NetTrace("Fusion native command slot=%u action=%u sequence=%u applied=%d column=%u row=%u packet=%u",
                slot, static_cast<unsigned>(command.action), command.sequence, accepted ? 1 : 0,
                command.column, command.row, command.packetId);
        }
    }
    if (mBoard != identity) return;
    if (LawnFusion::AdvanceNativeSelection(mBoard) && mSeedChooserScreen)
        mSeedChooserScreen->CloseSeedChooser();
    LawnFusion::PruneNativeMetadata(mBoard);
    LawnFusion::ReleaseUnusedNativeVisuals(mBoard);
    LawnFusion::SyncNativeGloveCursors(mBoard);
    LawnFusion::SyncNativeTools268Cursors(mBoard);
}
