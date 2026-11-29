#include "NetFusionSnow41Smoke.h"
#include "../../LawnApp.h"
#include "NetManager.h"
#include "NetSeedChooserSmoke.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../Cutscene.h"
#include "../Widget/SeedChooserScreen.h"
#include "../Widget/GameButton.h"
#include "../Widget/AlmanacDialog.h"
#include "../Fusion/FusionNative.h"
#include "../Fusion/FusionNativeVisual.h"
#include "../Fusion/FusionNativeZombies.h"
#include "../Fusion/FusionNativeZombieVisual.h"
#include "../Fusion/FusionPortraitCache.h"
#include "../../SexyAppFramework/MemoryImage.h"
#include "../../SexyAppFramework/Graphics.h"
#include "../../SexyAppFramework/ScrollbarWidget.h"
#include <array>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <string>

namespace
{
using namespace LawnFusion;
using LawnNet::NetTrace;
constexpr std::array<uint16_t,3> kinds={55,84,85};
constexpr std::array<int,3> rows={0,2,4};
struct Tracked
{
    uint16_t id=0;uint32_t token=0;float x=0;
    bool born=false,moved=false,body=false,cold=false,arm=false,head=false,dying=false,retired=false;
    bool chip=false,stage1=false,stage2=false,outer=false,gone=false;
};
struct State
{
    int stage=0,waiting=0,introChecks=0,entry=-1,bookIndex=0;uint32_t epoch=0,since=0,chat=0,wheel=0,introFirst=0,introLast=0;
    bool configured=false,setup=false,resume=false;uint32_t finalSamples=0,bookSince=0;
    std::array<Tracked,3> actors{};std::set<std::string> frames;std::map<std::string,int> draws;
} s;
const char* Role(LawnApp* a){return a->NetIsHost()?"host":"client";}
int Slot(LawnApp* a){return a->mNetManager->GetMySlot();}
bool Require(LawnApp* a,bool ok,const char* error){if(!ok)a->CoopSmokeFail(error);return ok;}
void Advance(LawnApp* a,int stage){s.stage=stage;s.since=GetTickCount();NetTrace("SMOKE_SNOW41_STAGE role=%s stage=%d epoch=%u",Role(a),stage,s.epoch);}
bool Has(LawnApp* a,int slot,const std::string& text){for(const auto& line:a->mNetManager->mChatLines)if(line.mSlot==slot&&line.mText==text)return true;return false;}
void Send(LawnApp* a,const std::string& text){if(Has(a,Slot(a),text)||(s.chat&&GetTickCount()-s.chat<800))return;s.chat=GetTickCount();a->mNetManager->SendChat(text);}
bool Barrier(LawnApp* a,const char* label){const auto tag="SNOW41_"+std::to_string(s.epoch)+"_"+label;Send(a,tag);return Has(a,0,tag)&&Has(a,1,tag);}
bool Click(LawnApp* a,float x,float y)
{
    SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=x;m.motion.y=y;
    SDL_Event d{};d.type=SDL_EVENT_MOUSE_BUTTON_DOWN;d.button.windowID=m.motion.windowID;d.button.button=SDL_BUTTON_LEFT;d.button.clicks=1;d.button.down=true;d.button.x=x;d.button.y=y;
    SDL_Event u=d;u.type=SDL_EVENT_MOUSE_BUTTON_UP;u.button.down=false;
    return Require(a,SDL_PushEvent(&m)&&SDL_PushEvent(&d)&&SDL_PushEvent(&u),"Snow41 owned SDL click failed");
}
bool Escape(LawnApp* a){SDL_Event d{};d.type=SDL_EVENT_KEY_DOWN;d.key.windowID=SDL_GetWindowID(a->mSDLWindow);d.key.key=SDLK_ESCAPE;d.key.down=true;SDL_Event u=d;u.type=SDL_EVENT_KEY_UP;u.key.down=false;return Require(a,SDL_PushEvent(&d)&&SDL_PushEvent(&u),"Snow41 owned SDL pause failed");}
bool Choice(LawnApp* a,SeedChooserScreen* c,int index)
{
    if(!LawnNet::NativeSeedChooserAtRest(a))return false;int x=0,y=0;c->GetSeedPositionInChooser(index,x,y);const float cy=float(y+35-int(c->mScrollbar->mScrollValue));
    if(cy<158||cy>493){if(s.wheel&&GetTickCount()-s.wheel<250)return false;s.wheel=GetTickCount();SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=float(c->mX+300);m.motion.y=float(c->mY+300);SDL_Event w{};w.type=SDL_EVENT_MOUSE_WHEEL;w.wheel.windowID=m.motion.windowID;w.wheel.y=cy<158?1.f:-1.f;Require(a,SDL_PushEvent(&m)&&SDL_PushEvent(&w),"Snow41 chooser wheel failed");return false;}
    return std::abs(c->mScrollAmount)<=.05f&&Click(a,float(c->mX+x+25),float(c->mY)+cy);
}
bool Capture(LawnApp* a,const std::string& suffix)
{
    const auto name="fusion_snow41_"+suffix;if(s.frames.contains(name))return true;
    if(!s.draws.contains(name))s.draws[name]=a->mDrawCount;
    if(!a->CoopSmokeEnsureFreshFrameAfterDraw(s.draws[name]+2))return false;
    if(!Require(a,a->CoopSmokeCaptureFrame(name.c_str()),"Snow41 fresh native frame failed"))return false;
    s.frames.insert(name);NetTrace("SMOKE_SNOW41_FRAME role=%s tag=%s draw=%d",Role(a),suffix.c_str(),a->mCoopSmokeFrameDrawCount);return true;
}
Zombie* Find(Board* b,const Tracked& t){Zombie* z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&z->mNetId==t.id){const auto* d=GetNativeSourceZombieData(z);if(d&&d->instanceToken==t.token)return z;}return nullptr;}
bool Draw(LawnApp* a,Zombie* z,const char* phase)
{
    Sexy::MemoryImage image(a);image.Create(512,512);image.Clear();Sexy::Graphics g(&image);g.mTransX=256;g.mTransY=256;
    if(!Require(a,DrawNativeSourceZombie(&g,z),"Snow41 actual native Draw refused"))return false;
    const auto* bits=image.GetBits();int alpha=0;std::set<uint32_t> colors;
    if(bits)for(int i=0;i<512*512;++i)if(bits[i]&0xff000000){++alpha;colors.insert(bits[i]);}
    if(!Require(a,alpha>=32&&colors.size()>=8,"Snow41 actual native Draw blank"))return false;
    NetTrace("SMOKE_SNOW41_DRAW role=%s kind=%u id=%u token=%u phase=%s alpha=%d colors=%zu actualNativeDraw=1 visualReview=Pending",Role(a),GetNativeSourceZombieData(z)->kind,z->mNetId,GetNativeSourceZombieData(z)->instanceToken,phase,alpha,colors.size());return true;
}
bool Node(LawnApp* a,Zombie* z,const char* path,bool expected)
{bool active=false;return Require(a,GetNativeSourceZombie269NodeActivity(z,path,active)&&active==expected,"Snow41 sampled source activity differs from armor state");}
bool PlantBirth(LawnApp* a,uint16_t kind,int col,int row)
{
    NativePlantData input;input.kind=kind;input.owner=LawnNet::NET_SHARED_OWNER;
    auto* p=a->mBoard->AddPlant(col,row,GetNativeSeedForPlant(kind),SEED_NONE,&input);const auto* d=GetNativePlantData(p);const auto* def=FusionFindPlant(kind);
    if(!Require(a,p&&d&&def&&p->mNetId&&d->instanceToken&&p->mPlantHealth==def->maxHealth&&p->mPlantMaxHealth==def->maxHealth,"Snow41 genuine plant factory/stat binding failed"))return false;
    NetTrace("SMOKE_SNOW41_PLANT kind=%u id=%u token=%u owner=%u col=%d row=%d hp=%d initialFactory=1 paidAcquisition=NotExecuted postBirthWrites=0",kind,p->mNetId,d->instanceToken,d->owner,col,row,p->mPlantHealth);return true;
}
bool Setup(LawnApp* a)
{
    auto* b=a->mBoard;if(!Require(a,!b->mPaused&&!b->mPlants.mSize&&!b->mZombies.mSize,"Snow41 requires fresh empty native Day world"))return false;
    constexpr uint16_t plants[]={1034,1027},bullets[]={15};std::string error;
    if(!Require(a,EnsureNativeVisuals(b,plants,bullets,&error),error.empty()?"Snow41 plant/projectile closure unavailable":error.c_str()))return false;
    for(auto kind:kinds)if(!Require(a,FusionUsesSource41Zombie(kind)&&EnsureNativeSourceZombieVisuals(b,kind,&error),error.empty()?"Snow41 cohort not admitted":error.c_str()))return false;
    for(size_t i=0;i<kinds.size();++i)
    {
        const int row=rows[i];if(!PlantBirth(a,1034,1,row)||!PlantBirth(a,1027,3,row)||!PlantBirth(a,1027,4,row))return false;
        NativeSourceZombieSpawnRequest r;r.kind=kinds[i];r.row=row;r.fromWave=0;r.positioned=true;r.shadowX=float(b->GetCellCenterX(8,row)+40);
        auto* z=SpawnNativeSourceZombie(b,r);const auto* d=GetNativeSourceZombieData(z);
        if(!Require(a,z&&d&&d->instanceToken&&z->mNetId,"Snow41 genuine source zombie factory failed"))return false;
    }
    NetTrace("SMOKE_SNOW41_SETUP epoch=%u kinds=55,84,85 coldPlant=1034 barriers=2x1027perRow factoryOnly=1 actorStatWrites=0 timerWrites=0 RNGWrites=0 economy=NotExecuted",s.epoch);
    s.setup=true;return Escape(a);
}
bool Discover(LawnApp* a)
{
    auto* b=a->mBoard;Zombie* z=nullptr;int count=0;
    while(b->IterateZombies(z))if(!z->mDead)
    {
        const auto* d=GetNativeSourceZombieData(z);size_t i=0;while(i<kinds.size()&&(!d||kinds[i]!=d->kind))++i;
        if(!Require(a,i<kinds.size(),"Snow41 unexpected actor contaminated fixture"))return false;auto& t=s.actors[i];++count;
        if(t.born){if(!Require(a,t.id==z->mNetId&&t.token==d->instanceToken,"Snow41 duplicate source identity"))return false;continue;}
        const auto* profile=FindFusionZombieProfile(d->kind);
        if(!Require(a,b->mPaused&&profile&&d->instanceToken&&z->mRow==rows[i]&&d->health==profile->maxHealth&&z->mBodyHealth==profile->maxHealth&&z->mBodyMaxHealth==profile->maxHealth&&z->mHelmHealth==profile->firstArmor&&z->mHelmMaxHealth==profile->firstArmor&&d->firstArmorStage==0&&d->originSpeed>=.9f&&d->originSpeed<=1.8f&&(a->NetIsHost()?!z->mNetGhost:z->mNetGhost),"Snow41 initial source stats/ownership/ghost differ"))return false;
        if(!Draw(a,z,"birth"))return false;t.born=true;t.id=z->mNetId;t.token=d->instanceToken;t.x=a->NetIsHost()?z->mPosX:z->mNetTargetX;
        NetTrace("SMOKE_SNOW41_BIND role=%s kind=%u id=%u token=%u row=%d body=%d armor=%d ghost=%d",Role(a),d->kind,t.id,t.token,z->mRow,z->mBodyHealth,z->mHelmHealth,z->mNetGhost?1:0);
    }
    return count==3&&s.actors[0].born&&s.actors[1].born&&s.actors[2].born;
}
bool Observe(LawnApp* a)
{
    auto* b=a->mBoard;
    for(size_t i=0;i<kinds.size();++i)
    {
        auto& t=s.actors[i];auto* z=Find(b,t);
        if(!z){if(!t.retired){if(!Require(a,t.body&&t.head&&t.arm&&t.dying,"Snow41 actor disappeared before natural limb/death observations"))return false;t.retired=true;NetTrace("SMOKE_SNOW41_RETIRED role=%s kind=%u id=%u token=%u",Role(a),kinds[i],t.id,t.token);}continue;}
        const auto* d=GetNativeSourceZombieData(z);const auto* profile=FindFusionZombieProfile(kinds[i]);
        if(!Require(a,d&&profile&&d->kind==kinds[i]&&z->mRow==rows[i]&&std::isfinite(d->health),"Snow41 live canonical identity changed"))return false;
        if(!Require(a,z->mChilledCounter==0&&z->mIceTrapCounter==0,"Snow41 ordinary level0 cold/freeze suppression failed"))return false;
        if(const auto* cold=GetNativeZombieColdData(z))
        {
            if(!Require(a,cold->chilledTicks==0&&cold->frozenTicks==0,"Snow41 replicated cold mirror has forbidden slow/freeze"))return false;
            if(cold->threshold>=200&&!t.cold){t.cold=true;NetTrace("SMOKE_SNOW41_COLD role=%s kind=%u id=%u token=%u threshold=%d slow=0 freeze=0 ordinaryLevel0=1",Role(a),kinds[i],t.id,t.token,cold->threshold);}
        }
        const float x=a->NetIsHost()?z->mPosX:z->mNetTargetX;t.moved|=x<t.x-3;t.body|=d->health<profile->maxHealth;t.arm|=!z->mHasArm;t.head|=!z->mHasHead;t.dying|=z->IsDeadOrDying();
        if(kinds[i]==84)continue;
        uint8_t stage=0;bool outer=false;
        if(!Require(a,TryDecodeFusionSnowZombie41Appearance(kinds[i],d->firstArmorStage,stage,outer),"Snow41 appearance encoding invalid"))return false;
        if(!Require(a,!t.outer||outer,"Snow41 sticky outer visibility reverted"))return false;t.outer|=outer;
        if(z->mHelmHealth>0)
        {
            t.chip|=z->mHelmHealth<profile->firstArmor;
            if(!Node(a,z,"Zombie_head/Ice/Ice2",stage==1)||!Node(a,z,"Zombie_head/Ice/Ice3",stage==2))return false;
            if(kinds[i]==85&&!Node(a,z,"Zombie_head/Ice_upper",!outer))return false;
            bool* seen=stage==1?&t.stage1:stage==2?&t.stage2:nullptr;
            if(seen&&!*seen&&z->mHelmetJustGotShotCounter<=0)
            {
                const auto tag=std::to_string(kinds[i])+"_stage"+std::to_string(stage);
                if(Capture(a,tag)){if(!Draw(a,z,tag.c_str()))return false;*seen=true;NetTrace("SMOKE_SNOW41_ARMOR role=%s kind=%u id=%u token=%u stage=%u outerHidden=%d armor=%d sampledNodes=1",Role(a),kinds[i],t.id,t.token,stage,outer?1:0,z->mHelmHealth);}
            }
        }
        else if(!t.gone)
        {
            if(!Require(a,z->mHelmType==HELMTYPE_NONE,"Snow41 depleted armor carrier not cleared")||!Node(a,z,"Zombie_head/Ice",false))return false;
            const auto tag=std::to_string(kinds[i])+"_armor_gone";
            if(Capture(a,tag)){if(!Draw(a,z,tag.c_str()))return false;t.gone=true;NetTrace("SMOKE_SNOW41_ARMOR_GONE role=%s kind=%u id=%u token=%u appearance=%u outerHidden=%d fallParticle=NotExpected_NoLoseCone",Role(a),kinds[i],t.id,t.token,d->firstArmorStage,outer?1:0);}
        }
    }
    return true;
}
bool Complete(LawnApp* a)
{
    for(size_t i=0;i<kinds.size();++i){const auto& t=s.actors[i];if(!(t.born&&t.moved&&t.body&&t.cold&&t.arm&&t.head&&t.dying&&t.retired))return false;if(i!=1&&!(t.chip&&t.stage1&&t.stage2&&t.gone))return false;if(i==2&&!t.outer)return false;}
    const uint32_t samples=a->NetIsHost()?a->mCoopSmokeSnapshotsSent:a->mCoopSmokeSnapshotsApplied;
    if(!s.finalSamples){s.finalSamples=samples;return false;}if(samples-s.finalSamples<8)return false;
    if(!Capture(a,"complete")||!Barrier(a,"COMPLETE"))return false;
    for(size_t i=0;i<kinds.size();++i)NetTrace("SMOKE_SNOW41_OUTCOME role=%s kind=%u id=%u token=%u moved=1 bodyDamage=1 thresholdCrossed=1 ordinarySlow=0 ordinaryFreeze=0 armLost=1 headLost=1 retired=1 armorStages=%d outerHidden=%d",Role(a),kinds[i],s.actors[i].id,s.actors[i].token,i==1?0:2,s.actors[i].outer?1:0);
    NetTrace("SMOKE_SNOW41_COMPLETE role=%s epoch=%u sourceKinds=55,84,85 actorStatWrites=0 timerWrites=0 RNGWrites=0 positiveControl=NotExecuted force=NotExecuted healing=NotExecuted threshold1000=NotExecuted economy=NotExecuted visualReview=Pending",Role(a),s.epoch);return true;
}
}

namespace LawnNet
{
bool NetSmokeUpdateFusionSnow41(LawnApp* a)
{
    const auto* flag=std::getenv("PVZ_COOP_SMOKE_FUSION_SNOW41");const auto* native=std::getenv("PVZ_COOP_SMOKE_FUSION_NATIVE");
    if(!a||!flag||std::strcmp(flag,"1")||!native||std::strcmp(native,"1")||!a->CoopSmokeActive()||a->mCoopSmokeManifest.mScenario!=NETSMOKE_SCENARIO_FUSION_VALIDATION)return false;
    if(a->mCoopSmokeResultWritten)return true;if(!s.since)s.since=GetTickCount();if(GetTickCount()-s.since>230000U){a->CoopSmokeFail("Snow41 bounded stage deadline");return true;}
    if(!a->mNetManager||!a->mNetManager->IsActive())return true;a->mCoopSmokePeerReady=true;
    if(s.stage==0){if(a->NetIsHost()&&!s.configured){a->mNetManager->SetDifficulty(1);s.configured=true;}if(a->mNetManager->GetPlayerCount()!=2||(a->NetIsClient()&&!a->mNetManager->IsConnectedToHost()))return true;if(a->NetIsClient()){Advance(a,1);Send(a,"SNOW41_BEGIN");}else if(Has(a,1,"SNOW41_BEGIN")){Advance(a,1);std::string error;if(!a->StartFusionValidation(&error))a->CoopSmokeFail(error.c_str());}return true;}
    if(!a->mBoard||!IsNativeFusionBoard(a->mBoard)){if(s.stage==1&&a->NetIsClient())Send(a,"SNOW41_BEGIN");return true;}
    auto* b=a->mBoard;const auto* ctx=GetNativeContext(b);if(!s.epoch)s.epoch=ctx->epoch;
    if(!Require(a,ctx->epoch==s.epoch&&ctx->validation&&!a->mFusionRuntime&&b->GetColumnCount()==10&&b->mBackground==BACKGROUND_1_DAY,"Snow41 canonical Day validation world missing"))return true;
    const auto& bank=ctx->selection.State();auto* chooser=a->mSeedChooserScreen;
    if(s.stage==1)
    {
        if(!chooser||!LawnNet::NativeSeedChooserAtRest(a)||!b->mCutScene->mSeedChoosing)return true;
        if(!Require(a,bank.activeMask==3&&bank.targetCount==10&&bank.quotas[0]==5&&bank.quotas[1]==5,"Snow41 real chooser quotas differ"))return true;
        int own=0;for(const auto& p:bank.packets)if(p.owner==Slot(a)){if(!Require(a,p.kind==uint16_t(own+5*Slot(a))&&!p.isExtra,"Snow41 SDL chooser selected wrong source card"))return true;++own;}
        if(own<s.waiting)return true;if(own<5){int index=-1;for(size_t i=0;i<ctx->eligible.size();++i)if(ctx->eligible[i].kind==uint16_t(own+5*Slot(a))&&!ctx->eligible[i].isExtra)index=int(i);if(!Require(a,index>=0,"Snow41 canonical chooser card unavailable"))return true;if(Choice(a,chooser,index))s.waiting=own+1;return true;}
        if(bank.packets.size()==10)Advance(a,2);
    }
    else if(s.stage==2)
    {
        if(bank.phase!=FusionBankPhase::Choosing){Advance(a,3);return true;}auto* button=chooser?chooser->mStartButton:nullptr;if(!button||button->mDisabled||button->mBtnNoDraw||chooser->mSeedsInFlight)return true;
        const float x=button->mX+button->mWidth*.5f,y=button->mY+button->mHeight*.5f;
        if(!button->IsMouseOver()){SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=x;m.motion.y=y;Require(a,SDL_PushEvent(&m),"Snow41 Ready hover failed");}else if(Click(a,x,y))Advance(a,3);
    }
    else if(s.stage==3)
    {
        if(bank.phase==FusionBankPhase::Intro){if(!s.introFirst)s.introFirst=GetTickCount();s.introLast=GetTickCount();++s.introChecks;return true;}if(bank.phase!=FusionBankPhase::Playing||a->mGameScene!=SCENE_PLAYING||chooser)return true;
        if(!Require(a,s.introChecks>=10&&s.introLast-s.introFirst>=1000,"Snow41 full native intro was not observed"))return true;
        if(s.entry<0){s.entry=a->mAppCounter;return true;}if(a->mAppCounter>s.entry)Advance(a,4);
    }
    else if(s.stage==4){if(a->NetIsHost()&&!s.setup&&!Setup(a))return true;if(!b->mPaused||!Discover(a)||!Capture(a,"birth")||!Barrier(a,"BIRTH"))return true;Advance(a,5);}
    else if(s.stage==5){if(a->NetIsHost()&&!s.resume){s.resume=Escape(a);return true;}if(b->mPaused||a->GetDialogCount())return true;Advance(a,6);}
    else if(s.stage==6){if(Observe(a)&&Complete(a))Advance(a,7);}
    else if(s.stage==7)
    {
        if(s.bookIndex==int(kinds.size())){Advance(a,8);a->CoopSmokeWriteResult(true,nullptr);return true;}
        const auto kind=kinds[s.bookIndex];
        auto* book=dynamic_cast<AlmanacDialog*>(a->GetDialog(DIALOG_ALMANAC));
        if(!book){s.bookSince=GetTickCount();book=a->DoAlmanacDialog();if(!Require(a,book&&book->ShowFusionZombie(kind),"Snow41 public Almanac source selection failed"))return true;}
        if(!Require(a,GetTickCount()-s.bookSince<15000U,"Snow41 real Almanac portrait did not become ready"))return true;
        uint16_t selected=65535;size_t page=0;bool plants=true;
        if(!Require(a,book->GetFusionUiSelection(selected,page,plants)&&!plants&&selected==kind&&!book->mZombie&&!book->mPlant,
            "Snow41 Almanac did not use actorless source preview"))return true;
        bool russian=false,portrait=false,model=false,translated=false;
        if(!book->GetFusionRenderedEntryStatus(russian,portrait,model,&translated)||!portrait)return true;
        auto* cache=a->mFusionAlmanacPortraits.get();
        if(!Require(a,cache&&cache->HasBakedPages377()&&russian&&model&&translated,
            "Snow41 Almanac source portrait/translation/cache did not render"))return true;
        size_t visible=0,ready=0;
        for(size_t index=page*25;index<(std::min)((page+1)*25,FusionZombieAlmanacCount());++index)
        {
            const auto* entry=FusionZombieAlmanacAt(index);++visible;
            if(entry&&cache->Has(FusionPortraitGroup::Zombies,entry->id)&&!cache->IsPending(FusionPortraitGroup::Zombies,entry->id))++ready;
        }
        if(!Require(a,visible==ready&&visible>0,"Snow41 visible Almanac cards are incomplete"))return true;
        if(!Capture(a,"almanac_"+std::to_string(kind)))return true;
        NetTrace("SMOKE_SNOW41_ALMANAC role=%s kind=%u page=%zu actorless=1 freshNativeFrame=1 portrait=1 model=1 translated=1 visible=%zu ready=%zu",Role(a),kind,page,visible,ready);
        a->KillDialog(DIALOG_ALMANAC);++s.bookIndex;
    }
    return true;
}
}
