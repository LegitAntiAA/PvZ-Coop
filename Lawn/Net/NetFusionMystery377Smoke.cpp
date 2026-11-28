#include "NetFusionMystery377Smoke.h"
#include "../../LawnApp.h"
#include "NetManager.h"
#include "../Board.h"
#include "../Cutscene.h"
#include "../SeedPacket.h"
#include "../Plant.h"
#include "../CursorObject.h"
#include "../Widget/SeedChooserScreen.h"
#include "../Widget/GameButton.h"
#include "../Fusion/FusionNative.h"
#include "../Fusion/FusionCampaign272Rules.h"
#include "../../SexyAppFramework/DDInterface.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <string>

namespace {
using namespace LawnFusion;
struct State377 {
    unsigned stage = 0;
    uint32_t since = 0, lastSend = 0, introStart = 0, introSamples = 0;
    bool clicked = false;
    uint16_t purchase=0,kind=0,plantId=0;
    uint32_t plantToken=0,pickSamples=0;
    int price=0,sunBefore=0,recharge=0,firstCounter=-1;
    std::set<std::string> frames;
    std::map<std::string,int> draws;
    std::map<uint16_t, uint16_t> identities;
} s;
int Slot(LawnApp* app) { return app->mNetManager->GetMySlot(); }
bool Check(LawnApp* app, bool ok, const char* error) {
    if (!ok) app->CoopSmokeFail(error);
    return ok;
}
void Advance(LawnApp* app, unsigned stage) {
    s.stage = stage; s.since = GetTickCount(); s.clicked = false;
    LawnNet::NetTrace("SMOKE_MYSTERY377_STAGE slot=%d stage=%u", Slot(app), stage);
}
bool Has(LawnApp* app, int slot, const char* message) {
    for (const auto& line : app->mNetManager->mChatLines)
        if (line.mSlot == slot && line.mText == message) return true;
    return false;
}
void Send(LawnApp* app, const char* message) {
    if (Has(app, Slot(app), message) || (s.lastSend && GetTickCount()-s.lastSend < 800)) return;
    s.lastSend = GetTickCount(); app->mNetManager->SendChat(message);
}
bool Barrier(LawnApp* app, const char* message) {
    Send(app, message);
    for (int slot=0; slot<3; ++slot) if (!Has(app, slot, message)) return false;
    return true;
}
bool ClickButton(LawnApp* app, GameButton* button) {
    if (!button || button->mDisabled || button->mBtnNoDraw) return false;
    const float x=button->mX+button->mWidth*.5f, y=button->mY+button->mHeight*.5f;
    SDL_Event motion{}; motion.type=SDL_EVENT_MOUSE_MOTION;
    motion.motion.windowID=SDL_GetWindowID(app->mSDLWindow); motion.motion.x=x; motion.motion.y=y;
    if (!button->IsMouseOver()) { Check(app, SDL_PushEvent(&motion), "Mystery377 hover failed"); return false; }
    SDL_Event down{}; down.type=SDL_EVENT_MOUSE_BUTTON_DOWN;
    down.button.windowID=motion.motion.windowID; down.button.button=SDL_BUTTON_LEFT;
    down.button.down=true; down.button.clicks=1; down.button.x=x; down.button.y=y;
    SDL_Event up=down; up.type=SDL_EVENT_MOUSE_BUTTON_UP; up.button.down=false;
    return Check(app,SDL_PushEvent(&motion)&&SDL_PushEvent(&down)&&SDL_PushEvent(&up),"Mystery377 click failed");
}
SeedPacket* Packet(Board* board,uint16_t selection) {
    for (int i=0;i<board->mSeedBank->mNumPackets;++i) {
        auto* packet=&board->mSeedBank->mSeedPackets[i];
        const auto* data=GetNativePacketData(packet);
        if (data && data->selectionId==selection) return packet;
    }
    return nullptr;
}
bool Capture(LawnApp* app,const char* name) {
    if(s.frames.contains(name))return true;
    if(!s.draws.contains(name))s.draws[name]=app->mDrawCount;
    if(!app->CoopSmokeEnsureFreshFrameAfterDraw(s.draws[name]+2))return false;
    if(!Check(app,app->CoopSmokeCaptureFrame(name),"Mystery377 frame failed"))return false;
    s.frames.insert(name);return true;
}
int Level() { const char* value=std::getenv("PVZ_COOP_SMOKE_MYSTERY377_LEVEL"); return value ? std::atoi(value) : 10; }
uint32_t Samples(LawnApp* app) {return app->NetIsHost()?app->mCoopSmokeSnapshotsSent:app->mCoopSmokeSnapshotsApplied;}
bool Click(LawnApp* app,float x,float y) {
    SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(app->mSDLWindow);m.motion.x=x;m.motion.y=y;
    SDL_Event d{};d.type=SDL_EVENT_MOUSE_BUTTON_DOWN;d.button.windowID=m.motion.windowID;d.button.button=SDL_BUTTON_LEFT;d.button.down=true;d.button.clicks=1;d.button.x=x;d.button.y=y;
    SDL_Event u=d;u.type=SDL_EVENT_MOUSE_BUTTON_UP;u.button.down=false;
    return Check(app,SDL_PushEvent(&m)&&SDL_PushEvent(&d)&&SDL_PushEvent(&u),"Mystery377 owned SDL purchase click failed");
}
bool BoardClick(LawnApp* app,float x,float y) {
    return Click(app,x+app->mBoard->mX+app->mDDInterface->mWideScreenOffsetX,y+app->mBoard->mY+app->mDDInterface->mWideScreenOffsetY);
}
Plant* At(Board* board) {
    Plant* p=nullptr;while(board->IteratePlants(p))if(!p->mDead&&p->mIsOnBoard&&p->mPlantCol==3&&p->mRow==2)return p;
    return nullptr;
}
bool ExactHeld(Board* board,const CursorObject* cursor,uint16_t id) {
    if(!cursor||cursor->mCursorType!=CURSOR_TYPE_PLANT_FROM_BANK||cursor->mSeedBankIndex<0||cursor->mSeedBankIndex>=board->mSeedBank->mNumPackets)return false;
    const auto& packet=board->mSeedBank->mSeedPackets[cursor->mSeedBankIndex];
    return packet.mNetId==id&&cursor->mType==packet.mPacketType;
}
bool PurchasePlan(LawnApp* app) {
    auto* board=app->mBoard;const auto* c=GetNativeContext(board);const auto* level=FindFusionSourceAdventure272(Level());
    if(!Check(app,level&&!At(board)&&board->mSunMoney==level->initialSun,"Mystery377 purchase needs its actual initial Sun and empty cell3,2"))return false;
    if(app->NetIsHost()&&!s.purchase) {
        for(const auto& card:c->selection.State().packets) {
            auto* packet=Packet(board,card.id);const auto* d=GetNativePacketData(packet);
            // Gift256 is another timed instant; leave the production RNG pool intact.
            if(d&&d->owner==1&&d->kind!=2&&d->kind!=256&&d->rechargeSeconds>0&&packet->mActive&&!packet->mRefreshing&&
                board->GetSeedPacketCost(*packet)>=0&&board->GetSeedPacketCost(*packet)<=board->mSunMoney) {
                s.purchase=card.id;s.kind=d->kind;s.price=board->GetSeedPacketCost(*packet);s.sunBefore=board->mSunMoney;s.recharge=int(std::lround(d->rechargeSeconds*100));break;
            }
        }
        if(!Check(app,s.purchase!=0,"Mystery377 client1 has no affordable persistent real mystery card"))return false;
    }
    if(app->NetIsHost()) {
        char plan[96];sprintf_s(plan,"M377_BUY_%u_%u_%d_%d_%d",s.purchase,s.kind,s.price,s.sunBefore,s.recharge);Send(app,plan);
    } else if(!s.purchase) {
        for(const auto& line:app->mNetManager->mChatLines)if(line.mSlot==0&&line.mText.starts_with("M377_BUY_")) {
            unsigned sid=0,kind=0;
            if(!Check(app,std::sscanf(line.mText.c_str()+9,"%u_%u_%d_%d_%d",&sid,&kind,&s.price,&s.sunBefore,&s.recharge)==5&&
                sid>0&&sid<=UINT16_MAX&&kind<=UINT16_MAX&&s.price>=0&&s.sunBefore==level->initialSun&&s.price<=s.sunBefore&&s.recharge>0,
                "Mystery377 malformed authoritative purchase plan"))return false;
            s.purchase=uint16_t(sid);s.kind=uint16_t(kind);break;
        }
    }
    if(!s.purchase)return false;
    auto* packet=Packet(board,s.purchase);const auto* d=GetNativePacketData(packet);
    return Check(app,d&&d->owner==1&&d->kind==s.kind&&board->GetSeedPacketCost(*packet)==s.price&&
        int(std::lround(d->rechargeSeconds*100))==s.recharge,"Mystery377 authoritative packet/price/cooldown plan differs")&&Barrier(app,"M377_BUY_READY");
}
}

namespace LawnNet {
bool NetSmokeUpdateFusionMystery377(LawnApp* app) {
    const char* enabled=std::getenv("PVZ_COOP_SMOKE_MYSTERY377");
    if (!app || !enabled || std::strcmp(enabled,"1") || !app->CoopSmokeActive() ||
        app->mCoopSmokeManifest.mScenario!=NETSMOKE_SCENARIO_FUSION_VALIDATION) return false;
    if (app->mCoopSmokeResultWritten) return true;
    if (!s.since) s.since=GetTickCount();
    if (GetTickCount()-s.since > 90000) { app->CoopSmokeFail("Mystery377 stage deadline; inspect logs"); return true; }
    if (!app->mNetManager || !app->mNetManager->IsActive()) return true;
    app->mCoopSmokePeerReady=true;
    if (s.stage==0) {
        if (app->mNetManager->GetPlayerCount()!=3) return true;
        if (!Check(app,Slot(app)>=0&&Slot(app)<3,"Mystery377 unexpected slot")) return true;
        if (!Barrier(app,"M377_LOBBY")) return true;
        if (app->NetIsHost() && !Check(app,app->StartFusionSourceAdventure(Level(),false),"Mystery377 source campaign start failed")) return true;
        Advance(app,1); return true;
    }
    auto* board=app->mBoard;
    const auto* context=GetNativeContext(board);
    if (!context) return true;
    if (!Check(app,!app->mFusionRuntime&&context->adventure.enabled&&context->adventure.run.level==Level(),"Mystery377 requires actual source Adventure")) return true;
    const auto& bank=context->selection.State();
    auto* chooser=app->mSeedChooserScreen;
    if (s.stage==1) {
        if (!chooser || !chooser->mNativeFusionChooser || !chooser->mMouseVisible || !board->mCutScene->mSeedChoosing) return true;
        if (!s.clicked && bank.quotas[Slot(app)] && !(bank.mysteryMask&(1<<Slot(app)))) {
            s.clicked=ClickButton(app,chooser->mRandomButton); return true;
        }
        if (bank.packets.size()!=bank.targetCount) return true;
        for (const auto& card:bank.packets) if (!card.mysteryPending) return true;
        for (const auto& card:bank.packets) {
            auto* packet=Packet(board,card.id);
            if (!Check(app,packet&&packet->IsMysteryPending(),"Mystery377 missing pending real packet")) return true;
            s.identities[card.id]=packet->mNetId;
        }
        if (!Capture(app,"mystery377_pending") || !Barrier(app,"M377_HIDDEN")) return true;
        NetTrace("SMOKE_MYSTERY377_PENDING slot=%d epoch=%u level=%d target=%u mask=%u quotas=%u,%u,%u tutorial=%d",
            Slot(app),context->epoch,Level(),bank.targetCount,bank.mysteryMask,bank.quotas[0],bank.quotas[1],bank.quotas[2],int(context->adventure.run.tutorial.active));
        Advance(app,2);
    } else if (s.stage==2) {
        if (bank.phase!=FusionBankPhase::Choosing) { Advance(app,3); return true; }
        if (!s.clicked && chooser && !chooser->mSeedsInFlight) s.clicked=ClickButton(app,chooser->mStartButton);
    } else if (s.stage==3) {
        if (bank.phase==FusionBankPhase::Intro) {
            if (!s.introStart) s.introStart=GetTickCount();
            ++s.introSamples;
            for (const auto& card:bank.packets)
                if (!Check(app,card.mysteryPending,"Mystery377 reveal leaked during intro")) return true;
            return true;
        }
        if (bank.phase!=FusionBankPhase::Playing) return true;
        if (!Check(app,app->mGameScene==SCENE_PLAYING&&!chooser&&context->selectionCommitted,"Mystery377 playing barrier inconsistent")) return true;
        for (const auto& card:bank.packets) {
            auto* packet=Packet(board,card.id); const auto* data=GetNativePacketData(packet);
            if (!Check(app,!card.mysteryPending&&packet&&data&&!packet->IsMysteryPending()&&s.identities[card.id]==packet->mNetId&&
                data->kind==card.kind&&data->owner==card.owner,"Mystery377 client retained question marks or changed identity")) return true;
            NetTrace("SMOKE_MYSTERY377_REVEAL slot=%d sid=%u packet=%u owner=%u kind=%u extra=%d pending=0 price=%d",
                Slot(app),card.id,packet->mNetId,card.owner,card.kind,int(card.isExtra),data->price);
        }
        if (!Capture(app,"mystery377_revealed")) return true;
        Advance(app,4);
    } else if (s.stage==4) {
        if(Samples(app)<12||!Barrier(app,"M377_PLAYING"))return true;
        if(PurchasePlan(app))Advance(app,5);
    } else if(s.stage==5) {
        auto* packet=Packet(board,s.purchase);
        if(!Check(app,packet!=nullptr,"Mystery377 planned packet disappeared"))return true;
        if(Slot(app)==1&&!s.clicked) {
            if(!packet->CanPickUp()||board->mCursorObject->mCursorType!=CURSOR_TYPE_NORMAL)return true;
            const auto* seeds=board->mSeedBank;s.pickSamples=Samples(app);
            s.clicked=BoardClick(app,float(seeds->mX+packet->mX+packet->mOffsetX+25),float(seeds->mY+packet->mY+35));return true;
        }
        bool held=false;
        if(app->NetIsHost())held=ExactHeld(board,board->mNetPlayerCursors[1],packet->mNetId);
        else if(Slot(app)==1)held=ExactHeld(board,board->mCursorObject,packet->mNetId)&&Samples(app)>s.pickSamples;
        else {const auto& cursor=app->mNetManager->mRemoteCursors[1];held=cursor.mValid&&cursor.mCursorType==CURSOR_TYPE_PLANT_FROM_BANK&&cursor.mHeldPacketId==packet->mNetId;}
        if(!held)return true;
        if(!Check(app,!At(board)&&board->mSunMoney==s.sunBefore&&packet->mActive&&!packet->mRefreshing,"Mystery377 held echo charged/recharged before real planting")||
            !Capture(app,"mystery377_held")||!Barrier(app,"M377_HELD"))return true;
        NetTrace("SMOKE_MYSTERY377_HELD slot=%d sid=%u packet=%u kind=%u authoritativeEcho=1",Slot(app),s.purchase,packet->mNetId,s.kind);Advance(app,6);
    } else if(s.stage==6) {
        auto* packet=Packet(board,s.purchase);
        if(Slot(app)==1&&!s.clicked) {
            if(!packet||!ExactHeld(board,board->mCursorObject,packet->mNetId))return true;
            s.clicked=BoardClick(app,float(board->GetCellCenterX(3,2)),float(board->GridToPixelY(3,2)+50));return true;
        }
        auto* plant=At(board);const auto* d=GetNativePlantData(plant);if(!plant||!d||!packet)return true;
        if(!Check(app,d->kind==s.kind&&d->owner==1&&d->packetId==packet->mNetId&&plant->mNetId&&d->instanceToken&&
            d->firstParent==kFusionNoPlant&&d->secondParent==kFusionNoPlant&&board->mSunMoney==s.sunBefore-s.price&&
            packet->mRefreshing&&!packet->mActive&&packet->mRefreshTime==s.recharge&&packet->mRefreshCounter>=0&&packet->mRefreshCounter<s.recharge,
            "Mystery377 real client purchase failed identity, exact price or source cooldown"))return true;
        s.plantId=plant->mNetId;s.plantToken=d->instanceToken;s.firstCounter=packet->mRefreshCounter;
        Advance(app,7);
    } else if(s.stage==7) {
        auto* packet=Packet(board,s.purchase);auto* plant=At(board);const auto* d=GetNativePlantData(plant);
        if(!packet||!plant||!d||packet->mRefreshCounter<=s.firstCounter)return true;
        if(!Check(app,plant->mNetId==s.plantId&&d->instanceToken==s.plantToken&&d->owner==1&&d->kind==s.kind&&
            packet->mRefreshing&&packet->mRefreshCounter<packet->mRefreshTime&&board->mSunMoney==s.sunBefore-s.price,
            "Mystery377 purchase/cooldown proof changed identity or spent twice"))return true;
        char proof[96];sprintf_s(proof,"M377_PLANT_%u_%u_%u",s.plantId,s.plantToken,s.kind);
        if(!Capture(app,"mystery377_purchased")||!Barrier(app,proof))return true;
        if (!Capture(app,"mystery377_complete")) return true;
        NetTrace("SMOKE_MYSTERY377_PURCHASE slot=%d sid=%u plant=%u token=%u owner=1 kind=%u price=%d sunBefore=%d sunAfter=%d cooldown=%d first=%d later=%d clientSDL=1",Slot(app),s.purchase,s.plantId,s.plantToken,s.kind,s.price,s.sunBefore,board->mSunMoney,s.recharge,s.firstCounter,packet->mRefreshCounter);
        NetTrace("SMOKE_MYSTERY377_COMPLETE slot=%d epoch=%u level=%d samples=%u introSamples=%u nativeSDL=1 allMystery=1 clientPurchase=1 restart=NotExecuted",Slot(app),context->epoch,Level(),Samples(app),s.introSamples);
        Advance(app,8); app->CoopSmokeWriteResult(true,nullptr);
    }
    return true;
}
}
