#include "FusionAdventureLesson346Rules.h"
#include "../ModText.h"
#include "../../LawnApp.h"
#include "FusionNative.h"
#include "FusionNativeAdventure273.h"
#include "FusionCampaign41Geometry.h"
#include "FusionCampaign272Rules.h"
#include "../Board.h"
#include "../Net/NetManager.h"
#include "../../SexyAppFramework/Dialog.h"
#include <cstdlib>
#include <algorithm>
#include <cstring>

namespace
{
// All ordinary campaign components are integrated; full regression is pending.
constexpr bool kSourceAdventurePublicReady273=true;
bool SourceFixture(const LawnApp* app)
{
    const char* value=std::getenv("PVZ_COOP_SMOKE_FUSION_SOURCE273");
    const char* day=std::getenv("PVZ_COOP_SMOKE_FUSION_DAY274");
    const char* pole=std::getenv("PVZ_COOP_SMOKE_FUSION_POLE275");
    const char* lesson4=std::getenv("PVZ_COOP_SMOKE_FUSION_LESSON4_275");
    const char* limbs=std::getenv("PVZ_COOP_SMOKE_FUSION_LIMBS276");
    const char* adventure56=std::getenv("PVZ_COOP_SMOKE_FUSION_ADVENTURE56_277");
    const char* lesson78=std::getenv("PVZ_COOP_SMOKE_FUSION_LESSON78_278");
    return app->CoopSmokeActive()&&app->mCoopSmokeManifest.mScenario==LawnNet::NETSMOKE_SCENARIO_FUSION_VALIDATION&&
        ((value&&std::strcmp(value,"1")==0)||(day&&std::strcmp(day,"1")==0)||(pole&&std::strcmp(pole,"1")==0)||
         (lesson4&&std::strcmp(lesson4,"1")==0)||(limbs&&std::strcmp(limbs,"1")==0)||
         (adventure56&&std::strcmp(adventure56,"1")==0)||(lesson78&&std::strcmp(lesson78,"1")==0));
}
}

bool LawnApp::IsFusionSourceAdventure() const
{
    return GetContentMode()==LawnFusion::ContentMode::Fusion&&mSourceAdventure.enabled&&
        mGameMode==GAMEMODE_ADVENTURE&&!mFusionRuntime;
}

bool LawnApp::StartFusionSourceAdventure(int level,bool disableTutorial,uint8_t sourceMode41)
{
    using namespace LawnFusion;
    if(NetIsClient()||GetContentMode()!=ContentMode::Fusion||mStartingSourceAdventure)return false;
    const auto* stored=mNetManager?mNetManager->mConfig.GetFusionSourceProfile41(sourceMode41):nullptr;
    const auto profile=stored?*stored:DefaultFusionCampaignProfile41(sourceMode41);
    if(!level)level=profile.frontierLevel;
    if((!kSourceAdventurePublicReady273&&!SourceFixture(this))||!NativeSourceCampaignLevelReady41({sourceMode41,uint16_t(level)},profile.cycle)||
        !CanEnterFusionAdventureLevel273(profile,level,sourceMode41))
    {
        if(!mGameSelector&&!mBoard)ShowGameSelector();
        DoDialog(DIALOG_INFO,true,_S("Fusion"),LawnModText::Text("fusion.level_unavailable"),_S("[OK_LABEL]"),Sexy::Dialog::BUTTONS_FOOTER);
        return false;
    }
    FusionAdventureSession273 session;session.enabled=true;session.sourceMode41=sourceMode41;session.profile=profile;
    session.coopDifficulty=uint8_t(mNetManager?std::clamp(mNetManager->GetDifficulty(),1,10):1);
    FusionSourceNativeProjection272 projection;int waves=0;
    if(!BeginFusionAdventureRun273(profile,level,disableTutorial,session.run,sourceMode41))return false;
    if(sourceMode41==0){if(!TryProjectFusionSourceAdventure272(level,projection))return false;}
    else {
        const auto*d=FindFusionCampaign41({sourceMode41,uint16_t(level)});FusionCampaign41Geometry geometry;
        if(!d||!TryFusionCampaign41Geometry(*d,geometry))return false;
        constexpr int layout[]={1,11,21,31,41};projection={layout[geometry.background],geometry.background}; // Native geometry only; source identity stays in boot.
    }
    if(!TryGetFusionCampaign41Waves({sourceMode41,uint16_t(level)},int(session.run.cycle),session.coopDifficulty,waves))return false;
    if(IsFusionSourceAdventure()&&mSourceAdventure.sourceMode41==sourceMode41)session.sourceDifficulty=FusionAdventureRuntimeDifficulty346(mSourceAdventure);
    session.sourceStarMission41=FreshSourceStarMission41(sourceMode41,uint16_t(level));
    session.maximumWaves=uint16_t(waves);session.countdown=15;
    if(!FusionAdventureSessionValid273(session))return false;
    KillGameSelector();
    NetCloseTransientScreens();
    mSourceAdventure=session;mStartingSourceAdventure=true;
    PreNewGame(GAMEMODE_ADVENTURE,false,projection.layoutLevel);
    mStartingSourceAdventure=false;
    const auto* context=GetNativeContext(mBoard);
    const bool started=context&&context->adventure.enabled&&context->adventure.run.level==level;
    if(!started)mSourceAdventure={};
    return started;
}

void LawnApp::ProcessFusionSourceAdventureTransition()
{
    using namespace LawnFusion;
    if(NetIsClient()||mUpdateAppDepth>1||!mBoard||mGameScene!=SCENE_PLAYING)return;
    auto* context=GetNativeContext(mBoard);
    if(!context||!context->adventure.enabled||!context->adventure.run.transitionReady)return;
    FusionAdventureTransition273 transition;
    if(!TakeFusionAdventureTransition273(context->adventure.profile,context->adventure.run,transition,context->adventure.sourceMode41))return;
    LawnNet::NetTrace("Fusion source Adventure273 transition old=%u next=%u cycle=%u replay=%d",
        context->adventure.run.level,transition.nextLevel,transition.nextCycle,transition.returnToSelector?1:0);
    if(transition.returnToSelector||!NativeSourceCampaignLevelReady41({context->adventure.sourceMode41,transition.nextLevel},transition.nextCycle))
    {
        DoBackToMain();return;
    }
    StartFusionSourceAdventure(transition.nextLevel,false,context->adventure.sourceMode41);
}
