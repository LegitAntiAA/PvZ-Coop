#include "NetFusionPuff280Smoke.h"
#include "../../LawnApp.h"
#include "NetManager.h"
#include "NetCommon.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../Projectile.h"
#include "../Coin.h"
#include "../MessageWidget.h"
#include "../SeedPacket.h"
#include "../CursorObject.h"
#include "../Cutscene.h"
#include "../System/PlayerInfo.h"
#include "../Widget/SeedChooserScreen.h"
#include "../Widget/GameButton.h"
#include "../Fusion/FusionNative.h"
#include "../Fusion/FusionNativePlacement.h"
#include "../Fusion/FusionNativeBase41Bridge.h"
#include "../Fusion/FusionNativeAdventure273.h"
#include "../Fusion/FusionNativeZombies.h"
#include "../Fusion/FusionNativeDayZombie273.h"
#include "../Fusion/FusionNativeVisual.h"
#include "../../Resources.h"
#include "../../Sexy.TodLib/Reanimator.h"
#include "../../SexyAppFramework/ScrollbarWidget.h"
#include "../../SexyAppFramework/DDInterface.h"
#include "../../SexyAppFramework/Image.h"
#include <array>
#include <vector>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <algorithm>
#include <map>
#include <set>
#include <string>

namespace
{
using namespace LawnFusion;using LawnNet::NetTrace;
struct Ref {uint16_t id=0;uint32_t token=0,localUID=0;};
struct State
{
    int stage=0,waiting=0,input=0,classicLevel=-1,classicFinished=-1;
    uint32_t started=0,since=0,chat=0,wheel=0,epoch=0,samples=0,introStart=0,introLast=0,diagnostic=0;
    unsigned introChecks=0;bool born=false,paused=false,logged=false;
    Ref actor;std::array<Ref,2> plants{};std::array<bool,2> ready{},cooldown{};
    std::map<uint16_t,uint32_t> shots;uint16_t proposedShot=0;
    std::set<std::string> frames;std::map<std::string,int> draws;
}s;
bool Enabled(const char* k){const auto* v=std::getenv(k);return v&&std::strcmp(v,"1")==0;}
bool Night(){return Enabled("PVZ_COOP_SMOKE_FUSION_PUFF280_NIGHT281");}
struct NightState
{
    std::array<Ref,3> stack{},mixed{};unsigned messages=0;
    int playingTick=-1,introTick=-1,stackTick=-1,mixTick=-1,readyTick=-1;
    uint32_t playingAt=0;bool stackLogged=false,mixedLogged=false,completionObserved=false;
    float initialCountdown=0;
}night;
int Slot(LawnApp* a){return a->mNetManager->GetMySlot();}
const char* Role(LawnApp* a){return a->NetIsHost()?"host":"client";}
uint32_t Samples(LawnApp* a){return a->NetIsHost()?a->mCoopSmokeSnapshotsSent:a->mCoopSmokeSnapshotsApplied;}
bool Require(LawnApp* a,bool v,const char* why){if(!v)a->CoopSmokeFail(why);return v;}
void Advance(LawnApp* a,int stage)
{s.stage=stage;s.input=0;s.since=GetTickCount();NetTrace("SMOKE_PUFF280_STAGE role=%s stage=%d epoch=%u",Role(a),stage,s.epoch);}
std::string Tag(const std::string& value){return "P280_"+std::to_string(s.epoch)+"_"+value;}
std::string Id(const Ref& ref){return std::to_string(ref.id)+"_"+std::to_string(ref.token);}
bool Has(LawnApp* a,int slot,const std::string& tag)
{for(const auto& l:a->mNetManager->mChatLines)if(l.mSlot==slot&&l.mText==tag)return true;return false;}
bool Send(LawnApp* a,const std::string& tag)
{
    if(!Require(a,tag.size()<=LawnNet::NET_MAX_CHAT_CHARS,"Puff280 proof exceeds chat limit"))return false;
    if(Has(a,Slot(a),tag))return true;if(s.chat&&GetTickCount()-s.chat<850)return false;
    s.chat=GetTickCount();a->mNetManager->SendChat(tag);return Has(a,Slot(a),tag);
}
bool Barrier(LawnApp* a,const std::string& value)
{const auto tag=Tag(value);Send(a,tag);return Has(a,0,tag)&&Has(a,1,tag);}
bool Click(LawnApp* a,float x,float y,bool click=true)
{
    SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=x;m.motion.y=y;
    if(!click)return Require(a,SDL_PushEvent(&m),"Puff280 SDL hover failed");
    SDL_Event d{};d.type=SDL_EVENT_MOUSE_BUTTON_DOWN;d.button.windowID=m.motion.windowID;d.button.button=SDL_BUTTON_LEFT;d.button.clicks=1;d.button.down=true;d.button.x=x;d.button.y=y;
    SDL_Event u=d;u.type=SDL_EVENT_MOUSE_BUTTON_UP;u.button.down=false;
    return Require(a,SDL_PushEvent(&m)&&SDL_PushEvent(&d)&&SDL_PushEvent(&u),"Puff280 SDL click failed");
}
bool BoardClick(LawnApp* a,float x,float y)
{return Click(a,x+a->mBoard->mX+a->mDDInterface->mWideScreenOffsetX,y+a->mBoard->mY+a->mDDInterface->mWideScreenOffsetY);}
bool Escape(LawnApp* a)
{
    SDL_Event d{};d.type=SDL_EVENT_KEY_DOWN;d.key.windowID=SDL_GetWindowID(a->mSDLWindow);d.key.key=SDLK_ESCAPE;d.key.down=true;
    SDL_Event u=d;u.type=SDL_EVENT_KEY_UP;u.key.down=false;
    return Require(a,SDL_PushEvent(&d)&&SDL_PushEvent(&u),"Puff280 SDL pause failed");
}
bool Capture(LawnApp* a,const char* suffix)
{
    const auto name="fusion_puff280_"+std::string(Night()?"night_":"")+suffix;if(s.frames.contains(name))return true;
    if(!s.draws.contains(name))s.draws[name]=a->mDrawCount;const int draw=s.draws[name]+2;
    if(!a->CoopSmokeEnsureFreshFrameAfterDraw(draw))return false;
    if(!Require(a,a->CoopSmokeCaptureFrame(name.c_str()),"Puff280 fresh BMP failed"))return false;
    s.frames.insert(name);NetTrace("SMOKE_PUFF280_RENDER role=%s frame=%s requestedDraw=%d capturedDraw=%d",Role(a),name.c_str(),draw,a->mCoopSmokeFrameDrawCount);return true;
}
bool Profile(const FusionAdventureProfile273& p){return p.completedLevels==511&&p.cycle==1&&p.frontierLevel==10;}
bool NightWorld(LawnApp* a)
{
    auto* b=a->mBoard;const auto* c=GetNativeContext(b);if(!c||!c->adventure.enabled)return false;const auto& v=c->adventure;
    int waves=0;
    if(!Require(a,TryGetFusionSourceAdventureWaves272(10,1,waves)&&IsNativeSourceAdventure273(b)&&!c->validation&&!a->mFusionRuntime&&
        v.run.level==10&&v.run.cycle==1&&!v.run.replay&&!v.run.over&&!v.schedulerFailed&&v.maximumWaves==waves&&v.sourceDifficulty==2&&
        Profile(v.profile)&&Profile(a->mNetManager->mConfig.mFusionSourceProfile)&&c->money==3000&&
        b->mBackground==BACKGROUND_2_NIGHT&&b->GetColumnCount()==10&&GetNativeFusionRowCount(b)==5&&b->mGridItems.mSize==0&&
        a->mPlayerInfo&&a->mPlayerInfo->mLevel==s.classicLevel&&a->mPlayerInfo->mFinishedAdventure==s.classicFinished,
        "Puff280 Night10 source world/economy/no-Classic-graves/profile differs"))return false;
    for(int row=0;row<5;++row)if(!Require(a,b->mPlantRow[row]==PLANTROW_NORMAL,"Puff280 Night has non-grass row"))return false;
    if(!s.epoch)s.epoch=c->epoch;return Require(a,s.epoch==c->epoch,"Puff280 Night epoch changed");
}
bool World(LawnApp* a)
{
    if(Night())return NightWorld(a);
    auto* b=a->mBoard;const auto* c=GetNativeContext(b);if(!c||!c->adventure.enabled)return false;const auto& v=c->adventure;
    if(!Require(a,IsNativeSourceAdventure273(b)&&!c->validation&&!a->mFusionRuntime&&v.run.level==9&&v.run.cycle==1&&v.run.replay&&
        !v.run.tutorial.active&&!v.run.tutorial.stage&&!v.run.over&&!v.schedulerFailed&&v.maximumWaves==30&&v.sourceDifficulty==2&&
        Profile(v.profile)&&Profile(a->mNetManager->mConfig.mFusionSourceProfile)&&c->money==3000&&
        b->mBackground==BACKGROUND_1_DAY&&b->GetColumnCount()==10&&GetNativeFusionRowCount(b)==5&&
        a->mPlayerInfo&&a->mPlayerInfo->mLevel==s.classicLevel&&a->mPlayerInfo->mFinishedAdventure==s.classicFinished,
        "Puff280 isolated replay9 native world/profile differs"))return false;
    if(!s.epoch)s.epoch=c->epoch;return Require(a,s.epoch==c->epoch,"Puff280 epoch changed");
}
SeedPacket* Packet(Board* b,int owner)
{for(int i=0;i<b->mSeedBank->mNumPackets;++i){auto* p=&b->mSeedBank->mSeedPackets[i];if(const auto* d=GetNativePacketData(p);d&&d->owner==owner&&d->kind==6&&d->isExtra==(owner==1))return p;}return nullptr;}
bool PacketRules(LawnApp* a,int owner)
{
    auto* p=Packet(a->mBoard,owner);const auto* d=GetNativePacketData(p);
    return Require(a,p&&d&&d->price==(Night()?(owner?25:0):(owner?175:75))&&std::abs(d->rechargeSeconds-7.5f)<.0001f,
        "Puff280 scene normal/extra price or CD7.5 metadata differs");
}
bool Choose(LawnApp* a)
{
    auto* b=a->mBoard;const auto* c=GetNativeContext(b);auto* q=a->mSeedChooserScreen;
    if(!q||!q->mNativeFusionChooser||!q->mMouseVisible||q->mSeedsInFlight||!b->mCutScene->mSeedChoosing)return false;
    const auto& bank=c->selection.State();const int slot=Slot(a);const uint16_t wanted[]={6,0,1,2,3};
    if(!Require(a,bank.activeMask==3&&bank.targetCount==10&&bank.quotas[0]==5&&bank.quotas[1]==5,"Puff280 native chooser quota differs"))return false;
    int own=0;for(const auto& p:bank.packets)if(p.owner==slot)
    {if(!Require(a,own<5&&p.kind==wanted[own]&&p.isExtra==(slot==1),"Puff280 native chooser selection differs"))return false;++own;}
    if(own<s.waiting)return false;
    if(own<5)
    {
        int dense=-1;for(size_t i=0;i<c->eligible.size();++i)if(c->eligible[i].kind==wanted[own]&&c->eligible[i].isExtra==(slot==1))dense=int(i);
        if(!Require(a,dense>=0,"Puff280 source-completed9 normal/extra Puff unavailable"))return false;
        int x=0,y=0;q->GetSeedPositionInChooser(dense,x,y);const float cy=float(y+35-int(q->mScrollbar->mScrollValue));
        if(cy<158||cy>493)
        {
            if(s.wheel&&GetTickCount()-s.wheel<250)return false;s.wheel=GetTickCount();
            SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=float(q->mX+300);m.motion.y=float(q->mY+300);
            SDL_Event w{};w.type=SDL_EVENT_MOUSE_WHEEL;w.wheel.windowID=m.motion.windowID;w.wheel.y=cy<158?1.f:-1.f;
            Require(a,SDL_PushEvent(&m)&&SDL_PushEvent(&w),"Puff280 chooser scroll failed");return false;
        }
        if(std::abs(q->mScrollAmount)<=.05f&&Click(a,float(q->mX+x+25),float(q->mY)+cy))s.waiting=own+1;return false;
    }
    if(bank.packets.size()!=10||!PacketRules(a,0)||!PacketRules(a,1))return false;
    int rank=-1;for(int i=0;i<b->mSeedBank->mNumPackets;++i)
    {const int next=LawnNet::NetSeedBankOwnerRank(slot,b->mSeedBank->mSeedPackets[i].mNetOwnerSlot);if(!Require(a,next>=rank,"Puff280 native own-first bank differs"))return false;rank=next;}
    return Capture(a,"chooser")&&Barrier(a,"CHOOSER");
}
bool Actor(LawnApp* a)
{
    auto* b=a->mBoard;
    if(a->NetIsHost()&&!s.born)
    {
        if(!Require(a,b->mPlants.mSize==0&&b->mZombies.mSize==0&&b->mSunMoney==500,"Puff280 actor fixture is not a fresh opening"))return false;
        NativeSourceZombieSpawnRequest request;request.kind=107;request.row=0;request.fromWave=0;request.positioned=true;request.shadowX=float(b->GetCellCenterX(9,0));
        auto* z=SpawnNativeSourceZombie(b,request);const auto* d=GetNativeSourceZombieData(z);
        if(!Require(a,z&&d&&d->kind==107,"Puff280 genuine initial107 factory rejected"))return false;s.born=true;
        NetTrace("SMOKE_PUFF280_INITIAL kind=107 row=0 fromWave=0 shadowBirthX=%.6f acquisition=NotClaimed postBirthWrites=0",request.shadowX);
    }
    Zombie* z=nullptr;Zombie* p=nullptr;while(b->IterateZombies(p))if(const auto* d=GetNativeSourceZombieData(p);d&&d->kind==107){z=p;break;}
    if(!z)return false;const auto* d=GetNativeSourceZombieData(z);const auto* day=GetNativeDayZombie273(z);
    if(!Require(a,d&&day&&z->mNetId&&d->instanceToken&&z->mRow==0&&z->mFromWave==0&&z->mNetGhost==a->NetIsClient()&&
        z->mBodyMaxHealth==270&&z->mHelmMaxHealth==1100&&!GetNativeContext(b)->dayZombies273.empty(),
        "Puff280 actual107/Day frame context differs"))return false;
    if(!s.actor.id)s.actor={z->mNetId,d->instanceToken,b->mZombies.DataArrayGetID(z)};
    if(!Require(a,z->mNetId==s.actor.id&&d->instanceToken==s.actor.token&&b->mZombies.DataArrayGetID(z)==s.actor.localUID,
        "Puff280 initial107 full generation changed"))return false;
    return Capture(a,"day_actor")&&Barrier(a,"ACTOR_"+Id(s.actor));
}
Plant* Puff(Board* b,int owner)
{
    Plant* p=nullptr;while(b->IteratePlants(p))if(p->mPlantCol==7+owner&&p->mRow==0)
        if(const auto* d=GetNativePlantData(p);d&&d->kind==6)return p;return nullptr;
}
bool PlantPuff(LawnApp* a,int owner)
{
    auto* b=a->mBoard;if(!PacketRules(a,owner))return false;auto* packet=Packet(b,owner);
    if(Slot(a)==owner&&s.input==0)
    {
        if(!packet->CanPickUp()||b->mCursorObject->mCursorType!=CURSOR_TYPE_NORMAL)return false;
        s.ready[size_t(owner)]=true;
        if(BoardClick(a,float(b->mSeedBank->mX+packet->mX+packet->mOffsetX+25),float(b->mSeedBank->mY+packet->mY+35)))s.input=1;return false;
    }
    if(Slot(a)==owner&&s.input==1)
    {
        const auto* cursor=b->mCursorObject;
        if(cursor->mCursorType!=CURSOR_TYPE_PLANT_FROM_BANK||cursor->mSeedBankIndex<0||cursor->mSeedBankIndex>=b->mSeedBank->mNumPackets||
            b->mSeedBank->mSeedPackets[cursor->mSeedBankIndex].mNetId!=packet->mNetId)return false;
        if(BoardClick(a,float(b->GetCellCenterX(7+owner,0)),float(b->GridToPixelY(7+owner,0)+50)))s.input=2;return false;
    }
    auto* p=Puff(b,owner);if(!p)return false;const auto* d=GetNativePlantData(p);
    if(!Require(a,p->mNetId&&d->instanceToken&&p->mSeedType==SEED_PUFFSHROOM&&!p->mIsAsleep&&p->mWakeUpCounter==0&&p->mIsOnBoard&&
        p->mNetGhost==a->NetIsClient()&&p->mPlantMaxHealth==300&&p->mPlantHealth<=300&&d->owner==owner&&d->packetId==packet->mNetId&&
        d->firstParent==kFusionNoPlant&&d->secondParent==kFusionNoPlant&&!d->randomOrigin&&
        b->mSunMoney==(owner?250:425)&&!GetNativeContext(b)->dayZombies273.empty(),"Puff280 real purchase/awake carrier/owner/HP/Sun differs"))return false;
    if(!s.plants[size_t(owner)].id)
    {
        s.plants[size_t(owner)]={p->mNetId,d->instanceToken,b->mPlants.DataArrayGetID(p)};
        NetTrace("SMOKE_PUFF280_PLANT role=%s owner=%d id=%u token=%u localUID=%u kind=6 extra=%d price=%d sun=%d hp=%d maxHP=%d awake=1 dayContextBeforeBirth=1",
            Role(a),owner,p->mNetId,d->instanceToken,s.plants[size_t(owner)].localUID,owner,owner?175:75,b->mSunMoney,p->mPlantHealth,p->mPlantMaxHealth);
    }
    const auto& ref=s.plants[size_t(owner)];
    if(!Require(a,p->mNetId==ref.id&&d->instanceToken==ref.token&&b->mPlants.DataArrayGetID(p)==ref.localUID,"Puff280 paid actor full generation changed"))return false;
    if(packet->mRefreshing&&packet->mRefreshTime==750&&packet->mRefreshCounter>=0&&packet->mRefreshCounter<750)s.cooldown[size_t(owner)]=true;
    if(!s.cooldown[size_t(owner)])return false;
    return Barrier(a,"PLANT_"+std::to_string(owner)+"_"+Id(ref));
}
void ObserveShots(LawnApp* a)
{
    auto* b=a->mBoard;Projectile* p=nullptr;while(b->IterateProjectiles(p))if(const auto* d=GetNativeProjectileData(p);d&&d->kind==9)
    {
        if(!Require(a,p->mNetId&&d->damage==20&&!d->sunOnHit&&!d->isZombieBullet&&p->mProjectileType==PROJECTILE_PUFF&&p->mMotionType==MOTION_PUFF&&
            p->mNetGhost==a->NetIsClient()&&std::isfinite(p->mPosX)&&std::isfinite(p->mPosY),"Puff280 natural projectile9 tuple differs"))return;
        if(!s.shots.contains(p->mNetId))
        {s.shots[p->mNetId]=b->mProjectiles.DataArrayGetID(p);NetTrace("SMOKE_PUFF280_SHOT role=%s epoch=%u id=%u localUID=%u kind=9 damage=20 motion=%d natural=1 wireHostToken=NotPresent",Role(a),s.epoch,p->mNetId,s.shots[p->mNetId],int(p->mMotionType));}
    }
}
bool VisibleShot(LawnApp* a)
{
    // Source9 intentionally reuses the real native PUFF artwork/Draw, not an
    // embedded source model. Its native sprite centre is pos +half a cel;
    // the source-model node query does not apply to this carrier.
    auto* image=Sexy::IMAGE_PUFFSHROOM_PUFF1;
    if(!Require(a,image&&image->GetCelWidth()>0&&image->GetCelHeight()>0,"Puff280 actual native Puff artwork unavailable"))return false;
    auto* b=a->mBoard;Projectile* p=nullptr;
    while(b->IterateProjectiles(p))if(const auto* d=GetNativeProjectileData(p);d&&d->kind==9)
    {
        const float x=p->mPosX+image->GetCelWidth()*.5f+b->mX+a->mDDInterface->mWideScreenOffsetX;
        const float y=p->mPosY+p->mPosZ+image->GetCelHeight()*.5f+b->mY+a->mDDInterface->mWideScreenOffsetY;
        if(p->mFrame>=0&&p->mFrame<image->mNumCols&&std::isfinite(x)&&std::isfinite(y)&&
            x>=8&&x<a->mWidth-16&&y>=0&&y<a->mHeight-16)return true;
    }
    return false;
}
bool ShotProof(LawnApp* a)
{
    const auto prefix=Tag("SHOT_");
    if(a->NetIsHost()&&!s.proposedShot&&!s.shots.empty())s.proposedShot=s.shots.begin()->first;
    if(a->NetIsHost()&&s.proposedShot)Send(a,prefix+std::to_string(s.proposedShot));
    for(const auto& line:a->mNetManager->mChatLines)if(line.mSlot==0&&line.mText.starts_with(prefix))
    {
        const auto value=line.mText.substr(prefix.size());unsigned id=0;const auto parsed=std::from_chars(value.data(),value.data()+value.size(),id);
        if(!Require(a,parsed.ec==std::errc{}&&parsed.ptr==value.data()+value.size()&&id&&id<=65535&&(!s.proposedShot||s.proposedShot==id),"Puff280 malformed/conflicting shot proof"))return false;
        s.proposedShot=uint16_t(id);
    }
    if(!s.proposedShot||!s.shots.contains(s.proposedShot))return false;
    return Barrier(a,"OBSERVED_"+std::to_string(s.proposedShot));
}
bool NightSky(LawnApp* a)
{
    auto* b=a->mBoard;const auto* c=GetNativeContext(b);
    if(!Require(a,c->adventureSkySunTicks==750&&b->mSunCountDown==750&&b->mNumSunsFallen==0,
        "Puff280 Night advanced a source sky-Sun clock/count"))return false;
    Coin* coin=nullptr;while(b->IterateCoins(coin))if(coin->IsSun()&&
        (coin->mCoinMotion==COIN_MOTION_FROM_SKY||coin->mCoinMotion==COIN_MOTION_FROM_SKY_SLOW))
        return Require(a,false,"Puff280 Night created an actual sky Sun; producer Sun is allowed");
    return true;
}
bool NightAdvice(LawnApp* a)
{
    const auto& t=GetNativeContext(a->mBoard)->adventure.run.tutorial;SexyString text;unsigned bit=0;
    switch(t.message)
    {
    case FusionAdventureMessage273::None:return true;
    case FusionAdventureMessage273::PuffIntro:text=_S("Малый Пыхтун очень важен ночью (туториал)");bit=1;break;
    case FusionAdventureMessage273::PuffStack:text=_S("В одну клетку помещаются 3 Малых Пыхтуна");bit=2;break;
    case FusionAdventureMessage273::PuffMix:text=_S("Фьюжн внутрь «поселения» пыхтунов даёт сразу тройной фьюжн");bit=4;break;
    case FusionAdventureMessage273::PuffReady:text=_S("Высаживайте растения и защищайтесь от зомби!");bit=8;break;
    default:return Require(a,false,"Puff280 Night received an unrelated tutorial message");
    }
    if(!t.messageTicks)return true;const auto* w=a->mBoard->mAdvice;
    if(!Require(a,w&&w->mLabel==text&&w->mDuration>0&&w->mDisplayTime==FusionAdventureMessageDuration273(t.message),
        "Puff280 Night native Advice differs from replicated source message"))return false;
    if(!(night.messages&bit))
    {
        const int tick=a->mBoard->mMainCounter;
        NetTrace("SMOKE_PUFF280_NIGHT_MESSAGE role=%s stage=%u message=%u ticks=%u timer=%u nativeTick=%d nativeAdvice=1",
            Role(a),unsigned(t.stage),unsigned(t.message),unsigned(t.messageTicks),unsigned(t.timerTicks),tick);
        if(bit==1)night.introTick=tick;else if(bit==2)night.stackTick=tick;
        else if(bit==4)night.mixTick=tick;else night.readyTick=tick;
    }
    night.messages|=bit;return true;
}
bool NightPlants(LawnApp* a,uint16_t kind,std::array<Ref,3>& refs)
{
    auto* b=a->mBoard;std::array<Plant*,3> plants{};int count=0;Plant* p=nullptr;
    while(b->IteratePlants(p))
    {
        if(!Require(a,count<3,"Puff280 Night gained an unrelated fourth live plant"))return false;
        plants[size_t(count++)]=p;
    }
    if(!Require(a,count==3,"Puff280 Night source demonstration does not have exactly three plants"))return false;
    std::sort(plants.begin(),plants.end(),[](const Plant* x,const Plant* y){return x->mNetId<y->mNetId;});
    const auto* def=FusionFindPlant(kind);
    for(size_t i=0;i<plants.size();++i)
    {
        p=plants[i];const auto* d=GetNativePlantData(p);const auto uid=b->mPlants.DataArrayGetID(p);
        if(!Require(a,def&&d&&d->kind==kind&&p->mNetId&&d->instanceToken&&p->mPlantCol==2&&p->mRow==2&&
            p->mSeedType==GetNativeSeedForPlant(kind)&&p->mNetGhost==a->NetIsClient()&&p->mIsOnBoard&&!p->mIsAsleep&&!p->mWakeUpCounter&&
            p->mPlantMaxHealth==def->maxHealth&&p->mPlantHealth>0&&p->mPlantHealth<=p->mPlantMaxHealth&&
            d->owner==LawnNet::NET_SHARED_OWNER&&!d->packetId&&!d->randomOrigin&&
            d->firstParent==(kind==6?kFusionNoPlant:uint16_t(6))&&d->secondParent==(kind==6?kFusionNoPlant:uint16_t(1))&&
            a->ReanimationTryToGet(p->mBodyReanimID)&&(!a->NetIsHost()||d->instanceToken==uid),
            "Puff280 Night source factory/cell/awake/HP/default/provenance differs"))return false;
        if(!refs[i].id)refs[i]={p->mNetId,d->instanceToken,uid};
        if(!Require(a,refs[i].id==p->mNetId&&refs[i].token==d->instanceToken&&refs[i].localUID==uid,
            "Puff280 Night replaced an observed exact native generation"))return false;
    }
    return true;
}
std::string NightDigest(const std::array<Ref,3>& refs)
{
    LawnNet::NetBuffer data;for(const auto& r:refs){data.WriteU16(r.id);data.WriteU32(r.token);}
    char digest[16];sprintf_s(digest,"%08x",LawnNet::NetFnv1a32(data.Data(),data.Size()));return digest;
}
bool UpdateNight(LawnApp* a)
{
    auto* b=a->mBoard;const auto* c=GetNativeContext(b);const auto& t=c->adventure.run.tutorial;const auto phase=c->selection.State().phase;
    if(!NightSky(a)||!NightAdvice(a))return true;
    if(phase==FusionBankPhase::Playing&&night.playingTick<0)
    {night.playingTick=b->mMainCounter;night.playingAt=GetTickCount();}
    if(!t.active&&t.stage==3)
    {
        if(!night.completionObserved)
        {
            night.completionObserved=true;night.initialCountdown=c->adventure.countdown;
            if(a->NetIsHost()&&!Require(a,night.initialCountdown>=0&&night.initialCountdown<=5.f,
                "Puff280 Night TutorOver did not enter the source five-second wave gate"))return true;
        }
        // Pause at the actual completion edge, independent of BMP/chat timing.
        // Normal wave actors are allowed if presentation catches this later.
        if(a->NetIsHost()&&!s.paused)s.paused=Escape(a);
    }
    if(s.stage==3)
    {
        if(phase==FusionBankPhase::Intro)
        {if(!s.introStart)s.introStart=GetTickCount();s.introLast=GetTickCount();++s.introChecks;return true;}
        if(phase!=FusionBankPhase::Playing||a->mSeedChooserScreen||a->mGameScene!=SCENE_PLAYING)return true;
        NativeFieldView277 field;
        if(!QueryNativeFusionField277(b,field)||!field.artReady)return true;
        if(!Require(a,s.introChecks>=10&&s.introLast-s.introStart>=1000&&t.active&&b->mSunMoney==150&&
            field.background==BACKGROUND_2_NIGHT&&field.sourceSelected,"Puff280 Night native intro/source backdrop differs"))return true;
        NetTrace("SMOKE_PUFF280_NIGHT_ECONOMY role=%s initialSun=%d sourceMoney=%d normalPrice=0 extraPrice=25 CDSeconds=7.5 packetMetadata=1 purchases=0 sourceBackdrop=1 noClassicGraves=1",
            Role(a),b->mSunMoney,c->money);
        Advance(a,4);
    }
    else if(s.stage==4)
    {
        if(t.stage<2)return true;
        if(!Require(a,t.stage==2&&t.active,"Puff280 Night missed the actual three-Puff source stage")||!NightPlants(a,6,night.stack))return true;
        if(a->NetIsHost()&&!Require(a,night.introTick>=0&&night.stackTick-night.introTick>=399,"Puff280 Night skipped the first four-second source timer"))return true;
        if(!night.stackLogged)
        {night.stackLogged=true;NetTrace("SMOKE_PUFF280_NIGHT_STACK role=%s ids=%u,%u,%u tokens=%u,%u,%u localUIDs=%u,%u,%u kinds=6,6,6 column=2 row=2 sharedDefault=1 fixtureFactoryCalls=0",
            Role(a),night.stack[0].id,night.stack[1].id,night.stack[2].id,night.stack[0].token,night.stack[1].token,night.stack[2].token,
            night.stack[0].localUID,night.stack[1].localUID,night.stack[2].localUID);}
        if(Capture(a,"stack")&&Barrier(a,"NIGHT_STACK_"+NightDigest(night.stack)))Advance(a,5);
    }
    else if(s.stage==5)
    {
        if(t.stage<3)return true;if(!NightPlants(a,1031,night.mixed))return true;
        for(const auto& old:night.stack)
        {
            if(!Require(a,old.id&&old.token&&old.localUID,"Puff280 Night mixed without observing original three generations"))return true;
            for(const auto& fresh:night.mixed)if(!Require(a,old.id!=fresh.id&&old.token!=fresh.token,"Puff280 Night reused an original Puff identity during fusion"))return true;
            if(b->mPlants.DataArrayTryToGet(old.localUID))return true; // Await actual retirement, not a guessed mDead bit.
        }
        if(a->NetIsHost()&&!Require(a,night.stackTick>=0&&night.mixTick-night.stackTick>=399,"Puff280 Night skipped the second four-second source timer"))return true;
        if(!night.mixedLogged)
        {night.mixedLogged=true;NetTrace("SMOKE_PUFF280_NIGHT_MIXED role=%s ids=%u,%u,%u tokens=%u,%u,%u kinds=1031,1031,1031 parents=6/1 sharedDefault=1 oldFullGenerationsRetired=3 sharedMultiPuff=1 fixtureFactoryCalls=0",
            Role(a),night.mixed[0].id,night.mixed[1].id,night.mixed[2].id,night.mixed[0].token,night.mixed[1].token,night.mixed[2].token);}
        if(Capture(a,"mixed")&&Barrier(a,"NIGHT_MIXED_"+NightDigest(night.mixed)))Advance(a,6);
    }
    else if(s.stage==6)
    {
        if(t.active)return true;
        if(!Require(a,night.completionObserved&&night.messages==15&&t.stage==3&&t.message==FusionAdventureMessage273::PuffReady&&t.timerTicks==0&&
            (!a->NetIsHost()||(night.mixTick>=0&&night.readyTick-night.mixTick>=399&&night.readyTick-night.playingTick>750))&&
            GetTickCount()-night.playingAt>7500,"Puff280 Night source timer/Advice/TutorOver/no-sky observation interval differs"))return true;
        if(!b->mPaused)return true;s.samples=Samples(a);Advance(a,7);
    }
    else if(s.stage==7&&Samples(a)-s.samples>=2)
    {
        if(!Require(a,b->mPaused&&night.messages==15,"Puff280 Night final pause/Advice proof differs")||
            !PacketRules(a,0)||!PacketRules(a,1)||!NightPlants(a,1031,night.mixed)||!Capture(a,"paused"))return true;
        if(!s.logged)
        {s.logged=true;NetTrace("SMOKE_PUFF280_NIGHT_COMPLETE role=%s epoch=%u sourceLevel=10 replay=0 initialSun=150 sourceMoney=3000 normal=0 extra=25 CDSeconds=7.5 packetMetadata=1 purchases=0 sourceMessages=4 timedPreparation=4/4/4 oldRetired=3 fresh1031=3 parents=6/1 owner=Shared packet=0 noClassicGraves=1 noSkySun=1 sourceSkyTicks=750 numSunsFallen=0 observationOver750ticksHost=1 producerSunAllowed=1 nativeChooser=1 nativeReady=1 nativeIntro=1 nativePause=1 frames=4 fixtureFactoryCalls=0 progressionEarned=0 Full10Victory=NotExecuted NightCampaign=NotExecuted HPWrites=0 clockWrites=0 RNGWrites=0",
            Role(a),s.epoch);}
        if(Barrier(a,"NIGHT_FINAL_"+NightDigest(night.mixed)))a->CoopSmokeWriteResult(true,nullptr);
    }
    return true;
}

namespace Spread41
{
constexpr uint64_t completed=(uint64_t{1}<<45)-1;
struct Case {int col,row,count;uint16_t incoming,helper;int price;};
constexpr Case cases[]={{1,0,1,7,1396,75},{5,3,3,9,1397,25}};
struct Probe {
 std::array<std::vector<Ref>,2> old;std::array<std::vector<Ref>,2> results;
 int current=0,initialSun=-1,beforeSun=0,uses=0;uint32_t post=0;uint64_t lifetime=0;
 bool granted=false,receipt=false;uint16_t packet=0;
} probe;
bool FixtureProfile(const FusionAdventureProfile273&p){return p.completedLevels==completed&&p.cycle==2&&p.frontierLevel==1;}
SeedPacket* Card(Board*b,uint16_t kind,int owner)
{for(int i=0;i<b->mSeedBank->mNumPackets;++i){auto*p=&b->mSeedBank->mSeedPackets[i];const auto*d=GetNativePacketData(p);if(d&&d->kind==kind&&d->owner==owner&&!d->isExtra)return p;}return nullptr;}
bool ChooseCards(LawnApp*a)
{
 auto*b=a->mBoard;auto*c=GetNativeContext(b);auto*q=a->mSeedChooserScreen;
 if(!q||!q->mNativeFusionChooser||!q->mMouseVisible||q->mSeedsInFlight||!b->mCutScene->mSeedChoosing)return false;
 const int slot=Slot(a);constexpr uint16_t wanted[2][5]={{6,0,1,2,3},{7,9,4,5,8}};const auto&bank=c->selection.State();
 if(!Require(a,bank.activeMask==3&&bank.targetCount==10&&bank.quotas[0]==5&&bank.quotas[1]==5,"Spread41 chooser quota differs"))return false;
 int own=0;for(const auto&p:bank.packets)if(p.owner==slot){if(!Require(a,own<5&&p.kind==wanted[slot][own]&&!p.isExtra,"Spread41 chooser ownership/order differs"))return false;++own;}
 if(own<s.waiting)return false;
 if(own<5){int dense=-1;for(size_t i=0;i<c->eligible.size();++i)if(c->eligible[i].kind==wanted[slot][own]&&!c->eligible[i].isExtra)dense=int(i);
  if(!Require(a,dense>=0,"Spread41 isolated full-unlock card absent"))return false;int x=0,y=0;q->GetSeedPositionInChooser(dense,x,y);const float cy=float(y+35-int(q->mScrollbar->mScrollValue));
  if(cy<158||cy>493){if(s.wheel&&GetTickCount()-s.wheel<250)return false;s.wheel=GetTickCount();SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=float(q->mX+300);m.motion.y=float(q->mY+300);SDL_Event w{};w.type=SDL_EVENT_MOUSE_WHEEL;w.wheel.windowID=m.motion.windowID;w.wheel.y=cy<158?1.f:-1.f;Require(a,SDL_PushEvent(&m)&&SDL_PushEvent(&w),"Spread41 chooser wheel failed");return false;}
  if(std::abs(q->mScrollAmount)<=.05f&&Click(a,float(q->mX+x+25),float(q->mY)+cy))s.waiting=own+1;return false;
 }
 return bank.packets.size()==10&&Capture(a,"spread41_chooser")&&Barrier(a,"SPREAD41_CHOOSER");
}
std::string Digest(Board*b,const std::vector<Ref>&refs)
{
 auto sorted=refs;std::sort(sorted.begin(),sorted.end(),[](auto a,auto b){return a.id<b.id;});LawnNet::NetBuffer data;
 for(auto ref:sorted){auto*p=b->mPlants.DataArrayTryToGet(ref.localUID);const auto*d=GetNativePlantData(p);if(!p||!d)return "missing";data.WriteU16(ref.id);data.WriteU32(ref.token);data.WriteU16(d->kind);data.WriteU8(uint8_t(p->mPlantCol));data.WriteU8(uint8_t(p->mRow));}
 char result[16];sprintf_s(result,"%08x",LawnNet::NetFnv1a32(data.Data(),data.Size()));return result;
}
bool WorldReady(LawnApp*a)
{
 auto*b=a->mBoard;const auto*c=GetNativeContext(b);if(!c||!c->adventure.enabled)return false;const auto&v=c->adventure;
 if(!Require(a,IsNativeSourceAdventure273(b)&&!c->validation&&!a->mFusionRuntime&&v.run.level==10&&v.run.cycle==2&&v.run.replay&&!v.run.tutorial.active&&!v.run.tutorial.stage&&!v.run.over&&!v.schedulerFailed&&FixtureProfile(v.profile)&&FixtureProfile(a->mNetManager->mConfig.mFusionSourceProfile)&&b->mBackground==BACKGROUND_2_NIGHT&&b->GetColumnCount()==10&&GetNativeFusionRowCount(b)==5&&a->mPlayerInfo->mLevel==s.classicLevel&&a->mPlayerInfo->mFinishedAdventure==s.classicFinished,"Spread41 sourceNight10 replay/profile/world differs"))return false;
 if(!s.epoch){s.epoch=c->epoch;probe.lifetime=GetNativeContextLifetimeSerial41(b);}
 return Require(a,s.epoch==c->epoch&&probe.lifetime==GetNativeContextLifetimeSerial41(b),"Spread41 world lifetime/epoch changed");
}
bool Initial(LawnApp*a)
{
 auto*b=a->mBoard;const auto&spec=cases[probe.current];auto&refs=probe.old[probe.current];
 if(a->NetIsHost()&&!probe.granted){
  const auto serial=probe.lifetime;for(int i=0;i<spec.count;++i){NativePlantData fresh;fresh.kind=6;fresh.owner=0;auto*p=TrySpawnNativeFusionPlant(b,spec.col,spec.row,fresh);
   if(!Require(a,a->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)->epoch==s.epoch&&p,"Spread41 real initial Puff factory rejected/lifetime changed"))return false;}
  probe.granted=true;
 }
 std::vector<Plant*> plants;Plant*p=nullptr;while(b->IteratePlants(p))if(p->mPlantCol==spec.col&&p->mRow==spec.row)plants.push_back(p);
 if(plants.size()!=size_t(spec.count))return false;std::sort(plants.begin(),plants.end(),[](auto a,auto b){return a->mNetId<b->mNetId;});
 for(size_t i=0;i<plants.size();++i){p=plants[i];const auto*d=GetNativePlantData(p);if(!Require(a,d&&d->kind==6&&d->owner==0&&!d->packetId&&!d->randomOrigin&&d->firstParent==kFusionNoPlant&&d->secondParent==kFusionNoPlant&&p->mNetId&&d->instanceToken&&p->mIsOnBoard&&!p->mIsAsleep&&!p->mWakeUpCounter&&p->mNetGhost==a->NetIsClient()&&p->mPlantHealth==300&&p->mPlantMaxHealth==300&&d->sourcePuffPlace41==i,"Spread41 initial real Puff/slot/ownership differs"))return false;
  const Ref ref{p->mNetId,d->instanceToken,b->mPlants.DataArrayGetID(p)};if(refs.size()<=i){refs.push_back(ref);NetTrace("SMOKE_SPREAD41_INITIAL role=%s case=%d index=%u id=%u token=%u localUID=%u col=%d row=%d slot=%u owner=0 packet=0 acquisition=FreeFixture HPWrites=0 timerWrites=0 RNGWrites=0",Role(a),probe.current,unsigned(i),ref.id,ref.token,ref.localUID,spec.col,spec.row,unsigned(d->sourcePuffPlace41));}
  if(!Require(a,refs[i].id==ref.id&&refs[i].token==ref.token&&refs[i].localUID==ref.localUID,"Spread41 initial generation changed"))return false;
 }
 if(!probe.packet){auto*packet=Card(b,spec.incoming,1);if(!Require(a,packet!=nullptr,"Spread41 client packet missing"))return false;
  probe.packet=packet->mNetId;probe.beforeSun=b->mSunMoney;probe.uses=packet->mTimesUsed;}
 return Capture(a,probe.current?"spread41_before9":"spread41_before7")&&Barrier(a,"SPREAD41_INITIAL_"+std::to_string(probe.current)+"_"+Digest(b,refs));
}
bool Result(LawnApp*a)
{
 auto*b=a->mBoard;const auto&spec=cases[probe.current];auto*packet=Card(b,spec.incoming,1);const auto*pd=GetNativePacketData(packet);
 if(!Require(a,packet&&pd&&pd->price==spec.price&&pd->rechargeSeconds==7.5f&&packet->mNetId==probe.packet,"Spread41 paid packet cost/identity differs"))return false;
 const int expected=probe.current?7:2;std::vector<Ref> found;std::vector<Plant*> plants;Plant*p=nullptr;
 while(b->IteratePlants(p))if(probe.current?(p->mPlantCol>=5&&p->mPlantCol<=6&&p->mRow>=2&&p->mRow<=4):(p->mRow==0&&p->mPlantCol>=1&&p->mPlantCol<=2))plants.push_back(p);
 if(int(plants.size())!=expected)return false;
 const std::array<std::array<int,3>,7> shapes=probe.current?std::array<std::array<int,3>,7>{{{6,3,6},{6,3,6},{5,2,6},{5,2,6},{5,4,6},{5,4,6},{5,3,9}}}:std::array<std::array<int,3>,7>{{{2,0,6},{1,0,7}}};
 if(a->NetIsHost()){
  std::vector<NativePlant41Key> order;if(!Require(a,CaptureNativeSourcePlantListOrder41(b,order),"Spread41 cannot capture actual source registration order"))return false;std::vector<Plant*> ordered;
  for(const auto&key:order)for(auto*plant:plants)if(b->mPlants.DataArrayGetID(plant)==key.fullUid)ordered.push_back(plant);
  if(!Require(a,int(ordered.size())==expected,"Spread41 source registration list incomplete"))return false;
  for(int i=0;i<expected;++i){const auto*d=GetNativePlantData(ordered[i]);if(!Require(a,d&&ordered[i]->mPlantCol==shapes[i][0]&&ordered[i]->mRow==shapes[i][1]&&d->kind==shapes[i][2],"Spread41 authored child/source Start order differs"))return false;}
 }
 std::array<int,7> matched{};for(auto*plant:plants){const auto*d=GetNativePlantData(plant);if(!Require(a,d&&plant->mNetId&&d->instanceToken&&d->owner==1&&d->packetId==probe.packet&&!d->randomOrigin&&d->firstParent==kFusionNoPlant&&d->secondParent==kFusionNoPlant&&plant->mIsOnBoard&&!plant->mIsAsleep&&plant->mNetGhost==a->NetIsClient()&&plant->mPlantHealth==300&&plant->mPlantMaxHealth==300,"Spread41 source final plant/provenance/awake differs"))return false;
  bool shape=false;for(int i=0;i<expected;++i)if(!matched[i]&&plant->mPlantCol==shapes[i][0]&&plant->mRow==shapes[i][1]&&d->kind==shapes[i][2]){matched[i]=1;shape=true;break;}if(!Require(a,shape,"Spread41 unexpected final kind/cell"))return false;
  for(auto old:probe.old[probe.current])if(!Require(a,plant->mNetId!=old.id&&d->instanceToken!=old.token,"Spread41 reused retired parent identity"))return false;found.push_back({plant->mNetId,d->instanceToken,b->mPlants.DataArrayGetID(plant)});
 }
 for(auto old:probe.old[probe.current])if(b->mPlants.DataArrayTryToGet(old.localUID))return false;
 if(!Require(a,b->mSunMoney==probe.beforeSun-spec.price,"Spread41 missing/double wallet debit"))return false;
 if(a->NetIsHost()&&!Require(a,packet->mTimesUsed==probe.uses+1,"Spread41 paid packet use count differs"))return false;
 if(!probe.receipt){if(!packet->mRefreshing||packet->mRefreshTime!=750||packet->mRefreshCounter<0||packet->mRefreshCounter>=750)return false;probe.receipt=true;probe.post=Samples(a);probe.results[probe.current]=found;
  const auto digest=Digest(b,found);NetTrace("SMOKE_SPREAD41_PAID role=%s case=%d incoming=%u helper=%u packet=%u price=%d sunBefore=%d sunAfter=%d cooldown=750 results=%d oldRetired=%d digest=%s hostSourceOrder=%d nativeSDL=1",Role(a),probe.current,spec.incoming,spec.helper,probe.packet,spec.price,probe.beforeSun,b->mSunMoney,expected,spec.count,digest.c_str(),int(a->NetIsHost()));
  for(auto ref:found){auto*plant=b->mPlants.DataArrayTryToGet(ref.localUID);const auto*d=GetNativePlantData(plant);NetTrace("SMOKE_SPREAD41_RESULT role=%s case=%d id=%u token=%u kind=%u col=%d row=%d owner=1 packet=%u",Role(a),probe.current,ref.id,ref.token,d->kind,plant->mPlantCol,plant->mRow,probe.packet);}
 }
 for(auto ref:probe.results[probe.current]){p=b->mPlants.DataArrayTryToGet(ref.localUID);const auto*d=GetNativePlantData(p);if(!Require(a,p&&d&&!p->mDead&&p->mNetId==ref.id&&d->instanceToken==ref.token,"Spread41 final full generation disappeared"))return false;}
 return true;
}
bool Update(LawnApp*a)
{
 if(!a||!a->CoopSmokeActive()||!a->mNetManager||a->mCoopSmokeResultWritten)return true;
 if(!Require(a,Enabled("PVZ_COOP_SMOKE_FUSION_NATIVE")&&a->mCoopSmokeManifest.mScenario==LawnNet::NETSMOKE_SCENARIO_FUSION_VALIDATION,"Spread41 needs owned fusion_validation"))return true;
 if(!s.started)s.started=s.since=GetTickCount();if(GetTickCount()-s.started>240000){a->CoopSmokeFail("Spread41 native stage deadline");return true;}
 if(!a->mNetManager->IsActive())return true;a->mCoopSmokePeerReady=true;
 if(!s.stage){if(a->mNetManager->GetPlayerCount()!=2||(a->NetIsClient()&&!a->mNetManager->IsConnectedToHost()))return true;
  if(!Require(a,a->mPlayerInfo&&FixtureProfile(a->mNetManager->mConfig.mFusionSourceProfile)&&a->mNetManager->GetDifficulty()==1,"Spread41 isolated unlock profile differs"))return true;
  if(s.classicLevel<0){s.classicLevel=a->mPlayerInfo->mLevel;s.classicFinished=a->mPlayerInfo->mFinishedAdventure;}
  if(a->NetIsClient()){if(Send(a,"SPREAD41_BEGIN"))Advance(a,1);return true;}if(!Has(a,1,"SPREAD41_BEGIN"))return true;
  if(Require(a,a->StartFusionSourceAdventure(10,false),"Spread41 real source entry failed"))Advance(a,1);return true;
 }
 if(!a->mBoard||!WorldReady(a))return true;auto*b=a->mBoard;const auto phase=GetNativeContext(b)->selection.State().phase;
 if(s.stage==1){if(ChooseCards(a))Advance(a,2);}
 else if(s.stage==2){if(phase!=FusionBankPhase::Choosing){Advance(a,3);return true;}auto*q=a->mSeedChooserScreen;auto*button=q?q->mStartButton:nullptr;if(!button||button->mDisabled||button->mBtnNoDraw||q->mSeedsInFlight)return true;const float x=button->mX+button->mWidth*.5f,y=button->mY+button->mHeight*.5f;if(!button->IsMouseOver())Click(a,x,y,false);else if(Click(a,x,y))Advance(a,3);}
 else if(s.stage==3){if(phase==FusionBankPhase::Intro){if(!s.introStart)s.introStart=GetTickCount();s.introLast=GetTickCount();++s.introChecks;return true;}if(phase!=FusionBankPhase::Playing||a->mSeedChooserScreen||a->mGameScene!=SCENE_PLAYING)return true;
  if(!Require(a,s.introChecks>=10&&s.introLast-s.introStart>=1000&&b->mPlants.mSize==0&&b->mSunMoney>=100,"Spread41 full intro/fresh wallet/empty initial board differs"))return true;probe.initialSun=b->mSunMoney;
  NetTrace("SMOKE_SPREAD41_BOOT role=%s epoch=%u sourceMode=0 level=10 cycle=2 replay=1 isolatedUnlock45=1 initialSun=%d progressionEarned=0 HPWrites=0 timerWrites=0 RNGWrites=0",Role(a),s.epoch,probe.initialSun);Advance(a,4);}
 else if(s.stage==4){if(Initial(a))Advance(a,5);}
 else if(s.stage==5){auto*packet=Card(b,cases[probe.current].incoming,1);if(!Require(a,packet!=nullptr,"Spread41 paid packet lost"))return true;
  if(a->NetIsClient()&&s.input==0){if(!packet->CanPickUp()||b->mCursorObject->mCursorType!=CURSOR_TYPE_NORMAL)return true;if(BoardClick(a,float(b->mSeedBank->mX+packet->mX+packet->mOffsetX+25),float(b->mSeedBank->mY+packet->mY+35)))s.input=1;return true;}
  if(a->NetIsClient()&&s.input==1){const auto*c=b->mCursorObject;if(c->mCursorType!=CURSOR_TYPE_PLANT_FROM_BANK||c->mSeedBankIndex<0||c->mSeedBankIndex>=b->mSeedBank->mNumPackets||b->mSeedBank->mSeedPackets[c->mSeedBankIndex].mNetId!=packet->mNetId)return true;
   NetTrace("SMOKE_SPREAD41_HELD role=client case=%d packet=%u authoritativeEcho=1",probe.current,packet->mNetId);const auto&spec=cases[probe.current];if(BoardClick(a,float(b->GetCellCenterX(spec.col,spec.row)),float(b->GridToPixelY(spec.col,spec.row)+50)))s.input=2;return true;}
  if(Result(a))Advance(a,6);
 }
 else if(s.stage==6){if(!Result(a)||Samples(a)-probe.post<8)return true;const auto digest=Digest(b,probe.results[probe.current]);
  if(!Capture(a,probe.current?"spread41_after9":"spread41_after7")||!Barrier(a,"SPREAD41_PAID_"+std::to_string(probe.current)+"_"+digest))return true;
  NetTrace("SMOKE_SPREAD41_CASE role=%s case=%d postSnapshots=%u digest=%s",Role(a),probe.current,Samples(a)-probe.post,digest.c_str());
  if(!probe.current){probe.current=1;probe.granted=probe.receipt=false;probe.packet=0;Advance(a,4);}else Advance(a,7);
 }
 else if(s.stage==7){if(!Require(a,b->mSunMoney==probe.initialSun-100,"Spread41 final wallet differs")||!Capture(a,"spread41_complete"))return true;
  if(!s.logged){s.logged=true;NetTrace("SMOKE_SPREAD41_COMPLETE role=%s epoch=%u cases=2 paidIncoming=7,9 freeInitialPuffs=1,3 oldRetired=4 results=2,7 sunBefore=%d sunAfter=%d progressionEarned=0 HPWrites=0 timerWrites=0 RNGWrites=0 nativeWorld=1",Role(a),s.epoch,probe.initialSun,b->mSunMoney);}
  if(Barrier(a,"SPREAD41_DONE"))a->CoopSmokeWriteResult(true,nullptr);
 }
 return true;
}
}

}
namespace LawnNet
{
bool NetSmokeUpdateFusionPuff280(LawnApp* a)
{
    if(Enabled("PVZ_COOP_SMOKE_FUSION_PUFF_SPREAD41"))return Spread41::Update(a);
    if(!Enabled("PVZ_COOP_SMOKE_FUSION_PUFF280"))return false;
    if(!a||!a->CoopSmokeActive()||!a->mNetManager||a->mCoopSmokeResultWritten)return true;
    if(!Require(a,Enabled("PVZ_COOP_SMOKE_FUSION_NATIVE")&&a->mCoopSmokeManifest.mScenario==NETSMOKE_SCENARIO_FUSION_VALIDATION,"Puff280 requires owned native fusion_validation"))return true;
    if(!s.started)s.started=s.since=GetTickCount();
    if(GetTickCount()-s.started>180000){a->CoopSmokeFail("Puff280 native mechanism input/proof deadline");return true;}
    if(!a->mNetManager->IsActive())return true;a->mCoopSmokePeerReady=true;
    if(!s.stage)
    {
        if(a->mNetManager->GetPlayerCount()!=2||(a->NetIsClient()&&!a->mNetManager->IsConnectedToHost()))return true;
        if(!Require(a,Slot(a)>=0&&Slot(a)<2&&a->mNetManager->GetDifficulty()==1&&a->mPlayerInfo&&Profile(a->mNetManager->mConfig.mFusionSourceProfile),"Puff280 private replay profile/peers differ"))return true;
        if(s.classicLevel<0){s.classicLevel=a->mPlayerInfo->mLevel;s.classicFinished=a->mPlayerInfo->mFinishedAdventure;}
        const char* begin=Night()?"PUFF280_NIGHT_BEGIN":"PUFF280_BEGIN";
        if(a->NetIsClient()){if(Send(a,begin))Advance(a,1);return true;}
        if(!Has(a,1,begin))return true;
        if(Require(a,a->StartFusionSourceAdventure(Night()?10:9,false),"Puff280 source production entry rejected"))Advance(a,1);return true;
    }
    if(!a->mBoard||!World(a))return true;auto* b=a->mBoard;const auto* c=GetNativeContext(b);const auto phase=c->selection.State().phase;
    if(Night()&&s.stage>=3)return UpdateNight(a);
    if(s.stage>=4)ObserveShots(a);
    if(s.stage==1){if(Choose(a))Advance(a,2);}
    else if(s.stage==2)
    {
        if(phase!=FusionBankPhase::Choosing){Advance(a,3);return true;}
        auto* q=a->mSeedChooserScreen;auto* button=q?q->mStartButton:nullptr;
        if(!button||button->mDisabled||button->mBtnNoDraw||q->mSeedsInFlight)return true;
        const float x=button->mX+button->mWidth*.5f,y=button->mY+button->mHeight*.5f;
        if(!button->IsMouseOver())Click(a,x,y,false);else if(Click(a,x,y))Advance(a,3);
    }
    else if(s.stage==3)
    {
        if(phase==FusionBankPhase::Intro){if(!s.introStart)s.introStart=GetTickCount();s.introLast=GetTickCount();++s.introChecks;return true;}
        if(phase!=FusionBankPhase::Playing||a->mSeedChooserScreen||a->mGameScene!=SCENE_PLAYING)return true;
        if(!Require(a,s.introChecks>=10&&s.introLast-s.introStart>=1000,"Puff280 skipped native intro"))return true;
        if(Actor(a))Advance(a,4);
    }
    else if(s.stage==4){if(PlantPuff(a,0))Advance(a,5);}
    else if(s.stage==5){if(PlantPuff(a,1))Advance(a,6);}
    else if(s.stage==6)
    {
        // At least one genuine currently rendered source bullet must accompany
        // the fresh Puff BMP; its wire identity is agreed separately below.
        if(!s.frames.contains("fusion_puff280_puffs")&&!VisibleShot(a))return true;
        if(Capture(a,"puffs")&&ShotProof(a))Advance(a,7);
    }
    else if(s.stage==7)
    {
        if(a->NetIsHost()&&!s.paused)s.paused=Escape(a);if(!b->mPaused)return true;
        s.samples=Samples(a);Advance(a,8);
    }
    else if(s.stage==8&&Samples(a)-s.samples>=2)
    {
        if(!Require(a,b->mPaused&&b->mSunMoney==250&&s.cooldown[0]&&s.cooldown[1]&&s.shots.contains(s.proposedShot)&&s.ready[size_t(Slot(a))],
            "Puff280 final paused economy/cooldown/local-ready/shot proof differs"))return true;
        int surviving=0;
        for(int owner=0;owner<2;++owner)
        {
            const auto& ref=s.plants[size_t(owner)];auto* p=b->mPlants.DataArrayTryToGet(ref.localUID);
            if(!p)continue; // Natural combat may retire a proved birth; no survival claim.
            const auto* d=GetNativePlantData(p);
            if(!Require(a,p->mNetId==ref.id&&(!d||d->instanceToken==ref.token)&&
                (p->mDead||(d&&d->kind==6&&!p->mIsAsleep&&d->owner==owner&&d->packetId==Packet(b,owner)->mNetId)),
                "Puff280 final surviving Puff generation/awake/provenance differs"))return true;
            if(!p->mDead)++surviving;
        }
        if(!Capture(a,"paused"))return true;
        if(!s.logged)
        {s.logged=true;NetTrace("SMOKE_PUFF280_COMPLETE role=%s epoch=%u actors=%s,%s npc107=%s shot=%u localShotUID=%u normal=75 extra=175 sun=250 CD=750 cooldownObserved=2 readyBeforeOwnUse=1 awakeAtBirth=2 surviving=%d dayActorBeforeRawBirth=1 nativeInputs=1 frames=4 canonicalShot=EpochNetIDTuple wireShotToken=NotPresent progressionEarned=0 Full9Victory=NotExecuted NightCampaign=NotExecuted HPWrites=0 clockWrites=0 RNGWrites=0",Role(a),s.epoch,Id(s.plants[0]).c_str(),Id(s.plants[1]).c_str(),Id(s.actor).c_str(),s.proposedShot,s.shots[s.proposedShot],surviving);}
        if(Barrier(a,"FINAL_"+Id(s.plants[0])+"_"+Id(s.plants[1])+"_"+std::to_string(s.proposedShot)))a->CoopSmokeWriteResult(true,nullptr);
    }
    return true;
}
}
