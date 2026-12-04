#include "../Net/NetPresentation.h"
#include "FusionNativeProjection313.h"
#include "FusionNativeUltimateSnow22841.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativeVisual.h"
#include "FusionNativeSolarLunar41.h"
#include "FusionAdventureLesson346Rules.h"
#include "../ModText.h"
#include "FusionNativeAdventure273.h"
#include "FusionCampaign41Geometry.h"
#include "FusionNativeCampaignRewards41.h"
#include "FusionStarMissionPlantFacts41.h"
#include "../Plant.h"
#include "FusionNativeProducer.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionSourceSetPlantMix41Data.h"
#include "FusionNativeZombies.h"
#include "FusionNativeBase41Bridge.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../Widget/NetUi.h"
#include "FusionNative.h"
#include "FusionNativeSnowMap41.h"
#include "FusionSourceSeedRain43Data.h"
#include "FusionNativePlacement.h"
#include "FusionNativeReactive41.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativePlantwalker41.h"
#include "FusionNativeLostMachine41.h"
#include "FusionNativeFrozenPlant41.h"
#include "FusionNativeCardCost41.h"
#include "FusionNativeRoof350.h"
#include "FusionNativeConveyor308.h"
#include "FusionNativeAdventureScheduler273.h"
#include "FusionNativeAdventureProgress273.h"
#include "FusionNativeZombieVisual.h"
#include "FusionCampaign272Rules.h"
#include "FusionCampaign342Rules.h"
#include "FusionNativeSourceClock313.h"
#include "FusionWire.h"
#include "../Board.h"
#include "../Zombie.h"
#include "../Coin.h"
#include "../GridItem.h"
#include "FusionNativeGraveItem41.h"
#include "FusionNativeHammer19_41.h"
#include "FusionMiasmaCollision41.h"
#include "FusionNativeSummonPlants269.h"
#include "FusionNativePoison.h"
#include "FusionNativeCold.h"
#include "FusionNativeFire.h"
#include "FusionNativeUltimateSword24441.h"
#include "../CursorObject.h"
#include "../../Sexy.TodLib/Reanimator.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeSourceLifecycle313.h"
#include "../SeedPacket.h"
#include "../MessageWidget.h"
#include "../Net/NetCommon.h"
#include "../Net/NetManager.h"
#include "../../LawnApp.h"
#include "../../Resources.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include <cmath>
#include <limits>
#include <utility>

namespace LawnFusion
{
namespace
{
using Result=FusionAdventureScheduler273Result;
bool Current(const Board* b)
{return b&&b->mApp&&b->mApp->mBoard==b&&IsNativeFusionBoard(b)&&!GetNativeContext(b)->adventureTeardown;}
bool Playing(const Board* b)
{return Current(b)&&b->mApp->mGameScene==SCENE_PLAYING&&!b->mPaused&&!b->mApp->GetDialogCount();}
bool RandomOwner(const Board* b)
{return Current(b)&&!b->mApp->NetIsClient();}
FusionAdventureScheduler273Random BoardRandom(Board* b)
{return {b,BoardRandomInteger,BoardRandomReal};}
void Failed(Board* b,const char* reason)
{
    auto* c=GetNativeContext(b);if(!c||c->adventure.schedulerFailed)return;
    c->adventure.schedulerFailed=true;c->adventureScheduler.failed=true;
    LawnNet::NetTrace("Fusion source Adventure273 stopped level=%u wave=%u reason=%s",
        c->adventure.run.level,c->adventure.wave,reason);
    b->DisplayAdvice(LawnModText::Text("fusion.restart_error"),
        MESSAGE_STYLE_HINT_STAY,ADVICE_NONE);
}
void View(Board* b)
{
    auto* c=GetNativeContext(b);auto& view=c->adventure;const auto& scheduler=c->adventureScheduler;
    view.wave=uint16_t(scheduler.wave);view.maximumWaves=uint16_t(scheduler.maximumWaves);
    view.countdown=scheduler.countdown;view.hugeElapsed=scheduler.hugeElapsed;
    view.hugeWarning=scheduler.hugeWarning;view.schedulerFailed|=scheduler.failed;
    b->mCurrentWave=scheduler.wave;b->mNumWaves=scheduler.maximumWaves;
    b->mZombieCountDown=int(std::ceil(double(scheduler.countdown)*100.0));
}
void Banners(Board* b,const FusionAdventureScheduler273Events& events)
{
    if(events.hugeWarning)
    {
        b->mApp->PlaySample(Sexy::SOUND_HUGE_WAVE);
        b->DisplayAdvice(LawnModText::Text("fusion.huge_wave"),MESSAGE_STYLE_HUGE_WAVE,ADVICE_NONE);
        if(b->mAdvice)b->mAdvice->mDuration=400;
    }
    if(events.firstWave)b->mApp->PlaySample(Sexy::SOUND_AWOOGA);
    if(events.finalWave)
    {
        b->mApp->PlaySample(Sexy::SOUND_FINALWAVE);
        b->DisplayAdvice(LawnModText::Text("fusion.final_wave"),MESSAGE_STYLE_HUGE_WAVE,ADVICE_NONE);
        if(b->mAdvice)b->mAdvice->mDuration=400;
    }
}
}
int BoardRandomInteger(void* owner,int minimum,int maximum)
{
    auto* b=static_cast<Board*>(owner);
    if(!RandomOwner(b)||maximum<=minimum)return maximum;
    return RandRangeInt(minimum,maximum-1);
}
float BoardRandomReal(void* owner,float minimum,float maximum)
{
    auto* b=static_cast<Board*>(owner);
    if(!RandomOwner(b))return (std::numeric_limits<float>::quiet_NaN)();
    return RandRangeFloat(minimum,maximum);
}
bool IsNativeSourceAdventure273(const Board* board)
{const auto* c=GetNativeContext(board);return Current(board)&&c&&c->adventure.enabled;}
bool IsNativeSourceAdventureGrassWorld281(const Board* b)
{
    const auto* c=GetNativeContext(b);
    const auto* source=c?FindFusionCampaign41({c->adventure.sourceMode41,c->adventure.run.level}):nullptr;
    if(!Current(b)||!c||!c->adventure.enabled||!b->mApp->IsFusionSourceAdventure()||
        !c->epoch||c->epoch!=b->mApp->mNativeFusionEpoch||
        !source||(source->scene!=0&&source->scene!=1)||source->rows!=5||source->columns!=10||
        int(b->mBackground)!=source->scene||b->GetColumnCount()!=10||GetNativeFusionRowCount(b)!=5||
        !IsNativeSourceWorld313(b))return false;
    for(int row=0;row<5;++row)
    {
        if(b->mPlantRow[row]!=PLANTROW_NORMAL)return false;
        for(int col=0;col<10;++col)if(b->GetGridSquareTypeAt(col,row)!=GRIDSQUARE_GRASS)return false;
    }
    return true;
}
bool IsNativeSourceAdventureWorld342(const Board* b)
{
    const auto* c=GetNativeContext(b);
    const auto* source=c?FindFusionCampaign41({c->adventure.sourceMode41,c->adventure.run.level}):nullptr;
    FusionCampaign41Geometry geometry;
    return IsNativeSourceAdventure273(b)&&b->mApp->IsFusionSourceAdventure()&&source&&TryFusionCampaign41Geometry(*source,geometry)&&
        IsNativeSourceWorld313(b)&&int(b->mBackground)==geometry.background&&
        GetNativeFusionRowCount(b)==source->rows&&b->GetColumnCount()==source->columns;
}
#include "FusionNativeIndestructible45_41.inc"
#include "FusionNativeStarMission41.inc"
#include "FusionNativeSnowMap41.inc"
#include "FusionNativeNpcCards22_41.inc"
#include "FusionNativeGraveItem41.inc"
#include "FusionNativeHammer19_41.inc"
#include "FusionNativeCampaignRewards41.inc"
bool QueryNativeSourceCampaignSettings41(const Board*b,FusionCampaign41Settings&out)
{
 const auto*c=GetNativeContext(b);
 return b&&b->mApp&&b->mApp->mBoard==b&&c&&c->adventure.enabled&&!c->adventureTeardown&&
  c->sourceCampaign41Enabled&&c->sourceCampaign41Key==FusionCampaign41Key{c->adventure.sourceMode41,c->adventure.run.level}&&
  FusionCampaign41InitialSettings(c->sourceCampaign41Key,out);
}
bool NativeSourceCampaignFastGlove41(const Board*b)
{
 FusionCampaign41Settings settings;const auto*c=GetNativeContext(b);
 // SnowSub1Strategy.SetupBoard846670 -> GetNormalBuff1000. The ordinary
 // GetNormalBuff branch only records this normal buff; GetGloveCD884880
 // tests that exact value through TravelAdvanced and returns zero.
 return NativeSourceIndestructible45Rest41(b)||(c&&c->sourceCampaign41Key==FusionCampaign41Key{10,67}&&QueryNativeSourceCampaignSettings41(b,settings));
}
void ApplyNativeSourceCampaignSunMultiplier41(Board*b,int&value)
{
 FusionCampaign41Settings settings;
 // Board.GetSun478BF0 uses actual lessSun before its signed conversion.
 // Empty native talent/ordinary Travel profiles add no other multiplier.
 if(b&&b->mApp&&!b->mApp->NetIsClient()&&NativeSourceDamage41WorldSupported(b)&&
    QueryNativeSourceCampaignSettings41(b,settings)&&FusionCampaign41HasTag(settings,FusionCampaign41Field::lessSun))value=int(float(value)*.5f);
}
bool InitializeNativeSourceAdventure273(Board* b,const FusionAdventureSession273& boot,std::string* error)
{
    if(error)error->clear();
    FusionCampaign342Plan plan;
    const FusionCampaign41Key key{boot.sourceMode41,boot.run.level};
    const auto* level=boot.sourceMode41==0?FindFusionSourceAdventure272(boot.run.level):nullptr;
    const auto* descriptor=FindFusionCampaign41(key);auto* c=GetNativeContext(b);
    FusionCampaign41Settings settings;
    if(!Current(b)||!c||!boot.enabled||!FusionAdventureSessionValid273(boot)||!descriptor||!FusionCampaign41InitialSettings(key,settings)||
        !NativeSourceCampaignLevelReady41(key,boot.run.cycle,error,boot.coopDifficulty)||
        !BuildFusionCampaign41SpawnPlan(key,boot.run.cycle,plan,error,boot.coopDifficulty))
    {if(error)*error="Source Adventure boot is invalid or outside supported scene/controller capabilities.";return false;}
    const bool host=!b->mApp->NetIsClient();
    if(host&&(boot.wave||boot.run.over||boot.run.rewardCollected||boot.schedulerFailed||
        b->mZombies.mSize||b->mPlants.mSize))
    {if(error)*error="Source Adventure host initialization requires a fresh empty Board/run.";return false;}
    if(host&&c->adventureScheduler.initialized)
    {if(error)*error="Source Adventure scheduler is already initialized; duplicate boot refused.";return false;}
    if(c->adventure.enabled)
    {
        LawnNet::NetBuffer existing,incoming;
        if(c->epoch!=b->mApp->mNativeFusionEpoch||
            !EncodeFusionAdventureSession273(c->adventure,existing)||!EncodeFusionAdventureSession273(boot,incoming)||
            existing.mData!=incoming.mData)
        {if(error)*error="Source Adventure preinstalled boot/profile/epoch differs from the requested run.";return false;}
    }
    FusionCampaign41Geometry geometry;
    if(!TryFusionCampaign41Geometry(*descriptor,geometry)||!ConfigureNativeFusionBackground(b,geometry.background))
    {if(error)*error="Source Adventure native background configuration failed.";return false;}
    // ConfigureNativeFusionBackground deliberately no-ops for an equal scene;
    // stock Adventure1 may still have a one-row lawn, so always set full rows.
    for(int row=0;row<MAX_GRID_SIZE_Y;++row)
    {
        const bool water=(plan.waterRows&(1<<row))!=0;
        b->mPlantRow[row]=row<descriptor->rows?(water?PLANTROW_POOL:PLANTROW_NORMAL):PLANTROW_DIRT;
        for(int col=0;col<b->GetColumnCount();++col)
            b->GetGridSquareTypeAt(col,row)=row<descriptor->rows?(water?GRIDSQUARE_POOL:GRIDSQUARE_GRASS):GRIDSQUARE_NONE;
    }
    if(!IsNativeSourceAdventureWorld342(b))
    {if(error)*error="Source Adventure requires its exact imported scene/row/grid world without foreign initializers.";return false;}
    if(host&&level&&level->roofPreplantColumns&&!PreflightNativeRoofPreplants350(b,*level,error))return false;
    FusionAdventureScheduler273State scheduler;
    if(host&&level&&boot.run.cycle==1&&(level->tutorialId==7||level->tutorialId==8||level->tutorialId==10||level->tutorialId==13||level->tutorialId==15||FusionAdventureLesson346Supported(boot.run.level))&&
        !PreflightNativeFusionAdventureLesson278(b,boot.run.level,error))return false;
    if(host&&InitializeNativeAdventureScheduler273(b,scheduler,boot.run.level,int(boot.run.cycle),
        boot.sourceDifficulty,BoardRandom(b),error,boot.coopDifficulty,boot.sourceMode41)!=Result::Okay)return false;
    if(host&&level&&level->roofPreplantColumns&&!InitializeNativeRoofPreplants350(b,*level,error))return false;
    c->adventure=boot;c->adventureScheduler=std::move(scheduler);c->adventureTick=-1;
    c->adventureEnemies.clear();c->adventureEnemyCount=0;c->adventureSkySunTicks=750;
    c->validation=false;c->money=settings.money;c->level=boot.run.level;
    b->mLevel=boot.run.level;b->mSunMoney=settings.sun;
    b->mTutorialState=TUTORIAL_OFF;b->mTutorialTimer=0;b->mSodPosition=1000;
    b->mNumWaves=boot.maximumWaves;b->mCurrentWave=boot.wave;
    b->mZombieCountDownStart=int(settings.firstWave*100);b->mZombieCountDown=b->mZombieCountDownStart;b->mHugeWaveCountDown=0;
    b->mSunCountDown=750;b->mNumSunsFallen=0;
    auto*rewardApp=b->mApp;const auto rewardSerial=GetNativeContextLifetimeSerial41(b);
    if(host&&!ApplyNativeSourceCampaignBoardStart41(b,error))return false;
    if(rewardApp->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=rewardSerial)return true;
    if(host&&!InitializeNativeSourceNightGraves41(b,error))return false;
    if(rewardApp->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=rewardSerial)return true;
    if(host)View(b);
    LawnNet::NetTrace("Fusion source Adventure273 initialized role=%s level=%u cycle=%u sourceDifficulty=%u rows=%u columns=10 sun=%d money=%d waves=%u classicProgressUsed=0",
        host?"host":"client",boot.run.level,boot.run.cycle,boot.sourceDifficulty,descriptor->rows,b->mSunMoney,c->money,c->adventure.maximumWaves);
    return true;
}
bool UpdateNativeSourceAdventure273(Board* b)
{
    if(!IsNativeSourceAdventure273(b))return false;
    auto* c=GetNativeContext(b);auto& view=c->adventure;
    if(b->mApp->NetIsClient())
    {PresentNativeFusionAdventureTutorial273(b,view.run);return true;}
    if(!Playing(b)||view.schedulerFailed||c->adventureTick==b->mMainCounter)return true;
    auto*rewardApp=b->mApp;const auto rewardSerial=GetNativeContextLifetimeSerial41(b);
    const bool rewardOkay=ApplyNativeSourceCampaignGameStart41(b);
    if(rewardApp->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=rewardSerial)return true;
    if(!rewardOkay){Failed(b,"source campaign OnGameStart rewards unavailable");return true;}
    c=GetNativeContext(b);if(!c)return true;
    c->adventureTick=b->mMainCounter;
    if(!FusionAdventureSessionValid273(view))
    {Failed(b,"invalid authoritative source session");return true;}
    const auto snowEpoch=c->epoch;
    if(!StepNativeSourceSnowMap41(b)){Failed(b,"source SnowMap/registered-LevelData receiver unavailable");return true;}
    if(rewardApp->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=rewardSerial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=snowEpoch)return true;
    c=GetNativeContext(b);if(!c)return true;
    if(!StepNativeSourceNightGraves41(b)){Failed(b,"Source Grave rise/factory unavailable");return true;}
    if(rewardApp->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=rewardSerial)return true;
    c=GetNativeContext(b);if(!c)return true;
    if(!StepIndestructible45_41(b)){Failed(b,"Source45 genuine freeSet Sun reward unavailable");return true;}
    if(rewardApp->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=rewardSerial)return true;
    c=GetNativeContext(b);if(!c)return true;
    StepNpcCards22_41(b);
    UpdateSourceStarMission41(b,false);
    if(view.run.over)
    {UpdateNativeFusionAdventureReward273(b,view.run);return true;}
    FusionAdventureTutorialEffects273 tutorial;
    // A full mission-card pool retries its tutorial stage. Wave cache still
    // updates, but the active source tutorial keeps normal spawning paused.
    if(view.sourceMode41==0)UpdateNativeFusionAdventureTutorial273(b,view.run,tutorial);
    if(tutorial.completed&&!FusionAdventureScheduler273TutorOver(c->adventureScheduler))
    {Failed(b,"source TutorOver could not set the five-second wave countdown");return true;}
    FusionAdventureScheduler273Input input;input.host=true;input.deltaSeconds=.01f;
    input.tutorial=view.run.tutorial.active;input.iceDoom=c->sourceIceDoomFreezeTime41>0;
    if(NativeSourceIndestructible45World41(b))input.allowSummon=view.sourceIndestructible45Phase41==SourceIndestructible45Running41;
    // IceDoom is read before the shared Board tick decrements its source clock.
    FusionAdventureScheduler273Events events;std::string error;
    const auto status=UpdateNativeAdventureScheduler273(b,c->adventureScheduler,input,BoardRandom(b),events,&error);
    if(status!=Result::Okay)
    {Failed(b,error.empty()?"host scheduler rejected the source tick":error.c_str());return true;}
    if(NativeSourceIndestructible45World41(b)&&events.spawnedWave>0&&events.spawnedWave%10==0&&events.spawnedWave<c->adventureScheduler.maximumWaves)
        view.sourceIndestructible45Phase41=SourceIndestructible45Wait41;
    View(b);Banners(b,events);
    return true;
}
bool UpdateNativeSourceAdventureSun273(Board* b)
{
    if(!IsNativeSourceAdventure273(b))return false;
    auto* c=GetNativeContext(b);
    if(b->mApp->NetIsClient()||!Playing(b)||c->adventure.run.over||c->adventure.schedulerFailed)return true;
    const auto* source=FindFusionCampaign41({c->adventure.sourceMode41,c->adventure.run.level});
    // Source LevelUpdate1803189F0 requires !isNight/!isConvey and fallSun.
    // This ordinary world excludes Tower/Indestructible/SeedRain controllers;
    // they must provide their own source policy before native admission.
    if(source&&c->sourceCampaign41Key==FusionCampaign41Key{10,43}){
     if(--c->adventureSkySunTicks>=0)return true;
     // Board.ctor starts the SAME falling-sun clock at7.5s. SeedRainUpdate
     // resets6s: X draw, actual DroppedCard.Awake minY/velocity draws,
     // then uniform unfiltered full pool. Its15s lifetime is the existing Coin age.
     for(auto kind:sourceSeedRain43Pool)if(!FusionUsesSource41Plant(kind)||!CanCreateNativeDroppedCard269(b,kind,0)){Failed(b,"Source43 full seed pool unavailable before RNG");return true;}
     const float x=float(BoardRandomInteger(b,-3,5)),minY=BoardRandomReal(b,-4,4);
     const float vx=BoardRandomReal(b,-2,2),vy=BoardRandomReal(b,2,3);
     const auto kind=sourceSeedRain43Pool[BoardRandomInteger(b,0,int(std::size(sourceSeedRain43Pool)))];
     if(!CreateNativeSourceSeedRainCard43_41(b,kind,x,minY,vx,vy)){Failed(b,"Actual Source43 dropped card birth failed");return true;}
     c->adventureSkySunTicks=600;b->mSunCountDown=600;return true;
    }
    if(!source||!IsNativeSourceAdventureWorld342(b)||source->scene==1||source->scene==3||source->scene==40||GetNativeBankPolicy308(b)==FusionBankPolicy::SourceConveyor)return true;
    const int before=c->adventureSkySunTicks;
    const int step=NativeSourceSolarLunarPresent41(b,false)?10:1; // Actual4.1 SunUpdate484DC0 subtracts dt, plus9*dt with Solar.
    if(before>0)c->adventureSkySunTicks-=step;
    b->mSunCountDown=(std::max)(0,c->adventureSkySunTicks);
    if(before>0&&c->adventureSkySunTicks>=0)return true;
    c->adventureSkySunTicks=0; // Existing native capacity refusal keeps a due clock, without a new timer.
    if(b->mCoins.mSize>=b->mCoins.mMaxSize)return true;
    // Board.SunUpdate0x180324340 selects RandomRangeInt(3,9). Item0's
    // CoinSun.Start0x180440E40 confirms value25; reset0x40f00000 is7.5s.
    const int column=BoardRandomInteger(b,3,9);
    auto* sun=b->AddCoin(b->GetCellCenterX(column,0)-20,60,COIN_SUN,COIN_MOTION_FROM_SKY,SEED_NONE,25);
    if(!sun){Failed(b,"native sky Sun allocation failed");return true;}
    ++b->mNumSunsFallen;c->adventureSkySunTicks=750;b->mSunCountDown=750;
    LawnNet::NetTrace("Fusion source Adventure273 skySun coin=%u value=25 column=%d nextTicks=750 tick=%d",
        sun->mNetId,column,b->mMainCounter);
    return true;
}
bool RegisterNativeSourceAdventureEnemy273(Zombie* z)
{
    if(!z||!IsNativeSourceAdventure273(z->mBoard)||z->mApp->NetIsClient()||z->mNetGhost||z->mMindControlled)return false;
    auto* c=GetNativeContext(z->mBoard);const auto* source=GetNativeSourceZombieData(z);
    const uint32_t generation=z->mBoard->mZombies.DataArrayGetID(z);
    if(!source||!generation||source->instanceToken!=generation||!z->mNetId)return false;
    if(!c->adventureEnemies.insert(generation).second)return false;
    ++c->adventureEnemyCount;
    LawnNet::NetTrace("Fusion source Adventure273 enemy birth id=%u token=%u kind=%u enemies=%d",
        z->mNetId,generation,source->kind,c->adventureEnemyCount);
    return true;
}
bool RetireNativeSourceAdventureEnemy273(Zombie* z)
{
    if(!z||!IsNativeSourceAdventure273(z->mBoard)||z->mApp->NetIsClient()||z->mNetGhost||z->mMindControlled)return false;
    auto* b=z->mBoard;auto* c=GetNativeContext(b);
    const uint32_t generation=b->mZombies.DataArrayGetID(z);
    if(!generation||!c->adventureEnemies.erase(generation))return false;
    // Source Zombie.Die0x180381A20 decrements once on first status1, before
    // DropItem/TryDropAward, and clamps the source enemy count at zero.
    if(c->adventureEnemyCount>0)--c->adventureEnemyCount;
    LawnNet::NetTrace("Fusion source Adventure273 enemy death id=%u token=%u enemies=%d wave=%u/%u",
        z->mNetId,generation,c->adventureEnemyCount,c->adventure.wave,c->adventure.maximumWaves);
    if(c->adventure.schedulerFailed||c->adventure.run.over||c->adventure.run.tutorial.active||
        c->adventureEnemyCount>0||c->adventure.wave<c->adventure.maximumWaves)return true;
    float rootX=0,rootY=0;
    if(!GetNativeSourceZombie269NodePoint(z,"",rootX,rootY))
    {Failed(b,"source enemy death root must be captured before native body cleanup");return true;}
    NativeFusionAdventureEnemyDied273(b,c->adventure.run,c->adventure.wave,c->adventure.maximumWaves,
        c->adventureEnemyCount,false,rootX,rootY);
    if(c->adventure.run.over)UpdateSourceStarMission41(b,true);
    return true;
}
bool HandleNativeSourceAdventureRewardCommand273(Board* b,int slot,const FusionCommand& command)
{
    if(!IsNativeSourceAdventure273(b)||b->mApp->NetIsClient()||!Playing(b))return false;
    auto* c=GetNativeContext(b);auto& session=c->adventure;
    if(c->selection.State().phase!=FusionBankPhase::Playing||!session.run.over||session.run.rewardCollected||
        command.sourceId!=session.run.trophyNetId||command.sourceToken!=session.run.trophyToken)return false;
    Coin* coin=nullptr;
    while(b->mCoins.IterateNext(coin))
    {
        if(coin->mNetId!=command.sourceId||b->mCoins.DataArrayGetID(coin)!=command.sourceToken)continue;
        bool committed=false;
        if(!CollectNativeFusionAdventureTrophy273(coin,slot,session.profile,session.run,committed)||!committed)return false;
        if(session.sourceMode41==10&&SourceStarMission41HasTarget(session.run.level))SetSourceStarMissionResult41(session.profile.sourceStarMissionResults41,session.run.level,session.sourceStarMission41.result);
        if(auto* net=b->mApp->mNetManager)
        {
            if(auto*p=net->mConfig.GetFusionSourceProfile41(session.sourceMode41))*p=session.profile;
            if(!LawnNet::NetSaveConfig(net->mConfig))
                LawnNet::NetTrace("Fusion source Adventure273 profile save failed after trophy click");
        }
        b->mLastSnapshotTick=0;return true;
    }
    return false;
}
bool HandleNativeSourceAdventurePointer273(Board* b,int button,int x,int y)
{
    if(!IsNativeSourceAdventure273(b)||!button||!Playing(b)||b->mTimeStopCounter>0)return false;
    if(HandleNativeSourceNextWave45Pointer41(b,button,x,y))return true;
    if(HandleNativeSourceNpcCardPointer22_41(b,button,x,y))return true;
    if(HandleNativeSourceHammer19Pointer41(b,button,x,y))return true;
    if(button<=0)return false;
    const auto&session=GetNativeContext(b)->adventure;const auto&run=session.run;
    if(session.sourceMode41==10&&FindSourceStarSubmit41(run.level)&&!session.sourceStarMission41.complete&&!session.sourceStarMission41.end&&
        StarMissionSubmitRect41(b).Contains(x,y)){
        FusionCommand command;command.action=FusionCommandKind::SourceMissionSubmit41;b->mApp->SubmitNativeFusionCommand(command);return true;
    }
    if(!run.over||!run.trophyNetId)return false;
    Coin* coin=nullptr;
    while(b->mCoins.IterateNext(coin))
    {
        if(!IsNativeFusionAdventureTrophy273(coin,run))continue;
        HitResult hit;
        if(!coin->MouseHitTest(x,y,&hit))continue;
        if(!run.rewardCollected)
        {
            FusionCommand command;command.action=FusionCommandKind::AdventureRewardCollect;
            command.sourceId=run.trophyNetId;command.sourceToken=run.trophyToken;
            b->mApp->SubmitNativeFusionCommand(command);
        }
        return true;
    }
    return false;
}
}
