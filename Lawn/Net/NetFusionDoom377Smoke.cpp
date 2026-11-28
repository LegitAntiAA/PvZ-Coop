// Copy to Lawn/Net when Root registers this private smoke hook before Source273.
#include "NetFusionDoom377Smoke.h"
#include "../../LawnApp.h"
#include "NetManager.h"
#include "NetCommon.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../Coin.h"
#include "../GridItem.h"
#include "../SeedPacket.h"
#include "../CursorObject.h"
#include "../Cutscene.h"
#include "../System/PlayerInfo.h"
#include "../Widget/SeedChooserScreen.h"
#include "../Widget/GameButton.h"
#include "../Fusion/FusionNative.h"
#include "../Fusion/FusionNativeAdventure273.h"
#include "../Fusion/FusionNativeAdventureProgress273.h"
#include "../Fusion/FusionNativeSourceClock313.h"
#include "../Fusion/FusionNativePlacement.h"
#include "../../SexyAppFramework/ScrollbarWidget.h"
#include "../../SexyAppFramework/DDInterface.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace
{
using namespace LawnFusion;
using LawnNet::NetTrace;
struct Ref {uint16_t id=0;uint32_t token=0;};
struct State
{
    int stage=0,waiting=0,input=0,classicLevel=-1,classicFinished=-1;
    int sunBefore=-1,price=0,blastWave=-1,nextWave=0,defenseBorn=0,speedRequests=0;
    uint16_t packet=0,crater=0;
    uint32_t started=0,since=0,chat=0,wheel=0,epoch=0,pickSamples=0,speedAt=0,diagnostic=0;
    bool configured=false,doomSeen=false,craterSeen=false,defenseReady=false,clicked=false,committed=false;
    Ref doom,trophy;
    FusionAdventureProfile273 originalProfile;
    std::set<int> waves;
    std::set<uint32_t> enemies;
    std::set<std::string> frames;
    std::map<std::string,int> draws;
    std::string worldFailure;
    bool defenseLogged=false;
} s;
bool Enabled(const char* key){const char* v=std::getenv(key);return v&&std::strcmp(v,"1")==0;}
bool Victory(){return Enabled("PVZ_COOP_SMOKE_FUSION_DOOM377_VICTORY");}
int Level(){const char* v=std::getenv("PVZ_COOP_SMOKE_FUSION_DOOM377_LEVEL");return v?std::atoi(v):16;}
int DoomRow(){return Level()==28?5:4;}
constexpr int doomColumn=5;
int Slot(LawnApp* a){return a->mNetManager->GetMySlot();}
const char* Role(LawnApp* a){return a->NetIsHost()?"host":"client";}
uint32_t Samples(LawnApp* a){return a->NetIsHost()?a->mCoopSmokeSnapshotsSent:a->mCoopSmokeSnapshotsApplied;}
bool Require(LawnApp* a,bool okay,const char* why){if(!okay)a->CoopSmokeFail(why);return okay;}
FusionAdventureProfile273 Profile(int level){return {(uint64_t{1}<<(level-1))-1,1,uint16_t(level)};}
bool Same(const FusionAdventureProfile273& x,const FusionAdventureProfile273& y)
{return x.completedLevels==y.completedLevels&&x.cycle==y.cycle&&x.frontierLevel==y.frontierLevel;}
void Advance(LawnApp* a,int stage)
{s.stage=stage;s.since=GetTickCount();s.input=0;NetTrace("SMOKE_DOOM377_STAGE role=%s level=%d stage=%d epoch=%u",Role(a),Level(),stage,s.epoch);}
bool Has(LawnApp* a,int slot,const std::string& text)
{for(const auto& line:a->mNetManager->mChatLines)if(line.mSlot==slot&&line.mText==text)return true;return false;}
bool Send(LawnApp* a,const std::string& text)
{
    if(!Require(a,text.size()<=LawnNet::NET_MAX_CHAT_CHARS,"Doom377 control tag too long"))return false;
    if(Has(a,Slot(a),text))return true;
    if(s.chat&&GetTickCount()-s.chat<800)return false;
    s.chat=GetTickCount();a->mNetManager->SendChat(text);return Has(a,Slot(a),text);
}
std::string Tag(const std::string& name){return "D377_"+std::to_string(s.epoch)+"_"+name;}
bool Barrier(LawnApp* a,const std::string& name)
{const auto tag=Tag(name);Send(a,tag);return Has(a,0,tag)&&Has(a,1,tag);}
bool Click(LawnApp* a,float x,float y)
{
    SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=x;m.motion.y=y;
    SDL_Event d{};d.type=SDL_EVENT_MOUSE_BUTTON_DOWN;d.button.windowID=m.motion.windowID;d.button.button=SDL_BUTTON_LEFT;d.button.clicks=1;d.button.down=true;d.button.x=x;d.button.y=y;
    SDL_Event u=d;u.type=SDL_EVENT_MOUSE_BUTTON_UP;u.button.down=false;
    return Require(a,SDL_PushEvent(&m)&&SDL_PushEvent(&d)&&SDL_PushEvent(&u),"Doom377 owned SDL click failed");
}
bool BoardClick(LawnApp* a,float x,float y)
{return Click(a,x+a->mBoard->mX+a->mDDInterface->mWideScreenOffsetX,y+a->mBoard->mY+a->mDDInterface->mWideScreenOffsetY);}
bool Capture(LawnApp* a,const char* suffix)
{
    const auto name="fusion_doom377_"+std::string(suffix);if(s.frames.contains(name))return true;
    if(!s.draws.contains(name))s.draws[name]=a->mDrawCount;
    if(!a->CoopSmokeEnsureFreshFrameAfterDraw(s.draws[name]+2))return false;
    if(!Require(a,a->CoopSmokeCaptureFrame(name.c_str()),"Doom377 fresh native BMP failed"))return false;
    s.frames.insert(name);NetTrace("SMOKE_DOOM377_RENDER role=%s frame=%s draw=%d",Role(a),name.c_str(),a->mCoopSmokeFrameDrawCount);return true;
}
Plant* At(Board* b,int col,int row,uint16_t kind)
{
    Plant* p=nullptr;while(b->IteratePlants(p))if(!p->mDead&&p->mPlantCol==col&&p->mRow==row)
        if(const auto* d=GetNativePlantData(p);d&&d->kind==kind)return p;
    return nullptr;
}
SeedPacket* DoomPacket(Board* b)
{
    for(int i=0;i<b->mSeedBank->mNumPackets;++i)
        if(const auto* d=GetNativePacketData(&b->mSeedBank->mSeedPackets[i]);d&&d->owner==0&&d->kind==11&&!d->isExtra)
            return &b->mSeedBank->mSeedPackets[i];
    return nullptr;
}
void TraceBattle(LawnApp* a,const char* reason,bool detailed)
{
    auto* b=a->mBoard;const auto* c=GetNativeContext(b);
    NetTrace("SMOKE_DOOM377_DIAGNOSTIC role=%s reason=%s stage=%d scene=%d board=%d context=%d world313=%d world342=%d source273=%d appEpoch=%u contextEpoch=%u projectiles=%d",
        Role(a),reason,s.stage,int(a->mGameScene),b!=nullptr,c!=nullptr,IsNativeSourceWorld313(b),IsNativeSourceAdventureWorld342(b),IsNativeSourceAdventure273(b),a->mNativeFusionEpoch,c?c->epoch:0,b?b->mProjectiles.mSize:-1);
    if(!b||!c)return;
    const auto& v=c->adventure;
    NetTrace("SMOKE_DOOM377_WORLD role=%s enabled=%d teardown=%d validation=%d runtime=%d background=%d cols=%d rows=%d paused=%d level=%u cycle=%u replay=%d tutorial=%d difficulty=%d profileSame=%d frontier=%u completed=%llu classicLevel=%d expectedClassic=%d classicFinished=%d expectedFinished=%d schedulerFailed=%d schedulerInitialized=%d schedulerStateFailed=%d wave=%u/%u enemies=%d enemySet=%zu over=%d reward=%d",
        Role(a),v.enabled,c->adventureTeardown,c->validation,a->mFusionRuntime!=nullptr,int(b->mBackground),b->GetColumnCount(),GetNativeFusionRowCount(b),b->mPaused,v.run.level,v.run.cycle,v.run.replay,v.run.tutorial.active,v.coopDifficulty,Same(v.profile,Profile(Level())),v.profile.frontierLevel,static_cast<unsigned long long>(v.profile.completedLevels),a->mPlayerInfo?a->mPlayerInfo->mLevel:-1,s.classicLevel,a->mPlayerInfo?a->mPlayerInfo->mFinishedAdventure:-1,s.classicFinished,v.schedulerFailed,c->adventureScheduler.initialized,c->adventureScheduler.failed,v.wave,v.maximumWaves,c->adventureEnemyCount,c->adventureEnemies.size(),v.run.over,v.run.rewardCollected);
    Plant* p=nullptr;int plants=0;
    while(b->mPlants.IterateNext(p))if(const auto* d=GetNativePlantData(p);d&&d->kind==1032&&(detailed||plants<3))
    {
        ++plants;
        NetTrace("SMOKE_DOOM377_ATTACKER role=%s reason=%s id=%u token=%u kind=%u seed=%d col=%d row=%d x=%d y=%d health=%d/%d awake=%d dead=%d onboard=%d ghost=%d state=%d launch=%d shooting=%d target=%u shots=%u idle=%.6g shoot=%.6g speed=%.6g",
            Role(a),reason,p->mNetId,d->instanceToken,d->kind,int(p->mSeedType),p->mPlantCol,p->mRow,p->mX,p->mY,p->mPlantHealth,p->mPlantMaxHealth,!p->mIsAsleep,p->mDead,p->mIsOnBoard,p->mNetGhost,int(p->mState),p->mLaunchCounter,p->mShootingCounter,unsigned(p->mTargetZombieID),d->batchShotCount,d->idleSeconds,d->shootSeconds,d->animationSpeed);
    }
    Zombie* z=nullptr;int enemies=0;
    while(b->mZombies.IterateNext(z))if(!z->mDead&&enemies<(detailed?32:4))
    {
        ++enemies;const auto* d=GetNativeSourceZombieData(z);
        NetTrace("SMOKE_DOOM377_ENEMY role=%s reason=%s id=%u token=%u kind=%d row=%d x=%.6g nativeHP=%d sourceHP=%.6g wave=%d phase=%d controlled=%d",
            Role(a),reason,z->mNetId,d?d->instanceToken:0,d?int(d->kind):-1,z->mRow,z->mPosX,z->mBodyHealth,d?d->health:-1.f,z->mFromWave,int(z->mZombiePhase),z->mMindControlled);
    }
    if(detailed)
    {
        GridItem* item=nullptr;
        while(b->mGridItems.IterateNext(item))if(!item->mDead)
            NetTrace("SMOKE_DOOM377_GRID role=%s id=%u type=%d state=%d col=%d row=%d ticks=%d admitted313=%d",
                Role(a),item->mNetId,int(item->mGridItemType),int(item->mGridItemState),item->mGridX,item->mGridY,item->mGridItemCounter,
                IsNativeSourceCellItem313(uint8_t(item->mGridItemType),uint8_t(item->mGridItemState),item->mGridItemCounter));
    }
}
bool WorldFailure(LawnApp* a,const char* reason)
{
    if(s.worldFailure.empty()){s.worldFailure=reason;TraceBattle(a,reason,true);}
    // Preserve an actual newly drawn failure frame before terminating the pair.
    if(Capture(a,"world_failure"))a->CoopSmokeFail(s.worldFailure.c_str());
    return false;
}
bool World(LawnApp* a)
{
    if(!s.worldFailure.empty())return WorldFailure(a,s.worldFailure.c_str());
    auto* b=a->mBoard;const auto* c=GetNativeContext(b);
    if(!c||!c->adventure.enabled)
        return s.epoch||s.stage>=3?WorldFailure(a,"Doom377 context/source Adventure unavailable"):false;
    const auto& v=c->adventure;
    if(!(IsNativeSourceAdventure273(b)&&IsNativeSourceAdventureWorld342(b)&&!c->validation&&!a->mFusionRuntime&&
        v.run.level==Level()&&v.run.cycle==1&&!v.run.replay&&!v.run.tutorial.active&&v.coopDifficulty==1&&!v.schedulerFailed&&
        (s.stage>=8||Same(v.profile,Profile(Level())))&&a->mPlayerInfo&&a->mPlayerInfo->mLevel==s.classicLevel&&
        a->mPlayerInfo->mFinishedAdventure==s.classicFinished&&a->mGameScene!=SCENE_ZOMBIES_WON))
        return WorldFailure(a,a->mGameScene==SCENE_ZOMBIES_WON?"Doom377 actual defeat scene":v.schedulerFailed?"Doom377 source schedulerFailed":!IsNativeSourceWorld313(b)?"Doom377 world313 rejected":!IsNativeSourceAdventureWorld342(b)?"Doom377 world342 rejected":"Doom377 profile/Classic/session identity differs");
    if(a->NetIsHost()&&(!c->adventureScheduler.initialized||c->adventureScheduler.failed))
        return WorldFailure(a,"Doom377 authoritative scheduler failed/uninitialized");
    if(!s.epoch)s.epoch=c->epoch;
    return s.epoch==c->epoch||WorldFailure(a,"Doom377 epoch changed before the earned transition");
}
bool Choice(LawnApp* a,SeedChooserScreen* ui,int dense)
{
    int x=0,y=0;ui->GetSeedPositionInChooser(dense,x,y);const float cy=float(y+35-int(ui->mScrollbar->mScrollValue));
    if(cy<158||cy>493)
    {
        if(s.wheel&&GetTickCount()-s.wheel<250)return false;s.wheel=GetTickCount();
        SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=float(ui->mX+300);m.motion.y=float(ui->mY+300);
        SDL_Event w{};w.type=SDL_EVENT_MOUSE_WHEEL;w.wheel.windowID=m.motion.windowID;w.wheel.y=cy<158?1.f:-1.f;
        Require(a,SDL_PushEvent(&m)&&SDL_PushEvent(&w),"Doom377 chooser SDL scroll failed");return false;
    }
    return std::abs(ui->mScrollAmount)<=.05f&&Click(a,float(ui->mX+x+25),float(ui->mY)+cy);
}
bool Choose(LawnApp* a)
{
    auto* ui=a->mSeedChooserScreen;const auto* c=GetNativeContext(a->mBoard);const auto& bank=c->selection.State();
    if(!ui||!ui->mNativeFusionChooser||!ui->mMouseVisible||ui->mSeedsInFlight||!a->mBoard->mCutScene->mSeedChoosing)return false;
    std::vector<int> choices;
    if(Slot(a)==0)for(size_t i=0;i<c->eligible.size();++i)if(c->eligible[i].kind==11&&!c->eligible[i].isExtra)choices.push_back(int(i));
    for(size_t i=0;i<c->eligible.size();++i)if(c->eligible[i].kind<=10&&c->eligible[i].isExtra==(Slot(a)==1))choices.push_back(int(i));
    const int quota=bank.quotas[size_t(Slot(a))];int count=0;for(const auto& p:bank.packets)if(p.owner==Slot(a))++count;
    if(!Require(a,quota>0&&quota<=int(choices.size())&&(Slot(a)!=0||(!choices.empty()&&c->eligible[size_t(choices.front())].kind==11)),
        "Doom377 real source chooser lacks the unlocked Doom11/quota"))return false;
    if(count<s.waiting)return false;
    if(count<quota){if(Choice(a,ui,choices[size_t(count)]))s.waiting=count+1;return false;}
    return bank.packets.size()==bank.targetCount&&Capture(a,"chooser")&&Barrier(a,"CHOOSER");
}
void Observe(LawnApp* a)
{
    auto* b=a->mBoard;const auto* c=GetNativeContext(b);if(a->mGameScene!=SCENE_PLAYING)return;
    if(auto* p=At(b,doomColumn,DoomRow(),11))
    {
        const auto* d=GetNativePlantData(p);
        if(!Require(a,d&&d->owner==0&&d->packetId==s.packet&&p->mNetId&&d->instanceToken&&!p->mIsAsleep,
            "Doom377 real SDL Doom identity/awake state differs"))return;
        if(!s.doomSeen)
        {s.doomSeen=true;s.doom={p->mNetId,d->instanceToken};NetTrace("SMOKE_DOOM377_PLANT role=%s id=%u token=%u packet=%u kind=11 col=%d row=%d actualSDL=1",Role(a),s.doom.id,s.doom.token,s.packet,doomColumn,DoomRow());}
    }
    if(auto* crater=b->GetCraterAt(doomColumn,DoomRow());crater&&!crater->mDead)
    {
        if(!Require(a,s.doomSeen&&!At(b,doomColumn,DoomRow(),11)&&crater->mNetId&&crater->mGridItemCounter>0&&crater->mGridItemCounter<=18000&&
            IsNativeSourceWorld313(b)&&IsNativeSourceAdventureWorld342(b)&&!c->adventure.schedulerFailed,
            "Doom377 actual crater rejected the source world or lacked a real Doom birth"))return;
        if(!s.craterSeen)
        {
            s.craterSeen=true;s.crater=crater->mNetId;
            // A wave already present when the crater first appears is not a
            // post-blast birth. Require a genuinely later scheduler wave.
            s.blastWave=(std::max)(s.blastWave,int(c->adventure.wave));
            NetTrace("SMOKE_DOOM377_CRATER role=%s id=%u col=%d row=%d ticks=%d beforeWave=%d world313=1 world342=1 schedulerFailed=0",Role(a),s.crater,doomColumn,DoomRow(),crater->mGridItemCounter,s.blastWave);
        }
    }
    Zombie* z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&!z->mMindControlled)
    {
        const auto* d=GetNativeSourceZombieData(z);
        if(!Require(a,d&&z->mNetId&&d->instanceToken&&z->mFromWave>=1&&z->mFromWave<=c->adventure.maximumWaves,
            "Doom377 untyped or non-wave enemy leaked into natural source battle"))return;
        s.waves.insert(z->mFromWave);s.enemies.insert(d->instanceToken);
        if(s.craterSeen&&z->mFromWave>s.blastWave&&z->mFromWave>s.nextWave)
        {s.nextWave=z->mFromWave;NetTrace("SMOKE_DOOM377_NEXTWAVE role=%s before=%d wave=%d id=%u token=%u kind=%u schedulerFailed=0 naturalBirth=1",Role(a),s.blastWave,z->mFromWave,z->mNetId,d->instanceToken,d->kind);}
    }
}
// Optional victory-only fixture: genuine source actors at canonical defaults.
// No stats, balances, clocks, RNG, enemies, waves or world flags are written.
bool Defenses(LawnApp* a)
{
    if(!Victory())return true;auto* b=a->mBoard;const int rows=GetNativeFusionRowCount(b);
    if(a->NetIsHost()&&!s.defenseReady)
    {
        if(s.defenseBorn<rows*3)
        {
            const int row=s.defenseBorn/3,col=s.defenseBorn%3;
            NativePlantData d;d.owner=LawnNet::NET_SHARED_OWNER;
            if(b->mPlantRow[row]==PLANTROW_POOL&&!At(b,col,row,12))
            {d.kind=12;if(!Require(a,TrySpawnNativeFusionPlant(b,col,row,d)!=nullptr,"Doom377 genuine fixture Lily12 factory failed"))return false;}
            d.kind=1032;
            if(!Require(a,TrySpawnNativeFusionPlant(b,col,row,d)!=nullptr,"Doom377 genuine fixture Gatling1032 factory failed"))return false;
            ++s.defenseBorn;return false;
        }
        s.defenseReady=true;
    }
    for(int row=0;row<rows;++row)for(int col=0;col<3;++col)if(!At(b,col,row,1032))return false;
    if(!Barrier(a,"DEFENSES"))return false;
    if(!s.defenseReady) s.defenseReady=true;
    if(!Capture(a,"defense"))return false;
    if(!s.defenseLogged){s.defenseLogged=true;TraceBattle(a,"defense",true);}
    return true;
}
bool PlantDoom(LawnApp* a)
{
    auto* b=a->mBoard;auto* packet=DoomPacket(b);if(!Require(a,packet!=nullptr,"Doom377 selected normal Doom packet missing"))return false;
    s.packet=packet->mNetId;
    if(s.sunBefore<0){s.sunBefore=b->mSunMoney;s.price=b->GetSeedPacketCost(*packet);s.blastWave=GetNativeContext(b)->adventure.wave;}
    if(a->NetIsHost()&&s.input==0)
    {
        if(!packet->CanPickUp()||b->mCursorObject->mCursorType!=CURSOR_TYPE_NORMAL)return false;
        const auto* bank=b->mSeedBank;s.pickSamples=Samples(a);
        if(BoardClick(a,float(bank->mX+packet->mX+packet->mOffsetX+25),float(bank->mY+packet->mY+35)))s.input=1;return false;
    }
    if(a->NetIsHost()&&s.input==1)
    {
        const auto* cursor=b->mCursorObject;
        if(cursor->mCursorType!=CURSOR_TYPE_PLANT_FROM_BANK||cursor->mSeedBankIndex<0||cursor->mSeedBankIndex>=b->mSeedBank->mNumPackets||
            b->mSeedBank->mSeedPackets[cursor->mSeedBankIndex].mNetId!=s.packet)return false;
        if(BoardClick(a,float(b->GetCellCenterX(doomColumn,DoomRow())),float(b->GridToPixelY(doomColumn,DoomRow())+50)))s.input=2;return false;
    }
    if(!s.craterSeen)return false;
    if(!Require(a,s.price>0&&b->mSunMoney==s.sunBefore-s.price,"Doom377 Doom did not debit its real native Sun cost"))return false;
    return Capture(a,"crater")&&Barrier(a,"CRATER_"+std::to_string(s.crater));
}
void Speed(LawnApp* a)
{
    if(!a->NetIsHost()||!Victory()||!a->mBoard->mAllowSpeedMod||a->mBoard->GetSpeedValue(a->mBoard->mSpeedMod)>=2.5f||s.speedRequests>=3)return;
    if(s.speedAt&&GetTickCount()-s.speedAt<250)return;
    SDL_Event text{};text.type=SDL_EVENT_TEXT_INPUT;text.text.windowID=SDL_GetWindowID(a->mSDLWindow);text.text.text="e";
    if(Require(a,SDL_PushEvent(&text),"Doom377 native speed SDL input failed")){s.speedAt=GetTickCount();++s.speedRequests;}
}
Coin* Trophy(LawnApp* a)
{
    Coin* coin=nullptr;const auto& run=GetNativeContext(a->mBoard)->adventure.run;
    while(a->mBoard->IterateCoins(coin))if(IsNativeFusionAdventureTrophy273(coin,run))return coin;return nullptr;
}
bool NextChooser(LawnApp* a)
{
    const auto* c=GetNativeContext(a->mBoard);if(!c||c->adventure.run.level!=Level()+1)return false;
    const auto& v=c->adventure;auto* ui=a->mSeedChooserScreen;
    if(!Require(a,s.committed&&c->epoch!=s.epoch&&Same(v.profile,Profile(Level()+1))&&v.wave==0&&!v.schedulerFailed&&
        a->mPlayerInfo->mLevel==s.classicLevel&&a->mPlayerInfo->mFinishedAdventure==s.classicFinished&&
        (!a->NetIsClient()||Same(a->mNetManager->mConfig.mFusionSourceProfile,s.originalProfile)),
        "Doom377 earned next-level profile/epoch/Classic preservation differs"))return false;
    return ui&&ui->mNativeFusionChooser&&ui->mMouseVisible&&Capture(a,"next_chooser")&&Barrier(a,"NEXT_"+std::to_string(c->epoch));
}
}
namespace LawnNet
{
bool NetSmokeUpdateFusionDoom377(LawnApp* a)
{
    if(!Enabled("PVZ_COOP_SMOKE_FUSION_DOOM377"))return false;
    if(!a||!a->CoopSmokeActive()||!a->mNetManager||a->mCoopSmokeResultWritten)return true;
    if(!Require(a,Enabled("PVZ_COOP_SMOKE_FUSION_NATIVE")&&Enabled("PVZ_COOP_SMOKE_FUSION_SOURCE273")&&
        a->mCoopSmokeManifest.mScenario==NETSMOKE_SCENARIO_FUSION_VALIDATION&&(Level()==16||Level()==28),
        "Doom377 requires private two-peer native source16/28 fixture"))return true;
    if(!s.started)s.started=s.since=GetTickCount();
    if(GetTickCount()-s.started>(Victory()?900000U:180000U))
    {NetTrace("SMOKE_DOOM377_TIMEOUT role=%s stage=%d doom=%d crater=%d nextWave=%d",Role(a),s.stage,s.doomSeen,s.craterSeen,s.nextWave);a->CoopSmokeFail("Doom377 bounded natural scenario deadline");return true;}
    if(!a->mNetManager->IsActive())return true;a->mCoopSmokePeerReady=true;
    if(!s.stage)
    {
        if(a->NetIsHost()&&!s.configured){a->mNetManager->SetDifficulty(1);s.configured=true;}
        if(a->mNetManager->GetPlayerCount()!=2||(a->NetIsClient()&&!a->mNetManager->IsConnectedToHost())||a->mNetManager->GetDifficulty()!=1)return true;
        if(!Require(a,Slot(a)>=0&&Slot(a)<2&&a->mPlayerInfo,"Doom377 two-peer profile unavailable"))return true;
        if(s.classicLevel<0){s.classicLevel=a->mPlayerInfo->mLevel;s.classicFinished=a->mPlayerInfo->mFinishedAdventure;s.originalProfile=a->mNetManager->mConfig.mFusionSourceProfile;}
        if(a->NetIsClient()){if(Send(a,"D377_BEGIN"))Advance(a,1);return true;}
        if(!Has(a,1,"D377_BEGIN"))return true;
        int unlock=0;if(!Require(a,Same(s.originalProfile,Profile(Level()))&&TryGetFusionSourceBaseUnlock272(11,unlock)&&unlock<Level()&&
            a->StartFusionSourceAdventure(Level(),true),"Doom377 private legal Doom profile/startup rejected"))return true;
        NetTrace("SMOKE_DOOM377_BOOT level=%d profileFixture=1 earnedInitialProfile=0 disableTutorial=1 DoomUnlockCompleted=%d",Level(),unlock);Advance(a,1);return true;
    }
    const auto* c=GetNativeContext(a->mBoard);
    if(s.stage==9&&c&&c->epoch!=s.epoch)
    {
        if(NextChooser(a)){NetTrace("SMOKE_DOOM377_COMPLETE role=%s level=%d craterNextWave=Passed fullNaturalVictory=Passed trophyClientClick=1 profileEarned=1 defenseFactoryFixture=1 economyAcceptance=NotExecuted HPWrites=0 clockWrites=0 RNGWrites=0",Role(a),Level());a->CoopSmokeWriteResult(true,nullptr);}return true;
    }
    if(!a->mBoard||!World(a))return true;
    if(s.stage>=3){if(!s.packet)if(auto* p=DoomPacket(a->mBoard))s.packet=p->mNetId;Observe(a);if(a->mCoopSmokeResultWritten)return true;}
    if(s.stage==1){if(Choose(a))Advance(a,2);}
    else if(s.stage==2)
    {
        if(c->selection.State().phase!=FusionBankPhase::Choosing){Advance(a,3);return true;}
        auto* ui=a->mSeedChooserScreen;auto* button=ui?ui->mStartButton:nullptr;if(!button||button->mDisabled||button->mBtnNoDraw||ui->mSeedsInFlight)return true;
        const float x=button->mX+button->mWidth*.5f,y=button->mY+button->mHeight*.5f;
        if(!button->IsMouseOver()){SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=x;m.motion.y=y;Require(a,SDL_PushEvent(&m),"Doom377 Ready hover failed");}
        else if(Click(a,x,y))Advance(a,3);
    }
    else if(s.stage==3)
    {
        if(c->selection.State().phase!=FusionBankPhase::Playing||a->mSeedChooserScreen||a->mGameScene!=SCENE_PLAYING)return true;
        if(!Defenses(a))return true;
        auto* packet=DoomPacket(a->mBoard);if(!Require(a,packet!=nullptr,"Doom377 prepared normal Doom packet missing"))return true;
        s.packet=packet->mNetId;
        // Both peers capture the real pre-purchase balance before the host
        // can leave this barrier and enqueue any placement input.
        if(s.sunBefore<0){s.sunBefore=a->mBoard->mSunMoney;s.price=a->mBoard->GetSeedPacketCost(*packet);s.blastWave=c->adventure.wave;}
        if(Barrier(a,"PLAYING"))Advance(a,4);
    }
    else if(s.stage==4){if(PlantDoom(a))Advance(a,5);}
    else if(s.stage==5)
    {
        if(s.nextWave<=s.blastWave||!Capture(a,"nextwave")||!Barrier(a,"NEXTWAVE"))return true;
        if(!Victory()){NetTrace("SMOKE_DOOM377_COMPLETE role=%s level=%d craterNextWave=Passed fullNaturalVictory=NotExecuted trophy=NotExecuted defenseFactoryFixture=0 actorWrites=0 clockWrites=0 RNGWrites=0",Role(a),Level());a->CoopSmokeWriteResult(true,nullptr);return true;}
        NetTrace("SMOKE_DOOM377_DEFENSE role=%s level=%d genuineGatling1032=%d supportLily12=%d noStatOverrides=1 economyAcceptance=NotExecuted",Role(a),Level(),GetNativeFusionRowCount(a->mBoard)*3,Level()==28?6:0);Advance(a,6);
    }
    else if(s.stage==6)
    {
        Speed(a);
        if(!s.diagnostic||GetTickCount()-s.diagnostic>5000){s.diagnostic=GetTickCount();NetTrace("SMOKE_DOOM377_BATTLE role=%s wave=%u/%u observed=%zu enemies=%d over=%d",Role(a),c->adventure.wave,c->adventure.maximumWaves,s.enemies.size(),a->NetIsHost()?c->adventureEnemyCount:-1,c->adventure.run.over);TraceBattle(a,"battle",false);}
        if(!c->adventure.run.over)return true;
        if(!Require(a,c->adventure.wave==c->adventure.maximumWaves&&s.waves.size()==c->adventure.maximumWaves&&
            (!a->NetIsHost()||(c->adventureEnemyCount==0&&c->adventureEnemies.empty()))&&!c->adventure.run.rewardCollected,
            "Doom377 trophy appeared without all natural waves/final source enemy retirement"))return true;
        NetTrace("SMOKE_DOOM377_LAST_ENEMY role=%s waves=%u observedWaves=%zu enemies=%zu realFinalRetirement=1 schedulerFailed=0",Role(a),c->adventure.maximumWaves,s.waves.size(),s.enemies.size());Advance(a,7);
    }
    else if(s.stage==7)
    {
        auto* coin=Trophy(a);if(!coin||!coin->mHitGround)return true;s.trophy={c->adventure.run.trophyNetId,c->adventure.run.trophyToken};
        if(!Require(a,s.trophy.id&&s.trophy.token,"Doom377 real trophy lacks its canonical identity"))return true;
        if(Capture(a,"trophy")&&Barrier(a,"TROPHY_"+std::to_string(s.trophy.id)+"_"+std::to_string(s.trophy.token)))Advance(a,8);
    }
    else if(s.stage==8)
    {
        if(a->NetIsClient()&&!s.clicked)
        {auto* coin=Trophy(a);if(coin&&coin->mHitGround&&a->mBoard->mCursorObject->mCursorType==CURSOR_TYPE_NORMAL&&BoardClick(a,coin->mPosX+coin->mWidth*.5f,coin->mPosY+coin->mHeight*.5f))
            {s.clicked=true;NetTrace("SMOKE_DOOM377_TROPHY_INPUT role=client id=%u token=%u actualSDL=1 authenticatedCommand=AdventureRewardCollect",s.trophy.id,s.trophy.token);}return true;}
        if(!c->adventure.run.rewardCollected)return true;
        if(!Require(a,Same(c->adventure.profile,Profile(Level()+1)),"Doom377 real client trophy click did not earn progression exactly once"))return true;
        s.committed=true;
        if(Capture(a,"trophy_clicked")){NetTrace("SMOKE_DOOM377_COMMIT role=%s trophy=%u token=%u frontier=%u rewardTicks=%u",Role(a),s.trophy.id,s.trophy.token,c->adventure.profile.frontierLevel,c->adventure.run.rewardTicks);Advance(a,9);}
    }
    return true;
}
}
