#include "FusionAdventureLesson346Rules.h"
#include "../ModText.h"
#include "../../LawnApp.h"
#include "FusionNative.h"
#include "FusionNativeAdventure273.h"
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

bool LawnApp::StartFusionSourceAdventure(int level,bool disableTutorial)
{
    using namespace LawnFusion;
    if(NetIsClient()||GetContentMode()!=ContentMode::Fusion||mStartingSourceAdventure)return false;
    const auto profile=mNetManager?mNetManager->mConfig.mFusionSourceProfile:FusionAdventureProfile273{};
    if(!level)level=profile.frontierLevel;
    if((!kSourceAdventurePublicReady273&&!SourceFixture(this))||!NativeSourceAdventureLevelReady273(level,profile.cycle)||
        !CanEnterFusionAdventureLevel273(profile,level))
    {
        if(!mGameSelector&&!mBoard)ShowGameSelector();
        DoDialog(DIALOG_INFO,true,_S("Fusion"),LawnModText::Text("fusion.level_unavailable"),_S("[OK_LABEL]"),Sexy::Dialog::BUTTONS_FOOTER);
        return false;
    }
    FusionAdventureSession273 session;session.enabled=true;session.profile=profile;
    session.coopDifficulty=uint8_t(mNetManager?std::clamp(mNetManager->GetDifficulty(),1,10):1);
    FusionSourceNativeProjection272 projection;int waves=0;
    if(!BeginFusionAdventureRun273(profile,level,disableTutorial,session.run)||
        !TryProjectFusionSourceAdventure272(level,projection)||
        !TryGetFusionCoopAdventureWaves272(level,int(session.run.cycle),session.coopDifficulty,waves))return false;
    if(IsFusionSourceAdventure())session.sourceDifficulty=FusionAdventureRuntimeDifficulty346(mSourceAdventure);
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
    if(!TakeFusionAdventureTransition273(context->adventure.profile,context->adventure.run,transition))return;
    LawnNet::NetTrace("Fusion source Adventure273 transition old=%u next=%u cycle=%u replay=%d",
        context->adventure.run.level,transition.nextLevel,transition.nextCycle,transition.returnToSelector?1:0);
    if(transition.returnToSelector||!NativeSourceAdventureLevelReady273(transition.nextLevel,transition.nextCycle))
    {
        DoBackToMain();return;
    }
    StartFusionSourceAdventure(transition.nextLevel,false);
}
