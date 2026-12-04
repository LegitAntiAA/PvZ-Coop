#include "Fusion/FusionNativeLaserUmbrella937_41.h"
#include "Fusion/FusionNativeBatchActions.h"
#include "Fusion/FusionNativePainting210_41.h"
#include "Fusion/FusionNativeVector219_41.h"
#include "Fusion/FusionNativePuffPlace41.h"
#include "Fusion/FusionNativeElementWallNut41.h"
#include "Fusion/FusionNativeTower41.h"
#include "Fusion/FusionNativePumpinerChest41.h"
#include "Fusion/FusionNativeVisualPlantPair41.h"
#include "Fusion/FusionNativeWallNut41.h"
#include "Fusion/FusionNativeUltimateSword24441.h"
#include "Fusion/FusionNativeWaterPlants267.h"
#include "Fusion/FusionNativeSourceDamage315.h"
#include "Fusion/FusionNativeReactive41.h"
#include "Fusion/FusionNativeSunEfficiency41.h"
#include "Fusion/FusionNativeBase41Bridge.h"
#include "Fusion/FusionNativeHypnoBite41.h"
#include "Fusion/FusionPerf377.h"
#include "Fusion/FusionNativeDefender.h"
#include "Fusion/FusionNativeShooterTiming.h"
#include "Fusion/FusionNativeFurnace41.h"
#include "Fusion/FusionNativeChomper268.h"
#include "Fusion/FusionNativeShooterBatch.h"
#include "Fusion/FusionNativeStar269.h"
#include "Fusion/FusionNativeTravelConsumers369.h"
#include "ModText.h"
#include "Fusion/FusionNativeTravelBuff369.h"
#include "Fusion/FusionFog357Rules.h"
#include <time.h>
#include <limits.h>
#include <stdexcept>
#include "ZenGarden.h"
#include "BoardInclude.h"
#include "Fusion/FusionNativeBossRoom366.h"
#include "Fusion/FusionRuntime.h"
#include "Fusion/FusionNative.h"
#include "Fusion/FusionNativePlantwalker41.h"
#include "Fusion/FusionNativePlantDamage.h"
#include "Fusion/FusionNativePlantDisable363.h"
#include "Fusion/FusionNativeConveyor308.h"
#include "Fusion/FusionNativeAdventure273.h"
#include "Fusion/FusionNativeAdventureProgress273.h"
#include "Fusion/FusionNativeLastPlants269.h"
#include "Fusion/FusionNativeWorldRemainder269.h"
#include "Fusion/FusionNativeDeath.h"
#include "Fusion/FusionCherryRules.h"
#include "Fusion/FusionPotatoRules.h"
#include "Fusion/FusionNativeVisual.h"
#include "Fusion/FusionNativeBigSpike1487_41.h"
#include "Fusion/FusionNativeGlove.h"
#include "Fusion/FusionNativeGloveUI.h"
#include "Fusion/FusionNativeTools268.h"
#include "Fusion/FusionNativeMoneyAction.h"
#include "Fusion/FusionNativePlacement.h"
#include "Fusion/FusionNativeGarlic.h"
#include "Fusion/FusionNativePoison.h"
#include "Fusion/FusionNativeFireActionBatch.h"
#include "System/Music.h"
#include "System/SaveGame.h"
#include "Widget/LawnDialog.h"
#include "System/PlayerInfo.h"
#include "System/PoolEffect.h"
#include "System/PopDRMComm.h"
#include "System/TypingCheck.h"
#include "Widget/StoreScreen.h"
#include "Widget/AwardScreen.h"
#include "../Sexy.TodLib/Trail.h"
#include "Widget/ChallengeScreen.h"
#include "../Sexy.TodLib/TodDebug.h"
#include "../Sexy.TodLib/TodFoley.h"
#include "Widget/SeedChooserScreen.h"
#include "../Sexy.TodLib/Attachment.h"
#include "../Sexy.TodLib/Reanimator.h"
#include "../Sexy.TodLib/ReanimAtlas.h"
#include <limits>
#include "../SexyAppFramework/Dialog.h"
#include "../SexyAppFramework/MTRand.h"
#include "../Sexy.TodLib/TodParticle.h"
#include "../SexyAppFramework/SysFont.h"
#include "../Sexy.TodLib/EffectSystem.h"
#include "../Sexy.TodLib/TodStringFile.h"
#include "../SexyAppFramework/ImageFont.h"
#include "../SexyAppFramework/BassLoader.h"
#include "../SexyAppFramework/SoundManager.h"
#include "../SexyAppFramework/ButtonWidget.h"
#include "../SexyAppFramework/WidgetManager.h"
#include "../SexyAppFramework/SoundInstance.h"
#include "Widget/AchievementsScreen.h"
#include "../Sexy.TodLib/Definition.h"
#include "Net/NetManager.h"
#include "Net/NetPresentation.h"

using namespace LawnNet;

#include <immintrin.h> 

#include "ZenGarden.h"

#define SEXY_PERF_ENABLED
#include "../SexyAppFramework/PerfTimer.h"

//#define SEXY_MEMTRACE
//#include "../SexyAppFramework/memmgr.h"

bool gShownMoreSunTutorial = false;

//0x407B50
Board::Board(LawnApp* theApp)
{
	mApp = theApp;
	mApp->mBoard = this;
	TodHesitationTrace("preboard");

	mZombies.DataArrayInitialize(1024U, "zombies");
	mPlants.DataArrayInitialize(1024U, "plants");
	mProjectiles.DataArrayInitialize(1024U, "projectiles");
	mCoins.DataArrayInitialize(1024U, "coins");
	mLawnMowers.DataArrayInitialize(32U, "lawnmowers");
	mGridItems.DataArrayInitialize(128U, "griditems");
	TodHesitationTrace("board dataarrays");

	mApp->mEffectSystem->EffectSystemFreeAll();
	mBoardRandSeed = mApp->mAppRandSeed;
	if (mApp->IsSurvivalMode() || mApp->IsLastStandEndless(mApp->mGameMode))
	{
		mBoardRandSeed = Rand();
	}
	if (mApp->NetActive())
	{
		// co-op: both machines build the level from the shared seed
		mBoardRandSeed = (int)mApp->mNetBoardSeed;
	}
	mNextNetId = 0;
	mLastSnapshotTick = 0;
	mNetGhostTimeAcc = 0.0f;
	mNetLastApplyMs = 0;
	mNetPausedOverlay = false;
	mNetPresentedSlotMachineState = ChallengeState::STATECHALLENGE_NORMAL;
	mNetPresentedSlotMachineRollCount = 0;
	memset(&mNetIntroTargets, 0, sizeof(mNetIntroTargets));
	memset(&mNetGameplayCameraTargets, 0, sizeof(mNetGameplayCameraTargets));
	mNetPvPBrainScore = 0;
	mNetPvPKillScore = 0;
	mNetPvPBrains = 0;
	mNetPvPBrainTick = 0;
	mNetPvPLastPlantsEaten = 0;
	mNetDaveAppliedAnimKey = 255;
	mNetDaveAppliedMessageIndex = INT_MIN;
	mTDPath.clear();
	mNetDayPhase = 0;
	mNetNightBlend = 0;
	mNetWeatherTimer = 6000;
	mNetFogTimer = 0;
	mNetStormTimer = 0;
	mNetStormFlashKind = 0;
	mNetStormFlashCounter = 0;
	mNetTDLives = 5;
	mCoinBankFadeCount = 0;
	mLevel = 0;
	mCursorObject = new CursorObject();
	for (int i = 0; i < LawnNet::NET_MAX_PLAYERS; i++)
		mNetPlayerCursors[i] = nullptr;
	mNetPlayerCursors[0] = mCursorObject;
	if (mApp->NetActive())
	{
		for (int i = 1; i < LawnNet::NET_MAX_PLAYERS; i++)
			mNetPlayerCursors[i] = new CursorObject();
	}
	mCursorPreview = new CursorPreview();
	mSeedBank = new SeedBank();
	mCutScene = new CutScene();
	mSpecialGraveStoneX = -1;
	mSpecialGraveStoneY = -1;
	memset(mBushesID, 0, sizeof(mBushesID));
	mPoleX = mTreeX = WIDE_BOARD_WIDTH + WIDESCREEN_OFFSETX + 70;
	for (int i = 0; i < MAX_GRID_SIZE_X; i++)
	{
		for (int j = 0; j < MAX_GRID_SIZE_Y; j++)
		{
			mGridSquareType[i][j] = GridSquareType::GRIDSQUARE_GRASS;
			//mGridCelLook[i][j] = Rand(20);
			mGridCelOffset[i][j][0] = Rand(10) - 5;
			mGridCelOffset[i][j][1] = Rand(10) - 5;
		}

		/*for (int k = 0; k < MAX_GRID_SIZE_Y + 1; k++)
		{
			mGridCelFog[i][k] = 0;
		}*/
	}
	for (int i = 0; i < MAX_GRID_SIZE_X + 4; i++)
	{
		for (int k = 0; k < MAX_GRID_SIZE_Y + 1; k++)
		{
			mGridCelLook[i][k] = Rand(20);
			mGridCelFog[i][k] = 0;
		}
	}

	mFogOffset = 0.0f;
	mSunCountDown = 0;
	mShakeCounter = 0;
	mShakeAmountX = 0;
	mShakeAmountY = 0;
	mCameraTranform.LoadIdentity();
	mCameraClipRect = mApp->gBoardBounds;
	mCameraColor = Color::White;
	mDrawOnlyCamera = true;
	mPaused = false;
	mLevelAwardSpawned = false;
	mFlagRaiseCounter = 0;
	mIceTrapCounter = 0;
	mLevelComplete = false;
	mBoardFadeOutCounter = -1;
	mNextSurvivalStageCounter = 0;
	mScoreNextMowerCounter = 0;
	mProgressMeterWidth = 0;
	mPoolSparklyParticleID = ParticleSystemID::PARTICLESYSTEMID_NULL;
	mFogBlownCountDown = 0;
	mFwooshCountDown = 0;
	mTimeStopCounter = 0;
	mCobCannonCursorDelayCounter = 0;
	mCobCannonMouseX = 0;
	mCobCannonMouseY = 0;
	mDroppedFirstCoin = false;
	mBonusLawnMowersRemaining = 0;
	mEnableGraveStones = false;
	mHelpIndex = AdviceType::ADVICE_NONE;
	mEffectCounter = 0;
	mDrawCount = 0;
	mRiseFromGraveCounter = 0;
	mFinalWaveSoundCounter = 0;
	mKilledYeti = false;
	mTriggeredLawnMowers = 0;
	mPlayTimeActiveLevel = 0;
	mPlayTimeInactiveLevel = 0;
	mMaxSunPlants = 0;
	mStartDrawTime = 0;
	mIntervalDrawTime = 0;
	mIntervalDrawCountStart = 0;
	mPreloadTime = 0;
	mGameID = _time32(nullptr);
	mMinFPS = 1000.0f;
	mGravesCleared = 0;
	mPlantsEaten = 0;
	mPlantsShoveled = 0;
	mPeaShooterUsed = false; // @Patoke: added construct
	mCatapultPlantsUsed = false; // @Patoke: added construct
	mMushroomAndCoffeeBeansOnly = true; // @Patoke: added construct
	mMushroomsUsed = false; // @Patoke: added construct
	mLevelCoinsCollected = 0;
	mCoinsCollected = 0;
	mDiamondsCollected = 0;
	mPottedPlantsCollected = 0;
	mChocolateCollected = 0;
	mGargantuarsKillsByCornCob = 0;
	for (int y = 0; y < MAX_GRID_SIZE_Y; y++)
	{
		mFwooshCounterID[y] = 0;
		for (int x = 0; x < 12; x++)
		{
			mFwooshID[y][x] = ReanimationID::REANIMATIONID_NULL;
		}
	}
	mPrevMouseX = -1;
	mPrevMouseY = -1;
	mFinalBossKilled = false;
	mMustacheMode = mApp->mMustacheMode;
	mSuperMowerMode = mApp->mSuperMowerMode;
	mFutureMode = mApp->mFutureMode;
	mPinataMode = mApp->mPinataMode;
	mDanceMode = mApp->mDanceMode;
	mDaisyMode = mApp->mDaisyMode;
	mSukhbirMode = mApp->mSukhbirMode;
	mShowShovel = false;
	mToolTip = new ToolTipWidget();
	mDebugFont = new SDL3Font("C:\\Windows\\Fonts\\Arial.ttf", 10);
	mAdvice = new MessageWidget(mApp);
	mBackground = BackgroundType::BACKGROUND_1_DAY;
	mMainCounter = 0;
	mTutorialState = TutorialState::TUTORIAL_OFF;
	mTutorialTimer = -1;
	mTutorialParticleID = ParticleSystemID::PARTICLESYSTEMID_NULL;
	mChallenge = new Challenge();
	mClip = false;
	mDebugTextMode = DebugTextMode::DEBUG_TEXT_NONE;
	mMenuButton = new GameButton(0);
	mMenuButton->mDrawStoneButton = true;
	mTicks = 0;
#ifdef _REPLANTED_SPEED_CONTROL
		mSlowdownButton = MakeNewButton(Board::SLOWDOWN, this, "", nullptr, Sexy::IMAGE_SLOWDOWN_BUTTON, Sexy::IMAGE_SLOWDOWN_BUTTON_PRESSED, Sexy::IMAGE_SLOWDOWN_BUTTON_PRESSED);
		mSlowdownButton->Resize(mApp->mDDInterface->mWideScreenOffsetX, mApp->mDDInterface->mWideScreenOffsetY, Sexy::IMAGE_SLOWDOWN_BUTTON->GetWidth(), Sexy::IMAGE_SLOWDOWN_BUTTON->GetHeight());
		mSlowdownButton->mBtnNoDraw = true;
		mSlowdownButton->mDoFinger = true;
		mSlowdownButton->mTranslateX = 0;
		mSlowdownButton->mTranslateY = 0;

		mPauseButton = MakeNewButton(Board::PAUSE, this, "", nullptr, Sexy::IMAGE_PAUSE_BUTTON, Sexy::IMAGE_PAUSE_BUTTON_PRESSED, Sexy::IMAGE_PAUSE_BUTTON_PRESSED);
		mPauseButton->Resize(mApp->mDDInterface->mWideScreenOffsetX, mApp->mDDInterface->mWideScreenOffsetY, Sexy::IMAGE_PAUSE_BUTTON->GetWidth(), Sexy::IMAGE_PAUSE_BUTTON->GetHeight());
		mPauseButton->mBtnNoDraw = true;
		mPauseButton->mDoFinger = true;
		mPauseButton->mTranslateX = 0;
		mPauseButton->mTranslateY = 0;

		mSpeedupButton = MakeNewButton(Board::SPEEDUP, this, "", nullptr, Sexy::IMAGE_SPEEDUP_BUTTON, Sexy::IMAGE_SPEEDUP_BUTTON_PRESSED, Sexy::IMAGE_SPEEDUP_BUTTON_PRESSED);
		mSpeedupButton->Resize(mApp->mDDInterface->mWideScreenOffsetX, mApp->mDDInterface->mWideScreenOffsetY, Sexy::IMAGE_SPEEDUP_BUTTON->GetWidth(), Sexy::IMAGE_SPEEDUP_BUTTON->GetHeight());
		mSpeedupButton->mBtnNoDraw = true;
		mSpeedupButton->mDoFinger = true;
		mSpeedupButton->mTranslateX = 0;
		mSpeedupButton->mTranslateY = 0;
#endif
	mStoreButton = nullptr;
	mIgnoreMouseUp = false;
	mNukeCounter = 0;
	mMarigoldCount = 0;
	mGoldMagnetCount = 0;
	mSpawnedDiggerZombie = false;
	mDiggerHasReachLeftSide = false;
	mHadPlantedNuts = false;
	mHeldCounter = -1;
	mHeldStartX = -1;
	mHeldStartY = -1;
#ifdef _REPLANTED_SPEED_CONTROL
	mAllowSpeedMod = false;
	mPrevSpeedMod = SpeedMod::SPEED_NORMAL;
	mSpeedMod = SpeedMod::SPEED_NORMAL;
	mSlowMoCounter = 0;
	mQECounter = 0;
#endif
	mIsReplay = false;

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN || mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM)
	{
		mMenuButton->SetLabel(_S("[MAIN_MENU_BUTTON]"));
		mMenuButton->Resize(628 + mApp->mDDInterface->mWideScreenOffsetX, -10 + mApp->mDDInterface->mWideScreenOffsetY, 163, 46);

		if (mApp->IsScreenSaver())
		{
			mMenuButton->Resize(-1000, -1000, 163, 46);
		}

		mStoreButton = new GameButton(1);
		mStoreButton->mButtonImage = IMAGE_ZENSHOPBUTTON;
		mStoreButton->mOverImage = IMAGE_ZENSHOPBUTTON_HIGHLIGHT;
		mStoreButton->mDownImage = IMAGE_ZENSHOPBUTTON_HIGHLIGHT;
		mStoreButton->mParentWidget = this;
		mStoreButton->Resize(678 + mApp->mDDInterface->mWideScreenOffsetX, 33 + mApp->mDDInterface->mWideScreenOffsetY, IMAGE_ZENSHOPBUTTON->mWidth, 40);
	}
	else
	{
		mMenuButton->SetLabel(_S("[MENU_BUTTON]"));
		mMenuButton->Resize(681 + mApp->mDDInterface->mWideScreenOffsetX, -10 + mApp->mDDInterface->mWideScreenOffsetY, 117, 46);
	}

	if (mApp->IsLastStand())
	{
		mStoreButton = new GameButton(1);
		mStoreButton->mDrawStoneButton = true;
		mStoreButton->mBtnNoDraw = true;
		mStoreButton->mDisabled = true;
	}

	if (mApp->mGameMode == GameMode::GAMEMODE_UPSELL)
	{
		mMenuButton->SetLabel(_S("[MAIN_MENU_BUTTON]"));
		mMenuButton->Resize(628 + mApp->mDDInterface->mWideScreenOffsetX, -10 + mApp->mDDInterface->mWideScreenOffsetY, 163, 46);

		mStoreButton = new GameButton(1);
		mStoreButton->mDrawStoneButton = true;
		mStoreButton->mBtnNoDraw = true;
		mStoreButton->SetLabel(_S("[GET_FULL_VERSION_BUTTON]"));
	}	

#ifdef _DS_MINIGAMES
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIE_TRAP)
	{
		mStoreButton = new GameButton(1);
		mStoreButton->mButtonImage = IMAGE_CAGEICON;
		mStoreButton->mOverImage = IMAGE_CAGEICON;
		mStoreButton->mDownImage = IMAGE_CAGEICON;
		mStoreButton->mParentWidget = this;
		mStoreButton->Resize(BOARD_WIDTH - IMAGE_CAGEICON->GetWidth() + mApp->mDDInterface->mWideScreenOffsetX, mMenuButton->mY + mMenuButton->mHeight + 10, IMAGE_CAGEICON->GetWidth(), IMAGE_CAGEICON->GetHeight());
	}
#endif
}

//0x408670、0x408690
Board::~Board()
{
	delete mAdvice;
	for (int i = 1; i < LawnNet::NET_MAX_PLAYERS; i++)
		delete mNetPlayerCursors[i];
	// Slot zero is the cursor this Board owns.  mCursorObject may temporarily
	// point at a remote player's cursor while host-authoritative input executes.
	delete mNetPlayerCursors[0];
	delete mCursorPreview;
	delete mSeedBank;
	if (mMenuButton)
	{
		delete mMenuButton;
	}
#ifdef _REPLANTED_SPEED_CONTROL
	if (mSlowdownButton)
	{
		delete mSlowdownButton;
	}
	if (mPauseButton)
	{
		delete mPauseButton;
	}
	if (mSpeedupButton)
	{
		delete mSpeedupButton;
	}
#endif
	if (mStoreButton)
	{
		delete mStoreButton;
	}
	mZombies.DataArrayDispose();
	mPlants.DataArrayDispose();
	mProjectiles.DataArrayDispose();
	mCoins.DataArrayDispose();
	mLawnMowers.DataArrayDispose();
	mGridItems.DataArrayDispose();
	if (mToolTip)
	{
		delete mToolTip;
	}
	if (mDebugFont)
	{
		delete mDebugFont;
	}
	delete mCutScene;
	delete mChallenge;
}

void BoardInitForPlayer()
{
	gShownMoreSunTutorial = false;
}

//0x408A70
void Board::DisposeBoard()
{
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
		mApp->mZenGarden->LeaveGarden();
	if (mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM)
		mChallenge->TreeOfWisdomLeave();

	mApp->mSoundSystem->StopFoley(FoleyType::FOLEY_RAIN);
	mApp->mZenGarden->mBoard = nullptr;
	mApp->CrazyDaveDie();
	mApp->mEffectSystem->EffectSystemFreeAll();
}

//0x408B00
bool Board::AreEnemyZombiesOnScreen()
{
	Zombie* aZombie = nullptr;
	while (IterateZombies(aZombie))
	{
		if (aZombie->mHasHead && !aZombie->IsDeadOrDying() && !aZombie->mMindControlled)
		{
			return true;
		}
	}
	return false;
}

//0x408B60
// GOTY @Patoke: 0x40B4A0
int Board::CountZombiesOnScreen()
{
	int aCount = 0;
	Zombie* aZombie = nullptr;
	while (IterateZombies(aZombie))
	{
		if (aZombie->mHasHead && !aZombie->IsDeadOrDying() && !aZombie->mMindControlled && aZombie->IsOnBoard())
		{
			aCount++;
		}
	}
	return aCount;
}

// GOTY @Patoke: 0x40B3B0
int Board::GetLiveGargantuarCount() {
	int aCount = 0;
	Zombie* aZombie = nullptr;
	while (IterateZombies(aZombie))
	{
		if (!aZombie->mDead && aZombie->mHasHead && !aZombie->IsDeadOrDying() && aZombie->IsOnBoard() && (aZombie->mZombieType == ZombieType::ZOMBIE_GARGANTUAR || aZombie->mZombieType == ZombieType::ZOMBIE_REDEYE_GARGANTUAR))
		{
			aCount++;
		}
	}
	return aCount;
}

//0x408BF0
int Board::CountUntriggerLawnMowers()
{
	int aCount = 0;
	LawnMower* aLawnMower = nullptr;
	while (IterateLawnMowers(aLawnMower))
	{
		if (aLawnMower->mMowerState != LawnMowerState::MOWER_TRIGGERED && aLawnMower->mMowerState != LawnMowerState::MOWER_SQUISHED)
		{
			aCount++;
		}
	}
	return aCount;
}

//0x408C30
void Board::TryToSaveGame()
{
	if (mApp && mApp->GetContentMode() == LawnFusion::ContentMode::Fusion) return;
	if (mApp && mApp->mNetBlockProfileSave)
	{
		NetTrace("save game blocked entry=Board::TryToSaveGame level=%d mode=%d", mLevel, (int)mApp->mGameMode);
		return;
	}

	SexyString aFileName = GetSavedGameName(mApp->mGameMode, mApp->mPlayerInfo->mId, mLevel);

	if (NeedSaveGame())
	{
		if (mBoardFadeOutCounter > 0)
		{
			CompleteEndLevelSequenceForSaving();
			return;
		}

		MkDir(GetAppDataFolder() + _S("userdata"));
		if (!mApp->mMusic->mMusicInterface)
			mApp->mMusic->mMusicInterface = gSexyAppBase->mMusicInterface;
		mApp->mMusic->GameMusicPause(true);
		LawnSaveGame(this, aFileName);
		mApp->ClearUpdateBacklog();
		SurvivalSaveScore();
	}
}

//0x408DA0
bool Board::NeedSaveGame()
{
	if (mApp && mApp->GetContentMode() == LawnFusion::ContentMode::Fusion) return false;
	if (mApp && mApp->mNetBlockProfileSave)
		return false;

	return 
		mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_ICE && 
		mApp->mGameMode != GameMode::GAMEMODE_UPSELL && 
		mApp->mGameMode != GameMode::GAMEMODE_INTRO && 
		mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN && 
		mApp->mGameMode != GameMode::GAMEMODE_TREE_OF_WISDOM && 
		mApp->mGameScene == GameScenes::SCENE_PLAYING;
}

void Board::SaveGame(const SexyString& theFileName)
{
	if (mApp && mApp->mNetBlockProfileSave)
	{
		NetTrace("save game blocked entry=Board::SaveGame level=%d mode=%d", mLevel, (int)mApp->mGameMode);
		return;
	}

	LawnSaveGame(this, theFileName);
}

void Board::ResetFPSStats()
{
	DWORD aTickCount = GetTickCount();
	mStartDrawTime = aTickCount;
	mIntervalDrawTime = aTickCount;
	mDrawCount = 1;
	mIntervalDrawCountStart = 1;
}

//0x408DE0
bool Board::LoadGame(const SexyString& theFileName)
{
	if (!LawnLoadGame(this, theFileName))
		return false;

	LoadBackgroundImages();
	mApp->ClearUpdateBacklog();
	ResetFPSStats();
	UpdateLayers();
	return true;
}

//0x408E40
GridItem* Board::GetGridItemAt(GridItemType theGridItemType, int theGridX, int theGridY)
{
	GridItem* aGridItem = nullptr;
	while (IterateGridItems(aGridItem))
	{
		if (aGridItem->mGridX == theGridX && aGridItem->mGridY == theGridY && aGridItem->mGridItemType == theGridItemType)
		{
			return aGridItem;
		}
	}
	return nullptr;
}

//0x408E90
GridItem* Board::GetRake()
{
	GridItem* aGridItem = nullptr;
	while (IterateGridItems(aGridItem))
	{
		if (aGridItem->mGridItemType == GridItemType::GRIDITEM_RAKE)
		{
			return aGridItem;
		}
	}
	return nullptr;
}

GridItem* Board::GetCraterAt(int theGridX, int theGridY)
{
	return GetGridItemAt(GridItemType::GRIDITEM_CRATER, theGridX, theGridY);
}

GridItem* Board::GetGraveStoneAt(int theGridX, int theGridY)
{
	return GetGridItemAt(GridItemType::GRIDITEM_GRAVESTONE, theGridX, theGridY);
}

GridItem* Board::GetLadderAt(int theGridX, int theGridY)
{
	return GetGridItemAt(GridItemType::GRIDITEM_LADDER, theGridX, theGridY);
}

GridItem* Board::GetScaryPotAt(int theGridX, int theGridY)
{
	return GetGridItemAt(GridItemType::GRIDITEM_SCARY_POT, theGridX, theGridY);
}

GridItem* Board::GetSquirrelAt(int theGridX, int theGridY)
{
	return GetGridItemAt(GridItemType::GRIDITEM_SQUIRREL, theGridX, theGridY);
}

GridItem* Board::GetZenToolAt(int theGridX, int theGridY)
{
	return GetGridItemAt(GridItemType::GRIDITEM_ZEN_TOOL, theGridX, theGridY);
}

//0x408ED0
bool Board::CanAddGraveStoneAt(int theGridX, int theGridY)
{
	if (GetGridSquareTypeAt(theGridX, theGridY) != GridSquareType::GRIDSQUARE_GRASS && GetGridSquareTypeAt(theGridX, theGridY) != GridSquareType::GRIDSQUARE_HIGH_GROUND)
	{
		return false;
	}

	GridItem* aGridItem = nullptr;
	while (IterateGridItems(aGridItem))
	{
		if (aGridItem->mGridX == theGridX && aGridItem->mGridY == theGridY)
		{
			if (aGridItem->mGridItemType == GridItemType::GRIDITEM_GRAVESTONE || 
				aGridItem->mGridItemType == GridItemType::GRIDITEM_CRATER || 
				aGridItem->mGridItemType == GridItemType::GRIDITEM_LADDER)
				return false;
		}
	}
	return true;
}

int Board::MakeRenderOrder(RenderLayer theRenderLayer, int theRow, int theLayerOffset)
{
	return theRow * (int)RenderLayer::RENDER_LAYER_ROW_OFFSET + theRenderLayer + theLayerOffset;
}

//0x408F40
GridItem* Board::AddALadder(int theGridX, int theGridY)
{
	GridItem* aLadder = mGridItems.DataArrayAlloc();
	aLadder->mGridItemType = GridItemType::GRIDITEM_LADDER;
	aLadder->mRenderOrder = MakeRenderOrder(RenderLayer::RENDER_LAYER_PLANT, theGridY, 800);
	aLadder->mGridX = theGridX;
	aLadder->mGridY = theGridY;
	if (mApp->NetIsHost())
	{
		aLadder->mNetId = NetAllocId();
	}
	return aLadder;
}

//0x408F80
GridItem* Board::AddACrater(int theGridX, int theGridY)
{
	GridItem* aCrater = mGridItems.DataArrayAlloc();
	aCrater->mGridItemType = GridItemType::GRIDITEM_CRATER;
	aCrater->mRenderOrder = MakeRenderOrder(RenderLayer::RENDER_LAYER_GROUND, theGridY, 1);
	aCrater->mGridX = theGridX;
	aCrater->mGridY = theGridY;
	if (mApp->NetIsHost())
	{
		aCrater->mNetId = NetAllocId();
	}
	return aCrater;
}

GridItem* Board::AddAGraveStone(int theGridX, int theGridY)
{
	GridItem* aGraveStone = mGridItems.DataArrayAlloc();
	aGraveStone->mGridItemType = GridItemType::GRIDITEM_GRAVESTONE;
	aGraveStone->mGridItemCounter = -Rand(50);
	aGraveStone->mRenderOrder = MakeRenderOrder(RenderLayer::RENDER_LAYER_GRAVE_STONE, theGridY, 3);
	aGraveStone->mGridX = theGridX;
	aGraveStone->mGridY = theGridY;
	if (mApp->NetIsHost())
	{
		aGraveStone->mNetId = NetAllocId();
	}
	return aGraveStone;
}

//0x408FC0
void Board::AddGraveStones(int theGridX, int theCount, MTRand& theLevelRNG)
{
	TOD_ASSERT(theCount <= MAX_GRID_SIZE_Y);

	// 这里姑且加一个原版没有的、对于本列能否生成墓碑的判断
	// 如果没有这个判断，当本列不存在足够多的格子可以放置墓碑时，游戏会卡死
	GridItem* aGridItem = nullptr;
	//bool aAllowGraveStone[MAX_GRID_SIZE_Y] = { false };
	int aGridAllowGraveStonesCount = 0;
	for (int y = 0; y < MAX_GRID_SIZE_Y; y++)
	{
		if (CanAddGraveStoneAt(theGridX, y))
		{
			aGridAllowGraveStonesCount++;
		}
	}
	theCount = min(theCount, aGridAllowGraveStonesCount);

	int i = 0;
	while (i < theCount)
	{
		int aGridY = theLevelRNG.Next((unsigned long)MAX_GRID_SIZE_Y);
		//if (aAllowGraveStone[aGridY])
		//{
		//	aAllowGraveStone[aGridY] = false;
		//	GridItem* aGraveStone = AddAGraveStone(theGridX, aGridY);
		//	++i;
		//}
		// 上述写法虽然效率更高，但当 AddAGraveStone() 函数被修改后，不能保证 aAllowGraveStone 仍然有效
		// 故这里仍然采用如下的原版的写法，仅在上面对 theCount 进行修正
		if (CanAddGraveStoneAt(theGridX, aGridY))
		{
			GridItem* aGraveStone = AddAGraveStone(theGridX, aGridY);
			++i;
		}
	}
}

//0x409050
int Board::GetNumWavesPerFlag()
{
	return (mApp->IsFirstTimeAdventureMode() && mNumWaves < 10) ? mNumWaves : 10;
}

//0x409080
bool Board::IsFlagWave(int theWaveNumber)
{
	if (mApp->IsFirstTimeAdventureMode() && mLevel == 1 /*&& mApp->mPlayerLevelRef <= 4*/)
		return false;

#ifdef _DS_MINIGAMES
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BOMB_ALL_TOGETHER || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIE_TRAP)
		return false;
#endif

	int aWavesPerFlag = GetNumWavesPerFlag();
	return theWaveNumber % aWavesPerFlag == aWavesPerFlag - 1;
}

//0x4090F0
void ZombiePickerInitForWave(ZombiePicker* theZombiePicker)
{
	memset(theZombiePicker, 0, sizeof(ZombiePicker));
}

//0x409170
void ZombiePickerInit(ZombiePicker* theZombiePicker)
{
	ZombiePickerInitForWave(theZombiePicker);
	memset(theZombiePicker->mAllWavesZombieTypeCount, 0, sizeof(theZombiePicker->mAllWavesZombieTypeCount));
}


//0x409240
void Board::PutZombieInWave(ZombieType theZombieType, int theWaveNumber, ZombiePicker* theZombiePicker)
{
	TOD_ASSERT(theWaveNumber < MAX_ZOMBIE_WAVES && theZombiePicker->mZombieCount < MAX_ZOMBIES_IN_WAVE);
	mZombiesInWave[theWaveNumber][theZombiePicker->mZombieCount++] = theZombieType;
	if (theZombiePicker->mZombieCount < MAX_ZOMBIES_IN_WAVE)
	{
		mZombiesInWave[theWaveNumber][theZombiePicker->mZombieCount] = ZombieType::ZOMBIE_INVALID;
	}
	theZombiePicker->mZombiePoints -= GetZombieDefinition(theZombieType).mZombieValue;
	theZombiePicker->mZombieTypeCount[theZombieType]++;
	theZombiePicker->mAllWavesZombieTypeCount[theZombieType]++;
}

//0x409290
void Board::PutInMissingZombies(int theWaveNumber, ZombiePicker* theZombiePicker)
{
	for (ZombieType aZombieType = ZombieType::ZOMBIE_NORMAL; aZombieType < ZombieType::NUM_ZOMBIE_TYPES; aZombieType = (ZombieType)((int)aZombieType + 1))
	{
		if (theZombiePicker->mZombieTypeCount[(int)aZombieType] <= 0 && aZombieType != ZombieType::ZOMBIE_YETI && 
			(CanZombieSpawnOnLevel(aZombieType, mLevel) || !mApp->IsAdventureMode() && mZombieAllowed[(int)aZombieType]))
		{
			PutZombieInWave(aZombieType, theWaveNumber, theZombiePicker);
		}
	}
}

//0x4092E0
void Board::PickZombieWaves()
{
	// ====================================================================================================
	// ▲ 设定关卡总波数
	// ====================================================================================================
	if (mApp->IsAdventureMode())
	{
		if (mApp->IsWhackAZombieLevel())
		{
			mNumWaves = 8;
		}
		else
		{
			mNumWaves = gZombieWaves[ClampInt(abs(mLevel) - 1, 0, 49)];
			if ((!mApp->IsFirstTimeAdventureMode() /*|| mApp->mPlayerLevelRef > 4*/) && !mApp->IsMiniBossLevel())
			{
				mNumWaves = mNumWaves < 10 ? 20 : mNumWaves + 10;
			}
		}
	}
	else
	{
		GameMode aGameMode = mApp->mGameMode;
		if (aGameMode == GameMode::GAMEMODE_COOP_PVP)
			mNumWaves = 0;
		else if (mApp->IsSurvivalMode() || mApp->IsLastStand())
			mNumWaves = GetNumWavesPerSurvivalStage();
		else if (aGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN || aGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM || mApp->IsSquirrelLevel())
			mNumWaves = 0;
		else if (aGameMode == GameMode::GAMEMODE_CHALLENGE_WHACK_A_ZOMBIE)
			mNumWaves = 12;
		else if (aGameMode == GameMode::GAMEMODE_CHALLENGE_WALLNUT_BOWLING || aGameMode == GameMode::GAMEMODE_CHALLENGE_AIR_RAID ||
				 aGameMode == GameMode::GAMEMODE_CHALLENGE_GRAVE_DANGER || aGameMode == GameMode::GAMEMODE_CHALLENGE_HIGH_GRAVITY ||
				 aGameMode == GameMode::GAMEMODE_CHALLENGE_PORTAL_COMBAT || aGameMode == GameMode::GAMEMODE_CHALLENGE_WAR_AND_PEAS ||
				 aGameMode == GameMode::GAMEMODE_CHALLENGE_INVISIGHOUL 
#ifdef _MOBILE_MINIGAMES
				|| aGameMode == GameMode::GAMEMODE_CHALLENGE_BUTTERED_POPCORN
#endif
#ifdef _DS_MINIGAMES

				|| aGameMode == GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE
#endif
			)
			mNumWaves = 20;
		else if (mApp->IsStormyNightLevel() || mApp->IsLittleTroubleLevel() || mApp->IsBungeeBlitzLevel() ||
				 aGameMode == GameMode::GAMEMODE_CHALLENGE_COLUMN || mApp->IsShovelLevel() || aGameMode == GameMode::GAMEMODE_CHALLENGE_WAR_AND_PEAS_2 ||
				 aGameMode == GameMode::GAMEMODE_CHALLENGE_WALLNUT_BOWLING_2 || aGameMode == GameMode::GAMEMODE_CHALLENGE_POGO_PARTY
#ifdef _DS_MINIGAMES

			|| aGameMode == GameMode::GAMEMODE_CHALLENGE_BOMB_ALL_TOGETHER
#endif
			)
			mNumWaves = 30;
		else
			mNumWaves = 40;
	}

	const int aBaseWaveCount = mNumWaves;
	int aBasePointTotal = 0, aScaledPointTotal = 0;
	const int aDifficulty = GetCoopDifficulty();
	if (aDifficulty > 1 && mNumWaves > 0)
		mNumWaves = GetDifficultyFamily() == DifficultyFamily::FiniteAmmo ? mNumWaves :
			DifficultyWaveCount(mNumWaves, aDifficulty, MAX_ZOMBIE_WAVES);

	// ====================================================================================================
	// ▲ 一些准备工作
	// ====================================================================================================
	ZombiePicker aZombiePicker;
	ZombiePickerInit(&aZombiePicker);
	ZombieType aIntroZombieType = GetIntroducedZombieType();
	TOD_ASSERT(mNumWaves <= MAX_ZOMBIE_WAVES);

	// ====================================================================================================
	// ▲ 遍历每一波并填充每波的出怪列表
	// ====================================================================================================
	for (int aWave = 0; aWave < mNumWaves; aWave++)
	{
		ZombiePickerInitForWave(&aZombiePicker);
		mZombiesInWave[aWave][0] = ZombieType::ZOMBIE_INVALID;

		bool aIsFlagWave = IsFlagWave(aWave);
		bool aIsFinalWave = aWave == mNumWaves - 1;

		if (mApp->IsLastStand() && !mApp->IsLastStandEndless(mApp->mGameMode) && mChallenge->mSurvivalStage != LAST_STAND_FLAGS - 1)
			aIsFinalWave = false;

		if (mApp->IsBungeeBlitzLevel() && aIsFlagWave)
		{
			// 蹦极闪电战关卡的每大波固定刷出 5 只蹦极僵尸
			for (int _i = 0; _i < 5; _i++)
				PutZombieInWave(ZombieType::ZOMBIE_BUNGEE, aWave, &aZombiePicker);

			if (!aIsFinalWave)
				continue;
		}

		// ------------------------------------------------------------------------------------------------
		// △ 计算该波的僵尸总点数
		// ------------------------------------------------------------------------------------------------
		int& aZombiePoints = aZombiePicker.mZombiePoints;
		// 根据关卡计算本波的基础僵尸点数
		if (mApp->IsLastStand())
		{
			aZombiePoints = (mChallenge->mSurvivalStage * GetNumWavesPerSurvivalStage() + aWave + 10) * 2 / 5 + 1;
		}
		else if (mApp->IsSurvivalMode() && mChallenge->mSurvivalStage > 0)
		{
			aZombiePoints = (mChallenge->mSurvivalStage * GetNumWavesPerSurvivalStage() + aWave) * 2 / 5 + 1;
			// co-op endless: waves grow steadily stronger over time
			if (mApp->IsCoopEndlessMode(mApp->mGameMode))
				aZombiePoints = (int)(aZombiePoints * (1.0f + mChallenge->mSurvivalStage * 0.15f));
		}
		else if (mApp->IsAdventureMode() && (mApp->HasFinishedAdventure() /*|| mApp->mPlayerLevelRef > 4*/) && mLevel != 5)
		{
			aZombiePoints = aWave * 2 / 5 + 1;
		}
		else
		{
			aZombiePoints = aWave / 3 + 1;
		}

		// 旗帜波的特殊调整
		if (aIsFlagWave)
		{
			int aPlainZombiesNum = min(aZombiePoints, 8);
			aZombiePoints *= 2.5f;

			if (mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_WAR_AND_PEAS && mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_WAR_AND_PEAS_2)
			{
				//if (mZombieAllowed[ZombieType::ZOMBIE_NORMAL])
				{
					for (int _i = 0; _i < aPlainZombiesNum; _i++)
					{
						PutZombieInWave(ZombieType::ZOMBIE_NORMAL, aWave, &aZombiePicker);
					}
				}
				PutZombieInWave(ZombieType::ZOMBIE_FLAG, aWave, &aZombiePicker);
			}
		}

		// 部分关卡的多倍出怪
		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_COLUMN)
		{
			aZombiePoints *= 6;
		}
#ifdef _MOBILE_MINIGAMES
		else if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BUTTERED_POPCORN)
		{
			aZombiePoints *= 5;
		}
#endif
		else if (mApp->IsLittleTroubleLevel() || mApp->IsWallnutBowlingLevel())
		{
			aZombiePoints *= 4;
		}
		else if (mApp->IsMiniBossLevel())
		{
			aZombiePoints *= 3;
		}
		else if (mApp->IsStormyNightLevel() && mApp->IsAdventureMode())
		{
			aZombiePoints *= 3;
		}
		else if (mApp->IsShovelLevel() || mApp->IsBungeeBlitzLevel() || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_PORTAL_COMBAT || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_INVISIGHOUL)
		{
			aZombiePoints *= 2;
		}
#ifdef _DS_MINIGAMES
		else if (mApp->mGameMode == GAMEMODE_CHALLENGE_BOMB_ALL_TOGETHER) {
			aZombiePoints *= 1.5f;
		}
#endif
		
		// ------------------------------------------------------------------------------------------------
		// △ 向出怪列表中加入固定刷出的僵尸
		// ------------------------------------------------------------------------------------------------
		const int aBasePoints = aZombiePoints;
		if (aDifficulty > 1)
			aZombiePoints = GetDifficultyFamily() == DifficultyFamily::FiniteAmmo ? aZombiePoints :
				DifficultyWavePoints(aZombiePoints, aDifficulty);
		if (IsTowerDefense())
		{
			aZombiePoints *= 2;
			// A long road gives ample firing time: every flag wave needs a real
			// tank, independently of random weighted picks and campaign unlocks.
			if (aIsFlagWave)
				PutZombieInWave(ZombieType::ZOMBIE_GARGANTUAR, aWave, &aZombiePicker);
		}
		if (aWave < aBaseWaveCount) aBasePointTotal += aBasePoints;
		aScaledPointTotal += aZombiePoints;

		// 部分新出现的僵尸会在特定波固定刷出
		if (aIntroZombieType != ZombieType::ZOMBIE_INVALID && aIntroZombieType != ZombieType::ZOMBIE_DUCKY_TUBE)
		{
			bool aSpawnIntro = false;
			if ((aIntroZombieType == ZombieType::ZOMBIE_DIGGER || aIntroZombieType == ZombieType::ZOMBIE_BALLOON))
			{
				if (aWave + 1== 7 || aIsFinalWave)
				{
					aSpawnIntro = true;
				}
			}
			else if (aIntroZombieType == ZombieType::ZOMBIE_YETI)
			{
				if (aWave == mNumWaves / 2 && !mApp->mSawYeti)
				{
					aSpawnIntro = true;
				}
			}
			else if (aWave == mNumWaves / 2 || aIsFinalWave)
			{
				aSpawnIntro = true;
			}

			if (aSpawnIntro)
			{
				PutZombieInWave(aIntroZombieType, aWave, &aZombiePicker);
			}
		}

		// 5-10 关卡的最后一波加入一只伽刚特尔
		if (mLevel == 50 && aIsFinalWave)
		{
			PutZombieInWave(ZombieType::ZOMBIE_GARGANTUAR, aWave, &aZombiePicker);
		}
		// 冒险模式关卡的最后一波会出现本关卡可能出现的所有僵尸
		if (/*mApp->IsAdventureMode()*/ !mApp->IsSurvivalEndless(mApp->mGameMode) && !mApp->IsLastStandEndless(mApp->mGameMode) && aIsFinalWave)
		{
			PutInMissingZombies(aWave, &aZombiePicker);
		}
		// 柱子关卡的特殊出怪
		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_COLUMN)
		{
			// 每大波的第 5 小波，固定出现 10 只扶梯僵尸
			if (aWave % 10 == 5)
			{
				for (int _i = 0; _i < 10; _i++)
				{
					PutZombieInWave(ZombieType::ZOMBIE_LADDER, aWave, &aZombiePicker);
				}
			}

			// 每大波的第 8 小波，固定出现 10 只玩偶匣僵尸
			if (aWave % 10 == 8)
			{
				for (int _i = 0; _i < 10; _i++)
				{
					PutZombieInWave(ZombieType::ZOMBIE_JACK_IN_THE_BOX, aWave, &aZombiePicker);
				}
			}

			// 第 19/29 小波，固定出现 3/5 只伽刚特尔
			if (aWave == 19)
			{
				for (int _i = 0; _i < 3; _i++)
				{
					PutZombieInWave(ZombieType::ZOMBIE_GARGANTUAR, aWave, &aZombiePicker);
				}
			}
			if (aWave == 29)
			{
				for (int _i = 0; _i < 5; _i++)
				{
					PutZombieInWave(ZombieType::ZOMBIE_GARGANTUAR, aWave, &aZombiePicker);
				}
			}
		}
#ifdef _DS_MINIGAMES
		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE) {
			if (aWave == 0 || aWave == 1 || aWave >= 5 && aWave <= 7 || aWave >= 9 && aWave <= 11 ||
				aWave >= 13 && aWave <= 17)
				PutZombieInWave(ZOMBIE_TRAFFIC_CONE, aWave, &aZombiePicker);

			if (aWave == 2 || aWave == 4)
				PutZombieInWave(ZOMBIE_PAIL, aWave, &aZombiePicker);

			if (aWave == 3)
				PutZombieInWave(ZOMBIE_POLEVAULTER, aWave, &aZombiePicker);

			if (aWave == 8)
				PutZombieInWave(ZOMBIE_DOOR, aWave, &aZombiePicker);

			if (aWave == 12)
				PutZombieInWave(ZOMBIE_ZAMBONI, aWave, &aZombiePicker);

			if (aWave == 18)
				PutZombieInWave(ZOMBIE_GARGANTUAR, aWave, &aZombiePicker);
		}

		if (mApp->mGameMode == GAMEMODE_CHALLENGE_BOMB_ALL_TOGETHER) {
			if (aWave == 19) {
				PutZombieInWave(ZombieType::ZOMBIE_GARGANTUAR, aWave, &aZombiePicker);
				PutZombieInWave(ZombieType::ZOMBIE_GARGANTUAR, aWave, &aZombiePicker);
			}
		}
#endif
		// ------------------------------------------------------------------------------------------------
		// △ 剩余的僵尸点数用于向列表中补充随机僵尸
		// ------------------------------------------------------------------------------------------------
		while (aZombiePoints > 0 && aZombiePicker.mZombieCount < MAX_ZOMBIES_IN_WAVE)
		{
			ZombieType aZombieType = PickZombieType(aZombiePoints, aWave, &aZombiePicker);
			if (aZombieType == ZombieType::ZOMBIE_INVALID) break;
			PutZombieInWave(aZombieType, aWave, &aZombiePicker);
		}
	}
	if (mApp->CoopSmokeActive())
		mApp->CoopSmokeRecordModeWavePlan(aBaseWaveCount, mNumWaves, aBasePointTotal, aScaledPointTotal);
}

//0x40A110
int Board::GetLevelRandSeed()
{
	// A profile id is intentionally part of stock single-player variety, but it
	// is private per peer.  Using it in co-op makes survival repicks build
	// different allowed-zombie tables and chooser recommendations before the
	// authoritative snapshots arrive.  The board seed is session-canonical.
	int aRndSeed = mBoardRandSeed;
	if (!mApp->NetActive())
		aRndSeed += mApp->mPlayerInfo->mId;
	if (mApp->IsAdventureMode())
	{
		aRndSeed += mApp->mPlayerInfo->mFinishedAdventure * 101 + mLevel;
	}
	else
	{
		aRndSeed += mChallenge->mSurvivalStage * 101 + mApp->mGameMode;
	}
	return aRndSeed;
}

//0x40A160
void Board::LoadBackgroundImages()
{
	LawnNet::NetTrace("LoadBackgroundImages begin board=%p background=%d level=%d mode=%d client=%d",
		(void*)this, (int)mBackground, mLevel, (int)mApp->mGameMode, mApp->NetIsClient() ? 1 : 0);
	switch (mBackground)
	{
	case BackgroundType::BACKGROUND_1_DAY:
		TodLoadResources("DelayLoad_Background1");
		if ((mApp->IsAdventureMode() && mLevel <= 4) ||
			mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_RESODDED ||
			mApp->mGameMode == GameMode::GAMEMODE_COOP_TOWER_DEFENSE)
		{
			TodLoadResources("DelayLoad_BackgroundUnsodded");
		}
		break;

	case BackgroundType::BACKGROUND_2_NIGHT:
		TodLoadResources("DelayLoad_Background2");
		break;

	case BackgroundType::BACKGROUND_3_POOL:
		TodLoadResources("DelayLoad_Background3");
		break;

	case BackgroundType::BACKGROUND_4_FOG:
		TodLoadResources("DelayLoad_Background4");
		break;

	case BackgroundType::BACKGROUND_5_ROOF:
		TodLoadResources("DelayLoad_Background5");
		break;

	case BackgroundType::BACKGROUND_6_BOSS:
	case BackgroundType::BACKGROUND_6:
		TodLoadResources("DelayLoad_Background6");
		break;

	case BackgroundType::BACKGROUND_GREENHOUSE:
		TodLoadResources("DelayLoad_GreenHouseGarden");
		TodLoadResources("DelayLoad_GreenHouseOverlay");
		break;

	case BackgroundType::BACKGROUND_TREEOFWISDOM:
		ReanimatorEnsureDefinitionLoaded(ReanimationType::REANIM_TREEOFWISDOM, true);
		break;

	case BackgroundType::BACKGROUND_ZOMBIQUARIUM:
		TodLoadResources("DelayLoad_Zombiquarium");
		TodLoadResources("DelayLoad_GreenHouseOverlay");
		break;

	case BackgroundType::BACKGROUND_MUSHROOM_GARDEN:
		TodLoadResources("DelayLoad_MushroomGarden");
		break;

	default:
		TOD_ASSERT();
		break;
	}
	if (IsEndlessT())
	{
		// Weather can change after the chooser, so both backdrops and native
		// accelerated/software fog must already be available on every peer.
		TodLoadResources("DelayLoad_Background1");
		TodLoadResources("DelayLoad_Background2");
		TodLoadResources("DelayLoad_Background4");
	}
	LawnNet::NetTrace("LoadBackgroundImages complete board=%p background=%d day=%p unsodded=%p night=%p pool=%p fog=%p roof=%p",
		(void*)this, (int)mBackground, (void*)Sexy::IMAGE_BACKGROUND1,
		(void*)Sexy::IMAGE_BACKGROUND1UNSODDED, (void*)Sexy::IMAGE_BACKGROUND2, (void*)Sexy::IMAGE_BACKGROUND3,
		(void*)Sexy::IMAGE_BACKGROUND4, (void*)Sexy::IMAGE_BACKGROUND5);
}

//0x40A550
void Board::PickBackground()
{
	switch (mApp->mGameMode)
	{
	case GameMode::GAMEMODE_ADVENTURE:
		if (abs(mLevel) <= 1 * LEVELS_PER_AREA)
		{
			mBackground = BackgroundType::BACKGROUND_1_DAY;
		}
		else if (abs(mLevel) <= 2 * LEVELS_PER_AREA)
		{
			mBackground = BackgroundType::BACKGROUND_2_NIGHT;
		}
		else if (abs(mLevel) <= 3 * LEVELS_PER_AREA)
		{
			mBackground = BackgroundType::BACKGROUND_3_POOL;
		}
		else if (mApp->IsScaryPotterLevel())
		{
			mBackground = BackgroundType::BACKGROUND_2_NIGHT;
		}
		else if (abs(mLevel) <= 4 * LEVELS_PER_AREA)
		{
			mBackground = BackgroundType::BACKGROUND_4_FOG;
		}
		else if (abs(mLevel) < FINAL_LEVEL)
		{
			mBackground = BackgroundType::BACKGROUND_5_ROOF;
		}
		else if (abs(mLevel) == FINAL_LEVEL)
		{
			mBackground = BackgroundType::BACKGROUND_6_BOSS;
		}
		else
		{
			mBackground = BackgroundType::BACKGROUND_6;
		}
		break;

	case GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_1:
	case GameMode::GAMEMODE_SURVIVAL_HARD_STAGE_1:
	case GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_1:
	case GameMode::GAMEMODE_CHALLENGE_WAR_AND_PEAS:
	case GameMode::GAMEMODE_CHALLENGE_WALLNUT_BOWLING:
	case GameMode::GAMEMODE_CHALLENGE_SLOT_MACHINE:
	case GameMode::GAMEMODE_CHALLENGE_SEEING_STARS:
	case GameMode::GAMEMODE_CHALLENGE_WALLNUT_BOWLING_2:
	case GameMode::GAMEMODE_CHALLENGE_ART_CHALLENGE_WALLNUT:
	case GameMode::GAMEMODE_CHALLENGE_SUNNY_DAY:
	case GameMode::GAMEMODE_CHALLENGE_RESODDED:
	case GameMode::GAMEMODE_CHALLENGE_BIG_TIME:
	case GameMode::GAMEMODE_CHALLENGE_ART_CHALLENGE_SUNFLOWER:
	case GameMode::GAMEMODE_CHALLENGE_ICE:
	case GameMode::GAMEMODE_CHALLENGE_SHOVEL:
	case GameMode::GAMEMODE_CHALLENGE_SQUIRREL:
	case GameMode::GAMEMODE_LAST_STAND_STAGE_1:
	case GameMode::GAMEMODE_LAST_STAND_ENDLESS_STAGE_1:
#ifdef _DS_MINIGAMES
	case GameMode::GAMEMODE_CHALLENGE_BOMB_ALL_TOGETHER:
#endif
	case GameMode::GAMEMODE_COOP_ENDLESS:
	case GameMode::GAMEMODE_COOP_ENDLESS_T:
	case GameMode::GAMEMODE_COOP_ENDLESS_S:
	case GameMode::GAMEMODE_COOP_ENDLESS_ST:
	case GameMode::GAMEMODE_COOP_TOWER_DEFENSE:
	case GameMode::GAMEMODE_COOP_PVP:
		mBackground = BackgroundType::BACKGROUND_1_DAY;
		break;

	case GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_2:
	case GameMode::GAMEMODE_SURVIVAL_HARD_STAGE_2:
	case GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_2:
	case GameMode::GAMEMODE_CHALLENGE_BEGHOULED:
	case GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST:
	case GameMode::GAMEMODE_CHALLENGE_PORTAL_COMBAT:
	case GameMode::GAMEMODE_CHALLENGE_WHACK_A_ZOMBIE:
	case GameMode::GAMEMODE_CHALLENGE_GRAVE_DANGER:
	case GameMode::GAMEMODE_SCARY_POTTER_1:
	case GameMode::GAMEMODE_SCARY_POTTER_2:
	case GameMode::GAMEMODE_SCARY_POTTER_3:
	case GameMode::GAMEMODE_SCARY_POTTER_4:
	case GameMode::GAMEMODE_SCARY_POTTER_5:
	case GameMode::GAMEMODE_SCARY_POTTER_6:
	case GameMode::GAMEMODE_SCARY_POTTER_7:
	case GameMode::GAMEMODE_SCARY_POTTER_8:
	case GameMode::GAMEMODE_SCARY_POTTER_9:
	case GameMode::GAMEMODE_SCARY_POTTER_ENDLESS:
	case GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_1:
	case GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_2:
	case GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_3:
	case GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_4:
	case GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_5:
	case GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_6:
	case GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_7:
	case GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_8:
	case GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_9:
	case GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_ENDLESS:
#ifdef _MOBILE_MINIGAMES
	case GameMode::GAMEMODE_CHALLENGE_VASEBREAKER:
#endif
	case GameMode::GAMEMODE_LAST_STAND_STAGE_2:
	case GameMode::GAMEMODE_LAST_STAND_ENDLESS_STAGE_2:
#ifdef _DS_MINIGAMES
	case GameMode::GAMEMODE_CHALLENGE_ZOMBIE_TRAP:
#endif
		mBackground = BackgroundType::BACKGROUND_2_NIGHT;
		break;

	case GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_3:
	case GameMode::GAMEMODE_SURVIVAL_HARD_STAGE_3:
	case GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_3:
	case GameMode::GAMEMODE_CHALLENGE_LITTLE_TROUBLE:
	case GameMode::GAMEMODE_CHALLENGE_BOBSLED_BONANZA:
	case GameMode::GAMEMODE_CHALLENGE_SPEED:
	case GameMode::GAMEMODE_CHALLENGE_LAST_STAND:
	case GameMode::GAMEMODE_CHALLENGE_WAR_AND_PEAS_2:
	case GameMode::GAMEMODE_UPSELL:
	case GameMode::GAMEMODE_INTRO:
#ifdef _MOBILE_MINIGAMES
	case GameMode::GAMEMODE_CHALLENGE_BUTTERED_POPCORN:
#endif
#ifdef _DS_MINIGAMES
	case GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE:
#endif
	case GameMode::GAMEMODE_LAST_STAND_STAGE_3:
	case GameMode::GAMEMODE_LAST_STAND_ENDLESS_STAGE_3:
		mBackground = BackgroundType::BACKGROUND_3_POOL;
		break;

	case GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_4:
	case GameMode::GAMEMODE_SURVIVAL_HARD_STAGE_4:
	case GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_4:
	case GameMode::GAMEMODE_CHALLENGE_RAINING_SEEDS:
	case GameMode::GAMEMODE_CHALLENGE_INVISIGHOUL:
	case GameMode::GAMEMODE_CHALLENGE_AIR_RAID:
	case GameMode::GAMEMODE_CHALLENGE_STORMY_NIGHT:
	case GameMode::GAMEMODE_LAST_STAND_STAGE_4:
	case GameMode::GAMEMODE_LAST_STAND_ENDLESS_STAGE_4:
		mBackground = BackgroundType::BACKGROUND_4_FOG;
		break;

	case GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_5:
	case GameMode::GAMEMODE_SURVIVAL_HARD_STAGE_5:
	case GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_5:
	case GameMode::GAMEMODE_CHALLENGE_COLUMN:
	case GameMode::GAMEMODE_CHALLENGE_POGO_PARTY:
	case GameMode::GAMEMODE_CHALLENGE_HIGH_GRAVITY:
	case GameMode::GAMEMODE_CHALLENGE_BUNGEE_BLITZ:
	case GameMode::GAMEMODE_LAST_STAND_STAGE_5:
	case GameMode::GAMEMODE_LAST_STAND_ENDLESS_STAGE_5:
		mBackground = BackgroundType::BACKGROUND_5_ROOF;
		break;

	case GameMode::GAMEMODE_CHALLENGE_FINAL_BOSS:
	case GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_6:
	case GameMode::GAMEMODE_SURVIVAL_HARD_STAGE_6:
	case GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_6:
		mBackground = BackgroundType::BACKGROUND_6_BOSS;
		break;

	case GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM:
		mBackground = BackgroundType::BACKGROUND_ZOMBIQUARIUM;
		break;

	case GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN:
		mBackground = BackgroundType::BACKGROUND_GREENHOUSE;
		break;

	case GameMode::GAMEMODE_TREE_OF_WISDOM:
		mBackground = BackgroundType::BACKGROUND_TREEOFWISDOM;
		break;

	case GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_HIGHGROUND:
	case GameMode::GAMEMODE_SURVIVAL_HARD_STAGE_HIGHGROUND:
	case GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_HIGHGROUND:
		mBackground = BackgroundType::BACKGROUND_6;
		break;

	default:
		TOD_ASSERT();
		break;
	}

	LoadBackgroundImages();

	if (mBackground == BackgroundType::BACKGROUND_1_DAY || mBackground == BackgroundType::BACKGROUND_GREENHOUSE || mBackground == BackgroundType::BACKGROUND_TREEOFWISDOM)
	{
		mPlantRow[0] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[1] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[2] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[3] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[4] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[5] = PlantRowType::PLANTROW_DIRT;

		// Native validation probes the complete real grass world. Keep the
		// stock first-adventure sod/row progression for Classic and source boot.
		const auto* native = LawnFusion::GetNativeContext(this);
		if (mApp->IsAdventureMode() && mApp->IsFirstTimeAdventureMode() && !(native && native->validation))
		{
			if (mLevel == 1)
			{
				mPlantRow[0] = PlantRowType::PLANTROW_DIRT;
				mPlantRow[1] = PlantRowType::PLANTROW_DIRT;
				mPlantRow[3] = PlantRowType::PLANTROW_DIRT;
				mPlantRow[4] = PlantRowType::PLANTROW_DIRT;
			}
			else if (mLevel == 2 || mLevel == 3)
			{
				mPlantRow[0] = PlantRowType::PLANTROW_DIRT;
				mPlantRow[4] = PlantRowType::PLANTROW_DIRT;
			}
		}
		else if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_RESODDED)
		{
			mPlantRow[0] = PlantRowType::PLANTROW_DIRT;
			mPlantRow[4] = PlantRowType::PLANTROW_DIRT;
		}
	}
	else if (mBackground == BackgroundType::BACKGROUND_2_NIGHT)
	{
		mPlantRow[0] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[1] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[2] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[3] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[4] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[5] = PlantRowType::PLANTROW_DIRT;
	}
	else if (mBackground == BackgroundType::BACKGROUND_3_POOL || mBackground == BackgroundType::BACKGROUND_ZOMBIQUARIUM || mBackground == BackgroundType::BACKGROUND_4_FOG)
	{
		mPlantRow[0] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[1] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[2] = PlantRowType::PLANTROW_POOL;
		mPlantRow[3] = PlantRowType::PLANTROW_POOL;
		mPlantRow[4] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[5] = PlantRowType::PLANTROW_NORMAL;
	}
	else if (mBackground == BackgroundType::BACKGROUND_5_ROOF || mBackground == BackgroundType::BACKGROUND_6_BOSS)
	{
		mPlantRow[0] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[1] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[2] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[3] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[4] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[5] = PlantRowType::PLANTROW_DIRT;
	}
	else if (mBackground == BackgroundType::BACKGROUND_6)
	{
		mPlantRow[0] = PlantRowType::PLANTROW_HIGH_GROUND;
		mPlantRow[1] = PlantRowType::PLANTROW_HIGH_GROUND;
		mPlantRow[2] = PlantRowType::PLANTROW_HIGH_GROUND;
		mPlantRow[3] = PlantRowType::PLANTROW_HIGH_GROUND;
		mPlantRow[4] = PlantRowType::PLANTROW_NORMAL;
		mPlantRow[5] = PlantRowType::PLANTROW_NORMAL;
	}
	else
	{
		TOD_ASSERT();
	}

	for (int x = 0; x < GetColumnCount(); x++)
	{
		for (int y = 0; y < MAX_GRID_SIZE_Y; y++)
		{
			if (mPlantRow[y] == PlantRowType::PLANTROW_DIRT)
			{
				GetGridSquareTypeAt(x, y) = GridSquareType::GRIDSQUARE_DIRT;
			}
			else if (mPlantRow[y] == PlantRowType::PLANTROW_POOL && x >= 0 && x < GetColumnCount())
			{
				GetGridSquareTypeAt(x, y) = GridSquareType::GRIDSQUARE_POOL;
			}
			else if (mPlantRow[y] == PlantRowType::PLANTROW_HIGH_GROUND && x >= 4 && x <= 8)
			{
				GetGridSquareTypeAt(x, y) = GridSquareType::GRIDSQUARE_HIGH_GROUND;
			}
		}
	}

	MTRand aLevelRNG(GetLevelRandSeed());
	if (StageHasGraveStones())
	{
		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_GRAVE_DANGER)
		{
			AddGraveStones(6, RandRangeInt(1, 2), aLevelRNG);
			AddGraveStones(7, RandRangeInt(1, 3), aLevelRNG);
			AddGraveStones(8, RandRangeInt(2, 3), aLevelRNG);
		}
		else if (mApp->IsWhackAZombieLevel())
		{
			mChallenge->WhackAZombiePlaceGraves(9);
		}
		else if (mBackground == BackgroundType::BACKGROUND_2_NIGHT)
		{
			if (mApp->IsSurvivalNormal(mApp->mGameMode))
			{
				AddGraveStones(5, 1, aLevelRNG);
				AddGraveStones(6, 1, aLevelRNG);
				AddGraveStones(7, 1, aLevelRNG);
				AddGraveStones(8, 2, aLevelRNG);
			}
			else if (!mApp->IsAdventureMode())
			{
				AddGraveStones(4, 1, aLevelRNG);
				AddGraveStones(5, 1, aLevelRNG);
				AddGraveStones(6, 2, aLevelRNG);
				AddGraveStones(7, 2, aLevelRNG);
				AddGraveStones(8, 3, aLevelRNG);
			}
			else if (mLevel == 11 || mLevel == 12 || mLevel == 13)
			{
				AddGraveStones(6, 1, aLevelRNG);
				AddGraveStones(7, 1, aLevelRNG);
				AddGraveStones(8, 2, aLevelRNG);
			}
			else if (mLevel == 14 || mLevel == 16)
			{
				AddGraveStones(5, 1, aLevelRNG);
				AddGraveStones(6, 1, aLevelRNG);
				AddGraveStones(7, 2, aLevelRNG);
				AddGraveStones(8, 3, aLevelRNG);
			}
			else if (mLevel == 17 || mLevel == 18 || mLevel == 19)
			{
				AddGraveStones(4, 1, aLevelRNG);
				AddGraveStones(5, 2, aLevelRNG);
				AddGraveStones(6, 2, aLevelRNG);
				AddGraveStones(7, 3, aLevelRNG);
				AddGraveStones(8, 3, aLevelRNG);
			}
			else if (mLevel >= 20)
			{
				AddGraveStones(3, 1, aLevelRNG);
				AddGraveStones(4, 2, aLevelRNG);
				AddGraveStones(5, 2, aLevelRNG);
				AddGraveStones(6, 2, aLevelRNG);
				AddGraveStones(7, 3, aLevelRNG);
				AddGraveStones(8, 3, aLevelRNG);
			}
			else
			{
				TOD_ASSERT();
			}
		}
	}
	PickSpecialGraveStone();

	switch (mBackground) 
	{
		case BackgroundType::BACKGROUND_1_DAY:
		case BackgroundType::BACKGROUND_2_NIGHT:
		case BackgroundType::BACKGROUND_3_POOL:
		case BackgroundType::BACKGROUND_4_FOG:
		{
			InitBushes();
			break;
		}
	}
}

const ReanimationType gReanimBushesType[] = {
	ReanimationType::REANIM_BUSHES3,
	ReanimationType::REANIM_BUSHES5,
	ReanimationType::REANIM_BUSHES4,
	ReanimationType::REANIM_NIGHT_BUSHES3,
	ReanimationType::REANIM_NIGHT_BUSHES5,
	ReanimationType::REANIM_NIGHT_BUSHES4,
};

void Board::InitBushes() 
{
	for (int i = 0; i < 6; i++) 
	{
		float posX = 0, posY = 0;
		ReanimationType aReanimType = gReanimBushesType[(i + 3) % 3 + (StageIsNight() ? 3 : 0)];

		switch (i) 
		{
			case 0:
				posX = 710;
				posY = -20;
				break;
			case 1:
				posX = 720;
				posY = 110;
				break;
			case 2:
				posX = 730;
				posY = 200;
				break;
			case 3:
				posX = 735;
				posY = 320;
				break;
			case 4:
				posX = 730;
				posY = 400;
				break;
			case 5:
				posX = 740;
				posY = 450;
				break;
		}

		int aRenderOrder;

		/*if (i == 0)	aRenderOrder = MakeRenderOrder(RenderLayer::RENDER_LAYER_UI_BOTTOM, 0, 0);
		else*/ aRenderOrder = MakeRenderOrder(RenderLayer::RENDER_LAYER_ZOMBIE, i, 9);

		Reanimation* aBushReanim = mApp->AddReanimation(posX, posY, aRenderOrder, aReanimType);
		aBushReanim->SetFramesForLayer("anim_rustle");
		aBushReanim->mLastFrameTime = 1.0f;
		aBushReanim->mAnimTime = 1.0f;
		aBushReanim->mLoopType = ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD;
		aBushReanim->mLoopCount = 0;
		aBushReanim->mAnimRate = 12.0f;
		for (int i = 0; i < aBushReanim->mDefinition->mTracks.count; i++)
		{
			aBushReanim->mTrackInstances[i].mIgnoreClipRect = true;
		}
		mBushesID[i] = mApp->ReanimationGetID(aBushReanim);
	}
}

//0x40AB10
void Board::InitZombieWavesForLevel(int theForLevel)
{
	if (mApp->IsWhackAZombieLevel() || (mApp->IsWallnutBowlingLevel() && !mApp->IsFirstTimeAdventureMode()))
	{
		mChallenge->InitZombieWaves();
		return;
	}

	for (int aZombieType = ZombieType::ZOMBIE_NORMAL; aZombieType < ZombieType::NUM_ZOMBIE_TYPES; aZombieType++)
	{
		mZombieAllowed[aZombieType] = CanZombieSpawnOnLevel((ZombieType)aZombieType, theForLevel);
	}
}

bool Board::IsZombieWaveDistributionOk()
{
	if (!mApp->IsAdventureMode())
		return true;

	int aZombieTypeCount[(int)ZombieType::NUM_ZOMBIE_TYPES] = { 0 };
	for (int aWave = 0; aWave < mNumWaves; aWave++)
	{
		for (int aIndex = 0; aIndex < MAX_ZOMBIES_IN_WAVE; aIndex++)
		{
			ZombieType aZombieType = mZombiesInWave[aWave][aIndex];
			if (aZombieType == ZombieType::ZOMBIE_INVALID)
			{
				break;
			}

			TOD_ASSERT(aZombieType >= 0 && aZombieType < ZombieType::NUM_ZOMBIE_TYPES);
			aZombieTypeCount[(int)aZombieType]++;
		}
	}

	for (ZombieType aZombieType = ZombieType::ZOMBIE_NORMAL; aZombieType < ZombieType::NUM_ZOMBIE_TYPES; aZombieType = (ZombieType)((int)aZombieType + 1))
	{
		if (aZombieType != ZombieType::ZOMBIE_YETI && CanZombieSpawnOnLevel(aZombieType, mLevel) && aZombieTypeCount[(int)aZombieType] == 0)
		{
			TodTraceAndLog("Didn't spawn required zombie %s, level %d", SexyStringToStringFast(GetZombieDefinition(aZombieType).mZombieName), mLevel);
			return false;
		}
	}
	return true;
}

//0x40ABB0
void Board::InitZombieWaves()
{
	if(mApp->IsFusionSourceAdventure())
	{
		mNumWaves=mApp->mSourceAdventure.maximumWaves;
		memset(mZombieAllowed,false,sizeof(mZombieAllowed));
		memset(mZombiesInWave,0xff,sizeof(mZombiesInWave));
		return;
	}
	memset(mZombieAllowed, false, sizeof(mZombieAllowed));
	if (mApp->IsAdventureMode())
	{
		InitZombieWavesForLevel(mLevel);
	}
	else
	{
		mChallenge->InitZombieWaves();
	}
	const int aDifficulty = GetCoopDifficulty();
	// Conveyor/tool/finite-ammo challenges have authored counter availability.
	// Their existing stronger types remain eligible; never inject an archetype
	// the given cards cannot defeat (for example Balloon into Wall-nut Bowling).
	const bool aCanExpandRoster = ChooseSeedsOnCurrentLevel() && !HasConveyorBeltSeedBank() && !mApp->IsWhackAZombieLevel() &&
		!mApp->IsWallnutBowlingLevel() && GetDifficultyFamily() != DifficultyFamily::FiniteAmmo &&
		mApp->mGameMode != GAMEMODE_CHALLENGE_AIR_RAID;
	if (aDifficulty > 1 && aCanExpandRoster)
	{
		for (int aType = ZOMBIE_NORMAL; aType < NUM_ZOMBIE_TYPES; ++aType)
		{
			const ZombieType aZombieType = (ZombieType)aType;
			const ZombieDefinition& aDefinition = GetZombieDefinition(aZombieType);
			// Expand the roster by the normal campaign introduction order.  Keep
			// movement and terrain restrictions even when unlocks are bypassed.
			if (mZombieAllowed[aType] || aDefinition.mPickWeight <= 0 || aDefinition.mStartingLevel > aDifficulty * 5 ||
				IsZombieTypeSpawnedOnly(aZombieType) || Zombie::IsZombotany(aZombieType) ||
				aZombieType == ZOMBIE_YETI || aZombieType == ZOMBIE_BOSS ||
				aZombieType == ZOMBIE_DUCKY_TUBE ||
				(IsZombieTypePoolOnly(aZombieType) && !StageHasPool()) ||
				(StageHasRoof() && !Zombie::ZombieTypeCanGoOnHighGround(aZombieType)) ||
				(aZombieType == ZOMBIE_ZAMBONI && StageHasGraveStones()))
				continue;
			if (!HasValidZombieRow(aZombieType, Zombie::ZOMBIE_WAVE_DEBUG) ||
				(aZombieType == ZOMBIE_BALLOON && !HasBalloonCounterForDifficulty()))
				continue;
			if (IsTowerDefense() && (aZombieType == ZOMBIE_ZAMBONI || aZombieType == ZOMBIE_BALLOON ||
				aZombieType == ZOMBIE_BUNGEE || aZombieType == ZOMBIE_DIGGER || aZombieType == ZOMBIE_CATAPULT))
				continue;
			mZombieAllowed[aType] = true;
		}
	}
	PickZombieWaves();
	TOD_ASSERT(IsZombieWaveDistributionOk());

	mCurrentWave = 0;
	mTotalSpawnedWaves = 0;
	mApp->mSawYeti = false;
	if (mApp->IsFirstTimeAdventureMode() && mLevel == 2)
	{
		mZombieCountDown = ZOMBIE_COUNTDOWN * 2;
	}
	else if (mApp->IsSurvivalMode() && mChallenge->mSurvivalStage > 0)
	{
		mZombieCountDown = ZOMBIE_COUNTDOWN_RANGE;
	}
#ifdef _DS_MINIGAMES
	else if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE)
	{
		mZombieCountDown = 100;
	}
#endif
	else
	{
		mZombieCountDown = ZOMBIE_COUNTDOWN_FIRST_WAVE;

#ifdef _DS_MINIGAMES
		if (mApp->mGameMode == GAMEMODE_CHALLENGE_BOMB_ALL_TOGETHER) {
			mZombieCountDown += 500;
		}
#endif
	}

	mZombieCountDown = DifficultyInterval(mZombieCountDown, aDifficulty, 350, 100);
	mZombieHealthWaveStart = 0;
	mLastBungeeWave = 0;
	mProgressMeterWidth = 0;
	mHugeWaveCountDown = 0;
	mLevelAwardSpawned = false;
	mZombieCountDownStart = mZombieCountDown;
	mZombieHealthToNextWave = -1;
}

//0x40ACB0
void Board::FreezeEffectsForCutscene(bool theFreeze)
{
	TodParticleSystem* aParticle = nullptr;
	while (IterateParticles(aParticle))
	{
		//if (aParticle->mEffectType == ParticleEffect::PARTICLE_GRAVE_BUSTER || aParticle->mEffectType == ParticleEffect::PARTICLE_POOL_SPARKLY && mIceTrapCounter == 0)
		{
			aParticle->mDontUpdate = theFreeze;
		}
	}

	Reanimation* aReanim = nullptr;
	while (IterateReanimations(aReanim))
	{
		//if (aReanim->mReanimationType == ReanimationType::REANIM_SLEEPING || aReanim->mReanimationType == ReanimationType::REANIM_SPLASH)
		if (!aReanim->mIsAttachment)
		{
			aReanim->mAnimRate = theFreeze ? 0.0f : RandRangeFloat(6, 8);
		}
	}
}

//0x40AD60
void Board::InitSurvivalStage()
{
	// co-op endless without repick: continue seamlessly, no chooser/intro
	if (mApp->IsCoopEndlessMode(mApp->mGameMode) && !mApp->IsCoopEndlessRepick(mApp->mGameMode))
	{
		mLevelComplete = false;
		InitZombieWaves();
		for (int i = 0; i < SEEDBANK_CAPACITY; i++)
		{
			mSeedBank->mSeedPackets[i].mX = GetSeedPacketPositionX(i);
			mSeedBank->mSeedPackets[i].mY = GetSeedPacketPositionY(i);
		}
		DisplayAdvice(_S("[ADVICE_MORE_ZOMBIES]"), MESSAGE_STYLE_HINT_TALL_FAST, ADVICE_NONE);
		return;
	}

	RefreshSeedPacketFromCursor();
	mApp->mSoundSystem->GamePause(true);
	FreezeEffectsForCutscene(true);
	mLevelComplete = false;
	InitZombieWaves();
	mApp->mGameScene = GameScenes::SCENE_LEVEL_INTRO;
	mApp->ShowSeedChooserScreen();
	mCutScene->StartLevelIntro();
	mSeedBank->UpdateWidth();

	for (int i = 0; i < SEEDBANK_CAPACITY; i++)
	{
		SeedPacket* aPacket = &mSeedBank->mSeedPackets[i];
		aPacket->mX = GetSeedPacketPositionX(i);
		aPacket->mY = GetSeedPacketPositionY(i);
		aPacket->mPacketType = SeedType::SEED_NONE;
	}

	if (StageHasFog())
	{
		mFogBlownCountDown = FOG_BLOW_RETURN_TIME;
	}
	for (int j = 0; j < MAX_GRID_SIZE_Y; j++)
	{
		mWaveRowGotLawnMowered[j] = -100;
	}
}

//0x40AE70
Rect Board::GetShovelButtonRect()
{
	// PvP retains a wide logical bank for sixteen zombie cards, while the
	// plant team uses the stock ten-card HUD and its normal shovel position.
	const int aToolBankExtra = IsPvPMode() ? 153 : GetSeedBankExtraWidth();
	Rect aRect(aToolBankExtra + 456, mSeedBank->mY, Sexy::IMAGE_SHOVELBANK->GetWidth(), Sexy::IMAGE_SEEDBANK->GetHeight());

	if (mApp->IsChallengeWithoutSeedBank() && !mApp->IsScaryPotterLevel())
	{
		aRect.mX = 10;
		aRect.mY = 0;
	}

	if (mApp->IsSlotMachineLevel() || mApp->IsSquirrelLevel())
		aRect.mX = 600;
	
	if (mApp->IsAdventureMode() && mApp->IsFirstTimeAdventureMode() && mLevel == 5 && mApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO ||
		mApp->mGameMode == GameMode::GAMEMODE_SCARY_POTTER_ENDLESS)
		aRect.mY = 0;
	
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN || mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM)
	{
		aRect.mX = 0;
		aRect.mY = 0;
	}

	return aRect;
}

//0x40AF00
void Board::GetZenButtonRect(GameObjectType theObjectType, Rect& theRect)
{
	if (LawnFusion::IsNativeFusionBoard(this) && (theObjectType == OBJECT_TYPE_GLOVE || theObjectType == OBJECT_TYPE_MONEY_SIGN))
	{
		theRect = Rect(GetCellCenterX(GetColumnCount()-1, 0) + GetCellPitchX()/2,
			theObjectType==OBJECT_TYPE_GLOVE?78:124, 38, 38);
		return;
	}
	// 此函数与内测版的差异在于，内测版在此函数中通过下列语句先取得了铲子按钮矩形：
	// Rect aRect = GetShovelButtonRect();
	// 而原版需要在函数调用前先自行取得铲子按钮矩形，并将该矩形作为参数传递给此函数，
	// 原版中此函数有将 theRect 的引用作为返回值，但并无直接使用返回值的情况。
	// 此处为了防止误用返回值而出现问题，故删除其返回值，如需调用可按照如下方式：
	// Rect aButtonRect = GetShovelButtonRect();
	// GetZenButtonRect(xxx, aButtonRect);

	bool usable = true;
	for (int anObject = GameObjectType::OBJECT_TYPE_WATERING_CAN; anObject <= GameObjectType::OBJECT_TYPE_NEXT_GARDEN; anObject++)
	{
		// 只要有一个按钮不可用，则所有可用按钮排列的起始横坐标为 30
		if (anObject != GameObjectType::OBJECT_TYPE_TREE_FOOD && !CanUseGameObject((GameObjectType)anObject))
		{
			usable = false;
			break;
		}
	}
	if (!usable || theObjectType == GameObjectType::OBJECT_TYPE_TREE_FOOD)
	{
		theRect.mX = 30;
	}

	for (int anObject = GameObjectType::OBJECT_TYPE_WATERING_CAN; anObject < theObjectType; anObject++)
	{
		// 每存在一个序号小于目标的可用按钮，则目标按钮的横坐标增加 70
		if (CanUseGameObject((GameObjectType)anObject))
		{
			theRect.mX += 70;//Sexy::IMAGE_SHOVELBANK->GetWidth();
		}
	}
	//return theRect;
}

bool Board::ApplyTowerDefensePathToGrid()
{
	// Validate the path representation and the invariants used by movement
	// before touching the lawn.  This keeps a malformed network path from
	// leaving the host/client with a partially dug road, and makes repeated
	// application harmless.
	if (mTDPath.empty() || (mTDPath.size() & 1U) != 0U)
	{
		LawnNet::NetTrace("TD path grid apply rejected: byteCount=%zu", mTDPath.size());
		return false;
	}

	const int aTowerDefenseRowCount = 5; // the day lawn has playable rows 0..4
	int aPreviousRow = -1;
	int aPreviousCol = -1;
	int anEdgeVisits[4] = {};
	int anEdgeVisitCount = 0;
	int aPathIndex[MAX_GRID_SIZE_X][5];
	for (int aCol = 0; aCol < MAX_GRID_SIZE_X; ++aCol)
		for (int aRow = 0; aRow < aTowerDefenseRowCount; ++aRow)
			aPathIndex[aCol][aRow] = -1;
	for (size_t i = 0; i < mTDPath.size(); i += 2)
	{
		const int aRow = mTDPath[i] >> 1;
		const int aCol = mTDPath[i + 1];
		if ((mTDPath[i] & 1U) != 0U || aRow >= aTowerDefenseRowCount || aCol >= MAX_GRID_SIZE_X)
		{
			LawnNet::NetTrace("TD path grid apply rejected: cell=%zu rowByte=%u row=%d col=%d byteCount=%zu",
				i / 2, (unsigned int)mTDPath[i], aRow, aCol, mTDPath.size());
			return false;
		}
		if (aPathIndex[aCol][aRow] >= 0)
		{
			LawnNet::NetTrace("TD path grid apply rejected: repeated cell=%zu row=%d col=%d first=%d",
				i / 2, aRow, aCol, aPathIndex[aCol][aRow]);
			return false;
		}
		aPathIndex[aCol][aRow] = (int)(i / 2);

		if (i == 0)
		{
			if (aCol != MAX_GRID_SIZE_X - 1)
			{
				LawnNet::NetTrace("TD path grid apply rejected: start column=%d", aCol);
				return false;
			}
		}
		else if (abs(aRow - aPreviousRow) + abs(aCol - aPreviousCol) != 1)
		{
			LawnNet::NetTrace("TD path grid apply rejected: disconnected cell=%zu row=%d col=%d previousRow=%d previousCol=%d",
				i / 2, aRow, aCol, aPreviousRow, aPreviousCol);
			return false;
		}

		const int anEdge = aRow == 0 ? 0 : (aRow == aTowerDefenseRowCount - 1 ? 1 : -1);
		if (anEdge >= 0 && aPreviousRow != aRow)
		{
			if (anEdgeVisitCount < 4)
				anEdgeVisits[anEdgeVisitCount] = anEdge;
			anEdgeVisitCount++;
		}
		aPreviousRow = aRow;
		aPreviousCol = aCol;
	}

	const bool anAlternatingEdges = anEdgeVisitCount == 3 &&
		anEdgeVisits[0] == anEdgeVisits[2] &&
		anEdgeVisits[0] != anEdgeVisits[1];
	if (aPreviousCol != 0 || !anAlternatingEdges)
	{
		LawnNet::NetTrace("TD path grid apply rejected: endColumn=%d edgeVisits=%d pattern=%d%d%d",
			aPreviousCol, anEdgeVisitCount, anEdgeVisits[0], anEdgeVisits[1],
			anEdgeVisits[2]);
		return false;
	}

	// A valid road is a one-cell-wide simple path.  Besides explicitly rejecting
	// filled 2x2 blocks, reject any orthogonally adjacent cells that are not
	// consecutive in the path; this prevents parallel runs from touching.
	for (int aCol = 0; aCol < MAX_GRID_SIZE_X; ++aCol)
	{
		for (int aRow = 0; aRow < aTowerDefenseRowCount; ++aRow)
		{
			if (aCol + 1 < MAX_GRID_SIZE_X && aRow + 1 < aTowerDefenseRowCount &&
				aPathIndex[aCol][aRow] >= 0 && aPathIndex[aCol + 1][aRow] >= 0 &&
				aPathIndex[aCol][aRow + 1] >= 0 && aPathIndex[aCol + 1][aRow + 1] >= 0)
			{
				LawnNet::NetTrace("TD path grid apply rejected: filled 2x2 at col=%d row=%d",
					aCol, aRow);
				return false;
			}
			if (aPathIndex[aCol][aRow] < 0)
				continue;
			if (aCol + 1 < MAX_GRID_SIZE_X && aPathIndex[aCol + 1][aRow] >= 0 &&
				abs(aPathIndex[aCol][aRow] - aPathIndex[aCol + 1][aRow]) != 1)
			{
				LawnNet::NetTrace("TD path grid apply rejected: self-adjacent horizontal cells col=%d row=%d",
					aCol, aRow);
				return false;
			}
			if (aRow + 1 < aTowerDefenseRowCount && aPathIndex[aCol][aRow + 1] >= 0 &&
				abs(aPathIndex[aCol][aRow] - aPathIndex[aCol][aRow + 1]) != 1)
			{
				LawnNet::NetTrace("TD path grid apply rejected: self-adjacent vertical cells col=%d row=%d",
					aCol, aRow);
				return false;
			}
		}
	}

	int aChangedCells = 0;
	for (size_t i = 0; i < mTDPath.size(); i += 2)
	{
		const int aRow = mTDPath[i] >> 1;
		const int aCol = mTDPath[i + 1];
		if (mGridSquareType[aCol][aRow] != GridSquareType::GRIDSQUARE_DIRT)
		{
			mGridSquareType[aCol][aRow] = GridSquareType::GRIDSQUARE_DIRT;
			aChangedCells++;
		}
	}

	LawnNet::NetTrace("TD path grid applied: cells=%zu changed=%d edgeVisits=3 pattern=%s separated=1 no2x2=1",
		mTDPath.size() / 2, aChangedCells, anEdgeVisits[0] == 0 ? "TBT" : "BTB");
	return true;
}

//0x40AF90
void Board::InitLevel()
{
	if (mApp->mFusionRuntime)
	{
		mLevel = mApp->mFusionRuntime->Descriptor().level;
		mBackground = BackgroundType::BACKGROUND_1_DAY;
		mCutScene->mPreloaded = true;
		mApp->mFusionRuntime->ConfigureBoard(this);
		return;
	}
	if (mApp->GetContentMode() == LawnFusion::ContentMode::Fusion)
	{
		uint8_t aMask = 1;
		if (mApp->mNetManager && mApp->mNetManager->IsActive())
		{
			aMask = 0;
			for (int aSlot = 0; aSlot < LawnNet::NET_MAX_PLAYERS; ++aSlot)
				if (mApp->mNetManager->GetPlayer(aSlot).mActive && !mApp->mNetManager->GetPlayer(aSlot).mSpectator)
					aMask |= static_cast<uint8_t>(1U << aSlot);
		}
		if (!LawnFusion::InitializeNativeBoardContext(this, mApp->mNativeFusionEpoch, mBoardRandSeed,
			mApp->mPlayerInfo ? mApp->mPlayerInfo->mLevel : 1,
			mApp->mNetManager ? mApp->mNetManager->GetDifficulty() : 1, aMask)) return;
	}
	mMainCounter = 0;
	mEnableGraveStones = false;
	mSodPosition = 0;
	mPrevBoardResult = mApp->mBoardResult;
	
	GameMode aGameMode = mApp->mGameMode;
	if (aGameMode != GameMode::GAMEMODE_TREE_OF_WISDOM && aGameMode != GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
	{
		mApp->mMusic->StopAllMusic();
	}
	// 赋值当前关卡
	mLevel = mApp->IsAdventureMode() ? mApp->mPlayerInfo->GetLevel() : 0;
	// 设定关卡背景
	PickBackground();
	// 设定关卡出怪
	InitZombieWaves();
	// 设定关卡初始阳光数量
	// tower defense road: host/solo generate it, clients use the one from the start-game message
	if (aGameMode == GameMode::GAMEMODE_COOP_TOWER_DEFENSE)
	{
		if (mApp->NetIsClient() || (mApp->mNetManager && mApp->mNetManager->IsHosting()))
			mTDPath = mApp->mNetManager->mStartTDPath;
		if (mTDPath.empty())
			GenerateTowerDefensePath(mTDPath);
		if (!ApplyTowerDefensePathToGrid())
		{
			// Do not let an invalid received path reach the renderer or movement
			// code.  A valid host-generated path never takes this branch.
			mTDPath.clear();
		}
	}
	if (aGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED || aGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST ||
		mApp->IsScaryPotterLevel() || mApp->IsWhackAZombieLevel())
	{
		mSunMoney = 0;
	}
	else if (mApp->mGameMode == GameMode::GAMEMODE_LAST_STAND_STAGE_1 || mApp->mGameMode == GameMode::GAMEMODE_LAST_STAND_STAGE_2)
	{
		mSunMoney = 3000;
	}
	else if (mApp->mGameMode == GameMode::GAMEMODE_LAST_STAND_STAGE_3 || mApp->mGameMode == GameMode::GAMEMODE_LAST_STAND_STAGE_4)
	{
		mSunMoney = 4000;
	}
	else if (mApp->IsLastStand())
	{
		mSunMoney = 5000;
	}
	else if (mApp->IsIZombieLevel())
	{
		mSunMoney = 150;
	}
	else if (mApp->IsFirstTimeAdventureMode() && mLevel == 1 && mApp->mPlayerInfo->GetLevel() <= 4)
	{
		mSunMoney = 150;
	}
	else
	{
		mSunMoney = 50;
	}

	// 初始化行选择数组
	memset(mRowPickingArray, 0, sizeof(mRowPickingArray));
	// 初始化每行的基础数据
	for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
	{
		mWaveRowGotLawnMowered[aRow] = -100;
		mIceMinX[aRow] = BOARD_ICE_START;
		mIceTimer[aRow] = 0;
		mIceParticleID[aRow] = ParticleSystemID::PARTICLESYSTEMID_NULL;
		mRowPickingArray[aRow].mItem = aRow;
	}
	// 初始化阳光掉落
	mNumSunsFallen = 0;

	if (!StageIsNight() 
#ifdef _DS_MINIGAMES
		&& mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE
#endif
		)
	{
		mSunCountDown = RandRangeInt(425, 700);
	}
	// 初始化字幕播放记录
	memset(mHelpDisplayed, 0, sizeof(mHelpDisplayed));
	// 初始化卡槽及卡牌
	//if (mApp->mPlayerLevelRef > 4)
	//	mApp->mPlayerInfo->SetLevel(mApp->mPlayerLevelRef);
	mSeedBank->UpdateWidth();
	//if (mApp->mPlayerLevelRef > 4)
	//	mApp->mPlayerInfo->SetLevel(mLevel);
	for (int i = 0; i < SEEDBANK_CAPACITY; i++)
	{
		SeedPacket* aPacket = &mSeedBank->mSeedPackets[i];
		aPacket->mIndex = i;
		aPacket->mX = GetSeedPacketPositionX(i);
		aPacket->mY = GetSeedPacketPositionY(i);
		aPacket->mPacketType = SeedType::SEED_NONE;
	}
	// 设定固定卡牌
	if (mApp->IsSlotMachineLevel())
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 3);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_SUNFLOWER);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_PEASHOOTER);
		mSeedBank->mSeedPackets[2].SetPacketType(SeedType::SEED_SNOWPEA);
	}
	else if (aGameMode == GameMode::GAMEMODE_CHALLENGE_ICE)
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 6);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_PEASHOOTER);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_CHERRYBOMB);
		mSeedBank->mSeedPackets[2].SetPacketType(SeedType::SEED_WALLNUT);
		mSeedBank->mSeedPackets[3].SetPacketType(SeedType::SEED_REPEATER);
		mSeedBank->mSeedPackets[4].SetPacketType(SeedType::SEED_SNOWPEA);
		mSeedBank->mSeedPackets[5].SetPacketType(SeedType::SEED_CHOMPER);
	}
	else if (aGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM)
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 2);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_ZOMBIQUARIUM_SNORKLE);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_ZOMBIQUARIUM_TROPHY);
	}
	else if (aGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_1)
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 3);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_ZOMBIE_NORMAL);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_ZOMBIE_PAIL);
		mSeedBank->mSeedPackets[2].SetPacketType(SeedType::SEED_ZOMBIE_FOOTBALL);
	}
	else if (aGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_2)
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 3);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_ZOMBIE_NORMAL);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_ZOMBIE_SCREEN_DOOR);
		mSeedBank->mSeedPackets[2].SetPacketType(SeedType::SEED_ZOMBIE_PAIL);
	}
	else if (aGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_3)
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 3);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_ZOMBIE_NORMAL);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_ZOMBIE_PAIL);
		mSeedBank->mSeedPackets[2].SetPacketType(SeedType::SEED_ZOMBIE_DIGGER);
	}
	else if (aGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_4)
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 3);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_ZOMBIE_NORMAL);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_ZOMBIE_PAIL);
		mSeedBank->mSeedPackets[2].SetPacketType(SeedType::SEED_ZOMBIE_LADDER);
	}
	else if (aGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_5)
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 4);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_ZOMBIE_NORMAL);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_ZOMBIE_PAIL);
		mSeedBank->mSeedPackets[2].SetPacketType(SeedType::SEED_ZOMBIE_BUNGEE);
		mSeedBank->mSeedPackets[3].SetPacketType(SeedType::SEED_ZOMBIE_BALLOON);
	}
	else if (aGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_6)
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 4);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_ZOMBIE_NORMAL);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_ZOMBIE_POLEVAULTER);
		mSeedBank->mSeedPackets[2].SetPacketType(SeedType::SEED_ZOMBIE_PAIL);
		mSeedBank->mSeedPackets[3].SetPacketType(SeedType::SEED_ZOMBIE_GARGANTUAR);
	}
	else if (aGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_7)
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 4);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_ZOMBIE_NORMAL);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_ZOMBIE_POLEVAULTER);
		mSeedBank->mSeedPackets[2].SetPacketType(SeedType::SEED_ZOMBIE_PAIL);
		mSeedBank->mSeedPackets[3].SetPacketType(SeedType::SEED_ZOMBIE_DANCER);
	}
	else if (aGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_8)
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 6);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_ZOMBIE_IMP);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_ZOMBIE_TRAFFIC_CONE);
		mSeedBank->mSeedPackets[2].SetPacketType(SeedType::SEED_ZOMBIE_PAIL);
		mSeedBank->mSeedPackets[3].SetPacketType(SeedType::SEED_ZOMBIE_BUNGEE);
		mSeedBank->mSeedPackets[4].SetPacketType(SeedType::SEED_ZOMBIE_DIGGER);
		mSeedBank->mSeedPackets[5].SetPacketType(SeedType::SEED_ZOMBIE_LADDER);
	}
	else if (aGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_9)
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 8);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_ZOMBIE_IMP);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_ZOMBIE_TRAFFIC_CONE);
		mSeedBank->mSeedPackets[2].SetPacketType(SeedType::SEED_ZOMBIE_POLEVAULTER);
		mSeedBank->mSeedPackets[3].SetPacketType(SeedType::SEED_ZOMBIE_PAIL);
		mSeedBank->mSeedPackets[4].SetPacketType(SeedType::SEED_ZOMBIE_BUNGEE);
		mSeedBank->mSeedPackets[5].SetPacketType(SeedType::SEED_ZOMBIE_DIGGER);
		mSeedBank->mSeedPackets[6].SetPacketType(SeedType::SEED_ZOMBIE_LADDER);
		mSeedBank->mSeedPackets[7].SetPacketType(SeedType::SEED_ZOMBIE_FOOTBALL);
	}
	else if (aGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_ENDLESS)
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 9);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_ZOMBIE_IMP);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_ZOMBIE_TRAFFIC_CONE);
		mSeedBank->mSeedPackets[2].SetPacketType(SeedType::SEED_ZOMBIE_POLEVAULTER);
		mSeedBank->mSeedPackets[3].SetPacketType(SeedType::SEED_ZOMBIE_PAIL);
		mSeedBank->mSeedPackets[4].SetPacketType(SeedType::SEED_ZOMBIE_BUNGEE);
		mSeedBank->mSeedPackets[5].SetPacketType(SeedType::SEED_ZOMBIE_DIGGER);
		mSeedBank->mSeedPackets[6].SetPacketType(SeedType::SEED_ZOMBIE_LADDER);
		mSeedBank->mSeedPackets[7].SetPacketType(SeedType::SEED_ZOMBIE_FOOTBALL);
		mSeedBank->mSeedPackets[8].SetPacketType(SeedType::SEED_ZOMBIE_DANCER);
	}
	else if (mApp->IsScaryPotterLevel())
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 1);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_CHERRYBOMB);
	}
	else if (mApp->IsWhackAZombieLevel())
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 3);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_POTATOMINE);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_GRAVEBUSTER);
		mSeedBank->mSeedPackets[2].SetPacketType(mApp->IsAdventureMode() ? SeedType::SEED_CHERRYBOMB : SeedType::SEED_ICESHROOM);
	}
	else if (aGameMode == GameMode::GAMEMODE_LAST_STAND_STAGE_1)
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 8);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_SNOWPEA);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_REPEATER);
		mSeedBank->mSeedPackets[2].SetPacketType(SeedType::SEED_WALLNUT);
		mSeedBank->mSeedPackets[3].SetPacketType(SeedType::SEED_CHOMPER);
		mSeedBank->mSeedPackets[4].SetPacketType(SeedType::SEED_TORCHWOOD);
		mSeedBank->mSeedPackets[5].SetPacketType(SeedType::SEED_SPIKEWEED);
		mSeedBank->mSeedPackets[6].SetPacketType(SeedType::SEED_POTATOMINE);
		mSeedBank->mSeedPackets[7].SetPacketType(SeedType::SEED_CHERRYBOMB);
	}
	else if (aGameMode == GameMode::GAMEMODE_LAST_STAND_STAGE_2)
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 8);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_FUMESHROOM);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_GLOOMSHROOM);
		mSeedBank->mSeedPackets[2].SetPacketType(SeedType::SEED_SCAREDYSHROOM);
		mSeedBank->mSeedPackets[3].SetPacketType(SeedType::SEED_GRAVEBUSTER);
		mSeedBank->mSeedPackets[4].SetPacketType(SeedType::SEED_PUMPKINSHELL);
		mSeedBank->mSeedPackets[5].SetPacketType(SeedType::SEED_ICESHROOM);
		mSeedBank->mSeedPackets[6].SetPacketType(SeedType::SEED_DOOMSHROOM);
		mSeedBank->mSeedPackets[7].SetPacketType(SeedType::SEED_HYPNOSHROOM);
	}
	else if (aGameMode == GameMode::GAMEMODE_LAST_STAND_STAGE_3)
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 8);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_LILYPAD);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_REPEATER);
		mSeedBank->mSeedPackets[2].SetPacketType(SeedType::SEED_THREEPEATER);
		mSeedBank->mSeedPackets[3].SetPacketType(SeedType::SEED_GATLINGPEA);
		mSeedBank->mSeedPackets[4].SetPacketType(SeedType::SEED_TORCHWOOD);
		mSeedBank->mSeedPackets[5].SetPacketType(SeedType::SEED_GARLIC);
		mSeedBank->mSeedPackets[6].SetPacketType(SeedType::SEED_TALLNUT);
		mSeedBank->mSeedPackets[7].SetPacketType(SeedType::SEED_SQUASH);
	}
	else if (aGameMode == GameMode::GAMEMODE_LAST_STAND_STAGE_4)
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 8);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_LILYPAD);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_STARFRUIT);
		mSeedBank->mSeedPackets[2].SetPacketType(SeedType::SEED_CACTUS);
		mSeedBank->mSeedPackets[3].SetPacketType(SeedType::SEED_SNOWPEA);
		mSeedBank->mSeedPackets[4].SetPacketType(SeedType::SEED_MAGNETSHROOM);
		mSeedBank->mSeedPackets[5].SetPacketType(SeedType::SEED_PUMPKINSHELL);
		mSeedBank->mSeedPackets[6].SetPacketType(SeedType::SEED_PLANTERN);
		mSeedBank->mSeedPackets[7].SetPacketType(SeedType::SEED_CHERRYBOMB);
	}
	else if (aGameMode == GameMode::GAMEMODE_LAST_STAND_STAGE_5)
	{
		TOD_ASSERT(mSeedBank->mNumPackets == 8);
		mSeedBank->mSeedPackets[0].SetPacketType(SeedType::SEED_FLOWERPOT);
		mSeedBank->mSeedPackets[1].SetPacketType(SeedType::SEED_KERNELPULT);
		mSeedBank->mSeedPackets[2].SetPacketType(SeedType::SEED_MELONPULT);
		mSeedBank->mSeedPackets[3].SetPacketType(SeedType::SEED_WINTERMELON);
		mSeedBank->mSeedPackets[4].SetPacketType(SeedType::SEED_CHOMPER);
		mSeedBank->mSeedPackets[5].SetPacketType(SeedType::SEED_UMBRELLA);
		mSeedBank->mSeedPackets[6].SetPacketType(SeedType::SEED_TALLNUT);
		mSeedBank->mSeedPackets[7].SetPacketType(SeedType::SEED_JALAPENO);
	}
	else if (!ChooseSeedsOnCurrentLevel() && !HasConveyorBeltSeedBank() && mApp->mGameMode == GameMode::GAMEMODE_ADVENTURE)
	{
		mSeedBank->mNumPackets = max(GetNumSeedsInBank(), 1);
		// 卡槽错误的关卡，依次填充所有卡牌
		for (int i = 0; i < mSeedBank->mNumPackets; i++)
		{
			mSeedBank->mSeedPackets[i].SetPacketType((SeedType)i);
		}
	}
	// co-op PvP: ten divided plant cards plus a shared two-row zombie palette
	if (aGameMode == GameMode::GAMEMODE_COOP_PVP)
	{
		mSeedBank->mNumPackets = PVP_PACKET_COUNT;
		for (int i = 0; i < PVP_ZOMBIE_PACKET_COUNT; i++)
			mSeedBank->mSeedPackets[PVP_PLANT_PACKET_COUNT + i].SetPacketType(Challenge::GetPvPZombieSeed(i));
		AssignPvPSeedOwners();
		mNetPvPBrains = 25; // shared opening budget (host authority, snapshot-synced)
	}

	// 将所有子控件标记为已变动
	MarkAllDirty();
	
	mPaused = false;
	mOutOfMoneyCounter = 0;
	if (StageHasFog())
	{
		mFogBlownCountDown = 200;
		mFogOffset = 1065 - LeftFogColumn() * 80;
	}
	// 关卡玩法相关的初始化
	mChallenge->InitLevel();

	// Fixed and conveyor banks are one host-authoritative resource in co-op.
	// Mark the full capacity so packets created later by a challenge (for example
	// conveyor and Beghouled refills) inherit shared access as well.  Chooser
	// levels keep their existing per-player ownership contract, and PvP assigns
	// plant/zombie packet ownership separately above.
	if (mApp->NetActive() && !IsPvPMode() && !ChooseSeedsOnCurrentLevel())
	{
		for (int i = 0; i < SEEDBANK_CAPACITY; i++)
			mSeedBank->mSeedPackets[i].mNetOwnerSlot = LawnNet::NET_SHARED_OWNER;
	}
	if (LawnFusion::IsNativeFusionBoard(this))
	{
		if(LawnFusion::GetNativeContext(this)->validation){mSunMoney=500;mShowShovel=true;}
		mTutorialState = TutorialState::TUTORIAL_OFF;
		if(mApp->mSourceAdventure.enabled)
		{
			std::string error;
			if(!LawnFusion::InitializeNativeSourceAdventure273(this,mApp->mSourceAdventure,&error))
			{
				LawnNet::NetTrace("Fusion source Adventure273 initialization failed reason=%s",error.c_str());
				mFusionNative.reset();return;
			}
		}
		LawnFusion::SyncNativeSelectionPackets(this);
	}
}

Reanimation* Board::CreateRakeReanim(float theRakeX, float theRakeY, int theRenderOrder)
{
	Reanimation* aReanim = mApp->AddReanimation(GridToPixelX(theRakeX, theRakeY) + 20, GridToPixelY(theRakeX, theRakeY), theRenderOrder, REANIM_RAKE);
	aReanim->mAnimRate = 0;
	aReanim->mLoopType = ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD;
	aReanim->mIsAttachment = true;
	return aReanim;
}

//0x40B9C0
void Board::PlaceRake()
{
	if(mApp->IsFusionSourceAdventure())return;
	if (!mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_RAKE])
		return;

	int aGridX = 7;
	if (mApp->IsScaryPotterLevel())
	{
		GridItem* aGridItem = nullptr;
		while (IterateGridItems(aGridItem))
		{
			if (aGridItem->mGridItemType == GridItemType::GRIDITEM_SCARY_POT && aGridItem->mGridX <= aGridX && aGridItem->mGridX > 0)
			{
				aGridX = aGridItem->mGridX - 1;
			}
		}
	}
	else
	{
		if (!StageHasZombieWalkInFromRight() || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED ||
			mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BOBSLED_BONANZA)
			return;
	}

	int aPickCount = 0;
	TodWeightedArray<int> aPickArray[MAX_GRID_SIZE_Y];
	for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
	{
		if (aRow != 5 && mPlantRow[aRow] == PlantRowType::PLANTROW_NORMAL)
		{
			aPickArray[aPickCount].mWeight = 1;
			aPickArray[aPickCount].mItem = aRow;
			aPickCount++;
		}
	}
	if (aPickCount == 0)
		return;

	int aGridY = TodPickFromWeightedArray(aPickArray, aPickCount);
	mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_RAKE]--;
	GridItem* aRake = mGridItems.DataArrayAlloc();
	aRake->mGridItemType = GridItemType::GRIDITEM_RAKE;
	aRake->mGridX = aGridX;
	aRake->mGridY = aGridY;
	aRake->mPosX = GridToPixelX(aGridX, aGridY);
	aRake->mPosY = GridToPixelY(aGridX, aGridY);
	aRake->mRenderOrder = MakeRenderOrder(RenderLayer::RENDER_LAYER_GRAVE_STONE, aGridY, 9);
	aRake->mGridItemReanimID = mApp->ReanimationGetID(CreateRakeReanim(aGridX, aGridY, 0));
	aRake->mGridItemState = GridItemState::GRIDITEM_STATE_RAKE_ATTRACTING;
	if (mApp->NetIsHost())
	{
		aRake->mNetId = NetAllocId();
	}
}

//0x40BC70
void Board::InitLawnMowers()
{
	GameMode aGameMode = mApp->mGameMode;
	// 这里优化一下原版的代码，事先列举一些不创建小推车的关卡
	if (aGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED || aGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST ||
		aGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN || aGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM ||
		mApp->IsLastStand() || aGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM ||
#ifdef _MOBILE_MINIGAMES
		aGameMode == GameMode::GAMEMODE_CHALLENGE_BUTTERED_POPCORN ||
#endif
#ifdef _DS_MINIGAMES
		aGameMode == GameMode::GAMEMODE_CHALLENGE_BOMB_ALL_TOGETHER || aGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIE_TRAP ||
#endif
		mApp->IsCoopCustomMode() || // co-op custom modes have no lawnmowers
		mApp->IsSquirrelLevel() || mApp->IsIZombieLevel() || (StageHasRoof() && !mApp->mPlayerInfo->mPurchases[StoreItem::STORE_ITEM_ROOF_CLEANER]))
		return;

	for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
	{
		if (aRow == 5 && (mApp->IsAdventureMode() && mLevel == 35 
#ifdef _MOBILE_MINIGAMES
			|| mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_VASEBREAKER
#endif
			))
			continue;

		/*if (mBackground == BackgroundType::BACKGROUND_6 && aRow < 4)
			continue;*/

		if ((aGameMode == GameMode::GAMEMODE_CHALLENGE_RESODDED && aRow <= 4) || 
			(mApp->IsAdventureMode() && mLevel == 35 
#ifdef _MOBILE_MINIGAMES
				|| mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_VASEBREAKER
#endif
				) ||   // 这里原版没有对于行的判断，故冒险模式 4-5 关卡有 6 行小推车
			(!mApp->IsScaryPotterLevel() && mPlantRow[aRow] != PlantRowType::PLANTROW_DIRT))  // 除冒险模式 4-5 关卡外的破罐者模式关卡无小推车
		{
			LawnMower* aLawnMower = mLawnMowers.DataArrayAlloc();
			aLawnMower->LawnMowerInitialize(aRow);
			aLawnMower->mVisible = false;
			if (mApp->NetIsHost())
			{
				aLawnMower->mNetId = NetAllocId();
			}
		}
	}
}

//0x40BD30
bool Board::ChooseSeedsOnCurrentLevel()
{
    if(LawnFusion::GetNativeBankPolicy308(this)==LawnFusion::FusionBankPolicy::SourceConveyor||LawnFusion::NativeSourceNpcCardBank22_41(this)||LawnFusion::GetNativeBankPolicy308(this)==LawnFusion::FusionBankPolicy::SourceHammer19)return false;
	if (LawnFusion::IsNativeFusionBoard(this)) return true;
	if (mApp->IsChallengeWithoutSeedBank() || HasConveyorBeltSeedBank())
		return false;

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ICE || 
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED ||
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST || 
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM)
		return false;

	if (mApp->IsIZombieLevel() || mApp->IsSlotMachineLevel())
		return false;

	if (mApp->mGameMode >= GameMode::GAMEMODE_LAST_STAND_STAGE_1 && mApp->mGameMode <= GameMode::GAMEMODE_LAST_STAND_STAGE_5)
		return false;

	return (!mApp->IsFirstTimeAdventureMode() /*|| mApp->mPlayerLevelRef > 4 */|| mLevel > 7);
}

//0x40BE00
void Board::StartLevel()
{
	mCoinBankFadeCount = 0;
	mApp->mLastLevelStats->Reset();
	mChallenge->StartLevel();

	if (mApp->IsSurvivalEndless(mApp->mGameMode)) 
	{
		if (GetSurvivalFlagsCompleted() >= 20) 
			ReportAchievement::GiveAchievement(mApp, AchievementId::Immortal, true);
	}


	if ((mApp->IsSurvivalMode() || mApp->IsLastStandEndless(mApp->mGameMode)) && mChallenge->mSurvivalStage > 0)
	{
		mApp->EraseFile(GetSavedGameName(mApp->mGameMode, mApp->mPlayerInfo->mId));
		FreezeEffectsForCutscene(false);
		mApp->mSoundSystem->GamePause(false);
	}

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ICE || 
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN || 
		mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM ||
		mApp->mGameMode == GameMode::GAMEMODE_UPSELL || 
		mApp->mGameMode == GameMode::GAMEMODE_INTRO || 
		mApp->IsFinalBossLevel())
		return;


	if (!mApp->mMusic->mMusicInterface)	mApp->mMusic->mMusicInterface = gSexyAppBase->mMusicInterface;
	if (!mApp->mMusic->mApp) mApp->mMusic->mApp = mApp;
	if (!mApp->mMusic->mApp->mBoard) mApp->mMusic->mApp->mBoard = this;
	mApp->mMusic->StartGameMusic();
}

// Enter gameplay on a network client without running Challenge::StartLevel.
// All gameplay objects and counters arrive from the host's snapshots; this
// routine owns presentation-only cleanup and the local music transition.
void Board::StartLevelClientPresentation()
{
	NetCleanupCrazyDavePresentation();
	mCoinBankFadeCount = 0;
	// InitSurvivalStage freezes every non-attached reanimation and pauses the
	// sound system while S/ST re-opens the chooser.  The authoritative host
	// thaws those presentation systems in StartLevel; clients deliberately do
	// not call StartLevel because Challenge::StartLevel mutates gameplay state.
	// Mirror only the presentation half here or a client remains visually and
	// audibly frozen after the first ten-wave repick.
	if ((mApp->IsSurvivalMode() || mApp->IsLastStandEndless(mApp->mGameMode)) &&
		mChallenge && mChallenge->mSurvivalStage > 0)
	{
		FreezeEffectsForCutscene(false);
		mApp->mSoundSystem->GamePause(false);
	}
	if (mApp->IsWallnutBowlingLevel() && mChallenge)
		mChallenge->mShowBowlingLine = true;
	LawnNet::gNetSuppressSounds = true;
	RemoveCutsceneZombies();
	LawnNet::gNetSuppressSounds = false;

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ICE ||
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN ||
		mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM ||
		mApp->mGameMode == GameMode::GAMEMODE_UPSELL ||
		mApp->mGameMode == GameMode::GAMEMODE_INTRO)
	{
		return;
	}

	if (!mApp->mMusic->mMusicInterface) mApp->mMusic->mMusicInterface = gSexyAppBase->mMusicInterface;
	if (!mApp->mMusic->mApp) mApp->mMusic->mApp = mApp;
	if (!mApp->mMusic->mApp->mBoard) mApp->mMusic->mApp->mBoard = this;
	mApp->mMusic->StartGameMusic();
}

//0x40BF10
LawnMower* Board::GetBottomLawnMower()
{
	LawnMower* aLawnMower = nullptr;
	LawnMower* aBottomMower = nullptr;
	while (IterateLawnMowers(aLawnMower))
	{
		if (aLawnMower->mMowerState == LawnMowerState::MOWER_TRIGGERED || aLawnMower->mMowerState == LawnMowerState::MOWER_SQUISHED)
			continue;

		if (aBottomMower == nullptr || aBottomMower->mRow < aLawnMower->mRow)
		{
			aBottomMower = aLawnMower;
		}
	}
	return aBottomMower;
}

//0x40BF60
void Board::UpdateLevelEndSequence()
{
	if (mNextSurvivalStageCounter > 0)
	{
		if (!IsScaryPotterDaveTalking())
		{
			mNextSurvivalStageCounter--;
			if (mApp->IsAdventureMode() && mApp->IsScaryPotterLevel() && mNextSurvivalStageCounter == 300)
			{
				mApp->CrazyDaveEnter();
				mApp->CrazyDaveTalkIndex(mChallenge->mSurvivalStage == 0 ? 2700 : 2800);
				mChallenge->PuzzleNextStageClear();
				mNextSurvivalStageCounter = 100;
			}
		}

		if (mNextSurvivalStageCounter == 1 && (mApp->IsSurvivalMode() || mApp->IsLastStandEndless(mApp->mGameMode)))
		{
			TryToSaveGame();
		}

		if (!mNextSurvivalStageCounter)
		{
			if (mApp->IsScaryPotterLevel())
			{
				if (mApp->IsAdventureMode())
					return;

				if (!IsFinalScaryPotterStage())
				{
					mChallenge->PuzzleNextStageClear();
					mChallenge->ScaryPotterPopulate();
				}
			}
			else if (LawnApp::IsEndlessIZombie(mApp->mGameMode))
			{
				mChallenge->PuzzleNextStageClear();
				mChallenge->IZombieInitLevel();
			}
			else if (mApp->IsLastStand() && !mApp->IsLastStandEndless(mApp->mGameMode))
			{
				ClearAdvice(AdviceType::ADVICE_NONE);
			}
			else
			{
				mLevelComplete = true;
				RemoveZombiesForRepick();
			}
			return;
		}
	}

	if (mBoardFadeOutCounter < 0)
		return;

	mBoardFadeOutCounter--;
	if (mBoardFadeOutCounter == 0)
	{
		mLevelComplete = true;
		return;
	}
	if (mBoardFadeOutCounter == 300)
	{
		if (!IsSurvivalStageWithRepick() && !(mLevel == 9 || mLevel == 19 || mLevel == 29 || mLevel == 39 || mLevel == 49))
		{
			mApp->PlaySample(Sexy::SOUND_LIGHTFILL);
		}
	}

	if (mScoreNextMowerCounter > 0)
	{
		mScoreNextMowerCounter--;
		if (mScoreNextMowerCounter)
		{
			return;
		}
	}

	if (CanDropLoot() && !IsSurvivalStageWithRepick())
	{
		const bool aIsReplaying = mApp->mGameMode == GameMode::GAMEMODE_ADVENTURE && mLevel < mApp->mPlayerInfo->GetLevel();

		mScoreNextMowerCounter = 40;
		LawnMower* aLawnMower = GetBottomLawnMower();
		if (aLawnMower)
		{
			Coin* aCoin = AddCoin(aLawnMower->mPosX + 40, aLawnMower->mPosY + 40, aIsReplaying ? CoinType::COIN_SILVER : CoinType::COIN_GOLD, CoinMotion::COIN_MOTION_LAWNMOWER_COIN);
			aCoin->PlayCollectSound();
			SoundInstance* aSoundInstance = mApp->mSoundManager->GetSoundInstance(Sexy::SOUND_POINTS);
			if (aSoundInstance)
			{
				aSoundInstance->Play(false, true);
				float aPitch = ClampFloat(6 - CountUntriggerLawnMowers(), 0.0f, 6.0f);
				aSoundInstance->AdjustPitch(aPitch);
			}
			aLawnMower->Die();
		}
	}
}

//0x40C2C0
void Board::CompleteEndLevelSequenceForSaving()
{
	if (CanDropLoot())
	{
		LawnMower* aLawnMower = nullptr;
		while (IterateLawnMowers(aLawnMower))
		{
			if (aLawnMower->mMowerState != LawnMowerState::MOWER_TRIGGERED && aLawnMower->mMowerState != LawnMowerState::MOWER_SQUISHED)
			{
				int aCoinValue = Coin::GetCoinValue(CoinType::COIN_GOLD);
				mApp->mPlayerInfo->AddCoins(aCoinValue);
				mCoinsCollected += aCoinValue;
			}
		}
	}

	Coin* aCoin = nullptr;
	while (IterateCoins(aCoin))
	{
		if (aCoin->mIsBeingCollected)
		{
			aCoin->ScoreCoin();
		}
		else
		{
			aCoin->Die();
		}
	}
	
	mApp->UpdatePlayerProfileForFinishingLevel();
}

//0x40C3E0
void Board::FadeOutLevel()
{
	if (mApp->mGameScene != GameScenes::SCENE_PLAYING)
	{
		RefreshSeedPacketFromCursor();
		mApp->mLastLevelStats->Reset();
		mLevelComplete = true;
	}

	bool aNeedSoundEffect = true;
	if (mApp->IsScaryPotterLevel() && !IsFinalScaryPotterStage())
	{
		aNeedSoundEffect = false;
	}
	else if (IsSurvivalStageWithRepick() || IsLastStandStageWithRepick() || mApp->IsEndlessIZombie(mApp->mGameMode) || mApp->IsLastStandEndless(mApp->mGameMode))
	{
		aNeedSoundEffect = false;
	}
	if (aNeedSoundEffect)
	{
		mApp->mMusic->StopAllMusic();
		if (mApp->IsAdventureMode() && mLevel == 50 && !mApp->HasFinishedAdventure())
		{
			mApp->PlayFoley(FoleyType::FOLEY_FINAL_FANFARE);
		}
		else if (mApp->TrophiesNeedForGoldSunflower() == 1)
		{
			mApp->PlayFoley(FoleyType::FOLEY_FINAL_FANFARE);
		}
		else
		{
			mApp->PlayFoley(FoleyType::FOLEY_WINMUSIC);
		}
	}

	if (mApp->IsScaryPotterLevel() && !IsFinalScaryPotterStage())
	{
		mNextSurvivalStageCounter = 500;
		if (mApp->IsAdventureMode())
		{
			ClearAdvice(AdviceType::ADVICE_NONE);
		}
		else
		{
			mLevelAwardSpawned = true;
			SexyString aStreakStr = mApp->IsEndlessScaryPotter(mApp->mGameMode) ? _S("[ADVICE_MORE_SCARY_POTS]") : _S("[ADVICE_3_IN_A_ROW]");
			SexyString aMessage = TodReplaceNumberString(aStreakStr, _S("{STREAK}"), mChallenge->mSurvivalStage + 1);
			PuzzleSaveStreak();
			ClearAdvice(AdviceType::ADVICE_NONE);
			DisplayAdvice(aMessage, MessageStyle::MESSAGE_STYLE_BIG_MIDDLE, AdviceType::ADVICE_NONE);
		}
		return;
	}

	if (mApp->IsEndlessIZombie(mApp->mGameMode))
	{
		mNextSurvivalStageCounter = 500;
		SexyString aMessage = TodReplaceNumberString(_S("[ADVICE_MORE_IZOMBIE]"), _S("{STREAK}"), mChallenge->mSurvivalStage + 1);
		PuzzleSaveStreak();
		ClearAdvice(AdviceType::ADVICE_NONE);
		DisplayAdvice(aMessage, MessageStyle::MESSAGE_STYLE_BIG_MIDDLE, AdviceType::ADVICE_NONE);
		return;
	}

	if (IsLastStandStageWithRepick() && !mApp->IsLastStandEndless(mApp->mGameMode))
	{
		mNextSurvivalStageCounter = 500;
		mChallenge->LastStandCompletedStage();
		return;
	}

	if (!IsSurvivalStageWithRepick() && !mApp->IsLastStandEndless(mApp->mGameMode))
	{
		RefreshSeedPacketFromCursor();
		mApp->mLastLevelStats->mUnusedLawnMowers = CountUntriggerLawnMowers();

		mBoardFadeOutCounter = 600;
		if (mLevel == 9 || mLevel == 19 || mLevel == 29 || mLevel == 39 || mLevel == 49)
		{
			mBoardFadeOutCounter = 500;
		}

		if (CanDropLoot())
		{
			mScoreNextMowerCounter = 200;
		}

		Coin* aCoin = nullptr;
		while (IterateCoins(aCoin))
		{
			aCoin->TryAutoCollectAfterLevelAward();
		}

		mApp->EraseFile(GetSavedGameName(mApp->mGameMode, mApp->mPlayerInfo->mId));
	}
	else if (mApp->IsLastStandEndless(mApp->mGameMode))
	{
		TOD_ASSERT(mApp->IsLastStand());
		mNextSurvivalStageCounter = 500;
		mApp->PlaySample(Sexy::SOUND_HUGE_WAVE);
		mApp->mMusic->FadeOut(500);
		SexyString aFlagStr = mApp->Pluralize(GetSurvivalFlagsCompleted(), _S("[ONE_FLAG]"), _S("[COUNT_FLAGS]"));
		SexyString aMsg = TodReplaceString(_S("[SUCCESSFULLY_DEFENDED]"), _S("{FLAGS}"), aFlagStr);
		DisplayAdvice(aMsg, MessageStyle::MESSAGE_STYLE_BIG_MIDDLE_FAST, AdviceType::ADVICE_NONE);
		for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
		{
			mIceTimer[aRow] = min(mIceTimer[aRow], mNextSurvivalStageCounter);
		}
	}
	else
	{
		TOD_ASSERT(mApp->IsSurvivalMode());
		mNextSurvivalStageCounter = 500;
		DisplayAdvice(_S("[ADVICE_MORE_ZOMBIES]"), MessageStyle::MESSAGE_STYLE_BIG_MIDDLE, AdviceType::ADVICE_NONE);
		mApp->mMusic->FadeOut(500);
		mApp->PlaySample(Sexy::SOUND_HUGE_WAVE);
		for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
		{
			mIceTimer[aRow] = min(mIceTimer[aRow], mNextSurvivalStageCounter);
		}
	}

	mApp->SetCursor(CURSOR_POINTER);
}

void Board::DisplayAdvice(const SexyString& theAdvice, MessageStyle theMessageStyle, AdviceType theHelpIndex)
{
	if (theHelpIndex != AdviceType::ADVICE_NONE)
	{
		if (mHelpDisplayed[theHelpIndex])
			return;

		mHelpDisplayed[theHelpIndex] = true;
	}

	mAdvice->SetLabel(theAdvice, theMessageStyle);
	mHelpIndex = theHelpIndex;
	if (mApp->NetIsHost() && mApp->mNetManager)
	{
		NetBuffer anEvent;
		const size_t aLabelBytes = min((size_t)(MAX_MESSAGE_LENGTH - 1), theAdvice.size());
		anEvent.WriteU32(mApp->mNetBoardSeed);
		anEvent.WriteU8(0); // SHOW
		anEvent.WriteU8((uint8_t)theMessageStyle);
		anEvent.WriteU8(theHelpIndex == AdviceType::ADVICE_NONE ? 255 : (uint8_t)theHelpIndex);
		anEvent.WriteU8((uint8_t)aLabelBytes);
		anEvent.WriteBytes(theAdvice.data(), aLabelBytes);
		mApp->mNetManager->SendBoardEvent(anEvent, BOARDEV_ADVICE_STATE);
		NetTrace("advice TX op=show style=%u help=%d bytes=%zu", (unsigned)theMessageStyle,
			(int)theHelpIndex, aLabelBytes);
	}
}

//0x40CA10
void Board::DisplayAdviceAgain(const SexyString& theAdvice, MessageStyle theMessageStyle, AdviceType theHelpIndex)
{
	if (theHelpIndex != AdviceType::ADVICE_NONE)
	{
		mHelpDisplayed[theHelpIndex] = false;
	}
	DisplayAdvice(theAdvice, theMessageStyle, theHelpIndex);
}

//0x40CA50
void Board::ClearAdviceImmediately()
{
	ClearAdvice(AdviceType::ADVICE_NONE);
	mAdvice->mDuration = 0;
	if (mApp->NetIsHost() && mApp->mNetManager)
	{
		NetBuffer anEvent;
		anEvent.WriteU32(mApp->mNetBoardSeed);
		anEvent.WriteU8(2); // CLEAR_IMMEDIATE
		anEvent.WriteU8(0);
		anEvent.WriteU8(255);
		anEvent.WriteU8(0);
		mApp->mNetManager->SendBoardEvent(anEvent, BOARDEV_ADVICE_STATE);
		NetTrace("advice TX op=clear_immediate");
	}
}

//0x40CAB0
void Board::ClearAdvice(AdviceType theHelpIndex)
{
	if (theHelpIndex == AdviceType::ADVICE_NONE || theHelpIndex == mHelpIndex)
	{
		mAdvice->ClearLabel();
		mHelpIndex = AdviceType::ADVICE_NONE;
		if (mApp->NetIsHost() && mApp->mNetManager)
		{
			NetBuffer anEvent;
			anEvent.WriteU32(mApp->mNetBoardSeed);
			anEvent.WriteU8(1); // CLEAR
			anEvent.WriteU8(0);
			anEvent.WriteU8(255);
			anEvent.WriteU8(0);
			mApp->mNetManager->SendBoardEvent(anEvent, BOARDEV_ADVICE_STATE);
			NetTrace("advice TX op=clear");
		}
	}
}

//0x40CB10
Coin* Board::AddCoin(int theX, int theY, CoinType theCoinType, CoinMotion theCoinMotion, SeedType theUsableSeedType, int theSunValueOverride, bool theFusionMoney, bool sourceFreeSet41)
{
    if ((theCoinType == COIN_SUN || theCoinType == COIN_SMALLSUN || theCoinType == COIN_LARGESUN) &&
        LawnFusion::NativeSourceSetCoinSunNull41(this,sourceFreeSet41)) return nullptr;
	Coin* aCoin = mCoins.DataArrayAlloc();
	aCoin->CoinInitialize(theX, theY, theCoinType, theCoinMotion);
	// A usable packet must know what it contains before its spawn event is sent.
	// Assigning this at the call site after AddCoin used to race the client draw
	// and fed SEED_NONE/garbage into the plant image cache.
	aCoin->mUsableSeedType = theUsableSeedType;
	if (LawnFusion::IsNativeFusionBoard(this) && aCoin->IsMoney() && !theSunValueOverride)
	{
		theSunValueOverride = theCoinType == COIN_SILVER ? 25 : theCoinType == COIN_GOLD ? 100 : 1000;
		theFusionMoney = true;
	}
	if (theSunValueOverride && LawnFusion::IsNativeFusionBoard(this))
		LawnFusion::AttachNativeCoinValue(this, aCoin, theSunValueOverride, theFusionMoney);
	if (mApp->NetActive())
	{
		if (mApp->NetIsHost())
		{
			aCoin->mNetId = NetAllocId();
			NetBuffer anEvent;
			anEvent.WriteU16(aCoin->mNetId);
			anEvent.WriteU8((uint8_t)theCoinType);
			anEvent.WriteU8((uint8_t)theCoinMotion);
			anEvent.WriteI16((int16_t)(aCoin->mPosX * 4));
			anEvent.WriteI16((int16_t)(aCoin->mPosY * 4));
			anEvent.WriteU16((uint16_t)aCoin->GetSunValue());
			anEvent.WriteU8((uint8_t)theUsableSeedType);
			const bool aPottedPresent = theCoinType == CoinType::COIN_PRESENT_PLANT ||
				theCoinType == CoinType::COIN_AWARD_PRESENT;
			anEvent.WriteU8(aPottedPresent ? (uint8_t)aCoin->mPottedPlantSpec.mSeedType : 255);
			anEvent.WriteU8(aPottedPresent ? (uint8_t)aCoin->mPottedPlantSpec.mWhichZenGarden : 255);
			anEvent.WriteU8(aPottedPresent ? (uint8_t)aCoin->mPottedPlantSpec.mFacing : 255);
			anEvent.WriteU8(aPottedPresent ? (uint8_t)aCoin->mPottedPlantSpec.mDrawVariation : 255);
			anEvent.WriteU8(aPottedPresent ? (uint8_t)aCoin->mPottedPlantSpec.mPlantAge : 255);
			TOD_ASSERT(anEvent.Size() == LawnNet::NET_SUN_ADDED_PAYLOAD_BYTES);
			mApp->mNetManager->SendBoardEvent(anEvent, BOARDEV_SUN_ADDED);
		}
	}
	if (mApp->IsFirstTimeAdventureMode() && mLevel == 1 && mApp->mPlayerInfo->GetLevel() <= 4)
	{
		DisplayAdvice(_S("[ADVICE_CLICK_ON_SUN]"), MessageStyle::MESSAGE_STYLE_TUTORIAL_LEVEL1_STAY, AdviceType::ADVICE_CLICK_ON_SUN);
	}
	return aCoin;
}

//0x40CCE0
bool Board::IsPlantInCursor()
{
	return 
		mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_BANK || 
		mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_USABLE_COIN || 
		mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_GLOVE || 
		mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_DUPLICATOR || 
		mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_WHEEL_BARROW;
}

//0x40CD10
SeedType Board::GetSeedTypeInCursor()
{
	if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_WHEEELBARROW)
	{
		PottedPlant* aPottedPlant = mApp->mZenGarden->GetPottedPlantInWheelbarrow();
		if (aPottedPlant)
		{
			return aPottedPlant->mSeedType;
		}
	}

	if (!IsPlantInCursor())
	{
		return SeedType::SEED_NONE;
	}
	return mCursorObject->mType == SeedType::SEED_IMITATER ? mCursorObject->mImitaterType : mCursorObject->mType;
}

//0x40CD80
void Board::RefreshSeedPacketFromCursor()
{
	if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_USABLE_COIN)
	{
		Coin* aCoin = mCoins.DataArrayTryToGet(mCursorObject->mCoinID);
		if (aCoin && !aCoin->mDead)
			aCoin->DroppedUsableSeed();
	}
	else if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_BANK)
	{
		TOD_ASSERT(mCursorObject->mSeedBankIndex >= 0 && mCursorObject->mSeedBankIndex < mSeedBank->mNumPackets);
		mSeedBank->mSeedPackets[mCursorObject->mSeedBankIndex].Activate();
	}
	ClearCursor();
}

//0x40CE00
bool Board::IsPoolSquare(int theGridX, int theGridY)
{
	if (IsValidGridCell(theGridX, theGridY))
	{
		return GetGridSquareTypeAt(theGridX, theGridY) == GridSquareType::GRIDSQUARE_POOL;
	}
	return false;
}

//0x40CE20
Plant* Board::NewPlant(int theGridX, int theGridY, SeedType theSeedType, SeedType theImitaterType, const LawnFusion::NativePlantData* theFusionData)
{
	if (LawnFusion::IsNativeFusionBoard(this) && !IsValidGridCell(theGridX, theGridY)) return nullptr;
	if (LawnFusion::IsNativeFusionBoard(this) && theFusionData && theFusionData->kind != LawnFusion::kFusionNoPlant)
	{
        if(!mApp->NetIsClient()&&!LawnFusion::CanApplyNativeSource41Defender(this,theFusionData->kind))return nullptr;
        if(!mApp->NetIsClient()&&LawnFusion::IsNativeSource41GarlicKind(theFusionData->kind)&&
           !LawnFusion::NativePoison41WorldSupported(this))return nullptr;
        if(!mApp->NetIsClient()&&theFusionData->kind==1056&&(!LawnFusion::EnsureNativeLastPlants269TorchConversions(this)||
            !LawnFusion::EnsureNativeLastPlants269BirthEffect(this)))return nullptr;
		std::string visualError;

        if(!mApp->NetIsClient())
        {
            if(LawnFusion::FusionUsesSource41Plant(theFusionData->kind)&&LawnFusion::SourceReactive41MainKind(theFusionData->kind)&&!LawnFusion::NativeSourceDamage41WorldSupported(this))return nullptr;
            if(LawnFusion::FusionUsesSource41Plant(theFusionData->kind)&&LawnFusion::SourceUmbrella41MainKind(theFusionData->kind)&&!LawnFusion::NativeSourceDamage41WorldSupported(this))return nullptr;
            if(LawnFusion::FusionUsesSource41Plant(theFusionData->kind)&&LawnFusion::FusionShulkCore41Kind(theFusionData->kind)&&
               !LawnFusion::NativeShulk41WorldSupported(this))return nullptr;
            if(LawnFusion::FusionUsesSource41Plant(theFusionData->kind)&&LawnFusion::SourceSniper41Kind(theFusionData->kind)&&!LawnFusion::NativeSourceSniper41WorldSupported(this))return nullptr;
            if(LawnFusion::FusionUsesSource41Plant(theFusionData->kind)&&LawnFusion::FindSourceStar41(theFusionData->kind)&&!LawnFusion::NativeSourceStar41WorldSupported(this))return nullptr;
            if(LawnFusion::FusionUsesSource41Plant(theFusionData->kind)&&LawnFusion::SourceBlover41Kind(theFusionData->kind)&&!LawnFusion::NativeSourceBlover41WorldSupported(this))return nullptr;
            if(theFusionData->kind==1425&&LawnFusion::FusionUsesSource41Plant(1425)&&
               !LawnFusion::CanCreateNativeSource1425Plant41(this))return nullptr;
            if(LawnFusion::FusionUsesSource41Plant(theFusionData->kind)&&
               LawnFusion::SourceFreePeaTap41Kind(theFusionData->kind)&&
               !LawnFusion::NativeSourceFreePeaTap41WorldSupported(this))return nullptr;
            if(LawnFusion::FusionUsesSource41Plant(theFusionData->kind)&&
               LawnFusion::FindSourceFurnace41Profile(theFusionData->kind)&&
               !LawnFusion::NativeFurnace41EmptyFrozenSetSupported(this))return nullptr;
        }
		if (!LawnFusion::EnsureNativePlantVisuals(this,theFusionData->kind,&visualError))
		{
			NetTrace("Fusion native factory resource admission rejected kind=%u error=%s",theFusionData->kind,visualError.c_str());
			return nullptr;
		}
	}
	Plant* aPlant = mPlants.DataArrayAlloc();
	if (!aPlant) return nullptr;
	aPlant->mIsOnBoard = true;
	if (LawnFusion::IsNativeFusionBoard(this) && !mApp->NetIsClient())
		aPlant->mNetId = NetAllocId(); // Source OnCreate can immediately bind real child/parent identities.
	if (LawnFusion::IsNativeFusionBoard(this))
	{
		LawnFusion::NativePlantData aData;
		if (theFusionData) aData = *theFusionData;
		else if (theSeedType == SEED_PEASHOOTER) aData.kind = 0;
		else if (theSeedType == SEED_SUNFLOWER) aData.kind = 1;
		else if (theSeedType == SEED_CHERRYBOMB) aData.kind = 2;
		if (aData.kind != LawnFusion::kFusionNoPlant) LawnFusion::AttachNativePlant(this, aPlant, aData);
	}
	aPlant->PlantInitialize(theGridX, theGridY, theSeedType, theImitaterType);
	if (!aPlant->mNetId && (mApp->NetIsHost() || (LawnFusion::IsNativeFusionBoard(this) && !mApp->NetIsClient())))
	{
		aPlant->mNetId = NetAllocId();
	}
	return aPlant;
}

//0x40CE60
void Board::DoPlantingEffects(int theGridX, int theGridY, Plant* thePlant)
{
	int aXPos = LawnFusion::IsNativeFusionBoard(this) ? GetCellCenterX(theGridX, theGridY) : GridToPixelX(theGridX, theGridY) + 41;
	int aYPos = GridToPixelY(theGridX, theGridY) + 74;
	if (thePlant)
	{
		if (thePlant->mSeedType == SeedType::SEED_LILYPAD)
		{
			aYPos += 15;
		}
		else if (thePlant->mSeedType == SeedType::SEED_FLOWERPOT)
		{
			aYPos += 30;
		}
	}
	
	if (mBackground == BackgroundType::BACKGROUND_GREENHOUSE)
	{
		mApp->PlayFoley(FoleyType::FOLEY_CERAMIC);
		return;
	}
	if (mBackground == BackgroundType::BACKGROUND_ZOMBIQUARIUM)
	{
		mApp->PlayFoley(FoleyType::FOLEY_PLANT_WATER);
		return;
	}
	if (Plant::IsFlying(thePlant->mSeedType))
	{
		mApp->PlayFoley(FoleyType::FOLEY_PLANT);
		return;
	}

	if (IsPoolSquare(theGridX, theGridY))
	{
		mApp->PlayFoley(FoleyType::FOLEY_PLANT_WATER);
		mApp->AddTodParticle(aXPos, aYPos, RenderLayer::RENDER_LAYER_TOP, ParticleEffect::PARTICLE_PLANTING_POOL);
	}
	else if (thePlant->mSeedType == SeedType::SEED_FLOWERPOT && (mBackground == BackgroundType::BACKGROUND_5_ROOF || mBackground == BackgroundType::BACKGROUND_6_BOSS))
	{
		mApp->PlayFoley(FoleyType::FOLEY_CERAMIC);
	}
	else
	{
		mApp->PlayFoley(FoleyType::FOLEY_PLANT);
		mApp->AddTodParticle(aXPos, aYPos, RenderLayer::RENDER_LAYER_TOP, ParticleEffect::PARTICLE_PLANTING);
	}
}

//0x40D120
// GOTY @Patoke: 0x40FA10
Plant* Board::AddPlant(int theGridX, int theGridY, SeedType theSeedType, SeedType theImitaterType, const LawnFusion::NativePlantData* theFusionData)
{
	Plant* aPlant = NewPlant(theGridX, theGridY, theSeedType, theImitaterType, theFusionData);
	if (!aPlant) return nullptr;
	DoPlantingEffects(theGridX, theGridY, aPlant);
	mChallenge->PlantAdded(aPlant);

	// Fusion publishes the native entity and its content metadata together in
	// the existing Board snapshot, so clients never see an untyped replacement.
	if (mApp->NetIsHost() && !LawnFusion::IsNativeFusionBoard(this))
	{
		NetBuffer anEvent;
		anEvent.WriteU16(aPlant->mNetId);
		anEvent.WriteU8((uint8_t)theSeedType);
		anEvent.WriteU8((uint8_t)theImitaterType);
		anEvent.WriteU8((uint8_t)aPlant->mRow);
		anEvent.WriteU8((uint8_t)theGridX);
		mApp->mNetManager->SendBoardEvent(anEvent, BOARDEV_PLANT_ADDED);
	}

	int aSunPlantsCount = CountPlantByType(SeedType::SEED_SUNSHROOM) + CountPlantByType(SeedType::SEED_SUNFLOWER);
	if (aSunPlantsCount > mMaxSunPlants)
	{
		mMaxSunPlants = aSunPlantsCount;  //mMaxSunPlants = max(aSunPlantsCount, mMaxSunPlants);
	}

	// @Patoke: implemented
	if (theSeedType == SeedType::SEED_PEASHOOTER ||
		theSeedType == SeedType::SEED_SNOWPEA ||
		theSeedType == SeedType::SEED_REPEATER ||
		theSeedType == SeedType::SEED_THREEPEATER ||
		theSeedType == SeedType::SEED_SPLITPEA ||
		theSeedType == SeedType::SEED_GATLINGPEA)
	{
		mPeaShooterUsed = true;
	}
	if (theSeedType == SeedType::SEED_CABBAGEPULT ||
		theSeedType == SeedType::SEED_KERNELPULT ||
		theSeedType == SeedType::SEED_MELONPULT ||
		theSeedType == SeedType::SEED_WINTERMELON)
	{
		mCatapultPlantsUsed = true;
	}
	if (theSeedType == SeedType::SEED_WALLNUT ||
		theSeedType == SeedType::SEED_TALLNUT ||
		theSeedType == SeedType::SEED_EXPLODE_O_NUT ||
		theSeedType == SeedType::SEED_GIANT_WALLNUT)
	{
		mHadPlantedNuts = true;
	}

	bool aIsFungi = Plant::IsFungus(theSeedType);
	if (!Plant::IsFlying(theSeedType) && !aIsFungi) {
		mMushroomAndCoffeeBeansOnly = false;
	}
	if (aIsFungi) {
		mMushroomsUsed = true;
	}

	if (theSeedType == SeedType::SEED_MARIGOLD) mMarigoldCount++;
	else if (theSeedType == SeedType::SEED_GOLD_MAGNET)	mGoldMagnetCount++;
#ifdef _HAS_UNUSED_ACHIEVEMENTS
	//if (mApp->IsAdventureMode()) does not have to be adventure I guess...
	{
		if (mMarigoldCount == 5 && mGoldMagnetCount == 1) {
			ReportAchievement::GiveAchievement(mApp, AchievementId::GoldFarmer, true);
		}

		mApp->mPlayerInfo->mPlantedPlants[(int)theSeedType] = true;


		if (all_of(begin(mApp->mPlayerInfo->mPlantedPlants), end(mApp->mPlayerInfo->mPlantedPlants), [](bool planted) { return planted; })) {
			ReportAchievement::GiveAchievement(mApp, AchievementId::EvenMorticulturalist, true);
		}

	}
#endif
	return aPlant;
}

//0x40D1A0
// GOTY @Patoke: 0x40FBA0
Plant* Board::GetPumpkinAt(int theGridX, int theGridY)
{
	Plant* aPlant = nullptr;
	while (IteratePlants(aPlant))
	{
		if (aPlant->mPlantCol == theGridX && aPlant->mRow == theGridY && !aPlant->NotOnGround() && aPlant->mSeedType == SeedType::SEED_PUMPKINSHELL)
		{
			return aPlant;
		}
	}
	return nullptr;
}

//0x40D220
Plant* Board::GetFlowerPotAt(int theGridX, int theGridY)
{
	Plant* aPlant = nullptr;
	while (IteratePlants(aPlant))
	{
		if (aPlant->mPlantCol == theGridX && aPlant->mRow == theGridY && !aPlant->NotOnGround() && aPlant->mSeedType == SeedType::SEED_FLOWERPOT)
		{
			return aPlant;
		}
	}
	return nullptr;
}

//0x40D2A0
void Board::GetPlantsOnLawn(int theGridX, int theGridY, PlantsOnLawn* thePlantOnLawn)
{
	thePlantOnLawn->mUnderPlant = nullptr;
	thePlantOnLawn->mPumpkinPlant = nullptr;
	thePlantOnLawn->mFlyingPlant = nullptr;
	thePlantOnLawn->mNormalPlant = nullptr;

	if (!IsValidGridCell(theGridX, theGridY))
		return;

	if (mApp->IsWallnutBowlingLevel() && !mCutScene->IsInShovelTutorial())
		return;

	Plant* aPlant = nullptr;
	while (IteratePlants(aPlant))
	{
		if (aPlant->mBurnedCounter != -1) continue;
		if (LawnFusion::NativeFireActionUntargetable(aPlant)||LawnFusion::NativeSourcePlantwalker41Moving(aPlant)||LawnFusion::NativeSourceSeaNut1293Rolling41(aPlant)) continue;
		if (const auto* fusion=LawnFusion::GetNativePlantData(aPlant);fusion&&LawnFusion::IsNativeFusionBoard(this)&&
			LawnFusion::IsFusionSourcePresentOverlayKind(fusion->kind)) continue;

		SeedType aSeedType = aPlant->mSeedType;
		if (aSeedType == SeedType::SEED_IMITATER && aPlant->mImitaterType != SeedType::SEED_NONE)
		{
			aSeedType = aPlant->mImitaterType;
		}

		// 检测植物是否位于目标格子内
		if (aPlant->mRow != theGridY)
		{
			continue;
		}
		if (aSeedType == SeedType::SEED_COBCANNON)
		{
			if (aPlant->mPlantCol < theGridX - 1 || aPlant->mPlantCol > theGridX)
			{
				continue;
			}
		}
		else
		{
			if (aPlant->mPlantCol != theGridX)
			{
				continue;
			}
		}
		if (aPlant->NotOnGround())
		{
			continue;
		}

		// 将植物写入 thePlantOnLawn 的记录
		if (const auto* fusion=LawnFusion::GetNativePlantData(aPlant);fusion?LawnFusion::IsFusionSourceFlyingKind(fusion->kind):Plant::IsFlying(aPlant->mSeedType))
		{
			TOD_ASSERT(!thePlantOnLawn->mFlyingPlant);
			thePlantOnLawn->mFlyingPlant = aPlant;
		}
		else if (aSeedType == SeedType::SEED_FLOWERPOT || (aSeedType == SeedType::SEED_LILYPAD && mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN))
		{
			thePlantOnLawn->mUnderPlant = aPlant;
		}
		else if (aSeedType == SeedType::SEED_PUMPKINSHELL)
		{
			//TOD_ASSERT(!thePlantOnLawn->mPumpkinPlant);
			thePlantOnLawn->mPumpkinPlant = aPlant;
		}
		else
		{
			thePlantOnLawn->mNormalPlant = aPlant;
		}
	}
}

Plant* Board::GetTopPlantAt(int theGridX, int theGridY, PlantPriority thePriority)
{
	if (!IsValidGridCell(theGridX, theGridY))
		return nullptr;

	if (mApp->IsWallnutBowlingLevel() && !mCutScene->IsInShovelTutorial())
		return nullptr;

	PlantsOnLawn aPlantOnLawn;
	GetPlantsOnLawn(theGridX, theGridY, &aPlantOnLawn);

	switch (thePriority)
	{
	case PlantPriority::TOPPLANT_EATING_ORDER:
		if (aPlantOnLawn.mPumpkinPlant)							return aPlantOnLawn.mPumpkinPlant;
		else if (aPlantOnLawn.mNormalPlant)						return aPlantOnLawn.mNormalPlant;
		else													return aPlantOnLawn.mUnderPlant;
	case PlantPriority::TOPPLANT_DIGGING_ORDER:
		if (aPlantOnLawn.mNormalPlant &&
			(!(aPlantOnLawn.mNormalPlant->mSeedType == SeedType::SEED_CATTAIL &&
				aPlantOnLawn.mPumpkinPlant)))
																return aPlantOnLawn.mNormalPlant;
		else													return aPlantOnLawn.mUnderPlant;
	case PlantPriority::TOPPLANT_BUNGEE_ORDER:
	case PlantPriority::TOPPLANT_CATAPULT_ORDER:
	case PlantPriority::TOPPLANT_ANY:
		if (aPlantOnLawn.mFlyingPlant)							return aPlantOnLawn.mFlyingPlant;
		else if (aPlantOnLawn.mNormalPlant && 
			(!(aPlantOnLawn.mNormalPlant->mSeedType == SeedType::SEED_CATTAIL &&
				aPlantOnLawn.mPumpkinPlant)))
																return aPlantOnLawn.mNormalPlant;
		else if (aPlantOnLawn.mPumpkinPlant)					return aPlantOnLawn.mPumpkinPlant;
		else													return aPlantOnLawn.mUnderPlant;
	case PlantPriority::TOPPLANT_ZEN_TOOL_ORDER:
		if (aPlantOnLawn.mFlyingPlant)							return aPlantOnLawn.mFlyingPlant;
		else if (aPlantOnLawn.mPumpkinPlant)					return aPlantOnLawn.mPumpkinPlant;
		else if (aPlantOnLawn.mNormalPlant)						return aPlantOnLawn.mNormalPlant;
		else													return aPlantOnLawn.mUnderPlant;
	case PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION:			return aPlantOnLawn.mNormalPlant;
	case PlantPriority::TOPPLANT_ONLY_FLYING:					return aPlantOnLawn.mFlyingPlant;
	case PlantPriority::TOPPLANT_ONLY_PUMPKIN:					return aPlantOnLawn.mPumpkinPlant;
	case PlantPriority::TOPPLANT_ONLY_UNDER_PLANT:				return aPlantOnLawn.mUnderPlant;
	default:													TOD_ASSERT();
	}
	//unreachable();
}

//0x40D3A0
int Board::CountSunFlowers()
{
	int aCount = 0;
	Plant* aPlant = nullptr;
	while (IteratePlants(aPlant))
	{
		if (aPlant->MakesSun())
		{
			aCount++;
		}
	}
	return aCount;
}

//0x40D3F0
int Board::CountPlantByType(SeedType theSeedType)
{
	int aCount = 0;
	Plant* aPlant = nullptr;
	while (IteratePlants(aPlant))
	{
		if (aPlant->mSeedType == theSeedType)
		{
			aCount++;
		}
	}
	return aCount;
}

//0x40D430
int Board::CountEmptyPotsOrLilies(SeedType theSeedType)
{
	int aCount = 0;
	Plant* aPlant = nullptr;
	while (IteratePlants(aPlant))
	{
		if (aPlant->mSeedType == theSeedType && !GetTopPlantAt(aPlant->mPlantCol, aPlant->mRow, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION))
		{
			aCount++;
		}
	}
	return aCount;
}

//0x40D4F0
bool Board::IsValidCobCannonSpotHelper(int theGridX, int theGridY)
{
	PlantsOnLawn aPlantOnLawn;
	GetPlantsOnLawn(theGridX, theGridY, &aPlantOnLawn);
	if (aPlantOnLawn.mPumpkinPlant)
		return false;

	if (aPlantOnLawn.mNormalPlant && aPlantOnLawn.mNormalPlant->mSeedType == SeedType::SEED_KERNELPULT)
		return true;

	return mApp->mEasyPlantingCheat && CanPlantAt(theGridX, theGridY, SeedType::SEED_KERNELPULT) == PlantingReason::PLANTING_OK;
}

//0x40D550
bool Board::IsValidCobCannonSpot(int theGridX, int theGridY)
{
	if (!IsValidCobCannonSpotHelper(theGridX, theGridY) || !IsValidCobCannonSpotHelper(theGridX + 1, theGridY))
		return false;

	return !GetFlowerPotAt(theGridX, theGridY) == !GetFlowerPotAt(theGridX + 1, theGridY);
}

//0x40D5C0
bool Board::HasValidCobCannonSpot()
{
	Plant* aPlant = nullptr;
	while (IteratePlants(aPlant))
	{
		if (aPlant->mSeedType == SeedType::SEED_KERNELPULT && IsValidCobCannonSpot(aPlant->mPlantCol, aPlant->mRow))
		{
			return true;
		}
	}
	return false;
}

//0x40D620
Projectile* Board::AddProjectile(int theX, int theY, int theRenderOrder, int theRow, ProjectileType theProjectileType)
{
	Projectile* aProjectile = mProjectiles.DataArrayAlloc();
	aProjectile->ProjectileInitialize(theX, theY, theRenderOrder, theRow, theProjectileType);
	if (mApp->NetIsHost() || (LawnFusion::IsNativeFusionBoard(this) && !mApp->NetIsClient()))
	{
		aProjectile->mNetId = NetAllocId();
	}
	return aProjectile;
}

//0x40D660
bool Board::CanZombieSpawnOnLevel(ZombieType theZombieType, int theLevel)
{
	const ZombieDefinition& aZombieDef = GetZombieDefinition(theZombieType);
	if (theZombieType == ZombieType::ZOMBIE_YETI)
	{
		return gLawnApp->CanSpawnYetis();
	}

	if (theLevel < aZombieDef.mStartingLevel || aZombieDef.mPickWeight == 0)
	{
		return false;
	}

	TOD_ASSERT(gZombieAllowedLevels[theZombieType].mZombieType == theZombieType);
	return gZombieAllowedLevels[theZombieType].mAllowedOnLevel[ClampInt(theLevel - 1, 0, 49)];
}

//0x40D6F0
ZombieType Board::GetIntroducedZombieType()
{
	if (!mApp->IsAdventureMode() || mLevel == 1)
	{
		return ZombieType::ZOMBIE_INVALID;
	}

	for (ZombieType aZombieType = ZombieType::ZOMBIE_NORMAL; aZombieType < ZombieType::NUM_ZOMBIE_TYPES; aZombieType = (ZombieType)((int)aZombieType + 1))
	{
		const ZombieDefinition& aZombieDef = GetZombieDefinition(aZombieType);
		if (aZombieType != ZombieType::ZOMBIE_YETI || mApp->CanSpawnYetis() && aZombieDef.mStartingLevel == mLevel)
		{
			return aZombieType;
		}
	}
	return ZombieType::ZOMBIE_INVALID;
}

//0x40D770
ZombieType Board::PickGraveRisingZombieType(int theZombiePoints)
{
	TodWeightedArray<ZombieType> aZombieWeightArray[(int)ZombieType::NUM_ZOMBIE_TYPES];
	int aCount = 2;
	aZombieWeightArray[0].mItem = ZombieType::ZOMBIE_NORMAL;
	aZombieWeightArray[0].mWeight = GetZombieDefinition(ZombieType::ZOMBIE_NORMAL).mPickWeight;
	aZombieWeightArray[1].mItem = ZombieType::ZOMBIE_TRAFFIC_CONE;
	aZombieWeightArray[1].mWeight = GetZombieDefinition(ZombieType::ZOMBIE_TRAFFIC_CONE).mPickWeight;
	if (!StageHasGraveStones())
	{
		aZombieWeightArray[2].mItem = ZombieType::ZOMBIE_PAIL;
		aZombieWeightArray[2].mWeight = GetZombieDefinition(ZombieType::ZOMBIE_PAIL).mPickWeight;
		aCount++;
	}

	for (int i = 0; i < aCount; i++)
	{
		ZombieType aZombieType = (ZombieType)aZombieWeightArray[i].mItem;
		const ZombieDefinition& aZombieDef = GetZombieDefinition(aZombieType);
		if ((mApp->IsFirstTimeAdventureMode() && mLevel < aZombieDef.mStartingLevel)
#ifdef _DS_MINIGAMES
			|| ((!mZombieAllowed[aZombieType] && mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE) && aZombieType != ZombieType::ZOMBIE_NORMAL)
#endif
			)
		{
			aZombieWeightArray[i].mWeight = 0;
		}
	}

	return (ZombieType)TodPickFromWeightedArray<ZombieType>(aZombieWeightArray, aCount);
}

//0x40D8A0
ZombieType Board::PickZombieType(int theZombiePoints, int theWaveIndex, ZombiePicker* theZombiePicker)
{
	int aPickCount = 0;
	TodWeightedArray<int> aZombieWeightArray[ZombieType::NUM_ZOMBIE_TYPES];
	for (int aZombieType = ZombieType::ZOMBIE_NORMAL; aZombieType < ZombieType::NUM_ZOMBIE_TYPES; aZombieType++)
	{
		if (!mZombieAllowed[aZombieType])
			continue;

		const ZombieDefinition& aZombieDef = GetZombieDefinition((ZombieType)aZombieType);

		// ================================================================================================
		// ▲ 将不符合出怪限制或超出剩余点数的僵尸类型排除
		// ================================================================================================
		GameMode aGameMode = mApp->mGameMode;
		// 蹦极僵尸在无尽模式中仅在旗帜波出现
		if (aZombieType == ZombieType::ZOMBIE_BUNGEE && (mApp->IsSurvivalEndless(aGameMode) || mApp->IsLastStand()))
		{
			if (!IsFlagWave(theWaveIndex))
			{
				continue;
			}
		}
		// 僵尸最早出现的波数的限制（出怪限制）
		else if (aGameMode != GameMode::GAMEMODE_CHALLENGE_POGO_PARTY && aGameMode != GameMode::GAMEMODE_CHALLENGE_BOBSLED_BONANZA && aGameMode != GameMode::GAMEMODE_CHALLENGE_AIR_RAID
#ifdef _MOBILE_MINIGAMES
			&& aGameMode != GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE
#endif
			)
		{
			int aFirstAllowedWave = aZombieDef.mFirstAllowedWave;
			// 无尽模式中，僵尸最早可出现的波数逐渐前移
			if (mApp->IsSurvivalEndless(aGameMode) || mApp->IsLastStand())
			{
				int aFlags = GetSurvivalFlagsCompleted();
				if (mApp->IsLastStand())
					aFlags *= mChallenge->mSurvivalStage;
				int aAllowedWave = aFirstAllowedWave - TodAnimateCurve(18, 50, aFlags, 0, 15, TodCurves::CURVE_LINEAR);
				aFirstAllowedWave = max(aAllowedWave, 1);
			}
			if (theWaveIndex + 1 < aFirstAllowedWave || theZombiePoints < aZombieDef.mZombieValue)
			{
				continue;
			}
		}

		// ================================================================================================
		// ▲ 生存模式中，根据当前旗帜数等重新计算僵尸的权重
		// ================================================================================================
		int aPickWeight = aZombieDef.mPickWeight;
		if (mApp->IsSurvivalMode() || mApp->IsLastStand())
		{
			int aFlags = GetSurvivalFlagsCompleted();
			if (mApp->IsLastStand())
				aFlags *= mChallenge->mSurvivalStage;

			// 伽刚特尔和雪橇车僵尸的每波出怪上限
			if (aZombieType == ZombieType::ZOMBIE_GARGANTUAR || aZombieType == ZombieType::ZOMBIE_ZAMBONI)
			{
				if (theZombiePicker->mZombieTypeCount[aZombieType] >= TodAnimateCurve(10, 50, aFlags, 2, 50, TodCurves::CURVE_LINEAR))
				{
					aPickWeight = 0;
					continue;
				}
			}
			// 红眼的旗帜波出怪上限和非旗帜波出怪总和上限
			else if (aZombieType == ZombieType::ZOMBIE_REDEYE_GARGANTUAR
#ifdef _HAS_NEW_GIGA_ZOMBIES
				|| aZombieType == ZombieType::ZOMBIE_BLACK_FOOTBALL || aZombieType == ZombieType::ZOMBIE_TRASHCAN 
#endif
			)
			{
				if (IsFlagWave(theWaveIndex))
				{
					if (theZombiePicker->mZombieTypeCount[aZombieType] >= TodAnimateCurve(14, 100, aFlags, 1, 50, TodCurves::CURVE_LINEAR))
					{
						aPickWeight = 0;
						continue;
					}
				}
				else
				{
					if (theZombiePicker->mAllWavesZombieTypeCount[aZombieType] >= TodAnimateCurve(10, 110, aFlags, 1, 50, TodCurves::CURVE_LINEAR))
					{
						aPickWeight = 0;
						continue;
					}
					aPickWeight = 1000;
				}
			}
			// 普通僵尸和路障僵尸的权重衰减
			else if (aZombieType == ZombieType::ZOMBIE_NORMAL)
			{
				aPickWeight = TodAnimateCurve(10, 50, aFlags, aPickWeight, aPickWeight / 10, TodCurves::CURVE_LINEAR);
			}
			else if (aZombieType == ZombieType::ZOMBIE_TRAFFIC_CONE)
			{
				aPickWeight = TodAnimateCurve(10, 50, aFlags, aPickWeight, aPickWeight / 4, TodCurves::CURVE_LINEAR);
			}
		}

#ifdef _DS_MINIGAMES
		if (mApp->mGameMode == GAMEMODE_CHALLENGE_BOMB_ALL_TOGETHER)
		{
			if (aZombieType == ZombieType::ZOMBIE_NORMAL) {
				aPickWeight = TodAnimateCurve(0, 10, mCurrentWave, aPickWeight, aPickWeight / 10, TodCurves::CURVE_LINEAR);

			}
			else if (aZombieType == ZombieType::ZOMBIE_PAIL) {
				aPickWeight = TodAnimateCurve(0, 10, mCurrentWave, aPickWeight, aPickWeight * 10, TodCurves::CURVE_LINEAR);

			}
			else if (aZombieType == ZombieType::ZOMBIE_GARGANTUAR) {
				aPickWeight = 0;
			}
		}
#endif

		// if (aPickWeight <= 0)	continue;

		aZombieWeightArray[aPickCount].mItem = aZombieType;
		aZombieWeightArray[aPickCount].mWeight = aPickWeight;
		aPickCount++;
	}

	if (aPickCount <= 0)	return ZombieType::ZOMBIE_INVALID;

	// 加权随机地取得一种可能的僵尸类型并返回
	return (ZombieType)TodPickFromWeightedArray<int>(aZombieWeightArray, aPickCount);
}

bool Board::IsZombieTypePoolOnly(ZombieType theZombieType)
{
	return (theZombieType == ZombieType::ZOMBIE_SNORKEL || theZombieType == ZombieType::ZOMBIE_DOLPHIN_RIDER);
}

bool Board::HasValidZombieRow(ZombieType theZombieType,int theWave)
{
	for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; ++aRow)
		if (RowCanHaveZombieType(aRow, theZombieType, theWave)) return true;
	return false;
}

bool Board::HasBalloonCounterForDifficulty()
{
	const bool aChooseSeeds = ChooseSeedsOnCurrentLevel();
	const auto aCanUseSeed = [this,aChooseSeeds](SeedType theSeed)
	{
		if (!aChooseSeeds)
		{
			// InitZombieWaves precedes packet initialization. The fixed Adventure
			// bank is the first N seed types, even with a larger unlocked catalog.
			return mApp->IsAdventureMode() && !HasConveyorBeltSeedBank() &&
				theSeed >= SEED_PEASHOOTER && int(theSeed) < max(GetNumSeedsInBank(), 1);
		}
		if (!mApp->SeedTypeAvailable(theSeed)) return false;
		auto* aChooser = mApp->mSeedChooserScreen;
		return !aChooser || aChooser->mBoard != this ||
			(!aChooser->SeedNotAllowedToPick(theSeed) && !aChooser->SeedNotAllowedDuringTrial(theSeed));
	};
	if (aCanUseSeed(SEED_CACTUS) || aCanUseSeed(SEED_BLOVER)) return true;
	if (!aCanUseSeed(SEED_CATTAIL) || !aCanUseSeed(SEED_LILYPAD) || GetNumSeedsInBank() < 2) return false;
	for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; ++aRow)
		if (mPlantRow[aRow] == PLANTROW_POOL) return true;
	return false;
}

//0x40DB20
bool Board::RowCanHaveZombieType(int theRow, ZombieType theZombieType, int theWave)
{
	if (!RowCanHaveZombies(theRow))
	{
		return false;
	}

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_RESODDED && mPlantRow[theRow] == PlantRowType::PLANTROW_DIRT && theWave < 5 && theWave != Zombie::ZOMBIE_WAVE_DEBUG)
	{
		return false;  // 无草皮之地关卡，无草皮的行在前 5 波不刷出僵尸
	}
	if (mPlantRow[theRow] == PlantRowType::PLANTROW_POOL && !Zombie::ZombieTypeCanGoInPool(theZombieType))
	{
		return false;  // 水路不会刷出不能进入泳池的僵尸
	}
	if (mPlantRow[theRow] == PlantRowType::PLANTROW_HIGH_GROUND && !Zombie::ZombieTypeCanGoOnHighGround(theZombieType))
	{
		return false;  // 高地不会刷出不能走上高地的僵尸
	}

	int aCurrentWave = theWave;
	/*if (mApp->IsLastStand() || mApp->IsSurvivalMode())
	{
		aCurrentWave += mChallenge->mSurvivalStage * GetNumWavesPerSurvivalStage();
	}*/
	// 非水路不能刷出水路僵尸；前 5 小波，水面仅刷出潜水僵尸或海豚骑士僵尸
	if (mPlantRow[theRow] == PlantRowType::PLANTROW_POOL)
	{
		if (aCurrentWave < 5 && theWave != Zombie::ZOMBIE_WAVE_DEBUG && !IsZombieTypePoolOnly(theZombieType))
		{
			return false;
		}
	}
	else if (IsZombieTypePoolOnly(theZombieType))
	{
		return false;
	}
	// 雪橇僵尸小队仅能在有冰道的行刷出
	if (theZombieType == ZOMBIE_BOBSLED && !mIceTimer[theRow])
	{
		return false;
	}
	// “自古一路无巨人”（生存模式除外）
	/*if (theRow == 0 && mApp->mGameMode == GAMEMODE_ADVENTURE) // !mApp->IsSurvivalMode()
	{
		if (theZombieType == ZombieType::ZOMBIE_GARGANTUAR || theZombieType == ZombieType::ZOMBIE_REDEYE_GARGANTUAR)
		{
			return false;
		}
	}*/
	// 非舞王僵尸或当前为泳池关卡，则可以刷出该僵尸
	if (theZombieType != ZombieType::ZOMBIE_DANCER || StageHasPool())
	{
		return true;
	}
	// 舞王僵尸在非泳池关卡中，为保证能召唤伴舞僵尸，仅在中间三行刷出
	return RowCanHaveZombies(theRow - 1) && RowCanHaveZombies(theRow + 1);
}

//0x40DC50
int Board::PickRowForNewZombie(ZombieType theZombieType, int theWave)
{
	// ====================================================================================================
	// ▲ 当存在正在寻找目标僵尸的钉耙，且僵尸可以出现在钉耙所在行时，优先出现在钉耙所在行
	// ====================================================================================================
	GridItem* aRake = GetRake();
	if (aRake && aRake->mGridItemState == GridItemState::GRIDITEM_STATE_RAKE_ATTRACTING && RowCanHaveZombieType(aRake->mGridY, theZombieType, theWave))
	{
		aRake->mGridItemState = GridItemState::GRIDITEM_STATE_RAKE_WAITING;
		TodUpdateSmoothArrayPick(mRowPickingArray, MAX_GRID_SIZE_Y, aRake->mGridY);
		return aRake->mGridY;
	}

	// ====================================================================================================
	// ▲ 遍历每一行，将所有能允许该僵尸出现的行及其对应权重写入挑选数组中
	// ====================================================================================================
	for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
	{
		// 如果本行不能出现目标僵尸，则将本行权重置零，并继续下一行
		if (!RowCanHaveZombieType(aRow, theZombieType, theWave))
		{
			mRowPickingArray[aRow].mWeight = 0;
		}
		// 保护传送门关卡中，每行的出怪概率受传送门位置影响
		else if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_PORTAL_COMBAT)
		{
			mRowPickingArray[aRow].mWeight = mChallenge->PortalCombatRowSpawnWeight(aRow);
		}
		// 隐形食脑者关卡中，前 3 波第六路不出怪
		else if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_INVISIGHOUL && theWave <= 3 && aRow == 5)
		{
			mRowPickingArray[aRow].mWeight = 0;
		}
		// 丢车保护
		else
		{
			int aWavesMowered = theWave - mWaveRowGotLawnMowered[aRow];
			if (mApp->IsContinuousChallenge() && theWave == mNumWaves - 1)
			{
				aWavesMowered = 100;
			}

			if (aWavesMowered <= 1)
			{
				mRowPickingArray[aRow].mWeight = 0.01f;
			}
			else if (aWavesMowered <= 2)
			{
				mRowPickingArray[aRow].mWeight = 0.5f;
			}
			else
			{
				mRowPickingArray[aRow].mWeight = 1.0f;
			}
		}
	}
	// Never normalize an empty set or let a zero-weight dirt lane win at RNG0.
	TodSmoothArray<int> aChoices[MAX_GRID_SIZE_Y];
	int aChoiceCount = 0;
	for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; ++aRow)
		if (mRowPickingArray[aRow].mWeight > 0.0f)
		{
			aChoices[aChoiceCount] = mRowPickingArray[aRow];
			aChoices[aChoiceCount++].mItem = aRow;
		}
	if (!aChoiceCount) return -1;
	const int aPickedRow = TodPickFromSmoothArray(aChoices, aChoiceCount);
	TodUpdateSmoothArrayPick(mRowPickingArray, MAX_GRID_SIZE_Y, aPickedRow);
	return aPickedRow;
}

//0x40DD90
bool Board::CanAddBobSled()
{
	for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
	{
		if (mIceTimer[aRow] > 0 && mIceMinX[aRow] < 700)
		{
			return true;
		}
	}
	return false;
}

//0x40DDC0
Zombie* Board::AddZombieInRow(ZombieType theZombieType, int theRow, int theFromWave, int theBungeeTargetCol)
{
	if (theRow < 0 || theRow >= MAX_GRID_SIZE_Y) return nullptr;
	if (mZombies.mSize >= mZombies.mMaxSize - 1)
	{
		TodTrace("Too many zombies!!");
		return nullptr;
	}

	// @Patoke: implemented
	if (theZombieType == ZombieType::ZOMBIE_YETI) {
		if (mApp->IsAdventureMode() && mLevel == 40 && theFromWave >= 0)
			ReportAchievement::GiveAchievement(mApp, AchievementId::Zombologist, true);
	}

	if (theZombieType == ZombieType::ZOMBIE_DIGGER) {
		mSpawnedDiggerZombie = true;
	}


	bool aVariant = !Rand(5);
	Zombie* aZombie = mZombies.DataArrayAlloc();
	aZombie->ZombieInitialize(theRow, theZombieType, aVariant, nullptr, theFromWave, theBungeeTargetCol);
	if (IsPvPMode() && theZombieType != ZombieType::ZOMBIE_BUNGEE)
	{
		// PvP placement chooses a lane, not an on-screen position.  Always enter
		// from beyond the right edge just like a regular wave zombie.
		aZombie->mPosX = BOARD_WIDTH + 120.0f + Rand(80);
		aZombie->mX = (int)aZombie->mPosX;
	}
	if (theZombieType == ZombieType::ZOMBIE_BOBSLED && aZombie->IsOnBoard() && !mApp->NetIsClient())
	{
		for (int _i = 0; _i < 3; _i++)
		{
			Zombie* aFollower = mZombies.DataArrayAlloc();
			aFollower->ZombieInitialize(theRow, ZombieType::ZOMBIE_BOBSLED, false, aZombie, theFromWave);
			if (mApp->NetIsHost())
			{
				aFollower->mNetId = NetAllocId();
			}
		}
	}

	// co-op endless: zombies get tougher over time
	if (mApp->IsCoopEndlessMode(mApp->mGameMode))
	{
		float aHealthScale = 1.0f + mChallenge->mSurvivalStage * 0.12f;
		aZombie->mBodyHealth = (int)(aZombie->mBodyHealth * aHealthScale);
		aZombie->mBodyMaxHealth = (int)(aZombie->mBodyMaxHealth * aHealthScale);
		aZombie->mHelmHealth = (int)(aZombie->mHelmHealth * aHealthScale);
		aZombie->mHelmMaxHealth = (int)(aZombie->mHelmMaxHealth * aHealthScale);
		aZombie->mFlyingHealth = (int)(aZombie->mFlyingHealth * aHealthScale);
		aZombie->mFlyingMaxHealth = (int)(aZombie->mFlyingMaxHealth * aHealthScale);
	}

	// co-op: id + spawn event
	if (mApp->NetActive())
	{
		if (mApp->NetIsHost())
		{
			aZombie->mNetId = NetAllocId();
			NetBuffer anEvent;
			anEvent.WriteU16(aZombie->mNetId);
			anEvent.WriteU8((uint8_t)theZombieType);
			anEvent.WriteU8((uint8_t)theRow);
			anEvent.WriteU8(aVariant ? 1 : 0);
			anEvent.WriteU8((uint8_t)max(0, theFromWave));
			anEvent.WriteF32(aZombie->mVelX);
			anEvent.WriteF32(aZombie->mPosX);
			mApp->mNetManager->SendBoardEvent(anEvent, BOARDEV_ZOMBIE_ADDED);
		}
	}

	return aZombie;
}

Zombie* Board::AddZombie(ZombieType theZombieType, int theFromWave)
{
	return AddZombieInRow(theZombieType, PickRowForNewZombie(theZombieType, theFromWave), theFromWave);
}

//0x40DEA0
void Board::RemoveAllZombies()
{
	Zombie* aZombie = nullptr;
	while (IterateZombies(aZombie))
	{
		if (!aZombie->IsDeadOrDying() && !aZombie->mMindControlled && aZombie->mZombieType != ZombieType::ZOMBIE_BOSS)
		{
			aZombie->DieNoLoot();
			//aZombie->TakeBodyDamage(aZombie->mBodyMaxHealth + aZombie->mHelmMaxHealth + aZombie->mShieldMaxHealth, 0U);
		}
	}
}

//0x40DF00
void Board::RemoveZombiesForRepick()
{
	Zombie* aZombie = nullptr;
	while (IterateZombies(aZombie))
	{
		if (!aZombie->IsDeadOrDying() && aZombie->mMindControlled && aZombie->mPosX > 720)
		{
			aZombie->DieNoLoot();
		}
	}
}

//0x40DF70
void Board::RemoveCutsceneZombies()
{
	Zombie* aZombie = nullptr;
	while (IterateZombies(aZombie))
	{
		if (aZombie->mFromWave == Zombie::ZOMBIE_WAVE_CUTSCENE)
		{
			aZombie->DieNoLoot();
		}
	}
}

//0x40DFC0
bool Board::IsIceAt(int theGridX, int theGridY)
{
	TOD_ASSERT(theGridY >= 0 && theGridY < MAX_GRID_SIZE_Y);
	if (mIceTimer[theGridY] == 0 || mIceMinX[theGridY] > 750)
		return false;

	return theGridX >= PixelToGridXKeepOnBoard(mIceMinX[theGridY] + 12, 0);
}

//0x40E020
PlantingReason Board::CanPlantAt(int theGridX, int theGridY, SeedType theSeedType)
{
	// 目标位置不在场地内，则返回“不能种在那里”
	if (!IsValidGridCell(theGridX, theGridY))
	{
		return PlantingReason::PLANTING_NOT_HERE;
	}

	// 从关卡玩法上，判断能否种植
	PlantingReason aReason = mChallenge->CanPlantAt(theGridX, theGridY, theSeedType);

	if (aReason != PlantingReason::PLANTING_OK || Challenge::IsZombieSeedType(theSeedType))
	{
		return aReason;
	}

	PlantsOnLawn aPlantOnLawn;
	GetPlantsOnLawn(theGridX, theGridY, &aPlantOnLawn);

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
	{
		if (aPlantOnLawn.mUnderPlant || aPlantOnLawn.mPumpkinPlant || aPlantOnLawn.mFlyingPlant || aPlantOnLawn.mNormalPlant)
		{
			return PlantingReason::PLANTING_NOT_HERE;
		}
		if (mApp->mZenGarden->mGardenType == GARDEN_AQUARIUM && !Plant::IsAquatic(theSeedType))
		{
			return PlantingReason::PLANTING_NOT_ON_WATER;
		}

		return PlantingReason::PLANTING_OK;
	}

	// 墓碑吞噬者只能种植在墓碑上
	bool aHasGrave = GetGraveStoneAt(theGridX, theGridY);
	if (theSeedType == SeedType::SEED_GRAVEBUSTER)
	{
		if (aPlantOnLawn.mNormalPlant)
		{
			return PlantingReason::PLANTING_NOT_HERE;
		}

		return aHasGrave ? PlantingReason::PLANTING_OK : PlantingReason::PLANTING_ONLY_ON_GRAVES;
	}
	if (theSeedType == SeedType::SEED_INSTANT_COFFEE)
	{
		if (aPlantOnLawn.mFlyingPlant && aPlantOnLawn.mFlyingPlant->mSeedType != SeedType::SEED_INSTANT_COFFEE)
		{
			return PlantingReason::PLANTING_NOT_HERE;
		}

		if (!aPlantOnLawn.mNormalPlant || !aPlantOnLawn.mNormalPlant->mIsAsleep || aPlantOnLawn.mNormalPlant->mWakeUpCounter > 0 ||
			aPlantOnLawn.mNormalPlant->mOnBungeeState == PlantOnBungeeState::GETTING_GRABBED_BY_BUNGEE)
		{
			return PlantingReason::PLANTING_NEEDS_SLEEPING;
		}

		return PlantingReason::PLANTING_OK;
	}
	// 非墓碑吞噬者且非飞行植物，则不能种在墓碑上
	if (aHasGrave)
	{
		return Plant::IsFlying(theSeedType) ? PlantingReason::PLANTING_OK : PlantingReason::PLANTING_NOT_ON_GRAVE;
	}
	
	Plant* aUnderPlant = aPlantOnLawn.mUnderPlant;
	bool aHasLilypad, aHasFlowerPot;
	if (!aUnderPlant || aUnderPlant->mOnBungeeState == PlantOnBungeeState::GETTING_GRABBED_BY_BUNGEE)
	{
		aHasLilypad = false;
		aHasFlowerPot = false;
	}
	else
	{
		aHasLilypad = aUnderPlant->mSeedType == SeedType::SEED_LILYPAD;
		aHasFlowerPot = aUnderPlant->mSeedType == SeedType::SEED_FLOWERPOT;
	}
	// 部分情况下的格子中不能种植植物
	if (GetCraterAt(theGridX, theGridY))
	{
		return PlantingReason::PLANTING_NOT_ON_CRATER;
	}
	if (GetScaryPotAt(theGridX, theGridY) || IsIceAt(theGridX, theGridY))
	{
		return PlantingReason::PLANTING_NOT_HERE;
	}
	GridSquareType aGridSquare = GetGridSquareTypeAt(theGridX, theGridY);
	if (aGridSquare == GridSquareType::GRIDSQUARE_DIRT || aGridSquare == GridSquareType::GRIDSQUARE_NONE)
	{
		return PlantingReason::PLANTING_NOT_HERE;
	}
	// 水生植物只能种在水上
	Plant* aNormalPlant = aPlantOnLawn.mNormalPlant;
	if (theSeedType == SeedType::SEED_LILYPAD || theSeedType == SeedType::SEED_TANGLEKELP || theSeedType == SeedType::SEED_SEASHROOM)
	{
		if (!IsPoolSquare(theGridX, theGridY))
		{
			return PlantingReason::PLANTING_ONLY_IN_POOL;
		}

		return (aNormalPlant || aUnderPlant) ? PlantingReason::PLANTING_NOT_HERE : PlantingReason::PLANTING_OK;
	}
	if (Plant::IsFlying(theSeedType))
	{
		return aPlantOnLawn.mFlyingPlant ? PlantingReason::PLANTING_NOT_HERE : PlantingReason::PLANTING_OK;
	}
	// 地刺/地刺王只能种在坚固的地面
	if (theSeedType == SeedType::SEED_SPIKEWEED || theSeedType == SeedType::SEED_SPIKEROCK 
#ifdef _HAS_BLOOM_AND_DOOM_CONTENTS
		|| theSeedType == SeedType::SEED_YAMPOLINE
#endif
		)
	{
		if (aGridSquare == GridSquareType::GRIDSQUARE_POOL || StageHasRoof() || aUnderPlant)
		{
			return PlantingReason::PLANTING_NEEDS_GROUND;
		}
	}
	// 非水生植物不能种在水面上（南瓜头可以种在香蒲上）
	Plant* aPumpkinPlant = aPlantOnLawn.mPumpkinPlant;
	if (aGridSquare == GridSquareType::GRIDSQUARE_POOL && !aHasLilypad && theSeedType != SeedType::SEED_CATTAIL)
	{
		if (!aNormalPlant || aNormalPlant->mSeedType != SeedType::SEED_CATTAIL || theSeedType != SeedType::SEED_PUMPKINSHELL)
		{
			return PlantingReason::PLANTING_NOT_ON_WATER;
		}
	}
	// 花盆的种植条件
	if (theSeedType == SeedType::SEED_FLOWERPOT)
	{
		return (aNormalPlant || aUnderPlant || aPumpkinPlant) ? PlantingReason::PLANTING_NOT_HERE : PlantingReason::PLANTING_OK;
	}
	// 屋顶种植需要花盆
	if (StageHasRoof() && !aHasFlowerPot)
	{
		return PlantingReason::PLANTING_NEEDS_POT;
	}
	// 南瓜头的种植条件
	bool aAidPurchased = mApp->mPlayerInfo->mPurchases[StoreItem::STORE_ITEM_FIRSTAID] > 0
#ifdef _DS_MINIGAMES
		&& mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE
#endif
		;
	if (theSeedType == SeedType::SEED_PUMPKINSHELL)
	{
		// 不可种植在玉米加农炮上
		if (aNormalPlant && aNormalPlant->mSeedType == SeedType::SEED_COBCANNON)
		{
			return PlantingReason::PLANTING_NOT_HERE;
		}
		// 无南瓜头时，可以种植南瓜头
		if (!aPumpkinPlant)
		{
			return PlantingReason::PLANTING_OK;
		}
		// 南瓜头的坚果包扎术
		if (aAidPurchased && aPumpkinPlant->mPlantHealth < aPumpkinPlant->mPlantMaxHealth * 2 / 3 &&
			aPumpkinPlant->mSeedType == SeedType::SEED_PUMPKINSHELL && aPumpkinPlant->mOnBungeeState != PlantOnBungeeState::GETTING_GRABBED_BY_BUNGEE)
		{
			return PlantingReason::PLANTING_OK;
		}

		return PlantingReason::PLANTING_NOT_HERE;
	}
	// 土豆地雷只能种在陆地上
	if (aHasLilypad && theSeedType == SeedType::SEED_POTATOMINE)
	{
		return PlantingReason::PLANTING_ONLY_ON_GROUND;
	}

	if (aUnderPlant)
	{
		// 香蒲对底端植物的紫卡升级
		if (theSeedType == SeedType::SEED_CATTAIL)
		{
			if (aNormalPlant)
			{
				return PlantingReason::PLANTING_NOT_HERE;
			}
			if (aUnderPlant->IsUpgradableTo(theSeedType) && aUnderPlant->mOnBungeeState != PlantOnBungeeState::GETTING_GRABBED_BY_BUNGEE)
			{
				return PlantingReason::PLANTING_OK;
			}
			if (Plant::IsUpgrade(theSeedType))
			{
				return PlantingReason::PLANTING_NEEDS_UPGRADE;
			}
		}
		else
		{
			// 模仿中的模仿者不可作为花盆或睡莲
			if (aUnderPlant->mSeedType == SeedType::SEED_IMITATER)
			{
				return PlantingReason::PLANTING_NOT_HERE;
			}
		}
	}

	// 一般紫卡植物的更迭判断
	if (aNormalPlant)
	{
		// 紫卡植物的升级
		if (aNormalPlant->IsUpgradableTo(theSeedType) && aNormalPlant->mOnBungeeState != PlantOnBungeeState::GETTING_GRABBED_BY_BUNGEE)
		{
			return PlantingReason::PLANTING_OK;
		}
		if (Plant::IsUpgrade(theSeedType))
		{
			return PlantingReason::PLANTING_NEEDS_UPGRADE;
		}

		// 坚果包扎术
		if ((theSeedType == SeedType::SEED_WALLNUT || theSeedType == SeedType::SEED_TALLNUT) && aAidPurchased)
		{
			if (aNormalPlant->mPlantHealth < aNormalPlant->mPlantMaxHealth * 2 / 3 &&
				aNormalPlant->mSeedType == theSeedType && aNormalPlant->mOnBungeeState != PlantOnBungeeState::GETTING_GRABBED_BY_BUNGEE)
			{
				return PlantingReason::PLANTING_OK;
			}
		}

		return PlantingReason::PLANTING_NOT_HERE;
	}

	// 免费种植模式下紫卡的额外判断
	if (!mApp->mEasyPlantingCheat && Plant::IsUpgrade(theSeedType))
	{
		return PlantingReason::PLANTING_NEEDS_UPGRADE;
	}
	if (theSeedType == SeedType::SEED_COBCANNON && !IsValidCobCannonSpot(theGridX, theGridY))
	{
		return PlantingReason::PLANTING_NEEDS_UPGRADE;
	}
	else if (theSeedType == SeedType::SEED_CATTAIL && aGridSquare != GridSquareType::GRIDSQUARE_POOL)
	{
		return PlantingReason::PLANTING_NOT_HERE;
	}

	return PlantingReason::PLANTING_OK;
}

//0x40E520
void Board::UpdateCursor()
{
	if (mApp->IsScreenSaver() || mWidgetManager == NULL|| mWidgetManager->mOverWidget == NULL
#ifdef _REPLANTED_SPEED_CONTROL
		|| mSlowdownButton->mIsOver || mPauseButton->mIsOver || mSpeedupButton->mIsOver
#endif
		)return;

	int aMouseX = mApp->mWidgetManager->mLastMouseX - mX - mApp->mDDInterface->mWideScreenOffsetX;
	int aMouseY = mApp->mWidgetManager->mLastMouseY - mY - mApp->mDDInterface->mWideScreenOffsetY;
	bool aShowFinger = false;
	bool aShowDrag = false;
	bool aHideCursor = false;

	if (mApp->mSeedChooserScreen && mApp->mSeedChooserScreen->Contains(aMouseX + mX, aMouseY + mY))
		return;

	if (mApp->GetDialogCount() > 0)
		return;

	if ((mPaused || mBoardFadeOutCounter >= 0 || mTimeStopCounter > 0 || 
		mApp->mGameScene != SCENE_PLAYING) && mWidgetManager->mOverWidget != NULL)
	{
		mApp->SetCursor(Sexy::CURSOR_POINTER);
		return;
	}

	HitResult aHitResult;
	MouseHitTest(aMouseX, aMouseY, &aHitResult);
	switch (aHitResult.mObjectType)
	{
	case GameObjectType::OBJECT_TYPE_MENU_BUTTON:
	case GameObjectType::OBJECT_TYPE_STORE_BUTTON:
	case GameObjectType::OBJECT_TYPE_SHOVEL:
	case GameObjectType::OBJECT_TYPE_WATERING_CAN:
	case GameObjectType::OBJECT_TYPE_FERTILIZER:
	case GameObjectType::OBJECT_TYPE_BUG_SPRAY:
	case GameObjectType::OBJECT_TYPE_PHONOGRAPH:
	case GameObjectType::OBJECT_TYPE_CHOCOLATE:
	case GameObjectType::OBJECT_TYPE_GLOVE:
	case GameObjectType::OBJECT_TYPE_MONEY_SIGN:
	case GameObjectType::OBJECT_TYPE_NEXT_GARDEN:
	case GameObjectType::OBJECT_TYPE_WHEELBARROW:
	case GameObjectType::OBJECT_TYPE_SLOT_MACHINE_HANDLE:
	case GameObjectType::OBJECT_TYPE_TREE_FOOD:
	case GameObjectType::OBJECT_TYPE_STINKY:
	case GameObjectType::OBJECT_TYPE_TREE_OF_WISDOM:
	case GameObjectType::OBJECT_TYPE_COIN:
	case GameObjectType::OBJECT_TYPE_PROJECTILE:
	{
		if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_GLOVE 
#ifdef _DS_MINIGAMES
			&& mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE && aHitResult.mObjectType != GameObjectType::OBJECT_TYPE_COIN
#endif
			)
			aShowFinger = false;
		else
			aShowFinger = true;

		break;
	}

	case GameObjectType::OBJECT_TYPE_SEEDPACKET:
		aShowFinger = ((SeedPacket*)aHitResult.mObject)->CanPickUp();
		break;

	case GameObjectType::OBJECT_TYPE_SCARY_POT:
		if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_NORMAL)
		{
			aShowFinger = true;
		}
		else if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_HAMMER)
		{
			aHideCursor = true;
		}
		break;

	case GameObjectType::OBJECT_TYPE_PLANT:
		if ((mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST) && !HasLevelAwardDropped())
		{
			aShowFinger = true;
		}
		if (((Plant*)aHitResult.mObject)->mState == PlantState::STATE_COBCANNON_READY)
		{
			aShowFinger = true;
		}
#ifdef _DS_MINIGAMES
		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE)
		{
			aHideCursor = true;
		}
#endif
		break;

	default:
		if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_HAMMER)
		{
			aHideCursor = true;
		}
#ifdef _DS_MINIGAMES
		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE && mCursorObject->mCursorType == CursorType::CURSOR_TYPE_GLOVE)
		{
			aHideCursor = true;
		}
#endif
#ifdef _MOBILE_MINIGAMES
		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BUTTERED_POPCORN && mCursorObject->mCursorType == CursorType::CURSOR_TYPE_BUTTER)
		{
			aHideCursor = true;
		}
#endif
		break;
	}

	if (mChallenge->mBeghouledMouseCapture || aShowDrag)
	{
		mApp->SetCursor(Sexy::CURSOR_DRAGGING);
	}
	else if (aShowFinger)
	{
		mApp->SetCursor(Sexy::CURSOR_HAND);
	}
	else if (aHideCursor)
	{
		mApp->SetCursor(Sexy::CURSOR_NONE);
	}
	else
	{
		mApp->SetCursor(Sexy::CURSOR_POINTER);
	}
}

//0x40E760
void Board::MouseMove(int x, int y)
{
	if (mApp->mFusionRuntime) { mApp->mFusionRuntime->OnMouseMove(x + mX, y + mY); return; }
	Widget::MouseMove(x, y);
	mChallenge->MouseMove(x, y);
}

//0x40E760
void Board::MouseDrag(int x, int y)
{
    if(LawnFusion::HandleNativeSourcePaintingDrag210_41(this,x,y,false))return;
	if (mApp->mFusionRuntime) { mApp->mFusionRuntime->OnMouseMove(x + mX, y + mY); return; }
	Widget::MouseDrag(x, y);
	mChallenge->MouseMove(x, y);
}

//0x40E780
Zombie* Board::ZombieHitTest(int theMouseX, int theMouseY)
{
	Zombie* aZombie = nullptr;
	Zombie* aRecord = nullptr;
	while (IterateZombies(aZombie))
	{
		// 排除已死亡的僵尸
		if (aZombie->mDead || aZombie->IsDeadOrDying())
			continue;

		// 排除关卡引入阶段及选卡界面的植物僵尸
		if (mApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO && Zombie::IsZombotany(aZombie->mZombieType))
			continue;

		// 范围判定
		if (aZombie->GetZombieRect().Contains(theMouseX, theMouseY))
		{
			if (aRecord == nullptr || aZombie->mY > aRecord->mY)
			{
				aRecord = aZombie;
			}
		}
	}

	return aRecord;
}

//0x40E880
bool Board::IsPlantInGoldWateringCanRange(int theMouseX, int theMouseY, Plant* thePlant)
{
	/*
	Rect aRect = Rect(theMouseX - 70, theMouseY - 80, 160, 160);
	if (GetTopPlantAt(thePlant->mPlantCol, thePlant->mRow, PlantPriority::TOPPLANT_ZEN_TOOL_ORDER) == thePlant)
	{
		return aRect.Contains(thePlant->mX + 40, thePlant->mY + 40);
	}
	return false;
	*/

	int aMinX = theMouseX - 70;
	int aMaxX = theMouseX + 90;
	int aMinY = theMouseY - 80;
	int aMaxY = theMouseY + 80;

	if (GetTopPlantAt(thePlant->mPlantCol, thePlant->mRow, PlantPriority::TOPPLANT_ZEN_TOOL_ORDER) == thePlant)
	{
		return thePlant->mX + 40 >= aMinX && thePlant->mX + 40 < aMaxX && thePlant->mY + 40 >= aMinY && thePlant->mY + 40 < aMaxY;
	}
	return false;
}

//0x40E940
void Board::HighlightPlantsForMouse(int theMouseX, int theMouseY)
{
	if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_WATERING_CAN && mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_GOLD_WATERINGCAN])
	{
		Plant* aPlant = nullptr;
		while (IteratePlants(aPlant))
		{
			if (IsPlantInGoldWateringCanRange(theMouseX, theMouseY, aPlant))
			{
				aPlant->mHighlighted = true;
				Plant* aFlowerPot = GetTopPlantAt(aPlant->mPlantCol, aPlant->mRow, PlantPriority::TOPPLANT_ONLY_UNDER_PLANT);
				if (aFlowerPot)
				{
					aFlowerPot->mHighlighted = true;
				}
			}
		}
	}
#ifdef _DS_MINIGAMES
	else if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE)
	{
		Plant* aPlant = SpecialPlantHitTest(theMouseX, theMouseY);
		if (aPlant)
			aPlant->mHighlighted = true;
	}
#endif
	else
	{
		Plant* aPlant = ToolHitTest(theMouseX, theMouseY);
		if (aPlant)
		{
			aPlant->mHighlighted = true;
			if (LawnFusion::IsNativeFusionBoard(this) && mCursorObject->mCursorType == CURSOR_TYPE_MONEY_SIGN)
			{
				const int slot = mApp->mNetManager && mApp->mNetManager->IsActive() ? mApp->mNetManager->GetMySlot() : 0;
				aPlant->mHighlighted = LawnFusion::IsNativeMoneyTargetApplicable(aPlant,slot);
			}
			if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
			{
				Plant* aFlowerPot = GetTopPlantAt(aPlant->mPlantCol, aPlant->mRow, PlantPriority::TOPPLANT_ONLY_UNDER_PLANT);
				if (aFlowerPot)
				{
					aFlowerPot->mHighlighted = true;
				}
			}
		}
	}
}

//0x40EAB0
void Board::UpdateMousePosition()
{
	UpdateCursor();
	UpdateToolTip();
	Plant* aPlant = nullptr;
	while (IteratePlants(aPlant))
	{
		aPlant->mHighlighted = false;
	}

	SeedType aCursorSeedType = GetSeedTypeInCursor();
	int aMouseX = mApp->mWidgetManager->mLastMouseX - mX - mApp->mDDInterface->mWideScreenOffsetX;
	int aMouseY = mApp->mWidgetManager->mLastMouseY - mY - mApp->mDDInterface->mWideScreenOffsetY;

	// 破罐者关卡中，检测并高亮鼠标悬浮的罐子
	if (mApp->IsScaryPotterLevel())
	{
		GridItem* aGridItem = nullptr;
		while (IterateGridItems(aGridItem))
		{
			if (aGridItem->mGridItemType == GridItemType::GRIDITEM_SCARY_POT)
			{
				aGridItem->mHighlighted = false;
			}
		}

		HitResult aHitResult;
		MouseHitTest(aMouseX, aMouseY, &aHitResult);
		if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_SCARY_POT)
		{
			GridItem* aScaryPot = (GridItem*)aHitResult.mObject;
			aScaryPot->mHighlighted = true;
			return;
		}
	}

	// 禅境花园，设定蜗牛的高亮与否
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
	{
		GridItem* aStinky = mApp->mZenGarden->GetStinky();
		if (aStinky)
		{
			HitResult aHitResult;
			MouseHitTest(aMouseX, aMouseY, &aHitResult);
			aStinky->mHighlighted = aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_STINKY;
		}
	}

	// 手持铲子或花园工具时，令作用的植物高亮
	if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_SHOVEL || 
		mCursorObject->mCursorType == CursorType::CURSOR_TYPE_WATERING_CAN || 
		mCursorObject->mCursorType == CursorType::CURSOR_TYPE_FERTILIZER ||
		mCursorObject->mCursorType == CursorType::CURSOR_TYPE_BUG_SPRAY || 
		mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PHONOGRAPH || 
		mCursorObject->mCursorType == CursorType::CURSOR_TYPE_CHOCOLATE ||
		mCursorObject->mCursorType == CursorType::CURSOR_TYPE_GLOVE || 
		mCursorObject->mCursorType == CursorType::CURSOR_TYPE_MONEY_SIGN ||
		(mCursorObject->mCursorType == CursorType::CURSOR_TYPE_WHEEELBARROW && !mApp->mZenGarden->GetPottedPlantInWheelbarrow()))
	{
		HighlightPlantsForMouse(aMouseX, aMouseY);
		return;
	}

	const int aLastMouseX = mApp->mWidgetManager->mLastMouseX - mApp->mDDInterface->mWideScreenOffsetX;
	const int aLastMouseY = mApp->mWidgetManager->mLastMouseY - mApp->mDDInterface->mWideScreenOffsetY;

	// 咖啡豆及坚果包扎术
	if (aCursorSeedType == SeedType::SEED_INSTANT_COFFEE)
	{
		int aGridX = PlantingPixelToGridX(aLastMouseX, aLastMouseY, aCursorSeedType);
		int aGridY = PlantingPixelToGridY(aLastMouseX, aLastMouseY, aCursorSeedType);

		Plant* aPlant = GetTopPlantAt(aGridX, aGridY, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION);
		if (aPlant && aPlant->mIsAsleep && CanPlantAt(aGridX, aGridY, SeedType::SEED_INSTANT_COFFEE) == PlantingReason::PLANTING_OK)
		{
			aPlant->mHighlighted = true;
		}
	}
	else if (aCursorSeedType == SeedType::SEED_WALLNUT || aCursorSeedType == SeedType::SEED_TALLNUT)
	{
		int aGridX = PlantingPixelToGridX(aLastMouseX, aLastMouseY, aCursorSeedType);
		int aGridY = PlantingPixelToGridY(aLastMouseX, aLastMouseY, aCursorSeedType);

		Plant* aPlant = GetTopPlantAt(aGridX, aGridY, PlantPriority::TOPPLANT_ONLY_PUMPKIN);
		if (aPlant && aPlant->mSeedType == aCursorSeedType && CanPlantAt(aGridX, aGridY, aCursorSeedType) == PlantingReason::PLANTING_OK)
		{
			aPlant->mHighlighted = true;
		}
	}
	else if (aCursorSeedType == SeedType::SEED_PUMPKINSHELL)
	{
		int aGridX = PlantingPixelToGridX(aLastMouseX, aLastMouseY, aCursorSeedType);
		int aGridY = PlantingPixelToGridY(aLastMouseX, aLastMouseY, aCursorSeedType);

		Plant* aPlant = GetTopPlantAt(aGridX, aGridY, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION);
		if (aPlant && aPlant->mSeedType == SeedType::SEED_PUMPKINSHELL && CanPlantAt(aGridX, aGridY, SeedType::SEED_PUMPKINSHELL) == PlantingReason::PLANTING_OK)
		{
			aPlant->mHighlighted = true;
		}
	}
}

//0x40EF00
void Board::UpdateToolTip()
{
	if (mApp->IsScreenSaver() || !mApp->mWidgetManager->mMouseIn || !mApp->mActive || mTimeStopCounter > 0 || mApp->GetDialogCount() > 0 || 
#ifdef DO_FIX_BUGS
		mApp->mGameScene != GameScenes::SCENE_PLAYING && !mCutScene->mSeedChoosing
#else
		mApp->mGameScene == GameScenes::SCENE_ZOMBIES_WON
#endif
		)
	{
		mToolTip->mVisible = false;
		return;
	}

	int aMouseX = mWidgetManager->mLastMouseX - mX - mApp->mDDInterface->mWideScreenOffsetX;
	int aMouseY = mWidgetManager->mLastMouseY - mY - mApp->mDDInterface->mWideScreenOffsetY;

	if (mApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO)
	{
		if (!mCutScene->mSeedChoosing)
		{
			mToolTip->mVisible = false;
			return;
		}

		if (mSeedBank->ContainsPoint(mWidgetManager->mLastMouseX, mWidgetManager->mLastMouseY) ||
			mApp->mSeedChooserScreen->mAlmanacButton->IsMouseOver() ||
			mApp->mSeedChooserScreen->mStoreButton->IsMouseOver() ||
			mApp->mSeedChooserScreen->mImitaterButton->IsMouseOver())
		{
			mToolTip->mVisible = false;
			return;
		}

		Zombie* aZombie = ZombieHitTest(aMouseX, aMouseY);
		if (aZombie == nullptr || aZombie->mFromWave != Zombie::ZOMBIE_WAVE_CUTSCENE)
		{
			mToolTip->mVisible = false;
			return;
		}

		SexyString aZombieName = StrFormat(_S("[%s]"), GetZombieDefinition(aZombie->mZombieType).mZombieName);
		mToolTip->SetTitle(aZombieName);
		if (mApp->CanShowAlmanac() && aZombie->mZombieType <= ZombieType::ZOMBIE_BOSS)
		{
			mToolTip->SetLabel(_S("[CLICK_TO_VIEW]"));
		}
		else
		{
			mToolTip->SetLabel(_S(""));
		}
		mToolTip->SetWarningText(_S(""));

		Rect aRect = aZombie->GetZombieRect();
		mToolTip->mX = aRect.mWidth / 2 + aRect.mX + 5;
		mToolTip->mY = aRect.mHeight + aRect.mY - 10;
		if (aZombie->mZombieType == ZombieType::ZOMBIE_BUNGEE)
		{
			mToolTip->mY = aZombie->mY;
		}

		mToolTip->mVisible = true;
		mToolTip->mCenter = true;

		mToolTip->mMinLeft = IMAGE_SEEDCHOOSER_BACKGROUND->GetWidth();
		if (mApp->mSeedChooserScreen->mAlmanacButton->mBtnNoDraw && mApp->mSeedChooserScreen->mStoreButton->mBtnNoDraw)
		{
			mToolTip->mMaxBottom = 600 + mApp->mDDInterface->mWideScreenOffsetY;
		}
		else
		{
			mToolTip->mMaxBottom = 570 + mApp->mDDInterface->mWideScreenOffsetY;
		}
		if (!mApp->mSeedChooserScreen->mImitaterButton->mBtnNoDraw)
		{
			mToolTip->CalculateSize();
			if (mX + mToolTip->mX - mToolTip->mWidth / 2 < 524)
			{
				mToolTip->mMaxBottom = 503 + mApp->mDDInterface->mWideScreenOffsetY;
			}
		}

		return;
	}

	if (!CanInteractWithBoardButtons())
	{
		mToolTip->mVisible = false;
		return;
	}

	mToolTip->mMinLeft = 0;
	mToolTip->mMaxBottom = BOARD_HEIGHT;
	mToolTip->SetTitle(_S(""));
	mToolTip->SetLabel(_S(""));
	mToolTip->SetWarningText(_S(""));
	mToolTip->mCenter = false;
	if (mChallenge->UpdateToolTip(aMouseX, aMouseY))
	{
		return;
	}

	HitResult aHitResult;
	MouseHitTest(aMouseX, aMouseY, &aHitResult);

	if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_SHOVEL)
	{
		mToolTip->SetLabel(_S("[SHOVEL_TOOLTIP]"));
		Rect aShovelButtonRect = GetShovelButtonRect();
		mToolTip->mX = aShovelButtonRect.mX + 35;
		mToolTip->mY = aShovelButtonRect.mY + 72;
		mToolTip->mCenter = true;
		mToolTip->mVisible = true;
		return;
	}

	if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_NEXT_GARDEN)
	{
		mToolTip->SetLabel(_S("[NEXT_GARDEN_TOOLTIP]"));
		Rect aButtonRect = GetShovelButtonRect();
		mToolTip->mX = 599;
		mToolTip->mY = aButtonRect.mY + 52;
		mToolTip->mCenter = true;
		mToolTip->mVisible = true;
		return;
	}

	if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_WATERING_CAN ||
		aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_FERTILIZER ||
		aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_BUG_SPRAY ||
		aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_PHONOGRAPH ||
		aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_CHOCOLATE ||
		aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_GLOVE ||
		aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_MONEY_SIGN ||
		aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_WHEELBARROW ||
		aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_TREE_FOOD)
	{
		if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_WATERING_CAN)
		{
			mToolTip->SetLabel(_S("[WATERING_CAN_TOOLTIP]"));
		}
		else if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_FERTILIZER)
		{
			mToolTip->SetLabel(_S("[FERTILIZER_TOOLTIP]"));
		}
		else if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_BUG_SPRAY)
		{
			mToolTip->SetLabel(_S("[BUG_SPRAY_TOOLTIP]"));
		}
		else if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_PHONOGRAPH)
		{
			mToolTip->SetLabel(_S("[PHONOGRAPH_TOOLTIP]"));
		}
		else if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_CHOCOLATE)
		{
			mToolTip->SetLabel(_S("[CHOCOLATE_TOOLTIP]"));
		}
		else if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_GLOVE)
		{
			mToolTip->SetLabel(_S("[GLOVE_TOOLTIP]"));
		}
		else if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_MONEY_SIGN)
		{
			mToolTip->SetLabel(LawnFusion::IsNativeFusionBoard(this)?LawnModText::Text("fusion.money_tooltip"):_S("[MONEY_SIGN_TOOLTIP]"));
		}
		else if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_WHEELBARROW)
		{
			mToolTip->SetLabel(_S("[WHEELBARROW_TOOLTIP]"));
		}
		else if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_TREE_FOOD)
		{
			mToolTip->SetLabel(_S("[TREE_FERTILIZER_TOOLTIP]"));
		}

		Rect aButtonRect = GetShovelButtonRect();
		GetZenButtonRect(aHitResult.mObjectType, aButtonRect);
		this->mToolTip->mX = aButtonRect.mX + 35;
		this->mToolTip->mY = aButtonRect.mY + 72;
		this->mToolTip->mCenter = true;
		this->mToolTip->mVisible = true;
		return;
	}

	if (aHitResult.mObjectType != GameObjectType::OBJECT_TYPE_SEEDPACKET)
	{
		mToolTip->mVisible = false;
		return;
	}

	SeedPacket* aSeedPacket = (SeedPacket*)aHitResult.mObject;
	if (aSeedPacket->IsMysteryPending())
	{
		mToolTip->mVisible = false;
		return;
	}
	SeedType aUseSeedType = aSeedPacket->mPacketType;
	if (aSeedPacket->mPacketType == SeedType::SEED_IMITATER && aSeedPacket->mImitaterType != SeedType::SEED_NONE)
	{
		aUseSeedType = aSeedPacket->mImitaterType;
	}

	if (gLawnApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED || gLawnApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST)
	{
		if (aUseSeedType == SeedType::SEED_REPEATER)
		{
			mToolTip->SetLabel(_S("[BEGHOULED_REPEATER_UPGRADE_TOOLTIP]"));
		}
		else if (aUseSeedType == SeedType::SEED_FUMESHROOM)
		{
			mToolTip->SetLabel(_S("[BEGHOULED_FUMESHROOM_UPGRADE_TOOLTIP]"));
		}
		else if (aUseSeedType == SeedType::SEED_TALLNUT)
		{
			mToolTip->SetLabel(_S("[BEGHOULED_TALLNUT_UPGRADE_TOOLTIP]"));
		}
		else if (aUseSeedType == SeedType::SEED_BEGHOULED_BUTTON_SHUFFLE)
		{
			mToolTip->SetLabel(_S("[BEGHOULED_SHUFFLE_TOOLTIP]"));
		}
		else if (aUseSeedType == SeedType::SEED_BEGHOULED_BUTTON_CRATER)
		{
			mToolTip->SetLabel(_S("[BEGHOULED_CRATER_TOOLTIP]"));
		}
	}
	else if (aUseSeedType == SeedType::SEED_SLOT_MACHINE_SUN)
	{
		mToolTip->SetLabel(_S("[SLOT_MACHINE_SUN_TOOLTIP]"));
	}
	else if (aUseSeedType == SeedType::SEED_SLOT_MACHINE_DIAMOND)
	{
		mToolTip->SetLabel(_S("[SLOT_MACHINE_DIAMOND_TOOLTIP]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBIQUARIUM_SNORKLE)
	{
		mToolTip->SetLabel(_S("[ZOMBIQUARIUM_SNORKEL_TOOLTIP]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBIQUARIUM_TROPHY)
	{
		mToolTip->SetLabel(_S("[ZOMBIQUARIUM_TROPHY_TOOLTIP]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBIE_NORMAL)
	{
		mToolTip->SetLabel(_S("[ZOMBIE]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBIE_TRAFFIC_CONE)
	{
		mToolTip->SetLabel(_S("[CONEHEAD_ZOMBIE]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBIE_POLEVAULTER)
	{
		mToolTip->SetLabel(_S("[POLE_VAULTING_ZOMBIE]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBIE_PAIL)
	{
		mToolTip->SetLabel(_S("[BUCKETHEAD_ZOMBIE]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBIE_LADDER)
	{
		mToolTip->SetLabel(_S("[LADDER_ZOMBIE]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBIE_DIGGER)
	{
		mToolTip->SetLabel(_S("[DIGGER_ZOMBIE]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBIE_BUNGEE)
	{
		mToolTip->SetLabel(_S("[BUNGEE_ZOMBIE]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBIE_FOOTBALL)
	{
		mToolTip->SetLabel(_S("[FOOTBALL_ZOMBIE]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBIE_BALLOON)
	{
		mToolTip->SetLabel(_S("[BALLOON_ZOMBIE]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBIE_SCREEN_DOOR)
	{
		mToolTip->SetLabel(_S("[SCREEN_DOOR_ZOMBIE]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBIE_NEWSPAPER)
	{
		mToolTip->SetLabel(_S("[NEWSPAPER_ZOMBIE]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBONI)
	{
		mToolTip->SetLabel(_S("[ZOMBONI]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBIE_POGO)
	{
		mToolTip->SetLabel(_S("[POGO_ZOMBIE]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBIE_DANCER)
	{
		mToolTip->SetLabel(_S("[DANCING_ZOMBIE]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBIE_GARGANTUAR)
	{
		mToolTip->SetLabel(_S("[GARGANTUAR]"));
	}
	else if (aUseSeedType == SeedType::SEED_ZOMBIE_IMP)
	{
		mToolTip->SetLabel(_S("[IMP]"));
	}
	else
	{
		//mToolTip->SetLabel(StrFormat(_S("[%s]"),GetPlantDefinition(aUseSeedType).mPlantName));

		// @Patoke: wrong function call
		mToolTip->SetLabel(Plant::GetNameString(aUseSeedType));
	}

	int aPlantCost = GetSeedPacketCost(*aSeedPacket);
	if (mApp->mEasyPlantingCheat)
	{
		mToolTip->SetWarningText(_S("[FREE_PLANTING_CHEAT]"));
	}
	else if (!aSeedPacket->mActive && (gLawnApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED || gLawnApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST))
	{
		if (aSeedPacket->mPacketType == SeedType::SEED_BEGHOULED_BUTTON_CRATER)
		{
			mToolTip->SetWarningText(_S("[BEGHOULED_NO_CRATERS]"));
		}
		else
		{
			mToolTip->SetWarningText(_S("[BEGHOULED_SEED_ALREADY_PURCHASED]"));
		}
	}
	else if (!aSeedPacket->mActive)
	{
		mToolTip->SetWarningText(_S("[WAITING_FOR_SEED]"));
	}
	else if (!CanTakeSunMoney(aPlantCost) && !HasConveyorBeltSeedBank() && !mApp->IsSlotMachineLevel())
	{
		mToolTip->SetWarningText(_S("[NOT_ENOUGH_SUN]"));
	}
	else if (aUseSeedType == SeedType::SEED_GATLINGPEA)
	{
		if (!PlantingRequirementsMet(aUseSeedType))
		{
			mToolTip->SetWarningText(_S("[REQUIRES_REPEATER]"));
		}
	}
	else if (aUseSeedType == SeedType::SEED_WINTERMELON)
	{
		if (!PlantingRequirementsMet(aUseSeedType))
		{
			mToolTip->SetWarningText(_S("[REQUIRES_MELONPULT]"));
		}
	}
	else if (aUseSeedType == SeedType::SEED_TWINSUNFLOWER)
	{
		if (!PlantingRequirementsMet(aUseSeedType))
		{
			mToolTip->SetWarningText(_S("[REQUIRES_SUNFLOWER]"));
		}
	}
	else if (aUseSeedType == SeedType::SEED_SPIKEROCK)
	{
		if (!PlantingRequirementsMet(aUseSeedType))
		{
			mToolTip->SetWarningText(_S("[REQUIRES_SPIKEWEED]"));
		}
	}
	else if (aUseSeedType == SeedType::SEED_COBCANNON)
	{
		if (!PlantingRequirementsMet(aUseSeedType))
		{
			mToolTip->SetWarningText(_S("[REQUIRES_KERNELPULTS]"));
		}
	}
	else if (aUseSeedType == SeedType::SEED_GOLD_MAGNET)
	{
		if (!PlantingRequirementsMet(aUseSeedType))
		{
			mToolTip->SetWarningText(_S("[REQUIRES_MAGNETSHROOM]"));
		}
	}
	else if (aUseSeedType == SeedType::SEED_GLOOMSHROOM)
	{
		if (!PlantingRequirementsMet(aUseSeedType))
		{
			mToolTip->SetWarningText(_S("[REQUIRES_FUMESHROOM]"));
		}
	}
	else if (aUseSeedType == SeedType::SEED_CATTAIL)
	{
		if (!PlantingRequirementsMet(aUseSeedType))
		{
			mToolTip->SetWarningText(_S("[REQUIRES_LILY_PAD]"));
		}
	}

	mToolTip->mX = (SEED_PACKET_WIDTH - mToolTip->mWidth) / 2 + mSeedBank->mX + aSeedPacket->mOffsetX + aSeedPacket->mX;
	mToolTip->mY = mSeedBank->mY + aSeedPacket->mY + 70;
	mToolTip->mVisible = true;
}

//0x40FC70
void Board::MouseDownCobcannonFire(int x, int y, int theClickCount)
{
	if (theClickCount >= 0 && y >= 80)
	{
		if (mCobCannonCursorDelayCounter > 0 && Distance2D(x, y, mCobCannonMouseX, mCobCannonMouseY) < 100.0f)
		{
			return;  // 误点检测：点击加农炮后的 30cs 内，点击的位置和准心位置之间的距离小于 100 时，将被判定为误点
		}

		if (mCursorObject->mCursorType != CursorType::CURSOR_TYPE_PLANT_FROM_DUPLICATOR)
		{
			Plant* aCobcannon = mPlants.DataArrayTryToGet(mCursorObject->mCobCannonPlantID);
			if (aCobcannon)
			{
				aCobcannon->CobCannonFire(x, y);
			}
		}
	}
	ClearCursor();
}

//0x40FD30
void Board::MouseDownWithPlant(int x, int y, int theClickCount)
{
	if (LawnFusion::IsNativeFusionBoard(this))
	{
		if (theClickCount < 0) { ClearCursor(); return; }
		// Remote planting must include the target observed by that client.
		if (mApp->NetIsHost() && mApp->mNetManager->GetRawActingPlayerSlot() > 0) return;
		if (theClickCount <= 0 || !mCursorObject || !mSeedBank || mCursorObject->mCursorType != CURSOR_TYPE_PLANT_FROM_BANK ||
			mCursorObject->mSeedBankIndex < 0 || mCursorObject->mSeedBankIndex >= mSeedBank->mNumPackets) return;
		const int aColumn = PixelToGridX(x, y), aRow = PixelToGridY(x, y);
		if (!IsValidGridCell(aColumn, aRow)) return;
		const auto& aPacket = mSeedBank->mSeedPackets[mCursorObject->mSeedBankIndex];
		const auto* aPacketData = LawnFusion::GetNativePacketData(&aPacket);
		Plant* aTarget = nullptr;
		if (!aPacketData || !LawnFusion::ResolveNativeFusionPlacementTarget(this, aColumn, aRow, aPacketData->kind, aTarget)) return;
		const auto* aTargetData = LawnFusion::GetNativePlantData(aTarget);
		LawnFusion::FusionCommand aCommand;
		aCommand.action = LawnFusion::FusionCommandKind::Plant;
		aCommand.packetId = aPacket.mNetId;
		aCommand.column = static_cast<uint8_t>(aColumn);
		aCommand.row = static_cast<uint8_t>(aRow);
		aCommand.targetId = aTarget ? aTarget->mNetId : 0;
		aCommand.targetToken = aTargetData ? aTargetData->instanceToken : 0;
		if (mApp->SubmitNativeFusionCommand(aCommand)) ClearCursor();
		return;
	}
	if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_BANK &&
		mCursorObject->mSeedBankIndex >= 0 && mCursorObject->mSeedBankIndex < mSeedBank->mNumPackets &&
		mSeedBank->mSeedPackets[mCursorObject->mSeedBankIndex].IsMysteryPending())
	{
		ClearCursor();
		return;
	}
	// 右击鼠标：放下卡牌
	if (theClickCount < 0)
	{
		RefreshSeedPacketFromCursor();
		mApp->PlayFoley(FoleyType::FOLEY_DROP);
		return;
	}

	// 我是僵尸模式中，交由 Challenge 处理
	if (mApp->IsIZombieLevel())
	{
		mChallenge->IZombieMouseDownWithZombie(x, y, theClickCount);
		return;
	}

	// co-op PvP: the zombie team places zombies for brains
	if (IsPvPMode() && mChallenge->IsZombieSeedType(GetSeedTypeInCursor()))
	{
		mChallenge->PvPMouseDownWithZombie(x, y, theClickCount);
		return;
	}

	SeedType aPlantingSeedType = GetSeedTypeInCursor();
	int aGridX = PlantingPixelToGridX(x, y, aPlantingSeedType);
	int aGridY = PlantingPixelToGridY(x, y, aPlantingSeedType);

	// 不在场地内的点击：放下卡牌
	if (aGridX < 0 || aGridX >= MAX_GRID_SIZE_X || aGridY < 0 || aGridY > MAX_GRID_SIZE_Y)
	{
		RefreshSeedPacketFromCursor();
		mApp->PlayFoley(FoleyType::FOLEY_DROP);
		return;
	}

	PlantingReason aReason = CanPlantAt(aGridX, aGridY, aPlantingSeedType);
	if (aReason != PlantingReason::PLANTING_OK)
	{
		// 根据不同的种植原因播放相应的提示字幕
		if (aReason == PlantingReason::PLANTING_ONLY_ON_GRAVES)
		{
			DisplayAdvice(_S("[ADVICE_GRAVEBUSTERS_ON_GRAVES]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_GRAVEBUSTERS_ON_GRAVES);
		}
		else if (aPlantingSeedType == SeedType::SEED_LILYPAD)
		{
			if (aReason == PlantingReason::PLANTING_ONLY_IN_POOL)
			{
				DisplayAdvice(_S("[ADVICE_LILYPAD_ON_WATER]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_LILYPAD_ON_WATER);
			}
		}
		else if (aPlantingSeedType == SeedType::SEED_TANGLEKELP)
		{
			if (aReason == PlantingReason::PLANTING_ONLY_IN_POOL)
			{
				DisplayAdvice(_S("[ADVICE_TANGLEKELP_ON_WATER]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_TANGLEKELP_ON_WATER);
			}
		}
		else if (aPlantingSeedType == SeedType::SEED_SEASHROOM)
		{
			if (aReason == PlantingReason::PLANTING_ONLY_IN_POOL)
			{
				DisplayAdvice(_S("[ADVICE_SEASHROOM_ON_WATER]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_SEASHROOM_ON_WATER);
			}
		}
		else if (aReason == PlantingReason::PLANTING_ONLY_ON_GROUND)
		{
			DisplayAdvice(_S("[ADVICE_POTATO_MINE_ON_LILY]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_POTATOE_MINE_ON_LILY);
		}
		else if (aReason == PlantingReason::PLANTING_NOT_PASSED_LINE)
		{
			DisplayAdvice(_S("[ADVICE_NOT_PASSED_LINE]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_NOT_PASSED_LINE);
		}
		else if (aReason == PlantingReason::PLANTING_NEEDS_UPGRADE)
		{
			switch (aPlantingSeedType)
			{
			case SeedType::SEED_GATLINGPEA:
				DisplayAdvice(_S("[ADVICE_ONLY_ON_REPEATERS]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_ONLY_ON_REPEATERS);
				break;

			case SeedType::SEED_TWINSUNFLOWER:
				DisplayAdvice(_S("[ADVICE_ONLY_ON_SUNFLOWER]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_ONLY_ON_SUNFLOWER);
				break;

			case SeedType::SEED_GLOOMSHROOM:
				DisplayAdvice(_S("[ADVICE_ONLY_ON_FUMESHROOM]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_ONLY_ON_FUMESHROOM);
				break;

			case SeedType::SEED_CATTAIL:
				DisplayAdvice(_S("[ADVICE_ONLY_ON_LILYPAD]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_ONLY_ON_LILYPAD);
				break;

			case SeedType::SEED_WINTERMELON:
				DisplayAdvice(_S("[ADVICE_ONLY_ON_MELONPULT]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_ONLY_ON_MELONPULT);
				break;

			case SeedType::SEED_GOLD_MAGNET:
				DisplayAdvice(_S("[ADVICE_ONLY_ON_MAGNETSHROOM]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_ONLY_ON_MAGNETSHROOM);
				break;

			case SeedType::SEED_SPIKEROCK:
				DisplayAdvice(_S("[ADVICE_ONLY_ON_SPIKEWEED]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_ONLY_ON_SPIKEWEED);
				break;

			case SeedType::SEED_COBCANNON:
				DisplayAdvice(_S("[ADVICE_ONLY_ON_KERNELPULT]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_ONLY_ON_KERNELPULT);
				break;
			}
		}
		else if (aReason == PlantingReason::PLANTING_NOT_ON_ART)
		{
			SexyString aSeedName = Plant::GetNameString(mChallenge->GetArtChallengeSeed(aGridX, aGridY), SeedType::SEED_NONE);
			SexyString aMessage = TodReplaceString(_S("[ADVICE_WRONG_ART_TYPE]"), _S("{SEED}"), aSeedName);
			DisplayAdvice(aMessage, MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_WRONG_ART_TYPE);
		}
		else if (aReason == PlantingReason::PLANTING_NEEDS_POT)
		{
			if (mApp->IsFirstTimeAdventureMode() && mLevel == 41)
			{
				DisplayAdvice(_S("[ADVICE_PLANT_NEED_POT1]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_NEED_POT);
			}
			else
			{
				DisplayAdvice(_S("[ADVICE_PLANT_NEED_POT2]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_NEED_POT);
			}
		}
		else if (aReason == PlantingReason::PLANTING_NOT_ON_GRAVE)
		{
			DisplayAdvice(_S("[ADVICE_PLANT_NOT_ON_GRAVE]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_NOT_ON_GRAVE);
		}
		else if (aReason == PlantingReason::PLANTING_NOT_ON_CRATER)
		{
			if (IsPoolSquare(aGridX, aGridY))
			{
				DisplayAdvice(_S("[ADVICE_CANT_PLANT_THERE]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_CANT_PLANT_THERE);
			}
			else
			{
				DisplayAdvice(_S("[ADVICE_PLANT_NOT_ON_CRATER]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_NOT_ON_CRATER);
			}
		}
		else if (aReason == PlantingReason::PLANTING_NOT_ON_WATER)
		{
			if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN && mApp->mZenGarden->mGardenType == GardenType::GARDEN_AQUARIUM)
			{
				DisplayAdvice(_S("[ZEN_ONLY_AQUATIC_PLANTS]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
			}
			else if (aPlantingSeedType == SeedType::SEED_POTATOMINE)
			{
				DisplayAdvice(_S("[ADVICE_POTATO_MINE_ON_LILY]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_POTATOE_MINE_ON_LILY);
			}
			else
			{
				DisplayAdvice(_S("[ADVICE_PLANT_NOT_ON_WATER]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANT_NOT_ON_WATER);
			}
		}
		else if (aReason == PlantingReason::PLANTING_NEEDS_GROUND)
		{
			DisplayAdvice(_S("[ADVICE_PLANTING_NEEDS_GROUND]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANTING_NEEDS_GROUND);
		}
		else if (aReason == PlantingReason::PLANTING_NEEDS_SLEEPING)
		{
			DisplayAdvice(_S("[ADVICE_PLANTING_NEED_SLEEPING]"), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_PLANTING_NEED_SLEEPING);
		}

		// 特定情况下，放下原有手持的植物
		if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_GLOVE || mApp->IsWhackAZombieLevel())
		{
			RefreshSeedPacketFromCursor();
			mApp->PlayFoley(FoleyType::FOLEY_DROP);
		}
		// 不可种植的情况至此结束，直接跳转至返回
		return;
	}
	
	/* 以下为植物类型可以种植的情况 */
	// 清除种植相关的提示字幕
	ClearAdvice(AdviceType::ADVICE_PLANTING_NEED_SLEEPING);
	ClearAdvice(AdviceType::ADVICE_CANT_PLANT_THERE);
	ClearAdvice(AdviceType::ADVICE_PLANTING_NEEDS_GROUND);
	ClearAdvice(AdviceType::ADVICE_PLANT_NOT_ON_WATER);
	ClearAdvice(AdviceType::ADVICE_PLANT_NOT_ON_CRATER);
	ClearAdvice(AdviceType::ADVICE_PLANT_NOT_ON_GRAVE);
	ClearAdvice(AdviceType::ADVICE_PLANT_NEED_POT);
	ClearAdvice(AdviceType::ADVICE_PLANT_WRONG_ART_TYPE);
	ClearAdvice(AdviceType::ADVICE_PLANT_ONLY_ON_LILYPAD);
	ClearAdvice(AdviceType::ADVICE_PLANT_ONLY_ON_MAGNETSHROOM);
	ClearAdvice(AdviceType::ADVICE_PLANT_ONLY_ON_FUMESHROOM);
	ClearAdvice(AdviceType::ADVICE_PLANT_ONLY_ON_KERNELPULT);
	ClearAdvice(AdviceType::ADVICE_PLANT_ONLY_ON_SUNFLOWER);
	ClearAdvice(AdviceType::ADVICE_PLANT_ONLY_ON_SPIKEWEED);
	ClearAdvice(AdviceType::ADVICE_PLANT_ONLY_ON_MELONPULT);
	ClearAdvice(AdviceType::ADVICE_PLANT_ONLY_ON_REPEATERS);
	ClearAdvice(AdviceType::ADVICE_PLANT_NOT_PASSED_LINE);
	ClearAdvice(AdviceType::ADVICE_PLANT_GRAVEBUSTERS_ON_GRAVES);
	ClearAdvice(AdviceType::ADVICE_PLANT_LILYPAD_ON_WATER);
	ClearAdvice(AdviceType::ADVICE_PLANT_TANGLEKELP_ON_WATER);
	ClearAdvice(AdviceType::ADVICE_PLANT_SEASHROOM_ON_WATER);
	ClearAdvice(AdviceType::ADVICE_PLANT_POTATOE_MINE_ON_LILY);
	ClearAdvice(AdviceType::ADVICE_SURVIVE_FLAGS);

	// 无免费种植、非传送带关卡的卡槽植物，判断阳光是否充足：充足则扣除阳光，不足则退出
	if (!mApp->mEasyPlantingCheat && (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_BANK || mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_DUPLICATOR) && !HasConveyorBeltSeedBank())
	{
		int aCost = GetCurrentPlantCost(aPlantingSeedType, SeedType::SEED_NONE);
		if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_BANK)
		{
			const int anIndex = mCursorObject->mSeedBankIndex;
			if (anIndex < 0 || anIndex >= mSeedBank->mNumPackets) return;
			aCost = GetSeedPacketCost(mSeedBank->mSeedPackets[anIndex]);
		}
		if (!TakeSunMoney(aCost))
		{
			return;
		}
	}
	
	// 升级种植或坚果包扎术等情况时，先将原植物销毁
	bool aIsAwake = false;
	int aWakeUpCounter = 0;
	PlantsOnLawn aPlantOnLawn;
	GetPlantsOnLawn(aGridX, aGridY, &aPlantOnLawn);
	Plant* aNormalPlant = aPlantOnLawn.mNormalPlant;
	Plant* aPumpkinPlant = aPlantOnLawn.mPumpkinPlant;
	if (aNormalPlant && aNormalPlant->IsUpgradableTo(aPlantingSeedType))
	{
		if (aPlantingSeedType == SeedType::SEED_GLOOMSHROOM)
		{
			aIsAwake = !aNormalPlant->mIsAsleep;
			aWakeUpCounter = aNormalPlant->mWakeUpCounter;
		}
		aNormalPlant->Die();
	}
	if ((aPlantingSeedType == SeedType::SEED_WALLNUT || aPlantingSeedType == SeedType::SEED_TALLNUT) && aNormalPlant)
	{
		if (aNormalPlant->mSeedType == aPlantingSeedType)
		{
			aNormalPlant->Die();
		}
	}
	if (aPlantingSeedType == SeedType::SEED_PUMPKINSHELL && aPumpkinPlant)
	{
		if (aPumpkinPlant->mSeedType == SeedType::SEED_PUMPKINSHELL)
		{
			aPumpkinPlant->Die();
		}
	}
	if (aPlantingSeedType == SeedType::SEED_COBCANNON)
	{
		Plant* aRightPlant = GetTopPlantAt(aGridX + 1, aGridY, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION);
		if (aRightPlant)
		{
			aRightPlant->Die();
		}
	}
	if (aPlantingSeedType == SeedType::SEED_CATTAIL)
	{
		if (aPlantOnLawn.mUnderPlant)
		{
			aPlantOnLawn.mUnderPlant->Die();
		}
		if (aNormalPlant)
		{
			aNormalPlant->Die();
		}
	}

	if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_GLOVE)
	{
#ifdef _DS_MINIGAMES
		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE)
		{
			MovePlant(mPlants.DataArrayTryToGet(mCursorObject->mGlovePlantID), aGridX, aGridY);
		}
		else
#endif
		{
			mApp->mZenGarden->MovePlant(mPlants.DataArrayTryToGet(mCursorObject->mGlovePlantID), aGridX, aGridY);
		}
	}
	else if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_WHEEL_BARROW)
	{
		mApp->mZenGarden->MouseDownWithFullWheelBarrow(x, y);
	}
	else if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_USABLE_COIN)
	{
		AddPlant(aGridX, aGridY, mCursorObject->mType, mCursorObject->mImitaterType);
		Coin* aCoin = mCoins.DataArrayTryToGet(mCursorObject->mCoinID);
		mCursorObject->mCoinID = CoinID::COINID_NULL;
		aCoin->Die();
	}
	else if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_BANK)
	{
		Plant* aPlant = AddPlant(aGridX, aGridY, mCursorObject->mType, mCursorObject->mImitaterType);
		if (aIsAwake)
		{
			aPlant->SetSleeping(false);
		}
		else
		{
			aPlant->mWakeUpCounter = aWakeUpCounter;
		}

#ifdef _DS_MINIGAMES
		if (mApp->mGameMode == GAMEMODE_CHALLENGE_BOMB_ALL_TOGETHER)
		{
			if (mCursorObject->mType == SEED_POTATOMINE ||
				mCursorObject->mType == SEED_CHERRYBOMB ||
				mCursorObject->mType == SEED_JALAPENO ||
				mCursorObject->mType == SEED_DOOMSHROOM)
				mChallenge->mBombsLeft = max(0, mChallenge->mBombsLeft - 1);
		}
#endif

		mSeedBank->mSeedPackets[mCursorObject->mSeedBankIndex].WasPlanted();
	}
	else if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_DUPLICATOR)
	{
		Plant* aPlant = AddPlant(aGridX, aGridY, mCursorObject->mType, mCursorObject->mImitaterType);
		if (aIsAwake)
		{
			aPlant->SetSleeping(false);
		}
		else
		{
			aPlant->mWakeUpCounter = aWakeUpCounter;
		}

		Plant* aDuplicator = mPlants.DataArrayTryToGet((unsigned int)mCursorObject->mDuplicatorPlantID);
		if (aDuplicator) aDuplicator->mStateCountdown = 5000;
	}
	else
	{
		TOD_ASSERT();
	}
	
	// 柱子关卡中，一列种植
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_COLUMN)
	{
		for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
		{
			if (aRow == aGridY || CanPlantAt(aGridX, aRow, aPlantingSeedType) != PlantingReason::PLANTING_OK)
				continue;

			if (aPlantingSeedType == SeedType::SEED_WALLNUT || aPlantingSeedType == SeedType::SEED_TALLNUT)
			{
				aNormalPlant = GetTopPlantAt(aGridX, aRow, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION);
				if (aNormalPlant && aNormalPlant->mSeedType == aPlantingSeedType)
				{
					aNormalPlant->Die();
				}
			}
			if (aPlantingSeedType == SeedType::SEED_PUMPKINSHELL)
			{
				aPumpkinPlant = GetTopPlantAt(aGridX, aRow, PlantPriority::TOPPLANT_ONLY_PUMPKIN);
				if (aPumpkinPlant && aPumpkinPlant->mSeedType == SeedType::SEED_PUMPKINSHELL)
				{
					aPumpkinPlant->Die();
				}
			}
			AddPlant(aGridX, aRow, mCursorObject->mType, mCursorObject->mImitaterType);
		}
	}

	OnSeedPacketPlanted(aPlantingSeedType);

	// 保龄球关卡，播放保龄球滚动的音效
	if (mApp->IsWallnutBowlingLevel())
	{
		mApp->PlaySample(Sexy::SOUND_BOWLING);
	}

	// 重置鼠标
	ClearCursor();
}

//0x410F70
Plant* Board::ToolHitTestHelper(HitResult* theHitResult)
{
	theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_PLANT;
	Plant* aPlant = (Plant*)theHitResult->mObject;
	return (aPlant->mSeedType != SeedType::SEED_GRAVEBUSTER || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN) ? aPlant : nullptr;
}

Plant* Board::ToolHitTest(int theX, int theY)
{
	HitResult aHitResult;
	MouseHitTest(theX, theY, &aHitResult);
	if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_PLANT)
	{
		return ToolHitTestHelper(&aHitResult);
	}
	return nullptr;
}

//0x410FA0
void Board::TutorialArrowShow(int theX, int theY)
{
	TutorialArrowRemove();
	TodParticleSystem* aParticle = mApp->AddTodParticle(theX, theY, MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, 0), ParticleEffect::PARTICLE_SEED_PACKET_PICK);
	mTutorialParticleID = mApp->ParticleGetID(aParticle);
}

//0x411020
void Board::TutorialArrowRemove()
{
	mApp->RemoveParticle(mTutorialParticleID);
	mTutorialParticleID = ParticleSystemID::PARTICLESYSTEMID_NULL;
}

//0x411060
void Board::MouseDownWithTool(int x, int y, int theClickCount, CursorType theCursorType)
{
    if(theCursorType==CURSOR_TYPE_SHOVEL&&!LawnFusion::NativeSourceSwordTool24441Allowed(this,LawnFusion::SourceShovel24441)){ClearCursor();return;}
	const int anActingSlot = mApp->mNetManager ? mApp->mNetManager->GetActingPlayerSlot() : 0;
	if (!CanUsePlantTools(anActingSlot))
	{
		ClearCursor();
		LawnNet::NetTrace("PvP tool rejected slot=%d cursor=%d reason=team", anActingSlot, (int)theCursorType);
		return;
	}
	if (theClickCount < 0)
	{
		ClearCursor();
		mApp->PlayFoley(FoleyType::FOLEY_DROP);
		return;
	}
	if (LawnFusion::IsNativeFusionBoard(this) && theCursorType == CURSOR_TYPE_SHOVEL)
	{
		Plant* target = ToolHitTest(x, y);
		if (target && (LawnFusion::IsNativeGlovePlantReserved(this, target, anActingSlot)||LawnFusion::NativeBrownLily41(target)||LawnFusion::NativeNecroflame228_41(target))) return;
	}

#ifdef _DS_MINIGAMES
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE)
	{

		Plant* aHitPlant = ToolHitTest(x, y);
		if (aHitPlant)
		{
			mCursorObject->mType = aHitPlant->mSeedType;
			mCursorObject->mImitaterType = aHitPlant->mImitaterType;
			mCursorObject->mCursorType = CursorType::CURSOR_TYPE_PLANT_FROM_GLOVE;
			mCursorObject->mGlovePlantID = (PlantID)mPlants.DataArrayGetID(aHitPlant);
			mIgnoreMouseUp = true;
			mApp->PlaySample(SOUND_TAP);
		}
		else
		{
			mApp->PlayFoley(FoleyType::FOLEY_DROP);
			ClearCursor();
		}
		return;
	}
#endif

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
	{
		mApp->mZenGarden->MouseDownWithTool(x, y, theCursorType);
		return;
	}
	if (mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM)
	{
		mChallenge->TreeOfWisdomTool(x, y);
		return;
	}

	Plant* aPlant = ToolHitTest(x, y);
	if (aPlant == nullptr)
	{
		mApp->PlayFoley(FoleyType::FOLEY_DROP);
	}
	else if (theCursorType == CursorType::CURSOR_TYPE_SHOVEL)
	{
		if (mApp->IsLastStand() && mChallenge->mSurvivalStage == aPlant->mLastStandFlagPlaced && mChallenge->mChallengeState == ChallengeState::STATECHALLENGE_NORMAL) {

			int sunreback = Plant::GetCost(aPlant->mSeedType, aPlant->mImitaterType);

			if (aPlant->mSeedType == SEED_COBCANNON)	sunreback += 200;
			else if (aPlant->mSeedType == SEED_CATTAIL)	sunreback += 25;
			else if (aPlant->mSeedType == SEED_TWINSUNFLOWER)	sunreback += 50;
			else if (aPlant->mSeedType == SEED_GATLINGPEA)	sunreback += 200;
			else if (aPlant->mSeedType == SEED_SPIKEROCK)	sunreback += 100;
			else if (aPlant->mSeedType == SEED_GOLD_MAGNET)	sunreback += 100;
			else if (aPlant->mSeedType == SEED_GLOOMSHROOM)	sunreback += 75;
			else if (aPlant->mSeedType == SEED_WINTERMELON)	sunreback += 300;

			int fullCoins = sunreback / 25; 

			for (int i = 0; i < fullCoins; i++) {
				Coin* aCoin = AddCoin(aPlant->mX, aPlant->mY, COIN_SUN, COIN_MOTION_COIN);
			}
		}

		mApp->PlayFoley(FoleyType::FOLEY_USE_SHOVEL);
		mPlantsShoveled++;
		aPlant->Die(7);

		if (aPlant->mSeedType == SeedType::SEED_CATTAIL && GetTopPlantAt(aPlant->mPlantCol, aPlant->mRow, PlantPriority::TOPPLANT_ONLY_PUMPKIN))
		{
			NewPlant(aPlant->mPlantCol, aPlant->mRow, SeedType::SEED_LILYPAD, SeedType::SEED_NONE);
		}
		if (mTutorialState == TutorialState::TUTORIAL_SHOVEL_DIG || mTutorialState == TutorialState::TUTORIAL_SHOVEL_KEEP_DIGGING)
		{
			SetTutorialState(CountPlantByType(SeedType::SEED_PEASHOOTER) == 0 ? TutorialState::TUTORIAL_SHOVEL_COMPLETED : TutorialState::TUTORIAL_SHOVEL_KEEP_DIGGING);
		}
	}
		
	ClearCursor();
}

//0x411280
Plant* Board::SpecialPlantHitTest(int x, int y)
{
	Plant* aPlant = nullptr;
	while (IteratePlants(aPlant))
	{
		if (aPlant->mSeedType == SeedType::SEED_PUMPKINSHELL)
		{
			float aMinDist = GetTopPlantAt(aPlant->mPlantCol, aPlant->mRow, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION) ? 25 : 0;
			float aDistance = Distance2D(x, y, aPlant->mX + 40, aPlant->mY + 40);
			if (aDistance >= aMinDist && aDistance <= 50 && y > aPlant->mY + 25)
			{
				return aPlant;
			}
		}
		else if (Plant::IsFlying(aPlant->mSeedType))
		{
			if (Distance2D(x, y, aPlant->mX + 40, aPlant->mY) < 15)
			{
				return aPlant;
			}
		}
	}
	return nullptr;
}

//0x411470
bool Board::MouseHitTestPlant(int x, int y, HitResult* theHitResult)
{
	if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_COBCANNON_TARGET || mCursorObject->mCursorType == CursorType::CURSOR_TYPE_HAMMER)
		return false;

	Plant* aPlant;
	aPlant = SpecialPlantHitTest(x, y);
	if (aPlant && (aPlant->mSeedType == SEED_COBCANNON && aPlant->mState == PlantState::STATE_COBCANNON_READY || aPlant->mSeedType != SEED_COBCANNON))
	{
		theHitResult->mObject = aPlant;
		theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_PLANT;
		return true;
	}

	int aGridX = PixelToGridX(x, y);
	int aGridY = PixelToGridY(x, y);
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
	{
		aPlant = GetTopPlantAt(aGridX, aGridY, PlantPriority::TOPPLANT_ZEN_TOOL_ORDER);
		if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_WATERING_CAN && (!aPlant || !mApp->mZenGarden->PlantCanBeWatered(aPlant)))
		{
			Plant* aTopPlant = GetTopPlantAt(PixelToGridX(x - 30, y - 20), PixelToGridY(x - 30, y - 20), PlantPriority::TOPPLANT_ZEN_TOOL_ORDER);
			if (aTopPlant && mApp->mZenGarden->PlantCanBeWatered(aTopPlant))
			{
				aPlant = aTopPlant;
			}
		}
	}
	else
	{
		aPlant = GetTopPlantAt(aGridX, aGridY, PlantPriority::TOPPLANT_DIGGING_ORDER);
		if (aPlant && (aPlant->mSeedType == SeedType::SEED_LILYPAD || aPlant->mSeedType == SeedType::SEED_FLOWERPOT))
		{
			if (GetTopPlantAt(aGridX, aGridY, PlantPriority::TOPPLANT_ONLY_PUMPKIN))
			{
				return false;
			}
		}
	}

	// 植物不存在，或者手持巧克力但植物不需要巧克力时，返回“否”
	if (aPlant == nullptr)
	{
		return false;
	}
	if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_CHOCOLATE && !mApp->mZenGarden->PlantCanHaveChocolate(aPlant))
	{
		theHitResult->mObject = nullptr;
		theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_NONE;
		return false;
	}

	if (aPlant->mSeedType == SEED_COBCANNON && aPlant->mState != PlantState::STATE_COBCANNON_READY)
		return false;

	theHitResult->mObject = aPlant;
	theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_PLANT;
	return true;
}

//0x411730
bool Board::MouseHitTest(int x, int y, HitResult* theHitResult)
{
	if (mBoardFadeOutCounter >= 0 || IsScaryPotterDaveTalking())
	{
		theHitResult->mObject = nullptr;
		theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_NONE;
		return false;
	}

	const bool aRemoteInput = mApp->NetIsHost() && mApp->mNetManager &&
		mApp->mNetManager->GetRawActingPlayerSlot() > 0;
	if (!aRemoteInput && mMenuButton->IsMouseOver() && CanInteractWithBoardButtons())
	{
		theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_MENU_BUTTON;
		return true;
	}
	else if (!aRemoteInput && mStoreButton && mStoreButton->IsMouseOver() && CanInteractWithBoardButtons())
	{
		theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_STORE_BUTTON;
		return true;
	}

	Rect aShovelButtonRect = GetShovelButtonRect();
	if (mSeedBank->MouseHitTest(x, y, theHitResult))
	{
		if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_NORMAL || 
			mCursorObject->mCursorType == CursorType::CURSOR_TYPE_COBCANNON_TARGET || 
			mCursorObject->mCursorType == CursorType::CURSOR_TYPE_HAMMER)
			return true;
	}
	const int aToolSlot = mApp->mNetManager ? mApp->mNetManager->GetActingPlayerSlot() : 0;
	if (mShowShovel && LawnFusion::NativeSourceSwordTool24441Allowed(this,LawnFusion::SourceShovel24441) && CanUsePlantTools(aToolSlot) && aShovelButtonRect.Contains(x, y) && CanInteractWithBoardButtons() &&
		mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN && mApp->mGameMode != GameMode::GAMEMODE_TREE_OF_WISDOM)
	{
		theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_SHOVEL;
		return true;
	}

	if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_NORMAL || mCursorObject->mCursorType == CursorType::CURSOR_TYPE_HAMMER 
#ifdef _DS_MINIGAMES
		|| 
		mCursorObject->mCursorType == CursorType::CURSOR_TYPE_GLOVE && mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE 
#endif
		|| mCursorObject->mCursorType == CursorType::CURSOR_TYPE_BUTTER)
	{
		Coin* aCoin = nullptr;
		Coin* aTopCoin = nullptr;
		while (IterateCoins(aCoin))
		{
			HitResult aHitResultCoin;
			if (aCoin->MouseHitTest(x, y, &aHitResultCoin))
			{
				aCoin = (Coin*)aHitResultCoin.mObject;
				if (aTopCoin == nullptr || aCoin->mRenderOrder >= aTopCoin->mRenderOrder)
				{
					theHitResult->mObjectType = aHitResultCoin.mObjectType;
					theHitResult->mObject = aCoin;
					aTopCoin = aCoin;
				}
			}
		}
		if (aTopCoin)
		{
			return true;
		}
	}

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
	{
		bool canClick = false;
		if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_CHOCOLATE && !mApp->mZenGarden->IsStinkyHighOnChocolate())
		{
			canClick = true;
		}
		else if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_NORMAL && mApp->mZenGarden->IsStinkySleeping())
		{
			canClick = true;
		}

		GridItem* aStinky = mApp->mZenGarden->GetStinky();
		if (canClick && aStinky)
		{
			Rect aStinkyRect(aStinky->mPosX - 6, aStinky->mPosY - 10, 84, 90);
			if (aStinkyRect.Contains(x, y))
			{
				theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_STINKY;
				return true;
			}
		}
	}
	if (mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM)
	{
		if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_TREE_FOOD && mChallenge->TreeOfWisdomHitTest(x, y, theHitResult))
		{
			return true;
		}
	}
	if ((mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN || mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM || LawnFusion::IsNativeFusionBoard(this)) && CanInteractWithBoardButtons())
	{
		for (int i = (int)GameObjectType::OBJECT_TYPE_WATERING_CAN; i <= (int)GameObjectType::OBJECT_TYPE_NEXT_GARDEN; i++)
		{
			GameObjectType aTool = (GameObjectType)i;
			if (CanUseGameObject(aTool) && (aTool != GameObjectType::OBJECT_TYPE_TREE_FOOD || mChallenge->TreeOfWisdomCanFeed()))
			{
				Rect aButtonRect = GetShovelButtonRect();
				if (aTool == GameObjectType::OBJECT_TYPE_NEXT_GARDEN)
				{
					aButtonRect.mX = 564;
				}
				else
				{
					GetZenButtonRect(aTool, aButtonRect);
				}


				if (aButtonRect.Contains(x, y))
				{
					theHitResult->mObjectType = (GameObjectType)aTool;
					return true;
				}
			}
		}
	}

	if (MouseHitTestPlant(x, y, theHitResult))
		return true;

	if (mApp->IsScaryPotterLevel() && 
		mCursorObject->mCursorType == CursorType::CURSOR_TYPE_NORMAL &&
		mChallenge->mChallengeState != ChallengeState::STATECHALLENGE_SCARY_POTTER_MALLETING && 
		mApp->mGameScene == GameScenes::SCENE_PLAYING &&
		mApp->GetDialog(Dialogs::DIALOG_GAME_OVER) == nullptr && 
		mApp->GetDialog(Dialogs::DIALOG_CONTINUE) == nullptr)
	{
		GridItem* aScaryPot = GetGridItemAt(GridItemType::GRIDITEM_SCARY_POT, PixelToGridX(x, y), PixelToGridY(x, y));
		if (aScaryPot)
		{
			theHitResult->mObject = aScaryPot;
			theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_SCARY_POT;
			return true;
		}
	}

	if (mApp->IsSlotMachineLevel())
	{
		Rect aSlotMachineHandleRect = mChallenge->SlotMachineGetHandleRect();
		if (aSlotMachineHandleRect.Contains(x, y) && mChallenge->mChallengeState == ChallengeState::STATECHALLENGE_NORMAL && !HasLevelAwardDropped())
		{
			theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_SLOT_MACHINE_HANDLE;
			return true;
		}
	}

	theHitResult->mObject = nullptr;
	theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_NONE;
	return false;
}

//0x411C10
void Board::PickUpTool(GameObjectType theObjectType)
{
    if((theObjectType==OBJECT_TYPE_SHOVEL&&!LawnFusion::NativeSourceSwordTool24441Allowed(this,LawnFusion::SourceShovel24441))||
       (theObjectType==OBJECT_TYPE_GLOVE&&!LawnFusion::NativeSourceSwordTool24441Allowed(this,LawnFusion::SourceGlove24441)))return;
	const int anActingSlot = mApp->mNetManager ? mApp->mNetManager->GetActingPlayerSlot() : 0;
	if (!CanUsePlantTools(anActingSlot))
		return;
	if (mPaused || (mApp->mGameScene != GameScenes::SCENE_PLAYING && !mCutScene->IsInShovelTutorial()))
		return;

	switch (theObjectType)
	{
	case GameObjectType::OBJECT_TYPE_SHOVEL:
		if (mTutorialState == TutorialState::TUTORIAL_SHOVEL_PICKUP)
		{
			SetTutorialState(TutorialState::TUTORIAL_SHOVEL_DIG);
		}
		mCursorObject->mCursorType = CursorType::CURSOR_TYPE_SHOVEL;
		mApp->PlayFoley(FoleyType::FOLEY_SHOVEL);
		break;

	case GameObjectType::OBJECT_TYPE_WATERING_CAN:
		if (mTutorialState == TutorialState::TUTORIAL_ZEN_GARDEN_PICKUP_WATER)
		{
			mTutorialState = TutorialState::TUTORIAL_ZEN_GARDEN_WATER_PLANT;
			DisplayAdvice(_S("[ADVICE_ZEN_GARDEN_WATER_PLANT]"), MessageStyle::MESSAGE_STYLE_ZEN_GARDEN_LONG, AdviceType::ADVICE_NONE);
			TutorialArrowRemove();
		}
		mCursorObject->mCursorType = CursorType::CURSOR_TYPE_WATERING_CAN;
		mApp->PlayFoley(FoleyType::FOLEY_DROP);
		break;

	case GameObjectType::OBJECT_TYPE_FERTILIZER:
		if (mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_FERTILIZER] > PURCHASE_COUNT_OFFSET)
		{
			mCursorObject->mCursorType = CursorType::CURSOR_TYPE_FERTILIZER;
		}
		else
		{
			mApp->PlaySample(Sexy::SOUND_BUZZER);
		}
		break;

	case GameObjectType::OBJECT_TYPE_BUG_SPRAY:
		if (mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_BUG_SPRAY] > PURCHASE_COUNT_OFFSET)
		{
			mCursorObject->mCursorType = CursorType::CURSOR_TYPE_BUG_SPRAY;
		}
		else
		{
			mApp->PlaySample(Sexy::SOUND_BUZZER);
		}
		break;

	case GameObjectType::OBJECT_TYPE_PHONOGRAPH:
		mCursorObject->mCursorType = CursorType::CURSOR_TYPE_PHONOGRAPH;
		mApp->PlayFoley(FoleyType::FOLEY_DROP);
		break;

	case GameObjectType::OBJECT_TYPE_CHOCOLATE:
		if (mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_CHOCOLATE] > PURCHASE_COUNT_OFFSET)
		{
			mCursorObject->mCursorType = CursorType::CURSOR_TYPE_CHOCOLATE;
		}
		else
		{
			mApp->PlaySample(Sexy::SOUND_BUZZER);
		}
		break;

	case GameObjectType::OBJECT_TYPE_GLOVE:
		mCursorObject->mCursorType = CursorType::CURSOR_TYPE_GLOVE;
		mApp->PlayFoley(FoleyType::FOLEY_DROP);
		break;

	case GameObjectType::OBJECT_TYPE_MONEY_SIGN:
		mCursorObject->mCursorType = CursorType::CURSOR_TYPE_MONEY_SIGN;
		mApp->PlayFoley(FoleyType::FOLEY_DROP);
		break;

	case GameObjectType::OBJECT_TYPE_WHEELBARROW:
		mCursorObject->mCursorType = CursorType::CURSOR_TYPE_WHEEELBARROW;
		mApp->PlayFoley(FoleyType::FOLEY_DROP);
		break;

	case GameObjectType::OBJECT_TYPE_TREE_FOOD:
		if (mChallenge->TreeOfWisdomCanFeed())
		{
			if (mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_TREE_FOOD] > PURCHASE_COUNT_OFFSET)
			{
				mCursorObject->mCursorType = CursorType::CURSOR_TYPE_TREE_FOOD;
			}
			else
			{
				mApp->PlaySample(Sexy::SOUND_BUZZER);
			}
		}
		break;

	default:
		TOD_ASSERT();
		break;
	}

	mCursorObject->mType = SeedType::SEED_NONE;
}

static bool RemoteLastStandButtonHitTest(Board* theBoard, int theBoardX, int theBoardY)
{
	if (!theBoard || !theBoard->mApp || !theBoard->mApp->IsLastStand() ||
		!theBoard->mStoreButton || theBoard->mStoreButton->mBtnNoDraw ||
		theBoard->mStoreButton->mDisabled || !theBoard->CanInteractWithBoardButtons())
	{
		return false;
	}

	const int aWideOffsetX = theBoard->mApp->mDDInterface ?
		theBoard->mApp->mDDInterface->mWideScreenOffsetX : 0;
	const int aWideOffsetY = theBoard->mApp->mDDInterface ?
		theBoard->mApp->mDDInterface->mWideScreenOffsetY : 0;
	const Rect aCanonicalButtonRect(
		theBoard->mStoreButton->mX - aWideOffsetX,
		theBoard->mStoreButton->mY - aWideOffsetY,
		theBoard->mStoreButton->mWidth,
		theBoard->mStoreButton->mHeight);
	return aCanonicalButtonRect.Contains(theBoardX, theBoardY);
}

//0x411F20
void Board::MouseDown(int x, int y, int theClickCount)
{
	if (mApp->mFusionRuntime) { mApp->mFusionRuntime->OnMouseDown(x + mX, y + mY, theClickCount); return; }
	Widget::MouseDown(x, y, theClickCount);

	x -= mApp->mDDInterface->mWideScreenOffsetX;
	y -= mApp->mDDInterface->mWideScreenOffsetY;

	if (mApp->IsScreenSaver())
		return;
	const bool aRemoteInput = mApp->NetIsHost() && mApp->mNetManager &&
		mApp->mNetManager->GetRawActingPlayerSlot() > 0;
	if(!aRemoteInput&&LawnFusion::HandleNativeTower41Pointer(this,theClickCount,x,y))return;
	if(!aRemoteInput&&LawnFusion::HandleNativeBossRoom366Pointer(this,theClickCount,x,y))return;
	if (!aRemoteInput && (LawnFusion::HandleNativeMoneyPointer(this,theClickCount,x,y) ||
		LawnFusion::HandleNativeGlovePointer(this, theClickCount, x, y))) return;
	if(!aRemoteInput&&LawnFusion::HandleNativeSourceAdventurePointer273(this,theClickCount,x,y))return;
	const bool aRemoteLastStandButton = aRemoteInput && theClickCount > 0 &&
		RemoteLastStandButtonHitTest(this, x, y);

	mIgnoreMouseUp = !CanInteractWithBoardButtons();
	if (mTimeStopCounter > 0)
		return;

	/*if (theClickCount == -1) {
		if (mCursorObject->mCursorType != CursorType::CURSOR_TYPE_SHOVEL) {
			mCursorObject->mCursorType = CursorType::CURSOR_TYPE_SHOVEL;
			mApp->PlayFoley(FoleyType::FOLEY_SHOVEL);
		}
		else {
			ClearCursor();
			mApp->PlayFoley(FoleyType::FOLEY_DROP);
		}
		UpdateCursor();
		return;
	}*/

	HitResult aHitResult;
	MouseHitTest(x, y, &aHitResult);
	if (mChallenge->MouseDown(x, y, theClickCount, &aHitResult))
		return;

	if (!aRemoteInput && mMenuButton->IsMouseOver() && CanInteractWithBoardButtons() && theClickCount > 0)
	{
		mApp->PlaySample(Sexy::SOUND_GRAVEBUTTON);
	}
	else if (mStoreButton && CanInteractWithBoardButtons() && theClickCount > 0 &&
		((!aRemoteInput && mStoreButton->IsMouseOver()) || aRemoteLastStandButton))
	{
		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN || mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM)
		{
			mApp->PlaySample(Sexy::SOUND_TAP);
		}
		else if (mApp->IsLastStand() || mApp->mGameMode == GameMode::GAMEMODE_UPSELL)
		{
			mApp->PlaySample(Sexy::SOUND_GRAVEBUTTON);
		}
	} 

	if (mApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO && mApp->mSeedChooserScreen)
	{
		mApp->mSeedChooserScreen->CancelLawnView();
	}
	if (mApp->mGameScene == GameScenes::SCENE_ZOMBIES_WON)
	{
		mCutScene->ZombieWonClick();
		return;
	}
	if (mApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO)
	{
		mCutScene->MouseDown(x, y);
	}
	
	if (mApp->mTodCheatKeys && !mApp->IsScaryPotterLevel() && mNextSurvivalStageCounter > 0)
	{
		mNextSurvivalStageCounter = 2;
		for (int i = 0; i < MAX_GRID_SIZE_Y; i++)
		{
			if (mIceTimer[i] > 2)
			{
				mIceTimer[i] = 2;
			}
		}
	}

	CursorType aCursor = mCursorObject->mCursorType;
	if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_NONE)
	{
		if (aCursor == CURSOR_TYPE_COBCANNON_TARGET)
		{
			MouseDownCobcannonFire(x, y, theClickCount);
			UpdateCursor();
			return;
		}
	}
	else if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_COIN && theClickCount >= 0)
	{
		Coin* aCoin = (Coin*)aHitResult.mObject;
		if (aCoin->mBoard)
		{
			aCoin->MouseDown(x, y, theClickCount);
		}
		UpdateCursor();
		return;
	}

	if (aCursor == CursorType::CURSOR_TYPE_SHOVEL ||
		aCursor == CursorType::CURSOR_TYPE_WATERING_CAN ||
		aCursor == CursorType::CURSOR_TYPE_FERTILIZER ||
		aCursor == CursorType::CURSOR_TYPE_BUG_SPRAY ||
		aCursor == CursorType::CURSOR_TYPE_PHONOGRAPH ||
		aCursor == CursorType::CURSOR_TYPE_CHOCOLATE ||
		aCursor == CursorType::CURSOR_TYPE_GLOVE ||
		aCursor == CursorType::CURSOR_TYPE_MONEY_SIGN ||
		aCursor == CursorType::CURSOR_TYPE_WHEEELBARROW ||
		aCursor == CursorType::CURSOR_TYPE_TREE_FOOD)
	{
		MouseDownWithTool(x, y, theClickCount, aCursor);
	}
	else if (IsPlantInCursor())
	{
		MouseDownWithPlant(x, y, theClickCount);
	}
	else if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_SEEDPACKET)
	{
		if (!mPaused)
		{
			((SeedPacket*)aHitResult.mObject)->MouseDown(x, y, theClickCount);
		}
	}
	else if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_NEXT_GARDEN)
	{
		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
		{
			mApp->mZenGarden->GotoNextGarden();
		}
		else if (mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM)
		{
			mChallenge->TreeOfWisdomNextGarden();
		}
		mApp->PlaySample(Sexy::SOUND_TAP);
	}
	else if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_SHOVEL ||
		aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_WATERING_CAN ||
		aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_FERTILIZER ||
		aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_BUG_SPRAY ||
		aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_PHONOGRAPH ||
		aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_CHOCOLATE ||
		aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_GLOVE ||
		aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_MONEY_SIGN ||
		aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_WHEELBARROW ||
		aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_TREE_FOOD)
	{
		PickUpTool(aHitResult.mObjectType);
	}
	else if (aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_PLANT)
	{
		((Plant*)aHitResult.mObject)->MouseDown(x, y, theClickCount);
	}

	UpdateCursor();
}

//0x412330
void Board::ClearCursor()
{
	if (mApp->IsScreenSaver()) return;
	LawnFusion::OnNativeGloveCursorClearing(this);
	LawnFusion::OnNativeTools268CursorClearing(this);

	if (mAdvice->mDuration > 0)
	{
		if (mHelpIndex == AdviceType::ADVICE_PLANT_GRAVEBUSTERS_ON_GRAVES ||
			mHelpIndex == AdviceType::ADVICE_PLANT_LILYPAD_ON_WATER ||
			mHelpIndex == AdviceType::ADVICE_PLANT_TANGLEKELP_ON_WATER ||
			mHelpIndex == AdviceType::ADVICE_PLANT_SEASHROOM_ON_WATER ||
			mHelpIndex == AdviceType::ADVICE_PLANT_POTATOE_MINE_ON_LILY ||
			mHelpIndex == AdviceType::ADVICE_PLANT_WRONG_ART_TYPE ||
			mHelpIndex == AdviceType::ADVICE_PLANT_NEED_POT ||
			mHelpIndex == AdviceType::ADVICE_PLANT_NOT_PASSED_LINE ||
			mHelpIndex == AdviceType::ADVICE_PLANT_ONLY_ON_REPEATERS ||
			mHelpIndex == AdviceType::ADVICE_PLANT_ONLY_ON_MELONPULT ||
			mHelpIndex == AdviceType::ADVICE_PLANT_ONLY_ON_SUNFLOWER ||
			mHelpIndex == AdviceType::ADVICE_PLANT_ONLY_ON_SPIKEWEED ||
			mHelpIndex == AdviceType::ADVICE_PLANT_ONLY_ON_KERNELPULT)
		{
			ClearAdvice(mHelpIndex);
		}
	}

	mCursorObject->mType = SeedType::SEED_NONE;
	mCursorObject->mCursorType = CursorType::CURSOR_TYPE_NORMAL;
	mCursorObject->mSeedBankIndex = -1;
	mCursorObject->mCoinID = CoinID::COINID_NULL;
	mCursorObject->mDuplicatorPlantID = PlantID::PLANTID_NULL;
	mCursorObject->mCobCannonPlantID = PlantID::PLANTID_NULL;
	mCursorObject->mGlovePlantID = PlantID::PLANTID_NULL;
	mApp->SetCursor(CURSOR_POINTER);
	mChallenge->ClearCursor();

	if (mTutorialState == TutorialState::TUTORIAL_LEVEL_1_PLANT_PEASHOOTER)
	{
		SetTutorialState(TutorialState::TUTORIAL_LEVEL_1_PICK_UP_PEASHOOTER);
	}
	else if (mTutorialState == TutorialState::TUTORIAL_LEVEL_2_PLANT_SUNFLOWER || mTutorialState == TutorialState::TUTORIAL_LEVEL_2_REFRESH_SUNFLOWER)
	{
		if ((!GetTutorialSeedPacket(SEED_SUNFLOWER) || !GetTutorialSeedPacket(SEED_SUNFLOWER)->CanPickUp()))
		{
			SetTutorialState(TutorialState::TUTORIAL_LEVEL_2_REFRESH_SUNFLOWER);
		}
		else
		{
			SetTutorialState(TutorialState::TUTORIAL_LEVEL_2_PICK_UP_SUNFLOWER);
		}
	}
	else if (mTutorialState == TutorialState::TUTORIAL_MORESUN_PLANT_SUNFLOWER || mTutorialState == TutorialState::TUTORIAL_MORESUN_REFRESH_SUNFLOWER)
	{
		if ((!GetTutorialSeedPacket(SEED_SUNFLOWER) || !GetTutorialSeedPacket(SEED_SUNFLOWER)->CanPickUp()))
		{
			SetTutorialState(TutorialState::TUTORIAL_MORESUN_REFRESH_SUNFLOWER);
		}
		else
		{
			SetTutorialState(TutorialState::TUTORIAL_MORESUN_PICK_UP_SUNFLOWER);
		}
	}
	else if (mTutorialState == TutorialState::TUTORIAL_SHOVEL_DIG)
	{
		SetTutorialState(TutorialState::TUTORIAL_SHOVEL_PICKUP);
	}
}

//0x412490
bool Board::CanInteractWithBoardButtons()
{
	if (mPaused || mApp->GetDialogCount() > 0)
		return false;

	if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_GLOVE
#ifdef _DS_MINIGAMES
		&& mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE
#endif
		)
		return true;

	if (mCursorObject->mCursorType == CursorType::CURSOR_TYPE_BUTTER 
#ifdef _MOBILE_MINIGAMES
		&& mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BUTTERED_POPCORN
#endif
		)
		return true;

	if (mCursorObject->mCursorType != CursorType::CURSOR_TYPE_NORMAL && 
		mCursorObject->mCursorType != CursorType::CURSOR_TYPE_HAMMER &&
		mCursorObject->mCursorType != CursorType::CURSOR_TYPE_COBCANNON_TARGET)
		return false;

	if (mChallenge->mChallengeState == ChallengeState::STATECHALLENGE_ZEN_FADING)
		return false;

	return mApp->mGameMode == GameMode::GAMEMODE_UPSELL || mApp->mCrazyDaveState == CrazyDaveState::CRAZY_DAVE_OFF;
}

//0x412540
void Board::MouseUp(int x, int y, int theClickCount)
{
    if(LawnFusion::HandleNativeSourcePaintingDrag210_41(this,x,y,true))return;
	if (mApp->mFusionRuntime) { mApp->mFusionRuntime->OnMouseUp(x + mX, y + mY, theClickCount); return; }
	Widget::MouseUp(x, y, theClickCount);
	if (mIgnoreMouseUp)
	{
		mIgnoreMouseUp = false;
		return;
	}

	if (mApp->IsScreenSaver())	return;

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED && mChallenge->MouseUp(x, y) && theClickCount > 0)
		return;

	const bool aRemoteInput = mApp->NetIsHost() && mApp->mNetManager &&
		mApp->mNetManager->GetRawActingPlayerSlot() > 0;
	const int aWideOffsetX = mApp->mDDInterface ? mApp->mDDInterface->mWideScreenOffsetX : 0;
	const int aWideOffsetY = mApp->mDDInterface ? mApp->mDDInterface->mWideScreenOffsetY : 0;
	const bool aRemoteLastStandButton = aRemoteInput && theClickCount > 0 &&
		RemoteLastStandButtonHitTest(this, x - aWideOffsetX, y - aWideOffsetY);
	if (CanInteractWithBoardButtons() && theClickCount > 0 &&
		(!aRemoteInput || aRemoteLastStandButton))
	{
		if (!aRemoteInput && mMenuButton->IsMouseOver() && !mApp->GetDialog(Dialogs::DIALOG_GAME_OVER) && !mApp->GetDialog(Dialogs::DIALOG_LEVEL_COMPLETE))
		{
			mMenuButton->mIsOver = false;
			mMenuButton->mIsDown = false;
			UpdateCursor();
			ClearCursor();
			if (mTutorialState == TutorialState::TUTORIAL_ZEN_GARDEN_COMPLETED)
			{
				mApp->FinishZenGardenToturial();
			}
			else if (mApp->mGameMode != GAMEMODE_CHALLENGE_ZEN_GARDEN && mApp->mGameMode != GAMEMODE_TREE_OF_WISDOM && mApp->mGameMode != GAMEMODE_UPSELL)
			{
				mApp->PlaySample(Sexy::SOUND_PAUSE);
				mApp->DoNewOptions(false);
			}
			else
			{
				mApp->mBoardResult = BoardResult::BOARDRESULT_QUIT;
				mApp->DoBackToMain();
			}
		}
		else if (mStoreButton && ((!aRemoteInput && mStoreButton->IsMouseOver()) || aRemoteLastStandButton))
		{
			if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
			{
				ClearAdviceImmediately();
				mApp->mZenGarden->OpenStore();
			}
			else if (mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM)
			{
				mChallenge->TreeOfWisdomOpenStore();
			}
			else if (mApp->IsLastStand())
			{
				mChallenge->mChallengeState = ChallengeState::STATECHALLENGE_LAST_STAND_ONSLAUGHT;
				mStoreButton->mBtnNoDraw = true;
				mStoreButton->mDisabled = true;
				mZombieCountDown = 10;
				mZombieCountDownStart = 10;
			}
			else if (mApp->mGameMode == GameMode::GAMEMODE_UPSELL)
			{
				if (mApp->mDRM)
				{
					mApp->mDRM->BuyGame();
				}
				mApp->DoBackToMain();
			}
		}
	}
}

void Board::ShowCoinBank(int theDuration)
{
	mCoinBankFadeCount = theDuration;
}

//0x4127A0
void Board::Pause(bool thePause)
{
	if (mPaused == thePause)
		return;

	mPaused = thePause;
	if (mApp->NetIsHost())
	{
		mApp->mNetManager->SendPauseState(thePause);
	}
	if (thePause && mApp->mPlayerInfo->mCoins > 0)
	{
		ShowCoinBank();
	}

	if (!thePause || mApp->mGameScene != GameScenes::SCENE_LEVEL_INTRO)
	{
		mApp->mSoundSystem->GamePause(thePause);
		if (!mApp->mMusic->mMusicInterface)
			mApp->mMusic->mMusicInterface = gSexyAppBase->mMusicInterface;
		mApp->mMusic->GameMusicPause(thePause);

#ifdef _REPLANTED_SPEED_CONTROL
		if (!thePause)
		{
			mPauseButton->mButtonImage = Sexy::IMAGE_PAUSE_BUTTON;
		}
#endif
	}
}

//0x412850
int Board::GetGraveStonesCount()
{
	int aCount = 0;

	GridItem* aGridItem = nullptr;
	while (IterateGridItems(aGridItem))
	{
		if (aGridItem->mGridItemType == GridItemType::GRIDITEM_GRAVESTONE)
		{
			aCount++;
		}
	}

	return aCount;
}

//0x412890
void Board::PickSpecialGraveStone()
{
	GridItem* aGridItem = nullptr;
	GridItem* aPicks[MAX_GRAVE_STONES];
	int aPickCount = 0;
	while (IterateGridItems(aGridItem))
	{
		if (aGridItem->mGridItemType == GridItemType::GRIDITEM_GRAVESTONE)
		{
			TOD_ASSERT(aPickCount < MAX_GRAVE_STONES);
			aPicks[aPickCount] = aGridItem;
			aPickCount++;
		}
	}

	if (aPickCount > 0)
	{
		((GridItem*)TodPickFromArray(aPicks, aPickCount))->mGridItemState = GridItemState::GRIDITEM_STATE_GRAVESTONE_SPECIAL;
	}
}

//0x4128F0
void Board::SpawnZombiesFromPool()
{
	if (mIceTrapCounter > 0)
		return;
	
	int aCount, aZombiePoints;
	if (mLevel == 21 || mLevel == 22 || mLevel == 31 || mLevel == 32)
	{
		aCount = 2;
		aZombiePoints = 3;
	}
	else if (mLevel == 23 || mLevel == 24 || mLevel == 25 || mLevel == 33 || mLevel == 34 || mLevel == 35)
	{
		aCount = 3;
		aZombiePoints = 5;
	}
	else
	{
		aCount = 3;
		aZombiePoints = 7;
	}
	
	int aGridArrayCount = 0;
	TodWeightedGridArray aGridArray[MAX_POOL_GRID_SIZE];
	for (int aGridX = 5; aGridX < MAX_GRID_SIZE_X; aGridX++)
	{
		for (int aGridY = 2; aGridY <= 3; aGridY++)
		{
			aGridArray[aGridArrayCount].mX = aGridX;
			aGridArray[aGridArrayCount].mY = aGridY;
			aGridArray[aGridArrayCount].mWeight = 10000;
			aGridArrayCount++;
			TOD_ASSERT(aGridArrayCount <= MAX_POOL_GRID_SIZE);
		}
	}

	if (aGridArrayCount < 0)
	{
		aGridArrayCount = 0;
	}
	for (int i = 0; i < aCount; i++)
	{
		TodWeightedGridArray* aGrid = TodPickFromWeightedGridArray(aGridArray, aGridArrayCount);
		aGrid->mWeight = 0;

		ZombieType aZombieType = PickGraveRisingZombieType(aZombiePoints);
		Zombie* aZombie = AddZombieInRow(aZombieType, aGrid->mY, mCurrentWave);
		if (aZombie == nullptr)
		{
			return;
		}

		aZombie->RiseFromGrave(aGrid->mX, aGrid->mY);
		aZombiePoints -= GetZombieDefinition(aZombieType).mZombieValue;
		if (aZombiePoints < 1)
		{
			aZombiePoints = 1;
		}
	}
}

//0x412A90
void Board::SetupBungeeDrop(BungeeDropGrid* theBungeeDropGrid)
{
	theBungeeDropGrid->mGridArrayCount = 0;
	for (int aGridX = 4; aGridX < MAX_GRID_SIZE_X; aGridX++)
	{
		for (int aGridY = 0; aGridY <= 4; aGridY++)
		{
			int aCount = theBungeeDropGrid->mGridArrayCount;
			theBungeeDropGrid->mGridArray[aCount].mX = aGridX;
			theBungeeDropGrid->mGridArray[aCount].mY = aGridY;
			theBungeeDropGrid->mGridArray[aCount].mWeight = 10000;
			theBungeeDropGrid->mGridArrayCount++;
			TOD_ASSERT(theBungeeDropGrid->mGridArrayCount <= LENGTH(theBungeeDropGrid->mGridArray));
		}
	}
}

//0x412B60
void Board::BungeeDropZombie(BungeeDropGrid* theBungeeDropGrid, ZombieType theZombieType)
{
	TodWeightedGridArray* aGrid = TodPickFromWeightedGridArray(theBungeeDropGrid->mGridArray, theBungeeDropGrid->mGridArrayCount);
	aGrid->mWeight = 1;

	Zombie* aBungeeZombie = AddZombie(ZombieType::ZOMBIE_BUNGEE, mCurrentWave);
	Zombie* aZombie = AddZombie(theZombieType, mCurrentWave);
	TOD_ASSERT(aBungeeZombie && aZombie);

	aBungeeZombie->BungeeDropZombie(aZombie, aGrid->mX, aGrid->mY);
}

//0x412C30
void Board::SpawnZombiesFromSky()
{
	if (mIceTrapCounter > 0)
		return;

	int aCount, aZombiePoints;
	if (mLevel == 41 || mLevel == 42)
	{
		aCount = 2;
		aZombiePoints = 3;
	}
	else if (mLevel == 43 || mLevel == 44 || mLevel == 45)
	{
		aCount = 3;
		aZombiePoints = 5;
	}
	else
	{
		aCount = 3;
		aZombiePoints = 7;
	}
	
	BungeeDropGrid aBungeeDropGrid;
	SetupBungeeDrop(&aBungeeDropGrid);
	if (aCount > aBungeeDropGrid.mGridArrayCount)
	{
		aCount = aBungeeDropGrid.mGridArrayCount;
	}

	if (aBungeeDropGrid.mGridArrayCount == 0 || aCount <= 0)
		return;

	for (int i = 0; i < aCount; i++)
	{
		ZombieType aZombieType = PickGraveRisingZombieType(aZombiePoints);
		BungeeDropZombie(&aBungeeDropGrid, aZombieType);
		aZombiePoints -= GetZombieDefinition(aZombieType).mZombieValue;
		if (aZombiePoints < 1)
		{
			aZombiePoints = 1;
		}
	}
}

//0x412CE0
void Board::SpawnZombiesFromGraves()
{
	// Ordinary source Day/Night owns every typed enemy birth. Stock grave/sky/
	// pool reinforcements are not source wave or controller dependencies.
	if (mApp->IsFusionSourceAdventure()) return;
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_WAR_AND_PEAS || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_WAR_AND_PEAS_2)
		return;

	if (StageHasRoof())
	{
		SpawnZombiesFromSky();
	}
	else if (StageHasPool())
	{
		SpawnZombiesFromPool();
		return;
	}
	
	int aZombiePoints = GetGraveStonesCount();
	GridItem* aGridItem = nullptr;
	while (IterateGridItems(aGridItem))
	{
		if (aGridItem->mGridItemType != GridItemType::GRIDITEM_GRAVESTONE || aGridItem->mGridItemCounter < 100)
		{
			continue;
		}
		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_GRAVE_DANGER && Rand(mNumWaves) > mCurrentWave)
		{
			continue;
		}
		
		ZombieType aZombieType = PickGraveRisingZombieType(aZombiePoints);
		Zombie* aZombie = AddZombie(aZombieType, mCurrentWave);
		if (aZombie == nullptr)
		{
			return;
		}

		aZombie->RiseFromGrave(aGridItem->mGridX, aGridItem->mGridY);
		aZombiePoints -= GetZombieDefinition(aZombieType).mZombieValue;
		if (aZombieType < 1)
		{
			aZombiePoints = 1;
		}
	}
}

//0x412E30
int Board::TotalZombiesHealthInWave(int theWaveIndex)
{
	int aTotalHealth = 0;
	Zombie* aZombie = nullptr;
	while (IterateZombies(aZombie))
	{
		if (aZombie->mFromWave == theWaveIndex && !aZombie->mMindControlled && !aZombie->IsDeadOrDying() &&
			aZombie->mZombieType != ZombieType::ZOMBIE_BUNGEE && aZombie->mRelatedZombieID == ZombieID::ZOMBIEID_NULL)
		{
			aTotalHealth += aZombie->mBodyHealth + aZombie->mHelmHealth + aZombie->mShieldHealth * 0.2f + aZombie->mFlyingHealth;
		}
	}
	return aTotalHealth;
}

//0x412EE0
void Board::RustleBushForZombie(Zombie* theZombie)
{
	if (!theZombie || theZombie->mRow < 0 || theZombie->mRow >= MAX_GRID_SIZE_Y ||
		mApp->mGameMode == GAMEMODE_CHALLENGE_INVISIGHOUL ||
		theZombie->mZombieType == ZOMBIE_BUNGEE || theZombie->mZombieType == ZOMBIE_DIGGER ||
		(StageHasFog() && mGridCelFog[8][theZombie->mRow] > 0)) return;
	Reanimation* aBush = mApp->ReanimationTryToGet(mBushesID[theZombie->mRow]);
	if (!aBush || aBush->mLoopCount <= 0) return;
	aBush->StartBlend(20);
	aBush->mLastFrameTime = 0.0f;
	aBush->mAnimTime = 0.0f;
	aBush->mLoopCount = 0;
	if (mApp->NetIsHost() && mApp->mNetManager)
	{
		NetBuffer anEvent;
		anEvent.WriteU8((uint8_t)theZombie->mRow);
		mApp->mNetManager->SendBoardEvent(anEvent, BOARDEV_BUSH_RUSTLE);
	}
}

void Board::SpawnZombieWave()
{
	mChallenge->SpawnZombieWave();
	if (mApp->IsBungeeBlitzLevel())
	{
		BungeeDropGrid aBungeeDropGrid;
		SetupBungeeDrop(&aBungeeDropGrid);
		for (int i = 0; i < MAX_ZOMBIES_IN_WAVE; i++)
		{
			ZombieType aZombieType = mZombiesInWave[mCurrentWave][i];
			if (aZombieType == ZombieType::ZOMBIE_INVALID)
				break;

			if (aZombieType == ZombieType::ZOMBIE_BUNGEE || aZombieType == ZombieType::ZOMBIE_ZAMBONI)
			{
				AddZombie(aZombieType, mCurrentWave);
			}
			else
			{
				BungeeDropZombie(&aBungeeDropGrid, aZombieType);
			}
		}
	}
	else
	{
		TOD_ASSERT(mCurrentWave >= 0 && mCurrentWave < MAX_ZOMBIE_WAVES && mCurrentWave < mNumWaves);
		const bool aFusionWave = mApp->IsFusionAdventure() && LawnFusion::IsNativeFusionBoard(this) &&
			mTutorialState == TUTORIAL_OFF && (mBackground == BACKGROUND_2_NIGHT || StageHasPool());
		bool aAllowFusionVehicle = aFusionWave && StageHasPool() && IsFlagWave(mCurrentWave);
		for (int i = 0; i < MAX_ZOMBIES_IN_WAVE; i++)
		{
			ZombieType aZombieType = mZombiesInWave[mCurrentWave][i];

			Zombie* aZombie = nullptr;

			if (aZombieType == ZombieType::ZOMBIE_INVALID)
			{
				break;
			}

			if (aZombieType == ZombieType::ZOMBIE_BOBSLED && !CanAddBobSled())
			{
				for (int i = 0; i < MAX_ZOMBIE_FOLLOWERS; i++)
				{
					aZombie = AddZombie(ZombieType::ZOMBIE_NORMAL, mCurrentWave);  // 生成 4 只普通僵尸以代替雪橇僵尸小队
				}
			}
			else if (aFusionWave)
			{
				// Convert the selected slot without changing wave size, lane RNG or ice-making Zambonis.
				const int aRow = PickRowForNewZombie(aZombieType, mCurrentWave);
				if (aRow < 0) continue;
				aZombie = LawnFusion::TrySpawnNativeAdventureWaveVariant(this, aZombieType, aRow, mCurrentWave, aAllowFusionVehicle);
				if (aAllowFusionVehicle)
					if (const auto* aData = LawnFusion::GetNativeSourceZombieData(aZombie); aData && (aData->kind == 14 || aData->kind == 18))
						aAllowFusionVehicle = false;
				if (!aZombie)
					aZombie = AddZombieInRow(aZombieType, aRow, mCurrentWave);
			}
			else
			{
				aZombie = AddZombie(aZombieType, mCurrentWave);
			}

			RustleBushForZombie(aZombie);
		}
	}

	if (mCurrentWave == mNumWaves - 1 && !mApp->IsContinuousChallenge())
	{
		mRiseFromGraveCounter = 210;
	}
	if (IsFlagWave(mCurrentWave))
	{
		mFlagRaiseCounter = FLAG_RAISE_TIME;
	}
	mCurrentWave++;
	mTotalSpawnedWaves++;
}

//0x4130D0
void Board::UpdateGameObjects()
{
    LawnFusion::Perf377::Scope perf377(LawnFusion::Perf377::Counter::GameObjects, LawnFusion::Perf377::Enabled() && LawnFusion::IsNativeFusionBoard(this));
    // Seven whole-loop intervals only; no per-entity timing or gameplay state.
    using Clock377=std::chrono::steady_clock;
    struct LoopTotals377
    {
        Board* board=nullptr;uint32_t epoch=0;uint64_t calls=0;
        Clock377::time_point started{};std::array<uint64_t,7> nanos{};
    };
    static LoopTotals377 loops377;
    const auto* context377=LawnFusion::Perf377::Enabled()&&LawnFusion::IsNativeFusionBoard(this)?LawnFusion::GetNativeContext(this):nullptr;
    const bool measure377=context377!=nullptr;
    auto boundary377=measure377?Clock377::now():Clock377::time_point{};
    if(measure377&&(loops377.board!=this||loops377.epoch!=context377->epoch))
    {loops377={};loops377.board=this;loops377.epoch=context377->epoch;loops377.started=boundary377;}
    const auto mark377=[&](size_t section)
    {
        if(!measure377)return;
        const auto now377=Clock377::now();
        loops377.nanos[section]+=uint64_t(std::chrono::duration_cast<std::chrono::nanoseconds>(now377-boundary377).count());
        boundary377=now377;
    };
    LawnFusion::UpdateNativePlantDisables363(this);
    LawnFusion::UpdateNativeFurnaceAwards41(this,.01f);
    LawnFusion::StepNativeSourcePumpinerChestWaits41(this);
    if(LawnFusion::IsNativeFusionBoard(this)){auto*sourceImagePairApp41=mApp;const auto sourceImagePairLifetime41=LawnFusion::GetNativeContextLifetimeSerial41(this);const auto*sourceImagePairContext41=LawnFusion::GetNativeContext(this);const auto sourceImagePairEpoch41=sourceImagePairContext41?sourceImagePairContext41->epoch:0;LawnFusion::StepNativeSourceVisualPlantPair41(this);if(sourceImagePairApp41->mBoard!=this||LawnFusion::GetNativeContextLifetimeSerial41(this)!=sourceImagePairLifetime41||!LawnFusion::GetNativeContext(this)||LawnFusion::GetNativeContext(this)->epoch!=sourceImagePairEpoch41)return;}
    LawnFusion::UpdateNativeSourcePotBuffs41(this);
    LawnFusion::UpdateNativeSourceDelayedActions41(this);
    LawnFusion::UpdateNativeTravelBuffCooldown369(this);
    mark377(0);
	Plant* aPlant = nullptr;
	while (mPlants.IterateNext(aPlant))
	{
		if (!aPlant->mDead) aPlant->Update();
	}

    mark377(1);
	Zombie* aZombie = nullptr;
	while (IterateZombies(aZombie))
	{
		aZombie->Update();

	}

	// PvP brain currency is shared by the zombie team.  Award it once on the
	// authoritative host for every plant that the simulation records as eaten.
	if (IsPvPMode() && !mApp->NetIsClient())
	{
		if (mPlantsEaten < mNetPvPLastPlantsEaten)
			mNetPvPLastPlantsEaten = mPlantsEaten;

		const int aPlantsEatenDelta = mPlantsEaten - mNetPvPLastPlantsEaten;
		if (aPlantsEatenDelta > 0)
		{
			const int64_t aRewardedBrains = (int64_t)mNetPvPBrains +
				(int64_t)aPlantsEatenDelta * PVP_BRAIN_REWARD_PER_PLANT;
			mNetPvPBrains = (int)(aRewardedBrains > 100000 ? 100000 : aRewardedBrains);
			mNetPvPLastPlantsEaten = mPlantsEaten;
		}
	}

    mark377(2);
	Projectile* aProjectile = nullptr;
	while (IterateProjectiles(aProjectile))
	{
		aProjectile->Update();
	}

    mark377(3);
	Coin* aCoin = nullptr;
	while (IterateCoins(aCoin))
	{
		aCoin->Update();
	}

    mark377(4);
	LawnMower* aLawnMower = nullptr;
	while (IterateLawnMowers(aLawnMower))
	{
		aLawnMower->Update();
	}

    mark377(5);
	/*mCursorPreview->Update();
	mCursorObject->Update();*/

	for (int i = 0; i < mSeedBank->mNumPackets; i++)
	{
		mSeedBank->mSeedPackets[i].Update();
	}
    mark377(6);
    if(measure377)
    {
        ++loops377.calls;
        const auto window377=std::chrono::duration_cast<std::chrono::milliseconds>(boundary377-loops377.started).count();
        if(window377>=1000)
        {
            const auto ms377=[&](size_t i){return loops377.nanos[i]/1000000.0;};
            LawnNet::NetTrace("FUSION_GAMEOBJECTS377 role=%s epoch=%u tick=%d npcs=%u projectiles=%u windowMs=%llu calls=%llu "
                "setupMs=%.3f plantsMs=%.3f zombiesPvpMs=%.3f projectilesMs=%.3f coinsMs=%.3f mowersMs=%.3f packetsMs=%.3f",
                mApp->NetIsClient()?"client":"host",loops377.epoch,mMainCounter,mZombies.mSize,mProjectiles.mSize,
                static_cast<unsigned long long>(window377),static_cast<unsigned long long>(loops377.calls),
                ms377(0),ms377(1),ms377(2),ms377(3),ms377(4),ms377(5),ms377(6));
            loops377.nanos={};loops377.calls=0;loops377.started=boundary377;
        }
    }
}

//0x413220
void Board::StopAllZombieSounds()
{
	Zombie* aZombie = nullptr;
	while (IterateZombies(aZombie))
	{
		aZombie->StopZombieSound();
	}
}

//0x413260
int Board::GetSurvivalFlagsCompleted()
{
	int aWavesPerFlag = GetNumWavesPerFlag();
	int aFlagsCompleted = mChallenge->mSurvivalStage * GetNumWavesPerSurvivalStage() / aWavesPerFlag;
	int aCurrentWave = mCurrentWave;
	if (IsFlagWave(aCurrentWave - 1) && mBoardFadeOutCounter < 0 && !mNextSurvivalStageCounter)
	{
		aCurrentWave -= 1;
	}
	return aCurrentWave / aWavesPerFlag + aFlagsCompleted;
}

//0x413320
void Board::SurvivalSaveScore()
{
	if (!mApp->IsSurvivalMode() && !mApp->IsLastStandEndless(mApp->mGameMode))
		return;

	int aFlagsCompleted = GetSurvivalFlagsCompleted();
	int& aFlagsRecord = mApp->mPlayerInfo->mChallengeRecords[mApp->GetCurrentChallengeIndex()];
	if (aFlagsCompleted > aFlagsRecord)
	{
		aFlagsRecord = aFlagsCompleted;
		mApp->WriteCurrentUserConfig();
	}
}

//0x413390
void Board::PuzzleSaveStreak()
{
	if (!mApp->IsEndlessIZombie(mApp->mGameMode) && !mApp->IsEndlessScaryPotter(mApp->mGameMode))
		return;

	int aStreak = mChallenge->mSurvivalStage + 1;
	int& aRecord = mApp->mPlayerInfo->mChallengeRecords[mApp->GetCurrentChallengeIndex()];
	if (aStreak > aRecord)
	{
		aRecord = aStreak;
		mApp->WriteCurrentUserConfig();
	}
}

//0x413400
void Board::ZombiesWon(Zombie* theZombie)
{
	if (mApp->mGameScene == GameScenes::SCENE_ZOMBIES_WON)
		return;

	ClearAdvice(AdviceType::ADVICE_NONE);
	mApp->mBoardResult = BoardResult::BOARDRESULT_LOST;

	Zombie* aZombie = nullptr;
	while (IterateZombies(aZombie))
	{
		if (aZombie == theZombie)
			continue;

		if (aZombie->GetZombieRect().mX < -50 || 
			aZombie->mZombiePhase == ZombiePhase::PHASE_RISING_FROM_GRAVE || 
			aZombie->mZombiePhase == ZombiePhase::PHASE_DANCER_RISING)
		{
			if ((aZombie->mZombieType == ZombieType::ZOMBIE_GARGANTUAR || aZombie->mZombieType == ZombieType::ZOMBIE_REDEYE_GARGANTUAR) && 
				aZombie->IsDeadOrDying() && aZombie->mPosX < 140)
			{
				aZombie->DieNoLoot();
			}
		}
	}
	SurvivalSaveScore();

	SexyString aGameOverMsg;
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM)
	{
		aGameOverMsg = _S("[ZOMBIQUARIUM_DEATH_MESSAGE]");
	}
	else if (mApp->IsLastStand())
	{
		SexyString aFlagStr = mApp->Pluralize(GetSurvivalFlagsCompleted(), _S("[ONE_FLAG]"), _S("[COUNT_FLAGS]"));
		aGameOverMsg = TodReplaceString(_S("[LAST_STAND_DEATH_MESSAGE]"), _S("{FLAGS}"), aFlagStr);
	}
	else if (mApp->IsEndlessIZombie(mApp->mGameMode) || mApp->IsEndlessScaryPotter(mApp->mGameMode))
	{
		aGameOverMsg = TodReplaceNumberString(_S("[ENDLESS_PUZZLE_DEATH_MESSAGE]"), _S("{STREAK}"), mChallenge->mSurvivalStage);
	}
	else if (mApp->IsIZombieLevel())
	{
		aGameOverMsg = _S("[I_ZOMBIE_DEATH_MESSAGE]");
	}
	else
	{
		mApp->mGameScene = GameScenes::SCENE_ZOMBIES_WON;
		if (theZombie)  // 原版此处没有对 theZombie 进行空指针判断，但加上判断后便允许绕过僵尸而直接调用游戏失败
		{
			theZombie->WalkIntoHouse();
		}

		ClearAdvice(AdviceType::ADVICE_NONE);
		mCutScene->StartZombiesWon();
		FreezeEffectsForCutscene(true);
		TutorialArrowRemove();
		UpdateCursor();
		return;
	}

	GameOverDialog* aGameOverDialog = new GameOverDialog(aGameOverMsg, true);
	mApp->AddDialog(Dialogs::DIALOG_GAME_OVER, aGameOverDialog);

	mApp->mMusic->StopAllMusic();
	StopAllZombieSounds();
	for (int i = (int)FoleyType::FOLEY_SUN; i < (int)FoleyType::NUM_FOLEY; i++)
	{
		mApp->mSoundSystem->StopFoley((FoleyType)i);
	}
	mApp->PlaySample(Sexy::SOUND_LOSEMUSIC);

	ReanimatorEnsureDefinitionLoaded(ReanimationType::REANIM_ZOMBIES_WON, true);
	Reanimation* aReanim = mApp->AddReanimation(-BOARD_OFFSET, 0, MakeRenderOrder(RenderLayer::RENDER_LAYER_SCREEN_FADE, 0, 0), ReanimationType::REANIM_ZOMBIES_WON);
	aReanim->mLoopType = ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD;
	aReanim->GetTrackInstanceByName("fullscreen")->mTrackColor = Color::Black;
	aReanim->SetFramesForLayer("anim_screen");

	mApp->EraseFile(GetSavedGameName(mApp->mGameMode, mApp->mPlayerInfo->mId));
}

//0x4138D0
bool Board::IsFinalScaryPotterStage()
{
	if (!mApp->IsScaryPotterLevel())
		return false;

	if (mApp->IsAdventureMode())
	{
		return mChallenge->mSurvivalStage == 2;
	}

#ifdef _MOBILE_MINIGAMES
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_VASEBREAKER)
		return mChallenge->mSurvivalStage == 2;
#endif
	
	return !mApp->IsEndlessScaryPotter(mApp->mGameMode);
}

//0x413920
bool Board::IsFinalSurvivalStage()
{
	if (!mApp->IsSurvivalMode())
		return false;

	int aFlags = GetNumWavesPerSurvivalStage() * (mChallenge->mSurvivalStage + 1) / GetNumWavesPerFlag();
	if (mApp->IsSurvivalNormal(mApp->mGameMode))
	{
		return aFlags >= 5;
	}
	if (mApp->IsSurvivalHard(mApp->mGameMode))
	{
		return aFlags >= 10;
	}

	return false;
}

bool Board::IsLastStandFinalStage()
{
	return mApp->IsLastStand() && mChallenge->mSurvivalStage == LAST_STAND_FLAGS - 1;
}

//0x4139E0
bool Board::IsSurvivalStageWithRepick()
{
	// coop endless modes use the stage-transition flow (repick only for S/ST,
	// controlled inside InitSurvivalStage)
	if (mApp->IsCoopEndlessMode(mApp->mGameMode))
		return true;
	return mApp->IsSurvivalMode() && !IsFinalSurvivalStage();
}

//0x413A10
bool Board::IsLastStandStageWithRepick()
{
	return mApp->IsLastStand() && !IsLastStandFinalStage();
}

//0x413A40
bool Board::HasLevelAwardDropped()
{
	return mLevelAwardSpawned || mNextSurvivalStageCounter > 0 || mBoardFadeOutCounter >= 0;
}

//0x413A70
void Board::UpdateSunSpawning()
{
    if(LawnFusion::IsNativeSourceConveyor308(this))return;
	if(LawnFusion::UpdateNativeSourceAdventureSun273(this))return;
	if (StageIsNight() ||
		HasLevelAwardDropped() || 
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_RAINING_SEEDS || 
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ICE || 
		mApp->mGameMode == GameMode::GAMEMODE_UPSELL ||
		mApp->mGameMode == GameMode::GAMEMODE_INTRO || 
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM || 
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN ||
		mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM || 
		mApp->IsLastStand() || 
#ifdef _DS_MINIGAMES
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE ||
#endif
#ifdef _MOBILE_MINIGAMES
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BUTTERED_POPCORN ||
#endif
		mApp->IsIZombieLevel() ||
		mApp->IsScaryPotterLevel() || 
		mApp->IsSquirrelLevel() || 
		HasConveyorBeltSeedBank() || 
		mTutorialState == TutorialState::TUTORIAL_SLOT_MACHINE_PULL)
		return;

	if (mTutorialState == TutorialState::TUTORIAL_LEVEL_1_PICK_UP_PEASHOOTER || mTutorialState == TutorialState::TUTORIAL_LEVEL_1_PLANT_PEASHOOTER)
	{
		if (mPlants.mSize == 0)
		{
			return;
		}
	}

	mSunCountDown--;
	if (mSunCountDown != 0)
		return;

	mNumSunsFallen++;
	mSunCountDown = min(SUN_COUNTDOWN_MAX, SUN_COUNTDOWN + mNumSunsFallen * 10) + Rand(SUN_COUNTDOWN_RANGE);
	mSunCountDown = GetPvPPlantInterval(mSunCountDown);
	CoinType aSunType = mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_SUNNY_DAY ? CoinType::COIN_LARGESUN : CoinType::COIN_SUN;
	AddCoin(RandRangeInt(100, 649), 60, aSunType, CoinMotion::COIN_MOTION_FROM_SKY);
}

//0x413C00
void Board::NextWaveComing()
{
	if (mCurrentWave + 1 == mNumWaves)
	{
		if (!IsSurvivalStageWithRepick() && !mApp->IsLastStand() && !mApp->IsContinuousChallenge())
		{
			mApp->AddReanimation(0, 30, MakeRenderOrder(RenderLayer::RENDER_LAYER_ABOVE_UI, 0, 0), ReanimationType::REANIM_FINAL_WAVE);
			mFinalWaveSoundCounter = 60;
		}
	}

	if (mCurrentWave == 0)
	{
		mApp->PlaySample(Sexy::SOUND_AWOOGA);
	}
	else if ((mApp->IsWhackAZombieLevel() && mCurrentWave == mNumWaves - 1) || IsFlagWave(mCurrentWave))
	{
		mApp->PlaySample(Sexy::SOUND_SIREN);
	}
}

//0x413D00
void Board::UpdateZombieSpawning()
{
	if(LawnFusion::UpdateNativeSourceAdventure273(this))return;
	if (const auto* aFusion = LawnFusion::GetNativeContext(this); aFusion && aFusion->validation) return;
	if (mApp->mGameMode == GameMode::GAMEMODE_UPSELL || mApp->mGameMode == GameMode::GAMEMODE_INTRO)
		return;
	if (mApp->mGameMode == GameMode::GAMEMODE_COOP_PVP)
		return;

	if (mFinalWaveSoundCounter > 0)
	{
		mFinalWaveSoundCounter--;
		if (mFinalWaveSoundCounter == 0)
		{
			mApp->PlaySample(Sexy::SOUND_FINALWAVE);
		}
	}

	if (mTutorialState == TutorialState::TUTORIAL_LEVEL_1_PICK_UP_PEASHOOTER || 
		mTutorialState == TutorialState::TUTORIAL_LEVEL_1_PLANT_PEASHOOTER ||
		mTutorialState == TutorialState::TUTORIAL_LEVEL_1_REFRESH_PEASHOOTER || 
		mTutorialState == TutorialState::TUTORIAL_SLOT_MACHINE_PULL)
		return;

	if (HasLevelAwardDropped())
		return;

	if (mRiseFromGraveCounter > 0)
	{
		mRiseFromGraveCounter--;
		if (mRiseFromGraveCounter == 0)
		{
			SpawnZombiesFromGraves();
		}
	}

	if (mHugeWaveCountDown > 0)
	{
		mHugeWaveCountDown--;
		if (mHugeWaveCountDown == 0)
		{
			ClearAdvice(AdviceType::ADVICE_HUGE_WAVE);
			NextWaveComing();
			mZombieCountDown = 1;
		}
		else
		{
			if (mHugeWaveCountDown == 725)
			{
				mApp->PlaySample(Sexy::SOUND_HUGE_WAVE);
			}
			else
			{
				if (mApp->mMusic->mCurMusicTune == MusicTune::MUSIC_TUNE_DAY_GRASSWALK || 
					mApp->mMusic->mCurMusicTune == MusicTune::MUSIC_TUNE_POOL_WATERYGRAVES || 
					mApp->mMusic->mCurMusicTune == MusicTune::MUSIC_TUNE_FOG_RIGORMORMIST ||
					mApp->mMusic->mCurMusicTune == MusicTune::MUSIC_TUNE_ROOF_GRAZETHEROOF /*||
					mApp->mMusic->mCurMusicTune == MusicTune::MUSIC_TUNE_GRASS_THE_MOON*/)
				{
					if (mHugeWaveCountDown == 400)
					{
						mApp->mMusic->StartBurst();
					}
				}
				else if (mApp->mMusic->mCurMusicTune == MusicTune::MUSIC_TUNE_NIGHT_MOONGRAINS)
				{
					if (mHugeWaveCountDown == 700)
					{
						mApp->mMusic->StartBurst();
					}
				}
				return;
			}
		}
	}

	if (mChallenge->UpdateZombieSpawning())
		return;

	if (mCurrentWave == mNumWaves)
	{
		if (IsFinalSurvivalStage())
		{
			return;
		}
		if (mApp->IsLastStand())
		{
			return;
		}
		if (!mApp->IsSurvivalMode() && !mApp->IsContinuousChallenge())
		{
			return;
		}
	}

	mZombieCountDown--;
	if (mCurrentWave == mNumWaves && mApp->IsSurvivalMode())
	{
		if (mZombieCountDown == 0)
		{
			FadeOutLevel();
		}
		return;
	}

	const int currentWaveHealth = TotalZombiesHealthInWave(mCurrentWave - 1);
	const bool isFinalWave = (mCurrentWave - 1 == mNumWaves);
	const bool isCurrentWaveWeakerThanNext = (currentWaveHealth <= mZombieHealthToNextWave);
	const bool isNextWaveFlag = IsFlagWave(mCurrentWave);
	bool canSkipWave = false;
	canSkipWave = isCurrentWaveWeakerThanNext && !isNextWaveFlag && mCurrentWave != 0;
	canSkipWave |= (mZombieHealthToNextWave == 0 && isFinalWave);
	canSkipWave |= (currentWaveHealth <= 0 && mCurrentWave != 0);

	if (mZombieCountDown > 200 && mZombieCountDownStart - mZombieCountDown > 400 && canSkipWave)
	{
		mZombieCountDown = 200;
	}
	if (mZombieCountDown == 5)
	{
		if (IsFlagWave(mCurrentWave))
		{
			ClearAdviceImmediately();
			DisplayAdviceAgain(_S("[ADVICE_HUGE_WAVE]"), MessageStyle::MESSAGE_STYLE_HUGE_WAVE, AdviceType::ADVICE_HUGE_WAVE);
			mHugeWaveCountDown = 750;
			return;
		}
		NextWaveComing();
	}
	if (mZombieCountDown == 0)
	{
		SpawnZombieWave();
		mZombieHealthWaveStart = TotalZombiesHealthInWave(mCurrentWave - 1);

		if (mCurrentWave == mNumWaves && mApp->IsSurvivalMode())
		{
			mZombieHealthToNextWave = 0;
			mZombieCountDown = ZOMBIE_COUNTDOWN_BEFORE_REPICK + 1;
		}
		else if (IsFlagWave(mCurrentWave) && (mApp->IsWallnutBowlingLevel() || mApp->IsLastStand()))
		{
			mZombieHealthToNextWave = 0;
			mZombieCountDown = mApp->IsLastStandEndless(mApp->mGameMode) ? ZOMBIE_COUNTDOWN_BEFORE_REPICK + 1 : ZOMBIE_COUNTDOWN_BEFORE_FLAG;
		}
		else
		{
			mZombieHealthToNextWave = RandRangeFloat(0.5f, 0.65f) * mZombieHealthWaveStart;
			if (mApp->IsLittleTroubleLevel() || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_COLUMN || mApp->IsLastStand() 
#ifdef _DS_MINIGAMES
				|| mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BOMB_ALL_TOGETHER
#endif
#ifdef _MOBILE_MINIGAMES
				|| mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BUTTERED_POPCORN
#endif
				)
			{
				mZombieCountDown = 750;
			}
			else
			{
				mZombieCountDown = ZOMBIE_COUNTDOWN + Rand(ZOMBIE_COUNTDOWN_RANGE);
			}
		}
		// Repick/final-stage transitions retain their stock lifecycle delay.
		if (!(mCurrentWave == mNumWaves && mApp->IsSurvivalMode()) &&
			!(IsFlagWave(mCurrentWave) && mApp->IsLastStandEndless(mApp->mGameMode)))
			mZombieCountDown = DifficultyInterval(mZombieCountDown, GetCoopDifficulty(), 350, 200);
		mZombieCountDownStart = mZombieCountDown;
	}
}

//0x414100
void Board::UpdateIce()
{
	for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
	{
		// tower defense: no ice trails on the road lawn
		if (IsTowerDefense() && mIceTimer[aRow])
		{
			mIceTimer[aRow] = 0;
			mIceMinX[aRow] = BOARD_ICE_START;
		}
		if (mIceTimer[aRow])
		{
			mIceTimer[aRow]--;
			TodParticleSystem* aParticleIce = mApp->ParticleTryToGet(mIceParticleID[aRow]);
			if (mIceTimer[aRow] == 0)
			{
				mIceMinX[aRow] = BOARD_ICE_START;
				if (aParticleIce)
				{
					aParticleIce->ParticleSystemDie();
				}
			}
			else
			{
				float aPosX = mIceMinX[aRow];
				float aPosY = GridToPixelY(8, aRow);
				if (aParticleIce)
				{
					for (int i = 0; i < aParticleIce->mParticleDef->mEmitterDefCount; ++i)
					{
						TodEmitterDefinition& aDef = aParticleIce->mParticleDef->mEmitterDefs[i];
						if (aDef.mEmitterBoxX.mCountNodes == 1)
							aDef.mEmitterBoxX.mNodes->mHighValue = BOARD_ICE_START - mIceMinX[aRow];
					}
					aParticleIce->SystemMove(aPosX, aPosY);
				}
				else
				{
					int aRenderPosition = MakeRenderOrder(RenderLayer::RENDER_LAYER_GROUND, aRow, 3);
					aParticleIce = mApp->AddTodParticle(aPosX, aPosY, aRenderPosition, ParticleEffect::PARTICLE_ICE_SPARKLE);
					for (int i = 0; i < aParticleIce->mParticleDef->mEmitterDefCount; ++i)
					{
						TodEmitterDefinition& aDef = aParticleIce->mParticleDef->mEmitterDefs[i];
						if (aDef.mEmitterBoxX.mCountNodes == 1)
							aDef.mEmitterBoxX.mNodes->mHighValue = BOARD_ICE_START - mIceMinX[aRow];
					}
					mIceParticleID[aRow] = mApp->ParticleGetID(aParticleIce);
				}
			}

			int anAlpha = ClampInt(mIceTimer[aRow] / 10, 0, 255);
			aParticleIce->OverrideColor(nullptr, Color(255, 255, 255, anAlpha));
		}
	}
}

//0x414270
void Board::UpdateProgressMeter()
{
	if (mApp->IsFinalBossLevel())
	{
		int maxHealth = 0;
		int currHealth = 0;
		bool isdeadordying = true;
		Zombie* aBossZombie = nullptr;
		while (IterateZombies(aBossZombie))
		{
			if (aBossZombie->mZombieType == ZOMBIE_BOSS)
			{
				maxHealth += aBossZombie->mBodyMaxHealth;
				currHealth += aBossZombie->mBodyHealth;
			}

			if (!aBossZombie->IsDeadOrDying())
				isdeadordying = false;
		}

		if (!isdeadordying)
		{
			mProgressMeterWidth = 150 * (maxHealth - currHealth) / (float)maxHealth;
		}
		else
		{
			mProgressMeterWidth = 150;
		}
	}
	else if (mCurrentWave != 0)
	{
		// 更新旗帜升起倒计时
		if (mFlagRaiseCounter > 0)
			mFlagRaiseCounter--;

		int aTotalWidth = 150;  // 可用于平均分配给每一小波的进度条总长度
		int aNumWavesPerFlag = GetNumWavesPerFlag();  // 本关卡中每相邻两个旗帜波之前的小波数量
		bool aHasFlags = ProgressMeterHasFlags();  // 进度条标注旗帜时，旗帜波占用更长的进度条
		if (aHasFlags)
		{
			aTotalWidth -= 12 * mNumWaves / aNumWavesPerFlag;  // 从每个旗帜波分割出 12 单位的长度
		}

		int aWaveLength = aTotalWidth / (mNumWaves - 1);  // 每一小波占用的进度条长度
		int aCurrentWaveLength = (mCurrentWave - 1) * aTotalWidth / (mNumWaves - 1);  // 当前波开始时的进度条长度
		int aNextWaveLength = mCurrentWave * aTotalWidth / (mNumWaves - 1);  // 下一波开始时的进度条长度
		if (aHasFlags)
		{
			int anExtraLength = mCurrentWave / aNumWavesPerFlag * 12;  // 归还已刷新的旗帜波分割的长度
			aCurrentWaveLength += anExtraLength;
			aNextWaveLength += anExtraLength;
		}

		// 根据倒计时初步计算当前波已经过的比例
		float aFraction = (mZombieCountDownStart - mZombieCountDown) / (float)mZombieCountDownStart;
		if (mZombieHealthToNextWave != -1)
		{
			// 取得本波僵尸的当前血量
			int aHealthCurrent = TotalZombiesHealthInWave(mCurrentWave - 1);
			// 取得（本波开始时的僵尸总血量 - 下一波刷新时的僵尸总血量），即：本波刷新需要对僵尸造成的伤害
			int aDamageTarget = mZombieHealthWaveStart - mZombieHealthToNextWave;  //开始时的血量 - 刷新时的血量
			if (aDamageTarget < 1)
			{
				aDamageTarget = 1;  // 需要的伤害至少为 1
			}
			// 再次以刷新血量计算一次当前波已经过的比例
			// 血量比例 = [目标伤害 - (当前血量 - 刷新血量)] / 目标伤害 = (目标伤害 - 仍需造成的伤害) / 目标伤害 = 当前伤害 / 目标伤害
			float aHealthFraction = (aDamageTarget - aHealthCurrent + mZombieHealthToNextWave) / (float)aDamageTarget;
			// 最终比例取上述二者的较大值
			aFraction = max(aHealthFraction, aFraction);
		}

		// 计算当前应当的进度条长度，并将长度的范围限定在 [1, 150] 之间
		int aLength = ClampInt(aCurrentWaveLength + FloatRoundToInt((aNextWaveLength - aCurrentWaveLength) * aFraction), 1, 150);
		// 取得当前实际与理论的进度条长度之差
		int aDelta = aLength - mProgressMeterWidth;
		// 当差值不超过一波的长度时，每 20cs 调整一次长度；否则，每 5cs 调整一次长度
		if ((aDelta > aWaveLength && (mMainCounter % 5 == 0)) || (aDelta > 0 && (mMainCounter % 20 == 0)))
		{
			mProgressMeterWidth++;
		}
	}
}

SeedPacket* Board::GetTutorialSeedPacket(SeedType theSeedType)
{
	if (!mSeedBank) return nullptr;
	if (!LawnFusion::IsNativeFusionBoard(this))
		return &mSeedBank->mSeedPackets[theSeedType == SEED_SUNFLOWER ? 1 : 0];
	SeedPacket* aFallback = nullptr;
	const int aLocalSlot = mApp->NetActive() && mApp->mNetManager ? mApp->mNetManager->GetMySlot() : 0;
	for (int i = 0; i < mSeedBank->mNumPackets; ++i)
	{
		auto* aPacket = &mSeedBank->mSeedPackets[i];
		const auto* aData = LawnFusion::GetNativePacketData(aPacket);
		if (!aData || aData->kind != (theSeedType == SEED_SUNFLOWER ? 1 : 0)) continue;
		if (aPacket->CanPickUp()) return aPacket;
		if (!aFallback || aData->owner == aLocalSlot) aFallback = aPacket;
	}
	return aFallback;
}

void Board::OnSeedPacketPickedUp(SeedType theSeedType)
{
	if ((mTutorialState == TutorialState::TUTORIAL_LEVEL_1_PICK_UP_PEASHOOTER || (LawnFusion::IsNativeFusionBoard(this) && mTutorialState == TutorialState::TUTORIAL_LEVEL_1_REFRESH_PEASHOOTER)))
	{
		SetTutorialState(TutorialState::TUTORIAL_LEVEL_1_PLANT_PEASHOOTER);
	}
	else if ((mTutorialState == TutorialState::TUTORIAL_LEVEL_2_PICK_UP_SUNFLOWER || (LawnFusion::IsNativeFusionBoard(this) && mTutorialState == TutorialState::TUTORIAL_LEVEL_2_REFRESH_SUNFLOWER)))
	{
		if (theSeedType == SeedType::SEED_SUNFLOWER)
		{
			SetTutorialState(TutorialState::TUTORIAL_LEVEL_2_PLANT_SUNFLOWER);
		}
		else
		{
			SetTutorialState(TutorialState::TUTORIAL_LEVEL_2_REFRESH_SUNFLOWER);
		}
	}
	else if ((mTutorialState == TutorialState::TUTORIAL_MORESUN_PICK_UP_SUNFLOWER || (LawnFusion::IsNativeFusionBoard(this) && mTutorialState == TutorialState::TUTORIAL_MORESUN_REFRESH_SUNFLOWER)))
	{
		if (theSeedType == SeedType::SEED_SUNFLOWER)
		{
			SetTutorialState(TutorialState::TUTORIAL_MORESUN_PLANT_SUNFLOWER);
		}
		else
		{
			SetTutorialState(TutorialState::TUTORIAL_MORESUN_REFRESH_SUNFLOWER);
		}
	}
	else if (mTutorialState == TutorialState::TUTORIAL_WHACK_A_ZOMBIE_PICK_SEED || mTutorialState == TutorialState::TUTORIAL_WHACK_A_ZOMBIE_BEFORE_PICK_SEED)
	{
		SetTutorialState(TutorialState::TUTORIAL_WHACK_A_ZOMBIE_COMPLETED);
	}
}

void Board::OnSeedPacketPlanted(SeedType theSeedType)
{
	// A committed remote Fusion placement is also proof that its packet was picked up.
	if (LawnFusion::IsNativeFusionBoard(this)) OnSeedPacketPickedUp(theSeedType);
	auto* aSunflowerPacket = GetTutorialSeedPacket(SEED_SUNFLOWER);
	// 设置教程状态相关
	if (mTutorialState == TutorialState::TUTORIAL_LEVEL_1_PLANT_PEASHOOTER)
	{
		SetTutorialState(mPlants.mSize >= 2 ? TutorialState::TUTORIAL_LEVEL_1_COMPLETED : TutorialState::TUTORIAL_LEVEL_1_REFRESH_PEASHOOTER);
	}
	else if (mTutorialState == TutorialState::TUTORIAL_LEVEL_2_PLANT_SUNFLOWER)
	{
		int aSunFlowersCount = CountSunFlowers();
		if (theSeedType == SeedType::SEED_SUNFLOWER && aSunFlowersCount == 2)
		{
			DisplayAdvice(_S("[ADVICE_MORE_SUNFLOWERS]"), MessageStyle::MESSAGE_STYLE_TUTORIAL_LEVEL2, AdviceType::ADVICE_NONE);
			if ((!aSunflowerPacket || !aSunflowerPacket->CanPickUp()))
			{
				SetTutorialState(TutorialState::TUTORIAL_LEVEL_2_REFRESH_SUNFLOWER);
			}
			else
			{
				SetTutorialState(TutorialState::TUTORIAL_LEVEL_2_PICK_UP_SUNFLOWER);
			}
		}
		else if (aSunFlowersCount >= 3)
		{
			SetTutorialState(TutorialState::TUTORIAL_LEVEL_2_COMPLETED);
		}
		else if ((!aSunflowerPacket || !aSunflowerPacket->CanPickUp()))
		{
			SetTutorialState(TutorialState::TUTORIAL_LEVEL_2_REFRESH_SUNFLOWER);
		}
		else
		{
			SetTutorialState(TutorialState::TUTORIAL_LEVEL_2_PICK_UP_SUNFLOWER);
		}
	}
	else if (mTutorialState == TutorialState::TUTORIAL_MORESUN_PLANT_SUNFLOWER)
	{
		if (CountSunFlowers() >= 3)
		{
			SetTutorialState(TutorialState::TUTORIAL_MORESUN_COMPLETED);
			DisplayAdvice(_S("[ADVICE_PLANT_SUNFLOWER5]"), MessageStyle::MESSAGE_STYLE_TUTORIAL_LATER, AdviceType::ADVICE_PLANT_SUNFLOWER5);
			mTutorialTimer = -1;
		}
		else if ((!aSunflowerPacket || !aSunflowerPacket->CanPickUp()))
		{
			SetTutorialState(TutorialState::TUTORIAL_MORESUN_REFRESH_SUNFLOWER);
		}
		else
		{
			SetTutorialState(TutorialState::TUTORIAL_MORESUN_PICK_UP_SUNFLOWER);
		}
	}
}

//0x4144E0
void Board::UpdateTutorial()
{
	if (mTutorialTimer > 0)
		mTutorialTimer--;

	if (mTutorialState == TutorialState::TUTORIAL_LEVEL_1_PICK_UP_PEASHOOTER && mTutorialTimer == 0)
	{
		DisplayAdvice(_S("[ADVICE_CLICK_PEASHOOTER]"), MessageStyle::MESSAGE_STYLE_TUTORIAL_LEVEL1_STAY, AdviceType::ADVICE_NONE);
		if (auto* aPacket = GetTutorialSeedPacket(SEED_PEASHOOTER))
			TutorialArrowShow(mSeedBank->mX + aPacket->mX + aPacket->mOffsetX, mSeedBank->mY + aPacket->mY);
		mTutorialTimer = -1;
	}
	else if (mTutorialState == TutorialState::TUTORIAL_LEVEL_2_PICK_UP_SUNFLOWER || 
		mTutorialState == TutorialState::TUTORIAL_LEVEL_2_PLANT_SUNFLOWER ||
		mTutorialState == TutorialState::TUTORIAL_LEVEL_2_REFRESH_SUNFLOWER)
	{
		if (mTutorialTimer == 0)
		{
			DisplayAdvice(_S("[ADVICE_PLANT_SUNFLOWER2]"), MessageStyle::MESSAGE_STYLE_TUTORIAL_LEVEL2, AdviceType::ADVICE_NONE);
			mTutorialTimer = -1;
		}
		else if (mZombieCountDown == 750 && mCurrentWave == 0)
		{
			DisplayAdvice(_S("[ADVICE_PLANT_SUNFLOWER3]"), MessageStyle::MESSAGE_STYLE_TUTORIAL_LEVEL2, AdviceType::ADVICE_NONE);
		}
	}
	else if (mTutorialState == TutorialState::TUTORIAL_MORESUN_PICK_UP_SUNFLOWER || 
		mTutorialState == TutorialState::TUTORIAL_MORESUN_PLANT_SUNFLOWER ||
		mTutorialState == TutorialState::TUTORIAL_MORESUN_REFRESH_SUNFLOWER)
	{
		if (mTutorialTimer == 0)
		{
			DisplayAdvice(_S("[ADVICE_PLANT_SUNFLOWER5]"), MessageStyle::MESSAGE_STYLE_TUTORIAL_LATER, AdviceType::ADVICE_PLANT_SUNFLOWER5);
			mTutorialTimer = -1;
		}
	}

	// 冒险模式初期关卡，检测到向日葵数量小于 3 时，进入“更多向日葵”的教程
	if (mApp->IsFirstTimeAdventureMode() && mLevel >= 3 && mLevel != 5 && mLevel <= 7 && mTutorialState == TutorialState::TUTORIAL_OFF &&
		mCurrentWave >= 5 && !gShownMoreSunTutorial && GetTutorialSeedPacket(SEED_SUNFLOWER) && GetTutorialSeedPacket(SEED_SUNFLOWER)->CanPickUp() && CountPlantByType(SeedType::SEED_SUNFLOWER) < 3)
	{
		TOD_ASSERT(!ChooseSeedsOnCurrentLevel() || LawnFusion::IsNativeFusionBoard(this));
		DisplayAdvice(_S("[ADVICE_PLANT_SUNFLOWER4]"), MessageStyle::MESSAGE_STYLE_TUTORIAL_LATER_STAY, AdviceType::ADVICE_NONE);
		gShownMoreSunTutorial = true;
		SetTutorialState(TutorialState::TUTORIAL_MORESUN_PICK_UP_SUNFLOWER);
		mTutorialTimer = 500;
	}
}

//0x414CB0
void Board::SetTutorialState(TutorialState theTutorialState)
{
	switch (theTutorialState)
	{
	case TutorialState::TUTORIAL_LEVEL_1_PICK_UP_PEASHOOTER:
		if (mPlants.mSize == 0)
		{
			auto* aPacket = GetTutorialSeedPacket(SEED_PEASHOOTER);
			float aPosX = mSeedBank->mX + (aPacket ? aPacket->mX + aPacket->mOffsetX : 0);
			float aPosY = mSeedBank->mY + (aPacket ? aPacket->mY : 0);
			TutorialArrowShow(aPosX, aPosY);
			DisplayAdvice(_S("[ADVICE_CLICK_SEED_PACKET]"), MessageStyle::MESSAGE_STYLE_TUTORIAL_LEVEL1_STAY, AdviceType::ADVICE_NONE);
		}
		else
		{
			DisplayAdvice(_S("[ADVICE_ENOUGH_SUN]"), MessageStyle::MESSAGE_STYLE_TUTORIAL_LEVEL1_STAY, AdviceType::ADVICE_NONE);
			mTutorialTimer = 400;
		}
		break;

	case TutorialState::TUTORIAL_LEVEL_1_PLANT_PEASHOOTER:
		mTutorialTimer = -1;
		TutorialArrowRemove();
		if (mPlants.mSize == 0)
		{
			DisplayAdvice(_S("[ADVICE_CLICK_ON_GRASS]"), MessageStyle::MESSAGE_STYLE_TUTORIAL_LEVEL1_STAY, AdviceType::ADVICE_NONE);
		}
		else
		{
			ClearAdvice(AdviceType::ADVICE_NONE);
		}
		break;

	case TutorialState::TUTORIAL_LEVEL_1_REFRESH_PEASHOOTER:
		DisplayAdvice(_S("[ADVICE_PLANTED_PEASHOOTER]"), MessageStyle::MESSAGE_STYLE_TUTORIAL_LEVEL1_STAY, AdviceType::ADVICE_NONE);
		mSunCountDown = 400;
		break;

	case TutorialState::TUTORIAL_LEVEL_1_COMPLETED:
		DisplayAdvice(_S("[ADVICE_ZOMBIE_ONSLAUGHT]"), MessageStyle::MESSAGE_STYLE_TUTORIAL_LEVEL1, AdviceType::ADVICE_NONE);
		mZombieCountDown = 99;
		mZombieCountDownStart = mZombieCountDown;
		break;

	case TutorialState::TUTORIAL_LEVEL_2_PICK_UP_SUNFLOWER:
	case TutorialState::TUTORIAL_MORESUN_PICK_UP_SUNFLOWER:
		if (auto* aPacket = GetTutorialSeedPacket(SEED_SUNFLOWER))
			TutorialArrowShow(mSeedBank->mX + aPacket->mX + aPacket->mOffsetX, mSeedBank->mY + aPacket->mY);
		break;

	case TutorialState::TUTORIAL_LEVEL_2_PLANT_SUNFLOWER:
	case TutorialState::TUTORIAL_LEVEL_2_REFRESH_SUNFLOWER:
	case TutorialState::TUTORIAL_MORESUN_PLANT_SUNFLOWER:
	case TutorialState::TUTORIAL_MORESUN_REFRESH_SUNFLOWER:
		TutorialArrowRemove();
		break;

	case TutorialState::TUTORIAL_LEVEL_2_COMPLETED:
		if (mCurrentWave == 0)
		{
			mZombieCountDown = 999;
			mZombieCountDownStart = mZombieCountDown;
		}
		break;

	case TutorialState::TUTORIAL_SLOT_MACHINE_PULL:
		DisplayAdvice(_S("[ADVICE_SLOT_MACHINE_PULL]"), MessageStyle::MESSAGE_STYLE_SLOT_MACHINE, AdviceType::ADVICE_SLOT_MACHINE_PULL);
		break;

	case TutorialState::TUTORIAL_SLOT_MACHINE_COMPLETED:
		ClearAdvice(AdviceType::ADVICE_SLOT_MACHINE_PULL);
		break;

	case TutorialState::TUTORIAL_SHOVEL_PICKUP:
	{
		DisplayAdvice(_S("[ADVICE_CLICK_SHOVEL]"), MessageStyle::MESSAGE_STYLE_HINT_STAY, AdviceType::ADVICE_NONE);
		Rect aShovelButtonRect = GetShovelButtonRect();
		int aPosX = aShovelButtonRect.mX + aShovelButtonRect.mWidth / 2 - 25;
		int aPosY = aShovelButtonRect.mY + aShovelButtonRect.mHeight - 65;
		TutorialArrowShow(aPosX, aPosY);
		break;
	}

	case TutorialState::TUTORIAL_SHOVEL_DIG:
		DisplayAdvice(_S("[ADVICE_CLICK_PLANT]"), MessageStyle::MESSAGE_STYLE_HINT_STAY, AdviceType::ADVICE_NONE);
		TutorialArrowRemove();
		break;

	case TutorialState::TUTORIAL_SHOVEL_KEEP_DIGGING:
		DisplayAdvice(_S("[ADVICE_KEEP_DIGGING]"), MessageStyle::MESSAGE_STYLE_HINT_STAY, AdviceType::ADVICE_NONE);
		break;

	case TutorialState::TUTORIAL_SHOVEL_COMPLETED:
		ClearAdvice(AdviceType::ADVICE_NONE);
		mCutScene->mCutsceneTime = 1500;
		mCutScene->mCrazyDaveDialogStart = 2410;
		break;
	}

	mTutorialState = theTutorialState;
}

//0x415920
bool Board::IsEndlessT()
{
	return mApp->mGameMode == GameMode::GAMEMODE_COOP_ENDLESS_T || mApp->mGameMode == GameMode::GAMEMODE_COOP_ENDLESS_ST;
}

int Board::GetCoopDifficulty()
{
	const DifficultyFamily aFamily = GetDifficultyFamily();
	return aFamily == DifficultyFamily::Waves || aFamily == DifficultyFamily::FiniteAmmo ||
		aFamily == DifficultyFamily::MatchThree || aFamily == DifficultyFamily::Whack ? GetModeDifficulty() : 1;
}

DifficultyFamily Board::GetDifficultyFamily() const
{
	if (mApp->IsWhackAZombieLevel()) return DifficultyFamily::Whack;
	if (mApp->IsFinalBossLevel()) return DifficultyFamily::Boss;
	if (mApp->IsScaryPotterLevel()) return DifficultyFamily::Vases;
	if (mApp->IsIZombieLevel()) return DifficultyFamily::IZombie;
	if (mApp->IsSquirrelLevel()) return DifficultyFamily::Squirrel;
	switch (mApp->mGameMode)
	{
	case GAMEMODE_CHALLENGE_ZEN_GARDEN:
	case GAMEMODE_TREE_OF_WISDOM:
	case GAMEMODE_UPSELL:
	case GAMEMODE_INTRO: return DifficultyFamily::NonCombat;
	case GAMEMODE_COOP_PVP: return DifficultyFamily::PvP;
	case GAMEMODE_CHALLENGE_BEGHOULED:
	case GAMEMODE_CHALLENGE_BEGHOULED_TWIST: return DifficultyFamily::MatchThree;
	case GAMEMODE_CHALLENGE_ZOMBIQUARIUM: return DifficultyFamily::Aquarium;
	case GAMEMODE_CHALLENGE_ICE: return DifficultyFamily::Scripted;
#ifdef _DS_MINIGAMES
	case GAMEMODE_CHALLENGE_BOMB_ALL_TOGETHER: return DifficultyFamily::FiniteAmmo;
#endif
	default: return DifficultyFamily::Waves;
	}
}

int Board::GetModeDifficulty() const
{
	if (!mApp->mNetManager || mApp->mGameMode == GAMEMODE_CHALLENGE_ZEN_GARDEN ||
		mApp->mGameMode == GAMEMODE_TREE_OF_WISDOM || mApp->mGameMode == GAMEMODE_INTRO ||
		mApp->mGameMode == GAMEMODE_UPSELL)
		return 1;
	return ClampInt(mApp->mNetManager->GetDifficulty(), 1, 10);
}

int Board::GetSeedPacketCost(const SeedPacket& thePacket) const
{
	if (thePacket.IsMysteryPending() || thePacket.mPacketType == SEED_NONE)
		return INT_MAX;
	if (const auto* aFusionPacket = LawnFusion::GetNativePacketData(&thePacket))
		return aFusionPacket->price;
	int aBase = const_cast<Board*>(this)->GetCurrentPlantCost(thePacket.mPacketType, thePacket.mImitaterType);
	const bool aPvP = mApp->mGameMode == GAMEMODE_COOP_PVP;
	const bool aZombiePacket = mChallenge->IsZombieSeedType(thePacket.mPacketType);
	if (aPvP && aZombiePacket) aBase /= 2;
	const int aSide = aZombiePacket ? PVP_SUPPORT_ZOMBIES : PVP_SUPPORT_PLANTS;
	const int aDiscount = GetPvPSupportStrength(aSide) * 200 / 1000;
	return DiscountedPacketCost(aBase, thePacket.mRandomDiscountLevel, aDiscount);
}

static bool BuildMysteryPool(const Board* theBoard, std::vector<int>& theOrdinary,
	std::vector<int>& theTargets, bool& theAllowImitater)
{
	LawnApp* anApp = theBoard->mApp;
	SeedChooserScreen* aChooser = anApp->mSeedChooserScreen;
	if (!aChooser) return false;
	for (int i = SEED_PEASHOOTER; i < NUM_SEEDS_IN_CHOOSER; ++i)
	{
		const SeedType aType = static_cast<SeedType>(i);
		if (aType == SEED_IMITATER || !anApp->SeedTypeAvailable(aType) ||
			aChooser->SeedNotAllowedToPick(aType) || aChooser->SeedNotAllowedDuringTrial(aType))
			continue;
		if (!aChooser->mChosenSeeds[i].mCrazyDavePicked) theOrdinary.push_back(i);
		if (aType < SEED_GATLINGPEA) theTargets.push_back(i);
	}
	theAllowImitater = anApp->SeedTypeAvailable(SEED_IMITATER) && !theTargets.empty() &&
		!aChooser->SeedNotAllowedToPick(SEED_IMITATER) && !aChooser->SeedNotAllowedDuringTrial(SEED_IMITATER) &&
		!aChooser->mChosenSeeds[SEED_IMITATER].mCrazyDavePicked;
	// A bounded smoke pool exercises overlap without exposing or seeding the
	// production RNG. Both preflight and the actual roll use this same builder.
	const char* aMysterySmoke = getenv("PVZ_COOP_SMOKE_MYSTERY");
	if (anApp->CoopSmokeActive() && anApp->mCoopSmokeManifest.mScenario == NETSMOKE_SCENARIO_ADVENTURE_8_SOAK &&
		aMysterySmoke && strcmp(aMysterySmoke, "1") == 0 && theOrdinary.size() >= 4)
	{
		theOrdinary.resize(4);
		theTargets = theOrdinary;
	}
	return true;
}

int Board::GetMysteryPoolCapacity() const
{
	std::vector<int> anOrdinary;
	std::vector<int> aTargets;
	bool anImitater = false;
	if (!BuildMysteryPool(this, anOrdinary, aTargets, anImitater)) return 0;
	return static_cast<int>(anOrdinary.size()) + (anImitater ? 1 : 0);
}

bool Board::ResolveMysteryPackets()
{
	mNetMysteryRevealIds.clear();
	if (mApp->NetIsClient() || mApp->mGameScene != SCENE_PLAYING)
		return false;
	std::vector<int> aPending[NET_MAX_PLAYERS];
	for (int i = 0; i < mSeedBank->mNumPackets; ++i)
	{
		const SeedPacket& aPacket = mSeedBank->mSeedPackets[i];
		if (!aPacket.IsMysteryPending()) continue;
		if (aPacket.mNetOwnerSlot >= NET_MAX_PLAYERS || aPacket.mNetId == 0)
			return false;
		aPending[aPacket.mNetOwnerSlot].push_back(i);
	}
	bool aHasPending = false;
	for (int i = 0; i < NET_MAX_PLAYERS; ++i) aHasPending |= !aPending[i].empty();
	if (!aHasPending) return true;
	SeedChooserScreen* aChooser = mApp->mSeedChooserScreen;
	if (!aChooser) return false;

	std::vector<int> anOrdinaryPool;
	std::vector<int> anImitaterTargets;
	bool anAllowImitater = false;
	if (!BuildMysteryPool(this, anOrdinaryPool, anImitaterTargets, anAllowImitater)) return false;
	// This engine is deliberately unrelated to the public board RNG/seed. It is
	// not created until PLAYING, so there is no hidden roll during the intro.
	std::vector<MysteryRoll> aRolls[NET_MAX_PLAYERS];
	try
	{
		if (mApp->CoopSmokeFailMysteryRngOnce())
			throw std::runtime_error("isolated mystery RNG smoke fault");
		std::random_device aDevice;
		std::seed_seq aSeed{ aDevice(), aDevice(), aDevice(), aDevice(), aDevice(), aDevice() };
		std::mt19937 anEngine(aSeed);
		for (int aSlot = 0; aSlot < NET_MAX_PLAYERS; ++aSlot)
			if (!RollMysteryDeck(anOrdinaryPool, anImitaterTargets, static_cast<int>(aPending[aSlot].size()),
				anAllowImitater, SEED_IMITATER, anEngine, aRolls[aSlot]))
				return false;
	}
	catch (const std::exception&)
	{
		NetTrace("mystery private RNG unavailable; no packets committed");
		return false;
	}

	// Commit only after every owner's pool has been validated and sampled.
	for (int aSlot = 0; aSlot < NET_MAX_PLAYERS; ++aSlot)
	{
		for (size_t j = 0; j < aPending[aSlot].size(); ++j)
		{
			SeedPacket& aPacket = mSeedBank->mSeedPackets[aPending[aSlot][j]];
			const uint8_t anOrigin = aPacket.mRandomDiscountLevel;
			aPacket.SetPacketType(static_cast<SeedType>(aRolls[aSlot][j].mType),
				static_cast<SeedType>(aRolls[aSlot][j].mImitater));
			aPacket.mRandomDiscountLevel = anOrigin;
			mNetMysteryRevealIds.push_back(aPacket.mNetId);
		}
	}
	NetTrace("mystery resolved scene=%d packets=%zu", static_cast<int>(mApp->mGameScene), mNetMysteryRevealIds.size());
	return true;
}

int Board::GetPvPSupportStrength(int theSide) const
{
	if (mApp->mGameMode != GAMEMODE_COOP_PVP || GetModeDifficulty() <= 1 ||
		mNetPvPBalance.mBeneficiary != theSide || mApp->mGameScene != SCENE_PLAYING ||
		mBoardFadeOutCounter >= 0 || mLevelComplete || mLevelAwardSpawned)
		return 0;
	return GameplayClamp(mNetPvPBalance.mStrength, 0, 1000);
}

int Board::GetPvPPlantInterval(int theStockInterval) const
{
	return PvPSupportedInterval(theStockInterval, GetPvPSupportStrength(PVP_SUPPORT_PLANTS));
}

float Board::GetPvPZombieSpeedMultiplier() const
{
	return 1.0f + GetPvPSupportStrength(PVP_SUPPORT_ZOMBIES) * 0.00015f;
}

void Board::ApplyPvPZombieSpawnHealth(Zombie* theZombie) const
{
	if (!theZombie || mApp->NetIsClient()) return;
	const int aStrength = GetPvPSupportStrength(PVP_SUPPORT_ZOMBIES);
	if (!aStrength) return;
	theZombie->mBodyHealth = PvPSpawnHealth(theZombie->mBodyHealth, aStrength);
	theZombie->mHelmHealth = PvPSpawnHealth(theZombie->mHelmHealth, aStrength);
	theZombie->mShieldHealth = PvPSpawnHealth(theZombie->mShieldHealth, aStrength);
	theZombie->mFlyingHealth = PvPSpawnHealth(theZombie->mFlyingHealth, aStrength);
}

void Board::UpdateEndlessWeather()
{
	if (!IsEndlessT() || mApp->NetIsClient() || mPaused ||
		mApp->mGameScene != SCENE_PLAYING || mBoardFadeOutCounter >= 0 ||
		mLevelComplete || mLevelAwardSpawned)
		return;

	const bool aWasNight = StageIsNight();
	if (mNetFogTimer > 0) --mNetFogTimer;
	if (mNetStormTimer > 0) --mNetStormTimer;
	if (mNetWeatherTimer > 0)
		--mNetWeatherTimer;
	if (mNetWeatherTimer == 0)
	{
		// Target changes every minute; the native night rules follow the
		// midpoint of the 250-tick visual transition below.
		mNetDayPhase = mNetDayPhase ? 0 : 1;
		mNetWeatherTimer = 6000;
		if (Rand(100) < 25)
		{
			if (mNetFogTimer == 0)
				memset(mGridCelFog, 0, sizeof(mGridCelFog));
			mNetFogTimer = 3000;
		}
		// The second independent roll permits simultaneous fog and storm.
		if (Rand(100) < 20)
		{
			if (mNetStormTimer == 0)
			{
				mNetStormFlashKind = 0;
				mNetStormFlashCounter = 0;
			}
			mNetStormTimer = 2000;
		}
	}

	if (mNetDayPhase)
		mNetNightBlend = (uint16_t)min(1000, mNetNightBlend + 4);
	else
		mNetNightBlend = (uint16_t)max(0, mNetNightBlend - 4);
	if (aWasNight != StageIsNight())
	{
		Plant* aPlant = nullptr;
		while (IteratePlants(aPlant))
			if (Plant::IsNocturnal(aPlant->mSeedType))
				aPlant->SetSleeping(!StageIsNight());
	}

	if (mNetStormTimer == 0)
	{
		mNetStormFlashKind = 0;
		mNetStormFlashCounter = 0;
	}
	else
	{
		if (mNetStormFlashCounter > 0) --mNetStormFlashCounter;
		if (mNetStormFlashCounter == 0)
		{
			// Preserve the native Stormy Night flash patterns/schedule in an
			// independent state, leaving survival/repick Challenge state intact.
			if (CountZombieByType(ZOMBIE_YETI))
				mNetStormFlashCounter = STORM_FLASH_TIME + RandRangeInt(200, 300);
			else
			{
				const int aMaxDuration = Rand(2) ? 400 : 750;
				mNetStormFlashCounter = STORM_FLASH_TIME + RandRangeInt(300, aMaxDuration);
			}
			mNetStormFlashKind = (uint8_t)RandRangeInt(1, 3);
		}
	}
	// Thunder is emitted once by the local presentation edge handler. The
	// host simulation never plays it in addition to that handler.
}

void Board::UpdateGame()
{
    LawnFusion::UpdateNativeSourcePlantDamageModifiers41(this);
    LawnFusion::UpdateNativeSourceCherryFastShoot41(this);
    LawnFusion::UpdateNativeSourceBloverPots41(this);
	UpdateEndlessWeather();
	UpdatePvP();
	UpdateGameObjects();
	if ((StageHasFog() || IsEndlessT()) && mFogBlownCountDown > 0)
	{
		float aMaxFogOffset = 1065.0f + 170 - LeftFogColumn() * 80.0f;
		if (mApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO)
		{
			mFogOffset = TodAnimateCurveFloat(200, 0, mFogBlownCountDown, aMaxFogOffset, 0, TodCurves::CURVE_EASE_OUT);
		}
		else if (mFogBlownCountDown < 2000)
		{
			mFogOffset = TodAnimateCurveFloat(2000, 0, mFogBlownCountDown, aMaxFogOffset, 0, TodCurves::CURVE_EASE_OUT);
		}
		else if (mFogOffset < aMaxFogOffset)
		{
			mFogOffset = TodAnimateCurveFloat(-5, aMaxFogOffset, mFogOffset * 1.1f, 0, aMaxFogOffset, TodCurves::CURVE_LINEAR);
		}
	}
	else if (IsEndlessT() && mFogBlownCountDown == 0)
	{
		// Blover's wind also expires between fog episodes. A stale offscreen
		// offset must not hide the next episode indefinitely.
		mFogOffset = 0.0f;
	}

	if (mApp->mGameScene != GameScenes::SCENE_PLAYING && !mCutScene->ShouldRunUpsellBoard())
		return;

	mMainCounter++;
	LawnFusion::UpdateNativeFireLight(this);
    LawnFusion::StepNativeSourceVector219_41(this);
    LawnFusion::UpdateNativeWorldRemainder269Board(this);
    LawnFusion::UpdateNativeSourceNpcDoom41(this);
	UpdateSunSpawning();
	UpdateZombieSpawning();
    LawnFusion::StepNativeSourceIceDoomFreeze41(this);
	UpdateIce();
	if (mIceTrapCounter > 0)
	{
		mIceTrapCounter--;
		if (mIceTrapCounter == 0)
		{
			TodParticleSystem* aPoolSparklyParticle = mApp->ParticleTryToGet(mPoolSparklyParticleID);
			if (aPoolSparklyParticle)
			{
				aPoolSparklyParticle->mDontUpdate = false;
			}
		}
	}

	if (mFogBlownCountDown > 0)
	{
		mFogBlownCountDown--;
	}

	if (mNukeCounter > 0)
	{
		mNukeCounter--;
	}

	if (mMainCounter == 1 && mApp->IsFirstTimeAdventureMode() && (mApp->IsFusionAdventure() || mApp->mPlayerInfo->GetLevel() <= 4))
	{
		if (mLevel == 1)
		{
			SetTutorialState(TutorialState::TUTORIAL_LEVEL_1_PICK_UP_PEASHOOTER);
		}
		else if (mLevel == 2)
		{
			SetTutorialState(TutorialState::TUTORIAL_LEVEL_2_PICK_UP_SUNFLOWER);
			DisplayAdvice(_S("[ADVICE_PLANT_SUNFLOWER1]"), MessageStyle::MESSAGE_STYLE_TUTORIAL_LEVEL2, AdviceType::ADVICE_NONE);
			mTutorialTimer = 500;
		}
	}

	UpdateProgressMeter();
}

void Board::Move(int theNewX,int theNewY)
{
    mCanonicalCameraX377=theNewX;
    Widget::Move(LawnFusion::ProjectNativeFusionFieldCamera377(this,theNewX),theNewY);
}

//0x415D40
void Board::Update()
{
    LawnFusion::Perf377::Scope perf377(LawnFusion::Perf377::Counter::BoardUpdate, LawnFusion::Perf377::Enabled() && LawnFusion::IsNativeFusionBoard(this));
	if (mApp->mFusionRuntime) { Widget::Update(); mApp->FusionTickNetwork(); MarkDirty(); return; }
	if (LawnFusion::IsNativeFusionBoard(this))
    {
        const int cameraX=LawnFusion::ProjectNativeFusionFieldCamera377(this,mCanonicalCameraX377);
        if(cameraX!=mX)Widget::Move(cameraX,mY);
        mApp->NativeFusionTickNetwork();LawnFusion::UpdateNativeBossRoom366(this);LawnFusion::UpdateNativeFusionChooserPreview377(this);
    }
	TodHesitationBracket aHesitation("Board::Update");

	// ---- co-op: the host owns gameplay, while clients still run the normal
	// visual/UI lifecycle (cutscene, preloading, layers and effects). ----
	if (mApp->NetIsClient())
	{
		Widget::Update();
		MarkDirty();
		mCutScene->Update();
		UpdateMousePosition();
		NetClientTick();
		UpdateEndlessWeatherPresentation();
		if (mApp->IsLastStand())
		{
			// The client does not run Challenge::Update.  Rebuild this one
			// presentation-only control from the host snapshot and tick it so hover
			// and press feedback remain live while clicks are forwarded to the host.
			mChallenge->LastStandUpdateButton();
			if (mStoreButton)
			{
				if (!mStoreButton->mBtnNoDraw)
					mStoreButton->mDisabled = !CanInteractWithBoardButtons() || mIgnoreMouseUp;
				mStoreButton->Update();
			}
		}
		UpdateLayers();
		if (!mPaused)
		{
			mApp->mEffectSystem->Update();
			mAdvice->Update();
			mMainCounter++;
			mEffectCounter++;
		}
		// Tick native text animation, then restore the source-owned message
		// lifetime. The client never advances the host tutorial clock itself.
		if(const auto* context=LawnFusion::GetNativeContext(this);context&&context->adventure.enabled)
			LawnFusion::PresentNativeFusionAdventureTutorial273(this,context->adventure.run);
		mCursorPreview->Update();
		mCursorObject->Update();
		mPrevMouseX = mApp->mWidgetManager->mLastMouseX;
		mPrevMouseY = mApp->mWidgetManager->mLastMouseY;
		return;
	}

	Widget::Update();
	MarkDirty();

	mCutScene->Update();
	UpdateMousePosition();

#ifdef _ALLOW_SWIPE
	if (mIsDown)
	{
		if (mHeldCounter < 0)
			mHeldCounter = 1;
		else if (mHeldCounter < 50)
			mHeldCounter++;

		if (mHeldStartX == -1 || mHeldStartY == -1)
		{
			mHeldStartX = mWidgetManager->mLastMouseX;
			mHeldStartY = mWidgetManager->mLastMouseY;
		}

		bool heldByTime = (mHeldCounter >= 50); 
		bool heldByMovement = false;

		int dx = mHeldStartX - mWidgetManager->mLastMouseX;
		int dy = mHeldStartY - mWidgetManager->mLastMouseY;
		heldByMovement = sqrt(dx * dx + dy * dy) >= 20;
		

		mHeld = heldByTime || heldByMovement;
		

		if (mHeld) {
			bool doUpdateCursor = false;

			if (mApp->mGameScene == GameScenes::SCENE_PLAYING)
			{
				HitResult aHitResult;
				MouseHitTest(mWidgetManager->mLastMouseX, mWidgetManager->mLastMouseY, &aHitResult);
				if (aHitResult.mObject && aHitResult.mObjectType == GameObjectType::OBJECT_TYPE_COIN)
				{
					Coin* aCoin = (Coin*)(aHitResult.mObject);
					if (aCoin && aCoin->mBoard)
					{
						aCoin->MouseDown(mWidgetManager->mLastMouseX, mWidgetManager->mLastMouseY, 1);
						doUpdateCursor = true;
					}
				}

				// Swiping really nerfs this level
				/*if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BUTTERED_POPCORN && mCursorObject->mCursorType != CursorType::CURSOR_TYPE_COBCANNON_TARGET)
				{
					Zombie* aZombie = nullptr;
					Zombie* aTopZombie = nullptr;
					while (IterateZombies(aZombie)) {
						if (!aZombie->IsDeadOrDying() && aZombie->mButteredCounter == 0) {
							Rect aZombieRect = aZombie->GetZombieRect();
							if (GetCircleRectOverlap(mWidgetManager->mLastMouseX, mWidgetManager->mLastMouseY, 45, aZombieRect)) {
								if (aTopZombie == nullptr || aZombie->mRenderOrder >= aTopZombie->mRenderOrder) {
									aTopZombie = aZombie;
								}
							}
						}
					}

					if (aTopZombie) {
						mApp->PlayFoley(FOLEY_BUTTER);
						aTopZombie->ApplyButter();
						doUpdateCursor = true;
					}
				}*/
			}

			if (doUpdateCursor) UpdateCursor();
		}
	}
	else if (mHeld)
	{
		mHeldStartX = -1;
		mHeldStartY = -1;
		mHeldCounter = -1;
		mHeld = false;

		bool doUpdateCursor = false;

		CursorType aCursor = mCursorObject->mCursorType;
		if (aCursor == CursorType::CURSOR_TYPE_COBCANNON_TARGET)
		{
			MouseDownCobcannonFire(mWidgetManager->mLastMouseX, mWidgetManager->mLastMouseY, 1);
			doUpdateCursor = true;
		}
		else if (aCursor == CursorType::CURSOR_TYPE_SHOVEL ||
			aCursor == CursorType::CURSOR_TYPE_WATERING_CAN ||
			aCursor == CursorType::CURSOR_TYPE_FERTILIZER ||
			aCursor == CursorType::CURSOR_TYPE_BUG_SPRAY ||
			aCursor == CursorType::CURSOR_TYPE_PHONOGRAPH ||
			aCursor == CursorType::CURSOR_TYPE_CHOCOLATE ||
			aCursor == CursorType::CURSOR_TYPE_GLOVE ||
			aCursor == CursorType::CURSOR_TYPE_MONEY_SIGN ||
			aCursor == CursorType::CURSOR_TYPE_WHEEELBARROW ||
			aCursor == CursorType::CURSOR_TYPE_TREE_FOOD)
		{
			MouseDownWithTool(mWidgetManager->mLastMouseX, mWidgetManager->mLastMouseY, 1, aCursor);
			doUpdateCursor = true;
		}
		else if (IsPlantInCursor())
		{
			MouseDownWithPlant(mWidgetManager->mLastMouseX, mWidgetManager->mLastMouseY, 1);
			doUpdateCursor = true;
		}

		if (doUpdateCursor) UpdateCursor();
	}
	else
	{
		mHeldStartX = -1;
		mHeldStartY = -1;
	}
#endif

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
	{
		mApp->mZenGarden->ZenGardenUpdate();
	}
	if (IsScaryPotterDaveTalking())
	{
		mApp->UpdateCrazyDave();
	}

	if (mPaused)
	{
		mChallenge->Update();
		mCursorPreview->mVisible = false;
		mCursorObject->mVisible = false;
		if (mApp->NetIsHost())
			NetHostTick(); // keep sending state while paused
		return;
	}

	if (mTimeStopCounter > 0)
	{
		if (mApp->NetIsHost())
			NetHostTick();
		return;
	}

	bool aDisabled = !CanInteractWithBoardButtons() || mIgnoreMouseUp;
	if (!mMenuButton->mBtnNoDraw)
	{
		mMenuButton->mDisabled = aDisabled;
	}
	mMenuButton->Update();
	if (mStoreButton)
	{
		mStoreButton->mDisabled = aDisabled;
		mStoreButton->Update();
	}
	
	if (mCobCannonCursorDelayCounter > 0)
	{
		mCobCannonCursorDelayCounter--;
	}
	if (mOutOfMoneyCounter > 0)
	{
		mOutOfMoneyCounter--;
	}
	if (mShakeCounter > 0)
	{
		mShakeCounter--;
		if (mShakeCounter == 0)
		{
			mX = 0;
			mY = 0;
		}
		else
		{
			if (!Rand(3))
			{
				mShakeAmountX = -mShakeAmountX;
			}
			mX = TodAnimateCurve(12, 0, mShakeCounter, 0, mShakeAmountX, TodCurves::CURVE_BOUNCE);
			mY = TodAnimateCurve(12, 0, mShakeCounter, 0, mShakeAmountY, TodCurves::CURVE_BOUNCE);
		}
	}
	if (mCoinBankFadeCount > 0 && mApp->GetDialog(Dialogs::DIALOG_PURCHASE_PACKET_SLOT) == nullptr)
	{
		mCoinBankFadeCount--;
	}

	UpdateLayers();
	
	int aUpdateCount = 1;

#ifdef _REPLANTED_SPEED_CONTROL
	if (mQECounter > 0)
		mQECounter--;

	mTicks++;

	if (mAllowSpeedMod && !mLevelAwardSpawned && mApp->mGameScene == GameScenes::SCENE_PLAYING)
	{
		switch (mSpeedMod)
		{
		case SpeedMod::SPEED_SLOWMO:
			++mSlowMoCounter;
			if (mSlowMoCounter < 4)
				aUpdateCount = 0;
			else
				mSlowMoCounter = 0;
			break;

		case SpeedMod::SPEED_SLOW:
			++mSlowMoCounter;
			if (mSlowMoCounter < 2)
				aUpdateCount = 0;
			else
				mSlowMoCounter = 0;
			break;

		case SpeedMod::SPEED_NORMAL:
			aUpdateCount = 1;
			break;

		case SpeedMod::SPEED_FAST:
			aUpdateCount = 1; // 1.5x
			break;

		case SpeedMod::SPEED_VERY_FAST:
			aUpdateCount = 2; // 2.0x
			break;

		case SpeedMod::SPEED_SONIC:
			aUpdateCount = 2; // 2.5x
			break;
		}

		if ((mTicks & 1) == 0 && (mSpeedMod == SpeedMod::SPEED_FAST || mSpeedMod == SpeedMod::SPEED_SONIC))
		{
			aUpdateCount++;
		}
	}
#endif

	for (int i = 0; i < aUpdateCount; i++)
	{
		mApp->mEffectSystem->Update();
		mAdvice->Update();
		UpdateTutorial();
		mEffectCounter++;
		if (StageHasPool() && !mIceTrapCounter && mApp->mGameScene != GameScenes::SCENE_ZOMBIES_WON && !mCutScene->IsSurvivalRepick())
		{
			mApp->mPoolEffect->mPoolCounter++;
		}
		if (mBackground == BackgroundType::BACKGROUND_3_POOL && mPoolSparklyParticleID == ParticleSystemID::PARTICLESYSTEMID_NULL && mDrawCount > 0)
		{
			int aRenderPosition = MakeRenderOrder(RenderLayer::RENDER_LAYER_GROUND, 2, 0);
			TodParticleSystem* aPoolParticle = mApp->AddTodParticle(450, 295, aRenderPosition, ParticleEffect::PARTICLE_POOL_SPARKLY);
			mPoolSparklyParticleID = mApp->ParticleGetID(aPoolParticle);
		}

		/*for (auto it = mLightSourceV.begin(); it != mLightSourceV.end(); ) {
			int& value = it->first;

			--value;
			if (value <= 0) {
				it = mLightSourceV.erase(it);
			}
			else {
				++it;
			}
		}*/

		UpdateGridItems();
		UpdateFwoosh();
		UpdateGame();
		UpdateFog();
		mChallenge->Update();
		UpdateLevelEndSequence();
	}
	UpdateEndlessWeatherPresentation();
	mCursorPreview->Update();
	mCursorObject->Update();
	mPrevMouseX = mApp->mWidgetManager->mLastMouseX;
	mPrevMouseY = mApp->mWidgetManager->mLastMouseY;

	// co-op host: broadcast state after this tick's simulation
	if (mApp->NetIsHost())
		NetHostTick();
}

//0x416080
void Board::UpdateLayers()
{
	if (mWidgetManager)
	{
		mWidgetManager->MarkAllDirty();

		for (DialogList::iterator anIter = mApp->mDialogList.begin(); anIter != mApp->mDialogList.end(); ++anIter)
		{
			Dialog* aDialog = *anIter;
			mWidgetManager->BringToFront(aDialog);
			aDialog->MarkDirty();
		}
	}
}

//0x416110
bool Board::RowCanHaveZombies(int theRow)
{
	if (theRow < 0 || theRow >= MAX_GRID_SIZE_Y)
		return false;

	return (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_RESODDED && theRow <= 4) || mPlantRow[theRow] != PlantRowType::PLANTROW_DIRT;
}

int Board::GetIceZPos(int theRow)
{
	return MakeRenderOrder(RenderLayer::RENDER_LAYER_GROUND, theRow, 2);
}

//0x416140
void Board::DrawIce(Graphics* g, int theGridY)
{
	g->PushState();
	g->ClearClipRect();
	int aPosY = GridToPixelY(8, theGridY) + 20;
	int aHeight = Sexy::IMAGE_ICE->GetHeight();
	int aWidth = Sexy::IMAGE_ICE->GetWidth();
	int anAlpha = ClampInt(255 * mIceTimer[theGridY] / 10, 0, 255);
	if (anAlpha < 255)
	{
		g->SetColorizeImages(true);
		g->SetColor(Color(255, 255, 255, anAlpha));
	}

	int aBeginningX = mIceMinX[theGridY] + 13, aDeltaX;
	for (int aPosX = aBeginningX; aPosX < BOARD_WIDTH; aPosX += aDeltaX)
	{
		if (aPosX == aBeginningX)
		{
			aDeltaX = (BOARD_WIDTH - aBeginningX) % aWidth;
			if (!aDeltaX) aDeltaX = aWidth;
		}
		else aDeltaX = aWidth;
		Rect aRepeatSrcRect(aWidth - aDeltaX, 0, aDeltaX, aHeight);
		Rect aRepeatDstRect(aPosX, aPosY, aDeltaX, aHeight);
		g->DrawImage(Sexy::IMAGE_ICE, aRepeatDstRect, aRepeatSrcRect);
	}
	g->DrawImage(Sexy::IMAGE_ICE_CAP, mIceMinX[theGridY], aPosY);
	g->PopState();
}

//0x416290
void Board::DrawBackdrop(Graphics* g)
{
	Image* aBgImage = nullptr;
	switch (mBackground)
	{
	case BackgroundType::BACKGROUND_1_DAY:				aBgImage = Sexy::IMAGE_BACKGROUND1;						break;
	case BackgroundType::BACKGROUND_2_NIGHT:			aBgImage = Sexy::IMAGE_BACKGROUND2;						break;
	case BackgroundType::BACKGROUND_3_POOL:				aBgImage = Sexy::IMAGE_BACKGROUND3;						break;
	case BackgroundType::BACKGROUND_4_FOG:				aBgImage = Sexy::IMAGE_BACKGROUND4;						break;
	case BackgroundType::BACKGROUND_5_ROOF:				aBgImage = Sexy::IMAGE_BACKGROUND5;						break;
	case BackgroundType::BACKGROUND_6_BOSS:				aBgImage = Sexy::IMAGE_BACKGROUND6BOSS;					break;
	case BackgroundType::BACKGROUND_MUSHROOM_GARDEN:	aBgImage = Sexy::IMAGE_BACKGROUND_MUSHROOMGARDEN;		break;
	case BackgroundType::BACKGROUND_GREENHOUSE:			aBgImage = Sexy::IMAGE_BACKGROUND_GREENHOUSE;			break;
	case BackgroundType::BACKGROUND_ZOMBIQUARIUM:		aBgImage = Sexy::IMAGE_AQUARIUM1;						break;
	case BackgroundType::BACKGROUND_TREEOFWISDOM:		aBgImage = nullptr;										break;
	case BackgroundType::BACKGROUND_6:					aBgImage = Sexy::IMAGE_BACKGROUND6;						break;
	default:											TOD_ASSERT();											break;
	}
	if (IsEndlessT())
		aBgImage = Sexy::IMAGE_BACKGROUND1;
	static Board* aLastTracedBoard = nullptr;
	static int aBackdropTraceCount = 0;
	if (aLastTracedBoard != this)
	{
		aLastTracedBoard = this;
		aBackdropTraceCount = 0;
	}
	if (mApp->NetIsClient() && aBackdropTraceCount < 5)
	{
		LawnNet::NetTrace("DrawBackdrop sample=%d board=%p background=%d image=%p imageSize=%dx%d level=%d firstAdventure=%d scene=%d",
			aBackdropTraceCount, (void*)this, (int)mBackground, (void*)aBgImage,
			aBgImage ? aBgImage->GetWidth() : 0, aBgImage ? aBgImage->GetHeight() : 0,
			mLevel, mApp->IsFirstTimeAdventureMode() ? 1 : 0, (int)mApp->mGameScene);
		aBackdropTraceCount++;
	}

	const bool aNativeFusionField = LawnFusion::IsNativeFusionBoard(this) && LawnFusion::DrawNativeFusionField(g, this,
			mApp->mNetManager && mApp->mNetManager->mConfig.mFusionClassicField);
	if (aNativeFusionField)
	{
		// The shared native board/camera and entities are identical for both skins.
	}
	else if (mLevel == 1 && mApp->IsFirstTimeAdventureMode() /*&& mApp->mPlayerLevelRef <= 4*/)
	{
		g->DrawImageF(Sexy::IMAGE_BACKGROUND1UNSODDED, -BOARD_OFFSET + WIDESCREEN_OFFSETX, WIDESCREEN_OFFSETY);
		int aWidth = TodAnimateCurve(0, 1000, mSodPosition, 0, Sexy::IMAGE_SOD1ROW->GetWidth(), TodCurves::CURVE_LINEAR);
		Rect aSrcRect(0, 0, aWidth, Sexy::IMAGE_SOD1ROW->GetHeight());
		g->DrawImageF(Sexy::IMAGE_SOD1ROW, 239 - BOARD_OFFSET, 265, aSrcRect);
	}
	else if ((((mLevel == 2 || mLevel == 3) && mApp->IsFirstTimeAdventureMode()) || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_RESODDED) /*&& mApp->mPlayerLevelRef <= 4*/)
	{
		g->DrawImageF(Sexy::IMAGE_BACKGROUND1UNSODDED, -BOARD_OFFSET + WIDESCREEN_OFFSETX, WIDESCREEN_OFFSETY);
		g->DrawImageF(Sexy::IMAGE_SOD1ROW, 239 - BOARD_OFFSET, 265);
		int aWidth = TodAnimateCurve(0, 1000, mSodPosition, 0, Sexy::IMAGE_SOD3ROW->GetWidth(), TodCurves::CURVE_LINEAR);
		Rect aSrcRect(0, 0, aWidth, Sexy::IMAGE_SOD3ROW->GetHeight());
		g->DrawImageF(Sexy::IMAGE_SOD3ROW, 235 - BOARD_OFFSET, 149, aSrcRect);
	}
	else if (mLevel == 4 && mApp->IsFirstTimeAdventureMode() /*&& mApp->mPlayerLevelRef <= 4*/)
	{
		g->DrawImageF(Sexy::IMAGE_BACKGROUND1UNSODDED, -BOARD_OFFSET + WIDESCREEN_OFFSETX, WIDESCREEN_OFFSETY);
		g->DrawImageF(Sexy::IMAGE_SOD3ROW, 235 - BOARD_OFFSET, 149);
		int aWidth = TodAnimateCurve(0, 1000, mSodPosition, -WIDESCREEN_OFFSETX, 773 - WIDESCREEN_OFFSETX, TodCurves::CURVE_LINEAR);
		Rect aSrcRect(232, 0, aWidth, Sexy::IMAGE_BACKGROUND1->GetHeight());
		g->DrawImageF(Sexy::IMAGE_BACKGROUND1, 232 - BOARD_OFFSET + WIDESCREEN_OFFSETX, WIDESCREEN_OFFSETY, aSrcRect);
	}
	else if (aBgImage)
	{
		if (aBgImage == Sexy::IMAGE_BACKGROUND_MUSHROOMGARDEN || aBgImage == Sexy::IMAGE_BACKGROUND_GREENHOUSE || aBgImage == Sexy::IMAGE_AQUARIUM1)
		{
			g->DrawImageF(aBgImage, WIDESCREEN_OFFSETX, WIDESCREEN_OFFSETY);
		}
		else if (aBgImage == Sexy::IMAGE_BACKGROUND6)
		{
			g->DrawImageF(aBgImage, -BOARD_OFFSET, 0);
		}
		else
		{
			g->DrawImageF(aBgImage, -BOARD_OFFSET + WIDESCREEN_OFFSETX, WIDESCREEN_OFFSETY);
			if (IsEndlessT() && Sexy::IMAGE_BACKGROUND2)
			{
				const float aBlend = mNetWeatherPresentationInitialized ? mNetVisualNightBlend : mNetNightBlend;
				g->PushState();
				g->SetColorizeImages(true);
				g->SetColor(Color(255, 255, 255, ClampInt((int)(aBlend * 255.0f / 1000.0f + 0.5f), 0, 255)));
				g->DrawImageF(Sexy::IMAGE_BACKGROUND2, -BOARD_OFFSET + WIDESCREEN_OFFSETX, WIDESCREEN_OFFSETY);
				g->PopState();
			}
		}
	}

	// tower defense road (dug-up lawn), drawn under all game objects
	NetDrawTowerDefensePath(g);

	if (mApp->mGameScene == GameScenes::SCENE_ZOMBIES_WON)
	{
		DrawHouseDoorBottom(g);
	}

	if (StageHasPool() && !(aNativeFusionField && (mBackground == BACKGROUND_3_POOL||mBackground == BACKGROUND_4_FOG)))
	{
		mApp->mPoolEffect->PoolEffectDraw(g, StageIsNight());
	}

	if (mTutorialState == TutorialState::TUTORIAL_LEVEL_1_PLANT_PEASHOOTER)
	{
		g->PushState();
		g->SetColorizeImages(true);
		g->SetColor(GetFlashingColor(mMainCounter, 75));
		g->DrawImageF(Sexy::IMAGE_SOD1ROW, 239 - BOARD_OFFSET, 265);
		g->PopState();
	}
	mChallenge->DrawBackdrop(g);
	LawnFusion::DrawNativeFusionChooserPreview377(g, this);
	if (mApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO && StageHasGraveStones())
	{
		g->DrawImageF(Sexy::IMAGE_NIGHT_GRAVE_GRAPHIC, 1092, 30); // Y: 40
	}
}

//0x416690
bool RenderItemSortFunc(const RenderItem& theItem1, const RenderItem& theItem2)
{
	if (theItem1.mZPos == theItem2.mZPos)
	{
		return theItem1.mGameObject < theItem2.mGameObject;
	}

	return theItem1.mZPos < theItem2.mZPos;
}

//0x4166C0
void Board::AddBossRenderItem(RenderItem* theRenderList, int& theCurRenderItem, Zombie* theBossZombie)
{
	TOD_ASSERT(theCurRenderItem < MAX_RENDER_ITEMS);
	int aBackLegRow = 1;
	int aFrontLegRow = 3;
	int aBackArmRow = 4;
	if (theBossZombie->IsDeadOrDying())
	{
		aBackArmRow = 1;
	}
	else if (theBossZombie->mZombiePhase == ZombiePhase::PHASE_BOSS_STOMPING)
	{
		Reanimation* aBossReanim = mApp->ReanimationTryToGet(theBossZombie->mBodyReanimID);
		if (aBossReanim->mAnimTime > 0.25f && aBossReanim->mAnimTime < 0.75f)
		{
			if (theBossZombie->mTargetRow == 1)
			{
				aBackLegRow = 2;
			}
			else if (theBossZombie->mTargetRow == 3)
			{
				aFrontLegRow = 4;
			}
		}
	}

	ZombieID bossID = (ZombieID)mZombies.DataArrayGetID(theBossZombie);

	RenderItem* aItem = &theRenderList[theCurRenderItem];
	aItem->mRenderObjectType = RenderObjectType::RENDER_ITEM_BOSS_PART;
	aItem->mZPos = MakeRenderOrder(RenderLayer::RENDER_LAYER_BOSS, aBackLegRow, 2);
	aItem->mBossID = bossID;
	aItem->mBossPart = BossPart::BOSS_PART_BACK_LEG;
	theCurRenderItem++;
	aItem = &theRenderList[theCurRenderItem];
	aItem->mRenderObjectType = RenderObjectType::RENDER_ITEM_BOSS_PART;
	aItem->mZPos = MakeRenderOrder(RenderLayer::RENDER_LAYER_BOSS, aFrontLegRow, 2);
	aItem->mBossID = bossID;
	aItem->mBossPart = BossPart::BOSS_PART_FRONT_LEG;
	theCurRenderItem++;
	aItem = &theRenderList[theCurRenderItem];
	aItem->mRenderObjectType = RenderObjectType::RENDER_ITEM_BOSS_PART;
	aItem->mZPos = MakeRenderOrder(RenderLayer::RENDER_LAYER_BOSS, 4, 2);
	aItem->mBossID = bossID;
	aItem->mBossPart = BossPart::BOSS_PART_MAIN;
	theCurRenderItem++;
	aItem = &theRenderList[theCurRenderItem];
	aItem->mRenderObjectType = RenderObjectType::RENDER_ITEM_BOSS_PART;
	aItem->mZPos = MakeRenderOrder(RenderLayer::RENDER_LAYER_BOSS, aBackArmRow, 3);
	aItem->mBossID = bossID;
	aItem->mBossPart = BossPart::BOSS_PART_BACK_ARM;
	theCurRenderItem++;

	Reanimation* aBallReanim = mApp->ReanimationTryToGet(theBossZombie->mBossFireBallReanimID);
	if (aBallReanim)
	{
		RenderItem* aItem = &theRenderList[theCurRenderItem];
		aItem->mRenderObjectType = RenderObjectType::RENDER_ITEM_BOSS_PART;
		aItem->mZPos = aBallReanim->mRenderOrder;
		aItem->mBossID = bossID;
		aItem->mBossPart = BossPart::BOSS_PART_FIREBALL;
		theCurRenderItem++;
	}
}

static inline void AddGameObjectRenderItem(RenderItem* theRenderList, int& theCurRenderItem, RenderObjectType theRenderObjectType, GameObject* theGameObject)
{
	TOD_ASSERT(theCurRenderItem < MAX_RENDER_ITEMS);
	RenderItem& aRenderItem = theRenderList[theCurRenderItem];
	aRenderItem.mRenderObjectType = theRenderObjectType;
	aRenderItem.mZPos = theGameObject->mRenderOrder;
	aRenderItem.mGameObject = theGameObject;
	theCurRenderItem++;
}

static inline void AddGameObjectRenderItemCursorPreview(RenderItem* theRenderList, int& theCurRenderItem, RenderObjectType theRenderObjectType, GameObject* theGameObject)
{
	TOD_ASSERT(theCurRenderItem < MAX_RENDER_ITEMS);
	RenderItem& aRenderItem = theRenderList[theCurRenderItem];
	aRenderItem.mRenderObjectType = theRenderObjectType;
	aRenderItem.mZPos = theGameObject->mRenderOrder;
	aRenderItem.mGameObject = theGameObject;
	aRenderItem.mCursorPreview = (CursorPreview*)theGameObject;
	theCurRenderItem++;
}

static inline void AddGameObjectRenderItemPlant(RenderItem* theRenderList, int& theCurRenderItem, RenderObjectType theRenderObjectType, GameObject* theGameObject)
{
	TOD_ASSERT(theCurRenderItem < MAX_RENDER_ITEMS);
	RenderItem& aRenderItem = theRenderList[theCurRenderItem];
	aRenderItem.mRenderObjectType = theRenderObjectType;
	aRenderItem.mZPos = theGameObject->mRenderOrder;
	aRenderItem.mGameObject = theGameObject;
	aRenderItem.mPlant = (Plant*)theGameObject;
	theCurRenderItem++;
}

static inline void AddGameObjectRenderItemZombie(RenderItem* theRenderList, int& theCurRenderItem, RenderObjectType theRenderObjectType, GameObject* theGameObject)
{
	TOD_ASSERT(theCurRenderItem < MAX_RENDER_ITEMS);
	RenderItem& aRenderItem = theRenderList[theCurRenderItem];
	aRenderItem.mRenderObjectType = theRenderObjectType;
	aRenderItem.mZPos = theGameObject->mRenderOrder;
	aRenderItem.mGameObject = theGameObject;
	aRenderItem.mZombie = (Zombie*)theGameObject;
	theCurRenderItem++;
}

static inline void AddGameObjectRenderItemProjectile(RenderItem* theRenderList, int& theCurRenderItem, RenderObjectType theRenderObjectType, GameObject* theGameObject)
{
	TOD_ASSERT(theCurRenderItem < MAX_RENDER_ITEMS);
	RenderItem& aRenderItem = theRenderList[theCurRenderItem];
	aRenderItem.mRenderObjectType = theRenderObjectType;
	aRenderItem.mZPos = theGameObject->mRenderOrder;
	aRenderItem.mGameObject = theGameObject;
	aRenderItem.mProjectile = (Projectile*)theGameObject;
	theCurRenderItem++;
}

static inline void AddGameObjectRenderItemCoin(RenderItem* theRenderList, int& theCurRenderItem, RenderObjectType theRenderObjectType, GameObject* theGameObject)
{
	TOD_ASSERT(theCurRenderItem < MAX_RENDER_ITEMS);
	RenderItem& aRenderItem = theRenderList[theCurRenderItem];
	aRenderItem.mRenderObjectType = theRenderObjectType;
	aRenderItem.mZPos = theGameObject->mRenderOrder;
	aRenderItem.mGameObject = theGameObject;
	aRenderItem.mCoin = (Coin*)theGameObject;
	theCurRenderItem++;
}

static inline void AddUIRenderItem(RenderItem* theRenderList, int& theCurRenderItem, RenderObjectType theRenderObjectType, int thePosZ)
{
	TOD_ASSERT(theCurRenderItem < MAX_RENDER_ITEMS);
	RenderItem& aRenderItem = theRenderList[theCurRenderItem];
	aRenderItem.mRenderObjectType = theRenderObjectType;
	aRenderItem.mZPos = thePosZ;
	aRenderItem.mGameObject = nullptr;
	theCurRenderItem++;
}

//0x416880
// Source fields already contain their authored yard. Native bush instances
// retain the real spawn/rustle clocks and network events; only their active
// rustle is shown as a small cue rather than an opaque idle foreground hedge.
static bool DrawSourceFieldBush377(Board* board,Graphics* graphics,Reanimation* bush)
{
    LawnFusion::NativeFieldView277 field;
    if(!LawnFusion::QueryNativeFusionField277(board,field)||!field.sourceSelected||!field.artReady)return false;
    int row=-1;
    for(int i=0;i<MAX_GRID_SIZE_Y;++i)
        if(board->mApp->ReanimationTryToGet(board->mBushesID[i])==bush){row=i;break;}
    if(row<0)return false;
    if(row>=LawnFusion::GetNativeFusionRowCount(board))return true;
    if(board->mApp->mGameScene!=SCENE_PLAYING||bush->mLoopCount!=0||!std::isfinite(bush->mAnimTime)||bush->mAnimTime<0||bush->mAnimTime>=1)return true;
    if(!bush->mDefinition||!bush->mTrackInstances)return true;
    float left=(std::numeric_limits<float>::max)(),top=left,right=-left,bottom=-left;
    bool visible=false;
    for(int i=0;i<bush->mDefinition->mTracks.count;++i)
    {
        const auto& track=bush->mTrackInstances[i];ReanimatorTransform pose;bush->GetCurrentTransform(i,&pose);
        if(track.mRenderGroup!=RENDER_GROUP_NORMAL||track.mForceDontRender||pose.mFrame<0||pose.mAlpha<=0)continue;
        Image* image=pose.mImage;
        if(bush->mDefinition->mReanimAtlas&&image)
            if(const auto* atlas=bush->mDefinition->mReanimAtlas->GetEncodedReanimAtlas(image))image=atlas->mOriginalImage;
        if(!image||reinterpret_cast<uintptr_t>(image)<0x1000)continue;
        SexyTransform2D matrix;bush->GetTrackMatrix(i,matrix);
        for(int corner=0;corner<4;++corner)
        {
            const SexyVector2 p=matrix*SexyVector2((corner&1?1.f:-1.f)*image->GetCelWidth()*.5f,
                (corner&2?1.f:-1.f)*image->GetCelHeight()*.5f);
            left=(std::min)(left,p.x);right=(std::max)(right,p.x);
            top=(std::min)(top,p.y);bottom=(std::max)(bottom,p.y);visible=true;
        }
    }
    if(!visible||!std::isfinite(left+right+top+bottom)||right<=left||bottom<=top)return true;
    const int wide=board->mApp->mDDInterface?board->mApp->mDDInterface->mWideScreenOffsetX:0;
    const int yardLeft=LAWN_XMIN+board->GetColumnCount()*board->GetCellPitchX()+8;
    const int yardRight=(std::min)(yardLeft+64,board->mApp->mWidth-wide-board->mX-2);
    if(yardRight<=yardLeft)return true;
    const int pitch=LawnFusion::GetNativeFusionRowCount(board)==6||board->StageHasRoof()?85:100;
    const int centerY=board->GridToPixelY(board->GetColumnCount()-1,row)+pitch/2;
    const Rect yard(yardLeft,centerY-32,yardRight-yardLeft,64);
    const float scale=(std::min)(yard.mWidth/(right-left),yard.mHeight/(bottom-top));
    struct Restore
    {
        Reanimation& bush;SexyTransform2D matrix;std::vector<bool> clip;
        explicit Restore(Reanimation& value):bush(value),matrix(value.mOverlayMatrix)
        {clip.reserve(bush.mDefinition->mTracks.count);for(int i=0;i<bush.mDefinition->mTracks.count;++i){clip.push_back(bush.mTrackInstances[i].mIgnoreClipRect);bush.mTrackInstances[i].mIgnoreClipRect=false;}}
        ~Restore(){bush.mOverlayMatrix=matrix;for(size_t i=0;i<clip.size();++i)bush.mTrackInstances[i].mIgnoreClipRect=clip[i];}
    } restore(*bush);
    bush->mOverlayMatrix.m00*=scale;bush->mOverlayMatrix.m01*=scale;
    bush->mOverlayMatrix.m10*=scale;bush->mOverlayMatrix.m11*=scale;
    bush->mOverlayMatrix.m02=yard.mX+yard.mWidth*.5f+(restore.matrix.m02-(left+right)*.5f)*scale;
    bush->mOverlayMatrix.m12=yard.mY+yard.mHeight+(restore.matrix.m12-bottom)*scale;
    Graphics clipped(*graphics);clipped.ClipRect(yard);bush->Draw(&clipped);
    if(board->mApp->CoopSmokeActive()&&bush->mLastFrameTime==0)
        LawnNet::NetTrace("Fusion source bush rustle drawn row=%d nativeBounds=%.3f,%.3f,%.3f,%.3f yard=%d,%d,%d,%d scale=%.6f animTime=%.6f actualNativeEvent=1 idleHedge=0 clipScoped=1",
            row,left,top,right,bottom,yard.mX,yard.mY,yard.mWidth,yard.mHeight,scale,bush->mAnimTime);
    return true;
}

void Board::DrawGameObjects(Graphics* g)
{
    LawnFusion::BeginNativeFusionWorldFrame(g,this);
    struct NativeFusionWorldDrawScope
    {
        Board* board;
        ~NativeFusionWorldDrawScope() { LawnFusion::EndNativeFusionWorldFrame(board); }
    } nativeFusionDrawScope{this}; // Retire frame-only masks on every draw exit.
	TodHesitationTrace("creating render list");

	const auto sourceBallKeys937=LawnFusion::CaptureNativeSourceLaserBall937RenderKeys41(this);
    RenderItem nativeRenderStack[MAX_RENDER_ITEMS];RenderItem*aRenderList=nativeRenderStack;std::vector<RenderItem>sourceBallRenderStorage937;
    if(!sourceBallKeys937.empty()){sourceBallRenderStorage937.resize(MAX_RENDER_ITEMS+sourceBallKeys937.size());aRenderList=sourceBallRenderStorage937.data();}
	int aRenderItemCount = 0;

	{
		Plant* aPlant = nullptr;
		while (mPlants.IterateNext(aPlant))
		{
			if (aPlant->mDead) continue;
			if (aPlant->mOnBungeeState == PlantOnBungeeState::NOT_ON_BUNGEE)
			{
				AddGameObjectRenderItemPlant(aRenderList, aRenderItemCount, RenderObjectType::RENDER_ITEM_PLANT, aPlant);

				if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN &&
					(aPlant->mPottedPlantIndex != -1 || mApp->NetIsClient()))
				{
					RenderItem& aRenderItem = aRenderList[aRenderItemCount];
					aRenderItem.mRenderObjectType = RenderObjectType::RENDER_ITEM_PLANT_OVERLAY;
					aRenderItem.mZPos = aPlant->mRenderOrder + 1;
					aRenderItem.mPlant = aPlant;
					aRenderItemCount++;
				}

				if ((aPlant->mSeedType == SeedType::SEED_MAGNETSHROOM || aPlant->mSeedType == SeedType::SEED_GOLD_MAGNET) && aPlant->DrawMagnetItemsOnTop())
				{
					RenderItem& aRenderItem = aRenderList[aRenderItemCount];
					aRenderItem.mRenderObjectType = RenderObjectType::RENDER_ITEM_PLANT_MAGNET_ITEMS;
					aRenderItem.mZPos = MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, -1);
					aRenderItem.mPlant = aPlant;
					aRenderItemCount++;
				}
			}
		}
	}
	{
		Coin* aCoin = nullptr;
		while (IterateCoins(aCoin))
		{
			AddGameObjectRenderItemCoin(aRenderList, aRenderItemCount, RenderObjectType::RENDER_ITEM_COIN, aCoin);
		}
	}
	{
		Zombie* aZombie = nullptr;
		while (IterateZombies(aZombie))
		{
			if (aZombie->mZombieType == ZombieType::ZOMBIE_BOSS)
			{
				AddBossRenderItem(aRenderList, aRenderItemCount, aZombie);
			}
			else
			{
				AddGameObjectRenderItemZombie(aRenderList, aRenderItemCount, RenderObjectType::RENDER_ITEM_ZOMBIE, aZombie);

				if (aZombie->HasShadow())
				{
					RenderItem& aRenderItem = aRenderList[aRenderItemCount];
					aRenderItem.mRenderObjectType = RenderObjectType::RENDER_ITEM_ZOMBIE_SHADOW;
					aRenderItem.mZPos = MakeRenderOrder(RenderLayer::RENDER_LAYER_GROUND, aZombie->mRow, 3);
					aRenderItem.mZombie = aZombie;
					aRenderItemCount++;
				}

				if (aZombie->mZombieType == ZombieType::ZOMBIE_BUNGEE)
				{
					RenderItem& aRenderItem = aRenderList[aRenderItemCount];
					aRenderItem.mRenderObjectType = RenderObjectType::RENDER_ITEM_ZOMBIE_BUNGEE_TARGET;
					aRenderItem.mZPos = MakeRenderOrder(RenderLayer::RENDER_LAYER_PROJECTILE, aZombie->mRow, 1);
					aRenderItem.mZombie = aZombie;
					aRenderItemCount++;
				}
			}
		}
	}
	{
		Projectile* aProjectile = nullptr;
		while (IterateProjectiles(aProjectile))
		{
			AddGameObjectRenderItemProjectile(aRenderList, aRenderItemCount, RenderObjectType::RENDER_ITEM_PROJECTILE, aProjectile);

			RenderItem& aRenderItem = aRenderList[aRenderItemCount];
			aRenderItem.mRenderObjectType = RenderObjectType::RENDER_ITEM_PROJECTILE_SHADOW;
			aRenderItem.mZPos = MakeRenderOrder(RenderLayer::RENDER_LAYER_GROUND, aProjectile->mRow, 3);
			aRenderItem.mProjectile = aProjectile;
			aRenderItemCount++;
		}
	}
	{
		LawnMower* aLawnMower = nullptr;
		while (IterateLawnMowers(aLawnMower))
		{
			RenderItem& aRenderItem = aRenderList[aRenderItemCount];
			aRenderItem.mRenderObjectType = RenderObjectType::RENDER_ITEM_MOWER;
			aRenderItem.mZPos = aLawnMower->mRenderOrder;
			aRenderItem.mMower = aLawnMower;
			aRenderItemCount++;
		}
	}
	{
		TodParticleSystem* aParticle = nullptr;
		while (IterateParticles(aParticle))
		{
			if (!aParticle->mIsAttachment)
			{
				RenderItem& aRenderItem = aRenderList[aRenderItemCount];
				aRenderItem.mRenderObjectType = RenderObjectType::RENDER_ITEM_PARTICLE;
				aRenderItem.mZPos = aParticle->mRenderOrder;
				aRenderItem.mParticleSytem = aParticle;
				aRenderItemCount++;
			}
		}
	}
	{
		Reanimation* aReanimation = nullptr;
		while (IterateReanimations(aReanimation))
		{
			if (!aReanimation->mIsAttachment)
			{
				RenderItem& aRenderItem = aRenderList[aRenderItemCount];
				aRenderItem.mRenderObjectType = RenderObjectType::RENDER_ITEM_REANIMATION;
				aRenderItem.mZPos = aReanimation->mRenderOrder;
				aRenderItem.mReanimation = aReanimation;
				aRenderItemCount++;
			}
		}
	}
	{
		GridItem* aGridItem = nullptr;
		while (IterateGridItems(aGridItem))
		{
			RenderItem& aRenderItem = aRenderList[aRenderItemCount];
			aRenderItem.mRenderObjectType = RenderObjectType::RENDER_ITEM_GRID_ITEM;
			aRenderItem.mZPos = aGridItem->mRenderOrder;
			aRenderItem.mGridItem = aGridItem;
			aRenderItemCount++;

			if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN && aGridItem->mGridItemType == GridItemType::GRIDITEM_STINKY)
			{
				RenderItem& aRenderItem = aRenderList[aRenderItemCount];
				aRenderItem.mRenderObjectType = RenderObjectType::RENDER_ITEM_GRID_ITEM_OVERLAY;
				aRenderItem.mZPos = MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, 0, aGridItem->mPosY - 30.0f);
				aRenderItem.mGridItem = aGridItem;
				aRenderItemCount++;
			}
		}
	}
	for (int i = 0; i < MAX_GRID_SIZE_Y; i++)
	{
		if (mIceTimer[i])
		{
			RenderItem& aRenderItem = aRenderList[aRenderItemCount];
			aRenderItem.mRenderObjectType = RenderObjectType::RENDER_ITEM_ICE;
			aRenderItem.mBoardGridY = i;
			aRenderItem.mZPos = GetIceZPos(i);
			aRenderItemCount++;
		}
	}
	{
		int aZPos;
		if (mTimeStopCounter > 0)
		{
			aZPos = MakeRenderOrder(RenderLayer::RENDER_LAYER_ABOVE_UI, 0, 0);
		}
		else if (mApp->mGameScene == GameScenes::SCENE_PLAYING || mApp->mGameScene == GameScenes::SCENE_ZOMBIES_WON)
		{
			aZPos = MakeRenderOrder(RenderLayer::RENDER_LAYER_UI_BOTTOM, 0, 1);
		}
		else if (mCutScene->IsAfterSeedChooser() || mCutScene->IsInShovelTutorial() || mHelpIndex == AdviceType::ADVICE_CLICK_TO_CONTINUE)
		{
			if (StageHasRoof())
				aZPos = MakeRenderOrder(RenderLayer::RENDER_LAYER_UI_BOTTOM, 0, 1);
			else
				aZPos = MakeRenderOrder(RenderLayer::RENDER_LAYER_ABOVE_UI, 0, 0);
		}
		else
		{
			aZPos = MakeRenderOrder(RenderLayer::RENDER_LAYER_ABOVE_UI, 0, 0);
		}

		AddUIRenderItem(aRenderList, aRenderItemCount, RenderObjectType::RENDER_ITEM_BACKDROP, MakeRenderOrder(RenderLayer::RENDER_LAYER_UI_BOTTOM, 0, 0));
		AddUIRenderItem(aRenderList, aRenderItemCount, RenderObjectType::RENDER_ITEM_BOTTOM_UI, aZPos);
		AddUIRenderItem(aRenderList, aRenderItemCount, RenderObjectType::RENDER_ITEM_COVER, MakeRenderOrder(RenderLayer::RENDER_LAYER_ZOMBIE, 6, 9));
		AddUIRenderItem(aRenderList, aRenderItemCount, RenderObjectType::RENDER_ITEM_FOREGROUND, MakeRenderOrder(RenderLayer::RENDER_LAYER_FOG, 0, 1));
		AddUIRenderItem(aRenderList, aRenderItemCount, RenderObjectType::RENDER_ITEM_COIN_BANK, MakeRenderOrder(RenderLayer::RENDER_LAYER_COIN_BANK, 0, 0));
		AddUIRenderItem(aRenderList, aRenderItemCount, RenderObjectType::RENDER_ITEM_TOP_UI, MakeRenderOrder(RenderLayer::RENDER_LAYER_UI_TOP, 0, 0));
		AddUIRenderItem(aRenderList, aRenderItemCount, RenderObjectType::RENDER_ITEM_SCREEN_FADE, MakeRenderOrder(RenderLayer::RENDER_LAYER_SCREEN_FADE, 0, 0));
	}
	if (mApp->mGameScene == GameScenes::SCENE_ZOMBIES_WON)
	{
		int aZPos;
		if (StageHasRoof())
		{
			aZPos = MakeRenderOrder(RenderLayer::RENDER_LAYER_GRAVE_STONE, 0, 4);
		}
		else
		{
			aZPos = MakeRenderOrder(RenderLayer::RENDER_LAYER_GRAVE_STONE, 3, 2);
		}
		AddUIRenderItem(aRenderList, aRenderItemCount, RenderObjectType::RENDER_ITEM_DOOR_MASK, aZPos);
	}
	if (StageHasFog())
	{
		AddUIRenderItem(aRenderList, aRenderItemCount, RenderObjectType::RENDER_ITEM_FOG, MakeRenderOrder(RenderLayer::RENDER_LAYER_FOG, 0, 0));
	}
	if (mApp->IsStormyNightLevel() || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_RAINING_SEEDS ||
		(IsEndlessT() && mNetStormTimer > 0))
	{
		AddUIRenderItem(aRenderList, aRenderItemCount, RenderObjectType::RENDER_ITEM_STORM, MakeRenderOrder(RenderLayer::RENDER_LAYER_FOG, 0, 3));
	}
	AddGameObjectRenderItemCursorPreview(aRenderList, aRenderItemCount, RenderObjectType::RENDER_ITEM_CURSOR_PREVIEW, mCursorPreview);

    // The complete stock render list owns the budget first. Only confirmed
    // appends suppress the source Grab branch in its ordinary plant pass.
    Plant* sourceOverlayPlant=nullptr;
    while(aRenderItemCount<MAX_RENDER_ITEMS&&IteratePlants(sourceOverlayPlant))
    {
        if(LawnFusion::IsNativeSourceBigSpike1487_41(sourceOverlayPlant)){
            bool rows[6]={};int needed=0;for(unsigned slot=0;slot<3;++slot){int row=-1;if(LawnFusion::GetNativeSourceBigSpike1487RenderRow41(sourceOverlayPlant,slot,row)&&row>=0&&row<6&&!rows[row]){rows[row]=true;++needed;}}
            if(needed<=MAX_RENDER_ITEMS-aRenderItemCount)for(int row=0;row<6;++row)if(rows[row]){RenderItem&item=aRenderList[aRenderItemCount++];item.mRenderObjectType=RenderObjectType::RENDER_ITEM_PLANT_MAGNET_ITEMS;item.mZPos=MakeRenderOrder(RENDER_LAYER_PLANT,row,1);item.mPlant=sourceOverlayPlant;item.mSourceRow=row;}
            continue;
        }
        if(const auto* source=LawnFusion::GetNativePlantData(sourceOverlayPlant);source&&source->kind==937)
        {
            bool rows[6]={};int needed=0;
            for(unsigned component=0;component<=8;++component)
            {int row=-1;if(LawnFusion::GetNativeLaser269VisualRow(sourceOverlayPlant,component,row)&&row>=0&&row<6&&!rows[row]){rows[row]=true;++needed;}}
            if(needed&&needed<=MAX_RENDER_ITEMS-aRenderItemCount)
            {
                for(int row=0;row<6;++row)if(rows[row])
                {RenderItem& item=aRenderList[aRenderItemCount++];item.mRenderObjectType=RenderObjectType::RENDER_ITEM_PLANT_MAGNET_ITEMS;
                 item.mZPos=MakeRenderOrder(RENDER_LAYER_PARTICLE,row,0);item.mPlant=sourceOverlayPlant;item.mSourceRow=row;}
                LawnFusion::ConfirmNativeFusionPlantOverlayQueued(sourceOverlayPlant);
            }
            continue;
        }
        int sourceOrder=0;
        if(!LawnFusion::GetNativeFusionPlantOverlayOrder(sourceOverlayPlant,sourceOrder))continue;
        RenderItem& item=aRenderList[aRenderItemCount];
        item.mRenderObjectType=RenderObjectType::RENDER_ITEM_PLANT_MAGNET_ITEMS;
        item.mZPos=sourceOrder;
        item.mPlant=sourceOverlayPlant;
        ++aRenderItemCount;
        LawnFusion::ConfirmNativeFusionPlantOverlayQueued(sourceOverlayPlant);
    }

    for(size_t index=0;index<sourceBallKeys937.size();++index){std::array<float,2>position;std::array<std::array<float,2>,2>ends;int row=0;
        if(!LawnFusion::QueryNativeSourceLaserBall937Pose41(this,sourceBallKeys937[index],position,ends,row))continue;
        RenderItem&item=aRenderList[aRenderItemCount++];item.mRenderObjectType=RenderObjectType::RENDER_ITEM_SOURCE_LASER937_BALL;item.mZPos=MakeRenderOrder(RENDER_LAYER_PLANT,row,0);item.mGameObject=nullptr;item.mSourceRow=int(index);
    }
	TodHesitationTrace("start sort");
	std::sort(aRenderList, aRenderList + aRenderItemCount, RenderItemSortFunc);

	TodHesitationTrace("end sort, start draw");
	for (int i = 0; i < aRenderItemCount; i++)
	{
		RenderItem& aRenderItem = aRenderList[i];
		switch (aRenderItem.mRenderObjectType)
		{
		case RenderObjectType::RENDER_ITEM_PLANT:
		{
			Plant* aPlant = aRenderItem.mPlant;
			if (aPlant->BeginDraw(g))
			{
				aPlant->Draw(g);
				aPlant->EndDraw(g);
			}
			break;
		}

		case RenderObjectType::RENDER_ITEM_PLANT_OVERLAY:
		{
			Plant* aPlant = aRenderItem.mPlant;
			if (aPlant->BeginDraw(g))
			{
				mApp->mZenGarden->DrawPlantOverlay(g, aPlant);
				aPlant->EndDraw(g);
			}
			break;
		}

		case RenderObjectType::RENDER_ITEM_PLANT_MAGNET_ITEMS:
		{
			Plant* aPlant = aRenderItem.mPlant;
			if (aPlant->BeginDraw(g))
			{
				if(aRenderItem.mSourceRow>=0){if(LawnFusion::IsNativeSourceBigSpike1487_41(aPlant))LawnFusion::DrawNativeSourceBigSpike1487Visual41(g,aPlant,aRenderItem.mSourceRow);else LawnFusion::DrawNativeLaser269Visuals(g,aPlant,aRenderItem.mSourceRow);}
				else if(!LawnFusion::DrawNativeFusionPlantOverlay(g,aPlant))
					aPlant->DrawMagnetItems(g);
				aPlant->EndDraw(g);
			}
			break;
		}

		case RenderObjectType::RENDER_ITEM_MOWER:
		{
			LawnMower* aLawnMower = aRenderItem.mMower;
			aLawnMower->Draw(g);
			break;
		}

		case RenderObjectType::RENDER_ITEM_ZOMBIE:
		{
			Zombie* aZombie = aRenderItem.mZombie;
			if (aZombie->BeginDraw(g))
			{
				aZombie->Draw(g);
				aZombie->EndDraw(g);
			}
			break;
		}

		case RenderObjectType::RENDER_ITEM_ZOMBIE_SHADOW:
		{
			Zombie* aZombie = aRenderItem.mZombie;
			if (aZombie->BeginDraw(g))
			{
				aZombie->DrawShadow(g);
				aZombie->EndDraw(g);
			}
			break;
		}

		case RenderObjectType::RENDER_ITEM_ZOMBIE_BUNGEE_TARGET:
		{
			Zombie* aZombie = aRenderItem.mZombie;
			aZombie->DrawBungeeTarget(g);
			break;
		}

		case RenderObjectType::RENDER_ITEM_BOSS_PART:
		{
			Zombie* aBossZombie = mZombies.DataArrayGet((unsigned int)aRenderItem.mBossID);
			if (aBossZombie->BeginDraw(g))
			{
				aBossZombie->DrawBossPart(g, aRenderItem.mBossPart);
				aBossZombie->EndDraw(g);
			}
			break;
		}

		case RenderObjectType::RENDER_ITEM_COIN:
		{
			Coin* aCoin = aRenderItem.mCoin;
			if (aCoin->BeginDraw(g))
			{
				aCoin->Draw(g);
				aCoin->EndDraw(g);
			}
			break;
		}

		case RenderObjectType::RENDER_ITEM_PROJECTILE:
		{
			Projectile* aProjectile = aRenderItem.mProjectile;
			if (aProjectile->BeginDraw(g))
			{
				aProjectile->Draw(g);
				aProjectile->EndDraw(g);
			}
			break;
		}

		case RenderObjectType::RENDER_ITEM_PROJECTILE_SHADOW:
		{
			Projectile* aProjectile = aRenderItem.mProjectile;
			if (aProjectile->BeginDraw(g))
			{
				aProjectile->DrawShadow(g);
				aProjectile->EndDraw(g);
			}
			break;
		}

		case RenderObjectType::RENDER_ITEM_CURSOR_PREVIEW:
		{
			CursorPreview* aCursorPreview = aRenderItem.mCursorPreview;
			if (aCursorPreview->BeginDraw(g))
			{
				aCursorPreview->Draw(g);
				aCursorPreview->EndDraw(g);
			}
			break;
		}
		
		case RenderObjectType::RENDER_ITEM_GRID_ITEM:
		{
			GridItem* aGridItem = aRenderItem.mGridItem;
			aGridItem->DrawGridItem(g);
			break;
		}

		case RenderObjectType::RENDER_ITEM_GRID_ITEM_OVERLAY:
		{
			GridItem* aGridItem = aRenderItem.mGridItem;
			aGridItem->DrawGridItemOverlay(g);
			break;
		}

		case RenderObjectType::RENDER_ITEM_ICE:
			DrawIce(g, aRenderItem.mBoardGridY);
			break;

		case RenderObjectType::RENDER_ITEM_PARTICLE:
		{
			TodParticleSystem* aParticle = aRenderItem.mParticleSytem;
			aParticle->Draw(g);
			break;
		}

		case RenderObjectType::RENDER_ITEM_REANIMATION:
		{
			Reanimation* aReanimation = aRenderItem.mReanimation;
			if(!DrawSourceFieldBush377(this,g,aReanimation))aReanimation->Draw(g);
			break;
		}

		case RenderObjectType::RENDER_ITEM_COIN_BANK:
			DrawUICoinBank(g);
			break;

		case RenderObjectType::RENDER_ITEM_BACKDROP:
			DrawBackdrop(g);
			break;

		case RenderObjectType::RENDER_ITEM_DOOR_MASK:
			DrawHouseDoorTop(g);
			break;

		case RenderObjectType::RENDER_ITEM_BOTTOM_UI:
			DrawUIBottom(g);
			break;
		
		case RenderObjectType::RENDER_ITEM_TOP_UI:
			DrawUITop(g);
			break;
			
		case RenderObjectType::RENDER_ITEM_FOG:
			DrawFog(g);
			break;

		case RenderObjectType::RENDER_ITEM_COVER:
			DrawCover(g);
			break;

		case RenderObjectType::RENDER_ITEM_FOREGROUND:
			DrawForeGround(g);
			break;

        case RenderObjectType::RENDER_ITEM_SOURCE_LASER937_BALL:
            if(aRenderItem.mSourceRow>=0&&size_t(aRenderItem.mSourceRow)<sourceBallKeys937.size())LawnFusion::DrawNativeSourceLaserBall937_41(g,this,sourceBallKeys937[size_t(aRenderItem.mSourceRow)]);
            break;
		case RenderObjectType::RENDER_ITEM_STORM:
			mChallenge->DrawWeather(g);
			break;
		
		case RenderObjectType::RENDER_ITEM_SCREEN_FADE:
			DrawFadeOut(g);
			break;

		default:
			TOD_ASSERT();
			break;
		}
	}

	TodHesitationTrace("end draw");
}

//0x4173C0
bool Board::HasProgressMeter()
{
	// PvP has no AI-authored waves; its dedicated score HUD is the only
	// progress display.
	if (mApp->mGameMode == GameMode::GAMEMODE_COOP_PVP)
		return false;

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED || 
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST || 
		mApp->IsFinalBossLevel() || 
		mApp->IsSlotMachineLevel() || 
		mApp->IsSquirrelLevel() || 
		mApp->IsIZombieLevel())
		return true;

	if (mProgressMeterWidth == 0 && mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM 
#ifdef _DS_MINIGAMES
		&& mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM
#endif
		)
		return false;

	if (mApp->IsContinuousChallenge() || 
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN || 
		mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM || 
		mApp->IsScaryPotterLevel())
		return false;

	return true;
}

//0x417450
bool Board::ProgressMeterHasFlags()
{
	if (mApp->IsFirstTimeAdventureMode() && mLevel == 1 && mApp->mPlayerInfo->GetLevel() <= 4)
		return false;

	if (mApp->IsWhackAZombieLevel() ||
		mApp->IsFinalBossLevel() ||
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED ||
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST ||
#ifdef _DS_MINIGAMES
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE ||
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BOMB_ALL_TOGETHER ||
#endif
		mApp->IsSlotMachineLevel() ||
		mApp->IsSquirrelLevel() ||
		mApp->IsIZombieLevel())
		return false;

	return true;
}

//0x417500
void Board::DrawProgressMeter(Graphics* g)
{
	if (!HasProgressMeter())
		return;

	// ====================================================================================================
	// ▲ 绘制进度条进度部分的贴图
	// ====================================================================================================
	g->DrawImageCel(Sexy::IMAGE_FLAGMETER, 600, 575, 0);
	int aCelWidth = Sexy::IMAGE_FLAGMETER->GetCelWidth();
	int aCelHeight = Sexy::IMAGE_FLAGMETER->GetCelHeight();
	int aClipWidth = TodAnimateCurve(0, PROGRESS_METER_COUNTER, mProgressMeterWidth, 0, 143, TodCurves::CURVE_LINEAR);
	Rect aSrcRect(aCelWidth - aClipWidth - 7, aCelHeight, aClipWidth, aCelHeight);
	Rect aDstRect(aCelWidth - aClipWidth + 593, 575, aClipWidth, aCelHeight);
	g->DrawImage(Sexy::IMAGE_FLAGMETER, aDstRect, aSrcRect);
	
	// ====================================================================================================
	// ▲ 根据不同关卡，绘制进度条上的文字或旗帜
	// ====================================================================================================
	int aPosX = aCelWidth / 2 + 600;
	Color aColor(224, 187, 98);
	// @Patoke: updated these
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST)
	{
		SexyString aMatchStr = StrFormat(_S("%d/%d %s"), mChallenge->mChallengeScore, mChallenge->GetDifficultyGoal(), TodStringTranslate(_S("[MATCHES]")).c_str());
		TodDrawString(g, aMatchStr, aPosX, 589, Sexy::FONT_DWARVENTODCRAFT12, aColor, DrawStringJustification::DS_ALIGN_CENTER);
	}
	else if (mApp->IsSquirrelLevel())
	{
		SexyString aMatchStr = StrFormat(_S("%d/%d %s"), mChallenge->mChallengeScore, mChallenge->GetDifficultyGoal(), TodStringTranslate(_S("[SQUIRRELS]")).c_str());
		TodDrawString(g, aMatchStr, aPosX, 589, Sexy::FONT_DWARVENTODCRAFT12, aColor, DrawStringJustification::DS_ALIGN_CENTER);
	}
	else if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_SLOT_MACHINE)
	{
		int aSunMoney = ClampInt(mSunMoney, 0, 2000);
		SexyString aMatchStr = StrFormat(_S("%d/%d %s"), aSunMoney, 2000, TodStringTranslate(_S("[SUN]")).c_str());
		TodDrawString(g, aMatchStr, aPosX, 589, Sexy::FONT_DWARVENTODCRAFT12, aColor, DrawStringJustification::DS_ALIGN_CENTER);
	}
	else if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM)
	{
		int aSunMoney = ClampInt(mSunMoney, 0, mChallenge->GetDifficultyGoal());
		SexyString aMatchStr = StrFormat(_S("%d/%d %s"), aSunMoney, mChallenge->GetDifficultyGoal(), TodStringTranslate(_S("[SUN]")).c_str());
		TodDrawString(g, aMatchStr, aPosX, 589, Sexy::FONT_DWARVENTODCRAFT12, aColor, DrawStringJustification::DS_ALIGN_CENTER);
	}
#ifdef _DS_MINIGAMES
	else if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIE_TRAP)
	{
		SexyString aMatchStr = StrFormat(_S("%d/%d %s"), 0, 35, TodStringTranslate(_S("[ZOMBIES]")).c_str());
		TodDrawString(g, aMatchStr, aPosX, 589, Sexy::FONT_DWARVENTODCRAFT12, aColor, DrawStringJustification::DS_ALIGN_CENTER);
	}
#endif
	else if (mApp->IsIZombieLevel())
	{
		SexyString aMatchStr = StrFormat(_S("%d/%d %s"), mChallenge->mChallengeScore, 5, TodStringTranslate(_S("[BRAINS]")).c_str());
		TodDrawString(g, aMatchStr, aPosX, 589, Sexy::FONT_DWARVENTODCRAFT12, aColor, DrawStringJustification::DS_ALIGN_CENTER);
	}
	else if (ProgressMeterHasFlags())
	{
		int aNumWavesPerFlag = GetNumWavesPerFlag();
		int aNumFlagWaves = mNumWaves / aNumWavesPerFlag;
		int aFlagsPosEnd = 590 + aCelWidth;  // 旗帜区域的右界横坐标
		for (int aFlagWave = 1; aFlagWave <= aNumFlagWaves; aFlagWave++)
		{
			// 取得旗帜升起时的高度偏移
			int aHeight = 0;
			int aTotalWavesAtFlag = aFlagWave * aNumWavesPerFlag;
			if (aTotalWavesAtFlag < mCurrentWave)
			{
				aHeight = 14;
			}
			else if (aTotalWavesAtFlag == mCurrentWave)
			{
				aHeight = TodAnimateCurve(100, 0, mFlagRaiseCounter, 0, 14, TodCurves::CURVE_LINEAR);
			}
			// 计算旗帜的横坐标
			int aPosX = TodAnimateCurve(0, mNumWaves, aTotalWavesAtFlag, aFlagsPosEnd, 606, TodCurves::CURVE_LINEAR);
			// 绘制旗杆
			g->DrawImageCel(Sexy::IMAGE_FLAGMETERPARTS, aPosX, 571, 1, 0);
			// 绘制旗帜
			g->DrawImageCel(Sexy::IMAGE_FLAGMETERPARTS, aPosX, 572 - aHeight, 2, 0);
		}
	}
	// ====================================================================================================
	// ▲ 绘制进度条的额外部分
	// ====================================================================================================
	// 绘制“关卡进程”的小牌子
	g->DrawImage(Sexy::IMAGE_FLAGMETERLEVELPROGRESS, 638, 589);
	// 判断是否需要绘制进度条当前位置处的小僵尸头，不需要则直接返回
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED || 
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST ||
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM || 
#ifdef _DS_MINIGAMES
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIE_TRAP ||
#endif
		mApp->IsSquirrelLevel() || 
		mApp->IsSlotMachineLevel() ||
		mApp->IsIZombieLevel() || 
		mApp->IsFinalBossLevel())
	{
		return;
	}
	// 绘制僵尸头
	int aHeadProgress = TodAnimateCurve(0, 150, mProgressMeterWidth, 0, 135, CURVE_LINEAR);
	g->DrawImageCel(Sexy::IMAGE_FLAGMETERPARTS, aCelWidth - aHeadProgress + 580, 572, 0, 0);
}

//0x417C80
void Board::DrawHouseDoorBottom(Graphics* g)
{
	switch (mBackground)
	{
	case BackgroundType::BACKGROUND_1_DAY:		g->DrawImage(Sexy::IMAGE_BACKGROUND1_GAMEOVER_INTERIOR_OVERLAY, -126, 225);		break;
	case BackgroundType::BACKGROUND_2_NIGHT:	g->DrawImage(Sexy::IMAGE_BACKGROUND2_GAMEOVER_INTERIOR_OVERLAY, -125, 196);		break;
	case BackgroundType::BACKGROUND_3_POOL:		g->DrawImage(Sexy::IMAGE_BACKGROUND3_GAMEOVER_INTERIOR_OVERLAY, -171, 241);		break;
	case BackgroundType::BACKGROUND_4_FOG:		g->DrawImage(Sexy::IMAGE_BACKGROUND4_GAMEOVER_INTERIOR_OVERLAY, -172, 246);		break;
	default:																													break;
	}
}

//0x417CF0
void Board::DrawHouseDoorTop(Graphics* g)
{
	switch (mBackground)
	{
	case BackgroundType::BACKGROUND_1_DAY:		g->DrawImage(Sexy::IMAGE_BACKGROUND1_GAMEOVER_MASK, -130, 202);		break;
	case BackgroundType::BACKGROUND_2_NIGHT:	g->DrawImage(Sexy::IMAGE_BACKGROUND2_GAMEOVER_MASK, -128, 207);		break;
	case BackgroundType::BACKGROUND_3_POOL:		g->DrawImage(Sexy::IMAGE_BACKGROUND3_GAMEOVER_MASK, -172, 234);		break;
	case BackgroundType::BACKGROUND_4_FOG:		g->DrawImage(Sexy::IMAGE_BACKGROUND4_GAMEOVER_MASK, -173, 133);		break;
	case BackgroundType::BACKGROUND_5_ROOF:		g->DrawImage(Sexy::IMAGE_BACKGROUND5_GAMEOVER_MASK, -220, 81);		break;
	case BackgroundType::BACKGROUND_6_BOSS:		g->DrawImage(Sexy::IMAGE_BACKGROUND6_GAMEOVER_MASK, -220, 81);		break;
	default:																										break;
	}
}

//0x417DA0
void Board::DrawLevel(Graphics* g)
{
	// ====================================================================================================
	// ▲ 获取完整的关卡名称的字符串
	// ====================================================================================================
	int aPosX = 780;
	int aPosY = 595;
	SexyString aLevelStr;
	const int fontHeight = Sexy::FONT_HOUSEOFTERROR16->GetHeight();
	int containerWidth = 100;

	if (mApp->IsAdventureMode())
	{
		aLevelStr = TodStringTranslate(_S("[LEVEL]")) + (LawnFusion::IsNativeSourceAdventure273(this)?
            StrFormat(_S(" %d-%d"),(mLevel-1)/9+1,(mLevel-1)%9+1):mApp->GetStageString(mLevel));
	}
	else
	{
		aLevelStr = mApp->GetCurrentChallengeDef().mChallengeName;
		if (mApp->IsSurvivalMode() || mApp->IsLastStand())
		{
			int aFlags = GetSurvivalFlagsCompleted();
			if (aFlags > 0)
			{
				SexyString aFlagStr = mApp->Pluralize(aFlags, _S("[ONE_FLAG]"), _S("[COUNT_FLAGS]"));
				SexyString aCompletedStr = TodReplaceString(_S("[FLAGS_COMPLETED]"), _S("{FLAGS}"), aFlagStr);
				if (mApp->mDDInterface->mWideScreenExtraHeight == 0)
				{
					aLevelStr = StrFormat(_S("%s - %s"), TodStringTranslate(aLevelStr).c_str(), aCompletedStr.c_str());
				}
				else 
				{
					aLevelStr = StrFormat(_S("%s\n "), TodStringTranslate(aLevelStr).c_str());
					aLevelStr = StrFormat(_S("%s%s"), TodStringTranslate(aLevelStr).c_str(), aCompletedStr.c_str());
					//aPosY -= fontHeight / 1.5f;
				}
			}
		}
		else if (mApp->IsEndlessIZombie(mApp->mGameMode) || mApp->IsEndlessScaryPotter(mApp->mGameMode))
		{
			int aStreak = mChallenge->mSurvivalStage;
			if (mNextSurvivalStageCounter > 0)
			{
				aStreak++;
			}
			if (aStreak > 0)
			{
				SexyString aStreakStr = TodReplaceNumberString(_S("[ENDLESS_STREAK]"), _S("{STREAK}"), aStreak);
				if (mApp->mDDInterface->mWideScreenExtraHeight == 0)
				{
					aLevelStr = StrFormat(_S("%s - %s"), TodStringTranslate(aLevelStr).c_str(), aStreakStr.c_str());
				}
				else
				{
					aLevelStr = StrFormat(_S("%s\n "), TodStringTranslate(aLevelStr).c_str());
					aLevelStr = StrFormat(_S("%s%s"), TodStringTranslate(aLevelStr).c_str(), aStreakStr.c_str());
					//aPosY -= fontHeight / 1.5f;
				}
			}
		}
	}

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM)
		containerWidth = 125;
	
	// ====================================================================================================
	// ▲ 正式开始绘制关卡名称字符串
	// ====================================================================================================

	if (HasProgressMeter())
	{
		aPosX = 593;
	}
#ifdef _REPLANTED_SPEED_CONTROL
	else if (mAllowSpeedMod && !mLevelAwardSpawned && mApp->mGameScene == GameScenes::SCENE_PLAYING)
	{
		aPosX -= Sexy::FONT_HOUSEOFTERROR16->StringWidth("1.0x") + 8 + 101;
	}
#endif

	if (mChallenge->mChallengeState == ChallengeState::STATECHALLENGE_ZEN_FADING)
	{
		aPosY += TodAnimateCurve(50, 0, mChallenge->mChallengeStateCounter, 0, 50, TodCurves::CURVE_EASE_IN_OUT);
	}
	if (mApp->mDDInterface->mWideScreenExtraHeight == 0)
	{
		TodDrawString(g, aLevelStr, aPosX, aPosY, Sexy::FONT_HOUSEOFTERROR16, Color(224, 187, 98), DrawStringJustification::DS_ALIGN_RIGHT);
	}
	else
	{
		SexyString translatedtext = TodStringTranslate(aLevelStr) + _S(" ");
		int strWidth = Sexy::FONT_HOUSEOFTERROR16->StringWidth(translatedtext);
		int strHeight = max(TodDrawStringWrappedHelper(g, translatedtext, Rect(aPosX + 6 - strWidth / 2, aPosY + 76, containerWidth, fontHeight), Sexy::FONT_HOUSEOFTERROR16, Color(224, 187, 98), DrawStringJustification::DS_ALIGN_CENTER, false, true) - 30, 0);
		TodDrawStringWrapped(g, aLevelStr, Rect(aPosX - (containerWidth - 8), aPosY - fontHeight / 1.5f - strHeight / 2, containerWidth, fontHeight), Sexy::FONT_HOUSEOFTERROR16, Color(224, 187, 98), DrawStringJustification::DS_ALIGN_CENTER);
	}

	for (int i = 0; i < 10; ++i)
	{
		TouchInfo touch = mWidgetManager->mTouches[i];
		if (touch.id != 0)
			g->DrawCircle(touch.x, touch.y, 20, 10);
	}
}
#ifdef _REPLANTED_SPEED_CONTROL
float Board::GetSpeedValue(SpeedMod theMod)
{
	switch (theMod)
	{
	case SpeedMod::SPEED_SLOWMO:    return 0.25f;
	case SpeedMod::SPEED_SLOW:      return 0.5f;
	case SpeedMod::SPEED_FAST:      return 1.5f;
	case SpeedMod::SPEED_VERY_FAST: return 2.0f;
	case SpeedMod::SPEED_SONIC:     return 2.5f;
	default:              return 1.0f;
	}
}

SexyString Board::GetSpeedString()
{
	float prevSpeed = GetSpeedValue(mPrevSpeedMod);
	float currentSpeed = GetSpeedValue(mSpeedMod);

	float t = (35 - mQECounter) / 35.0f;  
	float interpSpeed = prevSpeed + (currentSpeed - prevSpeed) * t;

	char speedStr[16];
	if (interpSpeed >= 1.0f)
		snprintf(speedStr, sizeof(speedStr), "%.1fx", interpSpeed);
	else 
		snprintf(speedStr, sizeof(speedStr), "%.2fx", interpSpeed);

	return speedStr;
}

void Board::DrawSpeed(Graphics* g)
{
	// ====================================================================================================
	// ▲ 获取完整的关卡名称的字符串
	// ====================================================================================================
	int aPosX = 780;
	int aPosY = 595;
	const int fontHeight = Sexy::FONT_HOUSEOFTERROR16->GetHeight();
	SexyString aSpeedStr = GetSpeedString();
	float aStrWidth = Sexy::FONT_HOUSEOFTERROR16->StringWidth("1.0x");

	// ====================================================================================================
	// ▲ 正式开始绘制关卡名称字符串
	// ====================================================================================================
	if (HasProgressMeter())
	{
		aPosX -= 30;
		aPosY -= Sexy::IMAGE_FLAGMETERPARTS->GetHeight() + 8;
	}

	mSpeedupButton->mX = aPosX - aStrWidth - 12 - Sexy::IMAGE_SPEEDUP_BUTTON->GetWidth() + mApp->mDDInterface->mWideScreenOffsetX;
	mSpeedupButton->mY = aPosY - fontHeight / 2 - 4 + mApp->mDDInterface->mWideScreenOffsetY;

	mSlowdownButton->mButtonImage = mSpeedMod < SpeedMod::SPEED_NORMAL ? IMAGE_SLOWDOWN_BUTTON_PRESSED : IMAGE_SLOWDOWN_BUTTON;
	mSpeedupButton->mButtonImage = mSpeedMod > SpeedMod::SPEED_NORMAL ? IMAGE_SPEEDUP_BUTTON_PRESSED : IMAGE_SPEEDUP_BUTTON;

	mPauseButton->mX = mSpeedupButton->mX - Sexy::IMAGE_SPEEDUP_BUTTON->GetWidth() - 4 ;
	mPauseButton->mY = mSpeedupButton->mY;

	mSlowdownButton->mX = mPauseButton->mX - Sexy::IMAGE_SLOWDOWN_BUTTON->GetWidth() - 4;
	mSlowdownButton->mY = mPauseButton->mY;

	Graphics gSlowdownButton(*g);
	gSlowdownButton.mTransX = mSlowdownButton->mX;
	gSlowdownButton.mTransY = mSlowdownButton->mY;
	gSlowdownButton.mTransX += TodAnimateCurve(12, 0, mShakeCounter, 0, mShakeAmountX, TodCurves::CURVE_BOUNCE);
	gSlowdownButton.mTransY += TodAnimateCurve(12, 0, mShakeCounter, 0, mShakeAmountY, TodCurves::CURVE_BOUNCE);

	Graphics gPauseButton(*g);
	gPauseButton.mTransX = mPauseButton->mX;
	gPauseButton.mTransY = mPauseButton->mY;
	gPauseButton.mTransX += TodAnimateCurve(12, 0, mShakeCounter, 0, mShakeAmountX, TodCurves::CURVE_BOUNCE);
	gPauseButton.mTransY += TodAnimateCurve(12, 0, mShakeCounter, 0, mShakeAmountY, TodCurves::CURVE_BOUNCE);

	Graphics gSpeedupButton(*g);
	gSpeedupButton.mTransX = mSpeedupButton->mX;
	gSpeedupButton.mTransY = mSpeedupButton->mY;
	gSpeedupButton.mTransX += TodAnimateCurve(12, 0, mShakeCounter, 0, mShakeAmountX, TodCurves::CURVE_BOUNCE);
	gSpeedupButton.mTransY += TodAnimateCurve(12, 0, mShakeCounter, 0, mShakeAmountY, TodCurves::CURVE_BOUNCE);

	mSlowdownButton->SetDisabled(mSpeedMod == SpeedMod::SPEED_SLOWMO
#ifndef _DEBUG
		|| mSpeedMod <= SpeedMod::SPEED_NORMAL
#endif
	);
	mSpeedupButton->SetDisabled(mSpeedMod == SpeedMod::SPEED_SONIC);

	if (!mSlowdownButton->mDisabled)
		mSlowdownButton->Render(&gSlowdownButton);
	mPauseButton->Render(&gPauseButton);
	if (!mSpeedupButton->mDisabled)
		mSpeedupButton->Render(&gSpeedupButton);

	float curStrWidth = Sexy::FONT_HOUSEOFTERROR16->StringWidth(GetSpeedString());

	float aScale = 1.0f;
	if (mQECounter == 0)
	{
		TodDrawString(g, GetSpeedString(), aPosX - curStrWidth / 2, aPosY, Sexy::FONT_HOUSEOFTERROR16, Color(237, 241, 170), DrawStringJustification::DS_ALIGN_CENTER);
	}
	else
	{
		aScale = TodAnimateCurveFloat(35, 0, mQECounter, 1.0f, 1.2f, TodCurves::CURVE_BOUNCE);

		SexyTransform2D aMatrix;
		TodScaleTransformMatrix(aMatrix, aPosX - curStrWidth + mApp->mDDInterface->mWideScreenOffsetX, aPosY + mApp->mDDInterface->mWideScreenOffsetY, aScale, aScale);
		TodDrawStringMatrix(g, Sexy::FONT_HOUSEOFTERROR16, aMatrix, aSpeedStr, Color(237, 241, 170));
	}

}
#endif

//0x4182D0
void Board::DrawZenWheelBarrowButton(Graphics* g, int theOffsetY)
{
	Rect aButtonRect = GetShovelButtonRect();
	GetZenButtonRect(GameObjectType::OBJECT_TYPE_WHEELBARROW, aButtonRect);
	PottedPlant* aPlant = mApp->mZenGarden->GetPottedPlantInWheelbarrow();
	if (aPlant && mCursorObject->mCursorType != CursorType::CURSOR_TYPE_PLANT_FROM_WHEEL_BARROW)
	{
		if (mChallenge->mChallengeState == ChallengeState::STATECHALLENGE_ZEN_FADING)
		{
			g->DrawImage(Sexy::IMAGE_ZEN_WHEELBARROW, aButtonRect.mX - 7, aButtonRect.mY + theOffsetY - 3);
		}
		else
		{
			g->DrawImage(Sexy::IMAGE_ZEN_WHEELBARROW, aButtonRect.mX - 7, aButtonRect.mY + theOffsetY + 4);
		}

		if (aPlant->mPlantAge == PottedPlantAge::PLANTAGE_SMALL)
		{
			mApp->mZenGarden->DrawPottedPlant(g, aButtonRect.mX + 23, aButtonRect.mY + theOffsetY - 8, aPlant, 0.6f, true);
		}
		else if (aPlant->mPlantAge == PottedPlantAge::PLANTAGE_MEDIUM)
		{
			mApp->mZenGarden->DrawPottedPlant(g, aButtonRect.mX + 28, aButtonRect.mY + theOffsetY + 2, aPlant, 0.5f, true);
		}
		else
		{
			mApp->mZenGarden->DrawPottedPlant(g, aButtonRect.mX + 34, aButtonRect.mY + theOffsetY + 12, aPlant, 0.4f, true);
		}
	}
	else
	{
		g->DrawImage(Sexy::IMAGE_ZEN_WHEELBARROW, aButtonRect.mX - 7, aButtonRect.mY + theOffsetY - 3);
	}
}

//0x418500
void Board::DrawZenButtons(Graphics* g)
{
	int aOffsetY = 0;
	if (mChallenge->mChallengeState == ChallengeState::STATECHALLENGE_ZEN_FADING)
	{
		aOffsetY = TodAnimateCurve(50, 0, mChallenge->mChallengeStateCounter, 0, -72 + WIDESCREEN_OFFSETY, TodCurves::CURVE_EASE_IN_OUT);
	}

	for (GameObjectType aTool = GameObjectType::OBJECT_TYPE_WATERING_CAN; aTool <= GameObjectType::OBJECT_TYPE_NEXT_GARDEN; aTool = (GameObjectType)(aTool + 1))
	{
		if (!CanUseGameObject(aTool))
			continue;

		Rect aButtonRect = GetShovelButtonRect();

		if (aTool == GameObjectType::OBJECT_TYPE_NEXT_GARDEN)
		{
			aButtonRect.mX = 564;
			if (!mMenuButton->mDisabled) //mMenuButton->mBtnNoDraw
			{
				g->DrawImage(Sexy::IMAGE_ZEN_NEXTGARDEN, aButtonRect.mX + 2, aButtonRect.mY + aOffsetY);
			}
		}
		else
		{
			GetZenButtonRect(aTool, aButtonRect);
			if (LawnFusion::IsNativeFusionBoard(this))
			{
				g->PushState();
				g->SetColorizeImages(false);
				TodDrawImageScaledF(g, Sexy::IMAGE_SHOVELBANK, aButtonRect.mX, aButtonRect.mY, 0.5f, 0.5f);
				if (aTool == OBJECT_TYPE_GLOVE && mCursorObject->mCursorType != CURSOR_TYPE_GLOVE && mCursorObject->mCursorType != CURSOR_TYPE_PLANT_FROM_GLOVE)
					TodDrawImageScaledF(g, Sexy::IMAGE_ZEN_GARDENGLOVE, aButtonRect.mX-3, aButtonRect.mY-2, 0.5f, 0.5f);
				else if (aTool == OBJECT_TYPE_MONEY_SIGN && mCursorObject->mCursorType != CURSOR_TYPE_MONEY_SIGN)
					TodDrawImageScaledF(g, Sexy::IMAGE_ZEN_MONEYSIGN, aButtonRect.mX-3, aButtonRect.mY-2, 0.5f, 0.5f);
				const auto* context = LawnFusion::GetNativeContext(this);
				if (aTool == OBJECT_TYPE_GLOVE && context && context->gloveCooldownTicks > 0)
				{
					g->SetColor(Color(0, 0, 0, 150));
					g->FillRect(Rect(aButtonRect.mX, aButtonRect.mY, aButtonRect.mWidth,
						aButtonRect.mHeight*context->gloveCooldownTicks/1000));
				}
				const int aViewer = mApp->mNetManager ? mApp->mNetManager->GetMySlot() : 0;
				if (CanUsePlantTools(aViewer) && !mPaused && mTimeStopCounter <= 0 &&
					!mApp->GetDialogCount() && !mApp->mSeedChooserScreen && !mApp->mNetChatTyping &&
					(aTool != OBJECT_TYPE_GLOVE || !context || context->gloveCooldownTicks == 0))
				{
					const SexyString aKey = aTool == OBJECT_TYPE_GLOVE ? _S("V") : _S("Z");
					TodDrawString(g, aKey, aButtonRect.mX+aButtonRect.mWidth-2, aButtonRect.mY+aButtonRect.mHeight-2,
						Sexy::FONT_PICO129, Color(25, 20, 15), DS_ALIGN_RIGHT);
					TodDrawString(g, aKey, aButtonRect.mX+aButtonRect.mWidth-3, aButtonRect.mY+aButtonRect.mHeight-3,
						Sexy::FONT_PICO129, Color(255, 239, 183), DS_ALIGN_RIGHT);
				}
				g->PopState();
				continue;
			}
			g->DrawImage(Sexy::IMAGE_SHOVELBANK, aButtonRect.mX, aButtonRect.mY + aOffsetY);
			if ((int)mCursorObject->mCursorType == (int)CursorType::CURSOR_TYPE_WATERING_CAN + (int)aTool - 6)
			{
				continue;  // 如果工具正在被手持，则跳过绘制
			}

			if (aTool == GameObjectType::OBJECT_TYPE_WATERING_CAN)
			{
				if (mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_GOLD_WATERINGCAN])
				{
					g->DrawImage(Sexy::IMAGE_WATERINGCANGOLD, aButtonRect.mX - 2, aButtonRect.mY + aOffsetY - 6);
				}
				else
				{
					g->DrawImage(Sexy::IMAGE_WATERINGCAN, aButtonRect.mX - 2, aButtonRect.mY + aOffsetY - 6);
				}
			}
			else if (aTool == GameObjectType::OBJECT_TYPE_FERTILIZER)
			{
				int aCharges = mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_FERTILIZER] - PURCHASE_COUNT_OFFSET;
				if (aCharges == 0)
				{
					g->SetColorizeImages(true);
					g->SetColor(Color(96, 96, 96));
				}
				else if (mTutorialState == TutorialState::TUTORIAL_ZEN_GARDEN_FERTILIZE_PLANTS)
				{
					g->SetColorizeImages(true);
					g->SetColor(GetFlashingColor(mMainCounter, 75));
				}
				g->DrawImage(Sexy::IMAGE_FERTILIZER, aButtonRect.mX - 6, aButtonRect.mY + aOffsetY - 7);
				g->SetColorizeImages(false);

				SexyString aChargeString = StrFormat(_S("x%d"), aCharges);
				TodDrawString(g, aChargeString, aButtonRect.mX + 64, aButtonRect.mY + aOffsetY + 65, Sexy::FONT_HOUSEOFTERROR16, Color::White, DS_ALIGN_RIGHT);
			}
			else if (aTool == GameObjectType::OBJECT_TYPE_BUG_SPRAY)
			{
				int aCharges = mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_BUG_SPRAY] - PURCHASE_COUNT_OFFSET;
				if (aCharges == 0)
				{
					g->SetColorizeImages(true);
					g->SetColor(Color(128, 128, 128));
				}
				g->DrawImage(Sexy::IMAGE_BUG_SPRAY, aButtonRect.mX, aButtonRect.mY + aOffsetY - 1);
				g->SetColorizeImages(false);

				SexyString aChargeString = StrFormat(_S("x%d"), aCharges);
				TodDrawString(g, aChargeString, aButtonRect.mX + 64, aButtonRect.mY + aOffsetY + 65, Sexy::FONT_HOUSEOFTERROR16, Color::White, DS_ALIGN_RIGHT);
			}
			else if (aTool == GameObjectType::OBJECT_TYPE_PHONOGRAPH)
			{
				g->DrawImage(Sexy::IMAGE_PHONOGRAPH, aButtonRect.mX + 2, aButtonRect.mY + aOffsetY + 2);
			}
			else if (aTool == GameObjectType::OBJECT_TYPE_CHOCOLATE)
			{
				int aCharges = mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_CHOCOLATE] - PURCHASE_COUNT_OFFSET;
				if (aCharges == 0)
				{
					g->SetColorizeImages(true);
					g->SetColor(Color(128, 128, 128));
				}
				g->DrawImage(Sexy::IMAGE_CHOCOLATE, aButtonRect.mX + 6, aButtonRect.mY + aOffsetY + 4);
				g->SetColorizeImages(false);

				SexyString aChargeString = StrFormat(_S("x%d"), aCharges);
				TodDrawString(g, aChargeString, aButtonRect.mX + 64, aButtonRect.mY + aOffsetY + 65, Sexy::FONT_HOUSEOFTERROR16, Color::White, DS_ALIGN_RIGHT);
			}
			else if (aTool == GameObjectType::OBJECT_TYPE_GLOVE)
			{
				if (mCursorObject->mCursorType != CursorType::CURSOR_TYPE_PLANT_FROM_GLOVE && 
					mCursorObject->mCursorType != CursorType::CURSOR_TYPE_PLANT_FROM_WHEEL_BARROW)
				{
					g->DrawImage(Sexy::IMAGE_ZEN_GARDENGLOVE, aButtonRect.mX - 6, aButtonRect.mY + aOffsetY - 4);
				}
			}
			else if (aTool == GameObjectType::OBJECT_TYPE_MONEY_SIGN)
			{
				g->DrawImage(Sexy::IMAGE_ZEN_MONEYSIGN, aButtonRect.mX - 5, aButtonRect.mY + aOffsetY - 4);
				if (const auto* context=LawnFusion::GetNativeContext(this))
					TodDrawString(g,StrFormat(_S("%d"),context->money),aButtonRect.mX+19,aButtonRect.mY+49,
						Sexy::FONT_BRIANNETOD12,Color(255,230,140),DrawStringJustification::DS_ALIGN_CENTER);
			}
			else if (aTool == GameObjectType::OBJECT_TYPE_WHEELBARROW)
			{
				DrawZenWheelBarrowButton(g, aOffsetY);
			}
			else if (aTool == GameObjectType::OBJECT_TYPE_TREE_FOOD)
			{
				int aCharges = mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_TREE_FOOD] - PURCHASE_COUNT_OFFSET;
				if (aCharges <= 0)
				{
					g->SetColorizeImages(true);
					g->SetColor(Color(128, 128, 128));
					aCharges = 0;
				}
				if (!mChallenge->TreeOfWisdomCanFeed())
				{
					g->SetColorizeImages(true);
					g->SetColor(Color(128, 128, 128));
				}
				g->DrawImage(Sexy::IMAGE_TREEFOOD, aButtonRect.mX - 6, aButtonRect.mY + aOffsetY - 7);
				g->SetColorizeImages(false);

				SexyString aChargeString = StrFormat(_S("x%d"), aCharges);
				TodDrawString(g, aChargeString, aButtonRect.mX + 64, aButtonRect.mY + aOffsetY + 65, Sexy::FONT_HOUSEOFTERROR16, Color::White, DS_ALIGN_RIGHT);
			}
		}
	}
}

//0x418B70
void Board::DrawShovel(Graphics* g)
{
	const int aViewer = mApp->mNetManager ? mApp->mNetManager->GetMySlot() : 0;
	if (!CanUsePlantTools(aViewer))
		return;
	if (mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN && mApp->mGameMode != GameMode::GAMEMODE_TREE_OF_WISDOM)
	{
		if (mShowShovel && LawnFusion::NativeSourceSwordTool24441Allowed(this,LawnFusion::SourceShovel24441))
		{
			Rect aShovelRect = GetShovelButtonRect();
			g->DrawImage(Sexy::IMAGE_SHOVELBANK, aShovelRect.mX, aShovelRect.mY);

			if (mCursorObject->mCursorType != CursorType::CURSOR_TYPE_SHOVEL)
			{
				if (mChallenge->mChallengeState == (ChallengeState)15)
				{
					g->SetColorizeImages(true);
					g->SetColor(GetFlashingColor(mMainCounter, 75));
				}
				TodDrawImageScaledF(g, Sexy::IMAGE_SHOVEL_HI_RES, aShovelRect.mX + 5, aShovelRect.mY + 5, 0.5f, 0.5f);
				g->SetColorizeImages(false);
			}
			if (mApp->mGameScene == SCENE_PLAYING && !mPaused && mTimeStopCounter <= 0 &&
				!mApp->GetDialogCount() && !mApp->mSeedChooserScreen && !mApp->mNetChatTyping)
			{
				const int aBadgeX = aShovelRect.mX + Sexy::IMAGE_SHOVELBANK->GetWidth() - 4;
				const int aBadgeY = aShovelRect.mY + Sexy::IMAGE_SHOVELBANK->GetHeight() - 4;
				TodDrawString(g, _S("R"), aBadgeX+1, aBadgeY+1,
					Sexy::FONT_PICO129, Color(25, 20, 15), DS_ALIGN_RIGHT);
				TodDrawString(g, _S("R"), aBadgeX, aBadgeY,
					Sexy::FONT_PICO129, Color(255, 239, 183), DS_ALIGN_RIGHT);
			}
		}
	}

	if (!mApp->IsScreenSaver() && (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN || mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM))
	{
		DrawZenButtons(g);
	}
}

//0x418C70
void Board::DrawDebugText(Graphics* g)
{
	SexyString aText;

	switch (mDebugTextMode)
	{
	case DebugTextMode::DEBUG_TEXT_NONE:
		break;

	case DebugTextMode::DEBUG_TEXT_ZOMBIE_SPAWN:
	{
		int aTime = mZombieCountDownStart - mZombieCountDown;
		float aCountDownFraction = (float)aTime / (float)mZombieCountDownStart;

		aText += StrFormat(_S("ZOMBIE SPAWNING DEBUG\n"));
		aText += StrFormat(_S("CurrentWave: %d of %d\n"), mCurrentWave, mNumWaves);
		aText += StrFormat(_S("TimeSinseLastSpawn: %d %s\n"), aTime, aTime > 400 ? _S("") : _S("(too soon)"));
		aText += StrFormat(_S("ZombieCountDown: %d/%d (%.0f%%)\n"), mZombieCountDown, mZombieCountDownStart, aCountDownFraction);

		if (mZombieHealthToNextWave != -1)
		{
			int aTotalHealth = TotalZombiesHealthInWave(mCurrentWave - 1);
			int aHealthRange = max(mZombieHealthWaveStart - mZombieHealthToNextWave, 1);
			float aHealthFraction = (float)(mZombieHealthToNextWave - aTotalHealth + aHealthRange) / (float)aHealthRange;
			aText += StrFormat(_S("ZombieHealth: CurZombieHealth %d trigger %d (%.0f%%)\n"), aTotalHealth, mZombieHealthToNextWave, aHealthFraction * 100);
		}
		else
		{
			aText += StrFormat(_S("ZombieHealth: before first wave\n"));
		}

		if (mHugeWaveCountDown > 0)
		{
			aText += StrFormat(_S("HugeWaveCountDown: %d\n"), mHugeWaveCountDown);
		}

		Zombie* aBossZombie = GetBossZombie();
		if (aBossZombie)
		{
			aText += StrFormat(_S("\nSpawn: %d\n"), aBossZombie->mSummonCounter);
			aText += StrFormat(_S("Stomp: %d\n"), aBossZombie->mBossStompCounter);
			aText += StrFormat(_S("Bungee: %d\n"), aBossZombie->mBossBungeeCounter);
			aText += StrFormat(_S("Head: %d\n"), aBossZombie->mBossHeadCounter);
			aText += StrFormat(_S("Health: %d of %d\n"), aBossZombie->mBodyHealth, aBossZombie->mBodyMaxHealth);
		}

		break;
	}

	case DebugTextMode::DEBUG_TEXT_MUSIC:
	{
		aText += StrFormat(_S("MUSIC DEBUG\n"));
		aText += StrFormat(_S("CurrentWave: %d of %d\n"), mCurrentWave, mNumWaves);

		if (mApp->mMusic->mCurMusicFileMain == MusicFile::MUSIC_FILE_NONE)
		{
			aText += StrFormat(_S("No music"));
		}
		else
		{
			aText += StrFormat(_S("Music Burst: "));

			if (mApp->mMusic->mMusicBurstState == MusicBurstState::MUSIC_BURST_OFF)
			{
				aText += StrFormat(_S("Off"));
			}
			else if (mApp->mMusic->mMusicBurstState == MusicBurstState::MUSIC_BURST_STARTING)
			{
				aText += StrFormat(_S("Starting %d/%d"), mApp->mMusic->mBurstStateCounter, 400);
			}
			else if (mApp->mMusic->mMusicBurstState == MusicBurstState::MUSIC_BURST_ON)
			{
				aText += StrFormat(_S("On at least until %d/%d"), mApp->mMusic->mBurstStateCounter, 800);
			}
			else if (mApp->mMusic->mMusicBurstState == MusicBurstState::MUSIC_BURST_FINISHING)
			{
				aText += StrFormat(_S("Finishing %d/%d"), mApp->mMusic->mBurstStateCounter, 400);
			}

			if (mApp->mMusic->mMusicDrumsState == MusicDrumsState::MUSIC_DRUMS_OFF)
			{
				aText += StrFormat(_S(", Drums off"));
			}
			else if (mApp->mMusic->mMusicDrumsState == MusicDrumsState::MUSIC_DRUMS_ON_QUEUED)
			{
				aText += StrFormat(_S(", Drums queued on"));
			}
			else if (mApp->mMusic->mMusicDrumsState == MusicDrumsState::MUSIC_DRUMS_ON)
			{
				aText += StrFormat(_S(", Drums on"));
			}
			else if (mApp->mMusic->mMusicDrumsState == MusicDrumsState::MUSIC_DRUMS_OFF_QUEUED)
			{
				aText += StrFormat(_S(", Drums queued off"));
			}
			else if (mApp->mMusic->mMusicDrumsState == MusicDrumsState::MUSIC_DRUMS_FADING)
			{
				aText += StrFormat(_S(", Drums fading off %d/%d"), mApp->mMusic->mDrumsStateCounter, 50);
			}
			aText += StrFormat(_S("\n"));

			int aPackedOrderMain = mApp->mMusic->GetMusicOrder(mApp->mMusic->mCurMusicFileMain);
			int aCurrentOrder = LOWORD(aPackedOrderMain);
			aText += StrFormat(_S("Music order %02d row %02d\n"), LOWORD(aPackedOrderMain), HIWORD(aPackedOrderMain) / 4);
			if (mApp->mMusic->mCurMusicTune == MusicTune::MUSIC_TUNE_DAY_GRASSWALK ||
				mApp->mMusic->mCurMusicTune == MusicTune::MUSIC_TUNE_POOL_WATERYGRAVES ||
				mApp->mMusic->mCurMusicTune == MusicTune::MUSIC_TUNE_FOG_RIGORMORMIST ||
				mApp->mMusic->mCurMusicTune == MusicTune::MUSIC_TUNE_ROOF_GRAZETHEROOF)
			{
				int aPackedOrderHihats = mApp->mMusic->GetMusicOrder(mApp->mMusic->mCurMusicFileHihats);
				int aPackedOrderDrums = mApp->mMusic->GetMusicOrder(mApp->mMusic->mCurMusicFileDrums);
				if (aCurrentOrder == LOWORD(aPackedOrderHihats) && aCurrentOrder == LOWORD(aPackedOrderDrums))
				{
					int aDiffHihats = HIWORD(aPackedOrderHihats) - HIWORD(aPackedOrderMain);
					int aDiffDrums = HIWORD(aPackedOrderDrums) - HIWORD(aPackedOrderMain);
					if (abs(aDiffHihats) > 1 || abs(aDiffDrums) > 1)
					{
						aText += StrFormat(_S("Music unsynced hihats %d drums %d\n"), aDiffHihats, aDiffDrums);
					}
				}


				HMUSIC aMusicHandle1 = mApp->mMusic->GetBassMusicHandle(mApp->mMusic->mCurMusicFileMain);
				HMUSIC aMusicHandle2 = mApp->mMusic->GetBassMusicHandle(mApp->mMusic->mCurMusicFileHihats);
				HMUSIC aMusicHandle3 = mApp->mMusic->GetBassMusicHandle(mApp->mMusic->mCurMusicFileDrums);
				float bpm1;
				gBass->BASS_ChannelGetAttribute(aMusicHandle1, BASS_ATTRIB_MUSIC_BPM, &bpm1);
				float bpm2;
				gBass->BASS_ChannelGetAttribute(aMusicHandle2, BASS_ATTRIB_MUSIC_BPM, &bpm1);
				float bpm3;
				gBass->BASS_ChannelGetAttribute(aMusicHandle3, BASS_ATTRIB_MUSIC_BPM, &bpm1);
				aText += StrFormat(_S("bpm1 %d bmp2 %d bpm3 %d\n"), (int)bpm1, (int)bpm2, (int)bpm3);
			}
			else if (mApp->mMusic->mCurMusicTune == MusicTune::MUSIC_TUNE_NIGHT_MOONGRAINS)
			{
				int aPackedOrderDrums = mApp->mMusic->GetMusicOrder(mApp->mMusic->mCurMusicFileDrums);
				aText += StrFormat(_S("Drum order %02d row %02d\n"), LOWORD(aPackedOrderDrums), HIWORD(aPackedOrderDrums) / 4);
				int aDiffDrums = HIWORD(aPackedOrderDrums) - HIWORD(aPackedOrderMain);
				if (abs(aDiffDrums) > 0 && abs(aDiffDrums) <= 128)
				{
					aText += StrFormat(_S("Drums unsynced %d"), aDiffDrums);
				}
			}
		}

		break;
	}

	case DebugTextMode::DEBUG_TEXT_MEMORY:
		aText += StrFormat(_S("MEMORY DEBUG\n"));
		aText += StrFormat(_S("attachments %d\n"), mApp->mEffectSystem->mAttachmentHolder->mAttachments.mSize);
		aText += StrFormat(_S("emitters %d\n"), mApp->mEffectSystem->mParticleHolder->mEmitters.mSize);
		aText += StrFormat(_S("particles %d\n"), mApp->mEffectSystem->mParticleHolder->mParticles.mSize);
		aText += StrFormat(_S("particle systems %d\n"), mApp->mEffectSystem->mParticleHolder->mParticleSystems.mSize);
		aText += StrFormat(_S("trails %d\n"), mApp->mEffectSystem->mTrailHolder->mTrails.mSize);
		aText += StrFormat(_S("reanimation %d\n"), mApp->mEffectSystem->mReanimationHolder->mReanimations.mSize);
		aText += StrFormat(_S("zombies %d\n"), mZombies.mSize);
		aText += StrFormat(_S("plants %d\n"), mPlants.mSize);
		aText += StrFormat(_S("projectiles %d\n"), mProjectiles.mSize);
		aText += StrFormat(_S("coins %d\n"), mCoins.mSize);
		aText += StrFormat(_S("lawn mowers %d\n"), mLawnMowers.mSize);
		aText += StrFormat(_S("grid items %d\n"), mGridItems.mSize);
		break;

	case DebugTextMode::DEBUG_TEXT_COLLISION:
		aText += StrFormat(_S("COLLISION DEBUG\n"));
		break;

	case DebugTextMode::DEBUG_TEXT_GRID_DEBUG:
		aText += StrFormat(_S("GRID DEBUG\n"));
		break;

	default:
		TOD_ASSERT();
		break;
	}

	g->PushState();
	g->SetFont(mDebugFont);
	g->SetColor(Color::Black);
	const int offsetX = mApp->mDDInterface->mWideScreenOffsetX;
	const int offsetY = mApp->mDDInterface->mWideScreenOffsetY;
	g->DrawStringWordWrapped(aText, 10 + offsetX, 89 + offsetY);
	g->DrawStringWordWrapped(aText, 11 + offsetX, 91 + offsetY);
	g->DrawStringWordWrapped(aText, 9 + offsetX, 90 + offsetY);
	g->DrawStringWordWrapped(aText, 11 + offsetX, 90 + offsetY);
	g->SetColor(Color(255, 255, 255));
	g->DrawStringWordWrapped(aText, 10 + offsetX, 90 + offsetY);
	g->PopState();
}

//0x419AE0
void Board::DrawDebugObjectRects(Graphics* g)
{
	g->PushState();
	g->mTransX -= TodAnimateCurve(12, 0, mShakeCounter, 0, mShakeAmountX, TodCurves::CURVE_BOUNCE);
	g->mTransY -= TodAnimateCurve(12, 0, mShakeCounter, 0, mShakeAmountY, TodCurves::CURVE_BOUNCE);
	if (mDebugTextMode == DebugTextMode::DEBUG_TEXT_COLLISION)
	{
		Plant* aPlant = nullptr;
		while (IteratePlants(aPlant))
		{
			if (aPlant->mBurnedCounter != -1)	continue;

			Rect aRect = aPlant->GetPlantRect();
			g->SetColor(Color(0, 255, 0));
			g->DrawRect(aRect);

			Rect aAttackRect = aPlant->GetPlantAttackRect(PlantWeapon::WEAPON_PRIMARY);
			if (aAttackRect.mWidth < BOARD_WIDTH)
			{
				g->SetColor(Color(255, 0, 0));
				g->DrawRect(aAttackRect);
			}

			Rect aSecondaryRect = aPlant->GetPlantAttackRect(PlantWeapon::WEAPON_SECONDARY);
			if (aSecondaryRect.mWidth < BOARD_WIDTH)
			{
				g->SetColor(Color(255, 0, 128));
				g->DrawRect(aSecondaryRect);
			}

			if (aPlant->mSeedType == SeedType::SEED_CHERRYBOMB)
			{
				g->SetColor(Color(255, 255, 0));
				g->DrawCircle(aPlant->mX + 40, aPlant->mY + 40.0f, 115, 115);
			}
			else if (aPlant->mSeedType == SeedType::SEED_EXPLODE_O_NUT)
			{
				g->SetColor(Color(255, 255, 0));
				g->DrawCircle(aPlant->mX + 40, aPlant->mY + 40.0f, 90, 90);
			}
			else if (aPlant->mSeedType == SeedType::SEED_DOOMSHROOM)
			{
				g->SetColor(Color(255, 255, 0));
				g->DrawCircle(aPlant->mX + 40, aPlant->mY + 40.0f, 250, 250);
			}
			else if (aPlant->mSeedType == SeedType::SEED_SCAREDYSHROOM)
			{
				g->SetColor(Color(255, 255, 0));
				g->DrawOval(aPlant->mX + 40, aPlant->mY + 40.0f, 80.0f, 120.0f, 80);
			}
			else if (aPlant->mSeedType == SeedType::SEED_MAGNETSHROOM)
			{
				g->SetColor(Color(255, 255, 0));
				g->DrawOval(aPlant->mX + 40, aPlant->mY + 40, 230.0f, 270.0f, 270);
				g->SetColor(Color(255, 255, 0, 128));
				g->DrawOval(aPlant->mX + 40, aPlant->mY + 40, 280.0f, 320.0f, 320);
			}
		}
		Zombie* aZombie = nullptr;
		while (IterateZombies(aZombie))
		{
			if (!aZombie->IsDeadOrDying())
			{
				Rect aRect = aZombie->GetZombieRect();
				g->SetColor(Color(0, 255, 0));
				g->DrawRect(aRect);

				Rect aAttackRect = aZombie->GetZombieAttackRect();
				g->SetColor(Color(255, 0, 0));
				g->DrawRect(aAttackRect);

				if (aZombie->mZombieType == ZombieType::ZOMBIE_JACK_IN_THE_BOX && aZombie->mZombiePhase != ZombiePhase::PHASE_ZOMBIE_NORMAL)
				{
					if (!aZombie->mMindControlled)
					{
						g->SetColor(Color(255, 255, 0));
						g->DrawCircle(aZombie->mX + 60, aZombie->mY + 60, 90, 90);
					}

					g->SetColor(Color(255, 255, 0, 128));
					g->DrawCircle(aZombie->mX + 60, aZombie->mY + 60, 115, 115);
				}
			}
		}
		LawnMower* aLawnMower = nullptr;
		while (IterateLawnMowers(aLawnMower))
		{
			Rect aAttackRect = aLawnMower->GetLawnMowerAttackRect();
			g->SetColor(Color(255, 0, 0));
			g->DrawRect(aAttackRect);
		}
		Projectile* aProjectile = nullptr;
		while (IterateProjectiles(aProjectile))
		{
			g->SetColor(Color(255, 0, 0));
			Rect aDamageRect = aProjectile->GetProjectileRect();
			g->DrawRect(aDamageRect);
		}
	}
	else if (mDebugTextMode == DebugTextMode::DEBUG_TEXT_GRID_DEBUG)
	{
		g->SetColor(Color(255, 0, 0));

		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
		{
			if (mBackground == BackgroundType::BACKGROUND_GREENHOUSE) 
			{
				for (int i = 0; i < 32; ++i) 
				{
					const SpecialGridPlacement& grid = gGreenhouseGridPlacement[i];
					g->DrawRect(grid.mPixelX, grid.mPixelY, 80, 100);
				}
			}
			else if (mBackground == BackgroundType::BACKGROUND_MUSHROOM_GARDEN) {
				for (int i = 0; i < 8; ++i) 
				{
					const SpecialGridPlacement& grid = gMushroomGridPlacement[i];
					g->DrawRect(grid.mPixelX, grid.mPixelY, 80, 100);
				}
			}
			else if (mBackground == BackgroundType::BACKGROUND_ZOMBIQUARIUM) {
				for (int i = 0; i < 8; ++i)
				{
					const SpecialGridPlacement& grid = gAquariumGridPlacement[i];
					g->DrawRect(grid.mPixelX, grid.mPixelY, 80, 100);
				}
			}
		}
		else
		{
			if (StageHasRoof())	g->mTransY += 10;
			for (int x = 0; x < GetColumnCount(); x++)
			{
				for (int y = 0; y < MAX_GRID_SIZE_Y; y++)
				{
					if (GetGridSquareTypeAt(x, y) == GridSquareType::GRIDSQUARE_NONE || GetGridSquareTypeAt(x, y) == GridSquareType::GRIDSQUARE_DIRT) continue;

					if (StageHasRoof() && x < 5) {
						int topLX = GridToPixelX(x, y);
						int topLY = GridToPixelY(x, y) + 10;
						int topRX = topLX + 80;
						int topRY = GridToPixelY(x + 1, y) + 10;
						int botLY = topLY + 85;
						int botRY = topRY + 85;

						g->DrawLine(topLX, topLY, topRX, topRY);
						g->DrawLine(topRX, topRY, topRX, botRY);
						g->DrawLine(topRX, botRY, topLX, botLY);
						g->DrawLine(topLX, botLY, topLX, topLY);
					}
					else
					{
						g->DrawRect(GridToPixelX(x, y), GridToPixelY(x, y), GetCellPitchX(), StageHasRoof() || StageHas6Rows() ? 85 : 100);
					}
				}
			}
		}
	}
	g->PopState();
}

//0x419EB0
void Board::DrawFadeOut(Graphics* g)
{
	if (mBoardFadeOutCounter < 0 || IsSurvivalStageWithRepick())
		return;
	g->PushState();
	int anAlpha = TodAnimateCurve(200, 0, mBoardFadeOutCounter, 0, 255, TodCurves::CURVE_LINEAR);
	if (mLevel == 9 || mLevel == 19 || mLevel == 29 || mLevel == 39 || mLevel == 49)
	{
		g->SetColor(Color(0, 0, 0, anAlpha));
	}
	else
	{
		g->SetColor(Color(255, 255, 255, anAlpha));
	}
	g->mTransX = 0;
	g->mTransY = 0;
	g->FillRect(0, 0, 800, 600);
	g->PopState();
}

//0x419F60
void Board::DrawTopRightUI(Graphics* g)
{
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
	{
		if (mChallenge->mChallengeState == STATECHALLENGE_ZEN_FADING)
		{
			mMenuButton->mY = TodAnimateCurve(50, 0, mChallenge->mChallengeStateCounter, -10 + mApp->mDDInterface->mWideScreenOffsetY, -50 + WIDESCREEN_OFFSETY + mApp->mDDInterface->mWideScreenOffsetY, TodCurves::CURVE_EASE_IN_OUT);
			mStoreButton->mX = TodAnimateCurve(50, 0, mChallenge->mChallengeStateCounter, 678 + mApp->mDDInterface->mWideScreenOffsetX, mWidth - WIDESCREEN_OFFSETX + mApp->mDDInterface->mWideScreenOffsetX, TodCurves::CURVE_EASE_IN_OUT);
		}
		else
		{
			mMenuButton->mY = -10 + mApp->mDDInterface->mWideScreenOffsetY;
			mStoreButton->mX = 678 + mApp->mDDInterface->mWideScreenOffsetX;
		}
	}

	if (mTutorialState == TutorialState::TUTORIAL_ZEN_GARDEN_COMPLETED)
	{
		g->SetColorizeImages(true);
		g->SetColor(GetFlashingColor(mMainCounter, 75));
	}

	//if (mApp->mGameMode == GameMode::GAMEMODE_UPSELL)
	{
		g->PushState();
		g->TranslateF(-mApp->mDDInterface->mWideScreenOffsetX, -mApp->mDDInterface->mWideScreenOffsetY);
		mMenuButton->Draw(g);
		g->PopState();
	}

	g->SetColorizeImages(false);

	if (mStoreButton && !mApp->IsLastStand()
#ifdef _DS_MINIGAMES
		&& mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_ZOMBIE_TRAP
#endif
		)
	{
		if (mTutorialState == TutorialState::TUTORIAL_ZEN_GARDEN_VISIT_STORE)
		{
			g->SetColorizeImages(true);
			g->SetColor(GetFlashingColor(mMainCounter, 75));
		}

		g->PushState();
		if (mStoreButton->mIsOver && mStoreButton->mIsDown)
		{
			g->TranslateF(1.0f, 1.0f);
		}
		g->TranslateF(-mApp->mDDInterface->mWideScreenOffsetX, -mApp->mDDInterface->mWideScreenOffsetY);
		mStoreButton->Draw(g);
		g->PopState();
		g->SetColorizeImages(false);
	}
}

//0x41A0A0
void Board::DrawUIBottom(Graphics* g)
{
	if (mBackground == BackgroundType::BACKGROUND_ZOMBIQUARIUM)
	{
		g->PushState();
		g->mFastStretch = !mApp->Is3DAccelerated();
		int aWaveTime = abs(mMainCounter / 8 % 22 - 11);
		g->SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
		g->DrawImageCel(Sexy::IMAGE_WAVESIDE, -240, 40, aWaveTime);
		g->DrawImageCel(Sexy::IMAGE_WAVECENTER, -80, 40, aWaveTime);
		g->DrawImageCel(Sexy::IMAGE_WAVECENTER, 80, 40, aWaveTime);
		g->DrawImageCel(Sexy::IMAGE_WAVECENTER, 240, 40, aWaveTime);
		g->DrawImageCel(Sexy::IMAGE_WAVECENTER, 400, 40, aWaveTime);
		g->DrawImageCel(Sexy::IMAGE_WAVECENTER, 560, 40, aWaveTime);
		g->DrawImageCel(Sexy::IMAGE_WAVECENTER, 720, 40, aWaveTime);
		TodDrawImageCelScaled(g, Sexy::IMAGE_WAVESIDE, (1040) - Sexy::IMAGE_WAVESIDE->mWidth, 40, 0, aWaveTime, -1.0f, 1.0f);
		g->PopState();

	}

	if (mBackground == BackgroundType::BACKGROUND_GREENHOUSE || mBackground == BackgroundType::BACKGROUND_ZOMBIQUARIUM)
	{
		g->PushState();
		g->mFastStretch = !mApp->Is3DAccelerated();
		g->SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
		g->DrawImage(
			IMAGE_BACKGROUND_GREENHOUSE_OVERLAY, 
			Rect(WIDESCREEN_OFFSETX, WIDESCREEN_OFFSETY, BOARD_WIDTH - WIDESCREEN_OFFSETX * 2, BOARD_HEIGHT - WIDESCREEN_OFFSETY * 2),
			Rect(0, 0, IMAGE_BACKGROUND_GREENHOUSE_OVERLAY->mWidth, IMAGE_BACKGROUND_GREENHOUSE_OVERLAY->mHeight)
		);
		g->PopState();
	}

	if (mApp->mGameScene != GameScenes::SCENE_ZOMBIES_WON)
	{
		if (!mApp->IsScreenSaver() && mSeedBank->BeginDraw(g))
		{
			mSeedBank->Draw(g);
			mSeedBank->EndDraw(g);
		}

#ifdef _DS_MINIGAMES
		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE && mApp->mGameScene == SCENE_PLAYING) {
			int aCelWidth = Sexy::IMAGE_FLAGMETER->GetCelWidth();
			int aCelHeight = Sexy::IMAGE_FLAGMETER->GetCelHeight();
			int posX = 340 - aCelWidth / 2, posY = 41;


			g->PushState();

			TodDrawImageCelScaled(g, Sexy::IMAGE_FLAGMETER, posX, posY, 0, 0, 1.65f, 1.0f);

			int aClipWidth = TodAnimateCurve(0, 2000, mChallenge->mChallengeStateCounter, 0, 143, TodCurves::CURVE_LINEAR);

			Rect aSrcRect(7, aCelHeight + 7, aClipWidth, aCelHeight);
			Rect aDstRect(posX + 7, posY + 7, aClipWidth * 1.65f + 11, aCelHeight);

			g->SetColorizeImages(true);
			g->SetColor(Color(255, 0, 0));
			g->SetClipRect(posX + 7, posY + 7, aCelWidth * 1.65f + 11, aCelHeight - 18);
			g->DrawImage(Sexy::IMAGE_FLAGMETER, aDstRect, aSrcRect);
			g->SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
			g->DrawImage(Sexy::IMAGE_FLAGMETER, aDstRect, aSrcRect);

			g->PopState();

			bool shoutAllowed = false;
			if (mChallenge->mChallengeStateCounter == 2000)
			{
				Plant* aPlant = nullptr;
				while (IteratePlants(aPlant))
				{
					if (aPlant->mSeedType == SeedType::SEED_PEASHOOTER && (aPlant->mState == PlantState::STATE_HEAT_WAVE_EXHAUSTED || aPlant->mState == PlantState::STATE_HEAT_WAVE_EXHAUSTED_2))
					{
						shoutAllowed = true;
						break;
					}
				}
			}
			if (shoutAllowed) TodDrawString(g, _S("[SHOUT_LABEL]"), posX + 5, posY - 3, Sexy::FONT_HOUSEOFTERROR20, Color(0xFF0000), DS_ALIGN_LEFT);
		}
#endif

#ifdef _DS_MINIGAMES
		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIE_TRAP)
		{
			float fX = (BOARD_WIDTH - IMAGE_BRAIN->GetWidth()) / 2.0f;
			g->DrawImageF(IMAGE_BRAIN, fX, 0.0f);
			SexyTransform2D aTransform;
			aTransform.LoadIdentity();
			aTransform.m02 = fX + 5 + g->mTransX;
			aTransform.m12 = IMAGE_BRAIN->GetHeight() + g->mTransY;
			TodDrawStringMatrix(g, Sexy::FONT_CONTINUUMBOLD14OUTLINE, aTransform, to_string(4), Color::Black);
			TodDrawStringMatrix(g, Sexy::FONT_CONTINUUMBOLD14, aTransform, to_string(4), Color::White);
		}
#endif

		if (mAdvice->mMessageStyle == MessageStyle::MESSAGE_STYLE_SLOT_MACHINE)
		{
			mAdvice->Draw(g);
		}
	}

	DrawShovel(g);
	if (!mApp->IsScreenSaver() && !StageHasFog())
	{
		DrawTopRightUI(g);
	}
}

//0x41A2A0
void Board::DrawUICoinBank(Graphics* g)
{
	if (mApp->mGameScene != GameScenes::SCENE_PLAYING && mApp->mCrazyDaveState == CrazyDaveState::CRAZY_DAVE_OFF)
		return;

	const auto* aFusionContext = LawnFusion::GetNativeContext(this);
	if (mCoinBankFadeCount <= 0 && !aFusionContext)
		return;

	int aPosX = 57;
	int aPosY = 599 - Sexy::IMAGE_COINBANK->GetHeight();
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN || mApp->mCrazyDaveState != CrazyDaveState::CRAZY_DAVE_OFF)
	{
		aPosX = 450 - mX;
	}

	g->SetColorizeImages(true);
	int anAlpha = aFusionContext ? 255 : ClampInt(255 * mCoinBankFadeCount / 15, 0, 255);
	g->SetColor(Color(255, 255, 255, anAlpha));
	g->DrawImage(Sexy::IMAGE_COINBANK, aPosX, aPosY);

	g->SetColor(Color(180, 255, 90, anAlpha));
	g->SetFont(Sexy::FONT_CONTINUUMBOLD14);
	SexyString aCoinLabel = aFusionContext ? StrFormat(_S("$%d"),aFusionContext->money) : mApp->GetMoneyString(mApp->mPlayerInfo->mCoins);
	g->DrawString(aCoinLabel, aPosX + 116 - Sexy::FONT_CONTINUUMBOLD14->StringWidth(aCoinLabel), aPosY + 24);
	g->SetColorizeImages(false);
}

//0x41A430
void Board::ClearFogAroundPlant(Plant* thePlant, int theSize)
{
	//int aFogFadeOutSpeed = mFogBlownCountDown >= 2000 ? 40 : mFogBlownCountDown > 0 ? 2 : 6;
	int aFogFadeOutSpeed = 6;
	if (mFogBlownCountDown > 0 && mFogBlownCountDown < 2000)
	{
		aFogFadeOutSpeed = 2;
	}
	else if (mFogBlownCountDown > 0)
	{
		aFogFadeOutSpeed = 40;
	}

	if (theSize == 4)
	{
		// Fog tiles overlap and use an 85px row pitch even on a 100px lawn.
		// Map their centers to the Plantern's three actual lawn columns/rows.
		const bool aSoftware = !mApp->Is3DAccelerated();
		Image* aFogImage = aSoftware ? Sexy::IMAGE_FOG_SOFTWARE : Sexy::IMAGE_FOG;
		const int aRowHeight = StageHas6Rows() ? 85 : 100;
		const int aLeft = GridToPixelX(thePlant->mPlantCol, thePlant->mRow) - 80;
		const int aTop = GridToPixelY(thePlant->mPlantCol, thePlant->mRow) - aRowHeight;
		for (int x = LeftFogColumn(); x < MAX_GRID_SIZE_X + 4; x++)
		{
			for (int y = 0; y < MAX_GRID_SIZE_Y + 1; y++)
			{
				const float aCenterX = x * 80 + mFogOffset - 15 + (aSoftware ? 10 : 0) + aFogImage->GetCelWidth() * 0.5f;
				const float aCenterY = y * 85 + 20 + (aSoftware ? 3 : 0) + aFogImage->GetCelHeight() * 0.5f;
				if (aCenterX >= aLeft && aCenterX < aLeft + 240 &&
					aCenterY >= aTop && aCenterY < aTop + aRowHeight * 3)
				{
					mGridCelFog[x][y] = max(mGridCelFog[x][y] - aFogFadeOutSpeed, 0);
				}
			}
		}
		return;
	}

	int aLeft = LeftFogColumn();
	int aFogOffsetX = (mFogOffset + 50) / 100;
	int aStartX = thePlant->mPlantCol - theSize - aFogOffsetX;
	int aEndX = thePlant->mPlantCol + theSize - aFogOffsetX;
	aStartX = max(aStartX, aLeft);
	aEndX = min(aEndX, MAX_GRID_SIZE_X + 4);

	int aStartY = thePlant->mRow - theSize;
	int aEndY = thePlant->mRow + theSize;
	aStartY = max(aStartY, 0);
	aEndY = min(aEndY, MAX_GRID_SIZE_Y);

	for (int x = aStartX; x <= aEndX; x++)
	{
		for (int y = aStartY; y <= aEndY; y++)
		{
			int aDistX = abs(x + aFogOffsetX - thePlant->mPlantCol);
			int aDistY = abs(y - thePlant->mRow);
			if (aDistX + aDistY >= theSize)
			{
				continue;
			}

			mGridCelFog[x][y] = max(mGridCelFog[x][y] - aFogFadeOutSpeed, 0);
		}
	}
}

//0x41A5D0
void Board::UpdateFog()
{
	if (!StageHasFog())
		return;

	//int aFogFadeInSpeed = mFogBlownCountDown >= 2000 ? 20 : mFogBlownCountDown > 0 ? 1 : 3;
	int aFogFadeInSpeed = 3;
	if (mFogBlownCountDown > 0 && mFogBlownCountDown < 2000)
	{
		aFogFadeInSpeed = 1;
	}
	else if (mFogBlownCountDown > 0)
	{
		aFogFadeInSpeed = 20;
	}

	int aLeft = LeftFogColumn();
	for (int x = aLeft; x < MAX_GRID_SIZE_X + 4; x++)
	{
		for (int y = 0; y < MAX_GRID_SIZE_Y + 1; y++)
		{
			int aFogMax = x == aLeft ? 200 : 255;
			mGridCelFog[x][y] = min(mGridCelFog[x][y] + aFogFadeInSpeed, aFogMax);
		}
	}

	if (LawnFusion::IsNativeFusionBoard(this))
	{
		// One native91-alpha owner; source light family/ranges are sampled at
		// the native fog tiles' real centers. No second FogBlock actor list.
		const bool aSoftware=!mApp->Is3DAccelerated();
		Image* aFogImage=aSoftware?Sexy::IMAGE_FOG_SOFTWARE:Sexy::IMAGE_FOG;
		if(!aFogImage)return;
		const float aCellX=float(GridToPixelX(0,0)+GetCellPitchX()*.5f);
		const float aCellY=float(GridToPixelY(0,0)+50); // Same source row anchor as Projection313/field art.
		for(int x=aLeft;x<MAX_GRID_SIZE_X+4;++x)for(int y=0;y<MAX_GRID_SIZE_Y+1;++y)
		{
			const float aX=x*80.f+mFogOffset-15+(aSoftware?10:0)+aFogImage->GetCelWidth()*.5f;
			const float aY=y*85.f+20+(aSoftware?3:0)+aFogImage->GetCelHeight()*.5f;
			const int aCol=LawnFusion::FusionFogSampleCell357(aX,aCellX,float(GetCellPitchX()));
			const int aRow=LawnFusion::FusionFogSampleCell357(aY,aCellY,85.f);
			Plant* aSourcePlant=nullptr;bool aLit=LawnFusion::GetNativeTravelLight369(this)>0;
			while(IteratePlants(aSourcePlant))
			{
				const auto* aData=LawnFusion::GetNativePlantData(aSourcePlant);
				if(!aData||aSourcePlant->mDead||!aSourcePlant->mIsOnBoard||aSourcePlant->mSquished)continue;
				const auto* aBody=mApp->ReanimationTryToGet(aSourcePlant->mBodyReanimID);
				if(!aBody||aBody->mDead||aBody->mAnimRate==0)continue;
				if(LawnFusion::FusionFogLightRange357(LawnFusion::FusionFogLightKind357(aData->kind),
					aSourcePlant->mPlantCol,aSourcePlant->mRow,aCol,aRow)){aLit=true;break;}
			}
			if(aLit)
			{
				const int aFade=mFogBlownCountDown>=2000?40:mFogBlownCountDown>0?2:6;
				mGridCelFog[x][y]=max(mGridCelFog[x][y]-aFade,0);
			}
		}
		return;
	}
	Plant* aPlant = nullptr;
	while (IteratePlants(aPlant))
	{
		if (aPlant->NotOnGround())
			continue;

		if (aPlant->mSeedType == SeedType::SEED_PLANTERN)
		{
			ClearFogAroundPlant(aPlant, 4);
		}
		else if (aPlant->mSeedType == SeedType::SEED_TORCHWOOD)
		{
			ClearFogAroundPlant(aPlant, 1);
		}
	}
}

//0x41A730
void Board::DrawFog(Graphics* g)
{
	Image* aImageFog = mApp->Is3DAccelerated() ? Sexy::IMAGE_FOG : Sexy::IMAGE_FOG_SOFTWARE;
	for (int x = 0; x < MAX_GRID_SIZE_X + 4; x++)
	{
		for (int y = 0; y < MAX_GRID_SIZE_Y + 1; y++)
		{
			int aFadeAmount = mGridCelFog[x][y];

			if (aFadeAmount == 0)
				continue;

			// 取得格子内的雾的形状（第 6 行的雾的形状采用与第 0 行相同）
			// { sub eax,edx } 向前 [y / 6] 列，但 y 超出上限 y - 5 行，故相当于列不变，行 = y % 6；
			int aCelLook = mGridCelLook[x][y % MAX_GRID_SIZE_Y];
			int aCelCol = aCelLook % 8;
			// 本格浓雾横坐标 = 列 * 80 + 浓雾偏移 - 15，纵坐标 = 行 * 85 + 20
			float aPosX = x * 80 + mFogOffset - 15;
			float aPosY = y * 85 + 20;
			// 开始计算周期变化的颜色，aTime 为根据主计时计算的时间
			float aTime = mMainCounter * PI * 2;
			// 与行、列有关的初始相位
			float aPhaseX = 6 * PI * x / MAX_GRID_SIZE_X;
			float aPhaseY = 6 * PI * y / MAX_GRID_SIZE_Y;
			// 根据初相和时间计算当前相位
			float aMotion = 13 + 4 * sin(aTime / 900 + aPhaseY) + 8 * sin(aTime / 500 + aPhaseX);

			int aColorVariant = 255 - aCelLook * 1.5 - aMotion * 1.5;
			int aLightnessVariant = 255 - aCelLook - aMotion;
			if (!mApp->Is3DAccelerated())
			{
				aPosX += 10;
				aPosY += 3;
				aCelCol = aCelLook % Sexy::IMAGE_FOG_SOFTWARE->mNumCols;
				aColorVariant = 255;
				aLightnessVariant = 255;
			}

			g->PushState();
			g->SetColorizeImages(true);
			g->SetColor(Color(aColorVariant, aColorVariant, aLightnessVariant, aFadeAmount));

			Rect srcRect(aImageFog->GetCelWidth() * aCelCol, 0, aImageFog->GetCelWidth(), aImageFog->GetCelHeight());
			g->DrawImageF(aImageFog, aPosX, aPosY, srcRect);
			//g->DrawImageCel(aImageFog, aPosX + 31, aPosY, aCelCol, 0);
			if (x == MAX_GRID_SIZE_X - 1)
			{
				g->DrawImageF(aImageFog, aPosX + 80, aPosY, srcRect);
				//g->DrawImageCel(aImageFog, aPosX + 80 + 31, aPosY, aCelCol, 0);
			}
			g->PopState();
		}
	}
}

void Board::DrawCover(Graphics* g)
{
	LawnFusion::NativeFieldView277 field;
	if(LawnFusion::QueryNativeFusionField277(this,field)&&field.sourceSelected&&field.artReady)return;
	g->PushState();
	switch (mBackground)
	{
	case BackgroundType::BACKGROUND_1_DAY:
		g->DrawImage(Sexy::IMAGE_BACKGROUND1_COVER, 685, 557);
		break;
	case BackgroundType::BACKGROUND_2_NIGHT:
		g->DrawImage(Sexy::IMAGE_BACKGROUND2_COVER, 685, 557);
		break;
	case BackgroundType::BACKGROUND_3_POOL:
		g->DrawImage(Sexy::IMAGE_BACKGROUND3_COVER, 671, 613);
		break;
	case BackgroundType::BACKGROUND_4_FOG:
		g->DrawImage(Sexy::IMAGE_BACKGROUND4_COVER, 671, 613);
		break;
	}
	g->PopState();
}

void Board::DrawForeGround(Graphics* g)
{
	LawnFusion::NativeFieldView277 field;
	if(LawnFusion::QueryNativeFusionField277(this,field)&&field.sourceSelected&&field.artReady)return;
	switch (mBackground)
	{
		case BackgroundType::BACKGROUND_5_ROOF:
			g->DrawImageF(Sexy::IMAGE_TREES, mTreeX, WIDESCREEN_OFFSETY);
			g->DrawImageF(Sexy::IMAGE_POLE, mPoleX, WIDESCREEN_OFFSETY);
			break;
		case BackgroundType::BACKGROUND_6_BOSS:
			g->DrawImageF(Sexy::IMAGE_NIGHT_TREES, mTreeX, WIDESCREEN_OFFSETY);
			g->DrawImageF(Sexy::IMAGE_NIGHT_POLE, mPoleX, WIDESCREEN_OFFSETY);
			break;
	}
}

//0x41AA00
bool Board::IsScaryPotterDaveTalking()
{
	return mApp->IsScaryPotterLevel() && mNextSurvivalStageCounter > 0 && mApp->mCrazyDaveState != CrazyDaveState::CRAZY_DAVE_OFF;
}

//0x41AA40
void Board::DrawUITop(Graphics* g)
{
    LawnFusion::DrawNativeBossTools366(this,g);
    LawnFusion::DrawNativeTower41Menu(this,g);
    LawnFusion::DrawNativeSourceStarMission41(this,g);
    LawnFusion::DrawNativeSourcePaintingUI210_41(this,g);
    LawnFusion::DrawNativeSourcePumpinerChest41(this,g);
	/*{
		__m256i value = _mm256_set1_epi32(0xFF000000);
		__m256i trans_value = _mm256_set1_epi32(0);

		{
			int i;
			for (i = 0; i <= BOARD_WIDTH * BOARD_HEIGHT - 8; i += 8) {
				_mm256_storeu_si256(reinterpret_cast<__m256i*>(&mApp->mDarknessEffect->mBits[i]), value);
			}
			for (; i < BOARD_WIDTH * BOARD_HEIGHT; i++)
			{
				mApp->mDarknessEffect->mBits[i] = 0xFF000000;
			}
		}

		const Rect screenRect{ 0, 0, BOARD_WIDTH, BOARD_HEIGHT };
		const int PLANTERN_RANGE = 250;
		const int TORCHWOOD_RANGE = 125;

		Plant* aPlant = nullptr;
		while (IteratePlants(aPlant)) {
			if (aPlant->mSeedType != SeedType::SEED_PLANTERN && aPlant->mSeedType != SeedType::SEED_TORCHWOOD) continue;

			int centerX = aPlant->mX + 40;
			int centerY = aPlant->mY + 40;

			int aRange = PLANTERN_RANGE;
			if (aPlant->mSeedType == SeedType::SEED_TORCHWOOD) {
				aRange = TORCHWOOD_RANGE;
				centerY -= 20;
			}

			Rect aLightRect = { centerX - aRange , centerY - aRange, aRange * 2, aRange * 2 };
			aLightRect = aLightRect.Intersection(screenRect);
			if (aLightRect.mWidth == 0 || aLightRect.mHeight == 0)	continue;
			for (int x = aLightRect.mX; x < aLightRect.mX + aLightRect.mWidth; x += 8) { // Process 8 pixels at once
				for (int y = aLightRect.mY; y < aLightRect.mY + aLightRect.mHeight; y++) {
					int index = y * BOARD_WIDTH + x;

					__m256i xOffset = _mm256_setr_epi32(0, 1, 2, 3, 4, 5, 6, 7);
					__m256i xVals = _mm256_add_epi32(_mm256_set1_epi32(x), xOffset);

					__m256i dx = _mm256_sub_epi32(xVals, _mm256_set1_epi32(centerX));
					__m256i dy = _mm256_sub_epi32(_mm256_set1_epi32(y), _mm256_set1_epi32(centerY));

					__m256i dx_squared = _mm256_mullo_epi32(dx, dx);
					__m256i dy_squared = _mm256_mullo_epi32(dy, dy);
					__m256i distance_squared = _mm256_add_epi32(dx_squared, dy_squared);

					__m256 distance = _mm256_sqrt_ps(_mm256_cvtepi32_ps(distance_squared));
					__m256 range = _mm256_set1_ps(aRange);
					__m256 lightFactor = _mm256_sub_ps(_mm256_set1_ps(1.0f), _mm256_div_ps(distance, range));

					lightFactor = _mm256_max_ps(_mm256_setzero_ps(), _mm256_min_ps(lightFactor, _mm256_set1_ps(1.0f))); // clamp(0, lightFactor, 1.0f)

					__m256i subtract_alpha = _mm256_cvtps_epi32(_mm256_mul_ps(lightFactor, _mm256_set1_ps(255.0f))); // lightFactor * 255

					__m256i existing_value = _mm256_loadu_si256(reinterpret_cast<__m256i*>(&mApp->mDarknessEffect->mBits[index])); // Get the dest pixel

					__m256i current_alpha = _mm256_srli_epi32(existing_value, 24); // current_alpha >> 24 -> 0xFF000000 to 0xFF
					__m256i new_alpha = _mm256_sub_epi32(current_alpha, subtract_alpha); // current_alpha - subtract_alpha

					new_alpha = _mm256_max_epi32(new_alpha, _mm256_setzero_si256()); // max(new_alpha, 0)

					new_alpha = _mm256_slli_epi32(new_alpha, 24); // new_alpha << 24 -> 0xFF to 0xFF000000
					__m256i final_value = _mm256_or_si256(_mm256_and_si256(existing_value, _mm256_set1_epi32(0x00FFFFFF)), new_alpha); // 0x00FFFFFF | newAlpha

					_mm256_storeu_si256(reinterpret_cast<__m256i*>(&mApp->mDarknessEffect->mBits[index]), final_value);
				}
			}
		}

		const int FIREBALL_RANGE = 50;
		Projectile* aProjectile = nullptr;
		while (IterateProjectiles(aProjectile)) {
			if (aProjectile->mProjectileType != ProjectileType::PROJECTILE_FIREBALL)	continue;

			int centerX = aProjectile->mPosX + 10;
			int centerY = aProjectile->mPosY + 10;

			Rect aLightRect = { centerX - FIREBALL_RANGE, centerY - FIREBALL_RANGE, FIREBALL_RANGE * 2, FIREBALL_RANGE * 2 };
			aLightRect = aLightRect.Intersection(screenRect);
			for (int x = aLightRect.mX; x < aLightRect.mX + aLightRect.mWidth; x+=8) {
				for (int y = aLightRect.mY; y < aLightRect.mY + aLightRect.mHeight; y++) {
					int index = y * BOARD_WIDTH + x;

					__m256i xOffset = _mm256_setr_epi32(0, 1, 2, 3, 4, 5, 6, 7);
					__m256i xVals = _mm256_add_epi32(_mm256_set1_epi32(x), xOffset);

					__m256i dx = _mm256_sub_epi32(xVals, _mm256_set1_epi32(centerX));
					__m256i dy = _mm256_sub_epi32(_mm256_set1_epi32(y), _mm256_set1_epi32(centerY));

					__m256i dx_squared = _mm256_mullo_epi32(dx, dx);
					__m256i dy_squared = _mm256_mullo_epi32(dy, dy);
					__m256i distance_squared = _mm256_add_epi32(dx_squared, dy_squared);

					__m256 distance = _mm256_sqrt_ps(_mm256_cvtepi32_ps(distance_squared));
					__m256 range = _mm256_set1_ps(FIREBALL_RANGE);
					__m256 lightFactor = _mm256_sub_ps(_mm256_set1_ps(1.0f), _mm256_div_ps(distance, range));

					lightFactor = _mm256_max_ps(_mm256_setzero_ps(), _mm256_min_ps(lightFactor, _mm256_set1_ps(1.0f)));

					__m256i subtract_alpha = _mm256_cvtps_epi32(_mm256_mul_ps(lightFactor, _mm256_set1_ps(255.0f)));

					__m256i existing_value = _mm256_loadu_si256(reinterpret_cast<__m256i*>(&mApp->mDarknessEffect->mBits[y * BOARD_WIDTH + x]));

					__m256i current_alpha = _mm256_srli_epi32(existing_value, 24);
					__m256i new_alpha = _mm256_sub_epi32(current_alpha, subtract_alpha);

					new_alpha = _mm256_max_epi32(new_alpha, _mm256_setzero_si256());

					new_alpha = _mm256_slli_epi32(new_alpha, 24);
					__m256i final_value = _mm256_or_si256(_mm256_and_si256(existing_value, _mm256_set1_epi32(0x00FFFFFF)), new_alpha);

					_mm256_storeu_si256(reinterpret_cast<__m256i*>(&mApp->mDarknessEffect->mBits[y * BOARD_WIDTH + x]), final_value);
				}
			}
		}

		const int COIN_RANGE = 50;
		Coin* aCoin = nullptr;
		while (IterateCoins(aCoin)) {
			if (aCoin->mIsBeingCollected)	continue;

			int centerX = aCoin->mPosX + 30;
			int centerY = aCoin->mPosY + 30;

			Rect aLightRect = { centerX - COIN_RANGE, centerY - COIN_RANGE, COIN_RANGE * 2, COIN_RANGE * 2 };
			aLightRect = aLightRect.Intersection(screenRect);
			for (int x = aLightRect.mX; x < aLightRect.mX + aLightRect.mWidth; x += 8) {
				for (int y = aLightRect.mY; y < aLightRect.mY + aLightRect.mHeight; y++) {
					int index = y * BOARD_WIDTH + x;

					__m256i xOffset = _mm256_setr_epi32(0, 1, 2, 3, 4, 5, 6, 7);
					__m256i xVals = _mm256_add_epi32(_mm256_set1_epi32(x), xOffset);

					__m256i dx = _mm256_sub_epi32(xVals, _mm256_set1_epi32(centerX));
					__m256i dy = _mm256_sub_epi32(_mm256_set1_epi32(y), _mm256_set1_epi32(centerY));

					__m256i dx_squared = _mm256_mullo_epi32(dx, dx);
					__m256i dy_squared = _mm256_mullo_epi32(dy, dy);
					__m256i distance_squared = _mm256_add_epi32(dx_squared, dy_squared);

					__m256 distance = _mm256_sqrt_ps(_mm256_cvtepi32_ps(distance_squared));
					__m256 range = _mm256_set1_ps(COIN_RANGE);
					__m256 lightFactor = _mm256_sub_ps(_mm256_set1_ps(1.0f), _mm256_div_ps(distance, range));

					lightFactor = _mm256_max_ps(_mm256_setzero_ps(), _mm256_min_ps(lightFactor, _mm256_set1_ps(1.0f)));

					__m256i subtract_alpha = _mm256_cvtps_epi32(_mm256_mul_ps(lightFactor, _mm256_set1_ps(255.0f)));

					__m256i existing_value = _mm256_loadu_si256(reinterpret_cast<__m256i*>(&mApp->mDarknessEffect->mBits[y * BOARD_WIDTH + x]));

					__m256i current_alpha = _mm256_srli_epi32(existing_value, 24);
					__m256i new_alpha = _mm256_sub_epi32(current_alpha, subtract_alpha);

					new_alpha = _mm256_max_epi32(new_alpha, _mm256_setzero_si256());

					new_alpha = _mm256_slli_epi32(new_alpha, 24);
					__m256i final_value = _mm256_or_si256(_mm256_and_si256(existing_value, _mm256_set1_epi32(0x00FFFFFF)), new_alpha);

					_mm256_storeu_si256(reinterpret_cast<__m256i*>(&mApp->mDarknessEffect->mBits[y * BOARD_WIDTH + x]), final_value);
				}
			}
		}

		for (auto it = mLightSourceV.begin(); it != mLightSourceV.end(); ++it) {
			const std::pair<int, Rect>& rects = *it;

			int centerX = rects.second.mX + rects.second.mWidth / 2;
			int centerY = rects.second.mY + rects.second.mHeight / 2;

			for (int x = rects.second.mX; x < rects.second.mX + rects.second.mWidth; x += 8) {
				for (int y = rects.second.mY; y < rects.second.mY + rects.second.mHeight; y++) {
					int index = y * BOARD_WIDTH + x;

					__m256i xOffset = _mm256_setr_epi32(0, 1, 2, 3, 4, 5, 6, 7);
					__m256i xVals = _mm256_add_epi32(_mm256_set1_epi32(x), xOffset);

					__m256i dx = _mm256_sub_epi32(xVals, _mm256_set1_epi32(centerX));
					__m256i dy = _mm256_sub_epi32(_mm256_set1_epi32(y), _mm256_set1_epi32(centerY));

					__m256i dx_squared = _mm256_mullo_epi32(dx, dx);
					__m256i dy_squared = _mm256_mullo_epi32(dy, dy);
					__m256i distance_squared = _mm256_add_epi32(dx_squared, dy_squared);

					__m256 distance = _mm256_sqrt_ps(_mm256_cvtepi32_ps(distance_squared));
					__m256 range = _mm256_set1_ps(rects.second.mHeight / 2);
					__m256 percent = _mm256_set1_ps(1.0f);
					percent = _mm256_mul_ps(percent, _mm256_div_ps(_mm256_set1_ps(rects.first), _mm256_set1_ps(50.0f)));
					__m256 lightFactor = _mm256_sub_ps(percent, _mm256_div_ps(distance, range));

					lightFactor = _mm256_max_ps(_mm256_setzero_ps(), _mm256_min_ps(lightFactor, _mm256_set1_ps(1.0f)));

					__m256i subtract_alpha = _mm256_cvtps_epi32(_mm256_mul_ps(lightFactor, _mm256_set1_ps(255.0f)));

					__m256i existing_value = _mm256_loadu_si256(reinterpret_cast<__m256i*>(&mApp->mDarknessEffect->mBits[y * BOARD_WIDTH + x]));

					__m256i current_alpha = _mm256_srli_epi32(existing_value, 24);
					__m256i new_alpha = _mm256_sub_epi32(current_alpha, subtract_alpha);

					new_alpha = _mm256_max_epi32(new_alpha, _mm256_setzero_si256());

					new_alpha = _mm256_slli_epi32(new_alpha, 24);
					__m256i final_value = _mm256_or_si256(_mm256_and_si256(existing_value, _mm256_set1_epi32(0x00FFFFFF)), new_alpha);

					_mm256_storeu_si256(reinterpret_cast<__m256i*>(&mApp->mDarknessEffect->mBits[y * BOARD_WIDTH + x]), final_value);
				}
			}
		}

	const int CURSOR_RANGE = 150;

	{
		int centerX = mCursorObject->mX + 20;
		int centerY = mCursorObject->mY + 40;
		Rect aLightRect = { centerX - CURSOR_RANGE, centerY - CURSOR_RANGE, CURSOR_RANGE * 2, CURSOR_RANGE * 2 };
		aLightRect = aLightRect.Intersection(screenRect);

		const __m256i xOffset = _mm256_setr_epi32(0, 1, 2, 3, 4, 5, 6, 7);
		const __m256 range = _mm256_set1_ps(static_cast<float>(CURSOR_RANGE));
		const __m256 maxLight = _mm256_set1_ps(1.0f);
		const __m256 zeroLight = _mm256_setzero_ps();
		const __m256i alphaMask = _mm256_set1_epi32(0x00FFFFFF);
		const __m256i zeroAlpha = _mm256_setzero_si256();

		for (int y = aLightRect.mY; y < aLightRect.mY + aLightRect.mHeight; y++)
		{
			int rowStart = y * BOARD_WIDTH + aLightRect.mX;
			int x = 0;

			for (; x <= aLightRect.mWidth - 8; x += 8)
			{
				__m256i xVals = _mm256_add_epi32(_mm256_set1_epi32(aLightRect.mX + x), xOffset);

				__m256i dx = _mm256_sub_epi32(xVals, _mm256_set1_epi32(centerX));
				__m256i dy = _mm256_sub_epi32(_mm256_set1_epi32(y), _mm256_set1_epi32(centerY));

				__m256i dx_squared = _mm256_mullo_epi32(dx, dx);
				__m256i dy_squared = _mm256_mullo_epi32(dy, dy);
				__m256 distance_squared_f = _mm256_cvtepi32_ps(_mm256_add_epi32(dx_squared, dy_squared));

				__m256 distance = _mm256_sqrt_ps(distance_squared_f);
				__m256 lightFactor = _mm256_sub_ps(maxLight, _mm256_div_ps(distance, range));

				lightFactor = _mm256_max_ps(zeroLight, _mm256_min_ps(lightFactor, maxLight));

				__m256i subtract_alpha = _mm256_cvtps_epi32(_mm256_mul_ps(lightFactor, _mm256_set1_ps(255.0f)));

				__m256i existing_value = _mm256_loadu_si256(reinterpret_cast<__m256i*>(&mApp->mDarknessEffect->mBits[rowStart + x]));

				__m256i current_alpha = _mm256_srli_epi32(existing_value, 24);
				__m256i new_alpha = _mm256_sub_epi32(current_alpha, subtract_alpha);
				new_alpha = _mm256_max_epi32(new_alpha, zeroAlpha);

				new_alpha = _mm256_slli_epi32(new_alpha, 24);
				__m256i final_value = _mm256_or_si256(_mm256_and_si256(existing_value, alphaMask), new_alpha);

				_mm256_storeu_si256(reinterpret_cast<__m256i*>(&mApp->mDarknessEffect->mBits[rowStart + x]), final_value);
			}

			for (; x < aLightRect.mWidth; x++)
			{
				int index = rowStart + x;
				int dx = (aLightRect.mX + x) - centerX;
				int dy = y - centerY;
				float distance = sqrt(dx * dx + dy * dy);
				float lightFactor = max(0.0f, 1.0f - (distance / CURSOR_RANGE));

				int subtract_alpha = static_cast<int>(lightFactor * 255.0f);
				int existing_value = mApp->mDarknessEffect->mBits[index];

				int current_alpha = (existing_value >> 24) & 0xFF;
				int new_alpha = max(0, current_alpha - subtract_alpha);
				int final_value = (new_alpha << 24) | (existing_value & 0x00FFFFFF);

				mApp->mDarknessEffect->mBits[index] = final_value;
			}
		}
	}

		++mApp->mDarknessEffect->mBitsChangedCount;
		g->DrawImage(mApp->mDarknessEffect, 0, 0);
	}*/

	//DrawUIBottom(g);

	// mMenuButton->Draw(g);

	if (!mApp->IsScreenSaver() && StageHasFog())
	{
		DrawTopRightUI(g);
	}
	if (const auto* context = LawnFusion::GetNativeContext(this); context && context->fieldButton)
	{
		g->PushState();
		g->TranslateF(-mApp->mDDInterface->mWideScreenOffsetX, -mApp->mDDInterface->mWideScreenOffsetY);
		context->fieldButton->Draw(g);
		g->PopState();
		// The Fusion tool sits below the bank, beyond the bottom-UI layer.
		// Draw it with the other overlays so the foreground cannot cover it.
		if (!mApp->IsScreenSaver()) DrawZenButtons(g);
	}

	if (mTimeStopCounter > 0)
	{
		g->PushState();
		g->mTransX = 0;
		g->mTransY = 0;
		g->SetColor(Color(200, 200, 200, 210));
		g->FillRect(0, 0, 800, 600);
		g->PopState();
	}

	if (mNukeCounter > 0)
	{
		g->PushState();
		g->mTransX = 0;
		g->mTransY = 0;
		g->SetColor(Color(255, 255, 255, (int)(min(mNukeCounter, 150) / 150.0f * 255)));
		g->FillRect(0, 0, 800, 600);
		g->PopState();
	}

	if (!mApp->IsScreenSaver() && (mApp->mGameScene == GameScenes::SCENE_PLAYING || mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM))
	{
#ifdef _REPLANTED_SPEED_CONTROL
		if (mAllowSpeedMod && !mLevelAwardSpawned && mApp->mGameMode != GameMode::GAMEMODE_TREE_OF_WISDOM)
			DrawSpeed(g);
#endif
		DrawProgressMeter(g);
		DrawLevel(g);
		NetDrawPvPScore(g);
	}
	if (mStoreButton && (mApp->IsLastStand()
#ifdef _DS_MINIGAMES
		|| mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIE_TRAP && mApp->mGameScene == GameScenes::SCENE_PLAYING
#endif
		))
	{
		g->PushState();
#ifdef _DS_MINIGAMES
		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIE_TRAP && mStoreButton->mIsOver && mStoreButton->mIsDown)
		{
			g->TranslateF(1.0f, 1.0f);
		}
#endif
		g->TranslateF(-mApp->mDDInterface->mWideScreenOffsetX, -mApp->mDDInterface->mWideScreenOffsetY);
		mStoreButton->Draw(g);
		g->PopState();

#ifdef _DS_MINIGAMES
		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIE_TRAP)
		{
			if (mStoreButton->mIsOver)
			{
				g->PushState();
				g->SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
				g->SetColorizeImages(true);
				g->SetColor(Color::White);
				g->mColor.mAlpha = 64;
				g->TranslateF(-mApp->mDDInterface->mWideScreenOffsetX, -mApp->mDDInterface->mWideScreenOffsetY);
				mStoreButton->Draw(g);
				g->PopState();
			}

			SexyTransform2D aTransform;
			aTransform.LoadIdentity();
			aTransform.m02 = mStoreButton->mX + mStoreButton->mWidth / 2.0f - 10;
			aTransform.m12 = mStoreButton->mY + mStoreButton->mHeight;

			if (mStoreButton->mIsOver && mStoreButton->mIsDown)
			{
				aTransform.m02 += 1.0f;
				aTransform.m12 += 1.0f;
			}

			TodDrawStringMatrix(g, Sexy::FONT_CONTINUUMBOLD14OUTLINE, aTransform, to_string(4), Color::Black);
			TodDrawStringMatrix(g, Sexy::FONT_CONTINUUMBOLD14, aTransform, to_string(4), Color::White);
		}
#endif
	}

	if (LawnApp::ChallengeUsesMicrophone(mApp->mGameMode) && mApp->mGameScene == SCENE_PLAYING) {
		g->PushState();
		g->SetColorizeImages(true);
		g->mTransX = mApp->mDDInterface->mWideScreenOffsetX;
		g->mTransY = mApp->mDDInterface->mWideScreenOffsetY;
		int volume = min((int)(mApp->mVoiceVolume / SHOUT_THRESHOLD * 100), 100);
		for (int i = 0; i < 100; i++) {
			int currentY = 588 - 2 * i;

			int red, green;
			int half = 50;

			if (i < half) {
				red = (int)(255.0 * i / half);
				green = 255;
			}
			else {
				red = 255;
				green = (int)(255.0 * half / i);
			}

			red = ClampInt(red, 0, 255);
			green = ClampInt(green, 0, 255);

			g->mColor = Color(red, green, 0, 64);
			g->FillRect(10, currentY, 20, 2);
		}

		for (int i = 0; i < volume; i++) {
			int currentY = 588 - 2 * i;

			int red, green;
			int half = 50;

			if (i < half) {
				red = (int)(255.0 * i / half);
				green = 255;
			}
			else {
				red = 255;
				green = (int)(255.0 * half / i);
			}

			red = ClampInt(red, 0, 255);
			green = ClampInt(green, 0, 255);

			g->mColor = Color(red, green, 0);
			g->FillRect(10, currentY, 20, 2);
		}
		g->PopState();
	}
	
#ifdef _DS_MINIGAMES
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HEAT_WAVE)
	{
		g->PushState();
		g->mTransX = mApp->mDDInterface->mWideScreenOffsetX;
		g->mTransY = mApp->mDDInterface->mWideScreenOffsetY;
		int indicatorHeight = mChallenge->mShoutingCounter / 100.0f * 200;
		g->SetColorizeImages(true);
		g->SetColor(Color::White);
		g->FillRect(35, 588 - indicatorHeight, 5, indicatorHeight);
		g->PopState();

		g->PushState();
		g->mTransX = TodAnimateCurveFloat(0, 150, mMainCounter % 150, -5, 5, TodCurves::CURVE_BOUNCE) + mApp->mDDInterface->mWideScreenOffsetX;
		g->mTransY = TodAnimateCurveFloat(0, 150, mMainCounter % 150, 5, -5, TodCurves::CURVE_BOUNCE) + mApp->mDDInterface->mWideScreenOffsetY;
		g->DrawImageF(Sexy::IMAGE_LENSEFLARE, 522, 129);
		g->mTransX = TodAnimateCurveFloat(0, 150, mMainCounter % 150, -5, 2, TodCurves::CURVE_BOUNCE) + mApp->mDDInterface->mWideScreenOffsetX;
		g->mTransY = TodAnimateCurveFloat(0, 150, mMainCounter % 150, 5, -2, TodCurves::CURVE_BOUNCE) + mApp->mDDInterface->mWideScreenOffsetY;
		g->DrawImageF(Sexy::IMAGE_LENSEFLARE2, 602, 113);
		g->mTransX = TodAnimateCurveFloat(0, 150, mMainCounter % 150, -5, 4, TodCurves::CURVE_BOUNCE) + mApp->mDDInterface->mWideScreenOffsetX;
		g->mTransY = TodAnimateCurveFloat(0, 150, mMainCounter % 150, 5, -4, TodCurves::CURVE_BOUNCE) + mApp->mDDInterface->mWideScreenOffsetY;
		g->DrawImageF(Sexy::IMAGE_LENSEFLARE3, 626, 115);
		g->mTransX = TodAnimateCurveFloat(0, 150, mMainCounter % 150, -5, 5, TodCurves::CURVE_BOUNCE) + mApp->mDDInterface->mWideScreenOffsetX;
		g->mTransY = TodAnimateCurveFloat(0, 150, mMainCounter % 150, 5, -5, TodCurves::CURVE_BOUNCE) + mApp->mDDInterface->mWideScreenOffsetY;
		g->DrawImageF(Sexy::IMAGE_LENSEFLARE4, 691, 109);
		g->mTransX = TodAnimateCurveFloat(0, 150, mMainCounter % 150, -5, 8, TodCurves::CURVE_BOUNCE) + mApp->mDDInterface->mWideScreenOffsetX;
		g->mTransY = TodAnimateCurveFloat(0, 150, mMainCounter % 150, 5, -8, TodCurves::CURVE_BOUNCE) + mApp->mDDInterface->mWideScreenOffsetY;
		g->DrawImageF(Sexy::IMAGE_LENSEFLARE5, 691, 122);
		g->mTransX = TodAnimateCurveFloat(0, 150, mMainCounter % 150, -5, 5, TodCurves::CURVE_BOUNCE) + mApp->mDDInterface->mWideScreenOffsetX;
		g->mTransY = TodAnimateCurveFloat(0, 150, mMainCounter % 150, 2, -2, TodCurves::CURVE_BOUNCE) + mApp->mDDInterface->mWideScreenOffsetY;
		g->DrawImageF(Sexy::IMAGE_LENSEFLARE6, 686, 69);
		g->mTransX = TodAnimateCurveFloat(0, 150, mMainCounter % 150, -5, 5, TodCurves::CURVE_BOUNCE) + mApp->mDDInterface->mWideScreenOffsetX;
		g->mTransY = TodAnimateCurveFloat(0, 150, mMainCounter % 150, 5, -5, TodCurves::CURVE_BOUNCE) + mApp->mDDInterface->mWideScreenOffsetY;
		g->DrawImageF(Sexy::IMAGE_LENSEFLARE7, 681, 16);
		g->mTransX = mApp->mDDInterface->mWideScreenOffsetX;
		g->mTransY = mApp->mDDInterface->mWideScreenOffsetY;
		g->SetColorizeImages(true);
		g->SetColor(Color::White);
		g->mColor.mAlpha = TodAnimateCurveFloat(0, 150, mMainCounter % 150, 191, 255, TodCurves::CURVE_BOUNCE);
		const float scaleXY = 3.2f;
		const float offsetX = (Sexy::IMAGE_AWARDPICKUPGLOW->GetWidth() * scaleXY - Sexy::IMAGE_AWARDPICKUPGLOW->GetWidth()) / 2;
		const float offsetY = (Sexy::IMAGE_AWARDPICKUPGLOW->GetHeight() * scaleXY - Sexy::IMAGE_AWARDPICKUPGLOW->GetHeight()) / 2;
		TodDrawImageScaledF(g, Sexy::IMAGE_AWARDPICKUPGLOW, 727 - offsetX, -86 - offsetY, scaleXY, scaleXY);
		g->PopState();
	}
#endif

	if ((mApp->mGameMode == GameMode::GAMEMODE_UPSELL || mApp->mGameMode == GameMode::GAMEMODE_INTRO) && mCutScene->mUpsellHideBoard)
	{
		g->PushState();
		g->mTransX = 0;
		g->mTransY = 0;
		g->SetColor(Color(0, 0, 0));
		g->FillRect(0, 0, mApp->mWidth, mApp->mHeight);
		g->PopState();
	}

	if (mApp->mGameMode == GameMode::GAMEMODE_UPSELL)
	{
		mCutScene->DrawUpsell(g);
	}
	if (mApp->mGameMode == GameMode::GAMEMODE_INTRO)
	{
		mCutScene->DrawIntro(g);
	}

	if (mApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO || 
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN ||
		mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM || 
		IsScaryPotterDaveTalking())
	{
		g->PushState();
		g->mTransX -= mX;
		g->mTransY -= mY;
		mApp->DrawCrazyDave(g);
		g->PopState();
	}

	if (mApp->ChallengeHasScores(mApp->mGameMode) && mApp->mGameScene == GameScenes::SCENE_PLAYING) {
		g->DrawImageMirror(Sexy::IMAGE_SEEDBANK, Rect(681, 42, 223, 54), Rect(0, 0, 446, 87), true);
		TodDrawString(g, _S("[SCORE_LABEL]"), 691, 66, Sexy::FONT_HOUSEOFTERROR16, Color(224, 187, 98), DrawStringJustification::DS_ALIGN_LEFT);
		TodDrawString(g, StrFormat(_S("%d"), mChallenge->mChallengePoints).c_str(), 725, 85, Sexy::FONT_HOUSEOFTERROR16, Color::White, DrawStringJustification::DS_ALIGN_LEFT);
	}

	if (mAdvice->mMessageStyle != MessageStyle::MESSAGE_STYLE_SLOT_MACHINE)
	{
		mAdvice->Draw(g);
	}

	if (mTimeStopCounter == 0 && mCursorObject->BeginDraw(g))
	{
		mCursorObject->Draw(g);
		mCursorObject->EndDraw(g);
	}

	mToolTip->Draw(g);
	DrawDebugText(g);
	DrawDebugObjectRects(g);
}

//0x41ACF0
void Board::Draw(Graphics* g)
{
    LawnFusion::Perf377::Scope perf377(LawnFusion::Perf377::Counter::BoardDraw, LawnFusion::Perf377::Enabled() && LawnFusion::IsNativeFusionBoard(this));
	if (mApp->mFusionRuntime) { mApp->mFusionRuntime->Draw(g); return; }
	g->PushState();
	g->ClearClipRect();
	g->SetLinearBlend(true);

	if (mDrawCount && mCutScene->mPreloaded)
	{
		int aTickCount = GetTickCount();
		int aIntervalDraws = mDrawCount - mIntervalDrawCountStart;
		int aInterval = aTickCount - mIntervalDrawTime;
		if (aInterval > 10000)
		{
			float aIntervalFPS = (aIntervalDraws * 1000 + 500) / aInterval;
			if (mMinFPS > aIntervalFPS)
			{
				mMinFPS = aIntervalFPS;
			}
			mIntervalDrawCountStart = mDrawCount;
			mIntervalDrawTime = aTickCount;
		}
	}
	else
	{
		ResetFPSStats();
	}

	mDrawCount++;
	g->Translate(mApp->mDDInterface->mWideScreenOffsetX, mApp->mDDInterface->mWideScreenOffsetY);
	DrawGameObjects(g);

	// Co-op cursors are drawn by LawnApp after every widget and dialog.
	if (mApp->NetIsClient() && mPaused)
	{
		// DrawGameObjects uses the centered 800x600 board transform.  The pause
		// veil belongs to the complete logical viewport, including modern-screen
		// side/top margins, so draw it in absolute destination coordinates.
		g->PushState();
		g->mTransX = 0;
		g->mTransY = 0;
		g->ClearClipRect();
		g->SetColor(Color(0, 0, 0, 140));
		g->FillRect(0, 0, mApp->mWidth, mApp->mHeight);
		SexyString aPausedText = LawnModText::Text("ui.paused_waiting_for_host");
		TodDrawString(g, aPausedText, mApp->mWidth / 2, mApp->mHeight / 2, Sexy::FONT_BRIANNETOD12, Color(255, 255, 255, 230), DrawStringJustification::DS_ALIGN_CENTER);
		g->PopState();
	}
	g->PopState();
}

//0x41AE60
void Board::SetMustacheMode(bool theEnableMustache)
{
	mApp->PlayFoley(FoleyType::FOLEY_POLEVAULT);
	mMustacheMode = theEnableMustache;
	mApp->mMustacheMode = theEnableMustache;

	if (mApp->mGameScene == SCENE_PLAYING)
		ReportAchievement::GiveAchievement(mApp, AchievementId::MustacheMode, true);

	Zombie* aZombie = nullptr;
	while (IterateZombies(aZombie))
	{
		aZombie->EnableMustache(theEnableMustache);
	}
}

//0x41AF00
void Board::SetFutureMode(bool theEnableFuture)
{
	mApp->PlaySample(Sexy::SOUND_BOING);
	mFutureMode = theEnableFuture;
	mApp->mFutureMode = theEnableFuture;

	Zombie* aZombie = nullptr;
	while (IterateZombies(aZombie))
	{
		aZombie->EnableFuture(theEnableFuture);
	}
}

//0x41AF60
void Board::SetPinataMode(bool theEnablePinata)
{
	mApp->PlayFoley(FoleyType::FOLEY_JUICY);
	mPinataMode = theEnablePinata;
	mApp->mPinataMode = theEnablePinata;
}

//0x41AFD0
void Board::SetDanceMode(bool theEnableDance)
{
	mApp->PlayFoley(FoleyType::FOLEY_DANCER);
	mDanceMode = theEnableDance;
	mApp->mDanceMode = theEnableDance;

	Zombie* aZombie = nullptr;
	while (IterateZombies(aZombie))
	{
		if (!aZombie->mDead)
		{
			aZombie->EnableDance(theEnableDance);
		}
	}
}

//0x41B0D0
void Board::SetSuperMowerMode(bool theEnableSuperMower)
{
	mApp->PlayFoley(FoleyType::FOLEY_ZAMBONI);
	mSuperMowerMode = theEnableSuperMower;
	mApp->mSuperMowerMode = theEnableSuperMower;

	LawnMower* aLawnMower = nullptr;
	while (IterateLawnMowers(aLawnMower))
	{
		aLawnMower->EnableSuperMower(theEnableSuperMower);
	}
}

void Board::SetDaisyMode(bool theEnableDaisy)
{
	mApp->PlaySample(SOUND_LOADINGBAR_FLOWER);
	mDaisyMode = theEnableDaisy;
	mApp->mDaisyMode = theEnableDaisy;
}

void Board::SetSukhbirMode(bool theEnableSukhbir)
{
	mApp->PlaySample(Sexy::SOUND_SUKHBIR);
	mSukhbirMode = theEnableSukhbir;
	mApp->mSukhbirMode = theEnableSukhbir;
}

//0x41B1D0
void Board::DoTypingCheck(KeyCode theKey)
{
	if (mApp->mKonamiCheck->Check(theKey))
	{
		mApp->PlayFoley(FoleyType::FOLEY_DROP);
		return;
	}
	if (mApp->mMustacheCheck->Check(theKey) || mApp->mMoustacheCheck->Check(theKey))
	{
		SetMustacheMode(!mMustacheMode);
		return;
	}
	if (mApp->mSuperMowerCheck->Check(theKey) || mApp->mSuperMowerCheck2->Check(theKey))
	{
		SetSuperMowerMode(!mSuperMowerMode);
		return;
	}
	if (mApp->mFutureCheck->Check(theKey))
	{
		SetFutureMode(!mFutureMode);
		return;
	}
	if (mApp->mPinataCheck->Check(theKey))
	{
		if (mApp->CanDoPinataMode())
		{
			SetPinataMode(!mPinataMode);
			return;
		}
		else
		{
			if (mApp->mGameScene == GameScenes::SCENE_PLAYING)
			{
				DisplayAdvice(_S("[CANT_USE_CODE]"), MessageStyle::MESSAGE_STYLE_BIG_MIDDLE_FAST, AdviceType::ADVICE_NONE);
			}
			mApp->PlaySample(Sexy::SOUND_BUZZER);
			return;
		}
	}
	if (mApp->mDanceCheck->Check(theKey))
	{
		if (mApp->CanDoDanceMode())
		{
			SetDanceMode(!mDanceMode);
			return;
		}
		else
		{
			if (mApp->mGameScene == GameScenes::SCENE_PLAYING)
			{
				DisplayAdvice(_S("[CANT_USE_CODE]"), MessageStyle::MESSAGE_STYLE_BIG_MIDDLE_FAST, AdviceType::ADVICE_NONE);
			}
			mApp->PlaySample(Sexy::SOUND_BUZZER);
			return;
		}
	}
	if (mApp->mDaisyCheck->Check(theKey))
	{
		if (mApp->CanDoDaisyMode())
		{
			SetDaisyMode(!mDaisyMode);
			return;
		}
		else
		{
			if (mApp->mGameScene == GameScenes::SCENE_PLAYING)
			{
				DisplayAdvice(_S("[CANT_USE_CODE]"), MessageStyle::MESSAGE_STYLE_BIG_MIDDLE_FAST, AdviceType::ADVICE_NONE);
			}
			mApp->PlaySample(Sexy::SOUND_BUZZER);
			return;
		}
	}
	if (mApp->mSukhbirCheck->Check(theKey))
	{
		SetSukhbirMode(!mSukhbirMode);
		return;
	}
}

bool Board::HandleHotbarKey(KeyCode theKey, bool theRepeat)
{
	int aDigit = (int)theKey;
	if (theKey >= KEYCODE_NUMPAD0 && theKey <= KEYCODE_NUMPAD9)
		aDigit = '0' + (theKey - KEYCODE_NUMPAD0);
	const bool aShovel = (int)theKey == 'R';
	const bool aFusionTool = LawnFusion::IsNativeFusionBoard(this) && ((int)theKey == 'V' || (int)theKey == 'Z');
	if (!aShovel && !aFusionTool && (aDigit < '0' || aDigit > '9')) return false;
	if (mApp->mGameScene != SCENE_PLAYING || mPaused || mTimeStopCounter > 0 ||
		mApp->GetDialogCount() || mApp->mSeedChooserScreen || mApp->mNetChatTyping || !mCursorObject)
		return false;
	NetManager* aNet = mApp->mNetManager;
	const int aSlot = aNet ? aNet->GetMySlot() : 0;
	if (mApp->NetActive() && (aNet->IsSpectator() || aNet->GetInputPhase() != NETINPUT_PLAYING ||
		(mApp->NetIsClient() && aNet->mRemotePaused))) return true;
	// Q remains available for speed controls and Heat Wave's native shout.
	if (aShovel && (!mShowShovel || !CanUsePlantTools(aSlot) || !LawnFusion::NativeSourceSwordTool24441Allowed(this,LawnFusion::SourceShovel24441))) return false;
	if (theRepeat) return true;
	if (aFusionTool) return (int)theKey == 'V' ? LawnFusion::ToggleNativeGloveFromKeyboard(this) : LawnFusion::ToggleNativeMoneyFromKeyboard(this);

	int aX = 0, aY = 0;
	uint16_t aPacketId = 0;
	if (aShovel)
	{
		const Rect aRect = GetShovelButtonRect();
		aX = aRect.mX + aRect.mWidth / 2; aY = aRect.mY + aRect.mHeight / 2;
	}
	else
	{
		if (!mSeedBank) return true;
		const Rect aBankHitRect(mSeedBank->mX, mSeedBank->mY, max(0, mSeedBank->mWidth - 4), mSeedBank->mHeight);
		// Match SeedBank::Draw's native conveyor clip. Entering cards can lie
		// beyond it, over the shovel/menu HUD, before they become visible.

        const bool sourceConveyor=LawnFusion::IsNativeSourceConveyor308(this);
        const auto& conveyorGeometry=LawnFusion::kNativeConveyor308Geometry;
        const Rect aConveyorClip(mSeedBank->mX+(sourceConveyor?conveyorGeometry.clipLeft:90),mSeedBank->mY,
            sourceConveyor?conveyorGeometry.clipWidth:501,mSeedBank->mHeight);
		const auto aPacketHitRect = [&](const SeedPacket& aPacket)
		{
			const bool aZombie = IsPvPMode() && mChallenge->IsZombieSeedType(aPacket.mPacketType);
			Rect aRect(mSeedBank->mX + aPacket.mX + aPacket.mOffsetX, mSeedBank->mY + aPacket.mY,
				aZombie ? 36 : aPacket.mWidth, aZombie ? 51 : aPacket.mHeight);
			aRect = aRect.Intersection(aBankHitRect);
			return HasConveyorBeltSeedBank() ? aRect.Intersection(aConveyorClip) : aRect;
		};
		std::vector<SeedPacket*> aPackets;
		for (int i = 0; i < mSeedBank->mNumPackets && i < SEEDBANK_CAPACITY; ++i)
		{
			SeedPacket& aPacket = mSeedBank->mSeedPackets[i];
			if (aPacket.mPacketType == SEED_NONE || aPacket.mSlotMachineCountDown > 0 ||
				!IsSeedPacketVisibleToSlot(i, aSlot) ||
				(mApp->NetActive() && aPacket.mNetOwnerSlot != NET_SHARED_OWNER && aPacket.mNetOwnerSlot != aSlot))
				continue;
			const Rect aVisible = aPacketHitRect(aPacket);
			if (HasConveyorBeltSeedBank() && (aVisible.mWidth <= 0 || aVisible.mHeight <= 0)) continue;
			aPackets.push_back(&aPacket);
		}
		std::stable_sort(aPackets.begin(), aPackets.end(), [](const SeedPacket* a, const SeedPacket* b)
			{ return a->mX + a->mOffsetX < b->mX + b->mOffsetX; });
		const size_t anIndex = aDigit == '0' ? 9U : (size_t)(aDigit - '1');
		if (anIndex >= aPackets.size()) return true;
		SeedPacket* aPacket = aPackets[anIndex];
		const Rect aVisible = aPacketHitRect(*aPacket);
		if (aVisible.mWidth <= 0 || aVisible.mHeight <= 0) return true;
		aX = aVisible.mX + aVisible.mWidth / 2;
		aY = aVisible.mY + aVisible.mHeight / 2;
		aPacketId = aPacket->mNetId;
		HitResult aHit{};
		if (!mSeedBank->MouseHitTest(aX, aY, &aHit) || aHit.mObjectType != OBJECT_TYPE_SEEDPACKET ||
			aHit.mObject != aPacket || (mApp->NetActive() && !aPacketId)) return true;
	}
	const int aWideX = mApp->mDDInterface ? mApp->mDDInterface->mWideScreenOffsetX : 0;
	const int aWideY = mApp->mDDInterface ? mApp->mDDInterface->mWideScreenOffsetY : 0;
	const auto aClick = [&](int aButton, int aClickX, int aClickY)
	{
		if (mApp->NetIsClient())
		{
			aNet->SendInput(true, aButton, mX + aClickX + aWideX, mY + aClickY + aWideY);
			aNet->SendInput(false, aButton, mX + aClickX + aWideX, mY + aClickY + aWideY);
		}
		else
		{
			// A keyboard selection must not activate the button under the real mouse.
			const bool aMenuOver = mMenuButton->mIsOver;
			const bool aStoreOver = mStoreButton && mStoreButton->mIsOver;
			mMenuButton->mIsOver = false;
			if (mStoreButton) mStoreButton->mIsOver = false;
			MouseDown(aClickX + aWideX, aClickY + aWideY, aButton);
			MouseUp(aClickX + aWideX, aClickY + aWideY, aButton);
			mMenuButton->mIsOver = aMenuOver;
			if (mStoreButton) mStoreButton->mIsOver = aStoreOver;
		}
	};
	// Cancellation and pickup use the same FIFO and authoritative packet IDs as clicks.
	const bool aWasShovel = mCursorObject->mCursorType == CURSOR_TYPE_SHOVEL;
	// A previous client pickup may still be awaiting its echo. Cancel at an
	// empty toolbar point even when the local cursor has not caught up yet.
	if (mApp->NetIsClient() || (mCursorObject->mCursorType != CURSOR_TYPE_NORMAL && mCursorObject->mCursorType != CURSOR_TYPE_HAMMER))
		aClick(-1, 0, 0);
	if (!aShovel || !aWasShovel) aClick(1, aX, aY);
	NetTrace("hotbar key slot=%d key=%c packetId=%u client=%d", aSlot, aShovel ? 'R' : aDigit,
		aPacketId, mApp->NetIsClient() ? 1 : 0);
	return true;
}

//0x41B820
void Board::KeyDown(KeyCode theKey)
{
    if(const auto*c=LawnFusion::GetNativeContext(this);c&&c->sourcePaintingOpen210_41.target.id){if(theKey==KEYCODE_ESCAPE)(void)LawnFusion::CloseNativeSourcePaintingFromKey210_41(this);return;}
    if(const auto*c=LawnFusion::GetNativeContext(this);c&&c->sourcePumpinerChestOpen41.owner.id){if(theKey==KEYCODE_ESCAPE)(void)LawnFusion::CloseNativeSourcePumpinerChestFromKey41(this);return;}
    if(theKey==KEYCODE_ESCAPE&&LawnFusion::CloseNativeTower41MenuFromKey(this))return;
	if (mApp->mFusionRuntime) { mApp->mFusionRuntime->OnKeyDown(theKey); return; }
	if (LawnFusion::IsNativeFusionBoard(this))
	{
		if ((int)theKey == 'V' && LawnFusion::ToggleNativeGloveFromKeyboard(this)) return;
		if ((int)theKey == 'Z' && LawnFusion::ToggleNativeMoneyFromKeyboard(this)) return;
	}
	if (HandleHotbarKey(theKey)) return;
	DoTypingCheck(theKey);

#ifdef _HAS_HEALTHBAR_TOGGLE
	if (theKey == KeyCode::KEYCODE_TAB && !mApp->NetIsClient()) {
		mApp->mShowHealthBar = !mApp->mShowHealthBar;
	}
#endif

	if (mApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO && 
		mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN && 
		mApp->mGameMode != GameMode::GAMEMODE_TREE_OF_WISDOM)
	{
		mCutScene->KeyDown(theKey);
	}
	else if (theKey == KeyCode::KEYCODE_RETURN || theKey == KeyCode::KEYCODE_SPACE)
	{
		if (IsScaryPotterDaveTalking() && mApp->mCrazyDaveMessageIndex != -1)
		{
			mChallenge->AdvanceCrazyDaveDialog();
		}
		else if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN || mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM)
		{
			mApp->mZenGarden->AdvanceCrazyDaveDialog();
		}
		else if (theKey == KeyCode::KEYCODE_SPACE && mApp->CanPauseNow())
		{
			mApp->PlaySample(Sexy::SOUND_PAUSE);
			mApp->DoPauseDialog();
		}
	}
	else if (theKey == KeyCode::KEYCODE_ESCAPE)
	{
		if (mApp->mGameMode == GAMEMODE_CHALLENGE_ZEN_GARDEN || mApp->mGameMode == GAMEMODE_TREE_OF_WISDOM)
		{
			TryToSaveGame();
			mApp->DoBackToMain();
		}
		else if (mCursorObject->mCursorType != CursorType::CURSOR_TYPE_NORMAL && mCursorObject->mCursorType != CursorType::CURSOR_TYPE_HAMMER)
		{
			RefreshSeedPacketFromCursor();
		}
		else if (CanInteractWithBoardButtons() && mApp->mGameScene != GameScenes::SCENE_ZOMBIES_WON)
		{
			mApp->DoNewOptions(false);
		}
	}
}

static void TodCrash()
{
	TOD_ASSERT(false, "Crash%s", "!!!!");
}

//0x41B950（原版中废弃）
void Board::KeyChar(SexyChar theChar)
{
#ifdef _REPLANTED_SPEED_CONTROL
	if (!mApp->mDebugKeysEnabled && mAllowSpeedMod && !mLevelAwardSpawned && mApp->mGameScene == GameScenes::SCENE_PLAYING)
	{
		if (theChar == 'q')
		{
			mPrevSpeedMod = mSpeedMod;
			if (mSpeedMod > SpeedMod::SPEED_SLOWMO)
				mSpeedMod = static_cast<SpeedMod>(mSpeedMod - 1);

			if (mPrevSpeedMod != mSpeedMod)
			{
				mApp->PlayFoley(FoleyType::FOLEY_REVERSE_WAKEUP);
				mQECounter = 35;
			}
		}
		if (theChar == 'e')
		{
			mPrevSpeedMod = mSpeedMod;
			if (mSpeedMod < SpeedMod::SPEED_SONIC)
				mSpeedMod = static_cast<SpeedMod>(mSpeedMod + 1);

			if (mPrevSpeedMod != mSpeedMod)	
			{
				mApp->PlayFoley(FoleyType::FOLEY_WAKEUP);
				mQECounter = 35;
			}
		}
	}
#endif

#ifdef _DEBUG 
	if(!mApp->mDebugKeysEnabled)
#endif
		return;

	TodTraceAndLog("Board cheat key '%c'", theChar);

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
	{
		if (theChar == _S('m'))
		{
			if (!mApp->mZenGarden->IsZenGardenFull(true))
			{
				PottedPlant aPottedPlant;
				aPottedPlant.InitializePottedPlant(SeedType::SEED_MARIGOLD);
				aPottedPlant.mDrawVariation = (DrawVariation)RandRangeInt((int)DrawVariation::VARIATION_MARIGOLD_WHITE, (int)DrawVariation::VARIATION_MARIGOLD_LIGHT_GREEN);
				mApp->mZenGarden->AddPottedPlant(&aPottedPlant);
			}
			return;
		}
		
		if (theChar == _S('+'))
		{
			if (!mApp->mZenGarden->IsZenGardenFull(true))
			{
				PottedPlant aPottedPlant;
				aPottedPlant.InitializePottedPlant(mApp->mZenGarden->PickRandomSeedType());
				mApp->mZenGarden->AddPottedPlant(&aPottedPlant);
			}
			return;
		}
		
		if (theChar == _S('a'))
		{
			if (!mApp->mZenGarden->IsZenGardenFull(true))
			{
				PottedPlant aPottedPlant;
				aPottedPlant.InitializePottedPlant(mApp->mZenGarden->PickRandomSeedType());
				aPottedPlant.mPlantAge = PottedPlantAge::PLANTAGE_FULL;
				mApp->mZenGarden->AddPottedPlant(&aPottedPlant);
			}
			return;
		}
		
		if (theChar == _S('f'))
		{
			Plant* aPlant = nullptr;
			while (IteratePlants(aPlant))
			{
				if (GetZenToolAt(aPlant->mPlantCol, aPlant->mRow) == nullptr && aPlant->mPottedPlantIndex >= 0)
				{
					PottedPlant* aPottedPlant = mApp->mZenGarden->PottedPlantFromIndex(aPlant->mPottedPlantIndex);
					PottedPlantNeed aNeed = mApp->mZenGarden->GetPlantsNeed(aPottedPlant);
					if (aNeed == PottedPlantNeed::PLANTNEED_WATER)
					{
						aPlant->mHighlighted = true;
						mApp->mZenGarden->MouseDownWithFeedingTool(aPlant->mX, aPlant->mY, CursorType::CURSOR_TYPE_WATERING_CAN);
						return;
					}
					else if (aNeed == PottedPlantNeed::PLANTNEED_FERTILIZER)
					{
						aPlant->mHighlighted = true;
						if (mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_FERTILIZER] <= PURCHASE_COUNT_OFFSET)
						{
							mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_FERTILIZER] = PURCHASE_COUNT_OFFSET + 1;
						}
						mApp->mZenGarden->MouseDownWithFeedingTool(aPlant->mX, aPlant->mY, CursorType::CURSOR_TYPE_FERTILIZER);
						return;
					}
					else if (aNeed == PottedPlantNeed::PLANTNEED_BUGSPRAY)
					{
						aPlant->mHighlighted = true;
						if (mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_BUG_SPRAY] <= PURCHASE_COUNT_OFFSET)
						{
							mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_BUG_SPRAY] = PURCHASE_COUNT_OFFSET + 1;
						}
						mApp->mZenGarden->MouseDownWithFeedingTool(aPlant->mX, aPlant->mY, CursorType::CURSOR_TYPE_BUG_SPRAY);
						return;
					}
					else if (aNeed == PottedPlantNeed::PLANTNEED_PHONOGRAPH)
					{
						aPlant->mHighlighted = true;
						mApp->mZenGarden->MouseDownWithFeedingTool(aPlant->mX, aPlant->mY, CursorType::CURSOR_TYPE_PHONOGRAPH);
						return;
					}
				}
			}
			return;
		}

		if (theChar == _S('r'))
		{
			Plant* aPlant = nullptr;
			while (IteratePlants(aPlant))
			{
				if (aPlant->mPottedPlantIndex >= 0)
				{
					TOD_ASSERT(aPlant->mPottedPlantIndex < mApp->mPlayerInfo->mNumPottedPlants);
					PottedPlant* aPottedPlant = &mApp->mPlayerInfo->mPottedPlant[aPlant->mPottedPlantIndex];
					mApp->mZenGarden->ResetPlantTimers(aPottedPlant);
				}
			}
			return;
		}

		if (theChar == _S('s'))
		{
			if (mApp->mZenGarden->IsStinkySleeping())
			{
				mApp->mZenGarden->WakeStinky();
			}
			else
			{
				mApp->mZenGarden->ResetStinkyTimers();
			}
			return;
		}

		if (theChar == _S('c'))
		{
			if (mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_CHOCOLATE] < PURCHASE_COUNT_OFFSET)
			{
				mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_CHOCOLATE] = PURCHASE_COUNT_OFFSET + 1;
			}
			else
			{
				mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_CHOCOLATE]++;
			}
			return;
		}

		if (theChar == _S(']'))
		{
			PottedPlant* aPottedPlant = mApp->mZenGarden->GetPottedPlantInWheelbarrow();
			if (aPottedPlant)
			{
				aPottedPlant->mSeedType = (SeedType)((int)aPottedPlant->mSeedType + 1);
				if (aPottedPlant->mSeedType == SeedType::SEED_GATLINGPEA)
				{
					aPottedPlant->mSeedType = SeedType::SEED_PEASHOOTER;
				}
				if (aPottedPlant->mSeedType == SeedType::SEED_FLOWERPOT)
				{
					aPottedPlant->mSeedType = SeedType::SEED_KERNELPULT;
				}
			}
			return;
		}
	}

	if (mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM)
	{
		if (theChar == _S('f'))
		{
			if (mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_TREE_FOOD] <= PURCHASE_COUNT_OFFSET)
			{
				mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_TREE_FOOD] = PURCHASE_COUNT_OFFSET + 1;
			}
			mChallenge->TreeOfWisdomFertilize();
		}
		else if (theChar == _S('g'))
		{
			mChallenge->TreeOfWisdomGrow();
		}
		else if (theChar == _S('b'))
		{
			mChallenge->mChallengeStateCounter = 1;
		}
		else if (theChar == _S('0'))
		{
			mApp->mPlayerInfo->mChallengeRecords[mApp->GetCurrentChallengeIndex()] = 0;
			mChallenge->TreeOfWisdomGrow();
		}
		else if (theChar == _S('1'))
		{
			mApp->mPlayerInfo->mChallengeRecords[mApp->GetCurrentChallengeIndex()] = 9;
			mChallenge->TreeOfWisdomGrow();
		}
		else if (theChar == _S('2'))
		{
			mApp->mPlayerInfo->mChallengeRecords[mApp->GetCurrentChallengeIndex()] = 19;
			mChallenge->TreeOfWisdomGrow();
		}
		else if (theChar == _S('3'))
		{
			mApp->mPlayerInfo->mChallengeRecords[mApp->GetCurrentChallengeIndex()] = 29;
			mChallenge->TreeOfWisdomGrow();
		}
		else if (theChar == _S('4'))
		{
			mApp->mPlayerInfo->mChallengeRecords[mApp->GetCurrentChallengeIndex()] = 39;
			mChallenge->TreeOfWisdomGrow();
		}
		else if (theChar == _S('5'))
		{
			mApp->mPlayerInfo->mChallengeRecords[mApp->GetCurrentChallengeIndex()] = 49;
			mChallenge->TreeOfWisdomGrow();
		}
		else if (theChar == _S('6'))
		{
			mApp->mPlayerInfo->mChallengeRecords[mApp->GetCurrentChallengeIndex()] = 98;
			mChallenge->TreeOfWisdomGrow();
		}
		else if (theChar == _S('7'))
		{
			mApp->mPlayerInfo->mChallengeRecords[mApp->GetCurrentChallengeIndex()] = 498;
			mChallenge->TreeOfWisdomGrow();
		}
		else if (theChar == _S('8'))
		{
			mApp->mPlayerInfo->mChallengeRecords[mApp->GetCurrentChallengeIndex()] = 998;
			mChallenge->TreeOfWisdomGrow();
		}

		return;
	}

	if (theChar == _S('<'))
	{
		mApp->DoNewOptions(false);
	}
	else if (theChar == _S('l'))
	{
		mApp->DoCheatDialog();
	}
	else if (theChar == _S('#'))
	{
		if (mApp->IsSurvivalMode())
		{
			if (mApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO)
			{
				return;
			}

			mCurrentWave = mNumWaves;
			mChallenge->mSurvivalStage += 5;
			RemoveAllZombies();
			FadeOutLevel();
		}
	}
	else if (theChar == _S('!'))
	{
		mApp->mBoardResult = BoardResult::BOARDRESULT_CHEAT;
		if (IsLastStandStageWithRepick() && !mApp->IsLastStandEndless(mApp->mGameMode))
		{
			if (mNextSurvivalStageCounter == 0)
			{
				mCurrentWave = mNumWaves;
				RemoveAllZombies();
				FadeOutLevel();
			}
		}
		else if ((mApp->IsScaryPotterLevel() && !IsFinalScaryPotterStage()) || mApp->IsEndlessIZombie(mApp->mGameMode))
		{
			if (mNextSurvivalStageCounter == 0)
			{
				RemoveAllZombies();
				FadeOutLevel();
			}
		}
		else if (mApp->IsSurvivalMode() || mApp->IsLastStandEndless(mApp->mGameMode))
		{
			if (mApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO)
			{
				return;
			}

			mCurrentWave = mNumWaves;
			if (!IsSurvivalStageWithRepick())
			{
				RemoveAllZombies();
			}
			FadeOutLevel();
		}
		else
		{
			RemoveAllZombies();
			FadeOutLevel();
			mBoardFadeOutCounter = 200;
		}
	}
	else if (theChar == _S('+'))
	{
		mApp->mBoardResult = BoardResult::BOARDRESULT_CHEAT;
		if (IsLastStandStageWithRepick() && !mApp->IsLastStandEndless(mApp->mGameMode))
		{
			if (mNextSurvivalStageCounter == 0)
			{
				mCurrentWave = mNumWaves;
				RemoveAllZombies();
				FadeOutLevel();
			}
		}
		else if ((mApp->IsScaryPotterLevel() && !IsFinalScaryPotterStage()) || mApp->IsEndlessIZombie(mApp->mGameMode))
		{
			if (mNextSurvivalStageCounter == 0)
			{
				RemoveAllZombies();
				FadeOutLevel();
			}
		}
		else if (mApp->IsSurvivalEndless(mApp->mGameMode) || mApp->IsLastStandEndless(mApp->mGameMode))
		{
			if (mApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO)
			{
				return;
			}

			mCurrentWave = mNumWaves;
			RemoveAllZombies();
			FadeOutLevel();
		}
		else if (mApp->IsSurvivalMode())
		{
			mChallenge->mSurvivalStage = 5;
			RemoveAllZombies();
			FadeOutLevel();
			mBoardFadeOutCounter = 200;
		}
		else
		{
			RemoveAllZombies();
			FadeOutLevel();
			mBoardFadeOutCounter = 200;
		}
	}
	else if (theChar == _S('8'))
	{
		mApp->mEasyPlantingCheat = !mApp->mEasyPlantingCheat;
	}
	else if (theChar == _S('7'))
	{
		mApp->ToggleSlowMo();
	}
	else if (theChar == _S('6'))
	{
		mApp->ToggleFastMo();
	}
	else if (theChar == _S('z'))
	{
		mDebugTextMode = (DebugTextMode)((int)mDebugTextMode + 1);
		if (mDebugTextMode > DebugTextMode::DEBUG_TEXT_GRID_DEBUG)
		{
			mDebugTextMode = DebugTextMode::DEBUG_TEXT_NONE;
		}
		mDebugFont->SetActive(mDebugTextMode != DebugTextMode::DEBUG_TEXT_NONE);
	}

	if (mApp->mGameScene != GameScenes::SCENE_PLAYING)
	{
		return;
	}

	{
		Zombie* aBossZombie = nullptr;
		while (IterateZombies(aBossZombie))
		{
			if (aBossZombie->mZombieType == ZombieType::ZOMBIE_BOSS && !aBossZombie->IsDeadOrDying())
			{
				if (theChar == _S('b'))
				{
					aBossZombie->mBossBungeeCounter = 0;
					return;
				}
				if (theChar == _S('u'))
				{
					aBossZombie->mSummonCounter = 0;
					return;
				}
				if (theChar == _S('s'))
				{
					aBossZombie->mBossStompCounter = 0;
					return;
				}
				if (theChar == _S('r'))
				{
					aBossZombie->BossRVAttack();
					return;
				}
				if (theChar == _S('h'))
				{
					aBossZombie->mBossHeadCounter = 0;
					return;
				}
				if (theChar == _S('d'))
				{
					aBossZombie->TakeDamage(10000, 0U);
					return;
				}
			}
		}
	}

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_WAR_AND_PEAS || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_WAR_AND_PEAS_2)
	{
		if (theChar == _S('w'))
		{
			AddZombie(ZombieType::ZOMBIE_WALLNUT_HEAD, Zombie::ZOMBIE_WAVE_DEBUG);
			return;
		}
		if (theChar == _S('t'))
		{
			AddZombie(ZombieType::ZOMBIE_TALLNUT_HEAD, Zombie::ZOMBIE_WAVE_DEBUG);
			return;
		}
		if (theChar == _S('j'))
		{
			AddZombie(ZombieType::ZOMBIE_JALAPENO_HEAD, Zombie::ZOMBIE_WAVE_DEBUG);
			return;
		}
		if (theChar == _S('g'))
		{
			AddZombie(ZombieType::ZOMBIE_GATLING_HEAD, Zombie::ZOMBIE_WAVE_DEBUG);
			return;
		}
		if (theChar == _S('s'))
		{
			AddZombie(ZombieType::ZOMBIE_SQUASH_HEAD, Zombie::ZOMBIE_WAVE_DEBUG);
			return;
		}
	}

	if (theChar == _S('q'))
	{
		if (mApp->IsSurvivalEndless(mApp->mGameMode))
		{
			mApp->mEasyPlantingCheat = true;
			for (int y = 0; y < MAX_GRID_SIZE_X; y++)
			{
				for (int x = 0; x < MAX_GRID_SIZE_Y; x++)
				{
					if (CanPlantAt(x, y, SeedType::SEED_LILYPAD) == PlantingReason::PLANTING_OK)
					{
						AddPlant(x, y, SeedType::SEED_LILYPAD, SeedType::SEED_NONE);
					}
					if (CanPlantAt(x, y, SeedType::SEED_PUMPKINSHELL) == PlantingReason::PLANTING_OK)
					{
						if (x <= 6 || IsPoolSquare(x, y))
						{
							AddPlant(x, y, SeedType::SEED_PUMPKINSHELL, SeedType::SEED_NONE);
						}
					}
					if (CanPlantAt(x, y, SeedType::SEED_GATLINGPEA) == PlantingReason::PLANTING_OK)
					{
						if (x < 5)
						{
							AddPlant(x, y, SeedType::SEED_GATLINGPEA, SeedType::SEED_NONE);
						}
						else if (x == 5)
						{
							AddPlant(x, y, SeedType::SEED_TORCHWOOD, SeedType::SEED_NONE);
						}
						else if (x == 6)
						{
							AddPlant(x, y, SeedType::SEED_SPLITPEA, SeedType::SEED_NONE);
						}
						else if (y == 2 || y == 3)
						{
							AddPlant(x, y, SeedType::SEED_GLOOMSHROOM, SeedType::SEED_NONE);
							if (CanPlantAt(x, y, SeedType::SEED_INSTANT_COFFEE) == PlantingReason::PLANTING_OK)
							{
								AddPlant(x, y, SeedType::SEED_INSTANT_COFFEE, SeedType::SEED_NONE);
							}
						}
					}
				}
			}
		}
		else if (mApp->IsIZombieLevel())
		{
			mApp->mEasyPlantingCheat = true;
			for (int i = 0; i < 5; i++)
			{
				mChallenge->IZombiePlaceZombie(ZombieType::ZOMBIE_FOOTBALL, 6, i);
			}
		}
		else
		{
			mApp->mEasyPlantingCheat = true;
			for (int y = 0; y < MAX_GRID_SIZE_Y; ++y)
			{
				for (int x = 0; x < MAX_GRID_SIZE_X; ++x)
				{
					if (StageHasRoof() && CanPlantAt(x, y, SeedType::SEED_FLOWERPOT) == PlantingReason::PLANTING_OK)
					{
						AddPlant(x, y, SeedType::SEED_FLOWERPOT, SeedType::SEED_NONE);
					}
					if (CanPlantAt(x, y, SeedType::SEED_LILYPAD) == PlantingReason::PLANTING_OK)
					{
						AddPlant(x, y, SeedType::SEED_LILYPAD, SeedType::SEED_NONE);
					}
					if (CanPlantAt(x, y, SeedType::SEED_THREEPEATER) == PlantingReason::PLANTING_OK)
					{
						AddPlant(x, y, SeedType::SEED_THREEPEATER, SeedType::SEED_NONE);
					}
				}
			}

			if (!mChallenge->UpdateZombieSpawning())
			{
				int aWavesRemaining = min(mNumWaves - mCurrentWave, 20);
				while (aWavesRemaining)
				{
					SpawnZombieWave();
					aWavesRemaining--;
				}
			}

			if (mApp->IsScaryPotterLevel())
			{
				GridItem* aGridItem = nullptr;
				while (IterateGridItems(aGridItem))
				{
					if (aGridItem->mGridItemType == GridItemType::GRIDITEM_SCARY_POT)
					{
						mChallenge->ScaryPotterOpenPot(aGridItem);
					}
				}
			}
		}

		return;
	}

	if (theChar == _S('O'))
	{
		mApp->mEasyPlantingCheat = true;
		for (int y = 0; y < MAX_GRID_SIZE_Y; y++)
		{
			for (int x = 0; x < 3; x++)
			{
				if (CanPlantAt(x, y, SeedType::SEED_FLOWERPOT) == PlantingReason::PLANTING_OK)
				{
					AddPlant(x, y, SeedType::SEED_FLOWERPOT, SeedType::SEED_NONE);
				}
			}
		}
		return;
	}

	if (theChar == _S('?') || theChar == _S('/'))
	{
		if (mHugeWaveCountDown > 0)
		{
			mHugeWaveCountDown = 1;
		}
		else
		{
			mZombieCountDown = 6;
		}
		return;
	}

	if (theChar == _S('b'))
	{
		AddZombie(ZombieType::ZOMBIE_BUNGEE, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('o'))
	{
		AddZombie(ZombieType::ZOMBIE_FOOTBALL, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('s'))
	{
		AddZombie(ZombieType::ZOMBIE_DOOR, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('L'))
	{
		AddZombie(ZombieType::ZOMBIE_LADDER, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('y'))
	{
		AddZombie(ZombieType::ZOMBIE_YETI, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('a'))
	{
		AddZombie(ZombieType::ZOMBIE_FLAG, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('w'))
	{
		AddZombie(ZombieType::ZOMBIE_NEWSPAPER, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('F'))
	{
		AddZombie(ZombieType::ZOMBIE_BALLOON, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('n'))
	{
		if (StageHasPool())
		{
			AddZombie(ZombieType::ZOMBIE_SNORKEL, Zombie::ZOMBIE_WAVE_DEBUG);
		}
	}
	if (theChar == _S('c'))
	{
		AddZombie(ZombieType::ZOMBIE_TRAFFIC_CONE, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('m'))
	{
		AddZombie(ZombieType::ZOMBIE_DANCER, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('h'))
	{
		AddZombie(ZombieType::ZOMBIE_PAIL, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	/*if (theChar == _S('H'))
	{
		AddZombie(ZombieType::ZOMBIE_PAIL, Zombie::ZOMBIE_WAVE_DEBUG);
		AddZombie(ZombieType::ZOMBIE_PAIL, Zombie::ZOMBIE_WAVE_DEBUG);
		AddZombie(ZombieType::ZOMBIE_PAIL, Zombie::ZOMBIE_WAVE_DEBUG);
		AddZombie(ZombieType::ZOMBIE_PAIL, Zombie::ZOMBIE_WAVE_DEBUG);
		AddZombie(ZombieType::ZOMBIE_PAIL, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}*/
	if (theChar == _S('D'))
	{
		AddZombie(ZombieType::ZOMBIE_DIGGER, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('p'))
	{
		AddZombie(ZombieType::ZOMBIE_POLEVAULTER, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('P'))
	{
		AddZombie(ZombieType::ZOMBIE_POGO, Zombie::ZOMBIE_WAVE_DEBUG); 
		return;
	}
	if (theChar == _S('R'))
	{
		if (StageHasPool())
		{
			AddZombie(ZombieType::ZOMBIE_DOLPHIN_RIDER, Zombie::ZOMBIE_WAVE_DEBUG);
		}
		return;
	}
	else if(theChar == _S('j'))
	{
		AddZombie(ZombieType::ZOMBIE_JACK_IN_THE_BOX, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('g'))
	{
		AddZombie(ZombieType::ZOMBIE_GARGANTUAR, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('G'))
	{
		AddZombie(ZombieType::ZOMBIE_REDEYE_GARGANTUAR, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('i'))
	{
		AddZombie(ZombieType::ZOMBIE_ZAMBONI, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('C'))
	{
		AddZombie(ZombieType::ZOMBIE_CATAPULT, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('1'))
	{
		Plant* aPlant = GetTopPlantAt(0, 0, PlantPriority::TOPPLANT_ANY);
		if (aPlant)
		{
			aPlant->Die();
			mChallenge->ZombieAtePlant(nullptr, aPlant);
			return;
		}
	}
	if (theChar == _S('B'))
	{
		mFogBlownCountDown = 2200;
		return;
	}
	if (theChar == _S('t'))
	{
		if (!CanAddBobSled())
		{
			int aRow = Rand(5);
			int aPos = 400;
			if (StageHasPool())
			{
				aRow = Rand(2);
			}
			else if (StageHasRoof())
			{
				aPos = 500;
			}
			mIceTimer[aRow] = 3000;
			mIceMinX[aRow] = aPos;
		}

		AddZombie(ZombieType::ZOMBIE_BOBSLED, Zombie::ZOMBIE_WAVE_DEBUG);
		return;
	}
	if (theChar == _S('r'))
	{
		SpawnZombiesFromGraves();
		return;
	}
	if (theChar == _S('0'))
	{
		AddSunMoney(100);
		mApp->PlaySample(SOUND_BUTTONCLICK);
		return;
	}
	if (theChar == _S('9'))
	{
		AddSunMoney(999999);
		mApp->PlaySample(SOUND_BUTTONCLICK);
		return;
	}
	if (theChar == _S('$'))
	{
		mApp->mPlayerInfo->AddCoins(100);
		mApp->PlaySample(SOUND_BUTTONCLICK);
		ShowCoinBank();
		return;
	}
	if (theChar == _S('-'))
	{
		mSunMoney -= 100;
		if (mSunMoney < 0)
		{
			mSunMoney = 0;
		}
		return;
	}
	if (theChar == _S('%'))
	{
		mApp->SwitchScreenMode(mApp->mIsWindowed, !mApp->Is3DAccelerated(), false);
	}
	if (theChar == _S('M'))
	{
		mApp->mMusic->mBurstOverride = 2 - (mApp->mMusic->mBurstOverride != 1);
		return;
	}

	if (theChar == _S('\3') && mApp->mCtrlDown && mApp->mTodCheatKeys)
	{
		TodCrash();

		if (mHugeWaveCountDown > 0)
		{
			mHugeWaveCountDown = 1;
		}
		else
		{
			mZombieCountDown = 6;
		}
	}
}

//0x41B960
void Board::AddSunMoney(int theAmount)
{
    LawnFusion::ApplyNativeSourceSunEfficiency41(this,theAmount);
    LawnFusion::ApplyNativeSourceCampaignSunMultiplier41(this,theAmount);
    if(LawnFusion::HasNativeTravelAdvanced369(this,25)&&LawnFusion::CreditNativeTravelSun369(this,theAmount))return;
	mSunMoney += theAmount;
    const int maximumSun=LawnFusion::GetNativeSourceMaximumSun41(this);
	if (mSunMoney > maximumSun)
	{
		mSunMoney = maximumSun;
	}
	if (mSunMoney >= 8000)
		// if ( !*(mApp->mPlayerInfo + 48) ) todo @Patoke: figure this out
		ReportAchievement::GiveAchievement(mApp, AchievementId::SunnyDays, true);
	LawnFusion::NativeSourceWallNutOnGetSun41(this);
}

//0x41B980
int Board::CountSunBeingCollected()
{
	int aCount = 0;
	Coin* aCoin = nullptr;
	while (IterateCoins(aCoin))
	{
		if (aCoin->mIsBeingCollected && aCoin->IsSun())
		{
			aCount += aCoin->GetSunValue();
		}
	}
	return aCount;
}

//0x41B9F0
int Board::CountCoinsBeingCollected()
{
	int aCount = 0;
	Coin* aCoin = nullptr;
	while (IterateCoins(aCoin))
	{
		if (aCoin->mIsBeingCollected && aCoin->IsMoney())
		{
			aCount += aCoin->GetCoinValue(aCoin->mType);
		}
	}
	return aCount;
}

//0x41BA60
bool Board::TakeSunMoney(int theAmount)
{
	if (CanTakeSunMoney(theAmount))
	{
		mSunMoney -= theAmount;
        LawnFusion::RecordNativeSourceSunConsumed41(this,theAmount);
		return true;
	}

	mApp->PlaySample(Sexy::SOUND_BUZZER);
	mOutOfMoneyCounter = 70;
	return false;
}

//0x41BAB0
bool Board::CanTakeSunMoney(int theAmount)
{
	return theAmount <= mSunMoney + CountSunBeingCollected();
}

//0x41BAD0
void Board::ProcessDeleteQueue()
{
	{
		Plant* aPlant = nullptr;
		while (mPlants.IterateNext(aPlant))
		{
			if (aPlant->mDead)
			{
				mPlants.DataArrayFree(aPlant);
			}
		}
	}
	{
		Zombie* aZombie = nullptr;
		while (mZombies.IterateNext(aZombie))
		{
			if (aZombie->mDead)
			{
				mZombies.DataArrayFree(aZombie);
			}
		}
	}
	{
		Projectile* aProjectile = nullptr;
		while (mProjectiles.IterateNext(aProjectile))
		{
			if (aProjectile->mDead)
			{
				mProjectiles.DataArrayFree(aProjectile);
			}
		}
	}
	{
		Coin* aCoin = nullptr;
		while (mCoins.IterateNext(aCoin))
		{
			if (aCoin->mDead)
			{
				mCoins.DataArrayFree(aCoin);
			}
		}
	}
	{
		LawnMower* aLawnMower = nullptr;
		while (mLawnMowers.IterateNext(aLawnMower))
		{
			if (aLawnMower->mDead)
			{
				mLawnMowers.DataArrayFree(aLawnMower);
			}
		}
	}
	{
		GridItem* aGridItem = nullptr;
		while (mGridItems.IterateNext(aGridItem))
		{
			if (aGridItem->mDead)
			{
				mGridItems.DataArrayFree(aGridItem);
			}
		}
	}
}

//0x41BE50
bool Board::HasConveyorBeltSeedBank()
{
    if(LawnFusion::GetNativeBankPolicy308(this)==LawnFusion::FusionBankPolicy::SourceConveyor)return true;
	if(mApp->IsFusionAdventure())return false;
	return
		mApp->IsFinalBossLevel() || 
		mApp->IsMiniBossLevel() || 
		mApp->IsShovelLevel() || 
		mApp->IsWallnutBowlingLevel() ||
		mApp->IsLittleTroubleLevel() || 
		mApp->IsStormyNightLevel() || 
		mApp->IsBungeeBlitzLevel() || 
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_PORTAL_COMBAT || 
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_COLUMN || 
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_INVISIGHOUL
#ifdef _DS_MINIGAMES
		|| mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BOMB_ALL_TOGETHER
#endif
		;
}

//0x41BEE0
int Board::GetNumSeedsInBank()
{
    if(LawnFusion::GetNativeBankPolicy308(this)==LawnFusion::FusionBankPolicy::SourceConveyor)return int(LawnFusion::GetNativeBankCapacity308(this));
	if (const auto* aFusion = LawnFusion::GetNativeContext(this)) return aFusion->selection.State().targetCount;
	if (mApp->mGameMode == GameMode::GAMEMODE_COOP_PVP)
		return PVP_PACKET_COUNT;
	if (mApp->IsCoopCustomMode())
	{
		return SEEDBANK_MAX;
	}
	if (mApp->IsScaryPotterLevel())
	{
		return 1;
	}
	if (mApp->IsWhackAZombieLevel())
	{
		return 3;
	}
	if (mApp->IsChallengeWithoutSeedBank())
	{
		return 0;
	}
	if (HasConveyorBeltSeedBank())
	{
		return 10;
	}
	if (mApp->IsSlotMachineLevel())
	{
		return 3;
	}
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ICE)
	{
		return 6;
	}
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST)
	{
		return 0;
	}
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM)
	{
		return 2;
	}
	if (mApp->mGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_1 || mApp->mGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_2 ||
		mApp->mGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_3 || mApp->mGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_4)
	{
		return 3;
	}
	if (mApp->mGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_5 || mApp->mGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_6 ||
		mApp->mGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_7)
	{
		return 4;
	}
	if (mApp->mGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_8)
	{
		return 6;
	}
	if (mApp->mGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_9)
	{
		return 8;
	}
	if (mApp->mGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_ENDLESS)
	{
		return 9;
	}
	if (mApp->mGameMode >= GameMode::GAMEMODE_LAST_STAND_STAGE_1 && mApp->mGameMode <= GameMode::GAMEMODE_LAST_STAND_STAGE_5)
	{
		return 8;
	}

	int aNumSeeds = mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_PACKET_UPGRADE] + 6;
	int aSeedsAvailable = mApp->GetSeedsAvailable();
	return min(aNumSeeds, aSeedsAvailable);
}

//0x41C010
bool Board::StageIsNight()
{
	if (IsEndlessT())
		return mNetNightBlend >= 500;
	return 
		mBackground == BackgroundType::BACKGROUND_2_NIGHT || 
		mBackground == BackgroundType::BACKGROUND_4_FOG || 
		mBackground == BackgroundType::BACKGROUND_6_BOSS ||
		mBackground == BackgroundType::BACKGROUND_MUSHROOM_GARDEN || 
		mBackground == BackgroundType::BACKGROUND_ZOMBIQUARIUM ||
		mBackground == BackgroundType::BACKGROUND_6;
}

//0x41C040
bool Board::StageHasGraveStones()
{
	// This predicate is queried during stock InitLevel before NativeContext
	// exists. Ordinary source Night has no Classic grave bootstrap.
	if (mApp->IsFusionSourceAdventure()) return false;
	// InitLevel installs the native validation context before PickBackground.
	// Its ordinary empty world uses no Classic bootstrap/rising graves.
	if (const auto* native=LawnFusion::GetNativeContext(this); native&&native->validation) return false;
	if (mApp->IsWallnutBowlingLevel() ||
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_POGO_PARTY ||
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED ||
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST ||
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_PORTAL_COMBAT ||
		mApp->IsLastStand() ||
		mApp->IsIZombieLevel() ||
		mApp->IsScaryPotterLevel()
#ifdef _DS_MINIGAMES
		|| mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIE_TRAP
#endif
		)
		return false;

	return mBackground == BackgroundType::BACKGROUND_2_NIGHT;
}

//0x41C0B0
bool Board::StageHasRoof()
{
	return (mBackground == BackgroundType::BACKGROUND_5_ROOF || mBackground == BackgroundType::BACKGROUND_6_BOSS);
}

//0x41C0D0
bool Board::StageHasPool()
{
	return (mBackground == BackgroundType::BACKGROUND_3_POOL || mBackground == BackgroundType::BACKGROUND_4_FOG);
}

bool Board::StageHas6Rows()
{
	return (mBackground == BackgroundType::BACKGROUND_3_POOL || mBackground == BackgroundType::BACKGROUND_4_FOG || mBackground == BackgroundType::BACKGROUND_6);
}

//0x41C0F0
bool Board::StageHasZombieWalkInFromRight()
{
	if (mApp->IsWhackAZombieLevel() ||
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ICE ||
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN ||
		mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM ||
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM ||
		mApp->IsFinalBossLevel() ||
		mApp->IsIZombieLevel() ||
		mApp->IsSquirrelLevel() ||
		mApp->IsScaryPotterLevel())
		return false;

	return true;
}

//0x41C170
bool Board::StageHasFog()
{
	if (IsEndlessT()) return mNetFogTimer > 0;
	return !mApp->IsStormyNightLevel() && mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_INVISIGHOUL && mBackground == BackgroundType::BACKGROUND_4_FOG;
}

// GOTY @Patoke: inlined 0x41E669
bool Board::StageIsDayWithoutPool() {
	return mBackground == BackgroundType::BACKGROUND_1_DAY && !StageIsNight();
}

// GOTY @Patoke: inlined 0x41E5E6
bool Board::StageIsDayWithPool() {
	return mBackground == BackgroundType::BACKGROUND_3_POOL && !StageIsNight();
}

//0x41C1C0
int Board::LeftFogColumn()
{
    if(LawnFusion::IsNativeFusionBoard(this)&&mBackground==BACKGROUND_4_FOG)return 5;
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_AIR_RAID)		return 6;
	if (!mApp->IsAdventureMode())										return 5;
	if (mLevel == 31)													return 6;
	if (mLevel >= 32 && mLevel <= 36)									return 5;
	if (mLevel >= 37 && mLevel <= 40)									return 4;
	TOD_ASSERT();

	//unreachable();
}

//0x41C210
int Board::GetSeedPacketPositionX(int theIndex)
{
    if(LawnFusion::GetNativeBankPolicy308(this)==LawnFusion::FusionBankPolicy::SourceConveyor)return LawnFusion::kNativeConveyor308Geometry.PacketX(theIndex);
	if (mApp->IsSlotMachineLevel())			return theIndex * 59 + 247;
	if (HasConveyorBeltSeedBank())			return theIndex * 50 + 91;
	if (IsPvPMode())
	{
		if (theIndex < PVP_PLANT_PACKET_COUNT)
			return theIndex * 51 + 79;
		int aZombieIndex = theIndex - PVP_PLANT_PACKET_COUNT;
		return aZombieIndex * 36 + 79;
	}
	
	if (mSeedBank->mNumPackets <= 7)		return theIndex * 59 + 85;
	else if (mSeedBank->mNumPackets == 8)	return theIndex * 54 + 81;
	else if (mSeedBank->mNumPackets == 9)	return theIndex * 52 + 80;
	else									return theIndex * 51 + 79;
}

//0x41C290
int Board::GetSeedBankExtraWidth()
{
	if (IsPvPMode())
		return 660 - IMAGE_SEEDBANK->GetWidth();
	int aNumPackets = mSeedBank->mNumPackets;
	return aNumPackets <= 6 ? 0 : aNumPackets == 7 ? 60 : aNumPackets == 8 ? 76 : aNumPackets == 9 ? 112 : 153;
}

void Board::OffsetYForPlanting(int& theY, SeedType theSeedType)
{
	if (Plant::IsFlying(theSeedType) || theSeedType == SeedType::SEED_GRAVEBUSTER)
	{
		theY += 15;
	}
	/*if (theSeedType == SeedType::SEED_SPIKEWEED || theSeedType == SeedType::SEED_SPIKEROCK)
	{
		theY -= 15;
	}*/
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN && mBackground == BackgroundType::BACKGROUND_GREENHOUSE)
	{
		theY -= 25;
	}
}

//0x41C2D0
int Board::PlantingPixelToGridX(int theX, int theY, SeedType theSeedType)
{
	OffsetYForPlanting(theY, theSeedType);
	return PixelToGridX(theX, theY);
}

//0x41C320
int Board::PlantingPixelToGridY(int theX, int theY, SeedType theSeedType)
{
	OffsetYForPlanting(theY, theSeedType);

	int aGridY = PixelToGridY(theX, theY);
	if (theSeedType == SeedType::SEED_INSTANT_COFFEE)
	{
		int aGridX = PixelToGridX(theX, theY);
		
		Plant* aPlant = GetTopPlantAt(aGridX, aGridY, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION);
		if (aPlant && aPlant->mIsAsleep)
		{
			return aGridY;
		}
		
		int aGridYDown = PixelToGridY(theX, theY + 30);
		if (aGridYDown != aGridY)
		{
			Plant* aPlantDown = GetTopPlantAt(aGridX, aGridYDown, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION);
			if (aPlantDown && aPlantDown->mIsAsleep)
			{
				return aGridYDown;
			}
		}

		int aGridYUp = PixelToGridY(theX, theY - 50);
		if (aGridYUp != aGridY)
		{
			Plant* aPlantUp = GetTopPlantAt(aGridX, aGridYUp, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION);
			if (aPlantUp && aPlantUp->mIsAsleep)
			{
				return aGridYUp;
			}
		}
	}
	return aGridY;
}

int Board::GetColumnCount() const
{
	return LawnFusion::IsNativeFusionBoard(this) ? LawnFusion::kNativeFusionColumns : MAX_GRID_SIZE_X;
}

int Board::GetPlantOriginX(int theColumn, int theRow)
{
	return GridToPixelX(theColumn, theRow) + (GetCellPitchX() - 80) / 2;
}

int Board::GetCellPitchX() const
{
	return LawnFusion::IsNativeFusionBoard(this) ? LawnFusion::kNativeFusionCellPitchX : 80;
}

bool Board::IsValidGridCell(int theColumn, int theRow) const
{
	const int aRows = LawnFusion::IsNativeFusionBoard(this) ? LawnFusion::GetNativeFusionRowCount(this) : MAX_GRID_SIZE_Y;
	return theColumn >= 0 && theColumn < GetColumnCount() && theRow >= 0 && theRow < aRows;
}

GridSquareType& Board::GetGridSquareTypeAt(int theColumn, int theRow)
{
	TOD_ASSERT(theColumn >= 0 && theColumn < GetColumnCount() && theRow >= 0 && theRow < MAX_GRID_SIZE_Y);
	if (theColumn == MAX_GRID_SIZE_X && LawnFusion::IsNativeFusionBoard(this))
		return mFusionNative->lastColumnTerrain[theRow];
	return mGridSquareType[theColumn][theRow];
}

const GridSquareType& Board::GetGridSquareTypeAt(int theColumn, int theRow) const
{
	return const_cast<Board*>(this)->GetGridSquareTypeAt(theColumn, theRow);
}

int& Board::GetGridCelOffsetAt(int theColumn, int theRow, int theAxis)
{
	TOD_ASSERT(theColumn >= 0 && theColumn < GetColumnCount() && theRow >= 0 && theRow < MAX_GRID_SIZE_Y);
	TOD_ASSERT(theAxis >= 0 && theAxis < 2);
	if (theColumn == MAX_GRID_SIZE_X && LawnFusion::IsNativeFusionBoard(this))
		return mFusionNative->lastColumnOffsets[theRow][theAxis];
	return mGridCelOffset[theColumn][theRow][theAxis];
}

const int& Board::GetGridCelOffsetAt(int theColumn, int theRow, int theAxis) const
{
	return const_cast<Board*>(this)->GetGridCelOffsetAt(theColumn, theRow, theAxis);
}

int Board::GetCellCenterX(int theColumn, int theRow)
{
	return GridToPixelX(theColumn, theRow) + GetCellPitchX() / 2;
}

//0x41C4C0
int Board::PixelToGridX(int theX, int theY)
{
	if (LawnFusion::IsNativeFusionBoard(this))
	{
		if (theX < LAWN_XMIN || theX >= LAWN_XMIN + GetColumnCount() * GetCellPitchX()) return -1;
		return (theX - LAWN_XMIN) / GetCellPitchX();
	}
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
	{
		if (mBackground == BackgroundType::BACKGROUND_GREENHOUSE || 
			mBackground == BackgroundType::BACKGROUND_MUSHROOM_GARDEN || 
			mBackground == BackgroundType::BACKGROUND_ZOMBIQUARIUM)
		{
			return mApp->mZenGarden->PixelToGridX(theX, theY);
		}
	}

	if (theX < LAWN_XMIN)
		return -1;

	return ClampInt((theX - LAWN_XMIN) / 80, 0, MAX_GRID_SIZE_X - 1);
}

//0x41C530
int Board::PixelToGridXKeepOnBoard(int theX, int theY)
{
	if (LawnFusion::IsNativeFusionBoard(this))
		return ClampInt((theX - LAWN_XMIN) / GetCellPitchX(), 0, GetColumnCount() - 1);
	int aGridX = PixelToGridX(theX, theY);
	return max(aGridX, 0);
}

//0x41C550
int Board::PixelToGridY(int theX, int theY)
{
	if (LawnFusion::IsNativeFusionBoard(this))
	{
		if (PixelToGridX(theX, theY) < 0) return -1;
		return LawnFusion::GetNativeFusionPixelToRow350(this,theX,theY);
	}
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
	{
		if (mBackground == BackgroundType::BACKGROUND_GREENHOUSE ||
			mBackground == BackgroundType::BACKGROUND_MUSHROOM_GARDEN || 
			mBackground == BackgroundType::BACKGROUND_ZOMBIQUARIUM)
		{
			return mApp->mZenGarden->PixelToGridY(theX, theY);
		}
	}

	int aGridX = PixelToGridX(theX, theY);
	if (aGridX == -1 || theY < LAWN_YMIN)
		return -1;

	if (StageHasRoof())
	{
		if (aGridX < 5)
		{
			theY -= (4 - aGridX) * 20;
		}
		return ClampInt((theY - LAWN_YMIN) / 85, 0, MAX_GRID_SIZE_Y - 2);
	}
	else if (StageHas6Rows())
	{
		return ClampInt((theY - LAWN_YMIN) / 85, 0, MAX_GRID_SIZE_Y - 1);
	}
	else
	{
		return ClampInt((theY - LAWN_YMIN) / 100, 0, MAX_GRID_SIZE_Y - 2);
	}
}

//0x41C650
int Board::PixelToGridYKeepOnBoard(int theX, int theY)
{
	if (LawnFusion::IsNativeFusionBoard(this))
		return LawnFusion::GetNativeFusionPixelToRow350(this,theX,theY,true);
	int aGridY = PixelToGridY(max(theX, 80), theY);
	return max(aGridY, 0);
}

//0x41C680
int Board::GridToPixelX(int theGridX, int theGridY)
{
	TOD_ASSERT(theGridX >= 0 && theGridX < GetColumnCount());
	TOD_ASSERT(theGridY >= 0 && theGridY < MAX_GRID_SIZE_Y);
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
	{
		if (mBackground == BackgroundType::BACKGROUND_GREENHOUSE ||
			mBackground == BackgroundType::BACKGROUND_MUSHROOM_GARDEN || 
			mBackground == BackgroundType::BACKGROUND_ZOMBIQUARIUM)
		{
			return mApp->mZenGarden->GridToPixelX(theGridX, theGridY);
		}
	}

	return theGridX * GetCellPitchX() + LAWN_XMIN;
}

//0x41C6C0
float Board::GetPosYBasedOnRow(float thePosX, int theRow)
{
    if(LawnFusion::IsNativeFusionBoard(this)&&StageHasRoof())
        return LawnFusion::GetNativeFusionRoofRowY350(this,thePosX,theRow);
	if (StageHasRoof())
	{
		float aSlopeOffset = 0.0f;
		if (thePosX < 440.0f)
		{
			aSlopeOffset = (440.0f - thePosX) * 0.25f;
		}

		return GridToPixelY(8, theRow) + aSlopeOffset;
	}
	
	return GridToPixelY(0, theRow);
}

//0x41C740
int Board::GridToPixelY(int theGridX, int theGridY)
{
    if(LawnFusion::IsNativeFusionBoard(this)&&StageHasRoof())
        return int(LawnFusion::GetNativeFusionRoofRowY350(this,float(GetCellCenterX(theGridX,theGridY)),theGridY));
	TOD_ASSERT(theGridX >= 0 && theGridX < GetColumnCount());
	TOD_ASSERT(theGridY >= 0 && theGridY < MAX_GRID_SIZE_Y);
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
	{
		if (mBackground == BackgroundType::BACKGROUND_GREENHOUSE ||
			mBackground == BackgroundType::BACKGROUND_MUSHROOM_GARDEN ||
			mBackground == BackgroundType::BACKGROUND_ZOMBIQUARIUM)
		{
			return mApp->mZenGarden->GridToPixelY(theGridX, theGridY);
		}
	}

	int aY;
	if (StageHasRoof())
	{
		int aSlopeOffset;
		if (theGridX < 5)
		{
			aSlopeOffset = (5 - theGridX) * 20;
		}
		else
		{
			aSlopeOffset = 0;
		}
		aY = theGridY * 85 + aSlopeOffset + LAWN_YMIN - 10;
	}
	else if (StageHas6Rows())
	{
		aY = theGridY * 85 + LAWN_YMIN;
	}
	else
	{
		aY = theGridY * 100 + LAWN_YMIN;
	}

	if (theGridX != -1 && GetGridSquareTypeAt(theGridX, theGridY) == GridSquareType::GRIDSQUARE_HIGH_GROUND)
	{
		aY -= HIGH_GROUND_HEIGHT;
	}

	return aY;
}

ZombieID Board::ZombieGetID(Zombie* theZombie)
{
	return (ZombieID)mZombies.DataArrayGetID(theZombie);
}

Zombie* Board::ZombieGet(ZombieID theZombieID)
{
	return mZombies.DataArrayGet((unsigned int)theZombieID);
}

//0x41C7F0
Zombie* Board::ZombieTryToGet(ZombieID theZombieID)
{
	return mZombies.DataArrayTryToGet((unsigned int)theZombieID);
}

//0x41C820
int GetRectOverlap(const Rect& rect1, const Rect& rect2)
{
	int xmax, rmin, rmax;

	if (rect1.mX < rect2.mX)
	{
		rmin = rect1.mX + rect1.mWidth;
		rmax = rect2.mX + rect2.mWidth;
		xmax = rect2.mX;
	}
	else
	{
		rmin = rect2.mX + rect2.mWidth;
		rmax = rect1.mX + rect1.mWidth;
		xmax = rect1.mX;
	}

	if (rmin > xmax && rmin > rmax)
	{
		rmin = rmax;
	}

	return rmin - xmax;
}

//0x41C850
bool GetCircleRectOverlap(int theCircleX, int theCircleY, int theRadius, const Rect& theRect)
{
	int dx = 0;  // 圆心与矩形较近一条纵边的横向距离
	int dy = 0;  // 圆心与矩形较近一条横边的纵向距离
	bool xOut = false;  // 圆心横坐标是否不在矩形范围内
	bool yOut = false;  // 圆心纵坐标是否不在矩形范围内

	if (theCircleX < theRect.mX)
	{
		xOut = true;
		dx = theRect.mX - theCircleX;
	}
	else if (theCircleX > theRect.mX + theRect.mWidth)
	{
		xOut = true;
		dx = theCircleX - theRect.mX - theRect.mWidth;
	}
	if (theCircleY < theRect.mY)
	{
		yOut = true;
		dy = theRect.mY - theCircleY;
	}
	else if (theCircleY > theRect.mY + theRect.mHeight)
	{
		yOut = true;
		dy = theCircleY - theRect.mY - theRect.mHeight;
	}

	if (!xOut && !yOut)  // 如果圆心在矩形内
	{
		return true;
	}
	else if (xOut && yOut)
	{
		return dx * dx + dy * dy <= theRadius * theRadius;
	}
	else if (xOut)
	{
		return dx <= theRadius;
	}
	else
	{
		return dy <= theRadius;
	}
}

bool GetOvalRectOverlap(int theOvalX, int theOvalY, int theRadiusX, int theRadiusY, const Rect& theRect)
{
	int closeX = max(theRect.mX, min(theOvalX, theRect.mX + theRect.mWidth));
	int closeY = max(theRect.mY, min(theOvalY, theRect.mY + theRect.mHeight));


	int dx = closeX - theOvalX;
	int dy = closeY - theOvalY;

	double normalX = (double)dx / theRadiusX;
	double normalY = (double)dy / theRadiusY;

	return (normalX * normalX + normalY * normalY) <= 1.0f;
}

//0x41C8F0
bool Board::IterateZombies(Zombie*& theZombie)
{
	while (mZombies.IterateNext(theZombie))
	{
		if (!theZombie->mDead)
		{
			return true;
		}
	}

	theZombie = (Zombie*)-1;
	return false;
}

//0x41C950
bool Board::IteratePlants(Plant*& thePlant)
{
	while (mPlants.IterateNext(thePlant))
	{
		if (!thePlant->mDead && LawnFusion::NativeSourcePlantListed41(thePlant))
		{
			return true;
		}
	}

	thePlant = (Plant*)-1;
	return false;
}

//0x41C9B0
bool Board::IterateProjectiles(Projectile*& theProjectile)
{
	while (mProjectiles.IterateNext(theProjectile))
	{
		if (!theProjectile->mDead)
		{
			return true;
		}
	}

	theProjectile = (Projectile*)-1;
	return false;
}

//0x41CA10
bool Board::IterateCoins(Coin*& theCoin) 
{
	while (mCoins.IterateNext(theCoin))
	{
		if (!theCoin->mDead)
		{
			return true;
		}
	}

	theCoin = (Coin*)-1;
	return false;
}

//0x41CA70
bool Board::IterateLawnMowers(LawnMower*& theLawnMower)
{
	while (mLawnMowers.IterateNext(theLawnMower))
	{
		if (!theLawnMower->mDead)
		{
			return true;
		}
	}

	theLawnMower = (LawnMower*)-1;
	return false;
}

//0x41CAD0
bool Board::IterateGridItems(GridItem*& theGridItem)
{
	while (mGridItems.IterateNext(theGridItem))
	{
		if (!theGridItem->mDead)
		{
			return true;
		}
	}

	theGridItem = (GridItem*)-1;
	return false;
}

//0x41CB30
bool Board::IterateParticles(TodParticleSystem*& theParticle)
{
	while (mApp->mEffectSystem->mParticleHolder->mParticleSystems.IterateNext(theParticle))
	{
		if (!theParticle->mDead)
		{
			return true;
		}
	}

	theParticle = (TodParticleSystem*)-1;
	return false;
}

bool Board::IterateReanimations(Reanimation*& theReanimation)
{
	while (mApp->mEffectSystem->mReanimationHolder->mReanimations.IterateNext(theReanimation))
	{
		if (!theReanimation->mDead)
		{
			return true;
		}
	}

	theReanimation = (Reanimation*)-1;
	return false;
}

//0x41CBF0
void Board::KillAllPlantsInRadius(int theX, int theY, int theRadius)
{
	Plant* aPlant = nullptr;
	while (IteratePlants(aPlant))
	{
		if (aPlant->mDead || aPlant->mOnBungeeState == PlantOnBungeeState::RISING_WITH_BUNGEE || aPlant->mBurnedCounter > 0 || !GetCircleRectOverlap(theX, theY, theRadius, aPlant->GetPlantRect()))
			continue;

		if (aPlant->mState == PlantState::STATE_SQUASH_RISING || aPlant->mState == PlantState::STATE_SQUASH_FALLING || aPlant->mState == PlantState::STATE_SQUASH_DONE_FALLING)
		{
			aPlant->Die();
			continue;
		}

		if (!aPlant->mIsAsleep)
		{
			if (aPlant->mSeedType == SeedType::SEED_CHERRYBOMB || aPlant->mSeedType == SeedType::SEED_JALAPENO ||
				aPlant->mSeedType == SeedType::SEED_DOOMSHROOM || aPlant->mSeedType == SeedType::SEED_ICESHROOM 
#ifdef _HAS_BLOOM_AND_DOOM_CONTENTS
				|| aPlant->mSeedType == SeedType::SEED_TIMESTOPPER || aPlant->mSeedType == SeedType::SEED_CHERRYHOVERBOMB ||
				aPlant->mSeedType == SeedType::SEED_NUKECUMBER
#endif
				)
			{
				aPlant->DoSpecial();
				continue;
			}
			else if (aPlant->mSeedType == SeedType::SEED_POTATOMINE && aPlant->mState != PlantState::STATE_NOTREADY)
			{
				aPlant->DoSpecial();
				continue;
			}
		}

		mPlantsEaten++;
		aPlant->ApplyBurn();

		Reanimation* aBodyReanim = mApp->ReanimationTryToGet(aPlant->mBodyReanimID);
		if (aBodyReanim) aBodyReanim->mAnimRate = 0;

		Reanimation* aBlinkReanim = mApp->ReanimationTryToGet(aPlant->mBlinkReanimID);
		if (aBlinkReanim) mApp->RemoveReanimation(aPlant->mBlinkReanimID);
		aPlant->mBlinkReanimID = REANIMATIONID_NULL;

		Reanimation* aHeadReanim = mApp->ReanimationTryToGet(aPlant->mHeadReanimID);
		if (aHeadReanim) aHeadReanim->mAnimRate = 0;

		Reanimation* aHead2Reanim = mApp->ReanimationTryToGet(aPlant->mHeadReanimID2);
		if (aHead2Reanim) aHead2Reanim->mAnimRate = 0;

		Reanimation* aHead3Reanim = mApp->ReanimationTryToGet(aPlant->mHeadReanimID3);
		if (aHead3Reanim) aHead3Reanim->mAnimRate = 0;

		Reanimation* aLightReanim = mApp->ReanimationTryToGet(aPlant->mLightReanimID);
		if (aLightReanim) mApp->RemoveReanimation(aPlant->mLightReanimID);
		aPlant->mLightReanimID = REANIMATIONID_NULL;

		Reanimation* aSleepingReanim = mApp->ReanimationTryToGet(aPlant->mSleepingReanimID);
		if (aSleepingReanim) mApp->RemoveReanimation(aPlant->mSleepingReanimID);
		aPlant->mSleepingReanimID = REANIMATIONID_NULL;

		TodParticleSystem* aParticle = mApp->ParticleTryToGet(aPlant->mParticleID);
		if (aParticle)
			aParticle->ParticleSystemDie();
		
	}
}

//0x41CC60
unsigned int Board::SeedNotRecommendedForLevel(SeedType theSeedType)
{
	unsigned int aNotRec = 0;
	if (Plant::IsNocturnal(theSeedType) && !StageIsNight())
	{
		SetBit(aNotRec, NotRecommend::NOT_RECOMMENDED_NOCTURNAL, true);
	}
	if (theSeedType == SeedType::SEED_INSTANT_COFFEE && StageIsNight())
	{
		SetBit(aNotRec, NotRecommend::NOT_RECOMMENDED_AT_NIGHT, true);
	}
	if (theSeedType == SeedType::SEED_GRAVEBUSTER && !StageHasGraveStones())
	{
		SetBit(aNotRec, NotRecommend::NOT_RECOMMENDED_NEEDS_GRAVES, true);
	}
	if (theSeedType == SeedType::SEED_PLANTERN && !StageHasFog() && !IsEndlessT())
	{
		SetBit(aNotRec, NotRecommend::NOT_RECOMMENDED_NEEDS_FOG, true);
	}
	if (theSeedType == SeedType::SEED_FLOWERPOT && !StageHasRoof())
	{
		SetBit(aNotRec, NotRecommend::NOT_RECOMMENDED_NEEDS_ROOF, true);
	}
	if (StageHasRoof() && (theSeedType == SeedType::SEED_SPIKEWEED || theSeedType == SeedType::SEED_SPIKEROCK))
	{
		SetBit(aNotRec, NotRecommend::NOT_RECOMMENDED_ON_ROOF, true);
	}
	if (!StageHasPool() && Plant::IsAquatic(theSeedType))
	{
		SetBit(aNotRec, NotRecommend::NOT_RECOMMENDED_NEEDS_POOL, true);
	}
	return aNotRec;
}

//0x41CD70
int Board::CountCoinByType(CoinType theCoinType)
{
	int aCount = 0;

	Coin* aCoin = nullptr;
	while (IterateCoins(aCoin))
	{
		if (aCoin->mType == theCoinType)
		{
			aCount++;
		}
	}

	return aCount;
}

int Board::GetGraveStoneCount()
{
	int aCount = 0;

	GridItem* aGridItem = nullptr;
	while (IterateGridItems(aGridItem))
	{
		if (aGridItem->mGridItemType == GridItemType::GRIDITEM_GRAVESTONE)
		{
			aCount++;
		}
	}

	return aCount;
}

//0x41CDB0
void Board::DropLootPiece(int thePosX, int thePosY, int theDropFactor)
{
	if (mApp->IsFirstTimeAdventureMode() && mLevel == mApp->mPlayerInfo->GetLevel())
	{
		if (mLevel == 22 && mCurrentWave > 5 && !mApp->mPlayerInfo->mHasUnlockedMinigames && CountCoinByType(CoinType::COIN_PRESENT_MINIGAMES) == 0)
		{
			mApp->PlayFoley(FoleyType::FOLEY_ART_CHALLENGE);
			AddCoin(thePosX, thePosY, CoinType::COIN_PRESENT_MINIGAMES, CoinMotion::COIN_MOTION_COIN);
			return;
		}
		if (mLevel == 36 && mCurrentWave > 5 && !mApp->mPlayerInfo->mHasUnlockedPuzzleMode && CountCoinByType(CoinType::COIN_PRESENT_PUZZLE_MODE) == 0)
		{
			mApp->PlayFoley(FoleyType::FOLEY_ART_CHALLENGE);
			AddCoin(thePosX, thePosY, CoinType::COIN_PRESENT_PUZZLE_MODE, CoinMotion::COIN_MOTION_COIN);
			return;
		}
	}

	int aDropHit = Rand(30000);
	if (mApp->IsFirstTimeAdventureMode() && mLevel == 11 && !mDroppedFirstCoin && mCurrentWave > 5 && mLevel == mApp->mPlayerInfo->GetLevel())
	{
		aDropHit = 1000;
	}
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_COLUMN)
	{
		aDropHit *= 5;
	}

	if (mApp->IsWhackAZombieLevel())
	{
		int aSunChanceMin = 2500;
		int aSunChanceMax = mSunMoney > 500 ? 2800 : mSunMoney > 350 ? 3100 : mSunMoney > 200 ? 3700 : 5000;
		if (aDropHit >= aSunChanceMin * theDropFactor && aDropHit <= aSunChanceMax * theDropFactor)
		{
			mApp->PlayFoley(FoleyType::FOLEY_SPAWN_SUN);
			AddCoin(thePosX - 20, thePosY, CoinType::COIN_SUN, CoinMotion::COIN_MOTION_COIN);
			AddCoin(thePosX - 40, thePosY, CoinType::COIN_SUN, CoinMotion::COIN_MOTION_COIN);
			AddCoin(thePosX - 60, thePosY, CoinType::COIN_SUN, CoinMotion::COIN_MOTION_COIN);
			return;
		}
	}

	if (mTotalSpawnedWaves > 70)
		return;

	int aPottedPlantChance;
	if (!mApp->mZenGarden->CanDropPottedPlantLoot())
	{
		aPottedPlantChance = 0;
	}
	else if (mApp->IsAdventureMode() && !mApp->IsFirstTimeAdventureMode())
	{
		aPottedPlantChance = 24;
	}
	else
	{
		aPottedPlantChance = mApp->IsSurvivalEndless(mApp->mGameMode) || mApp->IsLastStandEndless(mApp->mGameMode) ? 3 : 12;
	}

	int aChocolateChance = aPottedPlantChance;
	if (mApp->mZenGarden->CanDropChocolate())
	{
		if (mApp->IsAdventureMode() && !mApp->IsFirstTimeAdventureMode())
		{
			aChocolateChance = aPottedPlantChance + 72;
		}
		else
		{
			aChocolateChance = aPottedPlantChance + (mApp->IsSurvivalEndless(mApp->mGameMode) || mApp->IsLastStandEndless(mApp->mGameMode) ? 9 : 36);
		}
	}

	int aDiamondChance = aChocolateChance + 14;
	int aGoldChance = aChocolateChance + 250;
	int aSilverChance = aChocolateChance + 2500;

	CoinType aCoinType;
	if (aDropHit < aPottedPlantChance * theDropFactor)
	{
		aCoinType = CoinType::COIN_PRESENT_PLANT;
	}
	else if (aDropHit < aChocolateChance * theDropFactor)
	{
		aCoinType = CoinType::COIN_CHOCOLATE;
	}
	else if (aDropHit < aDiamondChance * theDropFactor)
	{
		aCoinType = mApp->mPlayerInfo->mPurchases[StoreItem::STORE_ITEM_PACKET_UPGRADE] < 1 ? CoinType::COIN_GOLD : CoinType::COIN_DIAMOND;
	}
	else if (aDropHit < aGoldChance * theDropFactor)
	{
		aCoinType = CoinType::COIN_GOLD;
	}
	else if (aDropHit < aSilverChance * theDropFactor)
	{
		aCoinType = CoinType::COIN_SILVER;
	}
	else return;

	if (mApp->IsWallnutBowlingLevel() && Coin::IsMoney(aCoinType))
		return;

	if (mApp->IsFirstTimeAdventureMode() && mLevel == 11)
	{
		int aMoney = Coin::GetCoinValue(CoinType::COIN_GOLD) * mLawnMowers.mSize;
		int aCost = StoreScreen::GetItemCost(StoreItem::STORE_ITEM_PACKET_UPGRADE);
		aMoney += mApp->mPlayerInfo->mCoins + CountCoinsBeingCollected();
		if (Coin::GetCoinValue(aCoinType) + aMoney >= aCost)
		{
			return;
		}
	}

	mApp->PlayFoley(FoleyType::FOLEY_SPAWN_SUN);
	AddCoin(thePosX - 40, thePosY, aCoinType, CoinMotion::COIN_MOTION_COIN);
	mDroppedFirstCoin = true;
}

//0x41D2C0
bool Board::CanDropLoot()
{
	return !mCutScene->ShouldRunUpsellBoard() && (!mApp->IsFirstTimeAdventureMode() /*|| mApp->mPlayerLevelRef > 4 && mLevel < 11*/ || mLevel >= 11);
}

//0x41D320
bool Board::BungeeIsTargetingCell(int theGridX, int theGridY)
{
	Zombie* aZombie = nullptr;
	while (IterateZombies(aZombie))
	{
		if (!aZombie->IsDeadOrDying() && aZombie->mZombieType == ZombieType::ZOMBIE_BUNGEE && aZombie->mRow == theGridY && aZombie->mTargetCol == theGridX)
		{
			return true;
		}
	}
	return false;
}

//0x41D390
Zombie* Board::GetBossZombie()
{
	Zombie* aZombie = nullptr;
	while (IterateZombies(aZombie))
	{
		if (aZombie->mZombieType == ZombieType::ZOMBIE_BOSS)
		{
			return aZombie;
		}
	}
	return nullptr;
}

//0x41D3D0
Plant* Board::FindUmbrellaPlant(int theGridX, int theGridY)
{
	Plant* aPlant = nullptr;
	while (IteratePlants(aPlant))
	{
		if (aPlant->mSeedType == SeedType::SEED_UMBRELLA && !aPlant->NotOnGround() && GridInRange(theGridX, theGridY, aPlant->mPlantCol, aPlant->mRow, 1, 1))
		{
			return aPlant;
		}
	}
	return nullptr;
}

//0x41D450
void Board::DoFwoosh(int theRow)
{
	int aRenderOrder = MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, theRow, 1);
	for (int i = 0; i < 12; i++)
	{
		Reanimation* aOriReanim = mApp->ReanimationTryToGet(mFwooshID[theRow][i]);
		if (aOriReanim)
		{
			aOriReanim->ReanimationDie();
		}

		float aPosX = 750.0f * i / 11.0f + 10.0f;
		float aPosY = GetPosYBasedOnRow(aPosX + 10.0f, theRow) - 10.0f;
		if (GetGridSquareTypeAt(PixelToGridXKeepOnBoard(aPosX + 75, aPosY), theRow) == GridSquareType::GRIDSQUARE_HIGH_GROUND)
			aPosY -= HIGH_GROUND_HEIGHT;
		Reanimation* aFwoosh = mApp->AddReanimation(aPosX, aPosY, aRenderOrder, ReanimationType::REANIM_JALAPENO_FIRE);
		aFwoosh->SetFramesForLayer("anim_flame");
		aFwoosh->mLoopType = ReanimLoopType::REANIM_LOOP_FULL_LAST_FRAME;
		aFwoosh->mAnimRate *= RandRangeFloat(0.7f, 1.3f);

		float aScale = RandRangeFloat(0.9f, 1.1f);
		float aFlip = Rand(2) ? 1.0f : -1.0f;
		aFwoosh->OverrideScale(aScale * aFlip, 1);

		mFwooshID[theRow][i] = mApp->ReanimationGetID(aFwoosh);
	}
	mFwooshCountDown = 100;
	mFwooshCounterID[theRow] = 100;
}

//0x41D630
void Board::UpdateFwoosh()
{
	if (mFwooshCountDown == 0)
		return;

	for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
	{
		int aFwooshRemaining = TodAnimateCurve(50, 0, --mFwooshCounterID[aRow], 12, 0, TodCurves::CURVE_LINEAR);
		for (int i = 0; i < 12 - aFwooshRemaining; i++)
		{
			Reanimation* aFwoosh = mApp->ReanimationTryToGet(mFwooshID[aRow][i]);
			if (aFwoosh)
			{
				aFwoosh->SetFramesForLayer("anim_done");
				aFwoosh->mAnimRate = 15;
				aFwoosh->mLoopType = ReanimLoopType::REANIM_PLAY_ONCE_FULL_LAST_FRAME;
			}
			mFwooshID[aRow][i] = ReanimationID::REANIMATIONID_NULL;
		}
	}
}

//0x41D730
void Board::UpdateGridItems()
{
	GridItem* aGridItem = nullptr;
	while (IterateGridItems(aGridItem))
	{
		if (mEnableGraveStones && aGridItem->mGridItemType == GridItemType::GRIDITEM_GRAVESTONE && aGridItem->mGridItemCounter < 100)
		{
			aGridItem->mGridItemCounter++;
		}

		if (aGridItem->mGridItemType == GridItemType::GRIDITEM_CRATER && !aGridItem->mFusionCrater41.ready && mApp->mGameScene == GameScenes::SCENE_PLAYING)
		{
			if (aGridItem->mGridItemCounter > 0)
			{
				aGridItem->mGridItemCounter--;
			}
			if (aGridItem->mGridItemCounter == 0)
			{
				aGridItem->GridItemDie();
			}
		}
		aGridItem->Update();
	}
}

//0x41D7D0
bool Board::PlantingRequirementsMet(SeedType theSeedType)
{
	switch (theSeedType)
	{
	case SeedType::SEED_GATLINGPEA:			return CountPlantByType(SeedType::SEED_REPEATER);
	case SeedType::SEED_TWINSUNFLOWER:		return CountPlantByType(SeedType::SEED_SUNFLOWER);
	case SeedType::SEED_GLOOMSHROOM:		return CountPlantByType(SeedType::SEED_FUMESHROOM);
	case SeedType::SEED_CATTAIL:			return CountEmptyPotsOrLilies(SeedType::SEED_LILYPAD);
	case SeedType::SEED_WINTERMELON:		return CountPlantByType(SeedType::SEED_MELONPULT);
	case SeedType::SEED_GOLD_MAGNET:		return CountPlantByType(SeedType::SEED_MAGNETSHROOM);
	case SeedType::SEED_SPIKEROCK:			return CountPlantByType(SeedType::SEED_SPIKEWEED);
	case SeedType::SEED_COBCANNON:			return HasValidCobCannonSpot();
	default:								return true;
	}
}

//0x41D8A0
//0x41D8A0
// GOTY @Patoke: 0x420670
int Board::KillAllZombiesInRadius(int theRow, int theX, int theY, int theRadius, int theRowRange, bool theBurn, int theDamageRangeFlags, const Plant* theSourcePlant)
{
	const auto* aFusionPlant = theSourcePlant && theSourcePlant->mBoard == this ?
		LawnFusion::GetNativePlantData(theSourcePlant) : nullptr;
	const bool aFusionCherry = theBurn && aFusionPlant && aFusionPlant->kind == 2 &&
		theSourcePlant->mSeedType == SEED_CHERRYBOMB && LawnFusion::IsNativeFusionBoard(this);
	LawnFusion::FusionCherryArea aFusionArea;
	if (aFusionCherry && (mApp->NetIsClient() || theSourcePlant->mNetGhost ||
		!IsValidGridCell(theSourcePlant->mPlantCol, theSourcePlant->mRow) ||
		!LawnFusion::TryMakeFusionCherryArea(GetCellCenterX(theSourcePlant->mPlantCol, theSourcePlant->mRow),
			GridToPixelY(theSourcePlant->mPlantCol, theSourcePlant->mRow) + 50, aFusionArea))) return 0;
	if (aFusionCherry)
	{
		LawnNet::NetTrace("Fusion native Cherry explosion plant=%u column=%d row=%d countdown=%d sourceDifficulty=%d nativeBoard=1",
			theSourcePlant->mNetId, theSourcePlant->mPlantCol, theSourcePlant->mRow,
			theSourcePlant->mDoSpecialCountdown, LawnFusion::kFusionSourceNormalDifficulty);
		LawnNet::NetBroadcastParticle(mApp, static_cast<float>(theX), static_cast<float>(theY),
			static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_POWIE);
	}
	Zombie* aZombie = nullptr;
	int aKilledZombies = 0; // @Patoke: implemented this
	while (IterateZombies(aZombie))
	{
		if (aFusionCherry)
		{
			const int aRowDist = aZombie->mRow - theSourcePlant->mRow;
			const Rect aRect = aZombie->GetZombieRect();
			if (aRowDist >= -1 && aRowDist <= 1 &&
				LawnFusion::FusionCherryRectOverlaps(aFusionArea, aRect.mX, aRect.mY, aRect.mWidth, aRect.mHeight) &&
				LawnFusion::ApplyNativeFusionCherryDamage(aZombie)) ++aKilledZombies;
			continue;
		}
		if (aZombie->EffectedByDamage(theDamageRangeFlags))
		{
			Rect aZombieRect = aZombie->GetZombieRect();
			int aRowDist = aZombie->mRow - theRow;
			if (aZombie->mZombieType == ZombieType::ZOMBIE_BOSS)
			{
				aRowDist = 0;
			}

			if (aRowDist <= theRowRange && aRowDist >= -theRowRange && GetCircleRectOverlap(theX, theY, theRadius, aZombieRect))
			{
				if (theBurn)
				{
					aZombie->ApplyBurn();
				}
				else
				{
					aZombie->TakeDamage(1800, 18U);
				}

				aKilledZombies++;
			}
		}
	}

	int aGridX = PixelToGridXKeepOnBoard(theX, theY);
	int aGridY = PixelToGridYKeepOnBoard(theX, theY);
	GridItem* aGridItem = nullptr;
	while (IterateGridItems(aGridItem))
	{
		if (aGridItem->mGridItemType == GridItemType::GRIDITEM_LADDER)
		{
			if (aFusionCherry)
			{
				const int aRowDist = aGridItem->mGridY - theSourcePlant->mRow;
				if (!aGridItem->mDead && IsValidGridCell(aGridItem->mGridX, aGridItem->mGridY) &&
					aRowDist >= -1 && aRowDist <= 1 && LawnFusion::FusionCherryLadderOverlaps(aFusionArea,
						GetCellCenterX(aGridItem->mGridX, aGridItem->mGridY),
						GridToPixelY(aGridItem->mGridX, aGridItem->mGridY) + 50)) aGridItem->GridItemDie();
				continue;
			}
			if (GridInRange(aGridItem->mGridX, aGridItem->mGridY, aGridX, aGridY, theRowRange, theRowRange))
			{
				aGridItem->GridItemDie();
			}
		}
	}

    if (aFusionCherry)
        LawnFusion::HealNativeCherryNutFromBlast(this,aFusionArea.centerX,aFusionArea.centerY,theSourcePlant->mRow);

	return aKilledZombies;
}

//0x41DA10
int Board::GetNumWavesPerSurvivalStage()
{
	if (mApp->IsCoopEndlessMode(mApp->mGameMode))
	{
		return 10;
	}
	if (mApp->IsLastStand() || mApp->IsSurvivalNormal(mApp->mGameMode))
	{
		return 10;
	}
	else if (mApp->IsSurvivalHard(mApp->mGameMode) || mApp->IsSurvivalEndless(mApp->mGameMode))
	{
		return 20;
	}

	TOD_ASSERT();

	//unreachable();
}

//0x41DA50
void Board::RemoveParticleByType(ParticleEffect theEffectType)
{
	TodParticleSystem* aParticle = nullptr;
	while (IterateParticles(aParticle))
	{
		if (aParticle->mEffectType == theEffectType)
		{
			aParticle->ParticleSystemDie();
		}
	}
}

//0x41DA90
bool Board::PlantUsesAcceleratedPricing(SeedType theSeedType)
{
	return Plant::IsUpgrade(theSeedType) && mApp->IsSurvivalEndless(mApp->mGameMode);
}

//0x41DAE0
int Board::GetCurrentPlantCost(SeedType theSeedType, SeedType theImitaterType)
{
	int aCost = Plant::GetCost(theSeedType, theImitaterType);
	if (theSeedType == SEED_ZOMBIQUARIUM_TROPHY && mApp->mGameMode == GAMEMODE_CHALLENGE_ZOMBIQUARIUM)
		aCost = mChallenge->GetDifficultyGoal();
	if (PlantUsesAcceleratedPricing(theSeedType))
	{
		aCost += CountPlantByType(theSeedType) * 50;
	}
	return aCost;
}

//0x41DB40
bool Board::CanUseGameObject(GameObjectType theGameObject)
{
	if (const auto* context = LawnFusion::GetNativeContext(this))
		return (theGameObject == OBJECT_TYPE_GLOVE || theGameObject == OBJECT_TYPE_MONEY_SIGN) &&
            (theGameObject!=OBJECT_TYPE_GLOVE||(LawnFusion::NativeBossRoomGloveAllowed366(this)&&LawnFusion::NativeSourceSwordTool24441Allowed(this,LawnFusion::SourceGlove24441)))&&mApp->mGameScene == SCENE_PLAYING &&
			context->selection.State().phase == LawnFusion::FusionBankPhase::Playing;
	if (mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM)
	{
		return theGameObject == GameObjectType::OBJECT_TYPE_TREE_FOOD || 
			theGameObject == GameObjectType::OBJECT_TYPE_NEXT_GARDEN && (mApp->mGameScene == GameScenes::SCENE_PLAYING || mApp->mCrazyDaveState == CrazyDaveState::CRAZY_DAVE_OFF);
	}
	if (mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
	{
		return false;
	}

	if (theGameObject == GameObjectType::OBJECT_TYPE_WATERING_CAN)
	{
		return true;
	}
	if (theGameObject == GameObjectType::OBJECT_TYPE_NEXT_GARDEN)
	{
		return 
			mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_MUSHROOM_GARDEN] || 
			mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_AQUARIUM_GARDEN] ||
			mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_TREE_OF_WISDOM];
	}
	if (theGameObject == GameObjectType::OBJECT_TYPE_FERTILIZER)
	{
		return mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_FERTILIZER] > 0;
	}
	if (theGameObject == GameObjectType::OBJECT_TYPE_BUG_SPRAY)
	{
		return mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_BUG_SPRAY] > 0;
	}
	if (theGameObject == GameObjectType::OBJECT_TYPE_PHONOGRAPH)
	{
		return  mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_PHONOGRAPH] > 0;
	}
	if (theGameObject == GameObjectType::OBJECT_TYPE_CHOCOLATE)
	{
		return mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_CHOCOLATE] > 0;
	}
	if (theGameObject == GameObjectType::OBJECT_TYPE_WHEELBARROW)
	{
		return mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_WHEEL_BARROW] > 0;
	}
	if (theGameObject == GameObjectType::OBJECT_TYPE_GLOVE)
	{
		return mApp->mPlayerInfo->mPurchases[(int)StoreItem::STORE_ITEM_GARDENING_GLOVE] > 0;
	}
	if (theGameObject == GameObjectType::OBJECT_TYPE_MONEY_SIGN)
	{
		return mApp->HasFinishedAdventure();
	}
	if (theGameObject == GameObjectType::OBJECT_TYPE_TREE_FOOD)
	{
		return false;
	}

	TOD_ASSERT();

	//unreachable();
}

void Board::ShakeBoard(int theShakeAmountX, int theShakeAmountY)
{
	mShakeCounter = 12;
	mShakeAmountX = theShakeAmountX;
	mShakeAmountY = theShakeAmountY;
}

LawnMower* Board::FindLawnMowerInRow(int theRow)
{
	LawnMower* aLawnMower = nullptr;
	while (IterateLawnMowers(aLawnMower))
	{
		if (aLawnMower->mRow == theRow)
		{
			return aLawnMower;
		}
	}
	return nullptr;
}

Zombie* Board::GetWinningZombie()
{
	Zombie* aZombie = nullptr;
	while (IterateZombies(aZombie))
	{
		if (aZombie->mFromWave == Zombie::ZOMBIE_WAVE_WINNER)
		{
			return aZombie;
		}
	}
	return nullptr;
}

int Board::CountZombieByType(ZombieType theZombieType)
{
	int aCount = 0;

	Zombie* aZombie = nullptr;
	while (IterateZombies(aZombie))
	{
		if (aZombie->mZombieType == theZombieType)
		{
			aCount++;
		}
	}

	return aCount;
}

int Board::NumberZombiesInWave(int theWaveIndex)
{
	TOD_ASSERT(theWaveIndex >= 0 && theWaveIndex < MAX_ZOMBIE_WAVES && theWaveIndex < mNumWaves);

	for (int i = 0; i < MAX_ZOMBIES_IN_WAVE; i++)
	{
		if (mZombiesInWave[theWaveIndex][i] == ZombieType::ZOMBIE_INVALID)
		{
			return i;
		}
	}

	TOD_ASSERT();
	return 0;
}

bool Board::IsZombieTypeSpawnedOnly(ZombieType theZombieType)
{
	return (theZombieType == ZombieType::ZOMBIE_BACKUP_DANCER  || theZombieType == ZombieType::ZOMBIE_BOBSLED || theZombieType == ZombieType::ZOMBIE_IMP);
}

int Board::NukeBoard()
{
	Zombie* aZombie = nullptr;
	int aKilledZombies = 0;
	while (IterateZombies(aZombie))
	{
		if (aZombie->EffectedByDamage(127))
		{
			if (aZombie->mZombieType == ZombieType::ZOMBIE_BOSS)
			{
				aZombie->TakeDamage(15000, 18U);
				aZombie->BossDestroyFireball();
				aZombie->BossDestroyIceballInRow(aZombie->mFireballRow);
			}
			else
			{
				aZombie->ApplyBurn();
			}
			aKilledZombies++;
		}
	}

	GridItem* aGridItem = nullptr;
	while (IterateGridItems(aGridItem))
	{
		if (aGridItem->mGridItemType == GridItemType::GRIDITEM_LADDER)
		{
			aGridItem->GridItemDie();
		}
	}

	mFogBlownCountDown = 4000;
	mNukeCounter = 300;

	return aKilledZombies;
}

int Board::GetKilledlZombiesInRadius(int theRow, int theX, int theY, int theRadius, int theRowRange, bool theBurn, int theDamageRangeFlags, const Plant* theSourcePlant)
{
	const bool aFusionPotato = !theBurn && LawnFusion::IsNativeFusionPotato(theSourcePlant);
	LawnFusion::FusionPotatoArea aFusionArea;
	if (aFusionPotato && (mApp->NetIsClient() || theSourcePlant->mNetGhost || theSourcePlant->mBoard != this ||
		!LawnFusion::TryMakeFusionPotatoArea(GetCellCenterX(theSourcePlant->mPlantCol, theSourcePlant->mRow),
			GridToPixelY(theSourcePlant->mPlantCol, theSourcePlant->mRow) + 50, aFusionArea))) return 0;
	Zombie* aZombie = nullptr;
	int aKilledZombies = 0; // @Patoke: implemented this
	while (IterateZombies(aZombie))
	{
		if (aFusionPotato)
		{
			const auto aRect = aZombie->GetZombieRect();
			const int aSourceStatus = aZombie->IsDeadOrDying() ? 1 : 0;
			if (LawnFusion::FusionPotatoCanDamage(aSourceStatus, aZombie->mRow == theRow, aZombie->mMindControlled) &&
				LawnFusion::FusionPotatoBlastOverlaps(aFusionArea, aRect.mX, aRect.mY, aRect.mWidth, aRect.mHeight) &&
				LawnFusion::ApplyNativeFusionPotatoDamage(aZombie)) ++aKilledZombies;
			continue;
		}
		if (aZombie->EffectedByDamage(theDamageRangeFlags))
		{
			Rect aZombieRect = aZombie->GetZombieRect();
			int aRowDist = aZombie->mRow - theRow;
			if (aZombie->mZombieType == ZombieType::ZOMBIE_BOSS)
			{
				aRowDist = 0;
			}

			if (aRowDist <= theRowRange && aRowDist >= -theRowRange && GetCircleRectOverlap(theX, theY, theRadius, aZombieRect))
			{
				if (theBurn)
				{
					aZombie->ApplyBurn();
				}
				else
				{
					if (aZombie->mBodyHealth - 1800 <= 0 && theDamageRangeFlags == 77U)	aZombie->DropAllParticles(true);
					aZombie->TakeDamage(1800, 18U);
				}

				aKilledZombies++;
			}
		}
	}

	// Source SmallBombPotato damages zombies only, unlike the stock helper.
	if (aFusionPotato) return aKilledZombies;
	int aGridX = PixelToGridXKeepOnBoard(theX, theY);
	int aGridY = PixelToGridYKeepOnBoard(theX, theY);
	GridItem* aGridItem = nullptr;
	while (IterateGridItems(aGridItem))
	{
		if (aGridItem->mGridItemType == GridItemType::GRIDITEM_LADDER)
		{
			if (GridInRange(aGridItem->mGridX, aGridItem->mGridY, aGridX, aGridY, theRowRange, theRowRange))
			{
				aGridItem->GridItemDie();
			}
		}
	}

	return aKilledZombies;
}

void Board::MovePlant(Plant*thePlant,int column,int row)
{MovePlantInternal41(thePlant,column,row,false);}
bool Board::MoveSourcePlant41(Plant*p,int column,int row)
{
 const auto*d=LawnFusion::GetNativePlantData(p);if(!p||!d||p->mBoard!=this||mApp->mBoard!=this||mApp->NetIsClient()||p->mNetGhost||p->mDead||
  !p->mIsOnBoard||!LawnFusion::FusionUsesSource41Plant(d->kind)||!LawnFusion::NativeSourcePlantDamage41WorldSupported(this)||!IsValidGridCell(column,row))return false;
 const auto uid=mPlants.DataArrayGetID(p),token=d->instanceToken;const auto net=p->mNetId;
 MovePlantInternal41(p,column,row,true);
 p=mPlants.DataArrayTryToGet(uid);d=LawnFusion::GetNativePlantData(p);
 return p&&!p->mDead&&p->mNetId==net&&d&&d->instanceToken==token&&p->mPlantCol==column&&p->mRow==row;
}
void Board::MovePlantInternal41(Plant* thePlant,int theGridX,int theGridY,bool sourceExisting41)
{
	if (!thePlant || (!sourceExisting41&&thePlant->mBurnedCounter > 0))
		return;

    const int sourceOriginalColumn41=thePlant->mPlantCol,sourceOriginalRow41=thePlant->mRow;
	Plant* aTopPlantAtGrid = GetTopPlantAt(thePlant->mPlantCol, thePlant->mRow, PlantPriority::TOPPLANT_ONLY_UNDER_PLANT);
	if (aTopPlantAtGrid)
	{
		PLANT_ORDER anOrder = PLANT_ORDER::PLANT_ORDER_NORMAL;
		RenderLayer aLayer = RenderLayer::RENDER_LAYER_PLANT;

		if (aTopPlantAtGrid->mSeedType == SeedType::SEED_FLOWERPOT || aTopPlantAtGrid->mSeedType == SeedType::SEED_LILYPAD)
		{
			anOrder = PLANT_ORDER::PLANT_ORDER_LILYPAD;
		}

		aTopPlantAtGrid->mRenderOrder = Board::MakeRenderOrder(aLayer, aTopPlantAtGrid->mRow, anOrder * 5 - aTopPlantAtGrid->mX + 800);
	}

	int aPosX = GetPlantOriginX(theGridX, theGridY);
	int aPosY = GridToPixelY(theGridX, theGridY);

	float aDeltaX = aPosX - thePlant->mX;
	float aDeltaY = aPosY - thePlant->mY;
	thePlant->mX = aPosX;
	thePlant->mY = aPosY;
	thePlant->mPlantCol = theGridX;
	thePlant->mRow = theGridY;
    if(!LawnFusion::AssignNativeSourcePuffPlace41(thePlant,true))return;
    LawnFusion::NativeSourcePlantGridMoved41(thePlant,sourceOriginalColumn41,sourceOriginalRow41);

	PLANT_ORDER anOrder = PLANT_ORDER::PLANT_ORDER_NORMAL;
	RenderLayer aLayer = RenderLayer::RENDER_LAYER_PLANT;

	if (thePlant->mSeedType == SeedType::SEED_FLOWERPOT || thePlant->mSeedType == SeedType::SEED_LILYPAD)
    {
        anOrder = PLANT_ORDER::PLANT_ORDER_LILYPAD;
    }

	thePlant->mRenderOrder = Board::MakeRenderOrder(aLayer, theGridY, anOrder * 5 - thePlant->mX + 800);

	TodParticleSystem* aParticle = mApp->ParticleTryToGet(thePlant->mParticleID);
	if (aParticle && aParticle->mEmitterList.mSize)
	{
		TodParticleEmitter* aEmitter = aParticle->mParticleHolder->mEmitters.DataArrayGet((unsigned int)aParticle->mEmitterList.GetHead()->mValue);
		aParticle->SystemMove(aEmitter->mSystemCenter.x + aDeltaX, aEmitter->mSystemCenter.y + aDeltaY);
	}

    if(!sourceExisting41)DoPlantingEffects(theGridX,theGridY,thePlant); // Source238 passes withEffect=false.
}

void Board::AddedToManager(WidgetManager* theWidgetManager)
{
	Widget::AddedToManager(theWidgetManager);
#ifdef _REPLANTED_SPEED_CONTROL
	theWidgetManager->AddWidget(mSlowdownButton);
	theWidgetManager->AddWidget(mPauseButton);
	theWidgetManager->AddWidget(mSpeedupButton);
#endif
}

void Board::RemovedFromManager(WidgetManager* theWidgetManager)
{
	Widget::RemovedFromManager(theWidgetManager);
#ifdef _REPLANTED_SPEED_CONTROL
	theWidgetManager->RemoveWidget(mSlowdownButton);
	theWidgetManager->RemoveWidget(mPauseButton);
	theWidgetManager->RemoveWidget(mSpeedupButton);
#endif
}

void Board::ButtonDepress(int theId)
{
	// Speed, pause and menu-style board buttons are host controls.  A remote
	// Board::MouseDown/Up is deliberately confined to gameplay interactions.
	if (mApp->NetIsHost() && mApp->mNetManager &&
		mApp->mNetManager->GetRawActingPlayerSlot() > 0)
		return;
#ifdef _REPLANTED_SPEED_CONTROL
	if (theId == Board::SLOWDOWN)
	{
		mPrevSpeedMod = mSpeedMod;
		if (mSpeedMod > SpeedMod::SPEED_SLOWMO)
			mSpeedMod = static_cast<SpeedMod>(mSpeedMod - 1);

		if (mPrevSpeedMod != mSpeedMod)
		{
			mApp->PlayFoley(FoleyType::FOLEY_REVERSE_WAKEUP);
			mQECounter = 35;
		}
	}
	else if (theId == Board::PAUSE)
	{
		mPauseButton->mButtonImage = Sexy::IMAGE_PAUSE_BUTTON_PRESSED;
		mApp->PlaySample(Sexy::SOUND_PAUSE);
		mApp->DoPauseDialog();
	}
	else if (theId == Board::SPEEDUP)
	{
		mPrevSpeedMod = mSpeedMod;
		if (mSpeedMod < SpeedMod::SPEED_SONIC)
			mSpeedMod = static_cast<SpeedMod>(mSpeedMod + 1);

		if (mPrevSpeedMod != mSpeedMod)
		{
			mApp->PlayFoley(FoleyType::FOLEY_WAKEUP);
			mQECounter = 35;
		}
	}
#endif
}

int Board::GetSeedPacketPositionY(int theIndex)
{
    if(LawnFusion::GetNativeBankPolicy308(this)==LawnFusion::FusionBankPolicy::SourceConveyor)return LawnFusion::kNativeConveyor308Geometry.top;
	return 8;
}
