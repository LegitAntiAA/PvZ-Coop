#include "Fusion/FusionNativePainting210_41.h"
#include "Fusion/FusionNativeVector219_41.h"
#include "Board.h"
#include "Cutscene.h"
#include "ZenGarden.h"
#include "../LawnApp.h"
#include "CursorObject.h"
#include "Challenge.h"
#include "Fusion/FusionNativeGloveUI.h"
#include "Fusion/FusionNativeVisual.h"
#include "Fusion/FusionNative.h"
#include "Net/NetManager.h"
#include "Fusion/FusionNativePlacement.h"
#include "SeedPacket.h"
#include "../Resources.h"
#include "../Sexy.TodLib/Reanimator.h"
#include "../SexyAppFramework/WidgetManager.h"

//0x438640
CursorObject::CursorObject()
{
    mType = SeedType::SEED_NONE;
    mImitaterType = SeedType::SEED_NONE;
    mSeedBankIndex = -1;
    mX = 0;
    mY = 0;
    mCursorType = CursorType::CURSOR_TYPE_NORMAL;
    mCoinID = CoinID::COINID_NULL;
    mDuplicatorPlantID = PlantID::PLANTID_NULL;
    mCobCannonPlantID = PlantID::PLANTID_NULL;
    mGlovePlantID = PlantID::PLANTID_NULL;
    mReanimCursorID = ReanimationID::REANIMATIONID_NULL;
    mPreviewCursorID = ReanimationID::REANIMATIONID_NULL;
    
    if (mApp->IsWhackAZombieLevel())
    {
        ReanimatorEnsureDefinitionLoaded(ReanimationType::REANIM_HAMMER, true);
        Reanimation* aHammerReanim = mApp->AddReanimation(-25.0f, 16.0f, 0, ReanimationType::REANIM_HAMMER);
        aHammerReanim->mIsAttachment = true;
        aHammerReanim->PlayReanim("anim_whack_zombie", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 0, 24.0f);
        aHammerReanim->mAnimTime = 1.0f;
        mReanimCursorID = mApp->ReanimationGetID(aHammerReanim);
    }

    mWidth = 80;
    mHeight = 80;
}

//0x438780
void CursorObject::Update()
{
    if (mApp->mGameScene != GameScenes::SCENE_PLAYING && !mBoard->mCutScene->IsInShovelTutorial())
    {
        mVisible = false;
        return;
    }

    if (!mApp->mWidgetManager->mMouseIn)
    {
        mVisible = false;
        return;
    }

    Reanimation* aCursorReanim = mApp->ReanimationTryToGet(mReanimCursorID);
    if (aCursorReanim)
    {
        aCursorReanim->Update();
    }

    mVisible = true;
    mX = mApp->mWidgetManager->mLastMouseX - 25;
    mY = mApp->mWidgetManager->mLastMouseY - 35;
}

void CursorObject::Die()
{
    mApp->RemoveReanimation(mReanimCursorID);
}

//0x438820
void CursorObject::Draw(Graphics* g)
{
    g->PushState();
    g->TranslateF(-mApp->mDDInterface->mWideScreenOffsetX, -mApp->mDDInterface->mWideScreenOffsetY);

    const auto previousGloveID=mGlovePlantID;
    bool draw=true;
    if(mCursorType==CURSOR_TYPE_PLANT_FROM_GLOVE&&LawnFusion::IsNativeFusionBoard(mBoard))
    {
        // A delayed raw cursor echo is presentation, never an authoritative
        // glove lease. Remote drawing already resolves its own canonical slot.
        const int slot=mApp->mNetManager&&mApp->mNetManager->IsActive()?mApp->mNetManager->GetMySlot():0;
        const auto* context=LawnFusion::GetNativeContext(mBoard);
        Plant* held=LawnFusion::GetNativeGloveHeldPlant(mBoard,slot);
        const auto* data=LawnFusion::GetNativePlantData(held);
        draw=context&&slot>=0&&slot<int(context->gloveHolds.size())&&held&&data&&
            context->gloveHolds[slot].plantId==held->mNetId&&context->gloveHolds[slot].instanceToken==data->instanceToken;
        if(draw)mGlovePlantID=static_cast<PlantID>(mBoard->mPlants.DataArrayGetID(held));
    }
    if(draw)DrawContent(g, mCursorType, mType, mImitaterType,
        mBoard->mPrevMouseX, mBoard->mPrevMouseY);
    mGlovePlantID=previousGloveID;
    g->PopState();
}

bool CursorObject::DrawRemoteAtMouse(Graphics* g, int theMouseX, int theMouseY,
    CursorType theCursorType, SeedType theSeedType, SeedType theImitaterType,
    const Color& theTintColor)
{
    // These cursors carry local object ids. Fusion resolves the canonical
    // host tuple below; other modes retain the pointer fallback rather than
    // dereferencing an unrelated peer's id.
    if ((theCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_GLOVE && !LawnFusion::IsNativeFusionBoard(mBoard)) ||
        theCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_WHEEL_BARROW)
    {
        return false;
    }

    struct RestoreGlovePreview
    {
        CursorObject* cursor = nullptr;
        PlantID previous = PLANTID_NULL;
        ~RestoreGlovePreview() { if (cursor) cursor->mGlovePlantID = previous; }
    } restore;
    if (theCursorType == CURSOR_TYPE_PLANT_FROM_GLOVE && LawnFusion::IsNativeFusionBoard(mBoard))
    {
        int slot = -1;
        for (int i = 0; i < LawnNet::NET_MAX_PLAYERS; ++i)
            if (mBoard->mNetPlayerCursors[i] == this) { slot = i; break; }
        Plant* plant = LawnFusion::GetNativeGloveHeldPlant(mBoard, slot);
        if (!plant) return false;
        restore.cursor = this;
        restore.previous = mGlovePlantID;
        mGlovePlantID = static_cast<PlantID>(mBoard->mPlants.DataArrayGetID(plant));
    }

    // CursorObject is a widget rooted at mouse-25,-35.  Draw every supported
    // stock cursor through one visual path: a darker player-colour outline,
    // followed by the player-colour body.  This avoids per-tool tint branches
    // and keeps future DrawContent cases automatically consistent.
    static const int aOutlineOffsets[][2] = {
        { -2, 0 }, { 2, 0 }, { 0, -2 }, { 0, 2 },
        { -1, -1 }, { 1, -1 }, { -1, 1 }, { 1, 1 }
    };
    const Color anOutlineColor(
        theTintColor.mRed * 55 / 100,
        theTintColor.mGreen * 55 / 100,
        theTintColor.mBlue * 55 / 100,
        theTintColor.mAlpha);
    for (const auto& anOffset : aOutlineOffsets)
    {
        Graphics anOutline(*g);
        anOutline.SetColorizeImages(true);
        anOutline.SetColor(anOutlineColor);
        anOutline.TranslateF((float)theMouseX - 25.0f + anOffset[0],
            (float)theMouseY - 35.0f + anOffset[1]);
        DrawContent(&anOutline, theCursorType, theSeedType,
            theImitaterType, theMouseX, theMouseY);
    }

    Graphics aCursorGraphics(*g);
    aCursorGraphics.SetColorizeImages(true);
    aCursorGraphics.SetColor(theTintColor);
    aCursorGraphics.TranslateF((float)theMouseX - 25.0f, (float)theMouseY - 35.0f);
    return DrawContent(&aCursorGraphics, theCursorType, theSeedType,
        theImitaterType, theMouseX, theMouseY);
}

bool CursorObject::DrawContent(Graphics* g, CursorType theCursorType,
    SeedType theSeedType, SeedType theImitaterType, int theMouseX, int theMouseY)
{
    if(theCursorType==CURSOR_TYPE_PLANT_FROM_USABLE_COIN&&LawnFusion::IsNativeFusionBoard(mBoard))
    {int slot=-1;for(int i=0;i<LawnNet::NET_MAX_PLAYERS;++i)if(mBoard->mNetPlayerCursors[i]==this){slot=i;break;}
     if(this==mBoard->mCursorObject)slot=mApp->mNetManager&&mApp->mNetManager->IsActive()?mApp->mNetManager->GetMySlot():0;
     if(LawnFusion::DrawNativeDroppedCard269Cursor(g,mBoard,slot,25,35))return true;}
    bool aDrewCursor = true;

    switch (theCursorType)
    {
    case CursorType::CURSOR_TYPE_SHOVEL:
        TodDrawImageScaledF(g, IMAGE_SHOVEL_HI_RES, 22, -22, 0.5f, 0.5f);
        break;

    case CursorType::CURSOR_TYPE_WATERING_CAN:
        if (mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_GOLD_WATERINGCAN])
        {
            g->DrawImage(IMAGE_ZEN_GOLDTOOLRETICLE, -62, -37);
            g->DrawImage(IMAGE_WATERINGCANGOLD, -3, 12);
        }
        else
        {
            g->DrawImage(IMAGE_WATERINGCAN, -3, 12);
        }
        break;

    case CursorType::CURSOR_TYPE_FERTILIZER:
        g->DrawImage(IMAGE_FERTILIZER, -15, 0);
        break;

    case CursorType::CURSOR_TYPE_BUG_SPRAY:
        g->DrawImage(IMAGE_BUG_SPRAY, -9, -1);
        break;

    case CursorType::CURSOR_TYPE_PHONOGRAPH:
        g->DrawImage(IMAGE_PHONOGRAPH, -17, 10);
        break;

    case CursorType::CURSOR_TYPE_CHOCOLATE:
        g->DrawImage(IMAGE_CHOCOLATE, -2, -8);
        break;

    case CursorType::CURSOR_TYPE_GLOVE:
        g->DrawImage(IMAGE_ZEN_GARDENGLOVE, -17, 15);
        break;

    case CursorType::CURSOR_TYPE_MONEY_SIGN:
        g->DrawImage(IMAGE_ZEN_MONEYSIGN, -17, -10);
        break;

    case CursorType::CURSOR_TYPE_TREE_FOOD:
        g->DrawImage(IMAGE_TREEFOOD, -15, 0);
        break;

    case CursorType::CURSOR_TYPE_WHEEELBARROW:
    {
        PottedPlant* aPottedPlant = mApp->mZenGarden->GetPottedPlantInWheelbarrow();
        if (aPottedPlant)
        {
            g->DrawImage(IMAGE_ZEN_WHEELBARROW, -20, -23);
            if (aPottedPlant->mPlantAge == PottedPlantAge::PLANTAGE_SMALL)
            {
                mApp->mZenGarden->DrawPottedPlant(g, 10.0f, -35.0f, aPottedPlant, 0.6f, true);
            }
            else if (aPottedPlant->mPlantAge == PottedPlantAge::PLANTAGE_MEDIUM)
            {
                mApp->mZenGarden->DrawPottedPlant(g, 15.0f, -25.0f, aPottedPlant, 0.5f, true);
            }
            else
            {
                mApp->mZenGarden->DrawPottedPlant(g, 21.0f, -15.0f, aPottedPlant, 0.4f, true);
            }
        }
        else
        {
            g->DrawImage(IMAGE_ZEN_WHEELBARROW, -20, -30);
        }

        break;
    }

    case CursorType::CURSOR_TYPE_PLANT_FROM_GLOVE:
    {
        if (LawnFusion::IsNativeFusionBoard(mBoard))
        {
            Plant* plant = mBoard->mPlants.DataArrayTryToGet(static_cast<unsigned int>(mGlovePlantID));
            const auto* data = LawnFusion::GetNativePlantData(plant);
            if (!plant || plant->mDead || !data) { aDrewCursor = false; break; }
            if (!LawnFusion::DrawNativeFusionPortrait(g, data->kind, Rect(-22, -20, 80, 80), 255, true))
                Plant::DrawSeedType(g, plant->mSeedType, plant->mImitaterType,
                    DrawVariation::VARIATION_NORMAL, -22.0f, 0);
        }
        else if (mApp->mGameMode == GAMEMODE_CHALLENGE_ZEN_GARDEN)
        {
            Plant* aPlant = mBoard->mPlants.DataArrayTryToGet((unsigned int)mGlovePlantID);
            PottedPlant aDisplayPlant;
            if (!mApp->mZenGarden->GetPottedPlantForDisplay(aPlant, aDisplayPlant)) break;
            PottedPlant* aPottedPlant = &aDisplayPlant;
            if (mBoard->mBackground == BackgroundType::BACKGROUND_MUSHROOM_GARDEN || mBoard->mBackground == BackgroundType::BACKGROUND_ZOMBIQUARIUM)
            {
                mApp->mZenGarden->DrawPottedPlant(g, -10.0f, -10.0f, aPottedPlant, 1.0f, false);
            }
            else
            {
                mApp->mZenGarden->DrawPottedPlant(g, -22.0f, -38.0f, aPottedPlant, 1.0f, true);
            }
        }
#ifdef _DS_MINIGAMES
        else if (mApp->mGameMode == GAMEMODE_CHALLENGE_HEAT_WAVE) {
            if (mGlovePlantID != PLANTID_NULL)
            {
                Plant* aPlant = mBoard->mPlants.DataArrayTryToGet((unsigned int)mGlovePlantID);
                if (aPlant)
                    Plant::DrawSeedType(g, aPlant->mSeedType, SeedType::SEED_NONE, DrawVariation::VARIATION_NORMAL, -22.0f, 0);
            }
        }
#endif

        break;
    }

    case CursorType::CURSOR_TYPE_PLANT_FROM_WHEEL_BARROW:
    {
        PottedPlant* aPottedPlant = mApp->mZenGarden->GetPottedPlantInWheelbarrow();
        if (!aPottedPlant) break;
        if (mBoard->mBackground == BackgroundType::BACKGROUND_MUSHROOM_GARDEN || mBoard->mBackground == BackgroundType::BACKGROUND_ZOMBIQUARIUM)
        {
            mApp->mZenGarden->DrawPottedPlant(g, -10.0f, -10.0f, aPottedPlant, 1.0f, false);
        }
        else
        {
            mApp->mZenGarden->DrawPottedPlant(g, -22.0f, -38.0f, aPottedPlant, 1.0f, true);
        }

        break;
    }

    case CursorType::CURSOR_TYPE_PLANT_FROM_BANK:
    case CursorType::CURSOR_TYPE_PLANT_FROM_USABLE_COIN:
    case CursorType::CURSOR_TYPE_PLANT_FROM_DUPLICATOR:
    {
        float aOffsetX = -10.0f;
        float aOffsetY = PlantDrawHeightOffset(mBoard, nullptr, theSeedType, -1, -1) - 10.0f;
#ifdef _HAS_BLOOM_AND_DOOM_CONTENTS
        if (theSeedType == SeedType::SEED_STINGER)
        {
            aOffsetY -= 60.0f;
        }
        else 
#endif
        if (Plant::IsFlying(theSeedType) || theSeedType == SeedType::SEED_GRAVEBUSTER)
        {
            aOffsetY += 30.0f;
        }
        aOffsetY -= 15.0f;
        if (mApp->IsIZombieLevel() ||
            (mBoard->IsPvPMode() && mBoard->mChallenge->IsZombieSeedType(theSeedType)))
        {
            aOffsetX -= 55.0f;
            aOffsetY -= 70.0f;
            if (theSeedType == SeedType::SEED_ZOMBIE_BUNGEE)
            {
                aOffsetY -= 600;
            }
            else if (theSeedType == SeedType::SEED_ZOMBONI)
            {
                aOffsetX += 10;
                aOffsetY -= 25;
            }
            else if (theSeedType == SeedType::SEED_ZOMBIE_POLEVAULTER)
            {
                aOffsetX -= 50;
            }
        }
        Plant::DrawSeedType(g, theSeedType, theImitaterType, DrawVariation::VARIATION_NORMAL, aOffsetX, aOffsetY);
        break;
    }
    
    case CursorType::CURSOR_TYPE_HAMMER:
    {
        // Presentation resources can be rebuilt independently of the cursor
        // during co-op board transitions.  A missing hammer should hide for a
        // frame, not turn a valid Whack-a-Zombie input into an access violation.
        Reanimation* aHammerReanim = mApp->ReanimationTryToGet(mReanimCursorID);
        if (aHammerReanim)
            aHammerReanim->Draw(g);
        else
            aDrewCursor = false;
        break;
    }

    case CursorType::CURSOR_TYPE_COBCANNON_TARGET:
    {
        if(auto*p=mBoard->mPlants.DataArrayTryToGet(mCobCannonPlantID);LawnFusion::IsNativeSourcePainting210_41(p)){aDrewCursor=LawnFusion::DrawNativeSourcePaintCursor210_41(mBoard,g);break;}
        if(auto*p=mBoard->mPlants.DataArrayTryToGet(mCobCannonPlantID);LawnFusion::IsNativeSourceVector219_41(p)){
            auto*c=LawnFusion::GetNativeContext(mBoard);aDrewCursor=c&&c->visuals&&c->visuals->DrawSourceCornerTip21941(g);break;
        }
        HitResult aHitResult;
        mBoard->MouseHitTest(theMouseX, theMouseY, &aHitResult);
        if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_NONE && theMouseY >= 80)
        {
            g->DrawImageCel(IMAGE_COBCANNON_TARGET, -11, 7, 0);
        }
        else
            aDrewCursor = false;

        break;
    }

    case CursorType::CURSOR_TYPE_BUTTER:
        g->DrawImageF(Sexy::IMAGE_REANIM_CORNPULT_BUTTER, 11, 21);
        break;

    case CursorType::CURSOR_TYPE_NORMAL:
    default:
        aDrewCursor = false;
        break;
    }
    return aDrewCursor;
}

//0x438D50
CursorPreview::CursorPreview()
{
    mX = 0;
    mY = 0;
    mGridX = 0;
    mGridY = 0;
    mVisible = false;
    mWidth = 80;
    mHeight = 80;
}

//0x438DA0
void CursorPreview::Update()
{
    if (mApp->mGameScene != GameScenes::SCENE_PLAYING && !mBoard->mCutScene->IsInShovelTutorial())
    {
        mVisible = false;
        return;
    }

    SeedType aSeedType = mBoard->GetSeedTypeInCursor();
    int aMouseX = mApp->mWidgetManager->mLastMouseX - mApp->mDDInterface->mWideScreenOffsetX;
    int aMouseY = mApp->mWidgetManager->mLastMouseY - mApp->mDDInterface->mWideScreenOffsetY;
    if (LawnFusion::IsNativeFusionBoard(mBoard))
    {
        aMouseX -= mBoard->mX;
        aMouseY -= mBoard->mY;
    }
    mGridX = mBoard->PlantingPixelToGridX(aMouseX, aMouseY, aSeedType);
    mGridY = mBoard->PlantingPixelToGridY(aMouseX, aMouseY, aSeedType);
    if (mBoard->IsValidGridCell(mGridX, mGridY))
    {
        bool aShow = false;
        if (LawnFusion::IsNativeFusionBoard(mBoard) && mBoard->mCursorObject &&
            mBoard->mCursorObject->mCursorType == CURSOR_TYPE_PLANT_FROM_BANK)
        {
            const int index = mBoard->mCursorObject->mSeedBankIndex;
            const auto* packet = mBoard->mSeedBank && index >= 0 && index < mBoard->mSeedBank->mNumPackets &&
                index < SEEDBANK_CAPACITY ? &mBoard->mSeedBank->mSeedPackets[index] : nullptr;
            const auto* data = LawnFusion::GetNativePacketData(packet);
            Plant* target = nullptr;
            aShow = data && LawnFusion::ResolveNativeFusionPlacementTarget(mBoard,mGridX,mGridY,data->kind,target);
        }
        else if (mBoard->IsPlantInCursor() && mBoard->CanPlantAt(mGridX, mGridY, aSeedType) == PlantingReason::PLANTING_OK)
        {
            aShow = true;
        }
        else if (mBoard->mCursorObject->mCursorType == CursorType::CURSOR_TYPE_WHEEELBARROW)
        {
            if (mApp->mZenGarden->GetPottedPlantInWheelbarrow() && mBoard->CanPlantAt(mGridX, mGridY, aSeedType) == PlantingReason::PLANTING_OK)
            {
                aShow = true;
            }
        }

        if (aShow)
        {
            mX = mBoard->GridToPixelX(mGridX, mGridY) + (mBoard->GetCellPitchX() - 80) / 2;
            mY = mBoard->GridToPixelY(mGridX, mGridY);
            mVisible = true;
            return;
        }
    }

    mVisible = false;
}

//0x438EB0
void CursorPreview::Draw(Graphics* g)
{
    SeedType aSeedType = mBoard->GetSeedTypeInCursor();
    if (aSeedType == SeedType::SEED_NONE)
        return;

    g->PushState();
    g->SetColorizeImages(true);
    g->SetColor(Color(255, 255, 255, 100));

    PottedPlant* aPottedPlant = nullptr;
    PottedPlant aDisplayPlant;

    if (mApp->mGameMode == GAMEMODE_CHALLENGE_ZEN_GARDEN) 
    {
        if (mBoard->mCursorObject->mCursorType == CursorType::CURSOR_TYPE_WHEEELBARROW || mBoard->mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_WHEEL_BARROW)
        {
            aPottedPlant = mApp->mZenGarden->GetPottedPlantInWheelbarrow();
        }
        else if (mBoard->mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_GLOVE)
        {
            Plant* aPlant = mBoard->mPlants.DataArrayTryToGet((unsigned int)mBoard->mCursorObject->mGlovePlantID);
            if (mApp->mZenGarden->GetPottedPlantForDisplay(aPlant, aDisplayPlant)) aPottedPlant = &aDisplayPlant;
        }

        if (aPottedPlant)
        {
            bool aDrawPot = true;
            if (mBoard->mBackground == BackgroundType::BACKGROUND_MUSHROOM_GARDEN || mBoard->mBackground == BackgroundType::BACKGROUND_ZOMBIQUARIUM)
            {
                aDrawPot = false;
            }
            mApp->mZenGarden->DrawPottedPlant(g, 0.0f, 0.0f, aPottedPlant, 1.0f, aDrawPot);
        }
    }
    else
    {
        float aOffsetX, aOffsetY;
        if (mApp->IsIZombieLevel() ||
            (mBoard->IsPvPMode() && mBoard->mChallenge->IsZombieSeedType(aSeedType)))
        {
            float aHeight = PlantDrawHeightOffset(mBoard, nullptr, aSeedType, mGridX, mGridY);
            if (aSeedType == SeedType::SEED_ZOMBIE_GARGANTUAR)
            {
                aHeight -= 30.0f;
            }
            else if (aSeedType == SeedType::SEED_ZOMBIE_BALLOON)
            {
                aHeight -= 30.0f;
            }
            else if (aSeedType == SeedType::SEED_ZOMBIE_POGO)
            {
                aHeight -= 16.0f;
            }
            else if (aSeedType == SeedType::SEED_ZOMBIE_BUNGEE)
            {
                aHeight -= 600;
            }

            aOffsetY = aHeight - 78.0f;
            aOffsetX = -49.0f;

            if (aSeedType == SeedType::SEED_ZOMBONI)
            {
                aOffsetX += 10;
                aOffsetY -= 25;
            }
            else if (aSeedType == SeedType::SEED_ZOMBIE_POLEVAULTER)
            {
                aOffsetX -= 50;
            }
        }
        else
        {
            aOffsetY = PlantDrawHeightOffset(mBoard, nullptr, aSeedType, mGridX, mGridY);
            aOffsetX = 0.0f;

#ifdef _HAS_BLOOM_AND_DOOM_CONTENTS
            if (mBoard->mCursorObject->mType == SeedType::SEED_STINGER)
            {
                aOffsetY -= 60;
            }
#endif
        }

        Plant::DrawSeedType(g, mBoard->mCursorObject->mType, mBoard->mCursorObject->mImitaterType, DrawVariation::VARIATION_NORMAL, aOffsetX, aOffsetY);
    }

    if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_COLUMN)
    {
        for (int y = 0; y < MAX_GRID_SIZE_Y; y++)
        {
            if (y != mGridY && mBoard->CanPlantAt(mGridX, y, aSeedType) == PlantingReason::PLANTING_OK)
            {
                float aOffsetY = 85.0f * (y - mGridY) + PlantDrawHeightOffset(mBoard, nullptr, aSeedType, mGridX, y);
                Plant::DrawSeedType(g, mBoard->mCursorObject->mType, mBoard->mCursorObject->mImitaterType, DrawVariation::VARIATION_NORMAL, 0.0f, aOffsetY);
            }
        }
    }

    g->PopState();
}
