#include "NetCombat377Smoke.h"
#include "NetSeedChooserSmoke.h"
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
#include "../System/PlayerInfo.h"
#include "../Widget/SeedChooserScreen.h"
#include "../Widget/GameButton.h"
#include "../Fusion/FusionNative.h"
#include "../Fusion/FusionNativeVisual.h"
#include "../Fusion/FusionNativeBasePlants.h"
#include "../Fusion/FusionNativeZombieVisual.h"
#include "../Fusion/FusionNativeRollingProjectile.h"
#include "../Fusion/FusionAnimation.h"
#include "../Fusion/FusionNativeDroppedCards269.h"
#include "../../Sexy.TodLib/EffectSystem.h"
#include "../../Sexy.TodLib/TodParticle.h"
#include "../../Sexy.TodLib/Reanimator.h"
#include "../../SexyAppFramework/ScrollbarWidget.h"
#include "../../SexyAppFramework/MemoryImage.h"
#include "../../SexyAppFramework/Graphics.h"
#include "../../SexyAppFramework/DDInterface.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <chrono>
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
struct Spec {uint16_t kind;int col,row;};
const std::vector<Spec> day={{3,1,0},{3,4,0},{1011,2,1},{1013,2,2},{1013,2,3},{1013,0,4}};
// Canonical Nut barriers hold the fast genuine109 long enough for natural
// projectile armor loss; no enemy speed/health or shooter timers are changed.
const std::vector<Spec> night={{1035,1,0},{908,1,1},{1032,0,2},{1032,1,2},{1032,2,2},
    {3,4,0},{3,4,1},{3,4,2},{3,5,2}};
const std::vector<Spec> puff={{6,1,1},{6,4,3},{6,4,3},{6,4,3}};
const std::vector<Spec> crowd={{1032,0,0},{3,4,0},{1032,0,1},{3,4,1},{1032,0,2},{3,4,2},{1032,0,3},{3,4,3},{1032,0,4},{3,4,4}};
struct Ref {uint16_t id=0,kind=0;uint32_t token=0;int row=0,health=0,armor=0;};
struct Shot {int tick=0;float x=0,z=0;bool advanced=false,gravity=false;};
struct State
{
    int stage=0,waiting=0,start=-1,entry=-1,caseId=0,classicRow=-1,classicPlan=0,classicInput=0;
    uint32_t started=0,since=0,chat=0,wheel=0,epoch=0,baselineSamples=0,finalSamples=0;
    bool configured=false,setup=false,pause=false,resume=false,hp=false,pole=false,eat1011=false,eat1013=false;
    bool armor1=false,armor2=false,armorLost=false,policy=false;
    std::array<int,2> nutHealth{};
    std::array<bool,2> previousContact{};
    std::array<bool,2> paperDamage{},coldShot{};
    int puffStep=0,puffInput=0,puffHoldApp=0;
    uint32_t puffHoldSamples=0;
    bool puffBound=false;
    std::array<uint16_t,2> puffPackets{};
    std::array<int,2> puffUses{};
    std::array<bool,2> puffCd{},puffProved{};
    std::vector<Ref> puffParents;
    std::array<Ref,2> puffMains{};
    unsigned rollingMask=0,gravityMask=0;
    int crowdCount=50,crowdPeak=0,crowdPeakShots=0,crowdTick=0,crowdApp=0,crowdDraw=0;
    uint32_t crowdAt=0,crowdReport=0,crowdSamples=0;
    bool crowdDone=false;
    std::chrono::steady_clock::time_point crowdLastPresent{};
    std::vector<double> crowdFrameGaps;
    unsigned crowdPresents=0;
    std::vector<Ref> targets;
    std::map<uint16_t,Shot> shots;
    std::set<uint16_t> classicBorn;
    std::set<std::string> frames;
    std::map<std::string,int> draws;
}s;
bool Enabled(){const auto* p=std::getenv("PVZ_COOP_SMOKE_COMBAT377");return p&&std::strcmp(p,"1")==0;}
const char* Case(){return s.caseId==5?"GiftBush":s.caseId==4?"Crowd":s.caseId==3?"Puff":s.caseId==2?"Classic":s.caseId==1?"Night":"Day";}
const auto& Specs(){
    static const auto visualCrowd=[](){auto result=crowd;const auto* option=std::getenv("PVZ_COOP_SMOKE_COMBAT377_PEA_SUNFLOWER");if(option&&std::strcmp(option,"1")==0){result.push_back({1000,1,0});result.push_back({1000,1,4});}return result;}();
    return s.caseId==4?visualCrowd:s.caseId==3?puff:s.caseId==1?night:day;
}
int Slot(LawnApp* a){return a->mNetManager->GetMySlot();}
const char* Role(LawnApp* a){return a->NetIsHost()?"host":"client";}
uint32_t Samples(LawnApp* a){return a->NetIsHost()?a->mCoopSmokeSnapshotsSent:a->mCoopSmokeSnapshotsApplied;}
bool Require(LawnApp* a,bool okay,const char* why){if(!okay)a->CoopSmokeFail(why);return okay;}
void Advance(LawnApp* a,int stage){s.stage=stage;s.since=GetTickCount();NetTrace("SMOKE_COMBAT377_STAGE role=%s case=%s stage=%d epoch=%u",Role(a),Case(),stage,s.epoch);}
std::string Tag(const std::string& name){return "C377_"+std::to_string(s.caseId)+"_"+std::to_string(s.epoch)+"_"+name;}
bool Has(LawnApp* a,int slot,const std::string& value){for(const auto& line:a->mNetManager->mChatLines)if(line.mSlot==slot&&line.mText==value)return true;return false;}
bool Send(LawnApp* a,const std::string& value)
{
    if(!Require(a,value.size()<=LawnNet::NET_MAX_CHAT_CHARS,"Combat377 chat proof exceeds limit"))return false;
    if(Has(a,Slot(a),value))return true;if(s.chat&&GetTickCount()-s.chat<800)return false;
    s.chat=GetTickCount();a->mNetManager->SendChat(value);return Has(a,Slot(a),value);
}
bool Barrier(LawnApp* a,const std::string& name){const auto value=Tag(name);Send(a,value);return Has(a,0,value)&&Has(a,1,value);}
bool Click(LawnApp* a,float x,float y)
{
    SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=x;m.motion.y=y;
    SDL_Event d{};d.type=SDL_EVENT_MOUSE_BUTTON_DOWN;d.button.windowID=m.motion.windowID;d.button.button=SDL_BUTTON_LEFT;d.button.clicks=1;d.button.down=true;d.button.x=x;d.button.y=y;
    SDL_Event u=d;u.type=SDL_EVENT_MOUSE_BUTTON_UP;u.button.down=false;
    return Require(a,SDL_PushEvent(&m)&&SDL_PushEvent(&d)&&SDL_PushEvent(&u),"Combat377 owned SDL click failed");
}
bool Escape(LawnApp* a)
{
    SDL_Event d{};d.type=SDL_EVENT_KEY_DOWN;d.key.windowID=SDL_GetWindowID(a->mSDLWindow);d.key.key=SDLK_ESCAPE;d.key.down=true;
    SDL_Event u=d;u.type=SDL_EVENT_KEY_UP;u.key.down=false;
    return Require(a,SDL_PushEvent(&d)&&SDL_PushEvent(&u),"Combat377 owned SDL pause failed");
}
bool BoardClick(LawnApp* a,float x,float y)
{return Click(a,x+a->mBoard->mX+a->mDDInterface->mWideScreenOffsetX,y+a->mBoard->mY+a->mDDInterface->mWideScreenOffsetY);}
bool BoardHold(LawnApp* a,int col,int row,bool down)
{
    const float x=float(a->mBoard->GetCellCenterX(col,row)+a->mBoard->mX+a->mDDInterface->mWideScreenOffsetX);
    const float y=float(a->mBoard->GridToPixelY(col,row)+50+a->mBoard->mY+a->mDDInterface->mWideScreenOffsetY);
    SDL_Event motion{};motion.type=SDL_EVENT_MOUSE_MOTION;motion.motion.windowID=SDL_GetWindowID(a->mSDLWindow);motion.motion.x=x;motion.motion.y=y;
    SDL_Event button{};button.type=down?SDL_EVENT_MOUSE_BUTTON_DOWN:SDL_EVENT_MOUSE_BUTTON_UP;button.button.windowID=motion.motion.windowID;
    button.button.button=SDL_BUTTON_LEFT;button.button.clicks=1;button.button.down=down;button.button.x=x;button.button.y=y;
    return Require(a,SDL_PushEvent(&motion)&&SDL_PushEvent(&button),"Combat377 Puff held SDL input failed");
}
bool Capture(LawnApp* a,const char* suffix)
{
    const auto name="combat377_"+std::string(Case())+"_"+suffix;if(s.frames.contains(name))return true;
    if(!s.draws.contains(name))s.draws[name]=a->mDrawCount;
    if(!a->CoopSmokeEnsureFreshFrameAfterDraw(s.draws[name]+2))return false;
    if(!Require(a,a->CoopSmokeCaptureFrame(name.c_str()),"Combat377 fresh native BMP failed"))return false;
    s.frames.insert(name);NetTrace("SMOKE_COMBAT377_FRAME role=%s case=%s tag=%s draw=%d",Role(a),Case(),suffix,a->mCoopSmokeFrameDrawCount);return true;
}
Plant* At(Board* b,const Spec& spec)
{Plant* p=nullptr;while(b->IteratePlants(p))if(!p->mDead&&p->mPlantCol==spec.col&&p->mRow==spec.row)if(const auto* d=GetNativePlantData(p);d&&d->kind==spec.kind)return p;return nullptr;}
Zombie* ByRef(Board* b,const Ref& ref)
{Zombie* z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&z->mNetId==ref.id)if(const auto* d=GetNativeSourceZombieData(z);d&&d->instanceToken==ref.token&&d->kind==ref.kind)return z;return nullptr;}
bool Overlap(const Sexy::Rect& a,const Sexy::Rect& b)
{return a.mWidth>0&&a.mHeight>0&&b.mWidth>0&&b.mHeight>0&&a.mX<=b.mX+b.mWidth&&a.mX+a.mWidth>=b.mX&&a.mY<=b.mY+b.mHeight&&a.mY+a.mHeight>=b.mY;}
bool PlantBirth(LawnApp* a,const Spec& spec)
{
    std::string error;if(!Require(a,EnsureNativePlantVisuals(a->mBoard,spec.kind,&error),error.empty()?"Combat377 model missing":error.c_str()))return false;
    NativePlantData d;d.kind=spec.kind;d.owner=LawnNet::NET_SHARED_OWNER;
    auto* p=a->mBoard->AddPlant(spec.col,spec.row,GetNativeSeedForPlant(spec.kind),SEED_NONE,&d);const auto* data=GetNativePlantData(p);
    if(!Require(a,p&&data&&data->instanceToken&&p->mNetId,"Combat377 genuine plant factory failed"))return false;
    NetTrace("SMOKE_COMBAT377_BIRTH_PLANT kind=%u id=%u token=%u col=%d row=%d hp=%d max=%d initialFactory=1 acquisition=NotExecuted",spec.kind,p->mNetId,data->instanceToken,spec.col,spec.row,p->mPlantHealth,p->mPlantMaxHealth);return true;
}
bool ZombieBirth(LawnApp* a,uint16_t kind,int row,float x)
{
    NativeSourceZombieSpawnRequest request;request.kind=kind;request.row=row;request.fromWave=0;request.positioned=true;request.shadowX=x;
    auto* z=SpawnNativeSourceZombie(a->mBoard,request);const auto* d=GetNativeSourceZombieData(z);
    if(!Require(a,z&&d&&d->instanceToken&&z->mNetId,"Combat377 genuine source zombie factory failed"))return false;
    NetTrace("SMOKE_COMBAT377_BIRTH_ZOMBIE kind=%u id=%u token=%u row=%d hp=%d helm=%d shield=%d initialFactory=1 postBirthWrites=0",kind,z->mNetId,d->instanceToken,row,z->mBodyHealth,z->mHelmHealth,z->mShieldHealth);return true;
}
float Shadow(Board* b,const Spec& spec){float x=0,y=0;At(b,spec)->GetShadowCenter(x,y);return x;}
bool Setup(LawnApp* a)
{
    auto* b=a->mBoard;if(!Require(a,!b->mPaused&&!b->mPlants.mSize&&!b->mZombies.mSize,"Combat377 initial world must be empty/unpaused"))return false;
    if(!Require(a,ConfigureNativeFusionBackground(b,s.caseId==1?BACKGROUND_2_NIGHT:BACKGROUND_1_DAY),"Combat377 terrain factory refused"))return false;
    if(s.caseId==3)
    {
        if(!Require(a,b->mSunMoney==500,"Combat377 Puff must retain native initial500 Sun"))return false;
        for(const auto& spec:puff)
        {
            NativePlantData input;input.kind=6;
            if(!Require(a,TrySpawnNativeFusionPlant(b,spec.col,spec.row,input)!=nullptr,"Combat377 initial plain Puff factory failed"))return false;
        }
        s.setup=true;s.pause=Escape(a);
        NetTrace("SMOKE_COMBAT377_PUFF_SETUP initialSun=500 parent6=4 day=1 inputFactory=1 balanceWrites=0 clockWrites=0 RNGWrites=0 attack=NotExecuted");return true;
    }
    for(const auto& spec:Specs())if(!PlantBirth(a,spec))return false;
    if(s.caseId==4)
    {
        // Synthetic initial workload, not an authored campaign wave. Native allocator
        // and FNS source record limits are 1024; retain the ordinary factory reserve.
        if(!Require(a,s.crowdCount<b->mZombies.mMaxSize-1&&GetNativeFusionRowCount(b)==5,"Combat377 Crowd allocator/Day rows differ"))return false;
        for(int i=0;i<s.crowdCount;++i)
            if(!ZombieBirth(a,0,i%5,float(b->GetCellCenterX(7,i%5))+(i/5)%5*4.f))return false;
        NetTrace("SMOKE_COMBAT377_CROWD_SETUP requested=%d npcKind=0 defense1032=5 nut3=5 rows=5 allocator=%u wireSourceLimit=1024 synthetic=1 authoredCampaign=NotExecuted HPWrites=0 speedWrites=0 clockWrites=0 RNGWrites=0",s.crowdCount,b->mZombies.mMaxSize);
    }
    else if(s.caseId==0)
    {
        // Cosmetic input fixture only: actual draw must preserve this value.
        auto* cosmetic=At(b,day[5]);cosmetic->mPlantHealth=cosmetic->mPlantMaxHealth*2;
        NetTrace("SMOKE_COMBAT377_OVERHEAL_FIXTURE id=%u hp=%d max=%d naturalHealing=NotExecuted initialCosmeticInput=1",cosmetic->mNetId,cosmetic->mPlantHealth,cosmetic->mPlantMaxHealth);
        if(!ZombieBirth(a,3,0,float(b->GetCellCenterX(6,0)))||
           !ZombieBirth(a,0,1,Shadow(b,day[2])+75)||!ZombieBirth(a,0,1,float(b->GetCellCenterX(9,1)))||
           !ZombieBirth(a,0,2,Shadow(b,day[3])+75)||!ZombieBirth(a,4,3,Shadow(b,day[4])+75))return false;
    }
    else if(!ZombieBirth(a,5,0,float(b->GetCellCenterX(7,0)))||!ZombieBirth(a,5,1,float(b->GetCellCenterX(7,1)))||
        !ZombieBirth(a,109,2,float(b->GetCellCenterX(8,2))))return false;
    s.setup=true;s.pause=Escape(a);return true;
}
bool Bind(LawnApp* a)
{
    if(!s.targets.empty())return true;auto* b=a->mBoard;
    for(const auto& spec:Specs())if(!At(b,spec))return false;
    std::vector<Ref> refs;Zombie* z=nullptr;
    while(b->IterateZombies(z))if(!z->mDead)if(const auto* d=GetNativeSourceZombieData(z))refs.push_back({z->mNetId,d->kind,d->instanceToken,z->mRow,z->mBodyHealth,z->mHelmHealth+z->mShieldHealth});
    if(refs.size()!=size_t(s.caseId==4?s.crowdCount:s.caseId==1?3:5))return false;
    std::sort(refs.begin(),refs.end(),[](const Ref& a,const Ref& b){return a.id<b.id;});s.targets=std::move(refs);
    if(s.caseId==4)s.crowdPeak=int(s.targets.size());
    for(const auto& ref:s.targets)NetTrace("SMOKE_COMBAT377_BIND role=%s case=%s kind=%u id=%u token=%u row=%d hp=%d armor=%d",Role(a),Case(),ref.kind,ref.id,ref.token,ref.row,ref.health,ref.armor);
    if(s.caseId==0)for(int i=0;i<2;++i)s.nutHealth[i]=At(b,day[i])->mPlantHealth;
    return true;
}
bool HealthBar(LawnApp* a)
{
    if(s.hp)return true;auto* p=At(a->mBoard,day[5]);if(!p||p->mPlantHealth<=p->mPlantMaxHealth)return false;
    const int health=p->mPlantHealth;Sexy::MemoryImage image(a);image.Create(256,80);image.Clear();Sexy::Graphics graphics(&image);
    a->mShowHealthBar=true;p->DrawHealthBar(&graphics);auto* pixels=image.GetBits();if(!Require(a,pixels!=nullptr,"Combat377 HP renderer bitmap unavailable"))return false;int count=0,maxX=-1;
    for(int y=0;y<80;++y)for(int x=0;x<256;++x)if((pixels[y*256+x]&0x00ffffff)==0x004bffff){++count;maxX=(std::max)(maxX,x);}
    if(!Require(a,count>0&&maxX>=50&&maxX<=61&&p->mPlantHealth==health,"Combat377 actual HP renderer overflowed or modified overheal"))return false;
    s.hp=true;NetTrace("SMOKE_COMBAT377_HEALTHBAR role=%s hp=%d max=%d cyanMaxX=%d cyanPixels=%d actualDrawHealthBar=1 healthPreserved=1 naturalHealing=NotExecuted",Role(a),health,p->mPlantMaxHealth,maxX,count);return true;
}
bool Pole(LawnApp* a)
{
    auto* b=a->mBoard;Zombie* z=nullptr;for(const auto& ref:s.targets)if(ref.kind==3)z=ByRef(b,ref);
    if(!Require(a,z!=nullptr,"Combat377 Pole disappeared before contact proof"))return false;
    FusionAnimationBoxCollider303 box;float x=0,y=0;
    if(GetNativeSourceZombieBox313(z,box)&&box.enabled&&box.nodeActive&&GetNativeSourceZombie269NodePoint(z,"",x,y))
    {
        const float scale=60*z->mScaleZombie;const int left=int(std::floor(x+scale*box.aabb[0])),top=int(std::floor(y-scale*box.aabb[3]));
        const Sexy::Rect expected(left,top,int(std::ceil(x+scale*box.aabb[2]))-left,int(std::ceil(y-scale*box.aabb[1]))-top);
        const auto actual=z->GetZombieRect(),attack=z->GetZombieAttackRect();
        if(!Require(a,actual.mX==expected.mX&&actual.mY==expected.mY&&actual.mWidth==expected.mWidth&&actual.mHeight==expected.mHeight&&
            attack.mX==actual.mX&&attack.mWidth==actual.mWidth,"Combat377 Pole source collider is shifted from rendered root"))return false;
        for(int i=0;i<2;++i)
        {
            auto* p=At(b,day[i]);if(!Require(a,p!=nullptr,"Combat377 Nut barrier disappeared"))return false;
            const bool contact=Overlap(attack,p->GetPlantRect());
            if(p->mPlantHealth<s.nutHealth[i])
            {
                if(!Require(a,contact||s.previousContact[i],"Combat377 Pole damaged a Nut remotely"))return false;
                if(!s.pole)NetTrace("SMOKE_COMBAT377_POLE role=%s id=%u nut=%u col=%d hp=%d attackX=%d nutX=%d actualBodyOverlap=1 cellPitch=%d naturalBite=1",Role(a),z->mNetId,p->mNetId,p->mPlantCol,p->mPlantHealth,attack.mX,p->GetPlantRect().mX,kNativeFusionCellPitchX);
                s.pole=true;
            }
            s.nutHealth[i]=p->mPlantHealth;s.previousContact[i]=contact;
        }
        auto* back=At(b,day[0]);if(!Require(a,!back||actual.mX+actual.mWidth>=back->GetPlantRect().mX,"Combat377 Pole passed through the second live Nut"))return false;
    }
    return true;
}
bool Observe(LawnApp* a)
{
    auto* b=a->mBoard;if(!Require(a,a->mGameScene!=SCENE_ZOMBIES_WON,"Combat377 fixture reached loss"))return false;
    if(s.caseId==0)
    {
        if(!Pole(a))return false;
        if(auto* p=At(b,day[2]);p&&(p->mState==STATE_CHOMPER_DIGESTING||p->mState==STATE_CHOMPER_SWALLOWING))s.eat1011=true;
        for(const auto& ref:s.targets)if(ref.row==2&&ref.kind==0&&!ByRef(b,ref))if(auto* p=At(b,day[3]);p&&GetNativePlantData(p)->batchShotCount)s.eat1013=true;
    }
    else for(const auto& ref:s.targets)
    {
        auto* z=ByRef(b,ref);if(!z)continue;const auto* d=GetNativeSourceZombieData(z);
        if(ref.kind==5&&ref.row<2&&z->mBodyHealth+z->mHelmHealth+z->mShieldHealth<ref.health+ref.armor&&!s.paperDamage[ref.row])
        {s.paperDamage[ref.row]=true;NetTrace("SMOKE_COMBAT377_PAPER role=%s source=%d id=%u token=%u hp=%d helm=%d paper=%d actualDamage=1 initial=%d",Role(a),ref.row==0?1035:908,z->mNetId,d->instanceToken,z->mBodyHealth,z->mHelmHealth,z->mShieldHealth,ref.health+ref.armor);}
        if(ref.kind==109)
        {
            if(d->firstArmorStage>=1)s.armor1=Capture(a,"armor109_stage1");
            if(d->firstArmorStage>=2)s.armor2=Capture(a,"armor109_stage2");
            if(z->mHelmHealth<=0&&!s.armorLost){s.armorLost=true;NetTrace("SMOKE_COMBAT377_ARMOR role=%s id=%u token=%u stage=%u helm=%d body=%d naturalProjectileDamage=1 visualReview=Pending",Role(a),z->mNetId,d->instanceToken,d->firstArmorStage,z->mHelmHealth,z->mBodyHealth);}
        }
    }
    Projectile* q=nullptr;while(b->mProjectiles.IterateNext(q))if(!q->mDead)if(const auto* d=GetNativeProjectileData(q))
    {
        if(s.caseId==1&&q->mRow>=0&&q->mRow<2&&d->kind==18)s.coldShot[q->mRow]=true;
        if(s.caseId==0&&d->kind>=4&&d->kind<=6&&d->specialType==1)
        {
            const auto bit=1U<<(d->kind-4);auto [it,born]=s.shots.try_emplace(q->mNetId,Shot{b->mMainCounter,q->mPosX,q->mPosZ});auto& previous=it->second;
            if(!Require(a,IsNativeRollingProjectile(q),"Combat377 Chomper emitted a non-rolling block"))return false;
            const int dt=b->mMainCounter-previous.tick;
            if(dt>0)
            {
                const float dx=q->mPosX-previous.x;
                if(!Require(a,dx>=-.01f,"Combat377 Chomper block travels left"))return false;
                if(a->NetIsHost()&&!Require(a,std::abs(dx-float(2.4*(72.0/1.35)*.01)*dt)<.05f&&q->mPosZ<=.01f,
                    "Combat377 actual rolling speed/ground admission differs from source way1"))return false;
                if(dx>.1f){s.rollingMask|=bit;previous.advanced=true;}
                if(q->mPosZ!=previous.z||q->mVelZ>0){s.gravityMask|=bit;previous.gravity=true;}
                previous.tick=b->mMainCounter;previous.x=q->mPosX;previous.z=q->mPosZ;
            }
            if(born)NetTrace("SMOKE_COMBAT377_BLOCK role=%s id=%u kind=%u row=%d x=%.9g z=%.9g vx=%.9g vz=%.9g way=1 naturalEmission=1 hostClockOnly=1",Role(a),q->mNetId,d->kind,q->mRow,q->mPosX,q->mPosZ,q->mVelX,q->mVelZ);
        }
    }
    return true;
}
bool Effects(LawnApp* a)
{
    if(s.caseId==0)return s.hp&&s.pole&&s.eat1011&&s.eat1013&&s.rollingMask==7&&s.gravityMask==7&&Capture(a,"contact_rolling");
    return s.paperDamage[0]&&s.paperDamage[1]&&s.coldShot[0]&&s.coldShot[1]&&s.armor1&&s.armor2&&s.armorLost&&Capture(a,"paper_armor_lost");
}
SeedPacket* PuffPacket(Board* b,int step)
{
    const uint16_t kind=step?7:9;
    for(int i=0;i<b->mSeedBank->mNumPackets;++i)if(auto* p=&b->mSeedBank->mSeedPackets[i])
        if(const auto* d=GetNativePacketData(p);d&&d->kind==kind&&d->owner==1&&!d->isExtra)return p;
    return nullptr;
}
std::vector<Plant*> PuffPlants(Board* b)
{
    std::vector<Plant*> plants;Plant* p=nullptr;while(b->IteratePlants(p))if(!p->mDead)plants.push_back(p);
    std::sort(plants.begin(),plants.end(),[](const Plant* a,const Plant* b){return a->mNetId<b->mNetId;});return plants;
}
bool PuffBaseline(LawnApp* a)
{
    if(s.puffBound)return true;auto* b=a->mBoard;const auto plants=PuffPlants(b);if(plants.size()!=4)return false;
    int one=0,three=0;std::vector<Ref> parents;
    for(auto* p:plants)
    {
        const auto* d=GetNativePlantData(p);
        if(!Require(a,d&&d->kind==6&&p->mNetId&&d->instanceToken&&d->owner==LawnNet::NET_SHARED_OWNER&&!d->packetId&&!d->randomOrigin&&
            d->firstParent==kFusionNoPlant&&d->secondParent==kFusionNoPlant,"Combat377 Puff parent provenance differs"))return false;
        if(p->mPlantCol==1&&p->mRow==1)++one;else if(p->mPlantCol==4&&p->mRow==3)++three;else return Require(a,false,"Combat377 Puff parent location differs");
        parents.push_back({p->mNetId,6,d->instanceToken,p->mRow,0,p->mPlantCol});
    }
    if(!Require(a,one==1&&three==3&&b->mSunMoney==500,"Combat377 Puff initial group count/Sun differs"))return false;
    for(int step=0;step<2;++step)
    {
        auto* packet=PuffPacket(b,step);const auto* d=GetNativePacketData(packet);
        if(!packet)return false;
        if(!Require(a,packet->mNetId&&d&&!d->randomOrigin&&b->GetSeedPacketCost(*packet)==(step?75:25)&&d->rechargeSeconds==7.5f,
            "Combat377 manual client7/9 price/cooldown differs"))return false;
        s.puffPackets[step]=packet->mNetId;s.puffUses[step]=packet->mTimesUsed;
    }
    s.puffParents=std::move(parents);
    for(const auto& p:s.puffParents)NetTrace("SMOKE_COMBAT377_PUFF_PARENT role=%s id=%u token=%u col=%d row=%d shared=1 initialFactory=1",Role(a),p.id,p.token,p.armor,p.row);
    s.puffBound=true;return true;
}
bool PuffLayout(LawnApp* a,int step)
{
    auto* b=a->mBoard;const auto plants=PuffPlants(b);if(plants.size()!=size_t(step?9:5))return false;
    std::array<int,8> counts{};std::vector<int> ordered;
    for(auto* p:plants)
    {
        const auto* d=GetNativePlantData(p);if(!Require(a,d&&p->mNetId&&d->instanceToken,"Combat377 Puff result identity absent"))return false;
        const int main=p->mPlantCol==1&&p->mRow==1?0:p->mPlantCol==4&&p->mRow==3&&d->kind==7?1:-1;
        if(main>=0)
        {
            auto* packet=PuffPacket(b,main);const auto* incoming=GetNativePacketData(packet);
            if(!Require(a,packet&&incoming&&d->kind==(main?7:9)&&d->owner==incoming->owner&&d->owner==1&&d->packetId==s.puffPackets[main]&&
                d->randomOrigin==incoming->randomOrigin&&d->firstParent==kFusionNoPlant&&d->secondParent==kFusionNoPlant,
                "Combat377 Puff canonical main lost paid provenance or gained hybrid ancestry"))return false;
            auto& saved=s.puffMains[main];if(!saved.id)saved={p->mNetId,d->kind,d->instanceToken,p->mRow,0,p->mPlantCol};
            if(!Require(a,saved.id==p->mNetId&&saved.token==d->instanceToken,"Combat377 Puff held echo duplicated/replaced a main"))return false;
            ++counts[main];
        }
        else
        {
            if(!Require(a,d->kind==6&&d->owner==LawnNet::NET_SHARED_OWNER&&!d->packetId&&!d->randomOrigin&&d->firstParent==kFusionNoPlant&&d->secondParent==kFusionNoPlant,
                "Combat377 spread child is not canonical shared plain6"))return false;
            if(p->mPlantCol==2&&p->mRow==1)++counts[2];
            else if(p->mRow==3&&p->mPlantCol>=4&&p->mPlantCol<=7){++counts[size_t(p->mPlantCol-1)];if(step)ordered.push_back(p->mPlantCol);}
            else return Require(a,false,"Combat377 spread child appeared in an unexpected cell");
        }
        for(const auto& old:s.puffParents)if(step||old.row==1)
            if(!Require(a,p->mNetId!=old.id||d->instanceToken!=old.token,"Combat377 consumed Puff parent survived"))return false;
    }
    const bool layout=step?counts[0]==1&&counts[1]==1&&counts[2]==1&&counts[3]==0&&counts[4]==3&&counts[5]==2&&counts[6]==1&&ordered==std::vector<int>{5,5,5,6,6,7}:
        counts[0]==1&&counts[1]==0&&counts[2]==1&&counts[3]==3;
    return Require(a,layout,"Combat377 exact spread count/order/layout differs");
}
bool PuffStep(LawnApp* a)
{
    auto* b=a->mBoard;const int step=s.puffStep;if(step>=2)return true;auto* packet=PuffPacket(b,step);if(!packet)return false;
    const int col=step?4:1,row=step?3:1,expectedSun=step?400:475;
    if(a->NetIsClient()&&s.puffInput==0)
    {
        if(!packet->CanPickUp()||b->mCursorObject->mCursorType!=CURSOR_TYPE_NORMAL)return false;
        if(BoardClick(a,float(b->mSeedBank->mX+packet->mX+packet->mOffsetX+25),float(b->mSeedBank->mY+packet->mY+35)))s.puffInput=1;return false;
    }
    if(a->NetIsClient()&&s.puffInput==1)
    {
        const auto* cursor=b->mCursorObject;if(cursor->mCursorType!=CURSOR_TYPE_PLANT_FROM_BANK||cursor->mSeedBankIndex<0||cursor->mSeedBankIndex>=b->mSeedBank->mNumPackets||b->mSeedBank->mSeedPackets[cursor->mSeedBankIndex].mNetId!=packet->mNetId)return false;
        if(BoardHold(a,col,row,true)){s.puffInput=2;s.puffHoldSamples=Samples(a);s.puffHoldApp=a->mAppCounter;}
        return false;
    }
    if(!At(b,{uint16_t(step?7:9),col,row}))return false;
    if(!PuffLayout(a,step))return false;
    if(!Require(a,b->mSunMoney==expectedSun,"Combat377 paid SpreadPuff charged Sun more/less than once"))return false;
    if(packet->mRefreshing&&packet->mRefreshTime==750&&packet->mRefreshCounter>=0&&packet->mRefreshCounter<750)s.puffCd[step]=true;
    if(!s.puffCd[step])return false;
    if(a->NetIsHost()&&!Require(a,packet->mTimesUsed==s.puffUses[step]+1,"Combat377 SpreadPuff recharged incoming card more/less than once"))return false;
    if(a->NetIsClient()&&s.puffInput==2)
    {
        if(Samples(a)-s.puffHoldSamples<3||a->mAppCounter-s.puffHoldApp<30)return false;
        if(!BoardHold(a,col,row,false))return false;s.puffInput=3;
        NetTrace("SMOKE_COMBAT377_PUFF_INPUT role=client step=%d packet=%u heldSnapshots=%u mainEcho=%u actualSDL=1 authenticatedClient=1",step,packet->mNetId,Samples(a)-s.puffHoldSamples,s.puffMains[step].id);
    }
    if(!s.puffProved[step])
    {
        s.puffProved[step]=true;const auto& main=s.puffMains[step];
        NetTrace("SMOKE_COMBAT377_PUFF_PAID role=%s step=%d kind=%d main=%u token=%u packet=%u owner=1 random=0 ancestry=None sun=%d price=%d CD=750 cooldownObserved=1 hostUsesDelta=%d clientUseCounterWire=NotPresent children=%d sourceFactoryInputs=1 dayPlacementOnly=1 attack=NotExecuted",Role(a),step,step?7:9,main.id,main.token,packet->mNetId,b->mSunMoney,step?75:25,a->NetIsHost()?packet->mTimesUsed-s.puffUses[step]:-1,step?6:1);
    }
    if(!Capture(a,step?"spread7":"spread9")||!Barrier(a,"PUFF_STEP_"+std::to_string(step)))return false;
    ++s.puffStep;s.puffInput=0;return s.puffStep==2;
}
bool Digest(LawnApp* a)
{
    LawnNet::NetBuffer data;
    if(s.caseId==3)
    {
        data.WriteI32(a->mBoard->mSunMoney);
        for(auto* p:PuffPlants(a->mBoard)){const auto* d=GetNativePlantData(p);if(!d)return false;data.WriteU16(p->mNetId);data.WriteU32(d->instanceToken);data.WriteU16(d->kind);data.WriteI32(p->mPlantCol);data.WriteI32(p->mRow);data.WriteU8(d->owner);data.WriteU16(d->packetId);data.WriteU8(d->randomOrigin);data.WriteU16(d->firstParent);data.WriteU16(d->secondParent);}
        for(int step=0;step<2;++step){auto* p=PuffPacket(a->mBoard,step);if(!p)return false;data.WriteU16(p->mNetId);data.WriteI32(p->mRefreshTime);data.WriteU8(p->mRefreshing);}
    }
    else if(s.caseId!=2)
    {
        for(const auto& spec:Specs()){auto* p=At(a->mBoard,spec);const auto* d=GetNativePlantData(p);data.WriteU16(p?p->mNetId:0);data.WriteU32(d?d->instanceToken:0);data.WriteI32(p?p->mPlantHealth:-1);}
        for(const auto& ref:s.targets){auto* z=ByRef(a->mBoard,ref);data.WriteU16(ref.id);data.WriteU32(ref.token);data.WriteI32(z?z->mBodyHealth:-1);data.WriteI32(z?z->mHelmHealth:-1);data.WriteI32(z?z->mShieldHealth:-1);}
    }
    else {data.WriteI32(s.classicRow);data.WriteI32(s.classicPlan);}
    char value[32];sprintf_s(value,"STATE_%08x",LawnNet::NetFnv1a32(data.Data(),data.Size()));return Barrier(a,value);
}
bool CrowdStep(LawnApp* a)
{
    if(s.crowdDone)return true;
    auto* b=a->mBoard;const uint32_t now=GetTickCount();
    if(!s.crowdAt)
    {
        s.crowdAt=now;s.crowdSamples=Samples(a);s.crowdTick=b->mMainCounter;s.crowdApp=a->mAppCounter;s.crowdDraw=a->mDrawCount;
        NetTrace("SMOKE_COMBAT377_CROWD_WINDOW_START role=%s requested=%d",Role(a),s.crowdCount);
    }
    int live=0,deaths=0;Zombie* z=nullptr;
    while(b->IterateZombies(z))if(!z->mDead&&z->mBodyHealth>0&&GetNativeSourceZombieData(z))++live;
    for(const auto& ref:s.targets){auto* original=ByRef(b,ref);if(!original||original->mBodyHealth<=0)++deaths;}
    s.crowdPeak=(std::max)(s.crowdPeak,live);s.crowdPeakShots=(std::max)(s.crowdPeakShots,int(b->mProjectiles.mSize));
    const uint32_t elapsed=now-s.crowdAt;
    if(!s.crowdReport||now-s.crowdReport>=1000||elapsed>=20000)
    {
        s.crowdReport=now;
        NetTrace("SMOKE_COMBAT377_CROWD_WINDOW role=%s requested=%d wallMs=%u live=%d peak=%d deaths=%d peakShots=%d boardUpdates=%d appUpdates=%d draws=%d snapshots=%u synthetic=1 simulationWrites=0",Role(a),s.crowdCount,elapsed,live,s.crowdPeak,deaths,s.crowdPeakShots,b->mMainCounter-s.crowdTick,a->mAppCounter-s.crowdApp,a->mDrawCount-s.crowdDraw,Samples(a)-s.crowdSamples);
    }
    if(!Require(a,a->mBoardResult!=BOARDRESULT_LOST&&a->mGameScene==SCENE_PLAYING,"Combat377 Crowd fixture lost during unmodified simulation"))return false;
    if(elapsed<20000)return false;
    if(!Require(a,Samples(a)-s.crowdSamples>=8&&b->mMainCounter>s.crowdTick&&a->mDrawCount>s.crowdDraw,"Combat377 Crowd wall window lacks actual updates/draws/eight snapshots"))return false;
    if(!Require(a,s.crowdFrameGaps.size()>=8,"Combat377 Crowd lacks actual SDL frame timing samples"))return false;
    auto gaps=s.crowdFrameGaps;std::sort(gaps.begin(),gaps.end());
    const auto percentile=[&](double p){return gaps[size_t(std::ceil(gaps.size()*p))-1];};
    const auto over=[&](double ms){return std::count_if(gaps.begin(),gaps.end(),[&](double gap){return gap>ms;});};
    NetTrace("SMOKE_COMBAT377_CROWD_FRAME_TIMES role=%s presents=%u gaps=%zu p50Ms=%.3f p95Ms=%.3f p99Ms=%.3f maxMs=%.3f over25=%zu over50=%zu over100=%zu source=SDL_after_present",Role(a),s.crowdPresents,gaps.size(),percentile(.50),percentile(.95),percentile(.99),gaps.back(),size_t(over(25)),size_t(over(50)),size_t(over(100)));
    NetTrace("SMOKE_COMBAT377_CROWD_WINDOW_END role=%s requested=%d",Role(a),s.crowdCount);s.crowdDone=true;return true;
}
bool Choose(LawnApp* a)
{
    auto* b=a->mBoard;auto* ui=a->mSeedChooserScreen;const auto* context=GetNativeContext(b);
    if(!LawnNet::NativeSeedChooserAtRest(a)||!b->mCutScene->mSeedChoosing)return false;
    const auto& bank=context->selection.State();int own=0;for(const auto& p:bank.packets)if(p.owner==Slot(a))
    {
        if(!Require(a,!p.isExtra&&p.kind==5*Slot(a)+own,"Combat377 authoritative chooser card differs from requested SDL card"))return false;
        ++own;
    }
    if(own<s.waiting)return false;
    if(own<5)
    {
        int dense=-1;for(size_t i=0;i<context->eligible.size();++i)if(context->eligible[i].kind==5*Slot(a)+own&&!context->eligible[i].isExtra)dense=int(i);
        if(!Require(a,dense>=0,"Combat377 validation chooser card missing"))return false;
        int x=0,y=0;ui->GetSeedPositionInChooser(dense,x,y);const float cy=float(y+35-int(ui->mScrollbar->mScrollValue));
        if(cy<158||cy>493)
        {
            if(s.wheel&&GetTickCount()-s.wheel<250)return false;s.wheel=GetTickCount();SDL_Event wheel{};wheel.type=SDL_EVENT_MOUSE_WHEEL;wheel.wheel.windowID=SDL_GetWindowID(a->mSDLWindow);wheel.wheel.y=cy<158?1.f:-1.f;
            SDL_Event move{};move.type=SDL_EVENT_MOUSE_MOTION;move.motion.windowID=wheel.wheel.windowID;move.motion.x=float(ui->mX+300);move.motion.y=float(ui->mY+300);
            Require(a,SDL_PushEvent(&move)&&SDL_PushEvent(&wheel),"Combat377 chooser scroll failed");return false;
        }
        if(std::abs(ui->mScrollAmount)<=.05f&&Click(a,float(ui->mX+x+25),ui->mY+cy))s.waiting=own+1;return false;
    }
    return bank.packets.size()==10&&Barrier(a,"CHOOSER");
}
bool Classic(LawnApp* a)
{
    auto* b=a->mBoard;if(!b||a->mGameScene!=SCENE_PLAYING)return false;
    if(!Require(a,!IsNativeFusionBoard(b)&&a->mGameMode==GAMEMODE_ADVENTURE&&b->mLevel==1&&b->GetCoopDifficulty()==10&&a->mPlayerInfo&&a->mPlayerInfo->mFinishedAdventure==0,
        "Combat377 Classic requires genuine fresh Adventure1 D10"))return false;
    if(!s.policy)
    {
        int count=0;for(int row=0;row<MAX_GRID_SIZE_Y;++row)if(b->RowCanHaveZombies(row)){s.classicRow=row;++count;}
        if(!Require(a,count==1&&!b->HasValidZombieRow(ZOMBIE_DANCER,Zombie::ZOMBIE_WAVE_DEBUG)&&!b->HasBalloonCounterForDifficulty(),"Combat377 narrow lane/fixed early deck policy differs"))return false;
        for(int wave=0;wave<b->mNumWaves;++wave)for(int i=0;i<MAX_ZOMBIES_IN_WAVE;++i)
        {
            const auto kind=b->mZombiesInWave[wave][i];if(kind==ZOMBIE_INVALID)break;
            if(!Require(a,kind!=ZOMBIE_DANCER&&kind!=ZOMBIE_BALLOON&&b->HasValidZombieRow(kind,wave),"Combat377 actual Classic roster contains an illegal Dancer/Balloon/type"))return false;
            ++s.classicPlan;
        }
        if(a->NetIsHost())for(int col=0;col<6;++col)if(!Require(a,b->NewPlant(col,s.classicRow,SEED_PEASHOOTER,SEED_NONE)!=nullptr,"Combat377 genuine Classic defense fixture failed"))return false;
        s.policy=true;s.start=b->mMainCounter;
        NetTrace("SMOKE_COMBAT377_CLASSIC_POLICY role=%s row=%d planned=%d waves=%d dancerEligible=0 balloonCounter=0 fixedDeck=1 actualWavePlan=1 RNGWrites=0 initialDefenseFactory=1 fullVictory=NotExecuted",Role(a),s.classicRow,s.classicPlan,b->mNumWaves);
    }
    // Existing stock tutorial is released by an actual authenticated SDL
    // purchase/placement. Initial factory defenses alone do not advance it.
    if(a->NetIsHost()&&s.classicInput<2)
    {
        auto* packet=b->GetTutorialSeedPacket(SEED_PEASHOOTER);if(!packet)return false;
        if(s.classicInput==0&&packet->CanPickUp()&&b->mCursorObject->mCursorType==CURSOR_TYPE_NORMAL)
        {if(BoardClick(a,float(b->mSeedBank->mX+packet->mX+packet->mOffsetX+25),float(b->mSeedBank->mY+packet->mY+35)))s.classicInput=1;}
        else if(s.classicInput==1&&b->mCursorObject->mCursorType==CURSOR_TYPE_PLANT_FROM_BANK)
        {if(BoardClick(a,float(b->GetCellCenterX(6,s.classicRow)),float(b->GridToPixelY(6,s.classicRow)+50)))s.classicInput=2;}
    }
    Zombie* z=nullptr;while(b->IterateZombies(z))if(!z->mDead)
    {
        if(!Require(a,z->mRow==s.classicRow&&z->mZombieType!=ZOMBIE_DANCER&&z->mZombieType!=ZOMBIE_BACKUP_DANCER&&z->mZombieType!=ZOMBIE_BALLOON,"Combat377 actual Classic spawn entered dirt/illegal roster"))return false;
        if(s.classicBorn.insert(z->mNetId).second)NetTrace("SMOKE_COMBAT377_CLASSIC_BIRTH role=%s id=%u type=%d row=%d actualScheduler=1",Role(a),z->mNetId,int(z->mZombieType),z->mRow);
    }
    return s.classicBorn.size()>=2&&b->mMainCounter-s.start>=500&&Capture(a,"narrow_rows")&&Barrier(a,"CLASSIC_ROWS");
}
bool GiftBush377(LawnApp* a)
{
    static struct {int phase=0;Ref gift{};bool ready=false,bush=false;uint32_t samples=0,localGiftUID=0;} g;
    auto* b=a->mBoard;
    if(!b||a->mSeedChooserScreen||a->mGameScene!=SCENE_PLAYING)return true;
    if(!Require(a,!b->mPaused&&!b->StageHasFog()&&b->mBackground==BACKGROUND_1_DAY,
        "GiftBush377 requires actual unpaused native Day"))return true;
    auto* bush=a->ReanimationTryToGet(b->mBushesID[0]);
    if(!Require(a,bush!=nullptr,"GiftBush377 native Day bush absent"))return true;
    if(g.phase==0)
    {
        if(!g.ready){if(bush->mLoopCount<=0)return true;g.ready=true;}
        if(!Barrier(a,"GB_READY"))return true;
        if(a->NetIsHost())
        {
            NativeSourceZombieSpawnRequest r;r.kind=0;r.row=0;r.withEffect=true;
            auto* z=SpawnNativeSourceZombie(b,r);
            if(!Require(a,z&&z->mNetId&&GetNativeSourceZombieData(z),"GiftBush377 source0 factory failed"))return true;
            b->RustleBushForZombie(z); // Explicit manual helper fixture, not an authored-wave claim.
        }
        g.phase=1;return true;
    }
    if(g.phase==1)
    {
        if(!g.bush&&bush->mLoopCount==0&&bush->mAnimTime>0&&bush->mAnimTime<1&&Capture(a,"bush"))
        {g.bush=true;NetTrace("SMOKE_GIFTBUSH377_BUSH role=%s row=0 time=%.6g loops=0 nativeReanim=1 manualFactoryAndHelper=1 naturalSchedulerBirth=NotExecuted",Role(a),bush->mAnimTime);}
        if(!g.bush||!Barrier(a,"GB_BUSH"))return true;
        if(a->NetIsHost())
        {
            std::string error;
            if(!Require(a,EnsureNativePlantVisuals(b,256,&error),"GiftBush377 native Gift256 model unavailable"))return true;
            NativePlantData input;input.kind=256;input.owner=LawnNet::NET_SHARED_OWNER;
            auto* p=b->AddPlant(2,2,GetNativeSeedForPlant(256),SEED_NONE,&input);
            if(!Require(a,p&&p->mNetId&&GetNativePlantData(p),"GiftBush377 native typed256 factory failed"))return true;
        }
        g.phase=2;return true;
    }
    if(g.phase==2)
    {
        auto* p=At(b,{256,2,2});if(!p)return true;
        const auto* d=GetNativePlantData(p);
        if(!Require(a,d&&d->instanceToken&&p->mNetId,"GiftBush377 replicated Gift256 identity missing"))return true;
        g.gift={p->mNetId,256,d->instanceToken,2};g.localGiftUID=b->mPlants.DataArrayGetID(p);
        if(!Capture(a,"gift_before"))return true;
        g.phase=3;return true;
    }
    if(g.phase==3)
    {
        if(b->mPlants.DataArrayTryToGet(g.localGiftUID))return true;
        Plant* p=nullptr;
        auto* holder=a->mEffectSystem?a->mEffectSystem->mParticleHolder:nullptr;
        if(!Require(a,holder!=nullptr,"GiftBush377 actual particle holder missing"))return true;
        int systems=0,particles=0;TodParticleSystem* ps=nullptr;
        while(holder->mParticleSystems.IterateNext(ps))if(!ps->mDead&&ps->mEffectType==PARTICLE_FUSION_SOURCE11)
        {++systems;TodParticleEmitter* em=nullptr;while(holder->mEmitters.IterateNext(em))
            if(!em->mDead&&em->mParticleSystem==ps)particles+=em->mParticleList.mSize;}
        bool result=false;uint16_t resultId=0,resultKind=0xffff;uint32_t resultToken=0;
        p=nullptr;while(b->IteratePlants(p))if(!p->mDead&&p->mPlantCol==2&&p->mRow==2)
            if(const auto* d=GetNativePlantData(p);d&&d->kind<=32&&d->instanceToken&&p->mNetId&&(!result||p->mNetId<resultId))
            {result=true;resultId=p->mNetId;resultKind=d->kind;resultToken=d->instanceToken;}
        Coin* coin=nullptr;while(!result&&b->IterateCoins(coin))if(!coin->mDead)
            if(const auto* d=GetNativeDroppedCard269Data(coin);d&&d->kind==256&&d->cost==0)
            {result=true;resultId=coin->mNetId;resultKind=256;resultToken=d->instanceToken;}
        if(!result||!resultId||!resultToken||systems!=1||particles<=0||!Capture(a,"gift_burst"))return true;
        NetTrace("SMOKE_GIFTBUSH377_VFX role=%s gift=%u token=%u retired=1 systems11=%d liveParticles=%d result=%u resultToken=%u resultKind=%u initialFactory=1 acquisition=NotExecuted naturalEvent=1 forcedRNG=0",Role(a),g.gift.id,g.gift.token,systems,particles,resultId,resultToken,resultKind);
        g.samples=Samples(a);g.phase=4;return true;
    }
    if(g.phase==4)
    {
        if(Samples(a)-g.samples<2||!Capture(a,"complete")||!Barrier(a,"GB_COMPLETE"))return true;
        NetTrace("SMOKE_COMBAT377_COMPLETE role=%s case=GiftBush source11=1 bush=1 postSetupActorWrites=0 RNGWrites=0 clockWrites=0 fullVictory=NotExecuted visualReview=Pending bushTrigger=ManualFactorySharedHelper NaturalScheduler=NotExecuted PresentZombie250=NotExecuted economy=NotExecuted",Role(a));
        a->CoopSmokeWriteResult(true,nullptr);
    }
    return true;
}
}
namespace LawnNet
{
void NetSmokeAfterPresentCombat377(LawnApp* a)
{
    if(!Enabled()||s.caseId!=4||!s.crowdAt||s.crowdDone||!a||!a->CoopSmokeActive()||
        !a->mBoard||a->mBoard->mPaused||a->mGameScene!=SCENE_PLAYING)return;
    const auto now=std::chrono::steady_clock::now();
    if(s.crowdPresents)s.crowdFrameGaps.push_back(std::chrono::duration<double,std::milli>(now-s.crowdLastPresent).count());
    s.crowdLastPresent=now;++s.crowdPresents;
}
bool NetSmokeUpdateCombat377(LawnApp* a)
{
    if(!Enabled())return false;if(!a||!a->CoopSmokeActive()||!a->mNetManager||a->mCoopSmokeResultWritten)return true;
    if(!s.started)
    {
        s.started=s.since=GetTickCount();const char* value=std::getenv("PVZ_COOP_SMOKE_COMBAT377_CASE");
        if(value&&std::strcmp(value,"Night")==0)s.caseId=1;else if(value&&std::strcmp(value,"Classic")==0)s.caseId=2;else if(value&&std::strcmp(value,"Puff")==0)s.caseId=3;else if(value&&std::strcmp(value,"Crowd")==0)s.caseId=4;else if(value&&std::strcmp(value,"GiftBush")==0)s.caseId=5;
        if(s.caseId==4)
        {
            const char* count=std::getenv("PVZ_COOP_SMOKE_COMBAT377_CROWD_COUNT");
            if(!Require(a,count&&(std::strcmp(count,"50")==0||std::strcmp(count,"150")==0||std::strcmp(count,"500")==0),"Combat377 Crowd requires explicit count50,150 or500"))return true;
            s.crowdCount=std::atoi(count);
        }
        if(!Require(a,(s.caseId==2&&a->mCoopSmokeManifest.mScenario==NETSMOKE_SCENARIO_ADVENTURE_1)||
            (s.caseId!=2&&a->mCoopSmokeManifest.mScenario==NETSMOKE_SCENARIO_FUSION_VALIDATION),"Combat377 scenario/case manifest differs"))return true;
    }
    if(GetTickCount()-s.started>240000U){NetTrace("SMOKE_COMBAT377_TIMEOUT role=%s case=%s stage=%d pole=%d eat=%d/%d rolling=%u gravity=%u papers=%d/%d armor=%d/%d/%d",Role(a),Case(),s.stage,s.pole,s.eat1011,s.eat1013,s.rollingMask,s.gravityMask,s.paperDamage[0],s.paperDamage[1],s.armor1,s.armor2,s.armorLost);a->CoopSmokeFail("Combat377 bounded case deadline; missing evidence is NotExecuted");return true;}
    if(s.caseId==4&&s.stage>=4&&(!a->mBoard||a->mBoardResult==BOARDRESULT_LOST||a->mGameScene!=SCENE_PLAYING)){a->CoopSmokeFail("Combat377 Crowd fixture lost; simulation was not protected");return true;}
    if(!a->mNetManager->IsActive())return true;a->mCoopSmokePeerReady=true;
    if(s.stage==0)
    {
        if(a->NetIsHost()&&!s.configured){a->mNetManager->SetDifficulty(s.caseId==2?10:1);s.configured=true;}
        if(a->mNetManager->GetPlayerCount()!=2||(a->NetIsClient()&&!a->mNetManager->IsConnectedToHost())||a->mNetManager->GetDifficulty()!=(s.caseId==2?10:1))return true;
        if(a->NetIsClient()){if(Send(a,Tag("BEGIN")))Advance(a,1);return true;}
        if(!Has(a,1,Tag("BEGIN")))return true;
        if(s.caseId==2){a->KillGameSelector();a->PreNewGame(GAMEMODE_ADVENTURE,false,1);}
        else {std::string error;if(!a->StartFusionValidation(&error)){a->CoopSmokeFail(error.c_str());return true;}}
        Advance(a,1);return true;
    }
    if(s.caseId==2)
    {
        if(s.stage==1&&Classic(a)){s.pause=false;Advance(a,6);}
    }
    else
    {
        auto* b=a->mBoard;const auto* context=GetNativeContext(b);if(!b||!context)return true;if(!s.epoch)s.epoch=context->epoch;
        if(!Require(a,context->validation&&context->epoch==s.epoch&&!a->mFusionRuntime,"Combat377 lost native validation world"))return true;
        if(s.caseId==5&&s.stage>=3)return GiftBush377(a);
        const auto& bank=context->selection.State();auto* ui=a->mSeedChooserScreen;
        if(s.stage==1){if(Choose(a))Advance(a,2);}
        else if(s.stage==2)
        {
            if(bank.phase!=FusionBankPhase::Choosing){Advance(a,3);return true;}
            auto* button=ui?ui->mStartButton:nullptr;if(!button||button->mDisabled||button->mBtnNoDraw||ui->mSeedsInFlight)return true;
            const float x=button->mX+button->mWidth*.5f,y=button->mY+button->mHeight*.5f;
            if(!button->IsMouseOver()){SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=x;m.motion.y=y;Require(a,SDL_PushEvent(&m),"Combat377 Ready hover failed");}
            else if(Click(a,x,y))Advance(a,3);
        }
        else if(s.stage==3)
        {
            if(bank.phase!=FusionBankPhase::Playing||ui||a->mGameScene!=SCENE_PLAYING)return true;
            if(s.entry<0){s.entry=a->mAppCounter;return true;}if(a->mAppCounter<=s.entry)return true;
            if(a->NetIsHost()&&!s.setup&&!Setup(a))return true;if(b->mPaused)Advance(a,4);
        }
        else if(s.stage==4)
        {
            if(!b->mPaused||(s.caseId==3?!PuffBaseline(a):!Bind(a))||(s.caseId==0&&!HealthBar(a)))return true;
            if(!s.baselineSamples){s.baselineSamples=Samples(a);return true;}
            if(Samples(a)-s.baselineSamples<2||!Digest(a)||!Capture(a,"before")||!Barrier(a,"BASELINE"))return true;
            s.start=b->mMainCounter;if(a->NetIsHost()&&!s.resume)s.resume=Escape(a);if(s.resume||a->NetIsClient())Advance(a,5);
        }
        else if(s.stage==5)
        {
            if(b->mPaused)return true;
            if(s.caseId==4){if(!CrowdStep(a))return true;}
            else if(s.caseId==3){if(!PuffStep(a))return true;}
            else if(!Observe(a)||!Effects(a))return true;
            if(!Barrier(a,"EFFECTS"))return true;s.pause=false;Advance(a,6);
        }
    }
    if(s.stage==6)
    {
        if(a->NetIsHost()&&!s.pause)s.pause=Escape(a);
        if(a->mBoard&&a->mBoard->mPaused){s.finalSamples=Samples(a);Advance(a,7);}
    }
    else if(s.stage==7)
    {
        if(!a->mBoard->mPaused||Samples(a)-s.finalSamples<2||!Digest(a)||!Capture(a,"complete")||!Barrier(a,"FINAL"))return true;
        if(s.caseId==3&&!Require(a,s.puffStep==2&&s.puffCd[0]&&s.puffCd[1]&&a->mBoard->mSunMoney==400&&PuffLayout(a,1),"Combat377 final Puff proof incomplete"))return true;
        if(s.caseId==3)NetTrace("SMOKE_COMBAT377_PUFF_COMPLETE role=%s paidClient9=1 paidClient7=1 children=1,6 orderedCols=5,5,5,6,6,7 mainOwnerPacketRandom=Preserved mainAncestry=None childrenShared=1 finalSun=400 CDObserved=2 initialSunWrites=0 HPWrites=0 clockWrites=0 RNGWrites=0 reverse=NotExecuted blocked=NotExecuted otherLayouts=NotExecuted attack=NotExecuted",Role(a));
        NetTrace("SMOKE_COMBAT377_COMPLETE role=%s case=%s rolling=%u gravity=%u pole=%d eat1011=%d eat1013=%d hpbar=%d paper1035=%d paper908=%d cold1035=%d cold908=%d armor1=%d armor2=%d armorLost=%d classicPolicy=%d actualSpawns=%zu snapshots=%u initialFactory=1 postSetupActorWrites=0 RNGWrites=0 clockWrites=0 fullVictory=NotExecuted visualReview=Pending",Role(a),Case(),s.rollingMask,s.gravityMask,s.pole,s.eat1011,s.eat1013,s.hp,s.paperDamage[0],s.paperDamage[1],s.coldShot[0],s.coldShot[1],s.armor1,s.armor2,s.armorLost,s.policy,s.classicBorn.size(),Samples(a));
        a->CoopSmokeWriteResult(true,nullptr);
    }
    return true;
}
}
