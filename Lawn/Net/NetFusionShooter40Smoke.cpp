#include "../../LawnApp.h"
#include "NetManager.h"
#include "NetSeedChooserSmoke.h"
#include "NetCommon.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../Projectile.h"
#include "../Coin.h"
#include "../SeedPacket.h"
#include "../CursorObject.h"
#include "../Cutscene.h"
#include "../Widget/GameButton.h"
#include "../Widget/SeedChooserScreen.h"
#include "../Fusion/FusionNative.h"
#include "../Fusion/FusionNativeVisual.h"
#include "../Fusion/FusionNativeShooterBatch.h"
#include "../Fusion/FusionNativeBasePlants.h"
#include "../Fusion/FusionRecipe.h"
#include "../Fusion/FusionShooterTiming.h"
#include "../Fusion/FusionNativeZombies.h"
#include "../Fusion/FusionNativeEffects269.h"
#include "../../SexyAppFramework/MemoryImage.h"
#include "../../SexyAppFramework/Graphics.h"
#include "../../SexyAppFramework/DDInterface.h"
#include "../../Sexy.TodLib/EffectSystem.h"
#include "../../Sexy.TodLib/TodParticle.h"
#include "../../Sexy.TodLib/Reanimator.h"
#include "../../SexyAppFramework/ScrollbarWidget.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace
{
using namespace LawnFusion;
using LawnNet::NetTrace;
constexpr uint16_t kinds[3][6]={{1020,1152,1107,1096,1183,0},{1161,1165,1168,1109,1167,929},{1191,1192,0,0,0,0}};
constexpr int counts[]={5,6,2};
constexpr int targetHP=20000000;
bool Source41()
{const auto* flag=std::getenv("PVZ_COOP_SMOKE_FUSION_SOURCE41_29");return flag&&!std::strcmp(flag,"1");}
bool Next3()
{const auto* f=std::getenv("PVZ_COOP_SMOKE_FUSION_SOURCE41_NEXT3");return f&&!std::strcmp(f,"1");}
struct RecipeNext3 {uint16_t base,incoming,result;};
// Gatling is a fused prerequisite, not a selectable seed. Exercise its paid
// Jalapeno combination with both buyers; the inverse is covered by recipe tests.
constexpr RecipeNext3 recipesNext3[]={{0,16,1319},{16,0,1319},{1032,16,1322},{1032,16,1322},{0,23,1412},{23,0,1412}};
struct Spec41 {uint16_t kind;int col,row;};
const std::vector<Spec41> groups41[]={
    {{0,2,0},{6,2,1},{7,2,2},{9,2,3},{14,2,4}},
    {{1000,2,0},{1017,1,3},{1018,2,1},{1019,2,2},{1020,3,3},{1023,2,4}},
    {{1024,1,0},{1025,2,0},{1026,2,1},{1032,2,2},{1034,2,3},{1035,2,4}},
    {{19,2,2},{1037,2,3},{1038,2,0},{1042,2,1},{1046,2,4},{1058,2,5}},
    {{0,2,0},{18,4,0},{0,2,1},{1053,4,1},{1017,2,2},{1052,4,2},
     {1000,2,3},{1052,4,3},{1020,2,4},{1052,4,4}},
    {{0,2,2},{1055,4,2},{1034,2,0},{1182,4,0},{1017,1,3},{1020,2,3},
     {902,4,3},{1000,2,4},{902,4,4}}
};
struct Observation41
{
    bool drawn=false,payload=false,area=false,damage=false,phase=false;
    float previousPhase=-1;
    int starts=0,lastStart=-1,periodMatches=0,events=0;
    uint8_t modMask=0,laneMask=0;
    std::set<uint16_t> converted;
};
struct Ref { uint16_t id=0;uint32_t token=0; };
struct State
{
    bool preflight3=false,picked3=false,held3=false,placed3=false,baseBorn3=false,acquired3=false,combatBorn3=false;
    bool payload3=false,trajectory3=false,ghost3=false,jala3=false,nearBorn3=false,clearBorn3=false;
    uint16_t packet3=0,firstParent3=0;uint32_t pickSample3=0,baseSeenAt3=0;int sun3=0,firstParentAt3=0;
    Ref base3,far3,near3;std::set<uint16_t> children3;std::map<uint16_t,std::pair<float,float>> positions3;
    int group=0,stage=0,waiting=0,playingFrame=-1,baselineTick=0,introChecks=0;
    uint32_t epoch=0,previousEpoch=0,since=0,chat=0,wheel=0,diagnostic=0,pauseSample=0,introFirst=0,introLast=0;
    bool configured=false,setup=false,pauseRequested=false,resumed=false,finalPause=false,finalLogged=false;
    std::array<Ref,12> actors{};
    std::array<Observation41,12> source41{};
    std::array<int,6> births41{},initialHP41{};
    std::array<Ref,6> target41{};
    std::array<bool,6> hurt41{};
    bool sunPayload41=false,sunCoin41=false,threeMotion41=false;
    std::set<uint16_t> projectileDrawn41;
    std::map<uint16_t,float> projectileY41;
    uint32_t pauseAt41=0;int pauseTick41=0;std::string pauseState41,pauseShared41;
    std::array<bool,6> phaseSeen{},rageSeen{};
    std::array<uint32_t,6> sequence{};
    std::array<int,6> callbacks{};
    std::vector<uint16_t> targets;
    std::set<uint16_t> payloads,projectiles;
    std::set<std::string> frames;
    std::map<std::string,int> draws;
    std::set<std::pair<int,std::string>> proofMessages;
    bool tier101=false,tier301=false,skill=false,skillBullet=false,chomp=false,pit=false,sun=false;
    std::string ids;
} s;
int Count(){return Next3()?1:Source41()?int(groups41[s.group].size()):counts[s.group];}
uint16_t Kind(int i){return Next3()?recipesNext3[s.group].result:Source41()?groups41[s.group][i].kind:kinds[s.group][i];}
int Column(int i){return Next3()?0:Source41()?groups41[s.group][i].col:s.group==1&&i==5?0:s.group==2&&i==1?3:2;}
int Row(int i){return Next3()?2:Source41()?groups41[s.group][i].row:s.group==2?(i?4:0):(std::min)(i,4);}
int WantedNext3(int slot,int own)
{
    std::array<int,10> cards{};cards[0]=recipesNext3[s.group].incoming;int count=1;
    for(int kind=0;count<10;++kind)if(kind!=cards[0])cards[count++]=kind;
    return cards[(slot==s.group%2?0:5)+own];
}
const char* Role(LawnApp* a){return a->NetIsHost()?"host":"client";}
int Slot(LawnApp* a){return a->mNetManager->GetMySlot();}
uint32_t Samples(LawnApp* a){return a->NetIsHost()?a->mCoopSmokeSnapshotsSent:a->mCoopSmokeSnapshotsApplied;}
bool Require(LawnApp* a,bool ok,const char* why){if(!ok)a->CoopSmokeFail(why);return ok;}
void Advance(LawnApp* a,int next){s.stage=next;s.since=GetTickCount();NetTrace("SMOKE_SHOOTER40_STAGE role=%s group=%d epoch=%u stage=%d",Role(a),s.group,s.epoch,next);}
std::string Tag(const char* name){return "S264_"+std::to_string(s.group)+"_"+std::to_string(s.epoch)+"_"+name;}
void RememberProofMessages(LawnApp* a)
{for(const auto& line:a->mNetManager->mChatLines)if(line.mText.starts_with("S264_"))s.proofMessages.emplace(line.mSlot,line.mText);}
bool Has(LawnApp* a,int slot,const std::string& text)
{RememberProofMessages(a);return s.proofMessages.contains({slot,text});}
bool Send(LawnApp* a,const std::string& text)
{if(Has(a,Slot(a),text))return true;if(s.chat&&GetTickCount()-s.chat<800)return false;s.chat=GetTickCount();a->mNetManager->SendChat(text);return Has(a,Slot(a),text);}
bool Barrier(LawnApp* a,const char* name){const auto tag=Tag(name);Send(a,tag);return Has(a,0,tag)&&Has(a,1,tag);}
bool Click(LawnApp* a,float x,float y)
{
    SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=x;m.motion.y=y;
    SDL_Event d{};d.type=SDL_EVENT_MOUSE_BUTTON_DOWN;d.button.windowID=m.motion.windowID;d.button.button=SDL_BUTTON_LEFT;d.button.clicks=1;d.button.down=true;d.button.x=x;d.button.y=y;
    SDL_Event u=d;u.type=SDL_EVENT_MOUSE_BUTTON_UP;u.button.down=false;
    return Require(a,SDL_PushEvent(&m)&&SDL_PushEvent(&d)&&SDL_PushEvent(&u),"Shooter40 owned SDL click failed");
}
bool BoardClick(LawnApp* a,float x,float y)
{
    const float absoluteX=x+a->mBoard->mX+a->mDDInterface->mWideScreenOffsetX;
    const float absoluteY=y+a->mBoard->mY+a->mDDInterface->mWideScreenOffsetY;
    NetTrace("SMOKE_NEXT3_BOARD_CLICK role=%s group=%d local=%.9g,%.9g window=%.9g,%.9g",Role(a),s.group,x,y,absoluteX,absoluteY);
    return Click(a,absoluteX,absoluteY);
}
bool Key(LawnApp* a)
{SDL_Event d{};d.type=SDL_EVENT_KEY_DOWN;d.key.windowID=SDL_GetWindowID(a->mSDLWindow);d.key.key=SDLK_ESCAPE;d.key.down=true;SDL_Event u=d;u.type=SDL_EVENT_KEY_UP;u.key.down=false;return Require(a,SDL_PushEvent(&d)&&SDL_PushEvent(&u),"Shooter40 owned SDL Escape failed");}
bool Choice(LawnApp* a,SeedChooserScreen* c,int index)
{
    int x=0,y=0;c->GetSeedPositionInChooser(index,x,y);const float cy=float(y+35-int(c->mScrollbar->mScrollValue));
    if(cy<158||cy>493)
    {
        if(s.wheel&&GetTickCount()-s.wheel<250)return false;s.wheel=GetTickCount();
        SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=float(c->mX+300);m.motion.y=float(c->mY+300);
        SDL_Event w{};w.type=SDL_EVENT_MOUSE_WHEEL;w.wheel.windowID=m.motion.windowID;w.wheel.y=cy<158?1.f:-1.f;
        Require(a,SDL_PushEvent(&m)&&SDL_PushEvent(&w),"Shooter40 owned SDL chooser scroll failed");return false;
    }
    return std::abs(c->mScrollAmount)<=.05f&&Click(a,float(c->mX+x+25),float(c->mY)+cy);
}
bool Capture(LawnApp* a,const char* suffix)
{
    const auto name="fusion_shooter40_"+std::to_string(s.group)+"_"+suffix;
    if(s.frames.contains(name))return true;
    if(!s.draws.contains(name)){s.draws[name]=a->mDrawCount;return false;}
    if((Source41()||Next3())? !a->CoopSmokeEnsureFreshFrameAfterDraw(s.draws[name]+2):a->mDrawCount-s.draws[name]<2)return false;
    if(!Require(a,a->CoopSmokeCaptureFrame(name.c_str()),"Shooter40 actual native renderer capture failed"))return false;
    s.frames.insert(name);NetTrace("SMOKE_SHOOTER40_RENDER role=%s group=%d epoch=%u frame=%s freshDraws=%d",Role(a),s.group,s.epoch,name.c_str(),a->mDrawCount-s.draws[name]);return true;
}
Plant* Actor(Board* b,int index)
{
    Plant* p=nullptr;while(b->mPlants.IterateNext(p))
    {
        const auto* d=GetNativePlantData(p);
        if(!p->mDead&&p->mIsOnBoard&&d&&d->kind==Kind(index)&&p->mPlantCol==Column(index)&&p->mRow==Row(index))return p;
    }
    return nullptr;
}
Zombie* Target(Board* b,uint16_t id)
{Zombie* z=nullptr;while(b->mZombies.IterateNext(z))if(!z->mDead&&z->mNetId==id)return z;return nullptr;}
bool SpawnTarget(LawnApp* a,int row,float center,int health)
{
    auto* b=a->mBoard;auto* z=b->AddZombieInRow(ZOMBIE_NORMAL,row,0);
    if(!Require(a,z&&z->mNetId,"Shooter40 native normal target factory failed"))return false;
    z->mBodyHealth=z->mBodyMaxHealth=health;z->mHelmHealth=z->mHelmMaxHealth=z->mShieldHealth=z->mShieldMaxHealth=0;
    z->mPosY=z->GetPosYBasedOnRow(row);z->mY=int(z->mPosY);const auto r=z->GetZombieRect();
    z->mPosX+=center-(r.mX+r.mWidth*.5f);z->mX=int(z->mPosX);z->mVelX=0;z->ApplyAnimRate(0);
    s.targets.push_back(z->mNetId);
    NetTrace("SMOKE_SHOOTER40_TARGET_SETUP group=%d epoch=%u index=%zu id=%u row=%d hp=%d x=%.6g y=%.6g initialOnly=1 nativeNormalControl=1",s.group,s.epoch,s.targets.size()-1,z->mNetId,row,health,z->mPosX,z->mPosY);
    return true;
}

bool Torch41(uint16_t kind)
{return kind==18||kind==1052||kind==1053||kind==1055||kind==1182||kind==902;}
bool PlantBirth41(LawnApp* a,uint16_t kind,int col,int row,uint8_t owner)
{
    NativePlantData input;input.kind=kind;input.owner=owner;
    auto* p=a->mBoard->AddPlant(col,row,GetNativeSeedForPlant(kind),SEED_NONE,&input);
    const auto* d=GetNativePlantData(p);const auto* def=FusionFindPlant(kind);
    if(!Require(a,p&&d&&def&&p->mNetId&&d->instanceToken&&p->mPlantHealth==def->maxHealth&&p->mPlantMaxHealth==def->maxHealth,
        "Source41 genuine typed plant factory/stat binding failed"))return false;
    NetTrace("SMOKE_SOURCE41_BIRTH_PLANT group=%d epoch=%u kind=%u id=%u token=%u owner=%u col=%d row=%d hp=%d fixtureFree=1 paidAcquisition=NotExecuted postBirthWrites=0",s.group,s.epoch,kind,p->mNetId,d->instanceToken,d->owner,col,row,p->mPlantHealth);
    return true;
}
bool SpawnTarget41(LawnApp* a,int row)
{
    auto* b=a->mBoard;
    if(!Require(a,s.births41[row]<48,"Source41 bounded natural target replacement exhausted"))return false;
    NativeSourceZombieSpawnRequest request;request.kind=s.group==3&&(row==2||row==3)?11:0;
    request.row=row;request.fromWave=0;request.positioned=true;
    int right=2;for(int i=0;i<Count();++i)if(Row(i)==row)right=(std::max)(right,Column(i));
    request.shadowX=s.group>=4?float(b->GetCellCenterX(7,row)):float(b->GetCellCenterX(right,row)+180);
    auto* z=SpawnNativeSourceZombie(b,request);const auto* d=GetNativeSourceZombieData(z);
    if(!Require(a,z&&d&&z->mNetId&&d->instanceToken,"Source41 genuine typed target factory failed"))return false;
    s.target41[row]={z->mNetId,d->instanceToken};s.initialHP41[row]=z->mBodyHealth+z->mHelmHealth+z->mShieldHealth;++s.births41[row];
    NetTrace("SMOKE_SOURCE41_BIRTH_TARGET group=%d epoch=%u kind=%u id=%u token=%u row=%d hp=%d armor=%d shadowX=%.9g ordinal=%d HPWrites=0 speedWrites=0 clockWrites=0 RNGWrites=0",s.group,s.epoch,d->kind,z->mNetId,d->instanceToken,row,z->mBodyHealth,z->mHelmHealth+z->mShieldHealth,request.shadowX,s.births41[row]);return true;
}
bool Draw41(LawnApp* a,Plant* p,int index)
{
    auto& o=s.source41[index];if(o.drawn)return true;
    std::string error;if(!Require(a,NativePlantVisualStateSupported(p,&error),error.c_str()))return false;
    Sexy::MemoryImage image(a);image.Create(256,256);image.Clear();Sexy::Graphics graphics(&image);
    graphics.mTransX=72;graphics.mTransY=96;
    if(!Require(a,DrawNativeFusionPlant(&graphics,p),"Source41 actual native model Draw refused"))return false;
    auto* pixels=image.GetBits();if(!Require(a,pixels!=nullptr,"Source41 native draw pixels unavailable"))return false;
    int alpha=0;std::set<uint32_t> colors;
    for(int i=0;i<256*256;++i)if(pixels[i]&0xff000000){++alpha;colors.insert(pixels[i]);}
    if(!Require(a,alpha>=32&&colors.size()>=8,"Source41 actual native model Draw blank"))return false;
    o.drawn=true;NetTrace("SMOKE_SOURCE41_DRAW role=%s group=%d epoch=%u kind=%u id=%u token=%u alphaPixels=%d colors=%zu actualNativeDraw=1 boardFrameReview=Pending",Role(a),s.group,s.epoch,Kind(index),p->mNetId,s.actors[index].token,alpha,colors.size());return true;
}
std::string State41(LawnApp* a,bool shared=false)
{
    LawnNet::NetBuffer out;auto* b=a->mBoard;
    if(!shared)out.WriteI32(b->mMainCounter);
    for(int i=0;i<Count();++i){auto* p=Actor(b,i);const auto* d=GetNativePlantData(p);if(!p||!d)return {};
        out.WriteU16(p->mNetId);out.WriteU32(d->instanceToken);out.WriteU16(d->kind);out.WriteU8(d->owner);
        out.WriteI32(p->mPlantHealth);
        if(!shared){out.WriteI32(p->mLaunchCounter);out.WriteI32(p->mShootingCounter);if(Next3())out.WriteI32(p->mStateCountdown);}
        out.WriteF32(d->idleSeconds);out.WriteF32(d->shootSeconds);out.WriteF32(d->animationSpeed);
        out.WriteU32(d->batchShotCount);out.WriteI32(d->productionTicks);}
    std::vector<Projectile*> shots;Projectile* q=nullptr;while(b->IterateProjectiles(q))if(!q->mDead&&GetNativeProjectileData(q))shots.push_back(q);
    std::sort(shots.begin(),shots.end(),[](const Projectile* x,const Projectile* y){return x->mNetId<y->mNetId;});
    for(auto* shot:shots){const auto* d=GetNativeProjectileData(shot);out.WriteU16(shot->mNetId);out.WriteU16(d->kind);out.WriteI32(d->damage);
        if(!shared){out.WriteI32(shot->mProjectileAge);if(Next3()){out.WriteF32(shot->mPosX);out.WriteF32(shot->mPosY);out.WriteF32(shot->mVelX);out.WriteF32(shot->mVelY);}}
        out.WriteU16(d->lastTorchId);out.WriteU32(d->lastTorchToken);}
    char hash[32];sprintf_s(hash,"STATE41_%08x",LawnNet::NetFnv1a32(out.Data(),out.Size()));return hash;
}
bool PauseProof41(LawnApp* a)
{
    if(!s.pauseAt41){s.pauseAt41=GetTickCount();s.pauseTick41=a->mBoard->mMainCounter;s.pauseState41=State41(a);s.pauseShared41.clear();return false;}
    if(GetTickCount()-s.pauseAt41<350)return false;
    if(!Require(a,a->mBoard->mPaused&&a->mBoard->mMainCounter==s.pauseTick41&&!s.pauseState41.empty()&&State41(a)==s.pauseState41,
        "Source41 pause changed authoritative actor counters"))return false;
    // Board, raw attack and ordinary projectile-age counters are local. Check that each
    // peer freezes them locally; compare only actual replicated actor fields.
    const auto hash=State41(a,true);
    if(s.pauseShared41.empty())
    {
        s.pauseShared41=hash;
        NetTrace("SMOKE_SOURCE41_PAUSE_WITNESS role=%s group=%d epoch=%u localTick=%d sharedHash=%s frozenLocalCounters=1",Role(a),s.group,s.epoch,s.pauseTick41,hash.c_str());
    }
    Send(a,Tag(hash.c_str()));
    return Has(a,0,Tag(hash.c_str()))&&Has(a,1,Tag(hash.c_str()));
}
// NEXT3 uses free native prerequisite factories, then real paid incoming SDL input.
bool DrawProjectileNext3(LawnApp* a,Projectile* p)
{
    const auto* d=GetNativeProjectileData(p);if(s.projectileDrawn41.contains(d->kind))return true;
    Sexy::MemoryImage image(a);image.Create(256,256);image.Clear();Sexy::Graphics g(&image);g.mTransX=g.mTransY=96;
    if(!Require(a,DrawNativeFusionProjectile(&g,p),"NEXT3 projectile source Draw refused"))return false;
    auto* pixels=image.GetBits();int alpha=0;if(pixels)for(int n=0;n<256*256;++n)alpha+=bool(pixels[n]&0xff000000);
    if(!Require(a,alpha>=8,"NEXT3 projectile source Draw blank"))return false;
    s.projectileDrawn41.insert(d->kind);NetTrace("SMOKE_NEXT3_DRAW role=%s group=%d payload=%u alpha=%d actualNativeDraw=1",Role(a),s.group,d->kind,alpha);return true;
}
SeedPacket* Next3Card(Board* b)
{for(int i=0;i<b->mSeedBank->mNumPackets;++i){auto* p=&b->mSeedBank->mSeedPackets[i];const auto* d=GetNativePacketData(p);if(d&&d->owner==s.group%2&&d->kind==recipesNext3[s.group].incoming&&!d->isExtra)return p;}return nullptr;}
void TraceNext3Setup(LawnApp* a)
{
    auto* b=a->mBoard;auto* card=Next3Card(b);const auto* cursor=b->mCursorObject;
    NetTrace("SMOKE_NEXT3_SETUP_GATE role=%s group=%d packets=%d card=%u picked=%d held=%d baseBorn=%d placed=%d acquired=%d budget=%d,%d sun=%d initialSun=%d cursor=%d cursorIndex=%d",Role(a),s.group,b->mSeedBank->mNumPackets,card?card->mNetId:0,s.picked3?1:0,s.held3?1:0,s.baseBorn3?1:0,s.placed3?1:0,s.acquired3?1:0,Has(a,0,Tag("NEXT3_BUDGET"))?1:0,Has(a,1,Tag("NEXT3_BUDGET"))?1:0,b->mSunMoney,s.sun3,cursor?int(cursor->mCursorType):-1,cursor?cursor->mSeedBankIndex:-1);
    if(card)NetTrace("SMOKE_NEXT3_CARD_GATE role=%s group=%d index=%d id=%u active=%d refreshing=%d counter=%d refresh=%d x=%d y=%d offset=%d",Role(a),s.group,card->mIndex,card->mNetId,card->mActive?1:0,card->mRefreshing?1:0,card->mRefreshCounter,card->mRefreshTime,card->mX,card->mY,card->mOffsetX);
}
Plant* Next3Base(Board* b)
{Plant* p=nullptr;while(b->mPlants.IterateNext(p)){const auto* d=GetNativePlantData(p);if(!p->mDead&&d&&d->kind==recipesNext3[s.group].base&&p->mPlantCol==0&&p->mRow==2)return p;}return nullptr;}
bool Next3Spawn(LawnApp* a,bool farTarget)
{
    auto* b=a->mBoard;if(!Require(a,s.births41[2]<24,"NEXT3 bounded natural target replacement exhausted"))return false;
    NativeSourceZombieSpawnRequest r;r.kind=0;r.row=2;r.fromWave=0;r.positioned=true;
    r.shadowX=float(b->GetCellCenterX(farTarget?9:5,2)+(farTarget?180:20));
    auto* z=SpawnNativeSourceZombie(b,r);const auto* d=GetNativeSourceZombieData(z);
    if(!Require(a,z&&d&&z->mNetId&&d->instanceToken,"NEXT3 typed target factory failed"))return false;
    s.target41[2]={z->mNetId,d->instanceToken};++s.births41[2];
    NetTrace("SMOKE_NEXT3_TARGET group=%d id=%u token=%u far=%d shadowX=%.9g HP=%d fixturePositionOnly=1 HPWrites=0 speedWrites=0",s.group,z->mNetId,d->instanceToken,farTarget?1:0,r.shadowX,z->mBodyHealth);return true;
}
bool SetupNext3(LawnApp* a)
{
    auto* b=a->mBoard;const auto& recipe=recipesNext3[s.group];const int buyer=s.group%2;
    if(a->NetIsHost()&&!s.preflight3)
    {
        if(!Require(a,!b->mPaused&&!b->mPlants.mSize&&!b->mZombies.mSize,"NEXT3 requires fresh empty validation world"))return false;
        if(!Require(a,ConfigureNativeFusionBackground(b,BACKGROUND_1_DAY),"NEXT3 terrain setup refused"))return false;
        const std::vector<uint16_t> models={recipe.base,recipe.result,1027,16};constexpr uint16_t shots[]={175,227,39};std::string error;
        if(!EnsureNativeVisuals(b,models,shots,&error)||!EnsureNativeSourceEffect269(b,44,&error)||!EnsureNativeSourceEffect269(b,116,&error))return Require(a,false,error.c_str());
        if(!Require(a,FusionUsesSource41Plant(recipe.result)&&FindFusionRecipe(recipe.base,recipe.incoming)&&FindFusionRecipe(recipe.base,recipe.incoming)->result==recipe.result,"NEXT3 active recipe/data closure missing"))return false;
        s.preflight3=true;NetTrace("SMOKE_NEXT3_PREFLIGHT group=%d result=%u closureReady=1",s.group,recipe.result);
    }
    if(!s.acquired3)
    {
        auto* card=Next3Card(b);const auto* pd=GetNativePacketData(card);const auto* def=FusionFindPlant(recipe.incoming);const auto* child=FusionFindPlant(recipe.result);
        if(!card||!pd||!def||!child)return false;
        if(!s.packet3){s.packet3=card->mNetId;s.sun3=b->mSunMoney;}
        const int price=def->sunCost,cd=int(std::lround(def->rechargeSeconds*100));
        if(!Require(a,s.packet3==card->mNetId&&pd->price==price&&pd->rechargeSeconds==def->rechargeSeconds&&s.sun3>=price,"NEXT3 selected card price/CD/budget mismatch"))return false;
        if(!Barrier(a,"NEXT3_BUDGET"))return false;
        if(Slot(a)==buyer&&!s.picked3)
        {if(!card->mActive||card->mRefreshing)return false;s.pickSample3=Samples(a);auto* bank=b->mSeedBank;s.picked3=BoardClick(a,float(bank->mX+card->mX+card->mOffsetX+25),float(bank->mY+card->mY+35));return false;}
        if(Slot(a)==buyer&&!s.held3)
        {
            const auto* c=b->mCursorObject;const bool held=c&&c->mCursorType==CURSOR_TYPE_PLANT_FROM_BANK&&c->mSeedBankIndex>=0&&c->mSeedBankIndex<b->mSeedBank->mNumPackets&&b->mSeedBank->mSeedPackets[c->mSeedBankIndex].mNetId==card->mNetId;
            if(!held||(a->NetIsClient()&&Samples(a)<=s.pickSample3))return false;
            if(!Require(a,b->mSunMoney==s.sun3,"NEXT3 pickup charged before placement"))return false;
            s.held3=true;NetTrace("SMOKE_NEXT3_HELD role=%s group=%d packet=%u incoming=%u authoritativeEcho=1",Role(a),s.group,card->mNetId,recipe.incoming);
        }
        if(Slot(a)==buyer&&s.held3)Send(a,Tag("HELD_NEXT3"));
        if(!Has(a,buyer,Tag("HELD_NEXT3")))return false;
        // Instant Jalapeno prerequisites are born only AFTER the actual held echo.
        if(a->NetIsHost()&&!s.baseBorn3){if(!PlantBirth41(a,recipe.base,0,2,uint8_t(buyer)))return false;s.baseBorn3=true;}
        if(!s.base3.id)
        {
            auto* parent=Next3Base(b);const auto* d=GetNativePlantData(parent);
            if(parent&&d){s.base3={parent->mNetId,d->instanceToken};s.baseSeenAt3=GetTickCount();}
            // The observer may receive the resulting child after the brief
            // prerequisite generation already retired. Host and buyer must
            // witness that generation; both peers validate the replicated child.
            else if(a->NetIsHost()||Slot(a)==buyer)return false;
        }
        if(Slot(a)==buyer&&!s.placed3){s.placed3=BoardClick(a,float(b->GetCellCenterX(0,2)),float(b->GridToPixelY(0,2)+50));return false;}
        auto* actor=Actor(b,0);const auto* d=GetNativePlantData(actor);
        if(!actor||!d){if(s.baseSeenAt3&&GetTickCount()-s.baseSeenAt3>4000)Require(a,false,"NEXT3 paid placement missing after held echo/prerequisite birth");return false;}
        if(!Require(a,d->owner==buyer&&d->packetId==card->mNetId&&d->firstParent==recipe.base&&d->secondParent==recipe.incoming&&d->instanceToken&&actor->mNetId!=s.base3.id&&d->instanceToken!=s.base3.token&&!Next3Base(b)&&actor->mPlantHealth==child->maxHealth&&actor->mPlantMaxHealth==child->maxHealth&&b->mSunMoney==s.sun3-price&&card->mRefreshing&&!card->mActive&&card->mRefreshTime==cd,"NEXT3 actual paid child lineage/owner/packet/HP/cost/CD differs"))return false;
        s.actors[0]={actor->mNetId,d->instanceToken};s.acquired3=true;
        NetTrace("SMOKE_NEXT3_ACQUIRE role=%s group=%d epoch=%u base=%u incoming=%u result=%u id=%u token=%u owner=%u packet=%u cost=%d sunBefore=%d sunAfter=%d cooldown=%d nativeSDL=1 heldEcho=1 freePrerequisite=1 paidIncoming=1",Role(a),s.group,s.epoch,recipe.base,recipe.incoming,recipe.result,actor->mNetId,d->instanceToken,d->owner,d->packetId,price,s.sun3,b->mSunMoney,cd);
    }
    if(!Barrier(a,"ACQUIRED_NEXT3"))return false;
    if(a->NetIsHost()&&!s.combatBorn3)
    {
        if(!PlantBirth41(a,1027,4,2,LawnNet::NET_SHARED_OWNER)||!Next3Spawn(a,recipe.result==1412))return false;
        s.combatBorn3=true;s.pauseRequested=Key(a);
    }
    if(!b->mPaused)return false;
    if(recipe.result==1412&&!s.far3.id)
    {
        Zombie* farTarget=nullptr;Zombie* z=nullptr;
        while(b->IterateZombies(z))if(const auto* d=GetNativeSourceZombieData(z);d&&d->kind==0&&z->mRow==2&&!z->mDead&&!z->IsDeadOrDying())
        {if(!Require(a,!farTarget,"NEXT3 initial far target ambiguous"))return false;farTarget=z;}
        const auto* d=GetNativeSourceZombieData(farTarget);if(!farTarget||!d||!farTarget->mNetId||!d->instanceToken)return false;
        s.far3={farTarget->mNetId,d->instanceToken};
        NetTrace("SMOKE_NEXT3_FAR role=%s group=%d epoch=%u id=%u token=%u hp=%d max=%d paused=1 beforeCapture=1",Role(a),s.group,s.epoch,s.far3.id,s.far3.token,farTarget->mBodyHealth,farTarget->mBodyMaxHealth);
    }
    auto* actor=Actor(b,0);if(!actor||!Draw41(a,actor,0))return false;s.setup=true;return true;
}
bool ObserveNext3(LawnApp* a)
{
    auto* b=a->mBoard;auto* actor=Actor(b,0);const auto* plant=GetNativePlantData(actor);if(!Require(a,actor&&plant&&actor->mNetId==s.actors[0].id&&plant->instanceToken==s.actors[0].token,"NEXT3 paid actor lost"))return false;
    const uint16_t payload=Kind(0)==1412?227:175;bool flight=false;
    Projectile* p=nullptr;while(b->IterateProjectiles(p))
    {
        const auto* d=GetNativeProjectileData(p);if(p->mDead||!d||(d->kind!=payload&&d->kind!=39))continue;
        if(!DrawProjectileNext3(a,p))return false;
        if(d->kind==payload)
        {
            s.payload3=true;flight=true;if(a->NetIsClient())s.ghost3|=p->mNetGhost;
            const auto [previous,fresh]=s.positions3.emplace(p->mNetId,std::pair{p->mPosX,p->mPosY});
            if(!fresh){if(std::hypot(previous->second.first-p->mPosX,previous->second.second-p->mPosY)>.01f)s.trajectory3=true;previous->second={p->mPosX,p->mPosY};}
            if(payload==227&&!s.firstParent3){s.firstParent3=p->mNetId;s.firstParentAt3=b->mMainCounter;}
        }
        else s.children3.insert(p->mNetId);
    }
    Zombie* z=nullptr;while(b->IterateZombies(z))if(GetNativeSourceZombieData(z))
    {
        if(payload==227)
        {
            const auto* d=GetNativeSourceZombieData(z);
            if(!z->mDead&&d->kind==0&&z->mRow==2&&(z->mNetId!=s.far3.id||d->instanceToken!=s.far3.token))
            {
                if(!s.near3.id)s.near3={z->mNetId,d->instanceToken};
                // The setup clear and every later replacement are different
                // generations. Only this actual first near generation counts.
                if(z->mNetId==s.near3.id&&d->instanceToken==s.near3.token&&!s.hurt41[2]&&
                    z->mBodyHealth>0&&z->mBodyHealth<z->mBodyMaxHealth&&!z->IsDeadOrDying())
                {
                    s.hurt41[2]=true;
                    NetTrace("SMOKE_NEXT3_DAMAGE_TARGET role=%s group=%d epoch=%u id=%u token=%u hp=%d max=%d",Role(a),s.group,s.epoch,s.near3.id,s.near3.token,z->mBodyHealth,z->mBodyMaxHealth);
                }
            }
        }
        else if(z->mBodyHealth<z->mBodyMaxHealth||z->IsDeadOrDying())s.hurt41[2]=true;
        if(const auto* action=GetNativeZombieActionData(z);action&&action->jalaedOnDeath)s.jala3=true;
    }
    if(a->NetIsHost()&&!b->mPaused)
    {
        // A real Jalapeno removes the acquisition target after the first shot.
        // That genuine parent can finish all five bursts without a collision;
        // a fresh combat target is born after the complete emission interval.
        if(payload==227&&s.firstParent3&&!s.clearBorn3){if(!PlantBirth41(a,16,8,2,LawnNet::NET_SHARED_OWNER))return false;s.clearBorn3=true;}
        if(payload==227&&s.firstParent3&&!s.nearBorn3&&b->mMainCounter-s.firstParentAt3>=260){if(!Next3Spawn(a,false))return false;s.nearBorn3=true;}
        auto* target=Target(b,s.target41[2].id);if((!target||target->IsDeadOrDying())&&(payload==175||s.nearBorn3))if(!Next3Spawn(a,false))return false;
    }
    if(flight&&!Capture(a,"flight"))return false;return true;
}
bool CompleteNext3(LawnApp* a,bool log,bool diagnostic=false)
{
    const bool star=Kind(0)==1412;
    const bool host=a->NetIsHost();const bool combat=star?(s.hurt41[2]&&(host?s.nearBorn3&&s.children3.size()>=25:!s.children3.empty())):(s.hurt41[2]&&s.jala3);
    const bool done=s.acquired3&&s.payload3&&s.trajectory3&&combat&&(host||s.ghost3)&&a->mBoard->mMainCounter-s.baselineTick>=500;
    if(log&&(done||diagnostic))NetTrace("SMOKE_NEXT3_OUTCOME role=%s group=%d epoch=%u kind=%u id=%u token=%u acquired=%d payload=%d trajectory=%d ghost=%d damage=%d jalaPostTick=%d observedChildren=%zu outcome=%s beforeDamageOrder=ProbeOnly exact25Births=HostProbeOnly rawPeerClockComparison=0",Role(a),s.group,s.epoch,Kind(0),s.actors[0].id,s.actors[0].token,s.acquired3?1:0,s.payload3?1:0,s.trajectory3?1:0,s.ghost3?1:0,s.hurt41[2]?1:0,s.jala3?1:0,s.children3.size(),done?"pass":"pending");return done;
}

bool Setup41(LawnApp* a)
{
    auto* b=a->mBoard;
    if(a->NetIsHost()&&!s.setup)
    {
        if(!Require(a,!b->mPaused&&!b->mPlants.mSize&&!b->mZombies.mSize,"Source41 fixture requires genuine fresh empty world"))return false;
        const uint8_t background=s.group==3?BACKGROUND_4_FOG:s.group>=4?BACKGROUND_1_DAY:BACKGROUND_2_NIGHT;
        if(!Require(a,ConfigureNativeFusionBackground(b,background),"Source41 terrain admission failed"))return false;
        std::vector<uint16_t> models;for(const auto& v:groups41[s.group])
        {if(!Require(a,FusionUsesSource41Plant(v.kind),"Source41 requested actor outside active cohort"))return false;models.push_back(v.kind);}
        models.push_back(1027);if(s.group==3)models.push_back(12);
        constexpr uint16_t bullets[]={0,1,8,9,10,11,13,14,15,18,21,22,24,25,26,27,97,105,108,109};
        std::string error;
        if(!EnsureNativeVisuals(b,models,bullets,&error)){Require(a,false,error.c_str());return false;}
        for(uint16_t effect:{19,21,30})if(!EnsureNativeSourceEffect269(b,effect,&error)){Require(a,false,error.c_str());return false;}
        NetTrace("SMOKE_SOURCE41_PREFLIGHT group=%d models=%zu bullets=20 effects=19,21,30 closureReady=1 factoryOnly=1 economy=NotExecuted campaign=NotExecuted",s.group,models.size());
        if(s.group==3&&!PlantBirth41(a,12,2,3,LawnNet::NET_SHARED_OWNER))return false;
        for(int i=0;i<Count();++i)if(!PlantBirth41(a,Kind(i),Column(i),Row(i),uint8_t(i%2)))return false;
        for(int row=0;row<GetNativeFusionRowCount(b);++row)
        {
            int right=2;for(int i=0;i<Count();++i)if(Row(i)==row)right=(std::max)(right,Column(i));
            const int defenseCol=right+2;
            if(s.group==3&&(row==2||row==3)&&!PlantBirth41(a,12,defenseCol,row,LawnNet::NET_SHARED_OWNER))return false;
            if(!PlantBirth41(a,1027,defenseCol,row,LawnNet::NET_SHARED_OWNER)||!SpawnTarget41(a,row))return false;
        }
        s.setup=true;s.pauseRequested=Key(a);
    }
    if(!b->mPaused)return false;
    for(int i=0;i<Count();++i)
    {
        auto* p=Actor(b,i);const auto* d=GetNativePlantData(p);if(!p||!d||!p->mNetId||!d->instanceToken)return false;
        if(!s.actors[i].id){s.actors[i]={p->mNetId,d->instanceToken};
            NetTrace("SMOKE_SOURCE41_BIND role=%s group=%d epoch=%u kind=%u id=%u token=%u owner=%u col=%d row=%d hp=%d ghost=%d",Role(a),s.group,s.epoch,d->kind,p->mNetId,d->instanceToken,d->owner,p->mPlantCol,p->mRow,p->mPlantHealth,p->mNetGhost);}
        if(!Draw41(a,p,i))return false;
    }
    s.setup=true;return true;
}
bool Observe41(LawnApp* a)
{
    auto* b=a->mBoard;
    Zombie* damaged=nullptr;while(b->IterateZombies(damaged))if(const auto* typed=GetNativeSourceZombieData(damaged);typed&&damaged->mRow>=0&&damaged->mRow<6)
        if(damaged->mBodyHealth<damaged->mBodyMaxHealth||damaged->mHelmHealth<damaged->mHelmMaxHealth||damaged->mShieldHealth<damaged->mShieldMaxHealth||damaged->IsDeadOrDying())s.hurt41[damaged->mRow]=true;
    for(int row=0;row<GetNativeFusionRowCount(b);++row)
    {
        if(a->NetIsHost())
        {
            auto* z=Target(b,s.target41[row].id);const auto* d=GetNativeSourceZombieData(z);
            const bool same=z&&d&&d->instanceToken==s.target41[row].token;
            if(same&&z->mBodyHealth+z->mHelmHealth+z->mShieldHealth<s.initialHP41[row])s.hurt41[row]=true;
            if(!same||z->IsDeadOrDying()||z->mMindControlled){s.hurt41[row]=true;if(!b->mPaused&&!SpawnTarget41(a,row))return false;}
        }
    }
    for(int i=0;i<Count();++i)
    {
        auto* p=Actor(b,i);const auto* d=GetNativePlantData(p);auto& o=s.source41[i];
        if(!Require(a,p&&d&&p->mNetId==s.actors[i].id&&d->instanceToken==s.actors[i].token&&!p->mDead&&!p->mIsAsleep,"Source41 live actor identity/awake state lost"))return false;
        o.modMask|=uint8_t(1U<<(d->batchShotCount%3));
        if(!Torch41(d->kind))
        {
            const auto* profile=FindFusionSource41ShooterTimingProfile(d->kind,d->kind==1025&&p->mState==STATE_KERNELPULT_BUTTER?"shoot1":"shoot");
            if(!Require(a,profile!=nullptr,"Source41 actual profile missing"))return false;
            if(d->shootSeconds>=0)
            {
                if(o.previousPhase<0||d->shootSeconds+.005f<o.previousPhase)
                {
                    const int delta=o.lastStart<0?0:b->mMainCounter-o.lastStart;
                    const double ticks=profile->attackIntervalSeconds*100.;
                    if(delta>=ticks*.95-15&&delta<=ticks*1.05+15)++o.periodMatches;
                    o.lastStart=b->mMainCounter;++o.starts;o.phase=true;
                    NetTrace("SMOKE_SOURCE41_CYCLE role=%s group=%d epoch=%u kind=%u id=%u tick=%d delta=%d sourceInterval=%.9g sequence=%u observedStarts=%d timingWindowMatches=%d",Role(a),s.group,s.epoch,d->kind,p->mNetId,b->mMainCounter,delta,profile->attackIntervalSeconds,d->batchShotCount,o.starts,o.periodMatches);
                }
                const double scale=profile->stateSpeed*(profile->speedParameterActive?d->animationSpeed:1.);
                for(double event:profile->eventClipSeconds)if(o.previousPhase<event/scale&&d->shootSeconds>=event/scale)++o.events;
            }
            o.previousPhase=d->shootSeconds;
        }
    }
    Projectile* q=nullptr;bool flight=false;
    while(b->IterateProjectiles(q))if(!q->mDead)if(const auto* d=GetNativeProjectileData(q))
    {
        flight=true;
        const auto [previousY,newPosition]=s.projectileY41.emplace(q->mNetId,q->mPosY);
        const bool movedY=!newPosition&&std::abs(previousY->second-q->mPosY)>.001f;
        previousY->second=q->mPosY;
        if(s.projectiles.insert(q->mNetId).second)NetTrace("SMOKE_SOURCE41_PROJECTILE role=%s group=%d epoch=%u id=%u payload=%u way=%u damage=%d sun=%d fire=%u torch=%u torchToken=%u row=%d age=%d x=%.9g y=%.9g vx=%.9g vy=%.9g rotation=%.9g rotationSpeed=%.9g naturalEmission=1",Role(a),s.group,s.epoch,q->mNetId,d->kind,d->specialType,d->damage,d->sunOnHit,d->fireState,d->lastTorchId,d->lastTorchToken,q->mRow,q->mProjectileAge,q->mPosX,q->mPosY,q->mVelX,q->mVelY,q->mRotation,q->mRotationSpeed);
        if(d->kind==8&&d->damage==30&&d->sunOnHit==5)s.sunPayload41=true;
        if((d->kind==105||d->kind==108||d->kind==109)&&!s.projectileDrawn41.contains(d->kind))
        {
            Sexy::MemoryImage image(a);image.Create(256,256);image.Clear();Sexy::Graphics graphics(&image);graphics.mTransX=96;graphics.mTransY=96;
            if(!Require(a,DrawNativeFusionProjectile(&graphics,q),"Source41 actual converted projectile Draw refused"))return false;
            auto* pixels=image.GetBits();int count=0;if(pixels)for(int n=0;n<256*256;++n)if(pixels[n]&0xff000000)++count;
            if(!Require(a,pixels&&count>=8,"Source41 actual converted projectile Draw blank"))return false;
            if((d->kind==105||d->kind==109)&&!Require(a,q->mRotationSpeed>0,"Source41 converted fresh animator networked phase missing"))return false;
            s.projectileDrawn41.insert(d->kind);NetTrace("SMOKE_SOURCE41_PROJECTILE_DRAW role=%s group=%d epoch=%u id=%u payload=%u alphaPixels=%d rotation=%.9g rotationSpeed=%.9g actualNativeDraw=1",Role(a),s.group,s.epoch,q->mNetId,d->kind,count,q->mRotation,q->mRotationSpeed);
        }
        for(int i=0;i<Count();++i)
        {
            auto& o=s.source41[i];const auto* profile=FindFusionSource41ShooterTimingProfile(Kind(i));
            if(profile&&d->kind==profile->projectileKind&&(q->mRow==Row(i)||(Kind(i)==14||Kind(i)==1058)&&std::abs(q->mRow-Row(i))<=1))o.payload=true;
            if(d->lastTorchId==s.actors[i].id&&d->lastTorchToken==s.actors[i].token)
            {
                const auto torch=Kind(i);bool exact=true;
                if(torch==18)exact=d->kind==0&&d->damage==40&&d->fireState==1;
                else if(torch==1053)exact=d->kind==0&&d->damage==50&&d->fireState==2;
                else if(torch==1055)exact=d->kind==0&&d->damage==40&&d->fireState==1;
                else if(torch==1182)exact=d->kind==97&&d->damage==40&&!d->fireState;
                else if(d->kind==105)exact=d->damage==160&&d->fireState==1;
                else if(d->kind==108)exact=d->damage==320&&!d->fireState;
                else if(d->kind==109)exact=d->damage==120&&!d->fireState&&(d->sunOnHit==0||d->sunOnHit==15);
                if(!Require(a,exact,"Source41 actual Torch finite transformed tuple differs"))return false;
                o.converted.insert(d->kind);o.payload=true;o.laneMask|=uint8_t(1U<<std::clamp(q->mRow-Row(i)+1,0,2));
                if(Kind(i)==1055&&q->mMotionType==MOTION_THREEPEATER&&movedY)s.threeMotion41=true;}
            if((Kind(i)==14||Kind(i)==1058)&&d->kind==0&&q->mMotionType==MOTION_THREEPEATER)
                o.laneMask|=uint8_t(1U<<std::clamp(q->mRow-Row(i)+1,0,2));
        }
    }
    auto* holder=a->mEffectSystem?a->mEffectSystem->mParticleHolder:nullptr;TodParticleSystem* ps=nullptr;
    if(holder)while(holder->mParticleSystems.IterateNext(ps))if(!ps->mDead)
    {uint16_t source=0;if(NativeSourceEffectKind269(ps->mEffectType,source))for(int i=0;i<Count();++i)
        if((Kind(i)==7&&source==19)||(Kind(i)==1023&&source==21)||(Kind(i)==1037&&source==30)||(Kind(i)==1025&&source==19))s.source41[i].area=true;}
    Coin* coin=nullptr;while(b->IterateCoins(coin))if(!coin->mDead&&coin->mType==COIN_SMALLSUN){if(!s.sunCoin41)NetTrace("SMOKE_SOURCE41_SUN_COIN role=%s group=%d epoch=%u id=%u coinType=COIN_SMALLSUN sunPayload5=%d naturalAward=1 source25sProduction=NotExecuted",Role(a),s.group,s.epoch,coin->mNetId,s.sunPayload41);s.sunCoin41=true;}
    if(flight)Capture(a,"flight");return true;
}
bool Complete41(LawnApp* a,bool log,bool diagnostic=false)
{
    bool done=a->mBoard->mMainCounter-s.baselineTick>=900;
    for(int i=0;i<Count();++i)
    {
        const auto& o=s.source41[i];const auto kind=Kind(i);bool row=o.drawn;
        if(Torch41(kind))
        {
            row=row&&o.payload;
            if(kind==1052||kind==902)
            {const auto expected=Row(i)==2?105:Row(i)==3?(s.group==4?109:105):s.group==4?108:109;
                row=row&&o.converted.contains(uint16_t(expected));
                if(kind==902&&Row(i)==3)row=row&&o.converted.contains(108);}
            if(kind==1182)row=row&&o.converted.contains(97);
            if(kind==1055)row=row&&o.modMask==7&&o.laneMask==7&&s.threeMotion41;
        }
        else
        {
            const auto* profile=FindFusionSource41ShooterTimingProfile(kind);
            row=row&&o.phase&&o.starts>=2&&o.events>=1&&(kind==1025?(o.area||o.payload):profile->projectileKind==65535?o.area:o.payload);
            if(kind==1000)row=row&&o.modMask==7&&(s.group!=1||(s.sunPayload41&&s.sunCoin41));
            if(kind==14||kind==1058)row=row&&o.laneMask!=0;
            if(kind==1018||kind==1019||kind==1023)row=row&&o.periodMatches>=1;
        }
        done=done&&row;
        if(log)NetTrace("%s role=%s group=%d epoch=%u kind=%u id=%u token=%u drawn=%d phase=%d starts=%d phaseEventCrossings=%d timingWindowMatches=%d payload=%d areaEffect=%d modMask=%u laneMask=%u outcome=%s sourceFullParity=NotExecuted",diagnostic?"SMOKE_SOURCE41_PROGRESS":"SMOKE_SOURCE41_KIND",Role(a),s.group,s.epoch,kind,s.actors[i].id,s.actors[i].token,o.drawn,o.phase,o.starts,o.events,o.periodMatches,o.payload,o.area,o.modMask,o.laneMask,row?"pass":"pending");
    }
    for(int row=0;row<GetNativeFusionRowCount(a->mBoard);++row){done=done&&s.hurt41[row];if(log)NetTrace("SMOKE_SOURCE41_TARGET_OUTCOME role=%s group=%d epoch=%u row=%d naturalDamageOrRetirement=%d",Role(a),s.group,s.epoch,row,s.hurt41[row]);}
    if(s.group>=4)for(uint16_t kind:{105,108,109})done=done&&s.projectileDrawn41.contains(kind);
    return done;
}

bool Setup(LawnApp* a)
{
    if(Next3())return SetupNext3(a);
    if(Source41())return Setup41(a);
    auto* b=a->mBoard;
    if(a->NetIsHost()&&!s.setup)
    {
        if(!Require(a,!b->mPaused&&!b->mPlants.mSize&&!b->mZombies.mSize,"Shooter40 setup requires fresh unpaused native world"))return false;
        if (s.group==0)
        {
            constexpr uint16_t batchKinds[]={1036,1037,1038,1040,1023,1042,1043,1044,1045,1046,1171,1054,1020,1152,1107,1109,1161,1165,1167,1168,1096,1183,1191,929,1192,20,22,1091,1052,1053,1055,1059,1061,1062,1063,1064,1173,1080,1179,1182};
            std::string error;
            if(!Require(a,EnsureNativeVisuals(b,batchKinds,{},&error),error.c_str()))return false;
            NetTrace("SMOKE_SHOOTER40_PREFLIGHT models=40 projectileDependencies=all nativeLoad=1");
        }
        b->mSunCountDown=b->mZombieCountDown=b->mZombieCountDownStart=100000;
        for(int i=0;i<Count();++i)
        {
            NativePlantData typed;typed.kind=kinds[s.group][i];typed.owner=uint8_t(i%2);
            for(size_t n=0;n<GetFusionRecipeCount();++n)
            {
                const auto& recipe=GetFusionRecipes()[n];
                if(recipe.result==typed.kind){typed.firstParent=recipe.existing;typed.secondParent=recipe.used;break;}
            }
            std::string error;
            if(!Require(a,EnsureNativePlantVisuals(b,typed.kind,&error),"Shooter40 source visual admission failed"))return false;
            // Explicit initial fixture factory. Paid acquisition, recipes and
            // the three source standalone unlocks are not acceptance claims.
            auto* p=b->AddPlant(Column(i),Row(i),GetNativeSeedForPlant(typed.kind),SEED_NONE,&typed);
            const auto* d=GetNativePlantData(p);const auto* definition=FusionFindPlant(typed.kind);
            if(!Require(a,p&&d&&definition&&p->mNetId&&d->instanceToken&&d->kind==typed.kind&&p->mPlantHealth==definition->maxHealth&&p->mPlantMaxHealth==definition->maxHealth,"Shooter40 actual typed source factory bind failed"))return false;
            NetTrace("SMOKE_SHOOTER40_PLANT_SETUP group=%d epoch=%u kind=%u id=%u token=%u owner=%u parents=%u,%u row=%d column=%d hp=%d launch=%d state=%d shooting=%d factoryOnly=1 acquisitionNotClaimed=1",s.group,s.epoch,d->kind,p->mNetId,d->instanceToken,d->owner,d->firstParent,d->secondParent,p->mRow,p->mPlantCol,p->mPlantHealth,p->mLaunchCounter,p->mStateCountdown,p->mShootingCounter);
        }
        for(int row=0;row<(s.group==2?1:5);++row)
        {
            const float center=float(b->GetCellCenterX(s.group==1?6:2,row)+(s.group==1?0:125));
            if(!SpawnTarget(a,row,center,targetHP))return false;
        }
        if(s.group==0&&!SpawnTarget(a,2,float(b->GetCellCenterX(2,2)-140),targetHP))return false;
        if(s.group==2&&!SpawnTarget(a,4,float(b->GetCellCenterX(3,4)+90),270))return false;
        std::ostringstream ids;ids<<Tag("IDS");for(auto id:s.targets)ids<<' '<<id;s.ids=ids.str();s.setup=true;
        s.pauseRequested=Key(a);
    }
    if(a->NetIsHost()){Send(a,s.ids);}
    else if(!s.setup)
    {
        const auto prefix=Tag("IDS")+" ";
        for(const auto& l:a->mNetManager->mChatLines)if(l.mSlot==0&&l.mText.rfind(prefix,0)==0)
        {std::istringstream ids(l.mText.substr(prefix.size()));unsigned id=0;while(ids>>id){if(!Require(a,id>0&&id<=65535,"Shooter40 malformed target ID barrier"))return false;s.targets.push_back(uint16_t(id));}s.setup=true;break;}
    }
    if(!s.setup||!b->mPaused||s.targets.size()!=size_t(s.group==0?6:s.group==1?5:2))return false;
    for(auto id:s.targets)if(!Target(b,id))return false;
    for(int i=0;i<Count();++i)
    {
        auto* p=Actor(b,i);const auto* d=GetNativePlantData(p);if(!p||!d)return false;
        if(!s.actors[i].id)
        {
            s.actors[i]={p->mNetId,d->instanceToken};
            NetTrace("SMOKE_SHOOTER40_BOUND role=%s group=%d epoch=%u kind=%u id=%u token=%u owner=%u parents=%u,%u row=%d column=%d hp=%d ghost=%d",Role(a),s.group,s.epoch,d->kind,p->mNetId,d->instanceToken,d->owner,d->firstParent,d->secondParent,p->mRow,p->mPlantCol,p->mPlantHealth,p->mNetGhost?1:0);
        }
    }
    return true;
}
bool Observe(LawnApp* a)
{
    if(Next3())return ObserveNext3(a);
    if(Source41())return Observe41(a);
    auto* b=a->mBoard;
    for(int i=0;i<Count();++i)
    {
        auto* p=Actor(b,i);const auto* d=GetNativePlantData(p);
        if(!Require(a,p&&d&&p->mNetId==s.actors[i].id&&d->instanceToken==s.actors[i].token&&p->mPlantHealth==p->mPlantMaxHealth,"Shooter40 actor identity/health changed outside controlled combat"))return false;
        if(!s.phaseSeen[i]&&d->shootSeconds>=0)
        {s.phaseSeen[i]=true;NetTrace("SMOKE_SHOOTER40_PHASE role=%s group=%d epoch=%u kind=%u id=%u sourceSeconds=%.6g mode=%u",Role(a),s.group,s.epoch,d->kind,p->mNetId,d->shootSeconds,d->batchMode);}
        if(d->kind==1161)
        {
            if(!s.tier101&&d->batchShotCount>=101){s.tier101=true;NetTrace("SMOKE_SHOOTER40_TIER role=%s count=101 actual=%u stateRemaining=%d shootingRemaining=%d",Role(a),d->batchShotCount,p->mStateCountdown,p->mShootingCounter);}
            if(!s.tier301&&d->batchShotCount>=301){s.tier301=true;NetTrace("SMOKE_SHOOTER40_TIER role=%s count=301 actual=%u stateRemaining=%d shootingRemaining=%d",Role(a),d->batchShotCount,p->mStateCountdown,p->mShootingCounter);}
            if(s.tier301)Capture(a,"tier301");
        }
        if((d->kind==1165||d->kind==1168)&&d->batchRageTicks&&!s.rageSeen[i])
        {s.rageSeen[i]=true;NetTrace("SMOKE_SHOOTER40_RAGE role=%s kind=%u id=%u ticks=%u invulnerable=%d naturalRNG=1",Role(a),d->kind,p->mNetId,d->batchRageTicks,NativeShooterBatchInvulnerable(p)?1:0);}
        if(d->kind==1109||d->kind==1167)
        {
            if(d->batchShotCount!=s.sequence[i])
            {++s.callbacks[i];s.sequence[i]=d->batchShotCount;NetTrace("SMOKE_SHOOTER40_SNIPER role=%s kind=%u id=%u sequence=%u observedCallbacks=%d",Role(a),d->kind,p->mNetId,d->batchShotCount,s.callbacks[i]);}
        }
        if(d->kind==1191&&d->batchMode)
        {if(!s.skill)NetTrace("SMOKE_SHOOTER40_SKILL role=%s kind=1191 id=%u bag=%u naturalBag=1",Role(a),p->mNetId,d->batchBagCount);s.skill=true;}
        if(d->kind==1192&&(p->mState==STATE_CHOMPER_BITING_GOT_ONE||p->mState==STATE_CHOMPER_DIGESTING||p->mState==STATE_CHOMPER_SWALLOWING))
        {if(!s.chomp)NetTrace("SMOKE_SHOOTER40_SWALLOW role=%s kind=1192 id=%u digestRemaining=%d",Role(a),p->mNetId,p->mLaunchCounter);s.chomp=true;}
    }
    Projectile* p=nullptr;bool anyFlight=false;
    while(b->mProjectiles.IterateNext(p))
    {
        const auto* d=GetNativeProjectileData(p);if(p->mDead||!d)continue;anyFlight=true;
        if(s.projectiles.insert(p->mNetId).second)
        {s.payloads.insert(d->kind);NetTrace("SMOKE_SHOOTER40_PROJECTILE role=%s group=%d epoch=%u id=%u payload=%u way=%u damage=%d fire=%u effect=%u type=%d motion=%d x=%.6g y=%.6g",Role(a),s.group,s.epoch,p->mNetId,d->kind,d->specialType,d->damage,d->fireState,d->effectVariant,int(p->mProjectileType),int(p->mMotionType),p->mPosX,p->mPosY);}
        if(d->kind==102&&d->specialType==18)s.skillBullet=true;
    }
    if(anyFlight)Capture(a,"flight");
    Coin* coin=nullptr;while(b->mCoins.IterateNext(coin))if(!coin->mDead&&coin->mType==COIN_SMALLSUN)s.sun=true;
    if(s.group==2&&b->GetCraterAt(4,4))s.pit=true;
    return true;
}
bool Complete(LawnApp* a,bool log)
{
    if(Next3())return CompleteNext3(a,log);
    if(Source41())return Complete41(a,log);
    bool done=true;for(int i=0;i<Count();++i)done=done&&s.phaseSeen[i];
    if(s.group==0)
    {
        for(uint16_t k:{11,90,15,46,39})done=done&&s.payloads.contains(k);
    }
    else if(s.group==1)
    {
        done=done&&s.tier101&&s.tier301&&s.rageSeen[1]&&s.rageSeen[2]&&s.callbacks[3]>=6&&s.callbacks[4]>=6&&s.sun&&s.payloads.contains(95);
    }
    else done=done&&s.skill&&s.skillBullet&&s.chomp&&s.pit&&!Target(a->mBoard,s.targets[1]);
    for(size_t i=0;i<s.targets.size();++i)
    {
        if(s.group==2&&i==1)continue;
        auto* z=Target(a->mBoard,s.targets[i]);
        if(!Require(a,z&&z->mBodyMaxHealth==targetHP&&z->mHelmHealth==0&&z->mShieldHealth==0,"Shooter40 controlled normal target lost unexpectedly"))return false;
        done=done&&z->mBodyHealth<targetHP;
        if(log)NetTrace("SMOKE_SHOOTER40_TARGET_OUTCOME role=%s group=%d epoch=%u index=%zu id=%u hp=%d initial=%d damage=%d",Role(a),s.group,s.epoch,i,z->mNetId,z->mBodyHealth,targetHP,targetHP-z->mBodyHealth);
    }
    return done;
}
}

namespace LawnNet
{
bool NetSmokeUpdateFusionShooter40(LawnApp* a)
{
    const auto* enabled=std::getenv("PVZ_COOP_SMOKE_FUSION_SHOOTER40"),*native=std::getenv("PVZ_COOP_SMOKE_FUSION_NATIVE");
    if(!a||!enabled||std::strcmp(enabled,"1")||!native||std::strcmp(native,"1")||!a->CoopSmokeActive()||a->mCoopSmokeManifest.mScenario!=NETSMOKE_SCENARIO_FUSION_VALIDATION)return false;
    if(a->mCoopSmokeResultWritten)return true;if(!s.since)s.since=GetTickCount();
    if(GetTickCount()-s.since>150000){char why[120];sprintf_s(why,"Shooter40 deadline group=%d stage=%d tier301=%d rage=%d,%d skill=%d chomp=%d",s.group,s.stage,s.tier301?1:0,s.rageSeen[1]?1:0,s.rageSeen[2]?1:0,s.skill?1:0,s.chomp?1:0);a->CoopSmokeFail(why);return true;}
    if(!a->mNetManager||!a->mNetManager->IsActive())return true;a->mCoopSmokePeerReady=true;
    RememberProofMessages(a); // Rendered chat expires after8s; fixture proofs do not.
    if(s.stage==0)
    {
        if(a->NetIsHost()&&!s.configured){a->mNetManager->SetDifficulty(1);s.configured=true;}
        if(a->mNetManager->GetPlayerCount()!=2||(a->NetIsClient()&&!a->mNetManager->IsConnectedToHost()))return true;
        if(a->NetIsClient()){Advance(a,1);Send(a,"S264_BEGIN");}
        else if(Has(a,1,"S264_BEGIN")){Advance(a,1);std::string error;if(!a->StartFusionValidation(&error))a->CoopSmokeFail(error.c_str());}return true;
    }
    if(s.stage==10)
    {
        if(!Barrier(a,"DONE"))return true;
        if(s.group==((Source41()||Next3())?5:2)){if(Next3())NetTrace("SMOKE_NEXT3_COMPLETE role=%s groups=6 recipeDirections=5 kinds=3 paidIncoming=1 freePrerequisites=1 actualTypedTargets=1 inverseGatlingPaid=NotExecuted campaign=NotExecuted sourceFullParity=NotExecuted",Role(a));else if(Source41())NetTrace("SMOKE_SOURCE41_COMPLETE role=%s groups=6 uniqueKinds=29 fixtureFreeActors=1 actualTypedTargets=1 RNGWrites=0 HPWrites=0 speedWrites=0 clockWrites=0 economy=NotExecuted campaign=NotExecuted sourceFullParity=NotExecuted",Role(a));else NetTrace("SMOKE_SHOOTER40_COMPLETE role=%s activities=3 sourcePlants=13 factoryOnly=1 nativeCombat=1 postSetupActorWrites=0 paidAcquisition=NotExecuted sourceNPCParity=NotExecuted",Role(a));a->CoopSmokeWriteResult(true,nullptr);return true;}
        State next;next.group=s.group+1;next.previousEpoch=s.epoch;next.chat=s.chat;s=std::move(next);Advance(a,1);
        if(a->NetIsHost()){std::string error;if(!a->StartFusionValidation(&error))a->CoopSmokeFail(error.c_str());}return true;
    }
    if(!a->mBoard||!IsNativeFusionBoard(a->mBoard)){if(s.stage==1&&a->NetIsClient()&&!s.previousEpoch)Send(a,"S264_BEGIN");return true;}
    auto* b=a->mBoard;const auto* ctx=GetNativeContext(b);if(ctx->epoch<=s.previousEpoch)return true;
    if(!s.epoch){s.epoch=ctx->epoch;NetTrace("SMOKE_SHOOTER40_EPOCH role=%s group=%d epoch=%u previous=%u",Role(a),s.group,s.epoch,s.previousEpoch);}
    if(!Require(a,ctx->epoch==s.epoch&&ctx->validation&&!a->mFusionRuntime&&b->GetColumnCount()==10,"Shooter40 actual native validation epoch differs"))return true;
    const auto& bank=ctx->selection.State();auto* chooser=a->mSeedChooserScreen;
    if(!s.diagnostic||GetTickCount()-s.diagnostic>=10000)
    {s.diagnostic=GetTickCount();NetTrace("SMOKE_SHOOTER40_GATE role=%s group=%d stage=%d epoch=%u tick=%d samples=%u paused=%d projectiles=%zu tier301=%d rage=%d,%d callbacks=%d,%d skill=%d chomp=%d pit=%d",Role(a),s.group,s.stage,s.epoch,b->mMainCounter,Samples(a),b->mPaused?1:0,s.projectiles.size(),s.tier301?1:0,s.rageSeen[1]?1:0,s.rageSeen[2]?1:0,s.callbacks[3],s.callbacks[4],s.skill?1:0,s.chomp?1:0,s.pit?1:0);
        if(Source41()&&s.stage>=6&&s.stage<=8)Complete41(a,true,true);
        if(Next3()&&s.stage>=3&&s.stage<=8){CompleteNext3(a,true,true);if(s.stage<=4)TraceNext3Setup(a);}}
    if(s.stage==1)
    {
        if(!chooser||!chooser->mNativeFusionChooser||!chooser->mMouseVisible||chooser->mSeedsInFlight||!b->mCutScene->mSeedChoosing||((Source41()||Next3())&&!LawnNet::NativeSeedChooserAtRest(a)))return true;
        if(!Require(a,bank.activeMask==3&&bank.targetCount==10&&bank.quotas[0]==5&&bank.quotas[1]==5,"Shooter40 shared native chooser quota differs"))return true;
        int own=0;for(const auto& p:bank.packets)own+=p.owner==Slot(a);if(own<s.waiting)return true;
        if(own<5)
        {
            const int wanted=Next3()?WantedNext3(Slot(a),own):5*Slot(a)+own;int dense=-1;
            for(size_t i=0;i<ctx->eligible.size();++i)if(ctx->eligible[i].kind==wanted&&!ctx->eligible[i].isExtra)dense=int(i);
            if(!Require(a,dense>=0,"Shooter40 baseline chooser card missing"))return true;if(Choice(a,chooser,dense))s.waiting=own+1;return true;
        }
        if(bank.packets.size()!=10)return true;int rank=-1;
        for(int i=0;i<b->mSeedBank->mNumPackets;++i){const int next=NetSeedBankOwnerRank(Slot(a),b->mSeedBank->mSeedPackets[i].mNetOwnerSlot);if(!Require(a,next>=rank,"Shooter40 own-first native bank order differs"))return true;rank=next;}
        if(Capture(a,"chooser")){NetTrace("SMOKE_SHOOTER40_POOL role=%s group=%d epoch=%u target=10 quotas=5,5 ownFirst=1 nativeChooser=1",Role(a),s.group,s.epoch);Advance(a,2);}
    }
    else if(s.stage==2)
    {
        if(bank.phase!=FusionBankPhase::Choosing){Advance(a,3);return true;}
        auto* button=chooser?chooser->mStartButton:nullptr;if(!button||button->mDisabled||button->mBtnNoDraw||chooser->mSeedsInFlight)return true;
        const float x=button->mX+button->mWidth*.5f,y=button->mY+button->mHeight*.5f;
        if(!button->IsMouseOver()){SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=x;m.motion.y=y;Require(a,SDL_PushEvent(&m),"Shooter40 owned Ready hover failed");}
        else if(Click(a,x,y))Advance(a,3);
    }
    else if(s.stage==3)
    {
        if(bank.phase==FusionBankPhase::Intro)
        {if(!s.introFirst)s.introFirst=GetTickCount();s.introLast=GetTickCount();++s.introChecks;return true;}
        if(bank.phase!=FusionBankPhase::Playing||chooser||a->mGameScene!=SCENE_PLAYING)return true;
        if(!Require(a,s.introChecks>=10&&s.introLast-s.introFirst>=1000,"Shooter40 actual native full intro not observed"))return true;
        if(s.playingFrame<0){s.playingFrame=a->mAppCounter;return true;}if(a->mAppCounter<=s.playingFrame)return true;
        if(a->NetIsHost()&&!Setup(a))return true;
        Advance(a,4);
    }
    else if(s.stage==4)
    {
        if(!Setup(a))return true;if(!s.pauseSample){s.pauseSample=Samples(a);return true;}
        if(Samples(a)-s.pauseSample<2||((Source41()||Next3())&&!PauseProof41(a))||!Capture(a,"before")||!Barrier(a,"BEFORE"))return true;
        s.pauseAt41=0;
        s.baselineTick=b->mMainCounter;Advance(a,5);
    }
    else if(s.stage==5)
    {
        if(a->NetIsHost()&&!s.resumed){s.resumed=Key(a);return true;}
        if(!b->mPaused)Advance(a,6);
    }
    else if(s.stage==6)
    {
        if(!Observe(a))return true;
        if(Complete(a,false)&&s.frames.contains("fusion_shooter40_"+std::to_string(s.group)+"_flight")&&Barrier(a,"OUTCOME"))Advance(a,7);
    }
    else if(s.stage==7)
    {
        if(!Observe(a))return true;
        if(a->NetIsHost()&&!s.finalPause){s.finalPause=Key(a);return true;}
        if(b->mPaused){s.pauseSample=0;Advance(a,8);}
    }
    else if(s.stage==8)
    {
        if(!s.pauseSample){s.pauseSample=Samples(a);return true;}if(Samples(a)-s.pauseSample<2||((Source41()||Next3())&&!PauseProof41(a)))return true;
        if(!Complete(a,false))return true;
        if(!s.finalLogged){if(!Complete(a,true))return true;s.finalLogged=true;}
        if(!Capture(a,"complete")||!Barrier(a,"FINAL"))return true;
        if(Next3())NetTrace("SMOKE_NEXT3_CASE role=%s group=%d epoch=%u result=%u pauseFreeze=1 commonActorDigest=1 paidIncoming=1 freePrerequisite=1 HPWrites=0 speedWrites=0 clockWrites=0 RNGWrites=0",Role(a),s.group,s.epoch,Kind(0));
        if(Source41())NetTrace("SMOKE_SOURCE41_CASE role=%s group=%d epoch=%u actors=%d elapsedTicks=%d snapshots=%u pauseFreeze=1 commonActorDigest=1 factoryOnly=1 HPWrites=0 speedWrites=0 clockWrites=0 RNGWrites=0",Role(a),s.group,s.epoch,Count(),b->mMainCounter-s.baselineTick,Samples(a));
        if(!Next3())NetTrace("SMOKE_SHOOTER40_CASE role=%s group=%d epoch=%u plants=%d nativeCombat=1 snapshots=%u elapsedTicks=%d tier101=%d tier301=%d naturalRage=%d,%d sniperCallbacks=%d,%d skill=%d skillBullet=%d swallow=%d crater=%d sun5=%d postSetupActorWrites=0 factoryOnly=1",Role(a),s.group,s.epoch,Count(),Samples(a),b->mMainCounter-s.baselineTick,s.tier101?1:0,s.tier301?1:0,s.rageSeen[1]?1:0,s.rageSeen[2]?1:0,s.callbacks[3],s.callbacks[4],s.skill?1:0,s.skillBullet?1:0,s.chomp?1:0,s.pit?1:0,s.sun?1:0);Advance(a,10);
    }
    return true;
}
}
