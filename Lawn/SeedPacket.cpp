#include "Fusion/FusionNativeTravelConsumers369.h"
#include "Board.h"
#include "Cutscene.h"
#include "Challenge.h"
#include "SeedPacket.h"
#include "../LawnApp.h"
#include "CursorObject.h"
#include "../Resources.h"
#include "MessageWidget.h"
#include "../SexyAppFramework/Font.h"
#include "../SexyAppFramework/ResourceManager.h"
#include "../Sexy.TodLib/FilterEffect.h"
#include "../SexyAppFramework/SexyMatrix.h"
#include "../LawnApp.h"
#include "Net/NetManager.h"
#include "Fusion/FusionNative.h"
#include "Fusion/FusionNativeConveyor308.h"
#include "Fusion/FusionNativeVisual.h"
#include "Fusion/FusionPortraitCache.h"
#include <algorithm>
#include "Widget/SeedChooserScreen.h"

SeedPacket::SeedPacket()
{
	mNetOwnerSlot = 0;
	mRandomDiscountLevel = 0;
	mSlotMachiningPosition = 0.0f;
	mPacketType = SeedType::SEED_NONE;
	mImitaterType = SeedType::SEED_NONE;
	mIndex = -1;
	mSlotMachiningNextSeed = SeedType::SEED_NONE;
	mWidth = 50;
	mHeight = 70;
	mRefreshCounter = 0;
	mRefreshTime = 0;
	mRefreshing = false;
	mActive = true;
	mOffsetX = 0;
	mSlotMachineCountDown = 0;
	mSlotMachiningNextSeed = SeedType::SEED_NONE;
	mTimesUsed = 0;
}

//0x487070
void SeedPacket::PickNextSlotMachineSeed()
{
	int aPeasCount = mBoard->CountPlantByType(SeedType::SEED_PEASHOOTER);

	SeedType SLOT_SEED_TYPES[] = {
		SeedType::SEED_SUNFLOWER,
		SeedType::SEED_PEASHOOTER,
		SeedType::SEED_SNOWPEA,
		SeedType::SEED_WALLNUT,
		SeedType::SEED_SLOT_MACHINE_SUN,
		SeedType::SEED_SLOT_MACHINE_DIAMOND
	};

	int aSeedsCount = 0;
	TodWeightedArray<SeedType> aSeedWeightArray[(int)SeedType::NUM_SEED_TYPES];
	for (int i = 0; i < LENGTH(SLOT_SEED_TYPES); i++)
	{
		SeedType aSeedType = SLOT_SEED_TYPES[i];

		int aWeight = 100;
		if (aSeedType == SeedType::SEED_PEASHOOTER)
		{
			aWeight = TodAnimateCurve(0, 5, aPeasCount, 200, 100, TodCurves::CURVE_LINEAR);
		}
		else if (aSeedType == SeedType::SEED_SLOT_MACHINE_DIAMOND)
		{
			aWeight = 30;
		}

		if (mIndex == 2 && aSeedType != SeedType::SEED_SLOT_MACHINE_DIAMOND)
		{
			if (aSeedType == mBoard->mSeedBank->mSeedPackets[0].mSlotMachiningNextSeed || aSeedType == mBoard->mSeedBank->mSeedPackets[1].mSlotMachiningNextSeed)
			{
				aWeight += aWeight / 2;
			}
		}

		aSeedWeightArray[aSeedsCount].mItem = aSeedType;
		aSeedWeightArray[aSeedsCount].mWeight = aWeight;
		aSeedsCount++;
	}

	mSlotMachiningNextSeed = (SeedType)TodPickFromWeightedArray(aSeedWeightArray, aSeedsCount);
}

void SeedPacket::SlotMachineStart()
{
	mSlotMachineCountDown = 300;
	mSlotMachiningPosition = 0.0f;
	PickNextSlotMachineSeed();
}

//0x487190
void SeedPacket::FlashIfReady()
{
	if (!CanPickUp() || mApp->mEasyPlantingCheat)
		return;

	if (!mBoard->HasConveyorBeltSeedBank())
	{
		int aRenderPosition = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_UI_BOTTOM, 0, 2);
		mApp->AddTodParticle(mX + mBoard->mSeedBank->mX, mY + mBoard->mSeedBank->mY, aRenderPosition, ParticleEffect::PARTICLE_SEED_PACKET_FLASH);
	}
	
	if (mBoard->mTutorialState == TutorialState::TUTORIAL_LEVEL_1_REFRESH_PEASHOOTER)
	{
		mBoard->SetTutorialState(TutorialState::TUTORIAL_LEVEL_1_PICK_UP_PEASHOOTER);
	}
	else if (mBoard->mTutorialState == TutorialState::TUTORIAL_LEVEL_2_REFRESH_SUNFLOWER && mPacketType == SeedType::SEED_SUNFLOWER)
	{
		mBoard->SetTutorialState(TutorialState::TUTORIAL_LEVEL_2_PICK_UP_SUNFLOWER);
	}
	else if (mBoard->mTutorialState == TutorialState::TUTORIAL_MORESUN_REFRESH_SUNFLOWER && mPacketType == SeedType::SEED_SUNFLOWER)
	{
		mBoard->SetTutorialState(TutorialState::TUTORIAL_MORESUN_PICK_UP_SUNFLOWER);
	}
}

void SeedPacket::Activate()
{
	if (IsMysteryPending()) return;
	TOD_ASSERT(mPacketType != SeedType::SEED_NONE);
	mActive = true;
}

void SeedPacket::Deactivate()
{
	mActive = false;
	mRefreshCounter = 0;
	mRefreshTime = 0;
	mRefreshing = false;
}

void SeedPacket::SetActivate(bool theActive)
{
	if (theActive)
	{
		Activate();
	}
	else
	{
		Deactivate();
	}
}

//0x487250
void SeedPacket::Update()
{
	if (mApp && mApp->mGameScene != GameScenes::SCENE_PLAYING || mPacketType == SeedType::SEED_NONE)
	{
		return;
	}

	if (mBoard->mMainCounter == 0)
	{
		FlashIfReady();
	}

	if(const auto* source=LawnFusion::GetNativePacketData(this);source&&
        !LawnFusion::IsNativeSourceConveyor308(mBoard)&&LawnFusion::HasNativeTravelAdvanced369(mBoard,32))
        mRefreshTime=FloatRoundToInt(LawnFusion::GetNativeTravelCardSeconds369(mBoard,source->kind,source->rechargeSeconds)*100.f);
    if(LawnFusion::GetNativePacketData(this)&&!mApp->NetIsClient()&&LawnFusion::NativeSourceIndestructible45Rest41(mBoard)&&mRefreshing)
    {mRefreshCounter=0;mRefreshing=false;Activate();}
	if (!mActive && mRefreshing)
	{
		mRefreshCounter+=LawnFusion::GetNativeTravelCardStep369(mBoard);
		if (mRefreshCounter > mRefreshTime)
		{
			mRefreshCounter = 0;
			mRefreshing = false;
			Activate();
			FlashIfReady();
		}
	}

	if (mSlotMachineCountDown > 0)
	{
		mSlotMachineCountDown--;
		float aFlipsPerSecont = TodAnimateCurveFloat(SLOT_MACHINE_TIME, 0, mSlotMachineCountDown, 6.0f, 2.0f, TodCurves::CURVE_LINEAR);
		mSlotMachiningPosition += aFlipsPerSecont * 0.01f;

		if (mSlotMachiningPosition >= 1.0f)
		{
			mPacketType = mSlotMachiningNextSeed;
			if (mSlotMachineCountDown == 0)
			{
				Activate();
				mSlotMachiningPosition = 0.0f;
			}
			else
			{
				mSlotMachiningPosition -= 1.0f;
				PickNextSlotMachineSeed();
			}
		}
		else if (mSlotMachineCountDown == 0)
		{
			mSlotMachineCountDown = 1;
		}
	}
}

//0x487380
void SeedPacketDrawSeed(Graphics* g, float x, float y, SeedType theSeedType, SeedType theImitaterType, float theOffsetX, float theOffsetY, float theScale)
{
	Image* aImage = IMAGE_PACKET_PLANTS;
	SeedType aSeedType = theSeedType;
	if (theSeedType == SeedType::SEED_IMITATER && theImitaterType != SeedType::SEED_NONE)
	{
		aSeedType = theImitaterType;
		FilterEffect aFilterEffect = FilterEffect::FILTER_EFFECT_WASHED_OUT;
		if (theImitaterType == SeedType::SEED_HYPNOSHROOM || theImitaterType == SeedType::SEED_SQUASH || theImitaterType == SeedType::SEED_POTATOMINE ||
			theImitaterType == SeedType::SEED_GARLIC || theImitaterType == SeedType::SEED_LILYPAD)
			aFilterEffect = FilterEffect::FILTER_EFFECT_LESS_WASHED_OUT;
		aImage = FilterEffectGetImage(aImage, aFilterEffect);
	}

	/*if (aSeedType == SeedType::SEED_POTATOMINE && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 0, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == SeedType::SEED_CHOMPER && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 1, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == SeedType::SEED_HYPNOSHROOM && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 2, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == SeedType::SEED_TALLNUT && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 3, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == SeedType::SEED_BLOVER && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 4, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == SeedType::SEED_PUMPKINSHELL && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 5, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == SeedType::SEED_TWINSUNFLOWER && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 6, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == SeedType::SEED_COBCANNON && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 7, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == SeedType::SEED_CABBAGEPULT && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 8, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == SeedType::SEED_KERNELPULT && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 9, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == SeedType::SEED_MELONPULT && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 10, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == SeedType::SEED_WINTERMELON && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 11, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == SeedType::SEED_SPIKEROCK && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 12, 0, g->mScaleX, g->mScaleY);
	}
	else*/
	{
		g->PushState();
		g->mScaleX = theScale * g->mScaleX;
		g->mScaleY = theScale * g->mScaleY;
		if (theSeedType == SeedType::SEED_ZOMBIE_BUNGEE)
		{
			g->mClipRect.mY = y + theOffsetY + 10 + gSexyAppBase->mDDInterface->mWideScreenOffsetY;
			y -= 600.0f * g->mScaleY;
		}
		if (theSeedType == SeedType::SEED_ZOMBIE_POLEVAULTER)
		{
			g->SetClipRect(x + theOffsetX + 25, g->mClipRect.mY, 40, g->mClipRect.mHeight);
		}
		Plant::DrawSeedType(g, theSeedType, theImitaterType, DrawVariation::VARIATION_NORMAL, x + theOffsetX, y + theOffsetY);
		g->PopState();
	}
}

//0x4876F0
static void DrawSeedPacketInternal(Graphics* g, float x, float y, SeedType theSeedType, SeedType theImitaterType, float thePercentDark, int theGrayness, bool theDrawCost, bool theUseCurrentCost, const LawnFusion::NativePacketData* theFusionPacket, LawnFusion::FusionPortraitCache* thePortraitCache = nullptr)
{
	g->PushState();
	g->SetLinearBlend(true);

	SeedType aSeedType = theSeedType;
	if (aSeedType == SeedType::SEED_IMITATER && theImitaterType != SeedType::SEED_NONE)
	{
		aSeedType = theImitaterType;
	}

	if (theGrayness != 255)
	{
		g->SetColor(Color(theGrayness, theGrayness, theGrayness));
		g->SetColorizeImages(true);
	}
	else if (thePercentDark > 0)
	{
		g->SetColor(Color(128, 128, 128, 255));
		g->SetColorizeImages(true);
	}

	int aPacketBackground =
		theSeedType == SeedType::SEED_IMITATER ? 0 :
		Plant::IsUpgrade(aSeedType) ? 1 :
		theSeedType == SeedType::SEED_BEGHOULED_BUTTON_CRATER ? 3 :
		theSeedType == SeedType::SEED_BEGHOULED_BUTTON_SHUFFLE ? 4 :
		theSeedType == SeedType::SEED_SLOT_MACHINE_SUN ? 5 :
		theSeedType == SeedType::SEED_SLOT_MACHINE_DIAMOND ? 6 :
		theSeedType == SeedType::SEED_ZOMBIQUARIUM_SNORKLE ? 7 :
		theSeedType == SeedType::SEED_ZOMBIQUARIUM_TROPHY ? 8 : 2;
	if (theFusionPacket) aPacketBackground = theFusionPacket->isExtra ? 1 : 2;

	Image* aPvPZombiePacketBackground = nullptr;
	if (aPacketBackground == 2 && gLawnApp->mBoard && gLawnApp->mBoard->IsPvPMode() &&
		Challenge::IsZombieSeedType(aSeedType))
	{
		aPvPZombiePacketBackground = gLawnApp->mResourceManager->GetImage("IMAGE_SEEDPACKET_ZOMBIE_LARGER");
	}

	//if (g->mScaleX > 1 || g->mScaleY > 1)
	{
		if (aPacketBackground == 0)	TodDrawImageScaledF(g, Sexy::IMAGE_SEEDPACKETIMITATER_LARGER, x, y, g->mScaleX * 0.5f, g->mScaleY * 0.5f);
		else if (aPacketBackground == 1) TodDrawImageScaledF(g, Sexy::IMAGE_SEEDPACKETUPGRADE_LARGER, x, y, g->mScaleX * 0.5f, g->mScaleY * 0.5f);
		else if (aPacketBackground == 2) TodDrawImageScaledF(g, aPvPZombiePacketBackground ? aPvPZombiePacketBackground : Sexy::IMAGE_SEEDPACKET_LARGER, x, y, g->mScaleX * 0.5f, g->mScaleY * 0.5f);
		else
		{
			TodDrawImageCelScaledF(g, Sexy::IMAGE_SEEDS, x, y, aPacketBackground, 0, g->mScaleX, g->mScaleY);
		}
	}
	/*else if (g->mScaleX == 1 && g->mScaleY == 1)
	{
		g->DrawImageCel(Sexy::IMAGE_SEEDS, x, y, aPacketBackground, 0);
	}*/
	/*else
	{
		TodDrawImageCelScaledF(g, Sexy::IMAGE_SEEDS, x, y, aPacketBackground, 0, g->mScaleX, g->mScaleY);
	}*/

	float aScale = 0.5f;
	bool aDrawSeedInMiddle = true;
	float aOffsetX = 5.0f;
	float aOffsetY = 8.0f;
	switch (aSeedType)
	{
	case SeedType::SEED_TALLNUT:
		aScale = 0.3f;
		aOffsetX = 12.0f;
		aOffsetY = 22.0f;
		break;

	case SeedType::SEED_INSTANT_COFFEE:
		aScale = 0.55f;
		aOffsetX = 0;
		aOffsetY = 9.0f;
		break;

	case SeedType::SEED_COBCANNON:
		aScale = 0.26f;
		aOffsetX = 6.5f;
		aOffsetY = 23.0f;
		break;

	case SeedType::SEED_CACTUS:
		aOffsetX = 9.0f;
		aOffsetY = 13.0f;
		break;

	case SeedType::SEED_POTATOMINE:
		aScale = 0.4f;
		aOffsetX = 8.0f;
		aOffsetY = 12.0f;
		break;

	case SeedType::SEED_MAGNETSHROOM:
		aOffsetY = 12.0f;
		break;

	case SeedType::SEED_PUMPKINSHELL:
	case SeedType::SEED_CHOMPER:
	case SeedType::SEED_HYPNOSHROOM:
	case SeedType::SEED_SPIKEROCK:
		aScale = 0.4f;
		aOffsetX = 8.0f;
		aOffsetY = 12.0f;
		break;

	case SeedType::SEED_FUMESHROOM:
	case SeedType::SEED_DOOMSHROOM:
	case SeedType::SEED_SQUASH:
	case SeedType::SEED_SPIKEWEED:
	case SeedType::SEED_PLANTERN:
	case SeedType::SEED_TORCHWOOD:
	case SeedType::SEED_TANGLEKELP:
		aScale = 0.4f;
		aOffsetX = 8.0f;
		aOffsetY = 12.0f;
		break;

	case SeedType::SEED_TWINSUNFLOWER:
		aScale = 0.45f;
		aOffsetX = 7.0f;
		aOffsetY = 14.0f;
		break;
	case SeedType::SEED_GLOOMSHROOM:
		aScale = 0.45f;
		aOffsetX = 7.0f;
		aOffsetY = 14.0f;
		break;

	case SeedType::SEED_CATTAIL:
		aScale = 0.45f;
		aOffsetX = 8.0f;
		aOffsetY = 13.0f;
		break;

	case SeedType::SEED_UMBRELLA:
		aScale = 0.5f;
		aOffsetX = 5.0f;
		aOffsetY = 10.0f;
		break;

	case SeedType::SEED_KERNELPULT:
		aScale = 0.4f;
		aOffsetX = 13.0f;
		aOffsetY = 14.0f;
		break;

	case SeedType::SEED_CABBAGEPULT:
		aScale = 0.4f;
		aOffsetX = 15.0f;
		aOffsetY = 14.0f;
		break;

	case SeedType::SEED_MELONPULT:
	case SeedType::SEED_WINTERMELON:
		aScale = 0.35f;
		aOffsetX = 18.0f;
		aOffsetY = 19.0f;
		break;

	case SeedType::SEED_GRAVEBUSTER:
		aScale = 0.4f;
		aOffsetX = 10.0f;
		aOffsetY = 15.0f;
		break;

	case SeedType::SEED_SPLITPEA:
		aScale = 0.45f;
		aOffsetX = 12.0f;
		aOffsetY = 12.0f;
		break;

	case SeedType::SEED_BLOVER:
		aScale = 0.4f;
		aOffsetX = 8.0f;
		aOffsetY = 17.0f;
		break;

	case SeedType::SEED_STARFRUIT:
		aScale = 0.5f;
		aOffsetX = 6.0f;
		aOffsetY = 8.0f;
		break;

	case SeedType::SEED_THREEPEATER:
		aScale = 0.5f;
		aOffsetX = 5.0f;
		aOffsetY = 10.0f;
		break;

	case SeedType::SEED_GATLINGPEA:
		aScale = 0.5f;
		aOffsetX = 2.0f;
		aOffsetY = 8.0f;
		break;

	case SeedType::SEED_IMITATER:
		aOffsetY = 10.0f;
		break;

	case SeedType::SEED_ZOMBIE_NORMAL:
	case SeedType::SEED_ZOMBIE_TRAFFIC_CONE:
	case SeedType::SEED_ZOMBIE_PAIL:
	case SeedType::SEED_ZOMBIE_DANCER:
		aScale = 0.35f;
		aOffsetX = -3.0f;
		aOffsetY = -7.0f;
		break;

	case SeedType::SEED_ZOMBIE_POLEVAULTER:
		aScale = 0.35f;
		aOffsetX = -8.0f - 16.25f;
		aOffsetY = -12.0f;
		break;

	case SeedType::SEED_ZOMBIE_LADDER:
	case SeedType::SEED_ZOMBIE_DIGGER:
	case SeedType::SEED_ZOMBIE_SCREEN_DOOR:
	case SeedType::SEED_ZOMBIE_NEWSPAPER:
	case SeedType::SEED_ZOMBIE_POGO:
		aScale = 0.35f;
		aOffsetX = -3.0f;
		aOffsetY = -10.0f;
		break;

	case SeedType::SEED_ZOMBIE_BUNGEE:
		aScale = 0.3f;
		aOffsetX = 1.0f;
		aOffsetY = -1.0f;
		break;

	case SeedType::SEED_ZOMBIE_FOOTBALL:
		aScale = 0.33f;
		aOffsetX = -7.0f;
		aOffsetY = -9.0f;
		break;

	case SeedType::SEED_ZOMBIE_BALLOON:
		aScale = 0.35f;
		aOffsetX = -3.0f;
		aOffsetY = -5.0f;
		break;

	case SeedType::SEED_ZOMBIE_IMP:
		aScale = 0.4f;
		aOffsetX = -12.0f;
		aOffsetY = -17.0f;
		break;

	case SeedType::SEED_ZOMBONI:
		aScale = 0.23f;
		aOffsetX = 12.0f;
		aOffsetY = 3.0f;
		break;

	case SeedType::SEED_ZOMBIE_GARGANTUAR:
		aScale = 0.23f;
		aOffsetX = 4.0f;
		aOffsetY = 3.0f;
		break;

	case SeedType::SEED_BEGHOULED_BUTTON_SHUFFLE:
	case SeedType::SEED_BEGHOULED_BUTTON_CRATER:
	case SeedType::SEED_SLOT_MACHINE_SUN:
	case SeedType::SEED_SLOT_MACHINE_DIAMOND:
	case SeedType::SEED_ZOMBIQUARIUM_SNORKLE:
	case SeedType::SEED_ZOMBIQUARIUM_TROPHY:
		aDrawSeedInMiddle = false;
		break;
	}
	if (!((LawnApp*)gSexyAppBase)->GetDialog(Dialogs::DIALOG_ALMANAC) &&
		((LawnApp*)gSexyAppBase)->mGameMode == GameMode::GAMEMODE_CHALLENGE_BIG_TIME)
	{
		if (aSeedType == SeedType::SEED_WALLNUT || aSeedType == SeedType::SEED_SUNFLOWER || aSeedType == SeedType::SEED_MARIGOLD)
		{
			aOffsetX = 16.0f;
			aOffsetY = 34.0f;
		}
	}
	if (aSeedType == SeedType::SEED_GIANT_WALLNUT)
	{
		aScale *= 0.75f;
		aOffsetX = 52.0f;
		aOffsetY = 58.0f;
	}
	aOffsetX = g->mScaleX * aOffsetX;
	aOffsetY = g->mScaleY * (aOffsetY + 1.0f);
	auto aDrawPortrait = [&]()
	{
		bool aPortraitDrawn = false;
		if (theFusionPacket && thePortraitCache)
		{
			aPortraitDrawn = thePortraitCache->Draw(g, LawnFusion::FusionPortraitGroup::Plants, theFusionPacket->kind,
				Rect(FloatRoundToInt(x + 5 * g->mScaleX), FloatRoundToInt(y + 8 * g->mScaleY),
					FloatRoundToInt(40 * g->mScaleX), FloatRoundToInt(43 * g->mScaleY)),
				g->GetColorizeImages() ? g->GetColor().mRed : 255);
			if (!aPortraitDrawn && thePortraitCache->IsPending(LawnFusion::FusionPortraitGroup::Plants, theFusionPacket->kind)) return;
		}
		if (!aPortraitDrawn && theFusionPacket)
		{
			aPortraitDrawn = LawnFusion::DrawNativeFusionPortrait(g, theFusionPacket->kind,
				Rect(FloatRoundToInt(x + 5 * g->mScaleX), FloatRoundToInt(y + 8 * g->mScaleY),
					FloatRoundToInt(40 * g->mScaleX), FloatRoundToInt(43 * g->mScaleY)),
				g->GetColorizeImages() ? g->GetColor().mRed : 255);
		}
		if (!aPortraitDrawn && aDrawSeedInMiddle)
		{
			SeedPacketDrawSeed(g, x, y, theSeedType, theImitaterType, aOffsetX, aOffsetY, aScale);
		}
	};
	if (aDrawSeedInMiddle)
	{
		aDrawPortrait();
	}

	if (thePercentDark > 0.0f)
	{
		int aDarknessHeight = FloatRoundToInt(68.0f * thePercentDark) + 2;
		g->SetColor(Color(64, 64, 64, 255));
		g->SetColorizeImages(true);
		g->ClipRect(x, y, SEED_PACKET_WIDTH * g->mScaleX, aDarknessHeight * g->mScaleY);
		if (aPvPZombiePacketBackground)
			TodDrawImageScaledF(g, aPvPZombiePacketBackground, x, y, g->mScaleX * 0.5f, g->mScaleY * 0.5f);
		else
			TodDrawImageCelScaledF(g, Sexy::IMAGE_SEEDS, x, y, aPacketBackground, 0, g->mScaleX, g->mScaleY);
		if (aDrawSeedInMiddle)
		{
			aDrawPortrait();
		}
		g->SetColor(Color::White);
		g->SetColorizeImages(false);
		g->ClearClipRect();
	}

	if (theDrawCost)
	{
		SexyString aCostStr;
		if (theFusionPacket)
		{
			aCostStr = StrFormat(_S("%d"), theFusionPacket->price);
		}
		else if (gLawnApp->mBoard && gLawnApp->mBoard->PlantUsesAcceleratedPricing(aSeedType) && !gLawnApp->GetDialog(Dialogs::DIALOG_ALMANAC)
			)
		{
			if (theUseCurrentCost)
			{
				aCostStr = StrFormat(_S("%d"), gLawnApp->mBoard->GetCurrentPlantCost(theSeedType, theImitaterType));
			}
			else
			{
				aCostStr = StrFormat(_S("%d+"), Plant::GetCost(theSeedType, theImitaterType));
			}
		}
		else
		{
			aCostStr = StrFormat(_S("%d"), Plant::GetCost(theSeedType, theImitaterType));
		}

		g->SetLinearBlend(false);
		g->SetPixelArtBlend(true);

		Font* aTextFont = Sexy::FONT_PICO129;
		int aTextOffsetX = 32 - aTextFont->StringWidth(aCostStr);
		int aTextOffsetY = aTextFont->GetAscent() + 54;
		if (g->mScaleX == 1.0f && g->mScaleY == 1.0f)
		{
			TodDrawString(g, aCostStr, x + aTextOffsetX, y + aTextOffsetY, aTextFont, Color::Black, DS_ALIGN_LEFT);
		}
		else
		{
			SexyMatrix3 aMatrix;
			TodScaleTransformMatrix(aMatrix, aTextOffsetX * g->mScaleX + x + gSexyAppBase->mDDInterface->mWideScreenOffsetX, aTextOffsetY * g->mScaleY + y + gSexyAppBase->mDDInterface->mWideScreenOffsetY, g->mScaleX, g->mScaleY);
			// if (g->mScaleX > 1.8f)
			// {
			//      g->SetLinearBlend(false);
			// }
			TodDrawStringMatrix(g, aTextFont, aMatrix, aCostStr, Color::Black);
		}
	}
	g->PopState();
}

void DrawSeedPacket(Graphics* g, float x, float y, SeedType theSeedType, SeedType theImitaterType, float thePercentDark, int theGrayness, bool theDrawCost, bool theUseCurrentCost)
{
	DrawSeedPacketInternal(g, x, y, theSeedType, theImitaterType, thePercentDark, theGrayness, theDrawCost, theUseCurrentCost, nullptr);
}

void DrawNativeFusionSeedPacket(Graphics* g, float x, float y, uint16_t theKind, bool theExtra, int theCost, float thePercentDark, int theGrayness, bool theDrawCost, LawnFusion::FusionPortraitCache* thePortraitCache)
{
	LawnFusion::NativePacketData aPacket;
	aPacket.kind = theKind;
	aPacket.isExtra = theExtra;
	aPacket.price = theCost;
	// Sparse source IDs never enter the native SeedType arrays.
	const SeedType aNativeSeed = LawnFusion::GetNativeSeedForPlant(theKind);
	const SeedType aPortrait = aNativeSeed == SEED_NONE ? SEED_PEASHOOTER : aNativeSeed;
	DrawSeedPacketInternal(g, x, y, aPortrait, SEED_NONE, thePercentDark, theGrayness, theDrawCost, false, &aPacket, thePortraitCache);
}

//0x488220
void DrawMysterySeedPacket(Graphics* g, float x, float y, int theGrayness)
{
	g->PushState();
	g->SetColor(Color(theGrayness, theGrayness, theGrayness));
	g->SetColorizeImages(true);
	TodDrawImageScaledF(g, IMAGE_SEEDPACKET_LARGER, x, y, g->mScaleX * 0.5f, g->mScaleY * 0.5f);
	g->SetColorizeImages(false);
	g->SetFont(FONT_BRIANNETOD16);
	g->SetColor(Color(35, 55, 30));
	g->DrawString(_S("?"), (int)x + 25 - FONT_BRIANNETOD16->StringWidth(_S("?")) / 2, (int)y + 43);
	g->PopState();
}

void SeedPacket::Draw(Graphics* g)
{
	const LawnFusion::NativePacketData* aFusionPacket = LawnFusion::GetNativePacketData(this);
	if (IsMysteryPending())
	{
		DrawMysterySeedPacket(g, (float)mOffsetX, 0.0f, mBoard->mSeedBank->mCutSceneDarken);
		if (mApp->NetActive() && mNetOwnerSlot < LawnNet::NET_MAX_PLAYERS && mNetOwnerSlot != mApp->mNetManager->GetMySlot())
		{
			g->PushState();
			const LawnNet::NetColor color = LawnNet::GetRelativePlayerColor(mApp->mNetManager->GetMySlot(), mNetOwnerSlot);
			g->SetColor(Color(color.r, color.g, color.b, mApp->mNetManager->mConfig.mHotbarTintAlpha));
			g->FillRect(mOffsetX + 2, 2, mWidth - 4, mHeight - 4);
			g->PopState();
		}
		return;
	}
	if (mPacketType == SeedType::SEED_NONE && !aFusionPacket) return;
	float aPercentDark = 0.0f;
	if (!mActive)
	{
		if (mRefreshTime == 0)
		{
			aPercentDark = 1.0f;
		}
		else
		{
			aPercentDark = (float)(mRefreshTime - mRefreshCounter) / (float)mRefreshTime;
		}
	}

	if (mSlotMachineCountDown > 0)
	{
		int aOffsetY = FloatRoundToInt(-mHeight * mSlotMachiningPosition);

		g->PushState();
		g->ClipRect(0, 0, mWidth * g->mScaleX, mHeight * g->mScaleY);
		DrawSeedPacket(g, 0.0f, aOffsetY, mPacketType, SeedType::SEED_NONE, 0.0f, 128, false, false);
		DrawSeedPacket(g, 0.0f, mHeight + aOffsetY, mSlotMachiningNextSeed, SeedType::SEED_NONE, 0.0f, 128, false, false);
		g->PopState();
	}
	else
	{
		SeedType aUseSeedType = mPacketType;
		if (mPacketType == SeedType::SEED_IMITATER && mImitaterType != SeedType::SEED_NONE)
		{
			aUseSeedType = mImitaterType;
		}

		bool aDrawCost = true;
		if (mBoard->HasConveyorBeltSeedBank() || mApp->IsSlotMachineLevel())
		{
			aDrawCost = false;
		}
		int aCost = aFusionPacket ? aFusionPacket->price : mBoard->GetSeedPacketCost(*this);
		bool isPvPZombiePacket = mBoard->IsPvPMode() && mBoard->mChallenge->IsZombieSeedType(mPacketType);

		int aGrayness = 255;
		if ((mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED && !mActive) ||
			(mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST && !mActive))
		{
			aGrayness = 64;
		}
		else if (mApp->mGameScene != GameScenes::SCENE_PLAYING)
		{
			aGrayness = mBoard->mSeedBank->mCutSceneDarken;
			aPercentDark = 0.0f;
		}
		else if (mBoard->mTutorialState == TutorialState::TUTORIAL_LEVEL_1_PICK_UP_PEASHOOTER && mBoard->mTutorialTimer == -1 && mPacketType == SeedType::SEED_PEASHOOTER)
		{
			aGrayness = GetFlashingColor(mBoard->mMainCounter, 75).mRed;
		}
		else if (mBoard->mTutorialState == TutorialState::TUTORIAL_LEVEL_2_PICK_UP_SUNFLOWER && mPacketType == SeedType::SEED_SUNFLOWER)
		{
			aGrayness = GetFlashingColor(mBoard->mMainCounter, 75).mRed;
		}
		else if (mBoard->mTutorialState == TutorialState::TUTORIAL_MORESUN_PICK_UP_SUNFLOWER && mPacketType == SeedType::SEED_SUNFLOWER)
		{
			aGrayness = GetFlashingColor(mBoard->mMainCounter, 75).mRed;
		}
		else if (mBoard->mTutorialState == TutorialState::TUTORIAL_WHACK_A_ZOMBIE_PICK_SEED)
		{
			aGrayness = GetFlashingColor(mBoard->mMainCounter, 75).mRed;
		}
		else if (mApp->mEasyPlantingCheat)
		{
			aPercentDark = 0.0f;
		}
		else if (((isPvPZombiePacket ? !mBoard->CanTakeBrains(aCost) : !mBoard->CanTakeSunMoney(aCost)) && aDrawCost) ||
			aPercentDark > 1.0f || (!aFusionPacket && !isPvPZombiePacket && !mBoard->PlantingRequirementsMet(aUseSeedType)))
		{
			aGrayness = 128;
		}

		g->PushState();

		if (aFusionPacket)
        {
            if(LawnFusion::IsNativeSourceConveyor308(mBoard))
            {g->mScaleX*=LawnFusion::kNativeConveyor308Geometry.scale;g->mScaleY*=LawnFusion::kNativeConveyor308Geometry.scale;}
			DrawNativeFusionSeedPacket(g, mOffsetX, 0.0f, aFusionPacket->kind, aFusionPacket->isExtra, aFusionPacket->price, aPercentDark, aGrayness, false);
        }
		else
			DrawSeedPacket(g, mOffsetX, 0.0f, mPacketType, mImitaterType, aPercentDark, aGrayness, false, true);

		// co-op: tint other players' packets with their color
		if (mApp->NetActive() && mNetOwnerSlot < LawnNet::NET_MAX_PLAYERS &&
			mNetOwnerSlot != mApp->mNetManager->GetMySlot() && mPacketType != SeedType::SEED_NONE)
		{
			LawnNet::NetColor aColor = LawnNet::GetRelativePlayerColor(mApp->mNetManager->GetMySlot(), mNetOwnerSlot);
			g->SetColor(Color(aColor.r, aColor.g, aColor.b,
				mApp->mNetManager->mConfig.mHotbarTintAlpha));
			g->FillRect(mOffsetX + 2, 2, mWidth - 4, mHeight - 4);
		}
		
		if (aDrawCost)
		{
			if (aGrayness != 255)
			{
				g->SetColor(Color(aGrayness, aGrayness, aGrayness));
				g->SetColorizeImages(true);
			}
			else if (aPercentDark > 0)
			{
				g->SetColor(Color(128, 128, 128, 255));
				g->SetColorizeImages(true);
			}

			const SexyString aCostStr = StrFormat(_S("%d"), aCost);

			Font* aTextFont = isPvPZombiePacket ? Sexy::FONT_BRIANNETOD12 : Sexy::FONT_PICO129;
			int aTextWidth = aTextFont->StringWidth(aCostStr);
			int aTextOffsetX = isPvPZombiePacket ? (34 - aTextWidth) / 2 : 32 - aTextWidth;
			int aTextOffsetY = isPvPZombiePacket ? 67 : aTextFont->GetAscent() + 54;
			if (g->mScaleX == 1.0f && g->mScaleY == 1.0f)
			{
				TodDrawString(g, aCostStr, mOffsetX + aTextOffsetX, aTextOffsetY, aTextFont, Color::Black, DS_ALIGN_LEFT);
			}
			else
			{
				SexyMatrix3 aMatrix;
				TodScaleTransformMatrix(aMatrix, g->mTransX + aTextOffsetX * g->mScaleX + mOffsetX, g->mTransY + aTextOffsetY * g->mScaleY, g->mScaleX, g->mScaleY);
				//if (g->mScaleX > 1.8f)
				{
					g->SetLinearBlend(false);
				}
				TodDrawStringMatrix(g, aTextFont, aMatrix, aCostStr, Color::Black);
				g->SetLinearBlend(true);
			}
		}
		
		g->PopState();
	}
}

//0x488500
bool SeedPacket::CanPickUp()
{
	if (const LawnFusion::NativePacketData* aPacket = LawnFusion::GetNativePacketData(this))
	{
		if (mBoard->mPaused || mApp->mGameScene != SCENE_PLAYING || !mActive || mRefreshing)
			return false;
        if(LawnFusion::IsNativeSourceConveyor308(mBoard))
        {
            const int slot=mApp->mNetManager?mApp->mNetManager->GetActingPlayerSlot():0;
            return (!mApp->NetActive()||(mApp->mNetManager&&!mApp->mNetManager->IsSpectator()))&&
                LawnFusion::CanUseNativeConveyorPacket308(mBoard,mNetId,slot);
        }
		if (mApp->NetActive() && (!mApp->mNetManager || mApp->mNetManager->IsSpectator() ||
			aPacket->owner != mApp->mNetManager->GetActingPlayerSlot()))
			return false;
		return mBoard->CanTakeSunMoney(mBoard->GetSeedPacketCost(*this));
	}
	if (mBoard->mPaused || mApp->mGameScene != GameScenes::SCENE_PLAYING || mPacketType == SeedType::SEED_NONE)
	{
		return false;
	}

	SeedType aUseSeedType = mPacketType;
	if (mPacketType == SeedType::SEED_IMITATER && mImitaterType != SeedType::SEED_NONE)
	{
		aUseSeedType = mImitaterType;
	}

	if (mApp->IsSlotMachineLevel())
	{
		return false;
	}

	if (!mApp->mEasyPlantingCheat)
	{
		if (!mActive)
		{
			return false;
		}

		int aCost = mBoard->GetSeedPacketCost(*this);
		bool isPvPZombiePacket = mBoard->IsPvPMode() && mBoard->mChallenge->IsZombieSeedType(mPacketType);
		if (((isPvPZombiePacket && !mBoard->CanTakeBrains(aCost)) ||
			(!isPvPZombiePacket && !mBoard->CanTakeSunMoney(aCost))) && !mBoard->HasConveyorBeltSeedBank())
		{
			return false;
		}

		if (!isPvPZombiePacket && !mBoard->PlantingRequirementsMet(aUseSeedType))
		{
			return false;
		}
	}

	return true;
}

//0x488590
void SeedPacket::MouseDown(int x, int y, int theClickCount)
{
	if (LawnFusion::GetNativePacketData(this))
	{
		if (theClickCount != 1 || !CanPickUp()) return;
		mBoard->mCursorObject->mType = mPacketType;
		mBoard->mCursorObject->mImitaterType = SEED_NONE;
		mBoard->mCursorObject->mCursorType = CURSOR_TYPE_PLANT_FROM_BANK;
		mBoard->mCursorObject->mSeedBankIndex = mIndex;
		mApp->PlaySample(SOUND_SEEDLIFT);
		mBoard->OnSeedPacketPickedUp(mPacketType);
		return;
	}
	if (mBoard->mPaused || mApp->mGameScene != GameScenes::SCENE_PLAYING || mPacketType == SeedType::SEED_NONE)
	{
		return;
	}

	bool isPvPZombiePacket = mBoard->IsPvPMode() &&
		mBoard->mChallenge->IsZombieSeedType(mPacketType);
	if (mApp->NetActive())
	{
		LawnNet::NetManager* aNetManager = mApp->mNetManager;
		int anActingSlot = aNetManager ? aNetManager->GetActingPlayerSlot() : -1;
		if (!aNetManager || anActingSlot < 0 || anActingSlot >= LawnNet::NET_MAX_PLAYERS ||
			!aNetManager->GetPlayer(anActingSlot).mActive)
		{
			mApp->PlaySample(SOUND_BUZZER);
			return;
		}

		bool isSharedPacket = mNetOwnerSlot == LawnNet::NET_SHARED_OWNER;
		if (!isSharedPacket && mNetOwnerSlot != anActingSlot)
		{
			mApp->PlaySample(SOUND_BUZZER);
			return;
		}

		// Shared ownership never bypasses PvP team boundaries: every zombie card
		// is shared only by the zombie team, while plant cards remain plant-only.
		if (mBoard->IsPvPMode())
		{
			uint8_t aTeam = aNetManager->GetPlayer(anActingSlot).mTeam;
			if ((isPvPZombiePacket && aTeam != LawnNet::NETTEAM_ZOMBIES) ||
				(!isPvPZombiePacket && aTeam != LawnNet::NETTEAM_PLANTS))
			{
				mApp->PlaySample(SOUND_BUZZER);
				return;
			}
		}
	}

	if (mApp->IsSlotMachineLevel())
	{
		if (!mBoard->mAdvice->IsBeingDisplayed())
		{
			mBoard->DisplayAdvice(_S("[ADVICE_SLOT_MACHINE_PULL]"), MessageStyle::MESSAGE_STYLE_HINT_TALL_FAST, AdviceType::ADVICE_NONE);
		}
		mBoard->mChallenge->mSlotMachineRollCount = min(mBoard->mChallenge->mSlotMachineRollCount, 2);
		return;
	}

	SeedType aUseSeedType = mPacketType;
	if (mPacketType == SeedType::SEED_IMITATER && mImitaterType != SeedType::SEED_NONE)
	{
		aUseSeedType = mImitaterType;
	}

	if (!mApp->mEasyPlantingCheat && !isPvPZombiePacket)
	{
		if (!mActive)
		{
			mApp->PlaySample(SOUND_BUZZER);
			if (mApp->IsFirstTimeAdventureMode() && mBoard->mLevel == 1 && mBoard->mHelpDisplayed[(int)AdviceType::ADVICE_CLICK_ON_SUN])
			{
				mBoard->DisplayAdvice(_S("[ADVICE_SEED_REFRESH]"), MessageStyle::MESSAGE_STYLE_TUTORIAL_LEVEL1, AdviceType::ADVICE_SEED_REFRESH);
			}
			return;
		}

		int aCost = mBoard->GetSeedPacketCost(*this);
		if (!mBoard->CanTakeSunMoney(aCost) && !mBoard->HasConveyorBeltSeedBank())
		{
			mApp->PlaySample(SOUND_BUZZER);
			mBoard->mOutOfMoneyCounter = 70;
			if (mApp->IsFirstTimeAdventureMode() && mBoard->mLevel == 1 && mBoard->mHelpDisplayed[(int)AdviceType::ADVICE_CLICK_ON_SUN])
			{
				mBoard->DisplayAdvice(_S("[ADVICE_CANT_AFFORD_PLANT]"), MessageStyle::MESSAGE_STYLE_TUTORIAL_LEVEL1, AdviceType::ADVICE_CANT_AFFORD_PLANT);
			}
			return;
		}

		if (!mBoard->PlantingRequirementsMet(aUseSeedType))
		{
			mApp->PlaySample(SOUND_BUZZER);
			if (aUseSeedType == SeedType::SEED_GATLINGPEA)
			{
				mBoard->DisplayAdvice(_S("[ADVICE_PLANT_NEEDS_REPEATER]"), MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_PLANT_NEEDS_REPEATER);
			}
			else if (aUseSeedType == SeedType::SEED_WINTERMELON)
			{
				mBoard->DisplayAdvice(_S("[ADVICE_PLANT_NEEDS_MELONPULT]"), MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_PLANT_NEEDS_MELONPULT);
			}
			else if (aUseSeedType == SeedType::SEED_TWINSUNFLOWER)
			{
				mBoard->DisplayAdvice(_S("[ADVICE_PLANT_NEEDS_SUNFLOWER]"), MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_PLANT_NEEDS_SUNFLOWER);
			}
			else if (aUseSeedType == SeedType::SEED_SPIKEROCK)
			{
				mBoard->DisplayAdvice(_S("[ADVICE_PLANT_NEEDS_SPIKEWEED]"), MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_PLANT_NEEDS_SPIKEWEED);
			}
			else if (aUseSeedType == SeedType::SEED_COBCANNON)
			{
				mBoard->DisplayAdvice(_S("[ADVICE_PLANT_NEEDS_KERNELPULT]"), MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_PLANT_NEEDS_KERNELPULT);
			}
			else if (aUseSeedType == SeedType::SEED_GOLD_MAGNET)
			{
				mBoard->DisplayAdvice(_S("[ADVICE_PLANT_NEEDS_MAGNETSHROOM]"), MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_PLANT_NEEDS_MAGNETSHROOM);
			}
			else if (aUseSeedType == SeedType::SEED_GLOOMSHROOM)
			{
				mBoard->DisplayAdvice(_S("[ADVICE_PLANT_NEEDS_FUMESHROOM]"), MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_PLANT_NEEDS_FUMESHROOM);
			}
			else if (aUseSeedType == SeedType::SEED_CATTAIL)
			{
				mBoard->DisplayAdvice(_S("[ADVICE_PLANT_NEEDS_LILYPAD]"), MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_PLANT_NEEDS_LILYPAD);
			}
			else
			{
				TOD_ASSERT();
			}

			return;
		}
	}

	// co-op PvP: zombie seed packets are bought with brains
	if (mApp->mGameMode == GameMode::GAMEMODE_COOP_PVP && mBoard->mChallenge->IsZombieSeedType(mPacketType))
	{
		if (!mActive)
		{
			mApp->PlaySample(SOUND_BUZZER);
			return;
		}
		int aBrainCost = mBoard->GetSeedPacketCost(*this);
		if (!mBoard->CanTakeBrains(aBrainCost))
		{
			mApp->PlaySample(SOUND_BUZZER);
			mBoard->DisplayAdvice(_S("Not enough brains!"), MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
			return;
		}
		mBoard->mCursorObject->mType = mPacketType;
		mBoard->mCursorObject->mImitaterType = mImitaterType;
		mBoard->mCursorObject->mCursorType = CursorType::CURSOR_TYPE_PLANT_FROM_BANK;
		mBoard->mCursorObject->mSeedBankIndex = mIndex;
		mApp->PlaySample(SOUND_SEEDLIFT);
		return;
	}

	mBoard->ClearAdvice(AdviceType::ADVICE_CANT_AFFORD_PLANT);
	mBoard->ClearAdvice(AdviceType::ADVICE_PLANT_NEEDS_REPEATER);
	mBoard->ClearAdvice(AdviceType::ADVICE_PLANT_NEEDS_MELONPULT);
	mBoard->ClearAdvice(AdviceType::ADVICE_PLANT_NEEDS_SUNFLOWER);
	mBoard->ClearAdvice(AdviceType::ADVICE_PLANT_NEEDS_KERNELPULT);
	mBoard->ClearAdvice(AdviceType::ADVICE_PLANT_NEEDS_SPIKEWEED);
	mBoard->ClearAdvice(AdviceType::ADVICE_PLANT_NEEDS_MAGNETSHROOM);
	mBoard->ClearAdvice(AdviceType::ADVICE_PLANT_NEEDS_FUMESHROOM);
	mBoard->ClearAdvice(AdviceType::ADVICE_PLANT_NEEDS_LILYPAD);

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST)
	{
		mBoard->mChallenge->BeghouledPacketClicked(this);
	}
	else if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM)
	{
		mBoard->mChallenge->ZombiquariumPacketClicked(this);
	}
	else
	{
		mBoard->mCursorObject->mType = mPacketType;
		mBoard->mCursorObject->mImitaterType = mImitaterType;
		mBoard->mCursorObject->mCursorType = CursorType::CURSOR_TYPE_PLANT_FROM_BANK;
		mBoard->mCursorObject->mSeedBankIndex = mIndex;
		mApp->PlaySample(SOUND_SEEDLIFT);

		mBoard->OnSeedPacketPickedUp(mPacketType);

		Deactivate();
	}
}

//0x488EC0
void SeedPacket::WasPlanted()
{
    // Canonical source consumption belongs to the prepared world transaction.
    if(LawnFusion::IsNativeSourceConveyor308(mBoard))return;
	if (const LawnFusion::NativePacketData* aPacket = LawnFusion::GetNativePacketData(this))
	{
		mTimesUsed++;
		mActive = false;
		mRefreshing = true;
		mRefreshCounter = 0;
		mRefreshTime = max(0, FloatRoundToInt(aPacket->rechargeSeconds * 100.0f));
		return;
	}
	TOD_ASSERT(mPacketType != SeedType::SEED_NONE);

	if (mBoard->HasConveyorBeltSeedBank())
	{
		mBoard->mSeedBank->RemoveSeed(mIndex);
	}
	else if (mApp->IsSlotMachineLevel())
	{
		Deactivate();
	}
	else if (mApp->IsLastStand() && mBoard->mChallenge->mChallengeState != ChallengeState::STATECHALLENGE_LAST_STAND_ONSLAUGHT)
	{
		mTimesUsed++;
		mActive = true;
		FlashIfReady();
	}
	else
	{
		mTimesUsed++;
		mRefreshing = true;
		mRefreshTime = Plant::GetRefreshTime(mPacketType, mImitaterType);
	}
}

//0x488F90
bool SeedPacket::MouseHitTest(int theX, int theY, HitResult* theHitResult)
{
	if (mSlotMachineCountDown > 0 || mPacketType == SeedType::SEED_NONE)
	{
		theHitResult->mObject = nullptr;
		theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_NONE;
		return false;
	}

	const bool aCompactZombie = mBoard->IsPvPMode() && mBoard->mChallenge->IsZombieSeedType(mPacketType);
	const int aHitWidth = aCompactZombie ? 36 : mWidth;
	const int aHitHeight = aCompactZombie ? 51 : mHeight;
	if (theX >= mX + mOffsetX && theX < mX + mOffsetX + aHitWidth && theY >= mY && theY < mY + aHitHeight)
	{
		theHitResult->mObject = this;
		theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_SEEDPACKET;
		return true;
	}

	theHitResult->mObject = nullptr;
	theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_NONE;
	return false;
}

//0x489000
SeedBank::SeedBank()
{
	mWidth = IMAGE_SEEDBANK->GetWidth();
	mHeight = IMAGE_SEEDBANK->GetHeight();

	mNumPackets = 0;
	mConveyorBeltCounter = 0;
	mCutSceneDarken = 255;
}

void SeedBank::SortPacketsForViewer(int theViewerSlot)
{
	if (!mBoard || mNumPackets < 0 || mNumPackets > SEEDBANK_CAPACITY) return;
	struct HeldCursor
	{
		CursorObject* cursor;
		uint16_t packetId;
		int oldIndex;
		int slot;
	};
	std::vector<HeldCursor> cursors;
	for (int i = 0; i < mNumPackets; ++i) mSeedPackets[i].mIndex = i;
	auto remember = [&](CursorObject* cursor, int slot)
	{
		if (!cursor || cursor->mCursorType != CURSOR_TYPE_PLANT_FROM_BANK ||
			std::any_of(cursors.begin(), cursors.end(), [&](const auto& old) { return old.cursor == cursor; })) return;
		const int index = cursor->mSeedBankIndex;
		cursors.push_back({cursor, index >= 0 && index < mNumPackets ? mSeedPackets[index].mNetId : uint16_t(0), index, slot});
	};
	LawnNet::NetManager* net = mApp ? mApp->mNetManager : nullptr;
	remember(mBoard->mCursorObject, net ? net->GetActingPlayerSlot() : 0);
	for (int slot = 0; slot < LawnNet::NET_MAX_PLAYERS; ++slot) remember(mBoard->mNetPlayerCursors[slot], slot);
	std::stable_sort(mSeedPackets, mSeedPackets + mNumPackets, [=](const SeedPacket& a, const SeedPacket& b)
	{
		return LawnNet::NetSeedBankOwnerRank(theViewerSlot, a.mNetOwnerSlot) <
			LawnNet::NetSeedBankOwnerRank(theViewerSlot, b.mNetOwnerSlot);
	});
	for (const auto& held : cursors)
	{
		int index = -1;
		for (int i = 0; i < mNumPackets; ++i)
			if (held.packetId ? mSeedPackets[i].mNetId == held.packetId :
				(held.oldIndex >= 0 && mSeedPackets[i].mIndex == held.oldIndex)) { index = i; break; }
		if (index >= 0) held.cursor->mSeedBankIndex = index;
		else
		{
			CursorObject* previousCursor = mBoard->mCursorObject;
			const int previousSlot = net ? net->GetRawActingPlayerSlot() : -1;
			mBoard->mCursorObject = held.cursor;
			if (net) net->SetActingPlayerSlot(held.slot);
			mBoard->ClearCursor();
			mBoard->mCursorObject = previousCursor;
			if (net) net->SetActingPlayerSlot(previousSlot);
		}
	}
	for (int i = 0; i < mNumPackets; ++i)
	{
		mSeedPackets[i].mIndex = i;
		mSeedPackets[i].mX = mBoard->GetSeedPacketPositionX(i);
		mSeedPackets[i].mY = mBoard->GetSeedPacketPositionY(i);
	}
}

//0x489630
void SeedBank::Draw(Graphics* g)
{
	if (mBoard->mCutScene && mBoard->mCutScene->IsBeforePreloading())
	{
		return;
	}

	if (mApp->mGameScene != GameScenes::SCENE_PLAYING)
	{
		g->mTransX -= mBoard->mX;
		g->mTransY -= mBoard->mY;
	}

	const int aViewerSlot = mApp->mNetManager ? mApp->mNetManager->GetMySlot() : 0;
	const bool aZombieView = mBoard->IsPvPMode() && mApp->mNetManager &&
		mApp->mNetManager->GetMyTeam() == LawnNet::NETTEAM_ZOMBIES;
	if (aZombieView)
	{
		// One compact top row leaves every lawn lane clear.  The opposing team
		// has its own bank, so its cards and sun balance are never drawn here.
		g->SetColor(Color(62, 45, 30));
		g->FillRect(0, 0, 660, 80);
		g->SetColor(Color(166, 121, 66));
		g->DrawRect(0, 0, 659, 79);
		const float aBrainScale = min(52.0f / IMAGE_BRAIN->GetWidth(), 42.0f / IMAGE_BRAIN->GetHeight());
		const float aBrainX = 34.0f - IMAGE_BRAIN->GetWidth() * aBrainScale / 2.0f;
		const float aBrainY = 10.0f + (42.0f - IMAGE_BRAIN->GetHeight() * aBrainScale) / 2.0f;
		TodDrawImageScaledF(g, IMAGE_BRAIN, aBrainX, aBrainY, aBrainScale, aBrainScale);
	}
	else if (mApp->IsSlotMachineLevel())
	{
		g->DrawImage(IMAGE_SUNBANK, 0, 0);
	}
	else if (mBoard->HasConveyorBeltSeedBank())
	{
		g->DrawImage(IMAGE_CONVEYORBELT_BACKDROP, 83, 0);
		g->DrawImageCel(IMAGE_CONVEYORBELT, 90, 63, mConveyorBeltCounter / 4 % 6);

        if(LawnFusion::IsNativeSourceConveyor308(mBoard))
        {const auto& geometry=LawnFusion::kNativeConveyor308Geometry;g->SetClipRect(geometry.clipLeft,0,geometry.clipWidth,BOARD_HEIGHT);}
        else g->SetClipRect(90,0,501,BOARD_HEIGHT);
	}
	else
	{
		int aExtraWidth = mBoard->IsPvPMode() ? 153 : mBoard->GetSeedBankExtraWidth();
		Rect theSrcRect(IMAGE_SEEDBANK->mWidth - aExtraWidth - 12, 0, aExtraWidth + 12, IMAGE_SEEDBANK->mHeight);
		g->DrawImage(IMAGE_SEEDBANK, 0, 0);
		g->DrawImage(IMAGE_SEEDBANK, IMAGE_SEEDBANK->mWidth - 12, 0, theSrcRect);
	}

	for (int i = 0; i < mNumPackets; i++)
	{
		SeedPacket* aSeedPacket = &mSeedPackets[i];
		if (LawnFusion::IsNativeFusionBoard(mBoard) && mApp->mSeedChooserScreen &&
			mApp->mSeedChooserScreen->mNativeFusionChooser && mBoard->mCutScene && mBoard->mCutScene->mSeedChoosing) continue;
		if (!mBoard->IsSeedPacketVisibleToSlot(i, aViewerSlot))
			continue;
		if ((aSeedPacket->mPacketType != SeedType::SEED_NONE || aSeedPacket->IsMysteryPending()) && aSeedPacket->BeginDraw(g))
		{
			g->PushState();
			if (aZombieView)
			{
				g->mScaleX *= 0.72f;
				g->mScaleY *= 0.72f;
			}
			aSeedPacket->Draw(g);
			g->PopState();
			aSeedPacket->EndDraw(g);
		}
	}

	g->ClearClipRect();
	if (mApp->IsSlotMachineLevel() && mY > -IMAGE_SEEDBANK->GetHeight())
	{
		g->DrawImage(IMAGE_SLOTMACHINE_OVERLAY, 189, -2);
	}

	if (!mBoard->HasConveyorBeltSeedBank())
	{
		SexyString aMoneyLabel = StrFormat(_S("%d"), max(aZombieView ? mBoard->mNetPvPBrains : mBoard->mSunMoney, 0));
		Color aMoneyColor = aZombieView ? Color(255, 240, 200) : Color(0, 0, 0);
		if (mBoard->mOutOfMoneyCounter > 0 && mBoard->mOutOfMoneyCounter % 20 < 10)
		{
			aMoneyColor = Color(255, 0, 0);
		}

		TodDrawString(g, aMoneyLabel, 34, 78, FONT_CONTINUUMBOLD14, aMoneyColor, DrawStringJustification::DS_ALIGN_CENTER);
	}

	if (mApp->mGameScene != GameScenes::SCENE_PLAYING)
	{
		g->mTransX += mBoard->mX;
		g->mTransY += mBoard->mY;
	}
}

//0x489970
bool SeedBank::MouseHitTest(int x, int y, HitResult* theHitResult)
{
    if(LawnFusion::IsNativeSourceConveyor308(mBoard))
    {
        const auto& geometry=LawnFusion::kNativeConveyor308Geometry;
        if(x<mX+geometry.clipLeft||x>=mX+geometry.clipLeft+geometry.clipWidth)
        {theHitResult->mObject=nullptr;theHitResult->mObjectType=OBJECT_TYPE_NONE;return false;}
    }
	if (x >= mX && x - mX <= mWidth - 5 && y >= mY && y < mY + mHeight && mNumPackets > 0)
	{
		const int anActingSlot = mApp->mNetManager ? mApp->mNetManager->GetActingPlayerSlot() : 0;
		for (int i = 0; i < mNumPackets; ++i)
		{
			if (mBoard->IsSeedPacketVisibleToSlot(i, anActingSlot) &&
				mSeedPackets[i].MouseHitTest(x - mX, y - mY, theHitResult))
			{
				return true;
			}
		}
	}

	theHitResult->mObject = nullptr;
	theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_NONE;
	return false;
}

//0x489A20
bool SeedBank::ContainsPoint(int theX, int theY)
{
	return theX >= mX && theX < mX + mWidth && theY >= mY && theY < mY + mHeight;
}

//0x489A50
void SeedBank::AddSeed(SeedType theSeedType, bool thePlaceOnLeft)
{
	TOD_ASSERT(mBoard->HasConveyorBeltSeedBank());
	TOD_ASSERT(theSeedType != SeedType::SEED_NONE);

	int aNumSeeds = GetNumSeedsOnConveyorBelt();
	if (aNumSeeds == mNumPackets)
	{
		return;
	}

	SeedPacket* aSeedPacket = &mSeedPackets[aNumSeeds];
	// This is a new logical conveyor card even when it reuses an array slot.
	// The host assigns a fresh stable packet id in the next snapshot.
	aSeedPacket->mNetId = 0;
	aSeedPacket->mNetGhost = false;
	aSeedPacket->mRandomDiscountLevel = 0;
	aSeedPacket->mPacketType = theSeedType;
	aSeedPacket->mImitaterType = SeedType::SEED_NONE;
	aSeedPacket->mRefreshCounter = 0;
	aSeedPacket->mRefreshTime = 0;
	aSeedPacket->mRefreshing = false;
	aSeedPacket->mActive = true;
	aSeedPacket->mOffsetX = 515 - (SEED_PACKET_WIDTH + 1) * aNumSeeds;
	if (thePlaceOnLeft)
	{
		aSeedPacket->mOffsetX = 0;
	}
	if (aNumSeeds > 0)
	{
		SeedPacket* aPrevPacket = &mSeedPackets[aNumSeeds - 1];
		if (aSeedPacket->mOffsetX < aPrevPacket->mOffsetX)
		{
			aSeedPacket->mOffsetX = aPrevPacket->mOffsetX + 40;
		}
	}
    if(LawnFusion::IsNativeSourceConveyor308(mBoard))
    {
        const auto& geometry=LawnFusion::kNativeConveyor308Geometry;
        aSeedPacket->mOffsetX=thePlaceOnLeft?0:geometry.EntryOffset(aNumSeeds);
        if(aNumSeeds>0)aSeedPacket->mOffsetX=max(aSeedPacket->mOffsetX,mSeedPackets[aNumSeeds-1].mOffsetX);
        aSeedPacket->mNetOwnerSlot=LawnNet::NET_SHARED_OWNER;
    }

}

//0x489AC0
void SeedBank::RemoveSeed(int theIndex)
{
	TOD_ASSERT(mBoard->HasConveyorBeltSeedBank());
	TOD_ASSERT(theIndex >= 0 && theIndex < GetNumSeedsOnConveyorBelt());

	int anActingSlot = -1;
	if (mApp->NetActive() && mApp->mNetManager)
	{
		anActingSlot = mApp->mNetManager->GetActingPlayerSlot();
		for (int aSlot = 0; aSlot < LawnNet::NET_MAX_PLAYERS; aSlot++)
		{
			if (aSlot == anActingSlot || !mApp->mNetManager->GetPlayer(aSlot).mActive)
				continue;
			CursorObject* aCursor = mBoard->mNetPlayerCursors[aSlot];
			if (aCursor && aCursor->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_BANK &&
				aCursor->mSeedBankIndex > theIndex && aCursor->mSeedBankIndex < mNumPackets)
			{
				aCursor->mSeedBankIndex--;
			}
		}
	}

	for (int i = theIndex; i < mNumPackets; i++)
	{
		SeedPacket* aSeedPacket = &mSeedPackets[i];
		if (aSeedPacket->mPacketType == SeedType::SEED_NONE)
		{
			break;
		}

		if (i == mNumPackets - 1)
		{
			aSeedPacket->mPacketType = SeedType::SEED_NONE;
			aSeedPacket->mImitaterType = SeedType::SEED_NONE;
			aSeedPacket->mNetId = 0;
			aSeedPacket->mRandomDiscountLevel = 0;
			aSeedPacket->mOffsetX = 0;
		}
		else
		{
			SeedPacket* aNextPacket = &mSeedPackets[i + 1];
			aSeedPacket->mPacketType = aNextPacket->mPacketType;
			aSeedPacket->mImitaterType = aNextPacket->mImitaterType;
			aSeedPacket->mNetOwnerSlot = aNextPacket->mNetOwnerSlot;
			aSeedPacket->mNetId = aNextPacket->mNetId;
			aSeedPacket->mRandomDiscountLevel = aNextPacket->mRandomDiscountLevel;
			aSeedPacket->mOffsetX = aNextPacket->mOffsetX + (LawnFusion::IsNativeSourceConveyor308(mBoard)?LawnFusion::kNativeConveyor308Geometry.step:SEED_PACKET_WIDTH+1);
		}

		aSeedPacket->mRefreshCounter = 0;
		aSeedPacket->mRefreshTime = 0;
		aSeedPacket->mRefreshing = false;
		aSeedPacket->mActive = true;
	}

	// The compaction above resets every shifted packet to active.  Re-apply the
	// reservation for packets currently held by other connected players so two
	// players cannot consume the same conveyor entry after an earlier removal.
	if (mApp->NetActive() && mApp->mNetManager)
	{
		for (int aSlot = 0; aSlot < LawnNet::NET_MAX_PLAYERS; aSlot++)
		{
			if (aSlot == anActingSlot || !mApp->mNetManager->GetPlayer(aSlot).mActive)
				continue;
			CursorObject* aCursor = mBoard->mNetPlayerCursors[aSlot];
			if (!aCursor || aCursor->mCursorType != CursorType::CURSOR_TYPE_PLANT_FROM_BANK ||
				aCursor->mSeedBankIndex < 0 || aCursor->mSeedBankIndex >= mNumPackets)
			{
				continue;
			}
			SeedPacket& aHeldPacket = mSeedPackets[aCursor->mSeedBankIndex];
			if (aHeldPacket.mPacketType != SeedType::SEED_NONE)
				aHeldPacket.Deactivate();
		}
	}
}

//0x489B20
int SeedBank::GetNumSeedsOnConveyorBelt()
{
	for (int i = 0; i < mNumPackets; i++)
	{
		if (mSeedPackets[i].mPacketType == SeedType::SEED_NONE)
		{
			return i;
		}
	}
	return mNumPackets;
}

int SeedBank::CountOfTypeOnConveyorBelt(SeedType theSeedType)
{
	int aCount = 0;
	for (int i = 0; i < mNumPackets; i++)
	{
		if (mSeedPackets[i].mPacketType == theSeedType)
		{
			aCount++;
		}
	}
	return aCount;
}

//0x489B50
void SeedPacket::SetPacketType(SeedType theSeedType, SeedType theImitaterType)
{
	mRandomDiscountLevel = 0;
	mPacketType = theSeedType;
	mImitaterType = theImitaterType;
	mRefreshCounter = 0;
	mRefreshTime = 0;
	mRefreshing = false;
	mActive = true;
	if (theSeedType == SeedType::SEED_NONE) return;

	SeedType aUseSeedType = theSeedType;
	if (theSeedType == SeedType::SEED_IMITATER && theImitaterType != SeedType::SEED_NONE)
	{
		aUseSeedType = theImitaterType;
	}

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED || mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST || 
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM || mApp->IsLastStand() ||
		mApp->IsIZombieLevel() || mApp->IsScaryPotterLevel() || mApp->IsWhackAZombieLevel() || (mApp->IsSurvivalMode() && mBoard->mChallenge->mSurvivalStage > 0))
		return;

	if ((Plant::IsUpgrade(aUseSeedType) && !gLawnApp->IsSurvivalMode()) || Plant::GetRefreshTime(mPacketType, mImitaterType) == 5000)
	{
		mRefreshTime = 3500;
		mRefreshing = true;
		mActive = false;
	}
	else if (Plant::IsUpgrade(aUseSeedType) && gLawnApp->IsSurvivalMode())
	{
		mRefreshTime = 8000;
		mRefreshing = true;
		mActive = false;
	}
	else if (Plant::GetRefreshTime(mPacketType, mImitaterType) == 3000)
	{
		mRefreshTime = 2000;
		mRefreshing = true;
		mActive = false;
	}
}

void SeedPacket::SetMysteryPlaceholder(uint8_t theLevel)
{
	SetPacketType(SeedType::SEED_NONE);
	mRandomDiscountLevel = theLevel >= 1 && theLevel <= 10 ? theLevel : 0;
	mActive = false;
	mSlotMachineCountDown = 0;
	mSlotMachiningNextSeed = SeedType::SEED_NONE;
	mSlotMachiningPosition = 0.0f;
	mTimesUsed = 0;
}

//0x489C70
void SeedBank::UpdateConveyorBelt()
{
	mConveyorBeltCounter++;

	int speed = CONVEYOR_SPEED;

#ifdef _DS_MINIGAMES
	if (mApp->mGameMode == GAMEMODE_CHALLENGE_BOMB_ALL_TOGETHER)
		speed = 0;
#endif

	if (speed != 0 && mConveyorBeltCounter % speed == 0)
	{
		for (int i = 0; i < mNumPackets; i++)
		{
			SeedPacket* aSeedPacket = &mSeedPackets[i];
			if (aSeedPacket->mOffsetX > 0)
			{
				aSeedPacket->mOffsetX = max(aSeedPacket->mOffsetX - 1, 0);
			}
		}

		mBoard->UpdateToolTip();
	}
	else if (speed == 0) {
		for (int i = 0; i < mNumPackets; i++) {
			SeedPacket* aSeedPacket = &mSeedPackets[i];
			aSeedPacket->mOffsetX = 0;
		}
		mBoard->UpdateToolTip();
	}
}

//0x489CD0
void SeedBank::UpdateWidth()
{
	mNumPackets = mBoard->GetNumSeedsInBank();
	mWidth = IMAGE_SEEDBANK->GetWidth() + mBoard->GetSeedBankExtraWidth();
	mHeight = mBoard->IsPvPMode() ? 80 : IMAGE_SEEDBANK->GetHeight();
	for (int i = 0; i < mNumPackets; i++)
	{
		mSeedPackets[i].mX = mBoard->GetSeedPacketPositionX(i);
		mSeedPackets[i].mY = mBoard->GetSeedPacketPositionY(i);
	}
}

//0x489D50
void SeedBank::RefreshAllPackets()
{
	for (int i = 0; i < mNumPackets; i++)
	{
		SeedPacket* aSeedPacket = &mSeedPackets[i];
		if (aSeedPacket->mPacketType == SeedType::SEED_NONE)
		{
			break;
		}

		if (aSeedPacket->mRefreshing)
		{
			aSeedPacket->mRefreshCounter = 0;
			aSeedPacket->mRefreshing = false;
			aSeedPacket->mActive = true;
			aSeedPacket->FlashIfReady();
		}
	}
}
