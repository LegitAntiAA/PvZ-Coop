#include "NetFusionAdventure273Smoke.h"
#include "../../LawnApp.h"
#include "NetManager.h"
#include "NetCommon.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../Projectile.h"
#include "../Coin.h"
#include "../SeedPacket.h"
#include "../CursorObject.h"
#include "../Cutscene.h"
#include "../Widget/SeedChooserScreen.h"
#include "../Widget/GameButton.h"
#include "../Fusion/FusionNative.h"
#include "../Fusion/FusionNativeAdventure273.h"
#include "../Fusion/FusionNativeAdventureProgress273.h"
#include "../Fusion/FusionNativeDroppedCards269.h"
#include "../Fusion/FusionNativeZombieVisual.h"
#include "../Fusion/FusionNativeExtendedZombie313Bridge.h"
#include "../Fusion/FusionNativeEffects269.h"
#include "../Fusion/FusionRecipe.h"
#include "../Fusion/FusionWire.h"
#include "../Fusion/FusionNativeSourceDamage315.h"
#include "../Fusion/FusionNativeZombies.h"
#include "../Fusion/FusionNativeEatEffect41.h"
#include "../Fusion/FusionNativeVisual.h"
#include "../Fusion/FusionNativePlacement.h"
#include "../Fusion/FusionNativeShooterTiming.h"
#include "../Fusion/FusionPlantAttack41Wire.h"
#include "../Fusion/FusionNativeFurnace41.h"
#include "../Fusion/FusionNativeGloveUI.h"
#include "../../SexyAppFramework/MemoryImage.h"
#include "../../SexyAppFramework/Graphics.h"
#include "../../SexyAppFramework/ScrollbarWidget.h"
#include "../../SexyAppFramework/DDInterface.h"
#include <algorithm>
#include <array>
#include <charconv>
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
using namespace LawnFusion;using LawnNet::NetTrace;
struct Ref{uint16_t id=0;uint32_t token=0;};
struct State
{
    int stage=0,waiting=0,input=0,playingFrame=-1;
    uint32_t since=0,started=0,chat=0,epoch=0,pickSamples=0,initialSamples=0,waveSamples=0,pauseSamples=0;
    bool verified=false,pause=false,resourcesChecked=false;
    std::array<Ref,6> plants{};std::array<Ref,3> cards{},originalCards{};Ref wave,missionProposal;
    float firstWaveX=0;
    std::set<std::string> frames;std::map<std::string,int> draws;
    int classicLevel=-1,classicFinished=-1,farmInput=0,farmKind=0,farmCol=0,farmRow=0,farmResult=0;
    int farmPurchases=0,speedRequests=0,missionAttempts=0,missionAgreed=-1;
    uint32_t speedAt=0,sunAt=0,diagnostic=0,missionAt=0;
    bool speedLogged=false,commitObserved=false,trophyClicked=false;
    Ref trophy;std::map<uint32_t,std::pair<uint16_t,uint8_t>> enemies;std::array<unsigned,11> waveCounts{};
}s;
bool Victory(){const char* value=std::getenv("PVZ_COOP_SMOKE_FUSION_SOURCE273_VICTORY");return value&&std::strcmp(value,"1")==0;}
bool SolarShots(){const char* value=std::getenv("PVZ_COOP_SMOKE_FUSION_SOURCE273_SOLAR");return !Victory()&&value&&std::strcmp(value,"1")==0;}
int Slot(LawnApp* a){return a->mNetManager->GetMySlot();}
const char* Role(LawnApp* a){return a->NetIsHost()?"host":"client";}
uint32_t Samples(LawnApp* a){return a->NetIsHost()?a->mCoopSmokeSnapshotsSent:a->mCoopSmokeSnapshotsApplied;}
bool Require(LawnApp* a,bool okay,const char* why){if(!okay)a->CoopSmokeFail(why);return okay;}
void Advance(LawnApp* a,int stage)
{s.stage=stage;s.since=GetTickCount();s.input=0;s.verified=false;s.missionAttempts=0;s.missionAgreed=-1;s.missionProposal={};NetTrace("SMOKE_SOURCE273_STAGE role=%s stage=%d epoch=%u",Role(a),stage,s.epoch);}
std::string Tag(const std::string& name){return "S273_"+std::to_string(s.epoch)+"_"+name;}
bool Has(LawnApp* a,int who,const std::string& text)
{for(const auto& line:a->mNetManager->mChatLines)if(line.mSlot==who&&line.mText==text)return true;return false;}
bool Send(LawnApp* a,const std::string& text)
{
    if(!Require(a,text.size()<=LawnNet::NET_MAX_CHAT_CHARS,"Source273 chat proof exceeds native limit"))return false;
    if(Has(a,Slot(a),text))return true;
    if(s.chat&&GetTickCount()-s.chat<800)return false;
    s.chat=GetTickCount();a->mNetManager->SendChat(text);return Has(a,Slot(a),text);
}
bool Barrier(LawnApp* a,const std::string& name)
{const auto text=Tag(name);Send(a,text);return Has(a,0,text)&&Has(a,1,text);}
bool Click(LawnApp* a,float x,float y,Uint8 button=SDL_BUTTON_LEFT)
{
    SDL_Event motion{};motion.type=SDL_EVENT_MOUSE_MOTION;motion.motion.windowID=SDL_GetWindowID(a->mSDLWindow);motion.motion.x=x;motion.motion.y=y;
    SDL_Event down{};down.type=SDL_EVENT_MOUSE_BUTTON_DOWN;down.button.windowID=motion.motion.windowID;down.button.button=button;down.button.clicks=1;down.button.down=true;down.button.x=x;down.button.y=y;
    SDL_Event up=down;up.type=SDL_EVENT_MOUSE_BUTTON_UP;up.button.down=false;
    return Require(a,SDL_PushEvent(&motion)&&SDL_PushEvent(&down)&&SDL_PushEvent(&up),"Source273 owned SDL click failed");
}
bool BoardClick(LawnApp* a,float x,float y)
{return Click(a,x+a->mBoard->mX+a->mDDInterface->mWideScreenOffsetX,y+a->mBoard->mY+a->mDDInterface->mWideScreenOffsetY);}
bool Escape(LawnApp* a)
{
    SDL_Event down{};down.type=SDL_EVENT_KEY_DOWN;down.key.windowID=SDL_GetWindowID(a->mSDLWindow);down.key.key=SDLK_ESCAPE;down.key.down=true;
    SDL_Event up=down;up.type=SDL_EVENT_KEY_UP;up.key.down=false;
    return Require(a,SDL_PushEvent(&down)&&SDL_PushEvent(&up),"Source273 owned SDL Escape failed");
}
bool Capture(LawnApp* a,const char* suffix)
{
    const auto name="fusion_source273_"+std::string(suffix);if(s.frames.contains(name))return true;
    if(!s.draws.contains(name))s.draws[name]=a->mDrawCount;
    const int requested=s.draws[name]+2;if(!a->CoopSmokeEnsureFreshFrameAfterDraw(requested))return false;
    if(!Require(a,a->CoopSmokeCaptureFrame(name.c_str()),"Source273 fresh owned frame failed"))return false;
    s.frames.insert(name);NetTrace("SMOKE_SOURCE273_RENDER role=%s frame=%s requestedDraw=%d capturedDraw=%d",Role(a),name.c_str(),requested,a->mCoopSmokeFrameDrawCount);return true;
}
Plant* At(Board* b,int col,int row,uint16_t kind)
{Plant* p=nullptr;while(b->IteratePlants(p))if(p->mPlantCol==col&&p->mRow==row)if(const auto* d=GetNativePlantData(p);d&&d->kind==kind)return p;return nullptr;}
Plant* PlantByRef(Board* b,Ref ref)
{Plant* p=nullptr;while(b->IteratePlants(p))if(p->mNetId==ref.id)if(const auto* d=GetNativePlantData(p);d&&d->instanceToken==ref.token)return p;return nullptr;}
Coin* CardByRef(Board* b,Ref ref)
{Coin* c=nullptr;while(b->IterateCoins(c))if(c->mNetId==ref.id)if(const auto* d=GetNativeDroppedCard269Data(c);d&&d->instanceToken==ref.token)return c;return nullptr;}
bool CardPickupPoint(Board* b,Coin* card,float& x,float& y)
{
    // Native hit testing returns the LAST overlapping Coin, not necessarily
    // the card whose center we clicked. Use an exposed, rounding-safe point
    // for this exact card and retain the authoritative UID/token check below.
    float best=1e9f;bool found=false;
    for(int iy=1;iy<14;++iy)for(int ix=1;ix<10;++ix)
    {
        const float px=card->mPosX+ix*5,py=card->mPosY+iy*5;
        if(FindNativeDroppedCard269At(b,px,py)!=card||
            FindNativeDroppedCard269At(b,px-3,py)!=card||FindNativeDroppedCard269At(b,px+3,py)!=card||
            FindNativeDroppedCard269At(b,px,py-3)!=card||FindNativeDroppedCard269At(b,px,py+3)!=card)continue;
        const float dx=px-card->mPosX-25,dy=py-card->mPosY-35,score=dx*dx+dy*dy;
        if(score<best){best=score;x=px;y=py;found=true;}
    }
    return found;
}
SeedPacket* Packet(Board* b,int owner,uint16_t kind,bool extra)
{for(int i=0;i<b->mSeedBank->mNumPackets;++i){auto* p=&b->mSeedBank->mSeedPackets[i];if(const auto* d=GetNativePacketData(p);d&&d->owner==owner&&d->kind==kind&&d->isExtra==extra)return p;}return nullptr;}
bool World(LawnApp* a)
{
    auto* b=a->mBoard;const auto* c=GetNativeContext(b);if(!c||!c->adventure.enabled)return false;
    const auto& view=c->adventure;
    if(!Require(a,!c->validation&&!a->mFusionRuntime&&IsNativeSourceAdventure273(b)&&view.run.level==1&&view.run.cycle==1&&
        view.profile.cycle==1&&view.sourceDifficulty==2&&view.maximumWaves==10&&!view.schedulerFailed&&c->money==3000&&
        ((Victory()&&s.stage>=20)||(!view.run.over&&view.profile.frontierLevel==1&&!view.profile.completedLevels))&&
        b->GetColumnCount()==10&&GetNativeFusionRowCount(b)==5&&b->mBackground==BACKGROUND_1_DAY,
        "Source273 true source boot/world/profile differs"))return false;
    for(int row=0;row<5;++row)if(!Require(a,b->mPlantRow[row]==PLANTROW_NORMAL,"Source273 stock restricted lawn leaked"))return false;
    if(!s.epoch)s.epoch=c->epoch;
    return Require(a,c->epoch==s.epoch,"Source273 native epoch changed unexpectedly");
}
bool Recipes(LawnApp* a)
{
    for(const auto [existing,used,expected]:{std::array<uint16_t,3>{1,0,1000},{0,0,1030},{1030,0,1090},{1090,0,1032}})
    {const auto* r=FindFusionRecipe(existing,used);if(!Require(a,r&&r->result==expected,"Source273 actual source recipe chain differs"))return false;}
    return true;
}
bool Choose(LawnApp* a)
{
    auto* b=a->mBoard;const auto* c=GetNativeContext(b);auto* chooser=a->mSeedChooserScreen;
    if(!chooser||!chooser->mNativeFusionChooser||!chooser->mMouseVisible||chooser->mSeedsInFlight||!b->mCutScene->mSeedChoosing)return false;
    const auto& bank=c->selection.State();std::set<unsigned> eligible;
    for(const auto& card:c->eligible)eligible.insert(unsigned(card.kind)*2+(card.isExtra?1:0));
    if(!Require(a,eligible==std::set<unsigned>{0,1,2,3}&&c->eligible.size()==4&&bank.targetCount==4&&
        bank.quotas[0]==2&&bank.quotas[1]==2,"Source273 initial normal/extra0/1 pool/quotas differ"))return false;
    int own=0;for(const auto& card:bank.packets)if(card.owner==Slot(a))
    {if(!Require(a,card.kind<=1&&card.isExtra==(Slot(a)==1),"Source273 actual local chooser identity differs"))return false;++own;}
    if(own<s.waiting)return false;
    if(own<2)
    {
        const uint16_t wanted=uint16_t(own);int dense=-1;
        for(size_t i=0;i<c->eligible.size();++i)if(c->eligible[i].kind==wanted&&c->eligible[i].isExtra==(Slot(a)==1))dense=int(i);
        if(!Require(a,dense>=0,"Source273 local card missing"))return false;
        int x=0,y=0;chooser->GetSeedPositionInChooser(dense,x,y);
        if(std::abs(chooser->mScrollAmount)>.05f)return false;
        if(Click(a,float(chooser->mX+x+25),float(chooser->mY+y+35-int(chooser->mScrollbar->mScrollValue))))s.waiting=own+1;
        return false;
    }
    return bank.packets.size()==4&&Capture(a,"chooser")&&Barrier(a,"CHOOSER");
}
bool PlantProof(LawnApp* a,int index,int owner,uint16_t kind,uint16_t parent,uint16_t packetId,int col)
{
    auto* b=a->mBoard;auto* p=At(b,col,4,kind);const auto* d=GetNativePlantData(p);
    if(!p||!d)return false;
    if(!Require(a,p->mNetId&&d->instanceToken&&d->owner==owner&&d->packetId==packetId&&
        d->firstParent==parent&&d->secondParent==(parent==kFusionNoPlant?kFusionNoPlant:uint16_t(0))&&
        p->mPlantHealth==p->mPlantMaxHealth&&p->mPlantHealth>0,"Source273 actual native plant identity/ancestry/HP differs"))return false;
    if(index==1&&!Require(a,!PlantByRef(b,s.plants[0])&&p->mNetId!=s.plants[0].id,"Source273 Sunflower parent was not replaced"))return false;
    if(index>=3&&!Require(a,!PlantByRef(b,s.plants[index-1])&&p->mNetId!=s.plants[index-1].id,"Source273 Pea chain parent was not replaced"))return false;
    s.plants[index]={p->mNetId,d->instanceToken};
    if(!s.verified)
    {
        s.verified=true;NetTrace("SMOKE_SOURCE273_PLANT role=%s step=%d owner=%d kind=%u id=%u token=%u parent=%u packet=%u sourceInputOnly=1",
            Role(a),index,owner,kind,p->mNetId,d->instanceToken,parent,packetId);
    }
    return Barrier(a,"PLANT_"+std::to_string(index)+"_"+std::to_string(p->mNetId)+"_"+std::to_string(d->instanceToken));
}
bool PacketPlant(LawnApp* a,int index,int owner,uint16_t used,bool extra,uint16_t result,uint16_t parent,int col)
{
    auto* b=a->mBoard;auto* packet=Packet(b,owner,used,extra);
    if(!Require(a,packet!=nullptr,"Source273 actual selected native packet missing"))return false;
    if(Slot(a)==owner&&s.input==0)
    {
        if(!packet->CanPickUp()||b->mCursorObject->mCursorType!=CURSOR_TYPE_NORMAL)return false;
        s.pickSamples=Samples(a);auto* bank=b->mSeedBank;
        if(BoardClick(a,float(bank->mX+packet->mX+packet->mOffsetX+25),float(bank->mY+packet->mY+35)))s.input=1;
        return false;
    }
    if(Slot(a)==owner&&s.input==1)
    {
        const auto* cursor=b->mCursorObject;
        if(cursor->mCursorType!=CURSOR_TYPE_PLANT_FROM_BANK||cursor->mSeedBankIndex<0||
            cursor->mSeedBankIndex>=b->mSeedBank->mNumPackets||
            b->mSeedBank->mSeedPackets[cursor->mSeedBankIndex].mNetId!=packet->mNetId||
            (a->NetIsClient()&&Samples(a)<=s.pickSamples))return false;
        if(BoardClick(a,float(b->GetCellCenterX(col,4)),float(b->GridToPixelY(col,4)+50)))s.input=2;
        return false;
    }
    return PlantProof(a,index,owner,result,parent,packet->mNetId,col);
}
bool Missions(LawnApp* a)
{
    auto* b=a->mBoard;const auto* c=GetNativeContext(b);
    if(c->adventure.run.tutorial.stage!=6||!c->adventure.run.tutorial.active)return false;
    std::vector<Ref> cards;Coin* coin=nullptr;
    while(b->IterateCoins(coin))if(const auto* d=GetNativeDroppedCard269Data(coin);d&&d->kind==0&&d->cost==0&&d->heldSlot==255)
    {if(!d->landed)return false;cards.push_back({coin->mNetId,d->instanceToken});}
    if(cards.size()!=3)return false;
    std::sort(cards.begin(),cards.end(),[](Ref a,Ref b){return a.id<b.id;});
    LawnNet::NetBuffer identity;
    for(size_t i=0;i<3;++i){s.cards[i]=s.originalCards[i]=cards[i];identity.WriteU16(cards[i].id);identity.WriteU32(cards[i].token);}
    char tag[32];sprintf_s(tag,"CARDS_%08x",LawnNet::NetFnv1a32(identity.Data(),identity.Size()));
    if(!Capture(a,"missions")||!Barrier(a,tag))return false;
    NetTrace("SMOKE_SOURCE273_MISSIONS role=%s count=3 free=1 tutorial=6 ids=%u,%u,%u actualGrant=1 sourceFullCampaign=0",Role(a),s.cards[0].id,s.cards[1].id,s.cards[2].id);
    return true;
}
void MissionGuard(LawnApp* a,int mission,const char* reason)
{
    if(s.diagnostic&&GetTickCount()-s.diagnostic<2000)return;
    s.diagnostic=GetTickCount();auto* b=a->mBoard;
    auto* held=GetNativeDroppedCard269Held(b,1);const auto* hd=GetNativeDroppedCard269Data(held);
    NetTrace("SMOKE_SOURCE273_CARD_GUARD role=%s mission=%d input=%d agreed=%d cursor=%d held=%u heldToken=%u reason=%s",
        Role(a),mission,s.input,s.missionAgreed,int(b->mCursorObject->mCursorType),held?held->mNetId:0,hd?hd->instanceToken:0,reason);
    for(int i=mission;i<3;++i)
    {
        auto* card=CardByRef(b,s.cards[i]);const auto* d=GetNativeDroppedCard269Data(card);float x=0,y=0;
        const bool point=card&&CardPickupPoint(b,card,x,y);
        NetTrace("SMOKE_SOURCE273_CARD_CANDIDATE role=%s index=%d id=%u token=%u exists=%d heldSlot=%u landed=%d pos=(%.2f,%.2f) safePoint=%d point=(%.2f,%.2f)",
            Role(a),i,s.cards[i].id,s.cards[i].token,card?1:0,d?unsigned(d->heldSlot):255,d&&d->landed?1:0,
            card?card->mPosX:0,card?card->mPosY:0,point?1:0,x,y);
    }
}
bool AgreeMissionCard(LawnApp* a,int mission)
{
    if(s.missionAgreed==mission)return true;
    auto* b=a->mBoard;const auto prefix=Tag("CARD_CHOICE_"+std::to_string(mission)+"_");
    std::string choice;
    for(const auto& line:a->mNetManager->mChatLines)
        if(line.mSlot==1&&line.mText.starts_with(prefix))
        {
            if(!Require(a,choice.empty()||choice==line.mText,"Source273 conflicting exact mission-card choices"))return false;
            choice=line.mText;
        }
    if(choice.empty())
    {
        if(Slot(a)!=1){MissionGuard(a,mission,"waiting-client-choice");return false;}
        if(s.missionProposal.id)
        {Send(a,prefix+std::to_string(s.missionProposal.id)+"_"+std::to_string(s.missionProposal.token));return false;}
        if(b->mCursorObject->mCursorType!=CURSOR_TYPE_NORMAL||GetNativeDroppedCard269Held(b,1))
        {MissionGuard(a,mission,"choice-cursor-not-normal");return false;}
        for(int i=mission;i<3;++i)
        {
            auto* card=CardByRef(b,s.cards[i]);const auto* d=GetNativeDroppedCard269Data(card);float x=0,y=0;
            if(!card||!d||d->kind!=0||d->cost!=0||d->heldSlot!=255||!d->landed||!CardPickupPoint(b,card,x,y))continue;
            s.missionProposal=s.cards[i];
            Send(a,prefix+std::to_string(s.missionProposal.id)+"_"+std::to_string(s.missionProposal.token));return false;
        }
        MissionGuard(a,mission,"no-exposed-remaining-original-card");return false;
    }
    const auto tail=choice.substr(prefix.size());const auto split=tail.find('_');
    unsigned id=0,token=0;bool parsed=false;
    if(split!=std::string::npos)
    {
        const auto first=std::from_chars(tail.data(),tail.data()+split,id);
        const auto second=std::from_chars(tail.data()+split+1,tail.data()+tail.size(),token);
        parsed=first.ec==std::errc{}&&first.ptr==tail.data()+split&&second.ec==std::errc{}&&second.ptr==tail.data()+tail.size();
    }
    if(!Require(a,parsed&&id>0&&id<=65535&&token>0,"Source273 malformed exact mission-card agreement"))return false;
    int selected=-1;
    for(int i=mission;i<3;++i)if(s.cards[i].id==id&&s.cards[i].token==token)selected=i;
    if(!Require(a,selected>=mission,"Source273 choice is not an unconsumed original mission Ref"))return false;
    std::swap(s.cards[mission],s.cards[selected]); // Fixture ordering only; never move the actual Coin.
    if(!Barrier(a,"CARD_READY_"+std::to_string(mission)+"_"+std::to_string(id)+"_"+std::to_string(token)))
    {MissionGuard(a,mission,"waiting-exact-card-ready-barrier");return false;}
    s.missionAgreed=mission;
    NetTrace("SMOKE_SOURCE273_CARD_AGREED role=%s mission=%d id=%u token=%u originalSetPreserved=1",Role(a),mission,id,token);
    return true;
}
bool DropPlant(LawnApp* a,int index,int mission,uint16_t result,uint16_t parent)
{
    auto* b=a->mBoard;
    for(const auto original:s.originalCards)
    {
        const auto count=std::count_if(s.cards.begin(),s.cards.end(),[&](Ref r){return r.id==original.id&&r.token==original.token;});
        if(!Require(a,original.id&&original.token&&count==1,"Source273 initial mission Ref set was not preserved"))return false;
    }
    if(!AgreeMissionCard(a,mission))return false;
    const auto ref=s.cards[mission];auto* card=CardByRef(b,ref);
    for(int i=0;i<mission;++i)
        if(!Require(a,!CardByRef(b,s.cards[i]),"Source273 previously consumed exact mission card still exists"))return false;
    if(Slot(a)==1&&s.input==0)
    {
        if(!card||b->mCursorObject->mCursorType!=CURSOR_TYPE_NORMAL)
        {MissionGuard(a,mission,"pickup-card-or-cursor-unavailable");return false;}
        const auto* d=GetNativeDroppedCard269Data(card);
        if(!Require(a,d&&d->kind==0&&d->cost==0&&d->heldSlot==255,"Source273 mission card metadata differs before pickup"))return false;
        float x=0,y=0;if(!CardPickupPoint(b,card,x,y))
        {MissionGuard(a,mission,"agreed-card-point-not-exposed");return false;}
        if(!Require(a,s.missionAttempts<4,"Source273 exact mission-card pickup exhausted real pointer retries"))return false;
        ++s.missionAttempts;s.pickSamples=Samples(a);s.missionAt=GetTickCount();
        NetTrace("SMOKE_SOURCE273_CARD_PICK role=%s mission=%d attempt=%d wanted=%u token=%u pos=(%.2f,%.2f) point=(%.2f,%.2f) hit=%u samples=%u",
            Role(a),mission,s.missionAttempts,ref.id,ref.token,card->mPosX,card->mPosY,x,y,FindNativeDroppedCard269At(b,x,y)->mNetId,s.pickSamples);
        if(BoardClick(a,x,y))s.input=1;
        return false;
    }
    if(Slot(a)==1&&s.input==1)
    {
        auto* held=GetNativeDroppedCard269Held(b,1);const auto* d=GetNativeDroppedCard269Data(held);
        if(Samples(a)<=s.pickSamples)return false;
        if(!held||!d||held->mNetId!=ref.id||d->instanceToken!=ref.token)
        {
            if(!s.diagnostic||GetTickCount()-s.diagnostic>=2000)
            {
                s.diagnostic=GetTickCount();
                NetTrace("SMOKE_SOURCE273_CARD_WAIT role=%s mission=%d wanted=%u token=%u held=%u heldToken=%u cursor=%d samples=%u pickSamples=%u",
                    Role(a),mission,ref.id,ref.token,held?held->mNetId:0,d?d->instanceToken:0,int(b->mCursorObject->mCursorType),Samples(a),s.pickSamples);
            }
            if(held&&d)
            {
                // Release the actual wrong card through its genuine native
                // pointer command; never rewrite heldSlot or accept its ID.
                s.pickSamples=Samples(a);
                if(Click(a,float(b->mX+a->mDDInterface->mWideScreenOffsetX+500),
                    float(b->mY+a->mDDInterface->mWideScreenOffsetY+500),SDL_BUTTON_RIGHT))s.input=3;
            }
            else if(b->mCursorObject->mCursorType==CURSOR_TYPE_NORMAL&&GetTickCount()-s.missionAt>=1000&&Samples(a)>s.pickSamples+2)
                s.input=0;
            return false;
        }
        NetTrace("SMOKE_SOURCE273_CARD_HELD role=%s mission=%d id=%u token=%u attempt=%d samples=%u",
            Role(a),mission,held->mNetId,d->instanceToken,s.missionAttempts,Samples(a));
        if(BoardClick(a,float(b->GetCellCenterX(3,4)),float(b->GridToPixelY(3,4)+50)))s.input=2;
        return false;
    }
    if(Slot(a)==1&&s.input==3)
    {
        if(Samples(a)>s.pickSamples&&!GetNativeDroppedCard269Held(b,1)&&b->mCursorObject->mCursorType==CURSOR_TYPE_NORMAL)
        {s.input=0;NetTrace("SMOKE_SOURCE273_CARD_RELEASED role=%s mission=%d retry=%d",Role(a),mission,s.missionAttempts);}
        return false;
    }
    if(card)return false;
    return PlantProof(a,index,1,result,parent,0,3);
}
Zombie* Wave(LawnApp* a)
{
    auto* b=a->mBoard;Zombie* z=nullptr;Zombie* found=nullptr;int count=0;
    while(b->IterateZombies(z))if(!z->mMindControlled)
    {
        const auto* d=GetNativeSourceZombieData(z);
        if(!Require(a,d&&d->kind==0&&z->mZombieType==ZOMBIE_NORMAL&&z->mFromWave==1,
            "Source273 stock FLAG/untyped/non-source-wave enemy leaked"))return nullptr;
        ++count;found=z;
    }
    if(count!=1)return nullptr;
    const auto* d=GetNativeSourceZombieData(found);
    if(!s.wave.id)
    {
        if(!Require(a,found->mBodyHealth==270&&found->mBodyMaxHealth==270&&d->health==270.f,
            "Source273 first-wave initial HP differs"))return nullptr;
        s.wave={found->mNetId,d->instanceToken};s.firstWaveX=found->mPosX;s.waveSamples=Samples(a);
    }
    if(!Require(a,found->mNetId==s.wave.id&&d->instanceToken==s.wave.token&&found->mBodyHealth>0&&
        found->mBodyMaxHealth==270&&d->health>0&&!found->IsDeadOrDying(),
        "Source273 first-wave live source identity differs"))return nullptr;
    return found;
}
bool WaveVisible(LawnApp* a,Zombie* zombie,const char* capture)
{
    auto* b=a->mBoard;float rootX=0,rootY=0,shadowX=0,shadowY=0;
    if(!Require(a,GetNativeSourceZombie269NodePoint(zombie,"",rootX,rootY)&&
        GetNativeSourceZombie269NodePoint(zombie,"Shadow",shadowX,shadowY),
        "Source273 first-wave actual source model anchors unavailable"))return false;
    const float offsetX=float(b->mX+a->mDDInterface->mWideScreenOffsetX);
    const float offsetY=float(b->mY+a->mDDInterface->mWideScreenOffsetY);
    const float screenRootX=rootX+offsetX,screenRootY=rootY+offsetY;
    const float screenShadowX=shadowX+offsetX,screenShadowY=shadowY+offsetY;
    // Carrier mPosX excludes the source pose/root offset. Both genuine model
    // anchors must enter this peer's actual viewport, leaving body-width margin.
    if((std::min)(screenRootX,screenShadowX)<80.f||
        (std::max)(screenRootX,screenShadowX)>float(a->mWidth)-80.f||
        (std::min)(screenRootY,screenShadowY)<80.f||
        (std::max)(screenRootY,screenShadowY)>float(a->mHeight)-20.f)return false;
    if(!s.draws.contains("fusion_source273_"+std::string(capture)))
        NetTrace("SMOKE_SOURCE273_VISIBLE role=%s frame=%s id=%u token=%u carrier=(%.3f,%.3f) root=(%.3f,%.3f) shadow=(%.3f,%.3f) screenRoot=(%.3f,%.3f) screenShadow=(%.3f,%.3f) offset=(%.0f,%.0f) viewport=%dx%d marginX=80 marginY=20",
            Role(a),capture,s.wave.id,s.wave.token,zombie->mPosX,zombie->mPosY,rootX,rootY,shadowX,shadowY,
            screenRootX,screenRootY,screenShadowX,screenShadowY,offsetX,offsetY,a->mWidth,a->mHeight);
    return true;
}
bool SolarEvidence(LawnApp* a)
{
    if(!SolarShots())return true;
    if(s.frames.contains("fusion_source273_solar"))return Barrier(a,"SOLAR");
    auto* b=a->mBoard;Projectile* shot=nullptr;
    while(b->IterateProjectiles(shot))
    {
        const auto* d=GetNativeProjectileData(shot);
        if(shot->mDead||!shot->mNetId||!d||d->kind!=8||d->damage!=100||d->sunOnHit!=5||
            d->fireState||d->specialType||d->lastTorchId||d->lastTorchToken||d->effectVariant||
            d->melonEnhanced||d->isZombieBullet||d->hitLatched||d->umbrellaed||d->goldAttracted||
            shot->mProjectileType!=PROJECTILE_PEA||shot->mMotionType!=MOTION_STRAIGHT)continue;
        const float x=shot->mPosX+20.f+b->mX+a->mDDInterface->mWideScreenOffsetX;
        const float y=shot->mPosY+20.f+shot->mPosZ+b->mY+a->mDDInterface->mWideScreenOffsetY;
        if(!std::isfinite(x)||!std::isfinite(y)||x<32.f||x>float(a->mWidth)-32.f||
            y<110.f||y>float(a->mHeight)-32.f)continue;
        NetTrace("SMOKE_SOURCE273_SOLAR role=%s id=%u age=%d row=%d kind=%u damage=%d sunOnHit=%d fireState=%u raw=(%.3f,%.3f,%.3f) screen=(%.3f,%.3f) viewport=%dx%d samples=%u naturallyFired=1 actorWrites=0 frame=fusion_source273_solar",
            Role(a),shot->mNetId,shot->mProjectileAge,shot->mRow,d->kind,d->damage,d->sunOnHit,unsigned(d->fireState),
            shot->mPosX,shot->mPosY,shot->mPosZ,x,y,a->mWidth,a->mHeight,Samples(a));
        return Capture(a,"solar")&&Barrier(a,"SOLAR");
    }
    return false;
}
bool Final(LawnApp* a)
{
    auto* b=a->mBoard;const auto* c=GetNativeContext(b);const auto& view=c->adventure;
    if(!b->mPaused||view.wave!=1||view.run.tutorial.active||!Wave(a)||
        !PlantByRef(b,s.plants[1])||!PlantByRef(b,s.plants[5]))return false;
    if(a->NetIsHost()&&!Require(a,c->adventureEnemyCount==1&&c->adventureEnemies.contains(s.wave.token),"Source273 host source enemy counter/generation differs"))return false;
    LawnNet::NetBuffer proof;proof.WriteU16(view.wave);proof.WriteU16(view.maximumWaves);proof.WriteF32(view.countdown);
    proof.WriteU32(uint32_t(view.profile.completedLevels));proof.WriteI32(b->mSunMoney);proof.WriteI32(c->money);
    for(int index:{1,5}){proof.WriteU16(s.plants[index].id);proof.WriteU32(s.plants[index].token);}
    auto* actor=Wave(a);if(!actor||!WaveVisible(a,actor,"paused"))return false;const auto* source=GetNativeSourceZombieData(actor);
    proof.WriteU16(s.wave.id);proof.WriteU32(s.wave.token);proof.WriteI32(actor->mBodyHealth);proof.WriteF32(source->health);
    char tag[32];sprintf_s(tag,"FINAL_%08x",LawnNet::NetFnv1a32(proof.Data(),proof.Size()));
    if(!Capture(a,"paused")||!Barrier(a,tag))return false;
    NetTrace("SMOKE_SOURCE273_COMPLETE role=%s epoch=%u sourceLevel=1 wave=1/10 kind=0 id=%u token=%u rows=5 columns=10 initialSun=500 money=3000 missionCards=3 clientDropFusion=1 clientPaidFusion=1 tutorialCompleted=1 paused=1 sourceFullCampaign=0 trophy=NotExecuted actorWrites=0 clockWrites=0 selectionWrites=SDLOnly",
        Role(a),s.epoch,s.wave.id,s.wave.token);return true;
}
bool Farm(LawnApp*);
bool ObserveVictory(LawnApp*);
bool VictoryTick(LawnApp*);
bool NextChooser(LawnApp*);
namespace Three1055 {
struct State {
 int stage=0,playing=-1,pauseTick=0;uint32_t started=0,sample=0,pauseAt=0;
 bool born=false,pauseSent=false,resumeSent=false,cleaned=false,incoming=false,logged=false;
 Ref pea,torch,enemy;std::array<uint16_t,3> ids{};std::array<uint32_t,3> localUIDs{};
 std::string frozen;
} t;
bool Enabled(){const auto*f=std::getenv("PVZ_COOP_SMOKE_FUSION_THREE1055");return f&&!std::strcmp(f,"1");}
Projectile* Shot(Board*b,uint16_t id){Projectile*p=nullptr;while(b->IterateProjectiles(p))if(!p->mDead&&p->mNetId==id)return p;return nullptr;}
Zombie* Enemy(Board*b){Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&z->mNetId==t.enemy.id)if(const auto*d=GetNativeSourceZombieData(z);d&&d->instanceToken==t.enemy.token)return z;return nullptr;}
bool Child(const NativeProjectileData*d){return d&&d->kind==0&&d->fireState==1&&d->lastTorchId==t.torch.id&&d->lastTorchToken==t.torch.token;}
int Index(uint8_t phase){return phase==0?0:phase==3?1:phase==4?2:-1;}
std::string Identity(){return std::to_string(t.ids[0])+"_"+std::to_string(t.ids[1])+"_"+std::to_string(t.ids[2]);}
bool Ready(LawnApp*a){auto*b=a->mBoard;auto*c=a->mSeedChooserScreen;auto*button=c?c->mStartButton:nullptr;if(!button||button->mDisabled||button->mBtnNoDraw||c->mSeedsInFlight)return false;const float x=button->mX+button->mWidth*.5f,y=button->mY+button->mHeight*.5f;if(!button->IsMouseOver()){SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=x;m.motion.y=y;Require(a,SDL_PushEvent(&m),"Three1055 Ready hover failed");return false;}return Click(a,x,y);}
bool Setup(LawnApp*a)
{
 auto*b=a->mBoard;
 if(a->NetIsHost()&&!t.born){
  Plant*p=nullptr;while(b->IteratePlants(p))if(!p->mDead&&p->mIsOnBoard)return Require(a,false,"Three1055 unexpected initial live plant");
  Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&!z->IsDeadOrDying())return Require(a,false,"Three1055 unexpected initial live NPC");
  for(auto [kind,col]:{std::pair<uint16_t,int>{0,0},{1055,3}}){NativePlantData d;d.kind=kind;d.owner=LawnNet::NET_SHARED_OWNER;auto*plant=b->AddPlant(col,2,GetNativeSeedForPlant(kind),SEED_NONE,&d);if(!Require(a,plant&&GetNativePlantData(plant)&&plant->mPlantHealth==FusionFindPlant(kind)->maxHealth,"Three1055 disclosed free plant factory failed"))return false;}
  NativeSourceZombieSpawnRequest q;q.kind=0;q.row=2;q.fromWave=0;q.positioned=true;q.shadowX=float(b->GetCellCenterX(8,2));
  auto*enemy=SpawnNativeSourceZombie(b,q);if(!Require(a,enemy&&enemy->mBodyHealth==FusionFindZombieStats(0)->maxHealth,"Three1055 disclosed normal source NPC factory failed"))return false;t.born=true;
 }
 auto*p=At(b,0,2,0);auto*f=At(b,3,2,1055);Zombie*z=nullptr;
 while(b->IterateZombies(z))if(!z->mDead&&z->mRow==2)if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==0)break;
 if(!p||!f||!z)return false;const auto*pd=GetNativePlantData(p);const auto*fd=GetNativePlantData(f);const auto*zd=GetNativeSourceZombieData(z);
 if(!Require(a,pd&&fd&&zd&&p->mNetId&&f->mNetId&&z->mNetId&&pd->instanceToken&&fd->instanceToken&&zd->instanceToken&&
  p->mPlantHealth==FusionFindPlant(0)->maxHealth&&f->mPlantHealth==FusionFindPlant(1055)->maxHealth&&
  pd->owner==LawnNet::NET_SHARED_OWNER&&fd->owner==LawnNet::NET_SHARED_OWNER,"Three1055 real factory stats/identity differs"))return false;
 t.pea={p->mNetId,pd->instanceToken};t.torch={f->mNetId,fd->instanceToken};t.enemy={z->mNetId,zd->instanceToken};
 NetTrace("SMOKE_THREE1055_SETUP role=%s pea=%u peaToken=%u torch=%u torchToken=%u enemy=%u enemyToken=%u mode=0 level=1 validation=0 freeFactory=1 paidAcquisition=0 statWrites=0 clockWrites=0 RNGWrites=0",Role(a),t.pea.id,t.pea.token,t.torch.id,t.torch.token,t.enemy.id,t.enemy.token);return true;
}
bool Observe(LawnApp*a)
{
 auto*b=a->mBoard;std::array<uint16_t,3> newest{};std::array<int,3> ages{2147483647,2147483647,2147483647};Projectile*p=nullptr;
 while(b->IterateProjectiles(p))if(!p->mDead)if(const auto*d=GetNativeProjectileData(p)){
  if(a->NetIsHost()&&!t.incoming&&d->kind==0&&!d->fireState&&d->sourceRevision41&&d->sourceFromType41==0&&d->sourceMovingWay41==0&&d->damage==20&&p->mRow==2&&p->mPosX+20<b->GetCellCenterX(3,2)){
   t.incoming=true;NetTrace("SMOKE_THREE1055_INCOMING role=host id=%u kind=0 damage=20 source=1 from=0 way=0 naturalTimedShot=1",p->mNetId);
  }
  if(Child(d)){const int i=Index(d->specialType);if(i>=0&&p->mProjectileAge<ages[size_t(i)]){ages[size_t(i)]=p->mProjectileAge;newest[size_t(i)]=p->mNetId;}}
 }
 // Real native DataArray update order may advance one freshly staged child
 // once before this observer. A different1.5s conversion cannot fit this1tick window.
 if(a->NetIsHost()&&!t.ids[0]&&newest[0]&&newest[1]&&newest[2]&&
    *std::max_element(ages.begin(),ages.end())-*std::min_element(ages.begin(),ages.end())<=1){t.ids=newest;return true;}
 return t.ids[0]!=0;
}
bool CheckChildren(LawnApp*a,bool log)
{
 auto*b=a->mBoard;if(!Require(a,t.ids[0]&&t.ids[1]&&t.ids[2]&&t.ids[0]!=t.ids[1]&&t.ids[0]!=t.ids[2]&&t.ids[1]!=t.ids[2],"Three1055 three distinct children missing"))return false;
 for(size_t i=0;i<3;++i){auto*p=Shot(b,t.ids[i]);const auto*d=GetNativeProjectileData(p);const uint8_t phase=i==0?0:i==1?3:4;const uint8_t way=i?2:0;
  if(!p||!d)return false;const uint32_t uid=b->mProjectiles.DataArrayGetID(p);if(!t.localUIDs[i])t.localUIDs[i]=uid;
  if(!Require(a,uid&&uid==t.localUIDs[i]&&Child(d)&&d->specialType==phase&&d->damage==40&&d->sourceRevision41&&d->sourceFromType41==-1&&d->sourceMovingWay41==way&&d->sourceExistAnchorAge41==0&&d->sourceExistBaseSeconds41==0&&d->sourceUnmodifiedDamage369==0&&
   !d->isZombieBullet&&!d->effectVariant&&p->mNetGhost==a->NetIsClient()&&p->mProjectileAge>=0&&p->mRow==(i==0?2:i==1?1:3)&&p->mProjectileType==PROJECTILE_FIREBALL&&p->mMotionType==(i?MOTION_THREEPEATER:MOTION_STRAIGHT),"Three1055 child lost fresh source metadata or physical identity"))return false;
  if(log){Sexy::MemoryImage image(a);image.Create(256,256);image.Clear();Sexy::Graphics g(&image);g.mTransX=g.mTransY=128;
   if(!Require(a,DrawNativeFusionProjectile(&g,p),"Three1055 actual native projectile Draw refused"))return false;int alpha=0;if(const auto*bits=image.GetBits())for(int q=0;q<256*256;++q)alpha+=bool(bits[q]&0xff000000);
   if(!Require(a,alpha>8,"Three1055 actual native projectile Draw blank"))return false;
   NetTrace("SMOKE_THREE1055_CHILD role=%s phase=%u id=%u localUID=%u torch=%u torchToken=%u source=1 from=-1 way=%u base=0 anchor=0 damage=40 fire=1 age=%d alpha=%d row=%d actualNativeDraw=1",Role(a),phase,p->mNetId,uid,t.torch.id,t.torch.token,way,p->mProjectileAge,alpha,p->mRow);
  }
 }return true;
}
std::string Frozen(LawnApp*a){std::string out=Identity();for(auto id:t.ids){auto*p=Shot(a->mBoard,id);if(!p)return {};out+=':'+std::to_string(p->mProjectileAge);}return out;}
void Discover(LawnApp*a){if(t.ids[0])return;const auto prefix=Tag("THREE1055_IDS_");for(const auto&line:a->mNetManager->mChatLines)if(line.mSlot==0&&line.mText.starts_with(prefix)){unsigned x=0,y=0,z=0;if(std::sscanf(line.mText.c_str()+prefix.size(),"%u_%u_%u",&x,&y,&z)==3&&x&&y&&z&&x<65536&&y<65536&&z<65536)t.ids={uint16_t(x),uint16_t(y),uint16_t(z)};}}
bool OwnedShot(const NativeProjectileData*d){return Child(d)||(d&&d->kind==0&&d->sourceRevision41&&d->sourceFromType41==0&&!d->lastTorchId);}
bool Gone(Board*b){if(PlantByRef(b,t.pea)||PlantByRef(b,t.torch)||Enemy(b))return false;Projectile*p=nullptr;while(b->IterateProjectiles(p))if(!p->mDead&&OwnedShot(GetNativeProjectileData(p)))return false;return true;}
bool Update(LawnApp*a)
{
 if(a->mCoopSmokeResultWritten)return true;if(!t.started)t.started=GetTickCount();if(GetTickCount()-t.started>150000){a->CoopSmokeFail("Three1055 natural conversion/pause deadline");return true;}
 if(!a->mNetManager||!a->mNetManager->IsActive())return true;a->mCoopSmokePeerReady=true;
 if(t.stage==0){if(a->mNetManager->GetPlayerCount()!=2)return true;if(a->NetIsClient()){Send(a,"S273_THREE1055_BEGIN");t.stage=1;}else if(Has(a,1,"S273_THREE1055_BEGIN")){if(!Require(a,a->StartFusionSourceAdventure(1,false),"Three1055 real Adventure boot failed"))return true;t.stage=1;}return true;}
 auto*b=a->mBoard;const auto*c=GetNativeContext(b);if(!b||!c)return true;if(!World(a))return true;
 if(!Require(a,c->sourceCampaign41Enabled&&c->sourceCampaign41Key.mode==0&&c->sourceCampaign41Key.level==1&&!c->validation&&c->sourceDamageProfile41==LawnFusionGenerated41::SourceDamage41WorldProfile::OrdinaryAdventureDefault,"Three1055 authored source mode missing"))return true;
 const auto phase=c->selection.State().phase;
 if(t.stage==1){if(Choose(a))t.stage=2;}
 else if(t.stage==2){if(phase!=FusionBankPhase::Choosing){t.stage=3;return true;}if(Ready(a))t.stage=3;}
 else if(t.stage==3){if(phase!=FusionBankPhase::Playing||a->mSeedChooserScreen||a->mGameScene!=SCENE_PLAYING)return true;if(t.playing<0){t.playing=a->mAppCounter;return true;}if(a->mAppCounter==t.playing)return true;if(!t.pea.id&&!Setup(a))return true;if(Capture(a,"three1055_setup"))t.stage=4;}
 else if(t.stage==4){Observe(a);if(a->NetIsHost()&&t.ids[0]){if(!Require(a,t.incoming,"Three1055 no natural incoming source pea witnessed")||!CheckChildren(a,false))return true;if(!t.pauseSent)t.pauseSent=Escape(a);}if(b->mPaused)t.stage=5;}
 else if(t.stage==5){if(!b->mPaused)return true;if(a->NetIsHost()){if(!Send(a,Tag("THREE1055_IDS_"+Identity())))return true;}else Discover(a);if(!t.ids[0]||!CheckChildren(a,false))return true;
  if(!t.pauseAt){t.pauseAt=GetTickCount();t.sample=Samples(a);return true;}if(t.frozen.empty()){if(Samples(a)-t.sample<5)return true;t.frozen=Frozen(a);t.pauseTick=b->mMainCounter;t.sample=Samples(a);t.pauseAt=GetTickCount();return true;}
  if(Samples(a)-t.sample<5||GetTickCount()-t.pauseAt<500)return true;if(!Require(a,Frozen(a)==t.frozen&&b->mMainCounter==t.pauseTick,"Three1055 paused children clocks/generation advanced"))return true;
  if(!t.logged){if(!CheckChildren(a,true))return true;NetTrace("SMOKE_THREE1055_PAUSE role=%s ids=%s state=%s tick=%d frozen=1 hydrated=1",Role(a),Identity().c_str(),t.frozen.c_str(),b->mMainCounter);t.logged=true;}
  if(!Capture(a,"three1055_children")||!Capture(a,"three1055_paused")||!Barrier(a,"THREE1055_PAUSED_"+Identity()))return true;t.stage=6;
 }else if(t.stage==6){if(a->NetIsHost()&&!t.cleaned){if(auto*p=PlantByRef(b,t.pea))p->Die(255);if(auto*p=PlantByRef(b,t.torch))p->Die(255);if(auto*z=Enemy(b))z->DieNoLoot();Projectile*p=nullptr;while(b->IterateProjectiles(p))if(!p->mDead&&OwnedShot(GetNativeProjectileData(p)))p->Die();t.cleaned=true;}if(!Gone(b))return true;
  if(!Capture(a,"three1055_retired")||!Barrier(a,"THREE1055_RETIRED_"+Identity()))return true;t.sample=Samples(a);t.stage=7;
 }else if(t.stage==7){if(a->NetIsHost()&&!t.resumeSent){t.resumeSent=Escape(a);return true;}if(b->mPaused||a->GetDialogCount()||Samples(a)-t.sample<8)return true;if(!Require(a,Gone(b),"Three1055 owned descendants reappeared after resume"))return true;
  if(!Capture(a,"three1055_complete")||!Barrier(a,"THREE1055_COMPLETE_"+Identity()))return true;NetTrace("SMOKE_THREE1055_COMPLETE role=%s ids=%s sourceChildren=3 naturalTimedShot=1 realTorchCollision=1 actualAdventureBoot=1 freeFactory=1 paidAcquisition=0 pauseResume=1 postCleanupSnapshots=8 statWrites=0 clockWrites=0 RNGWrites=0",Role(a),Identity().c_str());a->CoopSmokeWriteResult(true,nullptr);
 }return true;
}
}

namespace Spruce36 {
struct State {
 int stage=0,playing=-1,pauseTick=0;uint32_t started=0,sample=0,pauseAt=0;
 bool born=false,pauseSent=false,resumeSent=false,cleaned=false,plantDraw=false,shotDraw=false,combatLogged=false;
 Ref plant;std::array<Ref,3> targets{};uint16_t shot=0;uint32_t shotUID=0;std::string frozen,clock;
} v;
bool Enabled(){const auto*f=std::getenv("PVZ_COOP_SMOKE_FUSION_SPRUCE36");return f&&!std::strcmp(f,"1");}
Zombie* Target(Board*b,size_t index){Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&z->mNetId==v.targets[index].id)if(const auto*d=GetNativeSourceZombieData(z);d&&d->instanceToken==v.targets[index].token)return z;return nullptr;}
bool Owned(const NativeProjectileData*d){return d&&d->kind==127&&d->sourceRevision41&&d->sourceFromType41==36;}
bool DrawPlant(LawnApp*a,Plant*p){Sexy::MemoryImage image(a);image.Create(320,320);image.Clear();Sexy::Graphics g(&image);g.mTransX=g.mTransY=160;if(!Require(a,DrawNativeFusionPlant(&g,p),"Spruce36 actual plant Draw refused"))return false;int alpha=0;if(const auto*bits=image.GetBits())for(int i=0;i<320*320;++i)alpha+=bool(bits[i]&0xff000000);if(!Require(a,alpha>8,"Spruce36 actual plant Draw blank"))return false;NetTrace("SMOKE_SPRUCE36_PLANT_DRAW role=%s plant=%u token=%u alpha=%d actualNativeDraw=1",Role(a),v.plant.id,v.plant.token,alpha);return true;}
bool Setup(LawnApp*a)
{
 auto*b=a->mBoard;
 if(a->NetIsHost()&&!v.born){
  Plant*p=nullptr;while(b->IteratePlants(p))if(!p->mDead&&p->mIsOnBoard)return Require(a,false,"Spruce36 unexpected initial live plant");
  Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&!z->IsDeadOrDying())return Require(a,false,"Spruce36 unexpected initial live NPC");
  NativePlantData d;d.kind=36;d.owner=LawnNet::NET_SHARED_OWNER;auto*plant=b->AddPlant(2,2,GetNativeSeedForPlant(36),SEED_NONE,&d);
  if(!Require(a,plant&&GetNativePlantData(plant)&&plant->mPlantHealth==FusionFindPlant(36)->maxHealth,"Spruce36 disclosed free factory failed"))return false;
  for(int col:{5,6,7}){NativeSourceZombieSpawnRequest q;q.kind=0;q.row=2;q.fromWave=0;q.positioned=true;q.shadowX=float(b->GetCellCenterX(col,2));auto*enemy=SpawnNativeSourceZombie(b,q);if(!Require(a,enemy&&enemy->mBodyHealth==270&&enemy->mBodyMaxHealth==270,"Spruce36 normal270HP target factory failed"))return false;}
  v.born=true;
 }
 auto*p=At(b,2,2,36);if(!p)return false;const auto*pd=GetNativePlantData(p);std::vector<Zombie*> enemies;Zombie*z=nullptr;
 while(b->IterateZombies(z))if(!z->mDead&&z->mRow==2)if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==0)enemies.push_back(z);
 if(enemies.size()!=3)return false;std::sort(enemies.begin(),enemies.end(),[](const Zombie*a,const Zombie*b){return a->mPosX<b->mPosX;});
 if(!Require(a,pd&&p->mNetId&&pd->instanceToken&&pd->owner==LawnNet::NET_SHARED_OWNER&&p->mPlantHealth==FusionFindPlant(36)->maxHealth,"Spruce36 source plant identity/stats differ"))return false;
 v.plant={p->mNetId,pd->instanceToken};for(size_t i=0;i<3;++i){const auto*d=GetNativeSourceZombieData(enemies[i]);if(!Require(a,d&&enemies[i]->mNetId&&d->instanceToken&&enemies[i]->mBodyMaxHealth==270,"Spruce36 target generation/maxHP differs"))return false;v.targets[i]={enemies[i]->mNetId,d->instanceToken};}
 NetTrace("SMOKE_SPRUCE36_SETUP role=%s plant=%u token=%u first=%u firstToken=%u second=%u secondToken=%u third=%u thirdToken=%u mode=0 level=1 validation=0 maxHP=270 freeFactory=1 paidAcquisition=0 statWrites=0 clockWrites=0 RNGWrites=0",Role(a),v.plant.id,v.plant.token,v.targets[0].id,v.targets[0].token,v.targets[1].id,v.targets[1].token,v.targets[2].id,v.targets[2].token);return true;
}
bool ObserveShot(LawnApp*a)
{
 auto*b=a->mBoard;Projectile*p=nullptr;
 if(v.shot)p=Three1055::Shot(b,v.shot);else {Projectile* candidate=nullptr;while(b->IterateProjectiles(candidate))if(!candidate->mDead&&Owned(GetNativeProjectileData(candidate))){p=candidate;break;}}
 if(!p)return true;const auto*d=GetNativeProjectileData(p);const uint32_t uid=b->mProjectiles.DataArrayGetID(p);
 if(!Require(a,Owned(d)&&uid&&p->mNetId&&d->damage==20&&!d->fireState&&!d->specialType&&!d->lastTorchId&&!d->lastTorchToken&&d->sourceMovingWay41==0&&d->sourceExistBaseSeconds41==0&&d->sourceExistAnchorAge41==0&&p->mRow==2&&p->mProjectileType==PROJECTILE_PEA&&p->mMotionType==MOTION_STRAIGHT&&p->mNetGhost==a->NetIsClient(),"Spruce36 natural127 source metadata/motion/ghost differs"))return false;
 if(!v.shot){v.shot=p->mNetId;v.shotUID=uid;}if(!Require(a,p->mNetId==v.shot&&uid==v.shotUID,"Spruce36 first projectile generation changed"))return false;
 if(!v.shotDraw){Sexy::MemoryImage image(a);image.Create(256,256);image.Clear();Sexy::Graphics g(&image);g.mTransX=g.mTransY=128;if(!Require(a,DrawNativeFusionProjectile(&g,p),"Spruce36 actual127 Draw refused"))return false;int alpha=0;if(const auto*bits=image.GetBits())for(int i=0;i<256*256;++i)alpha+=bool(bits[i]&0xff000000);if(!Require(a,alpha>8,"Spruce36 actual127 Draw blank"))return false;v.shotDraw=true;
  NetTrace("SMOKE_SPRUCE36_SHOT role=%s projectile=%u localUID=%u kind=127 source=1 from=36 way=0 damage=20 fire=0 row=2 ghost=%d age=%d alpha=%d actualNativeDraw=1 naturalTimedShot=1",Role(a),p->mNetId,uid,p->mNetGhost?1:0,p->mProjectileAge,alpha);
 }
 if(!s.frames.contains("fusion_source273_spruce36_shot"))Capture(a,"spruce36_shot");return true;
}
bool Combat(LawnApp*a)
{
 auto*b=a->mBoard;auto*p=PlantByRef(b,v.plant);if(!Require(a,p&&!p->mDead&&p->mPlantHealth==FusionFindPlant(36)->maxHealth,"Spruce36 original plant lost/damaged"))return false;
 std::array<int,3> hp{};for(size_t i=0;i<3;++i){auto*z=Target(b,i);if(!Require(a,z&&!z->IsDeadOrDying()&&!z->mMindControlled&&z->mBodyMaxHealth==270,"Spruce36 normal target died/replaced/MC"))return false;hp[i]=z->mBodyHealth;if(!Require(a,hp[i]>=250&&hp[i]<=270&&(i!=2||hp[i]==270),"Spruce36 extra/repeated damage or third target hit"))return false;}
 return hp==std::array<int,3>{250,250,270};
}
std::string Frozen(LawnApp*a){std::string out=std::to_string(v.shot);for(size_t i=0;i<3;++i){auto*z=Target(a->mBoard,i);if(!z)return {};out+=':'+std::to_string(z->mNetId)+':'+std::to_string(v.targets[i].token)+':'+std::to_string(z->mBodyHealth);}return out;}
std::string Clock(LawnApp*a){auto*p=PlantByRef(a->mBoard,v.plant);const auto*d=GetNativePlantData(p);return p&&d?std::to_string(p->mLaunchCounter)+':'+std::to_string(p->mShootingCounter)+':'+std::to_string(d->idleSeconds)+':'+std::to_string(d->shootSeconds):std::string{};}
bool Gone(Board*b){if(PlantByRef(b,v.plant))return false;for(size_t i=0;i<3;++i)if(Target(b,i))return false;Projectile*p=nullptr;while(b->IterateProjectiles(p))if(!p->mDead&&Owned(GetNativeProjectileData(p)))return false;return true;}
bool Update(LawnApp*a)
{
 if(a->mCoopSmokeResultWritten)return true;if(!v.started)v.started=GetTickCount();if(GetTickCount()-v.started>150000){a->CoopSmokeFail("Spruce36 natural pierce/render/pause deadline");return true;}
 if(!a->mNetManager||!a->mNetManager->IsActive())return true;a->mCoopSmokePeerReady=true;
 if(v.stage==0){if(a->mNetManager->GetPlayerCount()!=2)return true;if(a->NetIsClient()){Send(a,"S273_SPRUCE36_BEGIN");v.stage=1;}else if(Has(a,1,"S273_SPRUCE36_BEGIN")){if(!Require(a,a->StartFusionSourceAdventure(1,false),"Spruce36 actual authored Adventure boot failed"))return true;v.stage=1;}return true;}
 auto*b=a->mBoard;const auto*c=GetNativeContext(b);if(!b||!c)return true;if(!World(a))return true;
 if(!Require(a,!c->validation&&c->sourceCampaign41Enabled&&c->sourceCampaign41Key.mode==0&&c->sourceCampaign41Key.level==1&&c->sourceDamageProfile41==LawnFusionGenerated41::SourceDamage41WorldProfile::OrdinaryAdventureDefault,"Spruce36 ordinary source mode/profile missing"))return true;
 const auto phase=c->selection.State().phase;
 if(v.stage>=4&&v.stage<=6&&!ObserveShot(a))return true;
 if(v.stage==4&&v.plant.id&&a->NetIsHost()&&Combat(a)){if(!Require(a,v.shot&&v.shotDraw&&!Three1055::Shot(b,v.shot),"Spruce36 first shot not retired at real second HP debit"))return true;if(!v.pauseSent)v.pauseSent=Escape(a);}
 if(v.stage==1){if(Choose(a))v.stage=2;}
 else if(v.stage==2){if(phase!=FusionBankPhase::Choosing){v.stage=3;return true;}if(Three1055::Ready(a))v.stage=3;}
 else if(v.stage==3){if(phase!=FusionBankPhase::Playing||a->mSeedChooserScreen||a->mGameScene!=SCENE_PLAYING)return true;if(v.playing<0){v.playing=a->mAppCounter;return true;}if(a->mAppCounter==v.playing)return true;
  if(!Require(a,EnsureNativePlantVisuals(b,36)&&EnsureNativeProjectileVisuals(b,127),"Spruce36 actual source resources unavailable"))return true;if(Barrier(a,"SPRUCE36_RESOURCES"))v.stage=4;
 }else if(v.stage==4){if(!v.plant.id&&!Setup(a))return true;if(!v.plantDraw){if(!DrawPlant(a,PlantByRef(b,v.plant)))return true;v.plantDraw=true;}if(Capture(a,"spruce36_setup"))v.stage=5;
 }else if(v.stage==5){const bool done=Combat(a);if(a->mCoopSmokeResultWritten)return true;if(a->NetIsHost()&&done){if(!Require(a,v.shot&&v.shotDraw&&!Three1055::Shot(b,v.shot),"Spruce36 first shot not retired after two real HP debits"))return true;if(!v.pauseSent)v.pauseSent=Escape(a);}if(b->mPaused)v.stage=6;
 }else if(v.stage==6){if(!b->mPaused)return true;
  if(!v.pauseAt){v.pauseAt=GetTickCount();v.sample=Samples(a);return true;}if(v.frozen.empty()){if(Samples(a)-v.sample<5)return true;if(!Require(a,Combat(a)&&v.shot&&v.shotDraw&&s.frames.contains("fusion_source273_spruce36_shot")&&!Three1055::Shot(b,v.shot),"Spruce36 live ghost Draw/final HP/retirement evidence missing"))return true;v.frozen=Frozen(a);v.clock=Clock(a);v.pauseTick=b->mMainCounter;v.sample=Samples(a);v.pauseAt=GetTickCount();return true;}if(Samples(a)-v.sample<5||GetTickCount()-v.pauseAt<500)return true;if(!Require(a,Frozen(a)==v.frozen&&Clock(a)==v.clock&&b->mMainCounter==v.pauseTick,"Spruce36 paused HP/refs/clock changed"))return true;
  if(!v.combatLogged){NetTrace("SMOKE_SPRUCE36_COMBAT role=%s projectile=%u first=%u firstToken=%u hp1=250 second=%u secondToken=%u hp2=250 third=%u thirdToken=%u hp3=270 sameGenerations=1 sourceKind=0 shotGone=1",Role(a),v.shot,v.targets[0].id,v.targets[0].token,v.targets[1].id,v.targets[1].token,v.targets[2].id,v.targets[2].token);NetTrace("SMOKE_SPRUCE36_PAUSE role=%s state=%s clock=%s tick=%d frozen=1 snapshots=10",Role(a),v.frozen.c_str(),v.clock.c_str(),b->mMainCounter);v.combatLogged=true;}
  if(!Capture(a,"spruce36_combat")||!Capture(a,"spruce36_paused")||!Barrier(a,"SPRUCE36_PAUSED_"+std::to_string(v.shot)))return true;v.stage=7;
 }else if(v.stage==7){if(a->NetIsHost()&&!v.cleaned){if(auto*p=PlantByRef(b,v.plant))p->Die(255);for(size_t i=0;i<3;++i)if(auto*z=Target(b,i))z->DieNoLoot();Projectile*p=nullptr;while(b->IterateProjectiles(p))if(!p->mDead&&Owned(GetNativeProjectileData(p)))p->Die();v.cleaned=true;}if(!Gone(b))return true;if(!Capture(a,"spruce36_retired")||!Barrier(a,"SPRUCE36_RETIRED_"+std::to_string(v.shot)))return true;v.sample=Samples(a);v.stage=8;
 }else if(v.stage==8){if(a->NetIsHost()&&!v.resumeSent){v.resumeSent=Escape(a);return true;}if(b->mPaused||a->GetDialogCount()||Samples(a)-v.sample<8)return true;if(!Require(a,Gone(b),"Spruce36 owned actors reappeared after resume"))return true;if(!Capture(a,"spruce36_complete")||!Barrier(a,"SPRUCE36_COMPLETE_"+std::to_string(v.shot)))return true;NetTrace("SMOKE_SPRUCE36_COMPLETE role=%s projectile=%u mode=0 level=1 naturalTimedShot=1 liveDrawBoth=1 pauseResume=1 ownedCleanup=1 postCleanupSnapshots=8 freeFactory=1 paidAcquisition=0 statWrites=0 clockWrites=0 RNGWrites=0",Role(a),v.shot);a->CoopSmokeWriteResult(true,nullptr);
 }return true;
}
}

namespace Eat41 {
struct State{int stage=0,hp=0,initialHP=0,loss=0,bites=0,pauseTick=0;uint32_t started=0,pauseAt=0,sample=0;bool born=false,pauseSent=false,resumeSent=false,cleaned=false,combatPauseSent=false,finishResumeSent=false;Ref plant,zombie;std::string frozen;} e;
bool Enabled(){const auto*f=std::getenv("PVZ_COOP_SMOKE_FUSION_EAT41");return f&&!std::strcmp(f,"1");}
Zombie* Biter(Board*b){Zombie*z=nullptr;while(b->IterateZombies(z))if(z->mNetId==e.zombie.id)if(const auto*d=GetNativeSourceZombieData(z);d&&d->instanceToken==e.zombie.token&&!z->mDead)return z;return nullptr;}
std::string Frozen(LawnApp*a){auto*p=PlantByRef(a->mBoard,e.plant);auto*z=Biter(a->mBoard);if(!p||!z)return {};return std::to_string(p->mNetId)+":"+std::to_string(e.plant.token)+":"+std::to_string(p->mPlantHealth)+":"+std::to_string(z->mNetId)+":"+std::to_string(e.zombie.token)+":"+std::to_string(z->mBodyHealth)+":"+std::to_string(z->mMindControlled?1:0);}
bool Observe(LawnApp*a){auto*b=a->mBoard;auto*p=PlantByRef(b,e.plant);auto*z=Biter(b);const auto*pd=GetNativePlantData(p);const auto*zd=GetNativeSourceZombieData(z);if(!Require(a,p&&z&&pd&&zd&&pd->kind==1024&&zd->kind==0&&!p->mDead&&p->mPlantHealth>0&&!z->IsDeadOrDying()&&!z->mMindControlled,"Eat41 NoEffect owned generation died/replaced/mindcontrolled"))return false;
 if(!Require(a,zd->health==float(FusionFindZombieStats(0)->maxHealth)&&z->mBodyHealth==FusionFindZombieStats(0)->maxHealth,"Eat41 NoEffect biter HP changed"))return false;
 Plant*other=nullptr;while(b->IteratePlants(other))if(const auto*d=GetNativePlantData(other);d&&d->kind==9&&!other->mDead&&other->mPlantCol==2&&other->mRow==2)if(!Require(a,false,"Eat41 unexpected replacement plant9 born"))return false;
 if(p->mPlantHealth<e.hp){++e.bites;e.loss+=e.hp-p->mPlantHealth;NetTrace("SMOKE_EAT41_DEBIT role=%s plant=%u token=%u biter=%u biterToken=%u before=%d after=%d sameGeneration=1 MC=0 alive=1",Role(a),p->mNetId,pd->instanceToken,z->mNetId,zd->instanceToken,e.hp,p->mPlantHealth);}e.hp=p->mPlantHealth;return true;}

// Explicit free-factory behavior probes; acquisition/progression are not earned.
int CaseKind(){const char* v=std::getenv("PVZ_COOP_SMOKE_FUSION_EAT41_PLANT");if(!v||!*v)return 1024;int k=0;const auto q=std::from_chars(v,v+std::strlen(v),k);return q.ec==std::errc{}&&q.ptr==v+std::strlen(v)&&(k==1024||k==8||k==1021)?k:-1;}
bool PassiveAlive(LawnApp*a,int kind){auto*p=PlantByRef(a->mBoard,e.plant);auto*z=Biter(a->mBoard);const auto*pd=GetNativePlantData(p);const auto*zd=GetNativeSourceZombieData(z);return Require(a,p&&pd&&pd->kind==kind&&!p->mDead&&p->mPlantHealth>0&&z&&zd&&zd->kind==0&&!z->IsDeadOrDying()&&!z->mMindControlled,"Passive3 owned initial generation changed before contact");}
bool PassiveDraw(LawnApp*a,Plant*p,int kind){Sexy::MemoryImage image(a);image.Create(320,320);image.Clear();Sexy::Graphics g(&image);g.mTransX=g.mTransY=160;if(!Require(a,DrawNativeFusionPlant(&g,p),"Passive3 actual source plant Draw refused"))return false;int alpha=0;const auto*bits=image.GetBits();if(bits)for(int i=0;i<320*320;++i)alpha+=bool(bits[i]&0xff000000);if(!Require(a,alpha>=16,"Passive3 source plant Draw blank"))return false;NetTrace("SMOKE_PASSIVE3_DRAW role=%s kind=%d plant=%u token=%u alpha=%d actualNativeDraw=1",Role(a),kind,e.plant.id,e.plant.token,alpha);return true;}
bool PassiveCombat(LawnApp*a,int kind){auto*b=a->mBoard;auto*p=PlantByRef(b,e.plant);auto*z=Biter(b);const auto*zd=GetNativeSourceZombieData(z);const auto*stats=FusionFindZombieStats(0);if(!Require(a,z&&zd&&zd->kind==0&&!z->IsDeadOrDying()&&stats&&z->mBodyHealth==stats->maxHealth&&zd->health==float(stats->maxHealth),"Passive3 same biter generation/alive/normal HP changed"))return false;
 Plant*other=nullptr;while(b->IteratePlants(other))if(const auto*d=GetNativePlantData(other);d&&d->kind==9&&!other->mDead&&other->mPlantCol==2&&other->mRow==2){Require(a,false,"Passive3 unexpected replacement9");return false;}
 if(kind==8){if(p&&!p->mDead){Require(a,!z->mMindControlled&&p->mPlantHealth==e.initialHP,"Passive3 Hypno bite applied ordinary health damage or MC before retirement");return false;}return Require(a,z->mMindControlled,"Passive3 Hypno retired without same-generation friendly biter");}
 const auto*pd=GetNativePlantData(p);if(!Require(a,p&&pd&&pd->kind==kind&&!p->mDead&&p->mPlantHealth>0&&!z->mMindControlled,"Passive3 NoEffect died/replaced/mindcontrolled"))return false;
 if(p->mPlantHealth<e.hp){++e.bites;e.loss+=e.hp-p->mPlantHealth;NetTrace("SMOKE_PASSIVE3_DEBIT role=%s kind=%d plant=%u token=%u biter=%u biterToken=%u before=%d after=%d sameGeneration=1 MC=0 alive=1",Role(a),kind,e.plant.id,e.plant.token,e.zombie.id,e.zombie.token,e.hp,p->mPlantHealth);}e.hp=p->mPlantHealth;
 return e.bites>=2&&e.loss>=2*GetNativeSourceZombieBiteDamage(z,DAMAGE_PER_EAT);
}
bool PassiveUpdate(LawnApp*a,int kind,FusionBankPhase phase){auto*b=a->mBoard;
 if(e.stage==3){if(phase!=FusionBankPhase::Playing||a->mSeedChooserScreen||a->mGameScene!=SCENE_PLAYING)return true;
  if(a->NetIsHost()&&!e.born){const auto*def=FusionFindPlant(kind);if(!Require(a,def&&FusionUsesSource41Plant(kind),"Passive3 source cohort/profile missing"))return true;NativePlantData d;d.kind=uint16_t(kind);d.owner=LawnNet::NET_SHARED_OWNER;auto*p=b->AddPlant(2,2,GetNativeSeedForPlant(uint16_t(kind)),SEED_NONE,&d);if(!Require(a,p&&GetNativePlantData(p)&&p->mPlantHealth==def->maxHealth,"Passive3 free source plant factory failed"))return true;
   NativeSourceZombieSpawnRequest q;q.kind=0;q.row=2;q.fromWave=0;q.positioned=true;q.shadowX=float(b->GetCellCenterX(2,2)+250);auto*z=SpawnNativeSourceZombie(b,q);if(!Require(a,z&&GetNativeSourceZombieData(z),"Passive3 source0 factory failed"))return true;e.born=true;}
  if(!e.plant.id){auto*p=At(b,2,2,uint16_t(kind));Zombie*z=nullptr;while(b->IterateZombies(z))if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==0&&z->mRow==2&&!z->mDead)break;if(!p||!z)return true;const auto*pd=GetNativePlantData(p);const auto*zd=GetNativeSourceZombieData(z);const auto*def=FusionFindPlant(kind);const auto*stats=FusionFindZombieStats(0);if(!Require(a,pd&&zd&&def&&stats&&p->mPlantHealth==p->mPlantMaxHealth&&p->mPlantHealth==def->maxHealth&&z->mBodyHealth==stats->maxHealth&&(!a->NetIsHost()||NativeSourceEatEffect41OwnsReaction(z,p)),"Passive3 source stats/reaction missing"))return true;e.plant={p->mNetId,pd->instanceToken};e.zombie={z->mNetId,zd->instanceToken};e.initialHP=e.hp=p->mPlantHealth;
   NetTrace("SMOKE_PASSIVE3_SETUP role=%s kind=%d mode=0 level=1 validation=0 plant=%u token=%u biter=%u biterToken=%u hp=%d freeFactory=1 progressionUnearned=1 paidAcquisition=0 statWrites=0 clockWrites=0 RNGWrites=0 biterHP=%d",Role(a),kind,e.plant.id,e.plant.token,e.zombie.id,e.zombie.token,e.hp,z->mBodyHealth);if(!PassiveDraw(a,p,kind))return true;}
  if(!PassiveAlive(a,kind)||!Capture(a,"passive41_setup")||!Barrier(a,"PASSIVE3_SETUP"))return true;if(a->NetIsHost()&&!e.pauseSent)e.pauseSent=Escape(a);if(b->mPaused)e.stage=4;
 }else if(e.stage==4){if(!b->mPaused)return true;if(!PassiveAlive(a,kind))return true;if(!e.pauseAt){e.pauseAt=GetTickCount();e.sample=Samples(a);return true;}if(e.frozen.empty()){if(Samples(a)-e.sample<5)return true;e.frozen=Frozen(a);e.pauseTick=b->mMainCounter;e.sample=Samples(a);e.pauseAt=GetTickCount();return true;}if(Samples(a)-e.sample<5||GetTickCount()-e.pauseAt<500)return true;if(!Require(a,!e.frozen.empty()&&Frozen(a)==e.frozen&&b->mMainCounter==e.pauseTick,"Passive3 paused state/clock changed"))return true;
  if(!Capture(a,"passive41_pause")||!Barrier(a,"PASSIVE3_PAUSE_"+e.frozen))return true;NetTrace("SMOKE_PASSIVE3_PAUSE role=%s kind=%d state=%s tick=%d frozen=1 canonicalShared=1",Role(a),kind,e.frozen.c_str(),e.pauseTick);e.stage=5;
 }else if(e.stage==5){if(a->NetIsHost()&&!e.resumeSent){e.resumeSent=Escape(a);return true;}if(b->mPaused||a->GetDialogCount())return true;if(!PassiveAlive(a,kind)||!Capture(a,"passive41_resumed")||!Barrier(a,"PASSIVE3_RESUMED"))return true;e.stage=6;
 }else if(e.stage==6){const bool ready=PassiveCombat(a,kind);if(a->mCoopSmokeResultWritten)return true;if(a->NetIsHost()&&ready&&!e.combatPauseSent)e.combatPauseSent=Escape(a);if(!b->mPaused||!ready)return true;
  auto*z=Biter(b);auto*p=PlantByRef(b,e.plant);const std::string final=std::to_string(e.plant.id)+":"+std::to_string(e.plant.token)+":"+std::to_string(p&&!p->mDead?p->mPlantHealth:0)+":"+std::to_string(e.zombie.id)+":"+std::to_string(e.zombie.token)+":"+std::to_string(z->mBodyHealth)+":"+std::to_string(z->mMindControlled?1:0);
  if(!Capture(a,"passive41_combat")||!Barrier(a,"PASSIVE3_COMBAT_"+final))return true;NetTrace("SMOKE_PASSIVE3_COMBAT role=%s kind=%d plant=%u token=%u biter=%u biterToken=%u initialHP=%d hp=%d loss=%d deltas=%d MC=%d plantRetired=%d biterHP=%d sameGeneration=1 state=%s",Role(a),kind,e.plant.id,e.plant.token,e.zombie.id,e.zombie.token,e.initialHP,p&&!p->mDead?p->mPlantHealth:0,e.loss,e.bites,z->mMindControlled?1:0,!p||p->mDead?1:0,z->mBodyHealth,final.c_str());e.stage=7;
 }else if(e.stage==7){if(a->NetIsHost()&&!e.cleaned){if(auto*p=PlantByRef(b,e.plant))p->Die(255);if(auto*z=Biter(b))z->DieNoLoot();e.cleaned=true;}if(PlantByRef(b,e.plant)||Biter(b))return true;e.sample=Samples(a);e.stage=8;
 }else if(e.stage==8){if(a->NetIsHost()&&!e.finishResumeSent){e.finishResumeSent=Escape(a);return true;}if(b->mPaused||a->GetDialogCount()||Samples(a)-e.sample<8)return true;if(!Capture(a,"passive41_complete")||!Barrier(a,"PASSIVE3_COMPLETE"))return true;NetTrace("SMOKE_PASSIVE3_COMPLETE role=%s kind=%d mode=0 level=1 actualAdventureBoot=1 freeFactory=1 paidAcquisition=0 naturalBite=1 pauseResume=1 statWrites=0 clockWrites=0 RNGWrites=0",Role(a),kind);a->CoopSmokeWriteResult(true,nullptr);
 }return true;
}

bool Update(LawnApp*a){if(a->mCoopSmokeResultWritten)return true;if(!Require(a,CaseKind()>0,"Eat41 unsupported explicit plant case"))return true;if(!e.started)e.started=GetTickCount();if(GetTickCount()-e.started>150000){a->CoopSmokeFail("Eat41 actual campaign bite/pause deadline");return true;}if(!a->mNetManager||!a->mNetManager->IsActive())return true;a->mCoopSmokePeerReady=true;
 if(e.stage==0){if(a->mNetManager->GetPlayerCount()!=2)return true;if(a->NetIsClient()){Send(a,"S273_EAT41_BEGIN");e.stage=1;}else if(Has(a,1,"S273_EAT41_BEGIN")){if(!Require(a,a->StartFusionSourceAdventure(1,false),"Eat41 actual StartFusionSourceAdventure failed"))return true;e.stage=1;}return true;}
 auto*b=a->mBoard;const auto*c=GetNativeContext(b);if(!b||!c){if(a->NetIsClient())Send(a,"S273_EAT41_BEGIN");return true;}if(!s.epoch)s.epoch=c->epoch;
 if(!Require(a,!c->validation&&c->adventure.enabled&&!c->adventureTeardown&&c->sourceCampaign41Enabled&&c->sourceCampaign41Key.mode==0&&c->sourceCampaign41Key.level==1&&FindFusionCampaign41(c->sourceCampaign41Key)&&c->sourceDamageProfile41==LawnFusionGenerated41::SourceDamage41WorldProfile::OrdinaryAdventureDefault&&c->epoch==s.epoch&&!a->mFusionRuntime,"Eat41 real authored mode0 descriptor/profile missing"))return true;
 const auto&bank=c->selection.State();
 if(CaseKind()!=1024&&e.stage>=3)return PassiveUpdate(a,CaseKind(),bank.phase);
 if(e.stage==1){if(Choose(a))e.stage=2;}
 else if(e.stage==2){if(bank.phase!=FusionBankPhase::Choosing){e.stage=3;return true;}auto*chooser=a->mSeedChooserScreen;auto*button=chooser?chooser->mStartButton:nullptr;if(!button||button->mDisabled||button->mBtnNoDraw||chooser->mSeedsInFlight)return true;const float x=button->mX+button->mWidth*.5f,y=button->mY+button->mHeight*.5f;if(!button->IsMouseOver()){SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=x;m.motion.y=y;Require(a,SDL_PushEvent(&m),"Eat41 Ready hover failed");}else if(Click(a,x,y))e.stage=3;}
 else if(e.stage==3){if(bank.phase!=FusionBankPhase::Playing||a->mSeedChooserScreen||a->mGameScene!=SCENE_PLAYING)return true;
 if(a->NetIsHost()&&!e.born){NativePlantData d;d.kind=1024;d.owner=LawnNet::NET_SHARED_OWNER;auto*p=b->AddPlant(2,2,GetNativeSeedForPlant(1024),SEED_NONE,&d);if(!Require(a,p&&GetNativePlantData(p)&&p->mPlantHealth==FusionFindPlant(1024)->maxHealth,"Eat41 free1024 factory failed"))return true;NativeSourceZombieSpawnRequest q;q.kind=0;q.row=2;q.fromWave=0;q.positioned=true;q.shadowX=float(b->GetCellCenterX(2,2)+55);auto*z=SpawnNativeSourceZombie(b,q);if(!Require(a,z&&GetNativeSourceZombieData(z),"Eat41 real source0 factory failed"))return true;e.born=true;}
 if(!e.plant.id){auto*p=At(b,2,2,1024);Zombie*z=nullptr;while(b->IterateZombies(z))if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==0&&z->mRow==2&&!z->mDead)break;if(!p||!z)return true;const auto*pd=GetNativePlantData(p);const auto*zd=GetNativeSourceZombieData(z);e.plant={p->mNetId,pd->instanceToken};e.zombie={z->mNetId,zd->instanceToken};e.initialHP=e.hp=p->mPlantHealth;
 if(!Require(a,e.hp==p->mPlantMaxHealth&&e.hp==FusionFindPlant(1024)->maxHealth&&z->mBodyHealth==FusionFindZombieStats(0)->maxHealth&&(!a->NetIsHost()||NativeSourceEatEffect41OwnsReaction(z,p)),"Eat41 initial source stats/bound reaction missing"))return true;
 NetTrace("SMOKE_EAT41_SETUP role=%s mode=0 level=1 validation=0 plant=%u token=%u biter=%u biterToken=%u hp=%d freeFactory=1 progressionUnearned=1 statWrites=0 clockWrites=0 RNGWrites=0",Role(a),p->mNetId,pd->instanceToken,z->mNetId,zd->instanceToken,e.hp);}if(!Observe(a))return true;if(Capture(a,"eat41_setup")&&Barrier(a,"EAT41_SETUP"))e.stage=4;}
 else if(e.stage==4){if(!Observe(a))return true;auto*z=Biter(b);if(e.loss<3*GetNativeSourceZombieBiteDamage(z,DAMAGE_PER_EAT)||e.bites<2)return true;if(!Capture(a,"eat41_bitten")||!Barrier(a,"EAT41_BITTEN"))return true;if(a->NetIsHost()&&!e.pauseSent)e.pauseSent=Escape(a);if(b->mPaused)e.stage=5;}
 else if(e.stage==5){if(!b->mPaused)return true;if(!e.pauseAt){e.pauseAt=GetTickCount();e.sample=Samples(a);return true;}if(e.frozen.empty()){if(Samples(a)-e.sample<5)return true;e.frozen=Frozen(a);e.pauseTick=b->mMainCounter;e.sample=Samples(a);e.pauseAt=GetTickCount();return true;}if(Samples(a)-e.sample<5||GetTickCount()-e.pauseAt<500)return true;if(!Require(a,!e.frozen.empty()&&Frozen(a)==e.frozen&&b->mMainCounter==e.pauseTick,"Eat41 paused clocks/owned fields changed"))return true;if(!Capture(a,"eat41_pause")||!Barrier(a,"EAT41_PAUSE_"+e.frozen))return true;NetTrace("SMOKE_EAT41_PAUSE role=%s state=%s tick=%d frozen=1 canonicalShared=1",Role(a),e.frozen.c_str(),e.pauseTick);e.stage=6;}
 else if(e.stage==6){if(a->NetIsHost()&&!e.resumeSent){e.resumeSent=Escape(a);return true;}if(b->mPaused||a->GetDialogCount())return true;if(!Observe(a)||!Capture(a,"eat41_resumed")||!Barrier(a,"EAT41_RESUMED"))return true;e.sample=Samples(a);e.stage=7;}
 else if(e.stage==7){if(!Observe(a))return true;NetTrace("SMOKE_EAT41_COMBAT role=%s plant=%u token=%u biter=%u biterToken=%u initialHP=%d hp=%d loss=%d deltas=%d NoEffect=1 MC=0 sameGeneration=1",Role(a),e.plant.id,e.plant.token,e.zombie.id,e.zombie.token,e.initialHP,e.hp,e.loss,e.bites);e.stage=8;}
 else if(e.stage==8){if(a->NetIsHost()&&!e.cleaned){if(auto*p=PlantByRef(b,e.plant))p->Die(255);if(auto*z=Biter(b))z->DieNoLoot();e.cleaned=true;}if(PlantByRef(b,e.plant)||Biter(b))return true;e.sample=Samples(a);e.stage=9;}
 else if(e.stage==9){if(Samples(a)-e.sample<8||!Capture(a,"eat41_complete")||!Barrier(a,"EAT41_COMPLETE"))return true;NetTrace("SMOKE_EAT41_COMPLETE role=%s mode=0 level=1 actualAdventureBoot=1 freeProbe=1024 naturalBite=1 pauseResume=1 statWrites=0 clockWrites=0 RNGWrites=0",Role(a));a->CoopSmokeWriteResult(true,nullptr);}
 return true;}
}

namespace Mutable1425 {
struct State {
 int stage=0,playing=-1,pauseTick=0,grownDamage=0;uint32_t started=0,sample=0,pauseAt=0,diagnostic=0;
 bool born=false,nearBorn=false,pauseSent=false,resumeSent=false,resumeObserved=false,cleaned=false,logged=false;
 Ref plant,farEnemy,nearEnemy;std::set<uint16_t> shots;int maxDamage=0;std::string frozen,local;
} m;
bool Enabled(){const auto*f=std::getenv("PVZ_COOP_SMOKE_FUSION_MUTABLE1425");return f&&!std::strcmp(f,"1");}
Zombie* Enemy(Board*b,Ref r){Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&z->mNetId==r.id)if(const auto*d=GetNativeSourceZombieData(z);d&&d->instanceToken==r.token)return z;return nullptr;}
bool Owned(const NativeProjectileData*d){return d&&d->sourceRevision41&&d->sourceFromType41==1425;}
struct Writer {
 LawnNet::NetBuffer b;bool valid=true;
 void U8(uint8_t&v){b.WriteU8(v);}void U16(uint16_t&v){b.WriteU16(v);}void U32(uint32_t&v){b.WriteU32(v);}
 void I32(int&v){b.WriteI32(v);}void F32(float&v){b.WriteF32(v);}void Bool(bool&v){b.WriteU8(v?1:0);}
};
std::string Hash(const LawnNet::NetBuffer&b){char out[16];sprintf_s(out,"%08x",LawnNet::NetFnv1a32(b.Data(),b.Size()));return out;}
float Damage54(const SourcePlantAttack41State&v){for(unsigned i=0;i<v.damageCount;++i)if(v.damageEntries[i].key==54)return v.damageEntries[i].value;return 0;}
std::string Frozen(LawnApp*a){auto*p=PlantByRef(a->mBoard,m.plant);const auto*d=GetNativePlantData(p);if(!p||!d)return {};Writer w;auto copy=d->sourceAttack41;FieldsSourcePlantAttack41<false>(w,copy);w.b.WriteU16(p->mNetId);w.b.WriteU32(d->instanceToken);w.b.WriteI32(p->mPlantHealth);w.b.WriteU8(d->owner);w.b.WriteU16(d->firstParent);w.b.WriteU16(d->secondParent);return w.valid?Hash(w.b):std::string{};}
std::string Local(LawnApp*a){auto*p=PlantByRef(a->mBoard,m.plant);SourceAttackTimelinePose41 q;if(!p||!QueryNativeSourceAttackTimeline41(p,q))return {};LawnNet::NetBuffer b;b.WriteI32(a->mBoard->mMainCounter);b.WriteF32(q.seconds);b.WriteF32(q.outgoingSeconds);b.WriteF32(q.incomingWeight);return Hash(b);}
bool Draw(LawnApp*a,const char*phase){auto*p=PlantByRef(a->mBoard,m.plant);if(!p)return false;Sexy::MemoryImage image(a);image.Create(320,320);image.Clear();Sexy::Graphics g(&image);g.mTransX=g.mTransY=160;if(!Require(a,DrawNativeFusionPlant(&g,p),"Mutable1425 actual source Draw refused"))return false;int alpha=0;if(const auto*bits=image.GetBits())for(int i=0;i<320*320;++i)alpha+=bool(bits[i]&0xff000000);if(!Require(a,alpha>8,"Mutable1425 actual source Draw blank"))return false;NetTrace("SMOKE_MUTABLE1425_DRAW role=%s plant=%u token=%u phase=%s alpha=%d actualNativeDraw=1",Role(a),m.plant.id,m.plant.token,phase,alpha);return true;}
bool Setup(LawnApp*a){auto*b=a->mBoard;
 if(a->NetIsHost()&&!m.born){
  if(!Require(a,FindFusionRecipe(0,9)&&FindFusionRecipe(0,9)->result==1425&&FindFusionRecipe(9,0)&&FindFusionRecipe(9,0)->result==1425,"Mutable1425 real two-direction recipe missing"))return false;
  NativePlantData seed;seed.kind=0;seed.owner=LawnNet::NET_SHARED_OWNER;auto*parent=TrySpawnNativeFusionPlant(b,2,2,seed);if(!Require(a,parent,"Mutable1425 disclosed free0 prerequisite failed"))return false;
  const Ref old{parent->mNetId,GetNativePlantData(parent)->instanceToken};seed.kind=9;auto*child=TrySpawnNativeFusionPlant(b,2,2,seed);
  if(!Require(a,child&&!PlantByRef(b,old)&&GetNativePlantData(child)&&GetNativePlantData(child)->kind==1425,"Mutable1425 actual world recipe did not replace0 with1425"))return false;
  NativeSourceZombieSpawnRequest q;q.kind=0;q.row=2;q.fromWave=0;q.positioned=true;q.shadowX=float(b->GetCellCenterX(9,2));auto*z=SpawnNativeSourceZombie(b,q);if(!Require(a,z,"Mutable1425 genuine farEnemy NPC factory failed"))return false;m.born=true;
 }
 auto*p=At(b,2,2,1425);if(!p)return false;const auto*d=GetNativePlantData(p);
 if(!Require(a,d&&d->owner==LawnNet::NET_SHARED_OWNER&&d->firstParent==0&&d->secondParent==9&&!d->packetId&&d->sourceAttack41.policy==SourcePlantAttack41Policy::PeaScaredy1425&&NativePlantSourceAttack41Valid(*d)&&p->mPlantHealth==FusionFindPlant(1425)->maxHealth,"Mutable1425 genuine recipe provenance/stats/typed ledger differs"))return false;
 Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&z->mRow==2)if(const auto*t=GetNativeSourceZombieData(z);t&&t->kind==0)break;if(!z)return false;
 m.plant={p->mNetId,d->instanceToken};m.farEnemy={z->mNetId,GetNativeSourceZombieData(z)->instanceToken};
 NetTrace("SMOKE_MUTABLE1425_SETUP role=%s plant=%u token=%u far=%u farToken=%u owner=255 parents=0,9 mode=0 level=1 validation=0 actualRecipe=0+9 freeWorld=1 paidAcquisition=0 statWrites=0 clockWrites=0 RNGWrites=0",Role(a),m.plant.id,m.plant.token,m.farEnemy.id,m.farEnemy.token);return true;
}
bool Observe(LawnApp*a){auto*b=a->mBoard;auto*p=PlantByRef(b,m.plant);const auto*d=GetNativePlantData(p);
 if(!Require(a,p&&d&&p->mPlantHealth>0&&NativePlantSourceAttack41Valid(*d),"Mutable1425 owned plant died/replaced or invalid typed state"))return false;
 Projectile*q=nullptr;while(b->IterateProjectiles(q))if(!q->mDead&&Owned(GetNativeProjectileData(q))){const auto*t=GetNativeProjectileData(q);if(!Require(a,t->kind==0&&t->sourceMovingWay41==0&&t->damage>20&&q->mNetGhost==a->NetIsClient(),"Mutable1425 natural projectile captured state differs"))return false;
  if(m.shots.insert(q->mNetId).second){m.maxDamage=(std::max)(m.maxDamage,t->damage);NetTrace("SMOKE_MUTABLE1425_SHOT role=%s plant=%u token=%u projectile=%u damage=%d self4=%.9g damage54=%.9g ghost=%d natural=1 capturedAtBirth=1",Role(a),m.plant.id,m.plant.token,q->mNetId,t->damage,d->sourceAttack41.selfSpeed,Damage54(d->sourceAttack41),int(q->mNetGhost));}}
 return true;
}
bool Fear(LawnApp*a){auto*p=PlantByRef(a->mBoard,m.plant);const auto*d=GetNativePlantData(p);return p&&d&&d->sourceAttack41.timeline.nearZombie&&d->sourceAttack41.selfSpeedPresent&&d->sourceAttack41.selfSpeed==0&&d->sourceAttack41.speedAdder==0&&Damage54(d->sourceAttack41)>0&&d->sourceAttack41.damage>=m.grownDamage&&d->sourceAttack41.attributeSpeed<1;}
bool Gone(Board*b){if(PlantByRef(b,m.plant)||Enemy(b,m.farEnemy)||Enemy(b,m.nearEnemy))return false;Projectile*p=nullptr;while(b->IterateProjectiles(p))if(!p->mDead&&Owned(GetNativeProjectileData(p)))return false;return true;}
void Next(int stage){m.stage=stage;m.pauseAt=0;m.frozen.clear();m.local.clear();m.logged=false;m.pauseSent=false;m.resumeSent=false;m.resumeObserved=false;}
bool PauseProof(LawnApp*a,const char*phase){auto*b=a->mBoard;if(!b->mPaused)return false;if(!m.pauseAt){m.pauseAt=GetTickCount();m.sample=Samples(a);return false;}if(m.frozen.empty()){if(Samples(a)-m.sample<5)return false;m.frozen=Frozen(a);m.local=Local(a);m.pauseTick=b->mMainCounter;m.sample=Samples(a);m.pauseAt=GetTickCount();return false;}if(Samples(a)-m.sample<5||GetTickCount()-m.pauseAt<500)return false;
 if(!Require(a,!m.frozen.empty()&&!m.local.empty()&&Frozen(a)==m.frozen&&Local(a)==m.local&&b->mMainCounter==m.pauseTick,"Mutable1425 paused canonical/local cursor changed"))return false;
 auto*p=PlantByRef(b,m.plant);const auto&v=GetNativePlantData(p)->sourceAttack41;
 if(!m.logged){if(!Draw(a,phase))return false;NetTrace("SMOKE_MUTABLE1425_STATE role=%s phase=%s plant=%u token=%u damage=%d self4=%.9g adder=%.9g attributeSpeed=%.9g damage54=%.9g shootSpeed=%.9g hash=%s localClock=%s canonicalShared=1 paused=1",Role(a),phase,m.plant.id,m.plant.token,v.damage,v.selfSpeed,v.speedAdder,v.attributeSpeed,Damage54(v),v.shootSpeed,m.frozen.c_str(),m.local.c_str());m.logged=true;}
 return Capture(a,phase)&&Barrier(a,"M1425_"+std::string(phase)+"_"+m.frozen);
}
bool Update(LawnApp*a){if(a->mCoopSmokeResultWritten)return true;if(!m.started)m.started=GetTickCount();if(GetTickCount()-m.started>150000){NetTrace("SMOKE_MUTABLE1425_MISSING role=%s stage=%d shots=%u maxDamage=%d plant=%u token=%u",Role(a),m.stage,unsigned(m.shots.size()),m.maxDamage,m.plant.id,m.plant.token);a->CoopSmokeFail("Mutable1425 bounded natural growth/fear/pause deadline");return true;}
 if(!a->mNetManager||!a->mNetManager->IsActive())return true;a->mCoopSmokePeerReady=true;
 if(m.stage==0){if(a->mNetManager->GetPlayerCount()!=2)return true;if(a->NetIsClient()){Send(a,"S273_MUTABLE1425_BEGIN");m.stage=1;}else if(Has(a,1,"S273_MUTABLE1425_BEGIN")){if(!Require(a,a->StartFusionSourceAdventure(1,false),"Mutable1425 real Adventure boot failed"))return true;m.stage=1;}return true;}
 auto*b=a->mBoard;const auto*c=GetNativeContext(b);if(!b||!c||!World(a))return true;if(!Require(a,!c->validation&&c->sourceCampaign41Enabled&&c->sourceCampaign41Key.mode==0&&c->sourceCampaign41Key.level==1,"Mutable1425 actual authored world missing"))return true;
 if(m.stage==1){if(Choose(a))m.stage=2;}
 else if(m.stage==2){if(c->selection.State().phase!=FusionBankPhase::Choosing){m.stage=3;return true;}if(Three1055::Ready(a))m.stage=3;}
 else if(m.stage==3){if(c->selection.State().phase!=FusionBankPhase::Playing||a->mSeedChooserScreen||a->mGameScene!=SCENE_PLAYING)return true;if(m.playing<0){m.playing=a->mAppCounter;return true;}if(a->mAppCounter==m.playing)return true;if(!m.plant.id&&!Setup(a))return true;if(!Draw(a,"mutable1425_setup")||!Capture(a,"mutable1425_setup")||!Barrier(a,"M1425_SETUP"))return true;m.stage=4;}
 else if(m.stage==4){if(!Observe(a))return true;auto*p=PlantByRef(b,m.plant);const auto&v=GetNativePlantData(p)->sourceAttack41;if(a->NetIsHost()&&m.shots.size()>=3&&m.maxDamage>=23&&v.selfSpeed>=.149f&&Damage54(v)>0&&!m.pauseSent)m.pauseSent=Escape(a);if(b->mPaused)Next(5);}
 else if(m.stage==5){if(!Observe(a))return true;const auto&v=GetNativePlantData(PlantByRef(b,m.plant))->sourceAttack41;if(!Require(a,(a->NetIsClient()||m.shots.size()>=3)&&!m.shots.empty()&&v.selfSpeed>0&&Damage54(v)>0,"Mutable1425 natural projectile/ledger growth proof missing"))return true;m.grownDamage=v.damage;if(PauseProof(a,"mutable1425_growing"))Next(6);}
 else if(m.stage==6){if(a->NetIsHost()&&!m.resumeSent){m.resumeSent=Escape(a);return true;}
  if(!m.resumeObserved){if(b->mPaused||a->GetDialogCount())return true;m.resumeObserved=true;NetTrace("SMOKE_MUTABLE1425_RESUME_OBSERVED role=%s samples=%u actualUnpaused=1",Role(a),Samples(a));}
  // Once observed, a later host re-pause must not strand this peer before its chat echo.
  if(!Barrier(a,"M1425_RESUMED"))return true;Next(7);}
 else if(m.stage==7){if(!Observe(a))return true;if(a->NetIsHost()&&!m.nearBorn){NativeSourceZombieSpawnRequest q;q.kind=0;q.row=2;q.fromWave=0;q.positioned=true;q.shadowX=float(b->GetCellCenterX(3,2));auto*z=SpawnNativeSourceZombie(b,q);if(!Require(a,z,"Mutable1425 genuine nearEnemy NPC factory refused"))return true;m.nearEnemy={z->mNetId,GetNativeSourceZombieData(z)->instanceToken};m.nearBorn=true;NetTrace("SMOKE_MUTABLE1425_NEAR role=host npc=%u token=%u positionedFactory=1 velocityWrites=0",m.nearEnemy.id,m.nearEnemy.token);}
  if(a->NetIsClient()&&!m.nearEnemy.id){Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&z->mRow==2&&z->mNetId!=m.farEnemy.id)if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==0){m.nearEnemy={z->mNetId,d->instanceToken};break;}}
  if(a->NetIsHost()&&Fear(a)&&!m.pauseSent)m.pauseSent=Escape(a);if(b->mPaused)Next(8);}
 else if(m.stage==8){if(!Require(a,Fear(a),"Mutable1425 real nearEnemy/fear did not clearSelf4 and retainSelf54"))return true;if(PauseProof(a,"mutable1425_fear"))Next(9);}
 else if(m.stage==9){if(a->NetIsHost()&&!m.cleaned){if(auto*p=PlantByRef(b,m.plant))p->Die(255);if(auto*z=Enemy(b,m.farEnemy))z->DieNoLoot();if(auto*z=Enemy(b,m.nearEnemy))z->DieNoLoot();Projectile*q=nullptr;while(b->IterateProjectiles(q))if(!q->mDead&&Owned(GetNativeProjectileData(q)))q->Die();m.cleaned=true;}if(!Gone(b)||!Capture(a,"mutable1425_retired")||!Barrier(a,"M1425_RETIRED"))return true;m.sample=Samples(a);Next(10);}
 else if(m.stage==10){if(a->NetIsHost()&&!m.resumeSent){m.resumeSent=Escape(a);return true;}if(b->mPaused||a->GetDialogCount()||Samples(a)-m.sample<8)return true;if(!Require(a,Gone(b),"Mutable1425 retired owned generations reappeared"))return true;if(!Capture(a,"mutable1425_complete")||!Barrier(a,"M1425_COMPLETE"))return true;NetTrace("SMOKE_MUTABLE1425_COMPLETE role=%s plant=%u token=%u naturalShots=%u maxCapturedDamage=%d actualRecipe=0+9 freeWorld=1 paidAcquisition=0 fearSelf4Reset=1 damage54Retained=1 actualDrawBoth=1 pauseResume=1 cleanupSnapshots=8 statWrites=0 clockWrites=0 RNGWrites=0",Role(a),m.plant.id,m.plant.token,unsigned(m.shots.size()),m.maxDamage);a->CoopSmokeWriteResult(true,nullptr);}
 return true;
}
}

namespace Furnace41 {
constexpr std::array<uint16_t,10> kinds{35,1223,1224,1225,1226,1265,1480,1481,1482,1483};
struct State {
 int stage=0,playing=-1,pauseTick=0,setupTick=0,birthTick=0,holdFuel=0,holdCoins=0;
 uint32_t started=0,sample=0,pauseAt=0;
 bool matrixBorn=false,matrixLogged=false,spawned=false,logged=false,pauseSent=false,resumeSent=false,cleaned=false;
 bool toolClicked=false,pickClicked=false,dropClicked=false,killed=false,rawLogged=false;
 std::array<Ref,10> models{};Ref base,ingredient,child,raw;
 std::set<uint16_t> coins;std::string frozen,local;
} f;
bool Enabled(){const auto*v=std::getenv("PVZ_COOP_SMOKE_FUSION_FURNACE41");return v&&!std::strcmp(v,"1");}
void Next(int stage){f.stage=stage;f.pauseAt=0;f.frozen.clear();f.local.clear();f.logged=false;f.pauseSent=false;f.resumeSent=false;}
Plant* Current(Board*b){return PlantByRef(b,f.child);}
void Record(LawnNet::NetBuffer&out,const Plant*p){const auto*d=GetNativePlantData(p);if(!p||!d)return;const auto&c=d->sourceAttribute41;const auto&v=d->sourceFurnace41;out.WriteU16(p->mNetId);out.WriteU32(d->instanceToken);out.WriteU16(d->kind);out.WriteU8(d->owner);out.WriteU16(d->firstParent);out.WriteU16(d->secondParent);out.WriteI32(p->mPlantHealth);out.WriteU8(c.ready);out.WriteF32(c.remaining);out.WriteF32(c.maximum);out.WriteF32(c.last);out.WriteU8(c.completionPending);out.WriteU32(c.revision);out.WriteI32(d->sourceAttributeCount41);out.WriteI32(v.consumedIngredient);out.WriteU8(v.awardActive);out.WriteF32(v.awardElapsed);out.WriteU32(v.awardInitialNativeTick);}
std::string Frozen(LawnApp*a){LawnNet::NetBuffer out;auto*b=a->mBoard;if(f.stage==4){for(auto r:f.models){auto*p=PlantByRef(b,r);if(!p)return {};Record(out,p);}}else{auto*p=PlantByRef(b,f.base);auto*q=PlantByRef(b,f.ingredient);if(!p||!q)return {};Record(out,p);Record(out,q);}return Mutable1425::Hash(out);}
bool Draw(LawnApp*a,Plant*p){const auto*d=GetNativePlantData(p);if(!p||!d)return false;Sexy::MemoryImage image(a);image.Create(320,320);image.Clear();Sexy::Graphics g(&image);g.mTransX=g.mTransY=160;if(!Require(a,DrawNativeFusionPlant(&g,p),"Furnace41 actual source model Draw refused"))return false;int alpha=0;if(const auto*bits=image.GetBits())for(int i=0;i<320*320;++i)alpha+=bool(bits[i]&0xff000000);if(!Require(a,alpha>8,"Furnace41 actual source model Draw blank"))return false;NetTrace("SMOKE_FURNACE41_DRAW role=%s kind=%u id=%u token=%u alpha=%d actualNativeDraw=1",Role(a),d->kind,p->mNetId,d->instanceToken,alpha);return true;}
bool Matrix(LawnApp*a){auto*b=a->mBoard;if(a->NetIsHost()&&!f.matrixBorn){for(size_t i=0;i<kinds.size();++i){if(!Require(a,EnsureNativePlantVisuals(b,kinds[i]),"Furnace41 one of10 exact models missing"))return false;NativePlantData d;d.kind=kinds[i];d.owner=LawnNet::NET_SHARED_OWNER;auto*p=b->AddPlant(int(i%5),int(i/5),GetNativeSeedForPlant(d.kind),SEED_NONE,&d);if(!Require(a,p&&GetNativePlantData(p),"Furnace41 disclosed raw model factory failed"))return false;}f.matrixBorn=true;}
 for(size_t i=0;i<kinds.size();++i){auto*p=At(b,int(i%5),int(i/5),kinds[i]);const auto*d=GetNativePlantData(p);if(!p||!d)return false;if(!Require(a,p->mPlantHealth==FusionFindPlant(d->kind)->maxHealth&&d->sourceAttribute41.ready&&NativePlantSourceAttribute41Valid(*d)&&d->owner==LawnNet::NET_SHARED_OWNER&&!d->packetId&&d->firstParent==kFusionNoPlant&&d->secondParent==kFusionNoPlant&&!d->sourceFurnace41.awardActive&&d->sourceFurnace41.consumedIngredient==-1&&(d->kind==35?d->sourceAttributeCount41==0:d->sourceAttributeCount41==60),"Furnace41 matrix raw-factory defaults differ"))return false;f.models[i]={p->mNetId,d->instanceToken};}f.raw=f.models[2];return true;}
bool Paused(LawnApp*a,const char*label){auto*b=a->mBoard;if(!b->mPaused)return false;if(!f.pauseAt){f.pauseAt=GetTickCount();f.sample=Samples(a);return false;}if(f.frozen.empty()){if(Samples(a)-f.sample<5)return false;f.frozen=Frozen(a);f.pauseTick=b->mMainCounter;f.sample=Samples(a);f.pauseAt=GetTickCount();return false;}if(Samples(a)-f.sample<5||GetTickCount()-f.pauseAt<500)return false;if(!Require(a,!f.frozen.empty()&&Frozen(a)==f.frozen&&b->mMainCounter==f.pauseTick,"Furnace41 actual paused canonical clocks changed"))return false;if(!f.logged){NetTrace("SMOKE_FURNACE41_PAUSE role=%s phase=%s hash=%s localTick=%d canonicalShared=1 frozen=1",Role(a),label,f.frozen.c_str(),b->mMainCounter);f.logged=true;}return Capture(a,label)&&Barrier(a,"FURNACE41_"+std::string(label)+"_"+f.frozen);}
bool Setup(LawnApp*a){auto*b=a->mBoard;if(a->NetIsHost()&&!f.spawned){NativePlantData d;d.kind=35;d.owner=LawnNet::NET_SHARED_OWNER;auto*p=TrySpawnNativeFusionPlant(b,2,2,d);d.kind=36;auto*q=TrySpawnNativeFusionPlant(b,2,2,d);if(!Require(a,p&&q&&p!=q&&GetNativePlantData(p)->kind==35&&GetNativePlantData(q)->kind==36,"Furnace41 real samecell35+36 world factories failed"))return false;f.setupTick=b->mMainCounter;f.spawned=true;}
 auto*p=At(b,2,2,35);auto*q=At(b,2,2,36);if(!p||!q)return false;const auto*d=GetNativePlantData(p);const auto*t=GetNativePlantData(q);if(!Require(a,d&&t&&d->sourceAttribute41.ready&&d->sourceAttributeCount41==0&&!d->sourceFurnace41.awardActive,"Furnace41 actual base initial attribute differs"))return false;f.base={p->mNetId,d->instanceToken};f.ingredient={q->mNetId,t->instanceToken};return true;}
bool Raw(LawnApp*a){auto*p=PlantByRef(a->mBoard,f.raw);const auto*d=GetNativePlantData(p);if(!Require(a,p&&d&&d->kind==1224&&d->sourceAttributeCount41>0&&d->sourceAttributeCount41<=60&&!d->sourceFurnace41.awardActive&&d->sourceFurnace41.consumedIngredient==-1,"Furnace41 raw advanced defaults/lifetime differs"))return false;if(d->sourceAttributeCount41==59&&!f.rawLogged){NetTrace("SMOKE_FURNACE41_RAW role=%s id=%u token=%u fuel=59 initial=60 consumed=-1 awardActive=0 naturalAttribute=1 fullRevert=NotExecuted",Role(a),f.raw.id,f.raw.token);f.rawLogged=true;}return true;}
void Coins(LawnApp*a){auto*b=a->mBoard;
 Coin*c=nullptr;while(b->IterateCoins(c))if(!c->mDead&&c->mNetId&&GetNativeCoinValue(c,-1)==5&&!IsNativeMoneyCoin(c))if(f.coins.insert(c->mNetId).second)NetTrace("SMOKE_FURNACE41_SUN role=%s child=%u token=%u coin=%u value=5 sourceItem=13 isolatedProducer=1 canonicalCoin=1 localTick=%d",Role(a),f.child.id,f.child.token,c->mNetId,b->mMainCounter);
 }
bool Observe(LawnApp*a){auto*b=a->mBoard;if(!Raw(a))return false;
 if(!f.child.id){auto*p=At(b,2,2,1223);if(p){const auto*d=GetNativePlantData(p);if(!Require(a,d&&d->owner==LawnNet::NET_SHARED_OWNER&&!d->packetId&&d->firstParent==kFusionNoPlant&&d->secondParent==kFusionNoPlant&&d->sourceAttributeCount41==42&&d->sourceFurnace41.awardActive&&d->sourceFurnace41.consumedIngredient==36&&!PlantByRef(b,f.base)&&!PlantByRef(b,f.ingredient),"Furnace41 actual autonomous replacement/provenance/fuel differs"))return false;f.child={p->mNetId,d->instanceToken};f.birthTick=b->mMainCounter;if(a->NetIsHost()&&!Require(a,f.birthTick-f.setupTick>=298&&f.birthTick-f.setupTick<=303,"Furnace41 automatic mixing not actual3source seconds"))return false;NetTrace("SMOKE_FURNACE41_MIX role=%s base=%u baseToken=%u ingredient=%u ingredientToken=%u child=%u token=%u owner=255 parents=none fuel=42 consumed=36 awardActive=1 nativeElapsed=%d birthNativeTick=%d actualAutoAttribute=1 freeWorld=1 paidAcquisition=0",Role(a),f.base.id,f.base.token,f.ingredient.id,f.ingredient.token,f.child.id,f.child.token,f.birthTick-f.setupTick,f.birthTick);if(!Draw(a,p))return false;}}
 if(f.child.id&&!Require(a,Current(b)&&GetNativePlantData(Current(b))->sourceFurnace41.awardActive,"Furnace41 owned active award generation vanished"))return false;
 Coins(a);
 return true;}
bool Hold(LawnApp*a){auto*b=a->mBoard;auto*p=Current(b);const auto*c=GetNativeContext(b);if(!p||!c)return false;if(c->gloveCooldownTicks&&!c->gloveHolds[1].plantId)return false;
 if(Slot(a)==1&&!f.toolClicked){auto r=b->GetShovelButtonRect();b->GetZenButtonRect(OBJECT_TYPE_GLOVE,r);f.toolClicked=BoardClick(a,float(r.mX+r.mWidth/2),float(r.mY+r.mHeight/2));return false;}
 if(Slot(a)==1&&!f.pickClicked){
  if(b->mCursorObject->mCursorType!=CURSOR_TYPE_GLOVE)return false;
  const int points[][2]={{p->mX+p->mWidth/2,p->mY},{p->mX+p->mWidth/2,p->mY+p->mHeight/2},{b->GetCellCenterX(p->mPlantCol,p->mRow),b->GridToPixelY(p->mPlantCol,p->mRow)+50}};
  for(const auto& point:points)if(b->ToolHitTest(point[0],point[1])==p){
   NetTrace("SMOKE_FURNACE41_PICK role=client child=%u token=%u x=%d y=%d exactHit=1 SDL=1",f.child.id,f.child.token,point[0],point[1]);
   f.pickClicked=BoardClick(a,float(point[0]),float(point[1]));return false;
  }
  Require(a,false,"Furnace41 read-only tool hit-test did not resolve the exact live generation");return false;
 }
 return c->gloveHolds[1].plantId==f.child.id&&c->gloveHolds[1].instanceToken==f.child.token&&GetNativeGloveHeldPlant(b,1)==p&&(Slot(a)!=1||b->mCursorObject->mCursorType==CURSOR_TYPE_PLANT_FROM_GLOVE);}
bool Gone(Board*b){for(auto ref:f.models)if(PlantByRef(b,ref))return false;if(PlantByRef(b,f.base)||PlantByRef(b,f.ingredient)||Current(b))return false;const auto*c=GetNativeContext(b);if(c->gloveHolds[1].plantId||c->gloveHolds[1].instanceToken)return false;Coin*q=nullptr;while(b->IterateCoins(q))if(!q->mDead&&f.coins.contains(q->mNetId))return false;return true;}
bool Update(LawnApp*a){if(a->mCoopSmokeResultWritten)return true;if(!f.started)f.started=GetTickCount();if(GetTickCount()-f.started>180000){NetTrace("SMOKE_FURNACE41_MISSING role=%s stage=%d child=%u token=%u coins=%u raw59=%d",Role(a),f.stage,f.child.id,f.child.token,unsigned(f.coins.size()),int(f.rawLogged));a->CoopSmokeFail("Furnace41 bounded actual matrix/mix/award/glove deadline");return true;}if(!a->mNetManager||!a->mNetManager->IsActive())return true;a->mCoopSmokePeerReady=true;
 if(f.stage==0){if(a->mNetManager->GetPlayerCount()!=2)return true;if(a->NetIsClient()){Send(a,"S273_FURNACE41_BEGIN");f.stage=1;}else if(Has(a,1,"S273_FURNACE41_BEGIN")){if(!Require(a,a->StartFusionSourceAdventure(1,false),"Furnace41 authored Adventure boot failed"))return true;f.stage=1;}return true;}
 auto*b=a->mBoard;const auto*c=GetNativeContext(b);if(!b||!c||!World(a))return true;if(!Require(a,!c->validation&&c->sourceCampaign41Enabled&&c->sourceCampaign41Key.mode==0&&c->sourceCampaign41Key.level==1,"Furnace41 actual ordinary authored world missing"))return true;
 if(f.stage==1){if(Choose(a))f.stage=2;}
 else if(f.stage==2){if(c->selection.State().phase!=FusionBankPhase::Choosing){f.stage=3;return true;}if(Three1055::Ready(a))f.stage=3;}
 else if(f.stage==3){if(c->selection.State().phase!=FusionBankPhase::Playing||a->mSeedChooserScreen||a->mGameScene!=SCENE_PLAYING)return true;if(f.playing<0){f.playing=a->mAppCounter;return true;}if(a->mAppCounter==f.playing)return true;if(!Matrix(a))return true;if(a->NetIsHost()&&!f.pauseSent)f.pauseSent=Escape(a);if(b->mPaused)Next(4);}
 else if(f.stage==4){if(!b->mPaused)return true;if(!f.matrixLogged){for(auto ref:f.models)if(!Draw(a,PlantByRef(b,ref)))return true;f.matrixLogged=true;}if(Paused(a,"furnace41_matrix"))Next(5);}
 else if(f.stage==5){if(a->NetIsHost()&&!f.cleaned){for(auto ref:f.models)if(ref.id!=f.raw.id)if(auto*p=PlantByRef(b,ref))p->Die(255);f.cleaned=true;}for(auto ref:f.models)if(ref.id!=f.raw.id&&PlantByRef(b,ref))return true;if(!Barrier(a,"FURNACE41_MATRIX_RETIRED"))return true;if(a->NetIsHost()&&!f.resumeSent){f.resumeSent=Escape(a);return true;}if(!b->mPaused&&!a->GetDialogCount()){f.cleaned=false;Next(6);}}
 else if(f.stage==6){if(!Setup(a))return true;if(a->NetIsHost()&&!f.pauseSent)f.pauseSent=Escape(a);if(b->mPaused)Next(7);}
 else if(f.stage==7){if(Paused(a,"furnace41_setup")){NetTrace("SMOKE_FURNACE41_SETUP role=%s base=%u baseToken=%u ingredient=%u ingredientToken=%u raw=%u rawToken=%u sameCell=2,2 factoryWorld=1 ownerWrites=0 HPWrites=0 clockWrites=0 RNGWrites=0",Role(a),f.base.id,f.base.token,f.ingredient.id,f.ingredient.token,f.raw.id,f.raw.token);Next(8);}}
 else if(f.stage==8){if(a->NetIsHost()&&!f.resumeSent){f.resumeSent=Escape(a);return true;}if(b->mPaused||a->GetDialogCount())return true;if(!Observe(a))return true;if(f.child.id&&f.coins.size()>=2&&f.rawLogged&&Capture(a,"furnace41_mixed")&&Barrier(a,"FURNACE41_MIXED"))Next(9);}
 else if(f.stage==9){if(!Observe(a)||!Hold(a))return true;const auto*d=GetNativePlantData(Current(b));f.holdFuel=d->sourceAttributeCount41;f.holdCoins=int(f.coins.size());NetTrace("SMOKE_FURNACE41_HELD role=%s child=%u token=%u fuel=%d coinCount=%u sameGeneration=1 SDL=1",Role(a),f.child.id,f.child.token,f.holdFuel,unsigned(f.coins.size()));Next(10);}
 else if(f.stage==10){if(!Observe(a)||!Hold(a))return true;const auto*d=GetNativePlantData(Current(b));if(d->sourceAttributeCount41>=f.holdFuel||int(f.coins.size())<f.holdCoins+2)return true;if(!Capture(a,"furnace41_held")||!Barrier(a,"FURNACE41_HELD_CONTINUES"))return true;NetTrace("SMOKE_FURNACE41_HELD_ADVANCE role=%s child=%u token=%u fuelBefore=%d fuelAfter=%d newCoins=%d actualClockContinues=1",Role(a),f.child.id,f.child.token,f.holdFuel,d->sourceAttributeCount41,int(f.coins.size())-f.holdCoins);Next(11);}
 else if(f.stage==11){if(!Observe(a))return true;auto*p=Current(b);if(Slot(a)==1&&!f.dropClicked){f.dropClicked=BoardClick(a,float(b->GetCellCenterX(4,2)),float(b->GridToPixelY(4,2)+50));return true;}if(!p||p->mPlantCol!=4||p->mRow!=2||c->gloveHolds[1].plantId)return true;const auto*d=GetNativePlantData(p);if(!Require(a,d&&d->instanceToken==f.child.token&&d->owner==LawnNet::NET_SHARED_OWNER&&!d->packetId&&d->firstParent==kFusionNoPlant&&d->secondParent==kFusionNoPlant&&d->sourceFurnace41.awardActive&&d->sourceFurnace41.consumedIngredient==36,"Furnace41 real glove drop reset generation/provenance/award"))return true;if(!Capture(a,"furnace41_moved")||!Barrier(a,"FURNACE41_MOVED"))return true;NetTrace("SMOKE_FURNACE41_MOVE role=%s child=%u token=%u col=4 row=2 sameGeneration=1 owner=255 parents=none awardActive=1 SDL=1",Role(a),f.child.id,f.child.token);f.toolClicked=f.pickClicked=false;Next(12);}
 else if(f.stage==12){if(!Observe(a)||!Hold(a)||!Barrier(a,"FURNACE41_SECOND_HOLD"))return true;Next(13);}
 else if(f.stage==13){Coins(a);if(a->NetIsHost()&&!f.killed){auto*p=Current(b);if(!Require(a,p&&GetNativeGloveHeldPlant(b,1)==p,"Furnace41 death probe lost real held generation"))return true;p->Die(255);f.killed=true;}if(Current(b)||c->gloveHolds[1].plantId||c->gloveHolds[1].instanceToken||GetNativeGloveHeldPlant(b,1))return true;if(!Capture(a,"furnace41_held_retired")||!Barrier(a,"FURNACE41_HELD_RETIRED"))return true;NetTrace("SMOKE_FURNACE41_HELD_RETIRED role=%s child=%u token=%u explicitFixtureDie255=1 staleHold=0 staleGeneration=0",Role(a),f.child.id,f.child.token);Next(14);}
 else if(f.stage==14){Coins(a);if(a->NetIsHost()&&!f.cleaned){if(auto*p=PlantByRef(b,f.raw))p->Die(255);Coin*q=nullptr;while(b->IterateCoins(q))if(!q->mDead&&f.coins.contains(q->mNetId))q->Die();f.cleaned=true;}if(!Gone(b)||!Barrier(a,"FURNACE41_CLEANED"))return true;f.sample=Samples(a);Next(15);}
 else if(f.stage==15){if(Samples(a)-f.sample<8)return true;if(!Require(a,Gone(b),"Furnace41 retired generation/hold/coin reappeared after snapshots"))return true;if(!Capture(a,"furnace41_complete")||!Barrier(a,"FURNACE41_COMPLETE"))return true;NetTrace("SMOKE_FURNACE41_COMPLETE role=%s child=%u token=%u models=10 actualMix=35+36 auto1223=1 fuel42=1 immediateSun13=1 timedSun13=1 realGloveHoldDrop=1 heldClockContinues=1 heldDestruction=fixtureDie255 raw60to59=1 fullFuelRevert=NotExecuted staleFNS=0 postCleanupSnapshots=8 paidAcquisition=0 HPWrites=0 clockWrites=0 RNGWrites=0",Role(a),f.child.id,f.child.token);a->CoopSmokeWriteResult(true,nullptr);}
 return true;
}
}

namespace Source110 {
struct Spec{uint16_t kind,prerequisite,incoming,payload;int minimumShots;bool split,tap;uint16_t next;};
constexpr Spec cases[]={{1001,0,2,1,1,false,false,0},{1030,0,0,0,2,false,false,0},{1090,1030,0,0,3,true,false,0},{1106,1032,10,15,4,false,false,0},{1008,1001,0,1,2,false,true,1108},{1108,0,0,1,3,true,true,1017},{1320,1319,0,175,2,false,true,1321},{1321,0,0,175,3,true,true,1322}};
struct State {
 int rearShield=0;bool shieldPreflight=false,shieldDebited=false;int stage=0,index=0,playing=-1,pauseTick=0,hpFront=270,hpRear=270,initialFront=270,initialRear=270,sun=0,money=0;
 uint32_t started=0,sample=0,pauseAt=0,caseAt=0;float clockStart=0;int clockStartTick=0,clockZeroTick=-1;bool clockReadyLogged=false;bool born=false,reuse=false,setupReady=false,tapPauseComplete=false,resumeObserved=false,earlyQueued=false,earlyEcho=false,badQueued=false,badEcho=false,activateQueued=false,targetsRetired=false,pauseSent=false,resumeSent=false,cleaned=false;
 Ref actor,front,rear,child;uint32_t actorUID=0;std::set<uint16_t> shots;bool frontShot=false,rearShot=false,frontDamage=false,rearDamage=false,shotDraw=false;std::string packetUses,frozen,local;
} n;
bool Enabled(){const auto*v=std::getenv("PVZ_COOP_SMOKE_FUSION_SOURCE110");return v&&!std::strcmp(v,"1");}
const Spec& S(){return cases[n.index];}
Zombie* Target(Board*b,Ref r){Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&z->mNetId==r.id)if(const auto*d=GetNativeSourceZombieData(z);d&&d->instanceToken==r.token)return z;return nullptr;}
std::string Uses(Board*b){std::string out;if(!b->mSeedBank)return out;for(int i=0;i<b->mSeedBank->mNumPackets;++i){const auto&p=b->mSeedBank->mSeedPackets[i];out+=std::to_string(p.mNetId)+":"+std::to_string(p.mTimesUsed)+";";}return out;}
bool Unspent(LawnApp*a){return Require(a,a->mBoard->mSunMoney==n.sun&&GetNativeContext(a->mBoard)->money==n.money&&Uses(a->mBoard)==n.packetUses,"Source110 virtual/free operation consumed sun/money/SeedPacket usage");}
bool TapClock(const NativePlantData*d,float&out){if(!d||!SourceFreePeaTap41Kind(d->kind)||!NativePlantSourceAttribute41Valid(*d)||!SourceFreePeaTap41ClockValid(d->sourceAttribute41))return false;out=d->sourceAttribute41.remaining;return true;}
bool Point(LawnApp*a,Plant*p,float&x,float&y){if(!p||a->mBoard->mCursorObject->mCursorType!=CURSOR_TYPE_NORMAL)return false;auto*b=a->mBoard;for(int dy=8;dy<=80;dy+=6)for(int dx=8;dx<=72;dx+=6){const int px=p->mX+dx,py=p->mY+dy;bool exact=true;for(auto [ox,oy]:{std::pair{0,0},{-2,-2},{2,2}}){HitResult h;b->MouseHitTest(px+ox,py+oy,&h);exact&=h.mObjectType==OBJECT_TYPE_PLANT&&h.mObject==p;}if(exact){x=float(px);y=float(py);return true;}}return false;}
bool Activate(LawnApp*a,const char*purpose){auto*p=PlantByRef(a->mBoard,n.actor);float x=0,y=0;if(!Point(a,p,x,y))return Require(a,false,"Source110 no exact native activation hit point for owned generation");float remaining=-1;if(!TapClock(GetNativePlantData(p),remaining))return Require(a,false,"Source110 activation clock unavailable");NetTrace("SMOKE_SOURCE110_ACTIVATE role=%s index=%d kind=%u id=%u token=%u purpose=%s remaining=%.9g owner=0 sender=1 exactNativeHit=1 SDL=1",Role(a),n.index,S().kind,n.actor.id,n.actor.token,purpose,remaining);return BoardClick(a,x,y);}
bool Draw(LawnApp*a,Plant*p){const auto*d=GetNativePlantData(p);if(!p||!d)return false;Sexy::MemoryImage im(a);im.Create(320,320);im.Clear();Sexy::Graphics g(&im);g.mTransX=g.mTransY=160;if(!Require(a,DrawNativeFusionPlant(&g,p),"Source110 actual native plant Draw refused"))return false;int alpha=0;if(const auto*b=im.GetBits())for(int i=0;i<320*320;++i)alpha+=bool(b[i]&0xff000000);if(!Require(a,alpha>8,"Source110 actual native plant Draw blank"))return false;NetTrace("SMOKE_SOURCE110_DRAW role=%s index=%d kind=%u id=%u token=%u alpha=%d actualNativeDraw=1",Role(a),n.index,d->kind,p->mNetId,d->instanceToken,alpha);return true;}
Plant* Spawn(Board*b,uint16_t kind){NativePlantData d;d.kind=kind;d.owner=0;return TrySpawnNativeFusionPlant(b,4,2,d);}
bool Setup(LawnApp*a){auto*b=a->mBoard;if(a->NetIsHost()&&!n.born){
  Plant*p=nullptr;if(n.reuse)p=PlantByRef(b,n.actor);else{if(S().prerequisite==1030){if(!Require(a,Spawn(b,0)&&Spawn(b,0),"Source110 real0+0 prerequisite recipe failed"))return false;}else if(S().prerequisite==1001){if(!Require(a,Spawn(b,0)&&Spawn(b,2),"Source110 real0+2 prerequisite recipe failed"))return false;}else if(!Require(a,Spawn(b,S().prerequisite),"Source110 disclosed free prerequisite factory failed"))return false;p=Spawn(b,S().incoming);}
  if(!Require(a,p&&GetNativePlantData(p)&&GetNativePlantData(p)->kind==S().kind,"Source110 actual ordinary recipe result differs"))return false;
  for(bool back:{false,true}){if(back&&!S().split)continue;NativeSourceZombieSpawnRequest q;q.kind=n.index==7&&back?8:0;q.row=2;q.fromWave=0;q.positioned=true;q.shadowX=float(b->GetCellCenterX(back?1:9,2));auto*z=SpawnNativeSourceZombie(b,q);const auto*zd=GetNativeSourceZombieData(z);if(!Require(a,z&&zd,"Source110 genuine finite target factory failed"))return false;if(back)n.rear={z->mNetId,zd->instanceToken};else n.front={z->mNetId,zd->instanceToken};}n.born=true;
 }
 auto*p=At(b,4,2,S().kind);if(!p)return false;const auto*d=GetNativePlantData(p);if(!Require(a,FusionUsesSource41Plant(S().kind)&&d&&d->owner==0&&!d->packetId&&!d->randomOrigin&&d->instanceToken&&p->mPlantHealth==FusionFindPlant(S().kind)->maxHealth,"Source110 real recipe identity/provenance/stats differs"))return false;
 const auto expectedFirst=n.reuse?cases[n.index-1].kind:S().prerequisite;const auto expectedSecond=n.reuse?uint16_t(0):S().incoming;if(!Require(a,d->firstParent==expectedFirst&&d->secondParent==expectedSecond,"Source110 actual recipe ancestry differs"))return false;
 n.actor={p->mNetId,d->instanceToken};n.actorUID=b->mPlants.DataArrayGetID(p);if(a->NetIsClient()){const auto prefix=Tag("N110_TARGETS_"+std::to_string(n.index)+"_");for(const auto&line:a->mNetManager->mChatLines)if(line.mSlot==0&&line.mText.starts_with(prefix)){unsigned f=0,ft=0,r=0,rt=0;if(std::sscanf(line.mText.c_str()+prefix.size(),"%u_%u_%u_%u",&f,&ft,&r,&rt)==4&&f&&ft&&f<65536&&r<65536){n.front={uint16_t(f),ft};n.rear={uint16_t(r),rt};}}}
 if(!Target(b,n.front)||(S().split&&!Target(b,n.rear)))return false;n.initialFront=n.hpFront=Target(b,n.front)->mBodyHealth;if(S().split)n.initialRear=n.hpRear=Target(b,n.rear)->mBodyHealth;
 if(!Require(a,n.initialFront==FusionFindZombieStats(0)->maxHealth&&(!S().split||n.initialRear==FusionFindZombieStats(n.index==7?8:0)->maxHealth),"Source110 initial target health was not genuine source factory HP"))return false;
 if(n.index==7){auto*z=Target(b,n.rear);const auto*zd=GetNativeSourceZombieData(z);FusionSource41ArmorFacts f;const int raw=FusionFindPlant(S().kind)->damage;
  if(!Require(a,z&&zd&&zd->kind==8&&z->mShieldType==SHIELDTYPE_DOOR&&z->mShieldHealth>0&&QueryNativeSource41ArmorFacts(z,f)&&f.firstType==0&&f.secondType==1&&!f.firstPresent&&f.secondPresent&&(!a->NetIsHost()||CanApplyNativeSourceTypedDamage41(z,4,raw,1321,false)),"Source110 real legacy Door8 birth facts/source315 preflight differs"))return false;
  n.rearShield=z->mShieldHealth;NetTrace("SMOKE_SOURCE110_DOOR_SETUP role=%s index=7 target=%u token=%u kind=8 body=%d shield=%d physicalDoor=1 firstType=0 secondType=1 firstPresent=0 secondPresent=1 typedPreflight=%d genuineFactory=1 armorWrites=0",Role(a),n.rear.id,n.rear.token,z->mBodyHealth,n.rearShield,a->NetIsHost()?1:0);}
 if(S().tap){float remaining=0;if(!Require(a,TapClock(d,remaining)&&remaining>1,"Source110 new own15s source clock missing/expired before early test"))return false;n.clockStart=remaining;n.clockStartTick=b->mMainCounter;NetTrace("SMOKE_SOURCE110_CLOCK_START role=%s index=%d id=%u token=%u remaining=%.9g last=%.9g maximum=-1 nativeTick=%d",Role(a),n.index,n.actor.id,n.actor.token,remaining,d->sourceAttribute41.last,b->mMainCounter);}
 n.sun=b->mSunMoney;n.money=GetNativeContext(b)->money;n.packetUses=Uses(b);n.caseAt=GetTickCount();
 NetTrace("SMOKE_SOURCE110_SETUP role=%s index=%d kind=%u id=%u token=%u front=%u frontToken=%u rear=%u rearToken=%u owner=0 parents=%u,%u payload=%u damage=%d tap=%d actualRecipe=1 paidAcquisition=0 freeWorld=1 sameLocalUID=%u",Role(a),n.index,S().kind,n.actor.id,n.actor.token,n.front.id,n.front.token,n.rear.id,n.rear.token,d->firstParent,d->secondParent,S().payload,FusionFindPlant(S().kind)->damage,int(S().tap),n.actorUID);return Draw(a,p);
}
bool Owned(const NativeProjectileData*d){return d&&d->sourceRevision41&&d->kind==S().payload&&!d->lastTorchId&&(d->sourceFromType41==S().kind||(S().split&&d->sourceFromType41==-1));}
bool Observe(LawnApp*a){auto*b=a->mBoard;auto*p=PlantByRef(b,n.actor);const auto*d=GetNativePlantData(p);if(!Require(a,p&&d&&d->kind==S().kind&&d->owner==0&&b->mPlants.DataArrayGetID(p)==n.actorUID,"Source110 live same-generation actor changed before activation"))return false;
 Projectile*q=nullptr;while(b->IterateProjectiles(q))if(!q->mDead&&q->mRow==2&&Owned(GetNativeProjectileData(q))){const auto*t=GetNativeProjectileData(q);const bool back=t->specialType==1;const bool rearOrigin=t->specialType==1||t->specialType==2;const int report=S().kind==1090&&rearOrigin?-1:S().kind==1321&&!rearOrigin?-1:int(S().kind);if(!Require(a,t->damage==FusionFindPlant(S().kind)->damage&&!t->isZombieBullet&&t->sourceFromType41==report&&t->sourceMovingWay41==(back?7:0)&&q->mNetGhost==a->NetIsClient(),"Source110 actual captured report/way/damage/origin differs"))return false;
  if(n.index==7&&back&&a->NetIsHost()&&!n.shieldPreflight){auto*z=Target(b,n.rear);if(!Require(a,z&&CanApplyNativeSourceProjectileDamage41(q,z,4,t->damage,1321,false),"Source110 real rear175 projectile-specific Door8 preflight rejected"))return false;n.shieldPreflight=true;NetTrace("SMOKE_SOURCE110_DOOR_PREFLIGHT role=host index=7 projectile=%u target=%u token=%u type=4 report=1321 actualProjectile=1",q->mNetId,n.rear.id,n.rear.token);}
  if(n.shots.insert(q->mNetId).second){if(!n.shotDraw){Sexy::MemoryImage im(a);im.Create(256,256);im.Clear();Sexy::Graphics g(&im);g.mTransX=g.mTransY=128;if(!Require(a,DrawNativeFusionProjectile(&g,q),"Source110 real projectile Draw refused"))return false;int alpha=0;if(const auto*bits=im.GetBits())for(int i=0;i<256*256;++i)alpha+=bool(bits[i]&0xff000000);if(!Require(a,alpha>2,"Source110 real projectile Draw blank"))return false;n.shotDraw=true;NetTrace("SMOKE_SOURCE110_PROJECTILE_DRAW role=%s index=%d kind=%u projectile=%u alpha=%d actualNativeDraw=1",Role(a),n.index,S().kind,q->mNetId,alpha);}
   n.frontShot|=!rearOrigin;n.rearShot|=rearOrigin;NetTrace("SMOKE_SOURCE110_SHOT role=%s index=%d kind=%u actor=%u token=%u projectile=%u payload=%u damage=%d report=%d way=%u phase=%u ghost=%d natural=1",Role(a),n.index,S().kind,n.actor.id,n.actor.token,q->mNetId,t->kind,t->damage,t->sourceFromType41,t->sourceMovingWay41,t->specialType,int(q->mNetGhost));}}
 if(auto*z=Target(b,n.front)){if(z->mBodyHealth<n.hpFront){n.frontDamage=true;NetTrace("SMOKE_SOURCE110_DEBIT role=%s index=%d kind=%u target=%u token=%u side=front before=%d after=%d natural=1 isolatedEmitter=1",Role(a),n.index,S().kind,n.front.id,n.front.token,n.hpFront,z->mBodyHealth);n.hpFront=z->mBodyHealth;}}
 if(auto*z=Target(b,n.rear)){if(z->mBodyHealth<n.hpRear){n.rearDamage=true;NetTrace("SMOKE_SOURCE110_DEBIT role=%s index=%d kind=%u target=%u token=%u side=rear before=%d after=%d natural=1 isolatedEmitter=1",Role(a),n.index,S().kind,n.rear.id,n.rear.token,n.hpRear,z->mBodyHealth);if(n.index==7){const auto*zd=GetNativeSourceZombieData(z);FusionSource41ArmorFacts f;if(!Require(a,zd&&zd->kind==8&&z->mShieldHealth==n.rearShield&&n.rearShield>0&&QueryNativeSource41ArmorFacts(z,f)&&f.secondType==1&&f.secondPresent,"Source110 genuine rear Door8 lost shield on Shieldless body debit"))return false;n.shieldDebited=true;NetTrace("SMOKE_SOURCE110_DOOR_DEBIT role=%s index=7 target=%u token=%u beforeBody=%d afterBody=%d beforeShield=%d afterShield=%d sameGeneration=1 canonicalDoor=1 natural=1",Role(a),n.rear.id,n.rear.token,n.hpRear,z->mBodyHealth,n.rearShield,z->mShieldHealth);}n.hpRear=z->mBodyHealth;}}
 return true;}
bool CombatReady(LawnApp*a){return (n.index!=7||(n.shieldDebited&&(a->NetIsClient()||n.shieldPreflight)))&&n.shotDraw&&n.frontShot&&n.frontDamage&&(!S().split||(n.rearShot&&n.rearDamage))&&(a->NetIsClient()? !n.shots.empty():n.shots.size()>=size_t(S().minimumShots));}
void RemoveTargets(LawnApp*a){if(!a->NetIsHost()||n.targetsRetired)return;if(auto*z=Target(a->mBoard,n.front))z->DieNoLoot();if(auto*z=Target(a->mBoard,n.rear))z->DieNoLoot();n.targetsRetired=true;}
bool Replaced(LawnApp*a){auto*b=a->mBoard;auto*p=At(b,4,2,S().next);if(!p)return false;const auto*d=GetNativePlantData(p);if(!Require(a,!PlantByRef(b,n.actor)&&d&&d->instanceToken&&d->instanceToken!=n.actor.token&&p->mNetId!=n.actor.id&&d->owner==0&&!d->packetId&&!d->randomOrigin&&d->firstParent==S().kind&&d->secondParent==0,"Source110 virtualPea replacement UID/provenance differs"))return false;if(S().next==1108||S().next==1321){float left=0;if(!Require(a,TapClock(d,left)&&left>0&&left<=15,"Source110 replacement failed its own real15s Awake"))return false;}else if(S().next==1322){if(!Require(a,!d->sourceAttribute41.ready,"Source110 endpoint1322 gained an unintended float clock"))return false;if(p->mStateCountdown<=0)return false;if(!Require(a,p->mStateCountdown<=1500,"Source110 endpoint1322 integer cooldown was not retained"))return false;}
 n.child={p->mNetId,d->instanceToken};if(!Unspent(a))return false;NetTrace("SMOKE_SOURCE110_REPLACED role=%s index=%d oldKind=%u old=%u oldToken=%u childKind=%u child=%u token=%u owner=0 actorSlot=1 parents=%u,0 freshUID=1 sunUnspent=1 packetUsesUnchanged=1 moneyUnspent=1",Role(a),n.index,S().kind,n.actor.id,n.actor.token,S().next,n.child.id,n.child.token,S().kind);return true;}
void ResetCase(){const auto next=n.index+1;const bool reuse=n.index==4||n.index==6;const auto child=n.child;const auto started=n.started;const bool pauseComplete=n.tapPauseComplete;n={};n.started=started;n.tapPauseComplete=pauseComplete;n.index=next;n.reuse=reuse;n.actor=reuse?child:Ref{};n.stage=4;}
bool Gone(Board*b){if(PlantByRef(b,n.actor)||Target(b,n.front)||Target(b,n.rear))return false;Projectile*p=nullptr;while(b->IterateProjectiles(p))if(!p->mDead&&Owned(GetNativeProjectileData(p)))return false;return true;}
std::string FinalHash(LawnApp*a){LawnNet::NetBuffer b;b.WriteI32(a->mBoard->mSunMoney);b.WriteI32(GetNativeContext(a->mBoard)->money);return Mutable1425::Hash(b);}
std::string TapHash(LawnApp*a){auto*p=PlantByRef(a->mBoard,n.actor);const auto*d=GetNativePlantData(p);if(!p||!d)return {};LawnNet::NetBuffer b;b.WriteU16(p->mNetId);b.WriteU32(d->instanceToken);b.WriteU16(d->kind);b.WriteU8(d->owner);b.WriteU16(d->firstParent);b.WriteU16(d->secondParent);b.WriteI32(p->mPlantHealth);const auto&c=d->sourceAttribute41;b.WriteU8(c.ready);b.WriteF32(c.remaining);b.WriteF32(c.maximum);b.WriteF32(c.last);b.WriteU8(c.completionPending);b.WriteU32(c.revision);return Mutable1425::Hash(b);}
bool Update(LawnApp*a){if(a->mCoopSmokeResultWritten)return true;if(n.stage!=13&&n.stage!=14&&n.caseAt&&GetTickCount()-n.caseAt>45000){NetTrace("SMOKE_SOURCE110_CASE_TIMEOUT role=%s index=%d kind=%u stage=%d shots=%u",Role(a),n.index,S().kind,n.stage,unsigned(n.shots.size()));a->CoopSmokeFail("Source110 concrete case prerequisite/emission/tap missing for45s");return true;}if(!n.started)n.started=GetTickCount();if(GetTickCount()-n.started>240000){NetTrace("SMOKE_SOURCE110_MISSING role=%s stage=%d index=%d kind=%u shots=%u frontHit=%d rearHit=%d",Role(a),n.stage,n.index,n.index<8?S().kind:0,unsigned(n.shots.size()),int(n.frontDamage),int(n.rearDamage));a->CoopSmokeFail("Source110 bounded real recipes/emissions/15s taps deadline");return true;}if(!a->mNetManager||!a->mNetManager->IsActive())return true;a->mCoopSmokePeerReady=true;
 if(n.stage==0){if(a->mNetManager->GetPlayerCount()!=2)return true;if(a->NetIsClient()){Send(a,"S273_SOURCE110_BEGIN");n.stage=1;}else if(Has(a,1,"S273_SOURCE110_BEGIN")){if(!Require(a,a->StartFusionSourceAdventure(1,false),"Source110 actual Adventure boot failed"))return true;n.stage=1;}return true;}auto*b=a->mBoard;const auto*c=GetNativeContext(b);if(!b||!c||!World(a))return true;
 if(n.setupReady&&n.index<8&&S().tap&&n.clockZeroTick<0){float remaining=-1;if(TapClock(GetNativePlantData(PlantByRef(b,n.actor)),remaining)&&remaining==0.f)n.clockZeroTick=b->mMainCounter;}
 if(n.stage==1){if(Choose(a))n.stage=2;}
 else if(n.stage==2){if(c->selection.State().phase!=FusionBankPhase::Choosing){n.stage=3;return true;}if(Three1055::Ready(a))n.stage=3;}
 else if(n.stage==3){if(c->selection.State().phase!=FusionBankPhase::Playing||a->mSeedChooserScreen||a->mGameScene!=SCENE_PLAYING)return true;if(n.playing<0){n.playing=a->mAppCounter;return true;}if(a->mAppCounter!=n.playing)n.stage=4;}
 else if(n.stage==4){if(a->NetIsHost()&&n.born)Send(a,Tag("N110_TARGETS_"+std::to_string(n.index)+"_"+std::to_string(n.front.id)+"_"+std::to_string(n.front.token)+"_"+std::to_string(n.rear.id)+"_"+std::to_string(n.rear.token)));if(!n.setupReady){if(!Setup(a))return true;n.setupReady=true;}if(!Capture(a,("source110_"+std::to_string(n.index)).c_str())||!Barrier(a,"N110_SETUP_"+std::to_string(n.index)))return true;n.sample=Samples(a);n.stage=5;}
 else if(n.stage==5){if(!Observe(a))return true;if(S().tap){float left=0;if(!TapClock(GetNativePlantData(PlantByRef(b,n.actor)),left))return true;if(Slot(a)==1&&!n.earlyQueued){if(!Require(a,left>1,"Source110 early-click window expired"))return true;n.earlyQueued=Activate(a,"early");return true;}if(Slot(a)==1)Send(a,Tag("N110_EARLY_"+std::to_string(n.index)));if(!Has(a,1,Tag("N110_EARLY_"+std::to_string(n.index))))return true;if(!n.earlyEcho){n.earlyEcho=true;n.sample=Samples(a);}if(Samples(a)-n.sample<5)return true;if(!Require(a,PlantByRef(b,n.actor)&&Unspent(a),"Source110 early tap consumed/replaced generation"))return true;}n.stage=S().tap&&n.index==4&&!n.tapPauseComplete?20:6;}
 else if(n.stage==6){if(!Observe(a))return true;if(!CombatReady(a)||!Barrier(a,"N110_COMBAT_"+std::to_string(n.index)))return true;NetTrace("SMOKE_SOURCE110_COMBAT role=%s index=%d kind=%u id=%u token=%u shots=%u frontDebit=1 rearDebit=%d isolated=1",Role(a),n.index,S().kind,n.actor.id,n.actor.token,unsigned(n.shots.size()),int(n.rearDamage));RemoveTargets(a);n.stage=S().tap?7:12;}
 else if(n.stage==7){if(!Unspent(a))return true;float left=0;if(!TapClock(GetNativePlantData(PlantByRef(b,n.actor)),left)||left>0)return true;if(!n.clockReadyLogged){const int elapsed=(n.clockZeroTick>=0?n.clockZeroTick:b->mMainCounter)-n.clockStartTick;if(a->NetIsHost()&&!Require(a,std::abs(float(elapsed)-n.clockStart*100.f)<=4,"Source110 actual15s source countdown cadence differs"))return true;NetTrace("SMOKE_SOURCE110_CLOCK_READY role=%s index=%d id=%u token=%u remaining=0 elapsedNative=%d start=%.9g source15=1",Role(a),n.index,n.actor.id,n.actor.token,elapsed,n.clockStart);n.clockReadyLogged=true;}if(Slot(a)==1&&!n.badQueued){FusionCommand bad;bad.action=FusionCommandKind::ActivatePlant;bad.sourceId=n.actor.id;bad.sourceToken=n.actor.token^0x10000000U;if(!Require(a,a->SubmitNativeFusionCommand(bad),"Source110 wrong-generation command did not queue"))return true;n.badQueued=true;NetTrace("SMOKE_SOURCE110_BADTOKEN role=client index=%d id=%u wrong=%u actual=%u realSubmit=1",n.index,n.actor.id,bad.sourceToken,n.actor.token);return true;}if(Slot(a)==1)Send(a,Tag("N110_BAD_"+std::to_string(n.index)));if(!Has(a,1,Tag("N110_BAD_"+std::to_string(n.index))))return true;if(!n.badEcho){n.badEcho=true;n.sample=Samples(a);}if(Samples(a)-n.sample<5)return true;if(!Require(a,PlantByRef(b,n.actor)&&Unspent(a),"Source110 bad token mutated live generation"))return true;if(!Barrier(a,"N110_BAD_REJECTED_"+std::to_string(n.index)))return true;n.stage=8;}
 else if(n.stage==8){if(Slot(a)==1&&!n.activateQueued){n.activateQueued=Activate(a,"ready");return true;}if(!Replaced(a)||!Barrier(a,"N110_REPLACED_"+std::to_string(n.index)+"_"+std::to_string(n.child.id)+"_"+std::to_string(n.child.token)))return true;n.stage=12;}
 else if(n.stage==12){if(a->NetIsHost()&&!n.cleaned){RemoveTargets(a);if(!S().tap){if(auto*p=PlantByRef(b,n.actor))p->Die(255);}else if(n.index==5||n.index==7){if(auto*p=PlantByRef(b,n.child))p->Die(255);}Projectile*q=nullptr;while(b->IterateProjectiles(q))if(!q->mDead&&Owned(GetNativeProjectileData(q)))q->Die();n.cleaned=true;}if(!Gone(b)||((n.index==5||n.index==7)&&PlantByRef(b,n.child)))return true;if(!Barrier(a,"N110_RETIRED_"+std::to_string(n.index)))return true;NetTrace("SMOKE_SOURCE110_CASE_COMPLETE role=%s index=%d kind=%u actualRecipe=1 naturalDamage=1 paidAcquisition=0",Role(a),n.index,S().kind);if(n.index<7)ResetCase();else{n.stage=13;n.pauseSent=false;}}
 else if(n.stage==20){if(a->NetIsHost()&&!n.pauseSent){n.pauseSent=Escape(a);return true;}if(!b->mPaused)return true;if(!n.pauseAt){n.pauseAt=GetTickCount();n.sample=Samples(a);return true;}if(n.frozen.empty()){if(Samples(a)-n.sample<5)return true;n.frozen=TapHash(a);n.pauseTick=b->mMainCounter;n.pauseAt=GetTickCount();n.sample=Samples(a);return true;}if(Samples(a)-n.sample<5||GetTickCount()-n.pauseAt<500)return true;if(!Require(a,!n.frozen.empty()&&TapHash(a)==n.frozen&&b->mMainCounter==n.pauseTick,"Source110 live15s canonical clock/UID advanced during pause"))return true;if(!Capture(a,"source110_tap_paused")||!Barrier(a,"N110_TAP_PAUSED_"+n.frozen))return true;NetTrace("SMOKE_SOURCE110_TAP_PAUSE role=%s kind=%u id=%u token=%u hash=%s canonicalShared=1 localFreeze=1",Role(a),S().kind,n.actor.id,n.actor.token,n.frozen.c_str());n.stage=21;n.resumeSent=false;}
 else if(n.stage==21){if(a->NetIsHost()&&!n.resumeSent){n.resumeSent=Escape(a);return true;}if(!n.resumeObserved){if(b->mPaused||a->GetDialogCount())return true;n.resumeObserved=true;}if(!Barrier(a,"N110_TAP_RESUMED"))return true;n.tapPauseComplete=true;n.pauseAt=0;n.frozen.clear();n.pauseSent=false;n.resumeSent=false;n.stage=6;}
 else if(n.stage==13){if(a->NetIsHost()&&!n.pauseSent){n.pauseSent=Escape(a);return true;}if(!b->mPaused)return true;if(!n.pauseAt){n.pauseAt=GetTickCount();n.sample=Samples(a);return true;}if(n.frozen.empty()){if(Samples(a)-n.sample<5)return true;n.frozen=FinalHash(a);n.pauseTick=b->mMainCounter;n.pauseAt=GetTickCount();n.sample=Samples(a);return true;}if(Samples(a)-n.sample<5||GetTickCount()-n.pauseAt<500)return true;if(!Require(a,FinalHash(a)==n.frozen&&b->mMainCounter==n.pauseTick,"Source110 actual shared pause changed"))return true;if(!Capture(a,"source110_paused")||!Barrier(a,"N110_PAUSED_"+n.frozen))return true;NetTrace("SMOKE_SOURCE110_PAUSE role=%s hash=%s canonicalShared=1 localFreeze=1",Role(a),n.frozen.c_str());n.sample=Samples(a);n.stage=14;}
 else if(n.stage==14){if(a->NetIsHost()&&!n.resumeSent){n.resumeSent=Escape(a);return true;}if(b->mPaused||a->GetDialogCount()||Samples(a)-n.sample<8)return true;if(!Capture(a,"source110_complete")||!Barrier(a,"N110_COMPLETE"))return true;NetTrace("SMOKE_SOURCE110_COMPLETE role=%s actors=8 realRecipeWitnesses=6 virtualUpgrades=4 earlyRejects=4 wrongTokenRejects=4 crossOwner=1 source15s=1 nativeDrawBoth=1 pauseResume=1 postCleanupSnapshots=8 paidAcquisition=NotExecuted stateWrites=0 HPWrites=0 clockWrites=0 RNGWrites=0",Role(a));a->CoopSmokeWriteResult(true,nullptr);}
 return true;
}
}

namespace Shulk112 {
struct State {
 int stage=0,index=0,playing=-1,shield=-1,shieldTick=-1,shieldSteps=0,pauseTick=0;uint32_t started=0,sample=0,pauseAt=0,shotUID=0,diagnosticAt=0;
 bool born=false,enemyBorn=false,shot12=false,shot5=false,hit=false,pauseSent=false,resumeSent=false,cleaned=false,logged=false;
 Ref plant,enemy;uint16_t shot=0;float initial=0,last=0;std::string frozen;
} h;
bool Enabled(){const auto*v=std::getenv("PVZ_COOP_SMOKE_FUSION_SHULK112");return v&&!std::strcmp(v,"1");}
uint16_t Kind(){return h.index?1177:33;}
uint16_t EnemyKind(){return h.index?1:41;}
std::string Label(const char* suffix){return "shulk112_"+std::to_string(h.index)+"_"+suffix;}
Zombie* Enemy(Board*b){Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&z->mNetId==h.enemy.id)if(const auto*d=GetNativeSourceZombieData(z);d&&d->instanceToken==h.enemy.token)return z;return nullptr;}
bool Owned(const NativeProjectileData*d){return d&&d->sourceRevision41&&d->kind==94&&d->sourceFromType41==1177;}
bool Draw(LawnApp*a,Plant*p,Projectile*q,const char* phase){Sexy::MemoryImage im(a);im.Create(320,320);im.Clear();Sexy::Graphics g(&im);g.mTransX=g.mTransY=160;
 if(!Require(a,q?DrawNativeFusionProjectile(&g,q):DrawNativeFusionPlant(&g,p),"Shulk112 actual source Draw refused"))return false;int alpha=0;if(const auto*b=im.GetBits())for(int i=0;i<320*320;++i)alpha+=bool(b[i]&0xff000000);
 if(!Require(a,alpha>8,"Shulk112 actual source Draw blank"))return false;NetTrace("SMOKE_SHULK112_DRAW role=%s index=%d kind=%u plant=%u token=%u projectile=%u phase=%s alpha=%d actualNativeDraw=1",Role(a),h.index,Kind(),h.plant.id,h.plant.token,q?q->mNetId:0,phase,alpha);return true;}
bool Setup(LawnApp*a){auto*b=a->mBoard;
 if(a->NetIsHost()&&!h.born){NativePlantData d;d.kind=Kind();d.owner=LawnNet::NET_SHARED_OWNER;auto*p=b->AddPlant(2,2,GetNativeSeedForPlant(d.kind),SEED_NONE,&d);if(!Require(a,p&&GetNativePlantData(p),"Shulk112 disclosed ordinary free AddPlant refused"))return false;h.born=true;}
 auto*p=At(b,2,2,Kind());const auto*d=GetNativePlantData(p);if(!p||!d)return false;
 if(!Require(a,FusionUsesSource41Plant(Kind())&&d->owner==LawnNet::NET_SHARED_OWNER&&!d->packetId&&d->firstParent==kFusionNoPlant&&d->secondParent==kFusionNoPlant&&p->mPlantHealth==300&&p->mPlantMaxHealth==300&&d->sourceDamage41.ready&&NativePlantSourceAttribute41Valid(*d)&&d->sourceAttribute41.maximum==-1.f,"Shulk112 real factory provenance/HP/attribute differs"))return false;
 h.plant={p->mNetId,d->instanceToken};h.shield=d->sourceDamage41.shield;
 NetTrace("SMOKE_SHULK112_SETUP role=%s index=%d kind=%u plant=%u token=%u hp=%d shield=%d remaining=%.9g maximum=-1 mode=0 level=1 validation=0 freeFactory=1 paidAcquisition=0 HPWrites=0 clockWrites=0 RNGWrites=0",Role(a),h.index,Kind(),h.plant.id,h.plant.token,p->mPlantHealth,h.shield,d->sourceAttribute41.remaining);
 return Draw(a,p,nullptr,"plant");}
bool Shield(LawnApp*a){auto*p=PlantByRef(a->mBoard,h.plant);const auto*d=GetNativePlantData(p);if(!Require(a,p&&d&&p->mPlantHealth==300&&NativePlantSourceAttribute41Valid(*d),"Shulk112 shield probe lost unchanged live generation/clock"))return false;
 const int shield=d->sourceDamage41.shield;if(h.shield<0){h.shield=shield;return true;}if(shield==h.shield)return true;
 if(!Require(a,shield-h.shield==5,"Shulk112 source .5s shield increment differs from5"))return false;const int elapsed=h.shieldTick<0?-1:a->mBoard->mMainCounter-h.shieldTick;
 if(a->NetIsHost()&&h.shieldTick>=0&&!Require(a,elapsed>=50&&elapsed<=51,"Shulk112 natural source .5s callback cadence differs"))return false;
 NetTrace("SMOKE_SHULK112_SHIELD role=%s index=%d plant=%u token=%u before=%d after=%d remaining=%.9g elapsedNative=%d naturalAttribute=1",Role(a),h.index,h.plant.id,h.plant.token,h.shield,shield,d->sourceAttribute41.remaining,elapsed);
 h.shield=shield;h.shieldTick=a->mBoard->mMainCounter;++h.shieldSteps;return true;}
bool Victim(LawnApp*a){auto*b=a->mBoard;
 if(a->NetIsHost()&&!h.enemyBorn){NativeSourceZombieSpawnRequest q;q.kind=EnemyKind();q.row=2;q.fromWave=0;q.positioned=true;q.shadowX=h.index?float(b->GetCellCenterX(8,2)):float(b->GetCellCenterX(2,2)+.6*kFusionBasePixelsX);auto*z=SpawnNativeSourceZombie(b,q);const auto*d=GetNativeSourceZombieData(z);
  if(!Require(a,z&&d&&d->health==FusionFindZombieStats(q.kind)->maxHealth,"Shulk112 genuine positioned full-HP source victim refused"))return false;h.enemyBorn=true;}
 Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&z->mRow==2)if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==EnemyKind()){h.enemy={z->mNetId,d->instanceToken};break;}
 z=Enemy(b);if(!z)return false;const auto*d=GetNativeSourceZombieData(z);h.initial=h.last=float(FusionFindZombieStats(EnemyKind())->maxHealth);
 if(!Require(a,d&&d->kind==EnemyKind()&&z->mBodyMaxHealth==h.initial&&!z->mHelmMaxHealth&&!z->mShieldMaxHealth&&!z->mMindControlled,"Shulk112 actual source victim stats/generation differ"))return false;
 NetTrace("SMOKE_SHULK112_VICTIM role=%s index=%d kind=%u id=%u token=%u initial=%.9g observed=%.9g genuineFactory=1 positionedFactory=1 HPWrites=0",Role(a),h.index,EnemyKind(),h.enemy.id,h.enemy.token,h.initial,d->health);return true;}
bool Observe(LawnApp*a){auto*b=a->mBoard;auto*p=PlantByRef(b,h.plant);auto*z=Enemy(b);const auto*pd=GetNativePlantData(p);const auto*zd=GetNativeSourceZombieData(z);
 if(!Require(a,p&&pd&&pd->kind==Kind()&&z&&zd&&zd->kind==EnemyKind(),"Shulk112 combat lost same-generation real actors"))return false;
 if(h.index){Projectile*q=nullptr;while(b->IterateProjectiles(q))if(!q->mDead&&Owned(GetNativeProjectileData(q))){const auto*d=GetNativeProjectileData(q);
  if(!Require(a,d->damage==16&&(d->sourceMovingWay41==12||d->sourceMovingWay41==5)&&q->mNetGhost==a->NetIsClient(),"Shulk112 actual source94 damage/report/way/ghost differs"))return false;
  if(!h.shot&&d->sourceMovingWay41==12){h.shot=q->mNetId;h.shotUID=b->mProjectiles.DataArrayGetID(q);h.shot12=true;if(!Draw(a,nullptr,q,"way12"))return false;NetTrace("SMOKE_SHULK112_LEAF role=%s projectile=%u localUID=%u source=94 from=1177 damage=16 way=12 ghost=%d naturalTimedShot=1",Role(a),h.shot,h.shotUID,q->mNetGhost?1:0);}
  if(q->mNetId==h.shot&&d->sourceMovingWay41==5&&!h.shot5){if(!Require(a,b->mProjectiles.DataArrayGetID(q)==h.shotUID&&d->specialType==2&&q->mMotionType==MOTION_STAR,"Shulk112 source12-to5 changed local generation/motion"))return false;h.shot5=true;if(!Draw(a,nullptr,q,"way5"))return false;NetTrace("SMOKE_SHULK112_LEAF role=%s projectile=%u localUID=%u source=94 from=1177 damage=16 way=5 ghost=%d sameGeneration=1",Role(a),h.shot,h.shotUID,q->mNetGhost?1:0);}
 }}
 if(zd->health<h.last){const float loss=h.last-zd->health;if(!Require(a,loss>0&&std::fmod(loss,h.index?16.f:8.f)==0.f,"Shulk112 isolated natural victim debit differs from source damage"))return false;
  NetTrace("SMOKE_SHULK112_DEBIT role=%s index=%d target=%u token=%u before=%.9g after=%.9g natural=1 isolatedEmitter=%u sameGeneration=1",Role(a),h.index,h.enemy.id,h.enemy.token,h.last,zd->health,Kind());h.last=zd->health;}
 if(h.index&&h.shot12&&h.shot5&&!h.hit&&h.initial-h.last>=16){bool pair=false;if(a->NetIsHost()){const auto&hits=GetNativeContext(b)->rollingHits;const auto it=hits.find(h.shotUID);pair=it!=hits.end()&&it->second.contains(uint32_t(b->mZombies.DataArrayGetID(z)));if(!Require(a,pair,"Shulk112 leaf way5 lacks actual full-UID source hit pair"))return false;}
  h.hit=true;NetTrace("SMOKE_SHULK112_HIT role=%s projectile=%u localUID=%u target=%u token=%u before=%.9g after=%.9g source94=1 from1177=1 damage16=1 way12to5=1 hostFullUIDPair=%d",Role(a),h.shot,h.shotUID,h.enemy.id,h.enemy.token,h.initial,h.last,pair?1:0);}
 return true;}
bool Done(){return h.index?h.hit:h.initial-h.last>=16;}
std::string Frozen(LawnApp*a){auto*p=PlantByRef(a->mBoard,h.plant);auto*z=Enemy(a->mBoard);const auto*d=GetNativePlantData(p);const auto*t=GetNativeSourceZombieData(z);if(!p||!d||!z||!t)return {};LawnNet::NetBuffer out;
 out.WriteU16(p->mNetId);out.WriteU32(d->instanceToken);out.WriteU16(d->kind);out.WriteI32(p->mPlantHealth);out.WriteI32(d->sourceDamage41.shield);out.WriteF32(d->sourceAttribute41.remaining);out.WriteF32(d->sourceAttribute41.last);out.WriteU16(z->mNetId);out.WriteU32(t->instanceToken);out.WriteF32(t->health);out.WriteU16(h.shot);
 if(h.shot){auto*q=Three1055::Shot(a->mBoard,h.shot);const auto*v=GetNativeProjectileData(q);if(!q||!v)return {};out.WriteU8(v->sourceMovingWay41);out.WriteI32(q->mProjectileAge);}return Mutable1425::Hash(out);}
bool Gone(Board*b){if(PlantByRef(b,h.plant)||Enemy(b))return false;Projectile*p=nullptr;while(b->IterateProjectiles(p))if(!p->mDead&&Owned(GetNativeProjectileData(p)))return false;return true;}
bool Update(LawnApp*a){if(a->mCoopSmokeResultWritten)return true;if(!h.started)h.started=GetTickCount();if(GetTickCount()-h.started>120000){NetTrace("SMOKE_SHULK112_MISSING role=%s index=%d stage=%d shieldSteps=%d loss=%.9g leaf12=%d leaf5=%d hit=%d",Role(a),h.index,h.stage,h.shieldSteps,h.initial-h.last,h.shot12,h.shot5,h.hit);a->CoopSmokeFail("Shulk112 bounded natural shield/melee/leaf proof missing");return true;}
 if(!a->mNetManager||!a->mNetManager->IsActive())return true;a->mCoopSmokePeerReady=true;
 if(h.stage==0){if(a->mNetManager->GetPlayerCount()!=2)return true;if(a->NetIsClient()){Send(a,"S273_SHULK112_BEGIN");h.stage=1;}else if(Has(a,1,"S273_SHULK112_BEGIN")){if(!Require(a,a->StartFusionSourceAdventure(1,false),"Shulk112 actual source Adventure boot failed"))return true;h.stage=1;}return true;}
 auto*b=a->mBoard;const auto*c=GetNativeContext(b);if(!b||!c)return true;if(GetTickCount()-h.diagnosticAt>2000){h.diagnosticAt=GetTickCount();auto*q=a->mSeedChooserScreen;NetTrace("SMOKE_SHULK112_WAIT role=%s stage=%d scene=%d chooser=%d mouse=%d flight=%d cutsceneChoosing=%d phase=%d adventure=%d",Role(a),h.stage,int(a->mGameScene),q!=nullptr,q?q->mMouseVisible:0,q?q->mSeedsInFlight:-1,b->mCutScene?b->mCutScene->mSeedChoosing:0,int(c->selection.State().phase),c->adventure.enabled);}if(!World(a))return true;if(!Require(a,c->sourceCampaign41Enabled&&c->sourceCampaign41Key.mode==0&&c->sourceCampaign41Key.level==1&&!c->validation&&c->sourceDamageProfile41==LawnFusionGenerated41::SourceDamage41WorldProfile::OrdinaryAdventureDefault,"Shulk112 authored source0/level1 profile differs"))return true;
 if(h.stage==1){if(Choose(a))h.stage=2;}
 else if(h.stage==2){if(c->selection.State().phase!=FusionBankPhase::Choosing||Three1055::Ready(a))h.stage=3;}
 else if(h.stage==3){if(c->selection.State().phase!=FusionBankPhase::Playing||a->mSeedChooserScreen||a->mGameScene!=SCENE_PLAYING)return true;if(h.playing<0){h.playing=a->mAppCounter;return true;}if(a->mAppCounter==h.playing)return true;if(!h.plant.id&&!Setup(a))return true;if(Capture(a,Label("setup").c_str())&&Barrier(a,"SH112_SETUP_"+std::to_string(h.index))){h.shield=-1;h.stage=4;}}
 else if(h.stage==4){if(!Shield(a))return true;if(h.shieldSteps>=2&&Barrier(a,"SH112_SHIELD_"+std::to_string(h.index)))h.stage=5;}
 else if(h.stage==5){if(!h.enemy.id&&!Victim(a))return true;if(!Observe(a))return true;if(a->NetIsHost()&&Done()&&!h.pauseSent)h.pauseSent=Escape(a);if(b->mPaused)h.stage=6;}
 else if(h.stage==6){if(!b->mPaused||!Observe(a))return true;if(!h.pauseAt){h.pauseAt=GetTickCount();h.sample=Samples(a);return true;}if(h.frozen.empty()){if(Samples(a)-h.sample<5)return true;if(!Require(a,Done(),"Shulk112 peer missed natural debit/source leaf transition"))return true;h.frozen=Frozen(a);h.pauseTick=b->mMainCounter;h.pauseAt=GetTickCount();h.sample=Samples(a);return true;}
  if(Samples(a)-h.sample<5||GetTickCount()-h.pauseAt<500)return true;if(!Require(a,!h.frozen.empty()&&Frozen(a)==h.frozen&&b->mMainCounter==h.pauseTick,"Shulk112 paused canonical generation/HP/shield/clocks changed"))return true;
  if(!h.logged){NetTrace("SMOKE_SHULK112_PAUSE role=%s index=%d hash=%s canonicalShared=1 localFreeze=1 snapshots=10",Role(a),h.index,h.frozen.c_str());h.logged=true;}if(Capture(a,Label("combat").c_str())&&Capture(a,Label("paused").c_str())&&Barrier(a,"SH112_PAUSE_"+h.frozen))h.stage=7;
 }else if(h.stage==7){if(a->NetIsHost()&&!h.cleaned){if(auto*p=PlantByRef(b,h.plant))p->Die(255);if(auto*z=Enemy(b))z->DieNoLoot();Projectile*q=nullptr;while(b->IterateProjectiles(q))if(!q->mDead&&Owned(GetNativeProjectileData(q)))q->Die();h.cleaned=true;}if(!Gone(b))return true;if(Capture(a,Label("retired").c_str())&&Barrier(a,"SH112_RETIRED_"+std::to_string(h.index))){h.sample=Samples(a);h.stage=8;}
 }else if(h.stage==8){if(a->NetIsHost()&&!h.resumeSent){h.resumeSent=Escape(a);return true;}if(b->mPaused||a->GetDialogCount()||Samples(a)-h.sample<8)return true;if(!Require(a,Gone(b),"Shulk112 owned generations reappeared after cleanup/resume"))return true;
  if(!Barrier(a,"SH112_CASE_"+std::to_string(h.index)))return true;NetTrace("SMOKE_SHULK112_CASE_COMPLETE role=%s index=%d kind=%u plant=%u token=%u target=%u targetToken=%u shieldSteps=%d naturalMelee=%d sourceLeaf=%d pauseResume=1 postCleanupSnapshots=8 paidAcquisition=0 HPWrites=0 clockWrites=0 RNGWrites=0",Role(a),h.index,Kind(),h.plant.id,h.plant.token,h.enemy.id,h.enemy.token,h.shieldSteps,!h.index,h.index);
  if(!h.index){const auto started=h.started;h=State{};h.started=started;h.index=1;h.stage=3;return true;}h.stage=9;
 }else if(h.stage==9){if(!Capture(a,"shulk112_complete")||!Barrier(a,"SH112_COMPLETE"))return true;NetTrace("SMOKE_SHULK112_COMPLETE role=%s plants=2 shieldHalfSecond5=1 naturalMelee8=1 actualLeaf94=1 damage16=1 from1177=1 way12to5=1 actualDrawBoth=1 actualAdventureBoot=1 freeFactory=1 paidAcquisition=0 pauseResume=1 postCleanupSnapshots=8 HPWrites=0 clockWrites=0 RNGWrites=0",Role(a));a->CoopSmokeWriteResult(true,nullptr);}
 return true;}
}

namespace Npc4 {
constexpr std::array<uint16_t,2> Money{41,42},Iron{38,39};
struct State {
 int stage=0,playing=-1,pauseTick=0;uint32_t started=0,sample=0,pauseAt=0;
 bool born=false,drawn=false,accelerated=false,pauseSent=false,resumeSent=false,cleaned=false,logged=false;
 std::array<Ref,2> targets{},contact{};std::vector<Ref> plants;
 std::array<float,2> initial{},last{},coinY{};std::array<bool,2> hit{},shot{},head{},touch{},stopped{};
 std::array<std::set<uint16_t>,2> coins;bool aged=false;std::string frozen;
} n;
bool Enabled(){const auto*v=std::getenv("PVZ_COOP_SMOKE_FUSION_NPC4");return v&&!std::strcmp(v,"1");}
int Group(){const auto*v=std::getenv("PVZ_COOP_SMOKE_FUSION_NPC4_GROUP");return v&&!std::strcmp(v,"1")?1:0;}
uint16_t Kind(size_t i){return Group()?Iron[i]:Money[i];}
Zombie* Target(Board*b,size_t i){Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&z->mNetId==n.targets[i].id)if(const auto*d=GetNativeSourceZombieData(z);d&&d->instanceToken==n.targets[i].token)return z;return nullptr;}
bool Mine(const NativeProjectileData*d){return d&&(Group()?(d->sourceRevision41&&(d->sourceFromType41==1319||d->sourceFromType41==1032)):(d->sourceRevision41&&d->sourceFromType41==0));}
Plant* Add(LawnApp*a,int col,int row,uint16_t kind){NativePlantData d;d.kind=kind;d.owner=LawnNet::NET_SHARED_OWNER;auto*p=a->mBoard->AddPlant(col,row,GetNativeSeedForPlant(kind),SEED_NONE,&d);if(p)if(const auto*t=GetNativePlantData(p))n.plants.push_back({p->mNetId,t->instanceToken});return p;}
bool Draw(LawnApp*a,Zombie*z){Sexy::MemoryImage im(a);im.Create(512,512);im.Clear();Sexy::Graphics g(&im);g.mTransX=g.mTransY=256;if(!Require(a,DrawNativeSourceZombie(&g,z),"Npc4 actual source zombie Draw refused"))return false;int alpha=0;if(const auto*b=im.GetBits())for(int i=0;i<512*512;++i)alpha+=bool(b[i]&0xff000000);if(!Require(a,alpha>8,"Npc4 actual source zombie Draw blank"))return false;const auto*d=GetNativeSourceZombieData(z);NetTrace("SMOKE_NPC4_DRAW role=%s group=%d kind=%u id=%u token=%u alpha=%d actualNativeDraw=1",Role(a),Group(),d->kind,z->mNetId,d->instanceToken,alpha);return true;}
bool Setup(LawnApp*a){auto*b=a->mBoard;if(a->NetIsHost()&&!n.born){
 for(size_t i=0;i<2;++i){const int row=1+int(i)*2;NativeSourceZombieSpawnRequest q;q.kind=Kind(i);q.row=row;q.fromWave=0;q.positioned=true;q.shadowX=float(b->GetCellCenterX(8,row));auto*z=SpawnNativeSourceZombie(b,q);if(!Require(a,z&&GetNativeSourceZombieData(z),"Npc4 disclosed normal source factory failed"))return false;
 if(Group()||i==0)if(!Require(a,Add(a,0,row,Group()?1319:0)!=nullptr,"Npc4 disclosed emitter factory failed"))return false;}
 n.born=true;}
 for(size_t i=0;i<2;++i){Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&z->mRow==1+int(i)*2)if(const auto*d=GetNativeSourceZombieData(z);d&&d->kind==Kind(i)){n.targets[i]={z->mNetId,d->instanceToken};break;}z=Target(b,i);if(!z)return false;const auto*d=GetNativeSourceZombieData(z);const auto*p=FindFusionZombieProfile(Kind(i));if(!Require(a,d&&p&&z->mBodyMaxHealth==p->maxHealth&&z->mHelmMaxHealth==p->firstArmor&&z->mShieldMaxHealth==p->secondArmor&&!z->mMindControlled,"Npc4 exact source max stats/generation differ"))return false;if(Group()){const auto*v=GetNativeExtendedZombie313(z);if(!Require(a,v&&v->uniqueType==uint8_t(i?5:4),"Npc4 initial Iron head state differs"))return false;}n.initial[i]=n.last[i]=d->health;float x=0,y=0;if(!Require(a,z->GetShadowCenter(x,y),"Npc4 source shadow query refused"))return false;n.coinY[i]=y-float(GetNativeFusionPixelsY(b))-20;if(!Draw(a,z))return false;NetTrace("SMOKE_NPC4_SETUP role=%s group=%d kind=%u id=%u token=%u hp=%.9g max=%d armorMax=%d mode=0 level=1 validation=0 freeFactory=1 paidAcquisition=0 HPWrites=0 clockWrites=0 RNGWrites=0",Role(a),Group(),Kind(i),z->mNetId,d->instanceToken,d->health,z->mBodyMaxHealth,z->mHelmMaxHealth);}
 return true;}
void StopRow(LawnApp*a,int row){auto*b=a->mBoard;for(auto r:n.plants)if(auto*p=PlantByRef(b,r);p&&p->mRow==row)if(const auto*d=GetNativePlantData(p);d&&d->kind==1032)p->Die(255);Projectile*p=nullptr;while(b->IterateProjectiles(p))if(!p->mDead&&p->mRow==row&&Mine(GetNativeProjectileData(p)))p->Die();}
bool Observe(LawnApp*a){auto*b=a->mBoard;
 Plant* owned=nullptr;while(b->IteratePlants(owned))if(!owned->mDead)if(const auto*d=GetNativePlantData(owned);d&&d->owner==LawnNet::NET_SHARED_OWNER&&((!Group()&&d->kind==0&&owned->mPlantCol==0&&owned->mRow==1)||(Group()&&(owned->mRow==1||owned->mRow==3)&&((owned->mPlantCol<=2&&(d->kind==1319||d->kind==1032))||(owned->mPlantCol==6&&d->kind==1060))))){const Ref r{owned->mNetId,d->instanceToken};if(std::none_of(n.plants.begin(),n.plants.end(),[&](Ref q){return q.id==r.id&&q.token==r.token;}))n.plants.push_back(r);}

 Projectile*p=nullptr;while(b->IterateProjectiles(p))if(!p->mDead)if(const auto*d=GetNativeProjectileData(p);d&&d->sourceRevision41&&d->kind==175&&d->sourceFromType41==1319)for(size_t i=0;i<2;++i)if(p->mRow==1+int(i)*2&&!n.shot[i]){n.shot[i]=true;NetTrace("SMOKE_NPC4_SHOT role=%s kind=%u target=%u token=%u projectile=%u source=175 from=1319 ghost=%d naturalTimedShot=1",Role(a),Kind(i),n.targets[i].id,n.targets[i].token,p->mNetId,p->mNetGhost?1:0);}
 for(size_t i=0;i<2;++i){auto*z=Target(b,i);if(!z)continue;const auto*d=GetNativeSourceZombieData(z);if(!Require(a,d&&!z->mMindControlled,"Npc4 target generation/hostility differs"))return false;
 if(!Group()){
  if(i==0&&!n.hit[i]&&d->health<n.last[i]&&!d->beforeDying){n.hit[i]=true;NetTrace("SMOKE_NPC4_MONEY_DAMAGE role=%s kind=41 id=%u token=%u before=%.9g after=%.9g beforeDying=0 naturalSourcePea=1",Role(a),n.targets[i].id,n.targets[i].token,n.last[i],d->health);if(a->NetIsHost()){for(auto r:n.plants)if(auto*p=PlantByRef(b,r))p->Die(255);Projectile*q=nullptr;while(b->IterateProjectiles(q))if(!q->mDead&&Mine(GetNativeProjectileData(q)))q->Die();}}
  if(i==1&&d->beforeDying&&!n.aged){n.aged=true;NetTrace("SMOKE_NPC4_AGE role=%s kind=42 id=%u token=%u hp=%.9g age=%d beforeDying=1 naturalClock=1",Role(a),n.targets[i].id,n.targets[i].token,d->health,z->mZombieAge);if(a->NetIsHost()&&!Require(a,z->mZombieAge>1500,"Npc4 Money natural15s latch happened early"))return false;}
 }else{
  const auto*action=GetNativeZombieActionData(z);if(!Require(a,!action||!action->jalaedOnDeath,"Npc4 source Iron incorrectly acquired Jala"))return false;
  if(!n.hit[i]&&d->health<n.last[i]&&n.shot[i]&&!n.accelerated){n.hit[i]=true;NetTrace("SMOKE_NPC4_JALA_IMMUNE role=%s kind=%u id=%u token=%u before=%.9g after=%.9g source175Seen=1 isolatedEmitter=1319 jala=0",Role(a),Kind(i),n.targets[i].id,n.targets[i].token,n.last[i],d->health);}
  if(const auto*v=GetNativeExtendedZombie313(z);v&&v->uniqueType==0&&!n.head[i]){n.head[i]=true;NetTrace("SMOKE_NPC4_HEAD role=%s kind=%u id=%u token=%u hp=%.9g uniqueType=0 bodyStage=%u naturalDamage=1",Role(a),Kind(i),n.targets[i].id,n.targets[i].token,d->health,v->bodyStage);}
  if(n.head[i]&&a->NetIsHost()&&!n.stopped[i]){StopRow(a,1+int(i)*2);n.stopped[i]=true;}
 }
 n.last[i]=d->health;
 }
 if(!Group()){Coin*c=nullptr;while(b->IterateCoins(c))if(!c->mDead&&c->mNetId&&IsNativeMoneyCoin(c)&&GetNativeCoinValue(c,-1)==1000&&!n.coins[0].contains(c->mNetId)&&!n.coins[1].contains(c->mNetId)){size_t i=std::abs(c->mPosY-n.coinY[0])<std::abs(c->mPosY-n.coinY[1])?0:1;if(n.coins[i].insert(c->mNetId).second)NetTrace("SMOKE_NPC4_REWARD role=%s kind=%u parent=%u token=%u coin=%u value=1000 sourceItem=36 realCoin=1",Role(a),Kind(i),n.targets[i].id,n.targets[i].token,c->mNetId);}}
 else for(size_t i=0;i<2;++i){auto*p=At(b,6,1+int(i)*2,1060);const auto*d=GetNativePlantData(p);if(p&&d){if(!n.contact[i].id)n.contact[i]={p->mNetId,d->instanceToken};if(!n.touch[i]&&p->mPlantHealth<FusionFindPlant(1060)->maxHealth){n.touch[i]=true;NetTrace("SMOKE_NPC4_CONTACT role=%s kind=%u target=%u token=%u plant=%u plantToken=%u hp=%d max=%d naturalContact=1",Role(a),Kind(i),n.targets[i].id,n.targets[i].token,p->mNetId,d->instanceToken,p->mPlantHealth,FusionFindPlant(1060)->maxHealth);}}}
 return true;}
bool Done(LawnApp*a){if(!Group())return n.hit[0]&&n.aged&&!Target(a->mBoard,0)&&!Target(a->mBoard,1)&&n.coins[0].size()==1&&n.coins[1].size()==3;return n.hit[0]&&n.hit[1]&&n.head[0]&&n.head[1]&&n.touch[0]&&n.touch[1]&&Target(a->mBoard,0)&&Target(a->mBoard,1);}
std::string Frozen(LawnApp*a){LawnNet::NetBuffer out;out.WriteU8(uint8_t(Group()));for(size_t i=0;i<2;++i){out.WriteU16(n.targets[i].id);out.WriteU32(n.targets[i].token);auto*z=Target(a->mBoard,i);out.WriteU8(z!=nullptr);if(z){const auto*d=GetNativeSourceZombieData(z);out.WriteF32(d->health);out.WriteU8(d->beforeDying);if(const auto*v=GetNativeExtendedZombie313(z)){out.WriteU8(v->uniqueType);out.WriteU8(v->bodyStage);}}for(auto id:n.coins[i])out.WriteU16(id);}return Mutable1425::Hash(out);}
bool Gone(Board*b){for(size_t i=0;i<2;++i)if(Target(b,i))return false;for(auto r:n.plants)if(PlantByRef(b,r))return false;Projectile*p=nullptr;while(b->IterateProjectiles(p))if(!p->mDead&&Mine(GetNativeProjectileData(p)))return false;Coin*c=nullptr;while(b->IterateCoins(c))if(!c->mDead&&(n.coins[0].contains(c->mNetId)||n.coins[1].contains(c->mNetId)))return false;return true;}
bool Update(LawnApp*a){if(a->mCoopSmokeResultWritten)return true;if(!n.started)n.started=GetTickCount();if(GetTickCount()-n.started>210000){a->CoopSmokeFail("Npc4 natural source lifecycle/contact deadline");return true;}if(!a->mNetManager||!a->mNetManager->IsActive())return true;a->mCoopSmokePeerReady=true;
 if(n.stage==0){if(a->mNetManager->GetPlayerCount()!=2)return true;if(a->NetIsClient()){Send(a,"S273_NPC4_BEGIN");n.stage=1;}else if(Has(a,1,"S273_NPC4_BEGIN")){if(!Require(a,a->StartFusionSourceAdventure(1,false),"Npc4 actual source Adventure boot failed"))return true;n.stage=1;}return true;}
 auto*b=a->mBoard;const auto*c=GetNativeContext(b);if(!b||!c)return true;if(!World(a))return true;if(!Require(a,!c->validation&&c->sourceCampaign41Enabled&&c->sourceCampaign41Key.mode==0&&c->sourceCampaign41Key.level==1&&c->sourceDamageProfile41==LawnFusionGenerated41::SourceDamage41WorldProfile::OrdinaryAdventureDefault,"Npc4 authored ordinary source profile missing"))return true;
 if(n.stage>=5&&n.stage<=6&&!Observe(a))return true;const auto phase=c->selection.State().phase;
 if(n.stage==1){if(Choose(a))n.stage=2;}
 else if(n.stage==2){if(phase!=FusionBankPhase::Choosing||Three1055::Ready(a))n.stage=3;}
 else if(n.stage==3){if(phase!=FusionBankPhase::Playing||a->mSeedChooserScreen||a->mGameScene!=SCENE_PLAYING)return true;if(n.playing<0){n.playing=a->mAppCounter;return true;}if(n.playing==a->mAppCounter)return true;if(Barrier(a,"NPC4_RESOURCES"))n.stage=4;}
 else if(n.stage==4){if(!n.drawn){if(!Setup(a))return true;n.drawn=true;}if(Capture(a,"npc4_setup"))n.stage=5;}
 else if(n.stage==5){
  if(Group()&&!n.accelerated&&n.hit[0]&&n.hit[1]&&Barrier(a,"NPC4_FIRST175")){if(a->NetIsHost()){for(auto r:n.plants)if(auto*p=PlantByRef(b,r))p->Die(255);for(int row:{1,3}){for(int col:{0,1,2})if(!Require(a,Add(a,col,row,1032)!=nullptr,"Npc4 multivolley factory failed"))return true;if(!Require(a,Add(a,6,row,1060)!=nullptr,"Npc4 contact SpikeRock factory failed"))return true;}}n.accelerated=true;}
  if(a->NetIsHost()&&Done(a)&&!n.pauseSent)n.pauseSent=Escape(a);if(b->mPaused)n.stage=6;
 }else if(n.stage==6){if(!b->mPaused)return true;if(!n.pauseAt){n.pauseAt=GetTickCount();n.sample=Samples(a);return true;}if(n.frozen.empty()){if(Samples(a)-n.sample<5)return true;if(!Require(a,Done(a),"Npc4 peer missed actual natural damage/reward/head/contact evidence"))return true;n.frozen=Frozen(a);n.pauseTick=b->mMainCounter;n.pauseAt=GetTickCount();n.sample=Samples(a);return true;}if(Samples(a)-n.sample<5||GetTickCount()-n.pauseAt<500)return true;if(!Require(a,n.frozen==Frozen(a)&&b->mMainCounter==n.pauseTick,"Npc4 paused canonical state changed"))return true;if(!n.logged){NetTrace("SMOKE_NPC4_PAUSE role=%s group=%d hash=%s frozen=1 canonicalShared=1 snapshots=10 localTick=%d",Role(a),Group(),n.frozen.c_str(),b->mMainCounter);n.logged=true;}if(Capture(a,"npc4_combat")&&Capture(a,"npc4_paused")&&Barrier(a,"NPC4_PAUSE_"+n.frozen))n.stage=7;
 }else if(n.stage==7){if(a->NetIsHost()&&!n.cleaned){for(auto r:n.plants)if(auto*p=PlantByRef(b,r))p->Die(255);for(size_t i=0;i<2;++i)if(auto*z=Target(b,i)){NetTrace("SMOKE_NPC4_CLEANUP role=host kind=%u id=%u token=%u sourceReason=2 DieNoLoot=1 naturalDeath=0 lifecycleOnly=1",Kind(i),n.targets[i].id,n.targets[i].token);z->DieNoLoot();}Projectile*p=nullptr;while(b->IterateProjectiles(p))if(!p->mDead&&Mine(GetNativeProjectileData(p)))p->Die();Coin*coin=nullptr;while(b->IterateCoins(coin))if(!coin->mDead&&(n.coins[0].contains(coin->mNetId)||n.coins[1].contains(coin->mNetId)))coin->Die();n.cleaned=true;}if(!Gone(b))return true;if(Capture(a,"npc4_retired")&&Barrier(a,"NPC4_RETIRED")){n.sample=Samples(a);n.stage=8;}
 }else if(n.stage==8){if(a->NetIsHost()&&!n.resumeSent){n.resumeSent=Escape(a);return true;}if(b->mPaused||a->GetDialogCount()||Samples(a)-n.sample<8)return true;if(!Require(a,Gone(b),"Npc4 owned actors reappeared after cleanup"))return true;if(!Capture(a,"npc4_complete")||!Barrier(a,"NPC4_COMPLETE"))return true;NetTrace("SMOKE_NPC4_COMPLETE role=%s group=%d mode=0 level=1 actualAdventureBoot=1 naturalMoneyAge=%d ironHeadContact=%d iron54CleanupOnly=%d freeFactory=1 paidAcquisition=0 pauseResume=1 postCleanupSnapshots=8 HPWrites=0 clockWrites=0 RNGWrites=0",Role(a),Group(),!Group(),Group(),Group());a->CoopSmokeWriteResult(true,nullptr);}
 return true;}
}

}
namespace LawnNet
{
bool NetSmokeUpdateFusionAdventure273(LawnApp* a)
{
    const char* enabled=std::getenv("PVZ_COOP_SMOKE_FUSION_SOURCE273"),*native=std::getenv("PVZ_COOP_SMOKE_FUSION_NATIVE");
    if(!a||!enabled||std::strcmp(enabled,"1")||!native||std::strcmp(native,"1")||!a->CoopSmokeActive()||
        a->mCoopSmokeManifest.mScenario!=NETSMOKE_SCENARIO_FUSION_VALIDATION)return false;
    if(Shulk112::Enabled())return Shulk112::Update(a);
    if(Npc4::Enabled())return Npc4::Update(a);
    if(Source110::Enabled())return Source110::Update(a);
    if(Furnace41::Enabled())return Furnace41::Update(a);
    if(Mutable1425::Enabled())return Mutable1425::Update(a);
    if(Spruce36::Enabled())return Spruce36::Update(a);
    if(Three1055::Enabled())return Three1055::Update(a);
    if(Eat41::Enabled())return Eat41::Update(a);
    if(a->mCoopSmokeResultWritten)return true;
    if(!s.started)s.started=GetTickCount();
    const uint32_t totalDeadline=Victory()?600000:180000;
    const uint32_t stageDeadline=Victory()&&(s.stage==15||s.stage==20)?300000:60000;
    if(GetTickCount()-s.started>totalDeadline||(s.since&&GetTickCount()-s.since>stageDeadline))
    {a->CoopSmokeFail("Source273 bounded actual-input opening deadline; inspect stage/input traces");return true;}
    if(!a->mNetManager||!a->mNetManager->IsActive())return true;a->mCoopSmokePeerReady=true;
    if(s.stage==0)
    {
        if(a->mNetManager->GetPlayerCount()!=2)return true;
        if(!Require(a,Slot(a)>=0&&Slot(a)<2&&a->mNetManager->GetDifficulty()==1,"Source273 requires two peers at existing coop difficulty1"))return true;
        if(s.classicLevel<0)
        {s.classicLevel=a->mPlayerInfo->mLevel;s.classicFinished=a->mPlayerInfo->mFinishedAdventure;}
        if(a->NetIsClient()){Send(a,"S273_BEGIN");Advance(a,1);return true;}
        if(!Has(a,1,"S273_BEGIN"))return true;
        if(!Require(a,Recipes(a)&&a->StartFusionSourceAdventure(1,false),"Source273 production source1 start failed"))return true;
        Advance(a,1);return true;
    }
    if(!a->mBoard)return true;
    if(Victory()&&s.stage>=22)
        if(const auto* next=GetNativeContext(a->mBoard);next&&next->adventure.run.level==2)
        {NextChooser(a);return true;}
    if(!World(a))return true;
    auto* b=a->mBoard;const auto* c=GetNativeContext(b);const auto& bank=c->selection.State();
    const char* resources=std::getenv("PVZ_COOP_SMOKE_FUSION_DAY273_RESOURCES");
    if(resources&&std::strcmp(resources,"1")==0&&!s.resourcesChecked)
    {
        std::string error;
        for(uint16_t kind:{3,21,22,23,100,106,107,108})
        {
            const bool ready=EnsureNativeSourceZombieVisuals(b,kind,&error);
            NetTrace("SMOKE_SOURCE273_DAY_RESOURCE role=%s kind=%u ready=%d error=%s",Role(a),kind,ready?1:0,error.c_str());
            if(!Require(a,ready,"Day273 complete body/particle source resource preflight failed"))return true;
        }
        for(uint16_t effect:{0,11,18,23})
        {
            const bool ready=EnsureNativeSourceEffect269(b,effect,&error);
            NetTrace("SMOKE_SOURCE273_DAY_FX role=%s kind=%u ready=%d error=%s",Role(a),effect,ready?1:0,error.c_str());
            if(!Require(a,ready,"Day273 source hit/vault effect preflight failed"))return true;
        }
        s.resourcesChecked=true;
        NetTrace("SMOKE_SOURCE273_DAY_RESOURCES_COMPLETE role=%s bodies=8 factoryFX=4 actorAdmission=0",Role(a));
    }
    if(Victory()&&s.stage>=10&&!ObserveVictory(a))return true;
    if(Victory()&&s.stage>=20)return VictoryTick(a);
    if(s.stage==1){if(Choose(a))Advance(a,2);}
    else if(s.stage==2)
    {
        if(bank.phase!=FusionBankPhase::Choosing){Advance(a,3);return true;}
        auto* chooser=a->mSeedChooserScreen;auto* button=chooser?chooser->mStartButton:nullptr;
        if(!button||button->mDisabled||button->mBtnNoDraw||chooser->mSeedsInFlight)return true;
        const float x=button->mX+button->mWidth*.5f,y=button->mY+button->mHeight*.5f;
        if(!button->IsMouseOver())
        {SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=x;m.motion.y=y;Require(a,SDL_PushEvent(&m),"Source273 owned Ready hover failed");}
        else if(Click(a,x,y))Advance(a,3);
    }
    else if(s.stage==3)
    {
        if(bank.phase!=FusionBankPhase::Playing||a->mSeedChooserScreen||a->mGameScene!=SCENE_PLAYING)return true;
        if(s.playingFrame<0){s.playingFrame=a->mAppCounter;s.initialSamples=Samples(a);return true;}
        if(a->mAppCounter<=s.playingFrame||Samples(a)-s.initialSamples<2)return true;
        if(!Require(a,b->mSunMoney==500&&c->adventure.wave==0&&c->adventure.run.tutorial.active&&
            !b->mPlants.mSize&&!b->mZombies.mSize,"Source273 actual opening defaults/tutorial/empty world differ"))return true;
        if(Capture(a,"initial")&&Barrier(a,"INITIAL"))Advance(a,4);
    }
    else if(s.stage==4)
    {
        if(c->adventure.run.tutorial.stage<4)return true;
        if(PacketPlant(a,0,0,1,false,1,kFusionNoPlant,2))Advance(a,5);
    }
    else if(s.stage==5){if(PacketPlant(a,1,0,0,false,1000,1,2))Advance(a,6);}
    else if(s.stage==6){if(Missions(a))Advance(a,7);}
    else if(s.stage==7){if(DropPlant(a,2,0,0,kFusionNoPlant))Advance(a,8);}
    else if(s.stage==8){if(DropPlant(a,3,1,1030,0))Advance(a,9);}
    else if(s.stage==9){if(DropPlant(a,4,2,1090,1030))Advance(a,Victory()?15:10);}
    else if(s.stage==15){if(Farm(a))Advance(a,10);}
    else if(s.stage==10){if(PacketPlant(a,5,1,0,true,1032,1090,3))Advance(a,11);}
    else if(s.stage==11)
    {
        if(c->adventure.run.tutorial.active||!PlantByRef(b,s.plants[5]))return true;
        if(!Capture(a,"gatling")||!Barrier(a,"GATLING"))return true;
        if(Victory()){Advance(a,20);return true;}
        if(SolarShots())
        {
            if(SolarEvidence(a))
            {
                NetTrace("SMOKE_SOURCE273_SOLAR_COMPLETE role=%s sourceLevel=1 wave=%u/10 kind=8 damage=100 sunOnHit=5 naturallyFired=1 actorWrites=0 sourceFullCampaign=0",
                    Role(a),c->adventure.wave);
                a->CoopSmokeWriteResult(true,nullptr);
            }
            return true;
        }
        if(c->adventure.wave!=1)return true;
        auto* zombie=Wave(a);if(!zombie||Samples(a)-s.waveSamples<2||std::abs(s.firstWaveX-zombie->mPosX)<2.f||!WaveVisible(a,zombie,"firstwave"))return true;
        const auto tag="WAVE_"+std::to_string(s.wave.id)+"_"+std::to_string(s.wave.token);
        if(Capture(a,"firstwave")&&Barrier(a,tag))
        {NetTrace("SMOKE_SOURCE273_MOVED role=%s id=%u token=%u xStart=%.3f xNow=%.3f samples=%u",Role(a),s.wave.id,s.wave.token,s.firstWaveX,zombie->mPosX,Samples(a)-s.waveSamples);Advance(a,12);}
    }
    else if(s.stage==12)
    {
        if(a->NetIsHost()&&!s.pause)s.pause=Escape(a);
        if(!b->mPaused)return true;
        s.pauseSamples=Samples(a);Advance(a,13);
    }
    else if(s.stage==13)
    {if(Samples(a)-s.pauseSamples>=2&&Final(a))a->CoopSmokeWriteResult(true,nullptr);}
    return true;
}
}
namespace
{
bool SpeedInput(LawnApp* a)
{
    if(!a->NetIsHost())return false;auto* b=a->mBoard;
    if(b->mAllowSpeedMod&&b->GetSpeedValue(b->mSpeedMod)<2.5f&&s.speedRequests<3)
    {
        if(s.speedAt&&GetTickCount()-s.speedAt<250)return true;
        SDL_Event text{};text.type=SDL_EVENT_TEXT_INPUT;text.text.windowID=SDL_GetWindowID(a->mSDLWindow);text.text.text="e";
        if(Require(a,SDL_PushEvent(&text),"Source273 owned native speed input failed"))
        {s.speedAt=GetTickCount();++s.speedRequests;}
        return true;
    }
    if(!s.speedLogged)
    {s.speedLogged=true;NetTrace("SMOKE_SOURCE273_SPEED actual=%.3f requests=%d nativeTextInput=e directSetter=0",b->GetSpeedValue(b->mSpeedMod),s.speedRequests);}
    return false;
}
bool CollectSun(LawnApp* a)
{
    if(!a->NetIsHost()||a->mBoard->mCursorObject->mCursorType!=CURSOR_TYPE_NORMAL)return false;
    if(s.sunAt&&GetTickCount()-s.sunAt<50)return false;
    Coin* coin=nullptr;while(a->mBoard->IterateCoins(coin))
        if(coin->IsSun()&&!coin->mIsBeingCollected&&coin->mHitGround)
        {s.sunAt=GetTickCount();return BoardClick(a,coin->mPosX+coin->mWidth*.5f,coin->mPosY+coin->mHeight*.5f);}
    return false;
}
bool FarmGoals(LawnApp* a,LawnNet::NetBuffer& proof)
{
    auto* b=a->mBoard;
    for(int row=0;row<4;++row)for(int col=0;col<5;++col)
    {
        const uint16_t kind=col<2?1:1030;auto* plant=At(b,col,row,kind);const auto* data=GetNativePlantData(plant);
        if(!plant||!data)return false;
        if(!Require(a,data->owner==0&&plant->mPlantHealth==plant->mPlantMaxHealth&&
            data->firstParent==(kind==1?kFusionNoPlant:uint16_t(0))&&data->secondParent==(kind==1?kFusionNoPlant:uint16_t(0)),
            "Source273 real farm defense ownership/ancestry/HP differs"))return false;
        proof.WriteU16(plant->mNetId);proof.WriteU32(data->instanceToken);proof.WriteU16(kind);
    }
    return true;
}
bool Farm(LawnApp* a)
{
    auto* b=a->mBoard;const auto* c=GetNativeContext(b);
    if(!Require(a,c->adventure.wave==0&&c->adventure.run.tutorial.active&&c->adventure.run.tutorial.stage==6,
        "Source273 farm lost the real BuildGatling tutorial gate"))return false;
    LawnNet::NetBuffer proof;
    if(!s.farmInput&&FarmGoals(a,proof))
    {
        char tag[40];sprintf_s(tag,"DEFENSES_%08x",LawnNet::NetFnv1a32(proof.Data(),proof.Size()));
        if(!Capture(a,"defenses")||!Barrier(a,tag))return false;
        NetTrace("SMOKE_SOURCE273_DEFENSES role=%s sunflowers=8 doubleShooters=12 rows=4 naturalIncome=1 purchases=%d sourceWave=0 tutorial=6 actorWrites=0",Role(a),s.farmPurchases);
        return true;
    }
    if(!a->NetIsHost())return false;
    if(SpeedInput(a))return false;
    if(s.farmInput==1)
    {
        auto* packet=Packet(b,0,uint16_t(s.farmKind),false);const auto* cursor=b->mCursorObject;
        if(!packet||cursor->mCursorType!=CURSOR_TYPE_PLANT_FROM_BANK||cursor->mSeedBankIndex<0||
            cursor->mSeedBankIndex>=b->mSeedBank->mNumPackets||
            b->mSeedBank->mSeedPackets[cursor->mSeedBankIndex].mNetId!=packet->mNetId)return false;
        if(BoardClick(a,float(b->GetCellCenterX(s.farmCol,s.farmRow)),float(b->GridToPixelY(s.farmCol,s.farmRow)+50)))s.farmInput=2;
        return false;
    }
    if(s.farmInput==2)
    {
        auto* plant=At(b,s.farmCol,s.farmRow,uint16_t(s.farmResult));const auto* data=GetNativePlantData(plant);
        if(!plant||!data)return false;
        if(!Require(a,data->owner==0&&plant->mPlantHealth==plant->mPlantMaxHealth,"Source273 actual farm placement differs"))return false;
        ++s.farmPurchases;
        NetTrace("SMOKE_SOURCE273_FARM kind=%u id=%u token=%u col=%d row=%d purchases=%d sun=%d input=SDL",
            data->kind,plant->mNetId,data->instanceToken,s.farmCol,s.farmRow,s.farmPurchases,b->mSunMoney);
        s.farmInput=0;return false;
    }
    if(b->mCursorObject->mCursorType!=CURSOR_TYPE_NORMAL)
    {
        // A falling Sun may overlap a real packet before the queued mouse
        // event is processed. Recover exactly as a player cancels that cursor.
        if(!s.sunAt||GetTickCount()-s.sunAt>=250)
        {s.sunAt=GetTickCount();Click(a,float(b->mX+a->mDDInterface->mWideScreenOffsetX+500),float(b->mY+a->mDDInterface->mWideScreenOffsetY+500),SDL_BUTTON_RIGHT);}
        return false;
    }
    if(CollectSun(a))return false;
    int sunflowers=0;for(int row=0;row<4;++row)for(int col=0;col<2;++col)if(At(b,col,row,1))++sunflowers;
    auto pick=[&](int kind,int col,int row,int result)
    {
        auto* packet=Packet(b,0,uint16_t(kind),false);
        if(!packet||!packet->CanPickUp()||b->mSunMoney<b->GetSeedPacketCost(*packet)+200||b->mCursorObject->mCursorType!=CURSOR_TYPE_NORMAL)return false;
        auto* bank=b->mSeedBank;
        if(!BoardClick(a,float(bank->mX+packet->mX+packet->mOffsetX+25),float(bank->mY+packet->mY+35)))return false;
        s.farmKind=kind;s.farmCol=col;s.farmRow=row;s.farmResult=result;s.farmInput=1;return true;
    };
    for(int row=0;row<4;++row)for(int col=0;col<2;++col)
        if(!At(b,col,row,1)&&pick(1,col,row,1))return false;
    if(sunflowers>=4)
        for(int row=0;row<4;++row)for(int col=2;col<5;++col)
            if(!At(b,col,row,1030)&&pick(0,col,row,At(b,col,row,0)?1030:0))return false;
    if(!s.diagnostic||GetTickCount()-s.diagnostic>=5000)
    {s.diagnostic=GetTickCount();NetTrace("SMOKE_SOURCE273_FARM_WAIT sun=%d producers=%d purchases=%d cursor=%d speed=%.2f",b->mSunMoney,sunflowers,s.farmPurchases,int(b->mCursorObject->mCursorType),b->GetSpeedValue(b->mSpeedMod));}
    return false;
}
bool ObserveVictory(LawnApp* a)
{
    auto* b=a->mBoard;const auto* c=GetNativeContext(b);if(!c||c->adventure.run.level!=1)return true;
    if(!Require(a,a->mGameScene!=SCENE_ZOMBIES_WON&&!c->adventure.schedulerFailed,"Source273 natural defense lost or scheduler failed"))return false;
    Zombie* zombie=nullptr;
    while(b->mZombies.IterateNext(zombie))
    {
        const auto* data=GetNativeSourceZombieData(zombie);
        if(!data)
        {if(!Require(a,zombie->mDead||zombie->mMindControlled,"Source273 untyped/stock enemy leaked into full source run"))return false;continue;}
        if(!Require(a,data->kind==0&&zombie->mZombieType==ZOMBIE_NORMAL&&zombie->mFromWave>=1&&zombie->mFromWave<=10&&
            zombie->mBodyMaxHealth==270&&!zombie->mMindControlled,"Source273 full run emitted a wrong source enemy"))return false;
        const auto [found,added]=s.enemies.emplace(data->instanceToken,std::pair<uint16_t,uint8_t>{zombie->mNetId,uint8_t(zombie->mFromWave)});
        if(!Require(a,found->second.first==zombie->mNetId&&found->second.second==zombie->mFromWave,
            "Source273 full-generation enemy identity changed"))return false;
        if(added)++s.waveCounts[size_t(zombie->mFromWave)];
    }
    return true;
}
bool AllWaves(LawnApp* a)
{
    constexpr unsigned expected[]={0,1,3,5,6,8,10,11,13,15,33};
    if(!Require(a,s.enemies.size()==105,"Source273 did not observe all105 natural source enemies"))return false;
    for(size_t wave=1;wave<11;++wave)if(!Require(a,s.waveCounts[wave]==expected[wave],"Source273 natural wave composition/count differs"))return false;
    return true;
}
Coin* Trophy(LawnApp* a)
{
    const auto& run=GetNativeContext(a->mBoard)->adventure.run;Coin* coin=nullptr;
    while(a->mBoard->IterateCoins(coin))if(IsNativeFusionAdventureTrophy273(coin,run))return coin;
    return nullptr;
}
bool VictoryTick(LawnApp* a)
{
    auto* b=a->mBoard;const auto* c=GetNativeContext(b);const auto& view=c->adventure;
    if(s.stage==20)
    {
        if(!s.diagnostic||GetTickCount()-s.diagnostic>=5000)
        {s.diagnostic=GetTickCount();NetTrace("SMOKE_SOURCE273_BATTLE role=%s wave=%u/10 seen=%zu sourceEnemies=%d over=%d sun=%d",Role(a),view.wave,s.enemies.size(),a->NetIsHost()?c->adventureEnemyCount:-1,view.run.over?1:0,b->mSunMoney);}
        if(view.wave>=3&&!s.frames.contains("fusion_source273_battle"))Capture(a,"battle");
        if(!view.run.over)return true;
        if(!AllWaves(a)||!Require(a,view.wave==10&&!view.profile.completedLevels&&view.profile.frontierLevel==1&&!view.run.rewardCollected,
            "Source273 progress committed before actual trophy click"))return true;
        if(a->NetIsHost()&&!Require(a,c->adventureEnemyCount==0&&c->adventureEnemies.empty(),"Source273 last natural death did not retire source enemies"))return true;
        Advance(a,21);
    }
    if(s.stage==21)
    {
        auto* coin=Trophy(a);if(!coin||!coin->mHitGround)return true;
        s.trophy={view.run.trophyNetId,view.run.trophyToken};
        if(!Require(a,s.trophy.id&&s.trophy.token&&!view.profile.completedLevels&&!view.run.rewardCollected,
            "Source273 trophy identity/preclick progress differs"))return true;
        const auto tag="TROPHY_"+std::to_string(s.trophy.id)+"_"+std::to_string(s.trophy.token);
        if(Capture(a,"trophy")&&Barrier(a,tag))Advance(a,22);
    }
    if(s.stage==22)
    {
        if(a->NetIsClient()&&!s.trophyClicked)
        {
            auto* coin=Trophy(a);if(!coin||!coin->mHitGround||b->mCursorObject->mCursorType!=CURSOR_TYPE_NORMAL)return true;
            if(BoardClick(a,coin->mPosX+coin->mWidth*.5f,coin->mPosY+coin->mHeight*.5f))
            {s.trophyClicked=true;NetTrace("SMOKE_SOURCE273_TROPHY_INPUT role=client id=%u token=%u input=ownedSDL authenticatedCommand=AdventureRewardCollect",s.trophy.id,s.trophy.token);}
            return true;
        }
        if(!view.run.rewardCollected)return true;
        if(!Require(a,view.profile.completedLevels==1&&view.profile.frontierLevel==2&&view.profile.cycle==1,
            "Source273 actual trophy click did not commit source1 exactly once"))return true;
        s.commitObserved=true;
        if(!Capture(a,"trophy_clicked"))return true;
        NetTrace("SMOKE_SOURCE273_COMMIT role=%s id=%u token=%u completed=1 frontier=2 rewardTicks=%u",Role(a),s.trophy.id,s.trophy.token,view.run.rewardTicks);
        Advance(a,23);
    }
    return true;
}
bool NextChooser(LawnApp* a)
{
    auto* b=a->mBoard;const auto* c=GetNativeContext(b);if(!c||c->adventure.run.level!=2)return false;
    const auto& view=c->adventure;auto* chooser=a->mSeedChooserScreen;
    if(!Require(a,s.commitObserved&&c->epoch!=s.epoch&&view.profile.completedLevels==1&&view.profile.frontierLevel==2&&
        view.profile.cycle==1&&view.run.cycle==1&&!view.run.tutorial.active&&!view.run.over&&view.wave==0&&view.maximumWaves==10&&
        c->money==3000&&b->mSunMoney==500&&a->mPlayerInfo->mLevel==s.classicLevel&&a->mPlayerInfo->mFinishedAdventure==s.classicFinished,
        "Source273 source2 transition/profile/Classic preservation differs"))return false;
    if(!chooser||!chooser->mNativeFusionChooser||!chooser->mMouseVisible||c->selection.State().phase!=FusionBankPhase::Choosing)return false;
    std::set<unsigned> eligible;for(const auto& card:c->eligible)eligible.insert(unsigned(card.kind)*2+(card.isExtra?1:0));
    if(!Require(a,eligible==std::set<unsigned>{0,1,2,3,4,5}&&c->eligible.size()==6,"Source273 trophy unlock did not expose native source2 Cherry cards"))return false;
    if(!Capture(a,"next2_chooser")||!Barrier(a,"NEXT2_"+std::to_string(c->epoch)))return false;
    NetTrace("SMOKE_SOURCE273_VICTORY_COMPLETE role=%s source1Victory=1 naturalWaves=10 naturalSourceNPC=105 typedKind=0 trophyClientClick=1 profileCompleted=1 frontier=2 nextSourceChooser=2 classicUnchanged=1 sourceFullCampaign=0 actorWrites=0 clockWrites=0 seedWrites=SDLOnly",
        Role(a));a->CoopSmokeWriteResult(true,nullptr);return true;
}
}
