#include "FusionAssetIO.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeDiamondImitater227_41.h"
#include "FusionNativeFireOcean41.h"
#include "FusionNativeFire.h"
#include "FusionNativePoison.h"
#include "FusionGeneratedKernel41Rules.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativeFinish363.h"
#include "FusionNativeJackbox309Bridge.h"
#include "../../Resources.h"
#include "../../SexyAppFramework/Graphics.h"
#include "../../SexyAppFramework/Image.h"
#include "FusionBossBall366Rules.h"
#include "FusionNativeExtendedZombie347.h"
#include "FusionNativeAirProjectile41.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeObstacle313.h"
#include "FusionNativeRemaining6_41.h"
#include "FusionDrown343Rules.h"
#include "FusionNative.h"
#include "FusionNativeProjection313.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativeExtendedZombie313Bridge.h"
#include "FusionNativeZombiePreflight280.h"
#include "FusionNativeZombies.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeVisual.h"
#include "FusionSourceMine41Geometry.generated.h"
#include "FusionMiasmaCollision41.h"
#include "FusionNativeEffects269.h"
#include "FusionNativePlacement.h"
#include "FusionUltimateDeps270Rules.h"
#include "FusionBasePlantRules.h"
#include "FusionAnimation.h"
#include <Windows.h>
#include <wincrypt.h>
#include "SpecialZombie269Rules.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../Projectile.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/Reanimator.h"
#include "../../Sexy.TodLib/Attachment.h"
#include "../../Sexy.TodLib/EffectSystem.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <map>
#include <fstream>
#include "../../third_party/nlohmann/json.hpp"
#include <windows.h>
namespace LawnFusion
{
namespace
{
bool Reject(const char* why,std::string* error){if(error)*error=why;return false;}
bool World(const Board* b){return IsNativeSourceWorld313(b);}
bool Host(const Projectile* p){return p&&World(p->mBoard)&&!p->mNetGhost&&!p->mApp->NetIsClient();}
bool Live(const Plant* p){return p&&!p->mDead&&!p->mSquished&&p->mIsOnBoard&&p->mPlantHealth>0&&GetNativePlantData(p)&&NativeSourcePlantColliderEnabled(p);}
bool Touch(const Sexy::Rect& a,const Sexy::Rect& b){return a.mX<=b.mX+b.mWidth&&a.mX+a.mWidth>=b.mX&&a.mY<=b.mY+b.mHeight&&a.mY+a.mHeight>=b.mY;}
NativeSourceObstacle313Visuals* Visuals(Board* b,bool create)
{auto* c=GetNativeContext(b);if(!c)return nullptr;if(!c->sourceObstacleVisuals313&&create)c->sourceObstacleVisuals313=std::make_unique<NativeSourceObstacle313Visuals>(b);return c->sourceObstacleVisuals313.get();}
unsigned ObstacleModelKey41(FusionSourceObstacle313Kind kind,uint8_t variant,bool source41)
{return unsigned(kind)*256+variant+(source41&&kind==FusionSourceObstacle313Kind::DrownWeapon?65536:0);}
std::string DrownModelHash41(const std::filesystem::path&path)
{
 FusionAssetInputStream in(path,std::ios::binary);if(!in)return {};
 std::vector<unsigned char>bytes((std::istreambuf_iterator<char>(in)),{});HCRYPTPROV provider=0;HCRYPTHASH hash=0;
 if(!CryptAcquireContextW(&provider,nullptr,nullptr,PROV_RSA_AES,CRYPT_VERIFYCONTEXT))return {};
 bool okay=CryptCreateHash(provider,CALG_SHA_256,0,0,&hash)!=0;
 for(size_t i=0;okay&&i<bytes.size();i+=65536)okay=CryptHashData(hash,bytes.data()+i,DWORD((std::min)(size_t(65536),bytes.size()-i)),0)!=0;
 BYTE digest[32]{};DWORD size=32;if(okay)okay=CryptGetHashParam(hash,HP_HASHVAL,digest,&size,0)!=0&&size==32;
 if(hash)CryptDestroyHash(hash);CryptReleaseContext(provider,0);if(!okay)return {};
 std::string out;for(BYTE v:digest){out+="0123456789abcdef"[v>>4];out+="0123456789abcdef"[v&15];}return out;
}
std::filesystem::path Path(FusionSourceObstacle313Kind kind,uint8_t variant,bool source41=false)
{if(kind==FusionSourceObstacle313Kind::SpiderWeapon){wchar_t exe[MAX_PATH]{};GetModuleFileNameW(nullptr,exe,MAX_PATH);return std::filesystem::path(exe).parent_path()/"fusion"/"pilot"/"source-air41-spider"/"animation.json";}if(kind==FusionSourceObstacle313Kind::FootballFlag260){wchar_t exe[MAX_PATH]{};GetModuleFileNameW(nullptr,exe,MAX_PATH);return std::filesystem::path(exe).parent_path()/"fusion"/"pilot"/("source-obstacle41-11-"+std::to_string(variant&3))/"animation.json";}if(kind==FusionSourceObstacle313Kind::BigSnowBall228){wchar_t exe[MAX_PATH]{};GetModuleFileNameW(nullptr,exe,MAX_PATH);return std::filesystem::path(exe).parent_path()/"fusion"/"pilot"/"source-obstacle41-10"/"animation.json";}if(kind==FusionSourceObstacle313Kind::SwordQi){wchar_t exe[MAX_PATH]{};GetModuleFileNameW(nullptr,exe,MAX_PATH);return std::filesystem::path(exe).parent_path()/"fusion"/"pilot"/"source-obstacle41-9"/"animation.json";}if(kind==FusionSourceObstacle313Kind::ZombieSquash){wchar_t exe[MAX_PATH]{};GetModuleFileNameW(nullptr,exe,MAX_PATH);return std::filesystem::path(exe).parent_path()/"fusion"/"pilot"/("obstacle363-7-"+std::to_string(variant))/"animation.json";}wchar_t exe[MAX_PATH]{};GetModuleFileNameW(nullptr,exe,MAX_PATH);return std::filesystem::path(exe).parent_path()/"fusion"/"pilot"/(kind==FusionSourceObstacle313Kind::DrownWeapon?(source41?"source-obstacle41-1":variant&2?"source-obstacle343-1-big":"source-obstacle313-1"):("obstacle313-"+std::to_string(unsigned(kind==FusionSourceObstacle313Kind::BossBall?FusionSourceObstacle313Kind::MachineBall:kind))+"-"+std::to_string(variant)))/"animation.json";}
Reanimation* Clock(const Projectile* p,const NativeSourceObstacle313Data& d){return p&&d.clockUID?p->mApp->ReanimationTryToGet(ReanimationID(d.clockUID)):nullptr;}
bool ClockReady(Board* b,const Projectile* p=nullptr)
{
    auto* fx=b->mApp->mEffectSystem;if(!fx||fx!=gEffectSystem||!fx->mReanimationHolder||!fx->mAttachmentHolder)return false;
    const auto& r=fx->mReanimationHolder->mReanimations;auto& a=fx->mAttachmentHolder->mAttachments;
    if(!r.mBlock||r.mSize>=r.mMaxSize||!a.mBlock)return false;
    if(p){const auto* old=a.DataArrayTryToGet(unsigned(p->mAttachmentID));if(old&&!old->mDead)return old->mNumEffects>=0&&old->mNumEffects<MAX_EFFECTS_PER_ATTACHMENT;}
    return a.mSize<a.mMaxSize;
}
bool AllocateClock(Projectile* p,NativeSourceObstacle313Data& d)
{
    if(auto* r=Clock(p,d))return !r->mDead&&r->mReanimationType==REANIM_ZOMBIE&&r->TrackExists("anim_walk");
    if(!ClockReady(p->mBoard,p))return false;
    auto* r=p->mApp->AddReanimation(0,0,0,REANIM_ZOMBIE);if(!r||!r->TrackExists("anim_walk"))return false;
    r->PlayReanim("anim_walk",REANIM_LOOP,0,0);
    for(int t=0;t<r->mDefinition->mTracks.count;++t)r->mTrackInstances[t].mForceDontRender=true;
    if(!AttachReanim(p->mAttachmentID,r,0,0)){r->ReanimationDie();return false;}
    d.clockUID=uint32_t(p->mApp->ReanimationGetID(r));return RegisterNativeSourceGraphClock313(r,true);
}
bool Point(const Projectile* p,float& sx,float& sy)
{return NativeBoardPointToSource313(p->mBoard,p->mRow,p->mShadowY,p->mPosX+20,p->mPosY+20,sx,sy);}
bool Place(Projectile* p,float sx,float sy)
{float x=0,y=0;if(!NativeSourcePointToBoard313(p->mBoard,p->mRow,p->mShadowY,sx,sy,x,y))return false;p->mPosX=x-20;p->mPosY=y-20;p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;}
void Failed(Projectile* p,const char* why)
{if(auto* d=EditNativeSourceObstacle313(p))d->failed=true;if(auto* c=GetNativeContext(p->mBoard);c&&c->adventure.enabled){c->adventure.schedulerFailed=true;c->adventureScheduler.failed=true;}LawnNet::NetTrace("Fusion SourceObstacle313 stopped kind=%u id=%u age=%d reason=%s",unsigned(GetNativeSourceObstacle313(p)->kind),p->mNetId,p->mProjectileAge,why);}
void Fx(Projectile* p,uint16_t source,float x,float y,int row=-1)
{SpawnNativeSourceEffect269(p->mBoard,source,x,y,Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,row<0?p->mRow:row,0),true);}
bool DieBall(Projectile* p,NativeSourceObstacle313Data& d)
{
    const uint16_t fx=d.variant?64:63;if(!EnsureNativeSourceEffect269(p->mBoard,fx))return false;
    // ZombieBall.Die uses source row11, not its contact row.
    Fx(p,fx,p->mPosX+20,p->mPosY+20-float(.5*GetNativeFusionPixelsY(p->mBoard)),11);d.exploded=true;p->Die();return true;
}
#include "FusionNativeSwordQi41.inc"
#include "FusionNativeBigSnowBall22841.inc"
bool JackboxBomb41(Projectile*p,NativeSourceObstacle313Data&d)
{
 float x=0,y=0,land=0;if(!Point(p,x,y))return false;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
 x+=p->mVelX/px;y-=p->mVelY/py;if(!Place(p,x,y)||!NativeSourceRowLandY313(p->mBoard,x,p->mRow,land))return false;p->mVelY+=20.f*py*.0001f;
 if(p->mVelY<=0||y>=land||d.exploded)return true;
 NativeJackbox300Explosion e;e.ownerId=d.ownerId;e.ownerToken=d.ownerToken;e.sourceKind=239;e.row=p->mRow;e.controlled=d.fromHypno;e.renderOrder=p->mRenderOrder;e.centerX=e.shadowX=p->mPosX+20;e.centerY=e.shadowY=p->mPosY+20-.5f*py;e.capturedZombieDamage41=d.jackboxZombieDamage41;e.capturedPlantDamage41=d.jackboxPlantDamage41;
 if(!CanEmitNativeSourceZombieExplosion343(p->mBoard,e,nullptr,16))return false;auto*b=p->mBoard;d.exploded=true;p->Die();return EmitNativeSourceZombieExplosion343(b,e,16);
}

bool Kirov(Projectile* p,NativeSourceObstacle313Data& d)
{
    const float age=float(p->mProjectileAge)*.01f;p->mPosY+=age*.01f*float(GetNativeFusionPixelsY(p->mBoard));p->mY=int(p->mPosY);
    p->mVelY=age*.01f*float(GetNativeFusionPixelsY(p->mBoard));
    if(age<=1||d.exploded)return true;
    if(!EnsureNativeSourceEffect269(p->mBoard,41)||!LawnNet::NetSourceSound284Ready(p->mApp,43))return false;
    const float x=p->mPosX+20,y=p->mPosY+20,px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
    const Sexy::Rect box(int(x-.75f*px),int(y-.75f*py),int(1.5f*px),int(1.5f*py));
    std::vector<NativeSourceObstacle313Contact> targets;
    if(!d.fromHypno){Plant* q=nullptr;while(p->mBoard->IteratePlants(q))if(Live(q)&&q->mRow==p->mRow&&(!d.kirovDamage41||!p->mBoard->GetPumpkinAt(q->mPlantCol,q->mRow)||p->mBoard->GetPumpkinAt(q->mPlantCol,q->mRow)==q)&&Touch(box,q->GetPlantRect()))targets.push_back({p->mBoard->mPlants.DataArrayGetID(q),1});}
    else {Zombie* q=nullptr;while(p->mBoard->IterateZombies(q)){const int s=GetNativeFusionZombieStatus(q);if(!q->mDead&&!q->mMindControlled&&q->mRow==p->mRow&&GetNativeSourceZombieData(q)&&s!=1&&s!=10&&s!=12&&(s<20||s>24)&&Touch(box,q->GetZombieRect()))targets.push_back({p->mBoard->mZombies.DataArrayGetID(q),2});}}
    d.exploded=true; // Consume before recursive damage; owner can be long gone.
    auto* b=p->mBoard;auto* app=p->mApp;const uint32_t uid=b->mProjectiles.DataArrayGetID(p);
    for(const auto& hit:targets)
    {
        if(app->mBoard!=b)return true;
        if(hit.entity==1){if(auto* q=b->mPlants.DataArrayTryToGet(hit.generation);Live(q)){ApplyNativeSourcePlantDamage(q,d.kirovDamage41?d.kirovDamage41:1000,d.kirovDamage41?d.kirovPlantDamageType41:2);if(auto* a=b->mPlants.DataArrayTryToGet(hit.generation);a&&!a->mDead)a->mEatenFlashCountdown=20;}}
        else if(auto* q=b->mZombies.DataArrayTryToGet(hit.generation);q&&!q->mDead&&!(d.kirovDamage41?ApplyNativeSourceTypedDamage41(q,10,d.kirovDamage41,-1,false):ApplyNativeSourceTypedDamage313(q,10,1000)))return false;
    }
    if(app->mBoard!=b)return true;p=b->mProjectiles.DataArrayTryToGet(uid);if(!p||p->mDead)return true;
    LawnNet::NetPlaySourceSound284(app,43,.5f);Fx(p,41,x,y);b->ShakeBoard(3,3);p->Die();return true;
}
bool Super(Projectile* p,NativeSourceObstacle313Data& d)
{
    float sx=0,sy=0,land=0;if(!Point(p,sx,sy))return false;
    const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
    const float vx=p->mVelX/(px*.01f),vy=-p->mVelY/(py*.01f)-.1f;
    sx+=vx*.01f;sy+=vy*.01f;if(!Place(p,sx,sy)||!NativeSourceRowLandY313(p->mBoard,sx,p->mRow,land))return false;p->mVelY=-vy*py*.01f;
    if(d.exploded||sy>=land+.5f||vy>=0)return true;
    const uint16_t child=40;
    if(!EnsureNativeSourceZombieClosure280(p->mBoard,std::span(&child,1))||!CanAllocateNativeSourceZombieBatch280(p->mBoard,std::span(&child,1))||!EnsureNativeSourceEffect269(p->mBoard,41)||!EnsureNativeSourceEffect269(p->mBoard,42)||!LawnNet::NetSourceSound284Ready(p->mApp,43))return false;
    d.exploded=true;auto* b=p->mBoard;auto* app=p->mApp;const uint32_t uid=b->mProjectiles.DataArrayGetID(p);const float x=p->mPosX+20,y=p->mPosY+20;
    Fx(p,41,x,y);LawnNet::NetPlaySourceSound284(app,43,.5f);b->ShakeBoard(3,3);
    const float jitter=RandRangeFloat(-1,1); // Only after complete child/particle capacity/resource closure.
    if(!SpawnNativeExtendedZombieAtAxis313(b,40,p->mRow,sx+jitter,land,false))return false;
    if(app->mBoard!=b)return true;p=b->mProjectiles.DataArrayTryToGet(uid);if(!p||p->mDead)return true;
    LawnNet::NetPlaySourceSound284(app,43,.5f);b->ShakeBoard(9,9);Fx(p,42,x,y);p->Die();return true;
}
bool BossBall366(Projectile* p,NativeSourceObstacle313Data& d)
{
 float sx=0,sy=0;if(!Point(p,sx,sy))return false;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
 FusionBossBall366Motion motion;if(!PlanFusionBossBall366Motion(p->mProjectileAge,sx,p->mVelX/(px*.01f),p->mBoard->StageHasRoof(),motion))return false;
 auto* r=Clock(p,d);if(!r||r->mDead||r->mFrameCount<=0)return false;
 r->mAnimRate=motion.animatorSpeed*.3f*r->mFrameCount;r->mLastFrameTime=r->mAnimTime;
 const double t=double(r->mAnimTime)+motion.animatorSpeed*.003;const int loops=int(std::floor(t));r->mAnimTime=float(t-loops);r->mLoopCount+=loops;
 p->mVelX=motion.vx*px*.01f;p->mVelY=-motion.vy*py*.01f;if(!Place(p,sx+motion.vx*.01f,sy+motion.vy*.01f))return false;
 if(p->mProjectileAge==100)p->mRenderOrder=d.growthRenderOrder366;
 Sexy::Rect rect;if(!GetNativeExtendedObstacle313Rect(p,rect))return false;
 std::vector<NativeSourceObstacle313Contact> hits;Plant* plant=nullptr;Zombie* zombie=nullptr;
 while(p->mBoard->IteratePlants(plant))if(Live(plant)&&plant->mRow==p->mRow&&Touch(rect,plant->GetPlantRect()))hits.push_back({p->mBoard->mPlants.DataArrayGetID(plant),1});
 while(p->mBoard->IterateZombies(zombie)){const int status=GetNativeFusionZombieStatus(zombie);if(!zombie->mDead&&zombie->mMindControlled&&zombie->mRow==p->mRow&&GetNativeSourceZombieData(zombie)&&status!=10&&status!=12&&Touch(rect,zombie->GetZombieRect()))hits.push_back({p->mBoard->mZombies.DataArrayGetID(zombie),2});}
 const auto previous=d.entered;d.entered=hits;auto* b=p->mBoard;auto* app=p->mApp;const uint32_t uid=b->mProjectiles.DataArrayGetID(p),token=d.instanceToken,epoch=GetNativeContext(b)->epoch;
 for(const auto& hit:hits)
 {
  if(std::any_of(previous.begin(),previous.end(),[&](const auto& old){return old.entity==hit.entity&&old.generation==hit.generation;}))continue;
  // ZombieBall.boss skips every Bullet branch, with no31-hit/30sec lifetime.
  if(hit.entity==1)
  {
   if(!EnsureNativeSourceEffect269(b,d.variant?64:63))return false;
   auto* target=b->mPlants.DataArrayTryToGet(hit.generation);if(!Live(target))continue;
   ApplyNativeSourcePlantDamage(target,500,0);
   if(app->mBoard!=b)return true;const auto* c=GetNativeContext(b);if(!c||c->epoch!=epoch)return true;
   p=b->mProjectiles.DataArrayTryToGet(uid);if(!p||p->mDead)return true;auto* current=EditNativeSourceObstacle313(p);if(!current||current->instanceToken!=token)return false;
   target=b->mPlants.DataArrayTryToGet(hit.generation);if(target&&!target->mDead)target->mEatenFlashCountdown=25;
   return DieBall(p,*current);
  }
  auto* target=b->mZombies.DataArrayTryToGet(hit.generation);if(target&&!target->mDead&&!ApplyNativeSourceTypedDamage313(target,4,20))return false;
  if(app->mBoard!=b)return true;const auto* c=GetNativeContext(b);if(!c||c->epoch!=epoch)return true;
  p=b->mProjectiles.DataArrayTryToGet(uid);if(!p||p->mDead)return true;auto* current=EditNativeSourceObstacle313(p);if(!current||current->instanceToken!=token)return false;
 }
 return true;
}
bool Machine(Projectile* p,NativeSourceObstacle313Data& d)
{
    if(p->mProjectileAge>3000)return DieBall(p,d);
    float sx=0,sy=0,land=0;if(!Point(p,sx,sy))return false;
    const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
    float vx=p->mVelX/(px*.01f);const bool slope=p->mBoard->StageHasRoof()&&sx<1.5f;
    if(slope)vx-=.002f;else if(vx<0)vx=(std::min)(0.f,vx+.0025f);
    const float vy=slope?.22f*vx:0;auto* r=Clock(p,d);if(!r||r->mDead||r->mFrameCount<=0)return false;
    // Source move clip speed.3 and Animator.Speed=-sourceVX; native R owns phase.
    r->mAnimRate=-vx*.3f*r->mFrameCount;r->mLastFrameTime=r->mAnimTime;
    const double next=double(r->mAnimTime)+double(-vx)*.003;const int loops=int(std::floor(next));r->mAnimTime=float(next-loops);r->mLoopCount+=loops;
    p->mVelX=vx*px*.01f;p->mVelY=-vy*py*.01f;if(!Place(p,sx+vx*.01f,sy+vy*.01f))return false;
    Sexy::Rect rect;if(!GetNativeExtendedObstacle313Rect(p,rect))return false;
    std::vector<NativeSourceObstacle313Contact> hits;Plant* plant=nullptr;Zombie* zombie=nullptr;Projectile* shot=nullptr;
    while(p->mBoard->IteratePlants(plant))if(Live(plant)&&plant->mRow==p->mRow&&Touch(rect,plant->GetPlantRect()))hits.push_back({p->mBoard->mPlants.DataArrayGetID(plant),1});
    while(p->mBoard->IterateZombies(zombie)){const int s=GetNativeFusionZombieStatus(zombie);if(!zombie->mDead&&!zombie->mMindControlled&&zombie->mRow==p->mRow&&GetNativeSourceZombieData(zombie)&&s!=10&&s!=12&&Touch(rect,zombie->GetZombieRect()))hits.push_back({p->mBoard->mZombies.DataArrayGetID(zombie),2});}
    while(p->mBoard->mProjectiles.IterateNext(shot)){const auto* q=GetNativeProjectileData(shot);if(shot!=p&&!shot->mDead&&q&&FusionMachine270CanHitProjectile(q->specialType,q->isZombieBullet,p->mRow==shot->mRow)&&Touch(rect,shot->GetProjectileRect()))hits.push_back({p->mBoard->mProjectiles.DataArrayGetID(shot),3});}
    const auto old=d.entered;d.entered=hits;auto* b=p->mBoard;auto* app=p->mApp;const uint32_t uid=b->mProjectiles.DataArrayGetID(p),token=d.instanceToken;
    for(const auto& hit:hits)
    {
        if(std::any_of(old.begin(),old.end(),[&](const auto& q){return q.entity==hit.entity&&q.generation==hit.generation;}))continue;
        if(hit.entity==1)
        {
            auto* q=b->mPlants.DataArrayTryToGet(hit.generation);if(!Live(q))continue;bool cal=false,nut=false;int level=0;
            if(!TryGetSpecialZombie269SourcePlantTraits(GetNativePlantData(q)->kind,cal,nut,level))return false;
            if(nut||NativeSourceShield43Guarding41(q)){ApplyNativeSourcePlantDamage(q,500,0);if(app->mBoard!=b)return true;p=b->mProjectiles.DataArrayTryToGet(uid);if(!p||p->mDead)return true;auto* current=EditNativeSourceObstacle313(p);if(!current||current->instanceToken!=token)return false;q=b->mPlants.DataArrayTryToGet(hit.generation);if(q&&!q->mDead)q->mEatenFlashCountdown=25;return DieBall(p,*current);}
            if(cal)continue;const int sound=RandRangeInt(8,9);LawnNet::NetPlaySourceSound284(app,uint16_t(sound),.5f);q->Die(0);
        }
        else if(hit.entity==2){if(auto* q=b->mZombies.DataArrayTryToGet(hit.generation);q&&!q->mDead&&!ApplyNativeSourceTypedDamage313(q,4,20))return false;}
        else if(auto* q=b->mProjectiles.DataArrayTryToGet(hit.generation);q&&!q->mDead){q->Die();d.lastHitAge=uint32_t(p->mProjectileAge);if(++d.hitCount>=31)return DieBall(p,d);}
        if(app->mBoard!=b)return true;p=b->mProjectiles.DataArrayTryToGet(uid);if(!p||p->mDead)return true;
        auto* current=EditNativeSourceObstacle313(p);if(!current||current->instanceToken!=token)return false;
    }
    return true;
}
}
#include "FusionNativeDiamondFireBall227_41.inc"
struct NativeSourceObstacle313Visuals::Impl
{
    Board* board;std::map<unsigned,std::unique_ptr<FusionAnimation>> models;std::map<unsigned,int64_t> drownBoxes;
    explicit Impl(Board* b):board(b){}
    const FusionAnimation* Find(FusionSourceObstacle313Kind k,uint8_t v,bool source41=false)const{auto i=models.find(ObstacleModelKey41(k,v,source41));return i==models.end()?nullptr:i->second.get();}
};
NativeSourceObstacle313Visuals::NativeSourceObstacle313Visuals(Board* b):mImpl(std::make_unique<Impl>(b)){}
NativeSourceObstacle313Visuals::~NativeSourceObstacle313Visuals()=default;
bool NativeSourceObstacle313Visuals::Ensure(FusionSourceObstacle313Kind k,uint8_t v,std::string& error,bool source41)
{if(k==FusionSourceObstacle313Kind::JackboxBomb){ReanimatorEnsureDefinitionLoaded(REANIM_JACKINTHEBOX,false);return v==0&&Sexy::IMAGE_REANIM_ZOMBIE_JACKBOX_BOX;}if(unsigned(k)<1||(unsigned(k)>7&&k!=FusionSourceObstacle313Kind::SwordQi&&k!=FusionSourceObstacle313Kind::BigSnowBall228&&k!=FusionSourceObstacle313Kind::FootballFlag260)||(k==FusionSourceObstacle313Kind::FootballFlag260?((v&3)>=3||bool(v&~uint8_t(7))):k==FusionSourceObstacle313Kind::DrownWeapon?v>3:k==FusionSourceObstacle313Kind::SpiderWeapon?v!=0:v>1))return false;if(source41&&(k!=FusionSourceObstacle313Kind::DrownWeapon||v>1))return false;if(mImpl->Find(k,v,source41))return true;auto a=std::make_unique<FusionAnimation>();if(!a->Load(mImpl->board->mApp,Path(k,v,source41).string(),error))return false;if(k==FusionSourceObstacle313Kind::FootballFlag260){
 static const char*hashes[]={"11e2c9ce382fc97fa7c4e25d0c68c39b9fbefac4100a84471cb948fbe9094909","3b0e6f0c459ec2e6540771a4b7d41caf86192eef69c14e398877724883274e50","433c5b7af25612d97c317fb4ccea460038bfea8c2832befb444eaf2ada103190"};
 try{FusionAssetInputStream f(Path(k,v));nlohmann::json j;f>>j;if(DrownModelHash41(Path(k,v))!=hashes[v&3]||j.at("sourcePrefab")!="Resources/zombies/_prefab/FootballBoss.prefab"||j.at("nodes").size()!=3||j.at("sprites").size()!=2||!j.at("ignoredBindings").empty()||!j.at("deferredComponents").empty()||!j.contains("sourceFootballFlagClone26041")){error="Exact260 own flag clone differs";return false;}}
 catch(const std::exception&e){error=e.what();return false;}
}if(k==FusionSourceObstacle313Kind::BigSnowBall228){
 try{FusionAssetInputStream f(Path(k,v));nlohmann::json j;f>>j;if(v||DrownModelHash41(Path(k,v))!="0c83b126c6d1bf52ed54d120f0da4853dc1347f221f0d0c00e6bcede06cc97b2"||j.at("sourcePrefab")!="Resources/zombies/ultimatesnowzombie/BigSnowBall.prefab"||j.at("nodes").size()!=2||j.at("sprites").size()!=1||!j.at("ignoredBindings").empty()||!j.at("deferredComponents").empty()){error="Actual BigSnowBall228 prefab/model differs";return false;}}
 catch(const std::exception&e){error=e.what();return false;}
}if(k==FusionSourceObstacle313Kind::SwordQi){
 try{FusionAssetInputStream f(Path(k,v));nlohmann::json j;f>>j;
  if(v>1||DrownModelHash41(Path(k,v))!="499fb7a7bdd26f1af978be2c1d094fedc8b11479800b0f5756d6eb11e6b9b080"||j.at("sourcePrefab")!="Resources/zombies/horsezombie/superhorsezombie/horseboss/Qi.prefab"||j.at("nodes").size()!=2||!j.at("sprites").empty()||!j.at("ignoredBindings").empty()||j.at("deferredComponents")!=nlohmann::json::array({198,199})||!j.contains("sourceGeometryOnly41")){error="Exact SwordQi geometry-only source scope differs";return false;}
 }catch(const std::exception&e){error=e.what();return false;}
}if(k==FusionSourceObstacle313Kind::DrownWeapon){
 try{FusionAssetInputStream file(Path(k,v,source41));nlohmann::json j;file>>j;
  if(source41&&(DrownModelHash41(Path(k,v,source41))!="442d1a2a3b567a34ad72797bce907cf9280ae9d82cd909a682a2bda386c2e096"||j.at("nodes").size()!=2||j.at("sprites").size()!=1||!j.at("ignoredBindings").empty()||!j.at("deferredComponents").empty())){error="Source4.1 DrownWeapon exact model/root scope differs";return false;}
  if(!j.value("static",false)||j.value("sourcePrefab",std::string{})!=((v&2)?"Resources/zombies/zombie_poseidon/weapon.prefab":"Resources/zombies/zombie_drown/weapon.prefab")||j.at("colliders").size()!=1){error="Drown genuine static prefab/collider contract differs";return false;}
  const auto& box=j.at("colliders").at(0);if(box.value("type",std::string{})!="box"||box.value("node",-1)!=0||!box.value("enabled",false)||!box.value("trigger",false)){error="Drown genuine root BoxCollider2D differs";return false;}
  const int64_t id=box.at("fileId").get<int64_t>();if(id<=0)return false;
  if(v&2){auto found=std::find_if(j.at("nodes").begin(),j.at("nodes").end(),[](const auto& n){return n.value("path",std::string{})=="dirt";});
   if(found==j.at("nodes").end()||found->at("parent")!=0){error="Drown big dirt world rotation hierarchy is not supported";return false;}}

  FusionAnimationBoxCollider303 test;FusionAnimationDrawOptions options;options.nodeRotations.push_back({"",0,true});
  if(!a->TryGetBoxCollider303(id,test,"",0,nullptr,-1,1,&options)||!test.enabled||!test.nodeActive){error="Drown actual root collider cannot be sampled";return false;}
  mImpl->drownBoxes[ObstacleModelKey41(k,v,source41)]=id;
 }catch(const std::exception& ex){error=ex.what();return false;}}
if(k==FusionSourceObstacle313Kind::SpiderWeapon){
 try{FusionAssetInputStream f(Path(k,v));nlohmann::json j;f>>j;const auto&circle=j.at("sourceAirCircle58_41");
  if(DrownModelHash41(Path(k,v))!="4b43e7fbfd3f4f7629f8371487770218b2b285dce0fcf19c9b5fb8038da56039"||j.at("sourcePrefab")!="Resources/zombies/zombie_machine/ball.prefab"||
     j.at("nodes").size()!=1||j.at("sprites").size()!=1||!j.at("ignoredBindings").empty()||!j.at("deferredComponents").empty()||
     circle.at("sourceFileId")!=58884547391421755LL||circle.at("node")!=0||circle.at("radius").get<float>()!=1.5750003f||!circle.at("enabled").get<bool>()){
   error="Actual SpiderWeapon Circle58 source/model differs";return false;}
 }catch(const std::exception&e){error=e.what();return false;}
}
if((k==FusionSourceObstacle313Kind::MachineBall||k==FusionSourceObstacle313Kind::BossBall)&&(!a->GetDefaultStateName()||std::string(a->GetDefaultStateName())!="move"||std::abs(a->GetStateDurationSeconds("move")-1.f/.3f)>.0001f)){error="MachineBall genuine move Animator duration/speed differs.";return false;}mImpl->models.emplace(ObstacleModelKey41(k,v,source41),std::move(a));return true;}
float NativeObstacle313Brightness(const Projectile* p,const FusionSourceObstacle313View& d)
{if(p&&d.kind==FusionSourceObstacle313Kind::DrownWeapon)return (d.variant&2)?FusionDrown343Brightness(p->mProjectileAge,d.lastHitAge,d.drownLongFlash):1;
 if(!p||d.kind!=FusionSourceObstacle313Kind::MachineBall||!d.hitCount||p->mProjectileAge<int(d.lastHitAge))return 1;float t=.3f;const int steps=(p->mProjectileAge-int(d.lastHitAge))/2;if(steps>16)return 1;for(int i=0;i<steps;++i)t-=.02f;if(t<=0)return 1;return std::clamp(t>.2f?10-30*t:1+15*t,1.f,4.f);}
namespace {bool Pose(const Projectile* p,const NativeSourceObstacle313Data& d,const char*& state,float& seconds,FusionAnimationDrawOptions& options)
{if(d.kind==FusionSourceObstacle313Kind::ZombieSquash)return NativeSquashItem363Pose(p,d,state,seconds);state=(d.kind==FusionSourceObstacle313Kind::MachineBall||d.kind==FusionSourceObstacle313Kind::BossBall)?"move":"";seconds=0;options.brightnessGain=NativeObstacle313Brightness(p,d);if(d.kind==FusionSourceObstacle313Kind::FootballFlag260){if(!std::isfinite(p->mRotation))return false;
 const float s=std::sin(p->mRotation*.5f),c=std::cos(p->mRotation*.5f);
 options.nodeLocalRotations.push_back({"",d.variant&4?std::array<float,4>{s,c,0,0}:std::array<float,4>{0,0,s,c}});}
 if(d.kind==FusionSourceObstacle313Kind::SwordQi){if(!std::isfinite(p->mRotation))return false;const float sy=std::sin(d.variant?1.178097248f:.392699092f),cy=std::cos(d.variant?1.178097248f:.392699092f),sz=std::sin(p->mRotation*.5f),cz=std::cos(p->mRotation*.5f);options.nodeLocalRotations.push_back({"",{sy*sz,sy*cz,cy*sz,cy*cz}});}if(d.kind==FusionSourceObstacle313Kind::DrownWeapon){if(!std::isfinite(p->mRotation))return false;options.nodeRotations.push_back({"",p->mRotation,true});if(d.variant&2){options.nodeActivityOverrides.push_back({"dirt",d.landed});if(d.landed)options.nodeRotations.push_back({"dirt",-p->mRotation,true});}}if(d.kind!=FusionSourceObstacle313Kind::ZombieSquash&&d.kind!=FusionSourceObstacle313Kind::MachineBall&&d.kind!=FusionSourceObstacle313Kind::BossBall)return true;auto* r=Clock(p,d);if(!r||r->mDead||r->mFrameCount<=0)return false;seconds=(float(r->mLoopCount)+r->mAnimTime)/.3f;return std::isfinite(seconds);}}
bool NativeSourceObstacle313Visuals::Draw(Sexy::Graphics* g,Projectile* p,const NativeSourceObstacle313Data& d)const
{if(d.kind==FusionSourceObstacle313Kind::JackboxBomb){auto*image=Sexy::IMAGE_REANIM_ZOMBIE_JACKBOX_BOX;if(!image)return false;g->DrawImage(image,int(p->mPosX+20-p->mX-image->GetWidth()/2),int(p->mPosY+20-p->mY-image->GetHeight()/2));return true;}const auto* a=mImpl->Find(d.kind,d.variant,d.drownSource41);if(!a)return false;const char* state=nullptr;float t=0;FusionAnimationDrawOptions o;if(!Pose(p,d,state,t,o))return false;a->DrawPose(g,p->mPosX+20-p->mX,p->mPosY+20-p->mY,.6f*(d.kind==FusionSourceObstacle313Kind::BossBall?FusionBossBall366Scale(p->mProjectileAge):1.f),state,t,nullptr,-1,1,&o);return true;}
bool NativeSourceObstacle313Visuals::Box313(const Projectile* p,const NativeSourceObstacle313Data& d,FusionAnimationBoxCollider303& out)const
{const auto* a=mImpl->Find(d.kind,d.variant,d.drownSource41);if(!a||(d.kind!=FusionSourceObstacle313Kind::SwordQi&&d.kind!=FusionSourceObstacle313Kind::MachineBall&&d.kind!=FusionSourceObstacle313Kind::BossBall&&d.kind!=FusionSourceObstacle313Kind::DrownWeapon))return false;const char* state=nullptr;float t=0;FusionAnimationDrawOptions o;
 if(!Pose(p,d,state,t,o))return false;FusionAnimationBoxCollider303 box;
 if(!a->TryGetBoxCollider303(d.kind==FusionSourceObstacle313Kind::SwordQi?61099118695303065LL:d.kind==FusionSourceObstacle313Kind::DrownWeapon?mImpl->drownBoxes.at(ObstacleModelKey41(d.kind,d.variant,d.drownSource41)):61025901758691103LL,box,state,t,nullptr,-1,1,&o))return false;
 if(d.kind==FusionSourceObstacle313Kind::BossBall){const float scale=FusionBossBall366Scale(p->mProjectileAge);for(auto& c:box.corners){c[0]*=scale;c[1]*=scale;}for(auto& x:box.aabb)x*=scale;}
 out=box;return true;}
bool NativeSourceObstacle313Visuals::AirCenter41(const Projectile*p,const NativeSourceObstacle313Data&d,float&x,float&y,bool&hasCol,bool&enabled)const
{
 hasCol=enabled=false;if(!p)return false;
 if(d.kind==FusionSourceObstacle313Kind::DrownWeapon){FusionAnimationBoxCollider303 box;if(!Box313(p,d,box))return false;
  hasCol=true;enabled=box.enabled&&box.nodeActive;
  if(!enabled)return NativeSourcePointToBoard313(p->mBoard,0,float(p->mBoard->GridToPixelY(0,0)+50),0,0,x,y); // Unity empty-bounds adapter.
  // Same real model/rotation/.6 projection as the existing source collider,
  // before Rect's integer rounding. Do not filter disabled components here.
  x=p->mPosX+20+30.f*(box.aabb[0]+box.aabb[2]);y=p->mPosY+20-30.f*(box.aabb[1]+box.aabb[3]);return std::isfinite(x)&&std::isfinite(y);}
 if(d.kind!=FusionSourceObstacle313Kind::SpiderWeapon)return false;
 const auto*a=mImpl->Find(d.kind,d.variant,false);if(!a)return false;
 float sx=0,sy=0;if(!a->TryGetNodeOffset("",sx,sy,nullptr,0))return false;
 // Actual root Circle58 58884547391421755: enabled1, offset(0,0), no
 // source enabled/active writers in this concrete class. Radius is irrelevant
 // to bounds.center; root TRS is still composed by the actual model reader.
 hasCol=enabled=true;x=p->mPosX+20+60.f*sx;y=p->mPosY+20-60.f*sy;return std::isfinite(x)&&std::isfinite(y);
}
bool NativeSourceObstacle313Visuals::AirCollider41(const Projectile*p,const NativeSourceObstacle313Data&d,NativeSourceAirCollider41&out)const
{
 if(!p)return false;NativeSourceAirCollider41 shape;
 if(d.kind==FusionSourceObstacle313Kind::DrownWeapon){
  FusionAnimationBoxCollider303 box;if(!Box313(p,d,box))return false;
  shape.shape=NativeSourceAirCollider41Shape::Box;shape.hasCol=true;shape.enabled=box.enabled&&box.nodeActive;
  for(unsigned i=0;i<4;++i)shape.corners[i]={p->mPosX+20+60.f*box.corners[i][0],p->mPosY+20-60.f*box.corners[i][1]};
  shape.centerX=p->mPosX+20+30.f*(box.aabb[0]+box.aabb[2]);shape.centerY=p->mPosY+20-30.f*(box.aabb[1]+box.aabb[3]);
 }else if(d.kind==FusionSourceObstacle313Kind::SpiderWeapon){
  const auto*a=mImpl->Find(d.kind,d.variant,false);if(!a)return false;
  const char*state=nullptr;float seconds=0;FusionAnimationDrawOptions options;if(!Pose(p,d,state,seconds,options))return false;
  std::array<float,6>matrix;bool active=false;
  if(!a->TryGetNodeTransform("",matrix,state,seconds,nullptr,-1,1,&options)||!a->TryGetNodeActivity("",active,state,seconds,nullptr,-1,1,&options))return false;
  // Actual root Circle58 radius1.5750003, offset0; Unity scales a circle by
  // the largest world basis magnitude. This exact root is uniform.23000002.
  const float scale=(std::max)(std::hypot(matrix[0],matrix[1]),std::hypot(matrix[2],matrix[3]));
  shape.shape=NativeSourceAirCollider41Shape::Circle;shape.hasCol=true;shape.enabled=active;
  shape.centerX=p->mPosX+20+60.f*matrix[4];shape.centerY=p->mPosY+20-60.f*matrix[5];shape.radius=60.f*1.5750003f*scale;
 }else return false;
 if(!std::isfinite(shape.centerX)||!std::isfinite(shape.centerY)||!std::isfinite(shape.radius)||shape.radius<0)return false;
 for(const auto&point:shape.corners)if(!std::isfinite(point[0])||!std::isfinite(point[1]))return false;
 out=shape;return true;
}
bool NativeSourceObstacle313Visuals::Rect(const Projectile* p,const NativeSourceObstacle313Data& d,Sexy::Rect& out)const
{if(d.kind==FusionSourceObstacle313Kind::JackboxBomb){out=Sexy::Rect();return true;}FusionAnimationBoxCollider303 box;if(!Box313(p,d,box)||!box.enabled||!box.nodeActive)return false;const float x=p->mPosX+20,y=p->mPosY+20;const int left=int(std::floor(x+60*box.aabb[0])),top=int(std::floor(y-60*box.aabb[3]));out=Sexy::Rect(left,top,int(std::ceil(x+60*box.aabb[2]))-left,int(std::ceil(y-60*box.aabb[1]))-top);return true;}
bool GetNativeSourceObstacle313Box(const Projectile* p,FusionAnimationBoxCollider303& out)
{const auto* d=GetNativeSourceObstacle313(p);auto* v=Visuals(p?p->mBoard:nullptr,false);return d&&v&&v->Box313(p,*d,out);}
NativeSourceObstacle313Data* EditNativeSourceObstacle313(Projectile* p,bool create)
{auto* c=GetNativeContext(p?p->mBoard:nullptr);if(!c||!p)return nullptr;const uint32_t uid=p->mBoard->mProjectiles.DataArrayGetID(p);if(!uid)return nullptr;auto i=c->sourceObstacles313.find(uid);if(i==c->sourceObstacles313.end()){if(!create)return nullptr;i=c->sourceObstacles313.emplace(uid,NativeSourceObstacle313Data{}).first;}return &i->second;}
const NativeSourceObstacle313Data* GetNativeSourceObstacle313(const Projectile* p){return EditNativeSourceObstacle313(const_cast<Projectile*>(p));}
namespace {bool Resources(Board* b,const FusionSourceObstacle313Spawn& s,std::string* error)
{
 if(s.kind!=FusionSourceObstacle313Kind::SwordQi&&(s.swordQiDamage41||s.swordQiRemaining41||s.swordQiFree41||s.swordQiVelocityX41||s.swordQiVelocityY41||s.swordQiRotation41))return false;
 if(s.kind!=FusionSourceObstacle313Kind::BigSnowBall228&&(s.bigSnowBallDamage22841||s.bigSnowBallVelocityX22841||s.bigSnowBallVelocityY22841))return false;

    if(s.kind==FusionSourceObstacle313Kind::JackboxBomb){if(!World(b)||s.variant||s.targetPlantId||s.targetPlantToken||s.jackboxPlantDamage41!=500||s.jackboxZombieDamage41!=1800||!std::isfinite(s.jackboxVelocityX41)||!std::isfinite(s.jackboxVelocityY41)||std::abs(s.jackboxVelocityX41)>100||std::abs(s.jackboxVelocityY41)>100)return false;auto*v=Visuals(b,true);std::string why;return v&&v->Ensure(s.kind,0,why)&&EnsureNativeSourceEffect269(b,42,error)&&LawnNet::NetSourceSound284Ready(b->mApp,43);}
    if(s.kind==FusionSourceObstacle313Kind::BigSnowBall228){
     if(!World(b)||s.ownerId||s.ownerToken||s.targetPlantId||s.targetPlantToken||s.fromHypno||s.variant||s.row<0||s.row>=GetNativeFusionRowCount(b)||s.bigSnowBallDamage22841<0||!std::isfinite(s.bigSnowBallVelocityX22841)||!std::isfinite(s.bigSnowBallVelocityY22841)||std::abs(s.bigSnowBallVelocityX22841)>100||std::abs(s.bigSnowBallVelocityY22841)>100)return false;
     auto*v=Visuals(b,true);std::string why;return v&&v->Ensure(s.kind,0,why);
    }
    if(s.bigSnowBallDamage22841||s.bigSnowBallVelocityX22841||s.bigSnowBallVelocityY22841)return false;
    if(s.kind==FusionSourceObstacle313Kind::FootballFlag260){
     if(!World(b)||!s.ownerId||!s.ownerToken||s.targetPlantId||s.targetPlantToken||s.fromHypno||(s.variant&3)>=3||(s.variant&~uint8_t(7))||s.row<0||s.row>=GetNativeFusionRowCount(b)||!std::isfinite(s.centerX)||!std::isfinite(s.centerY)||!std::isfinite(s.groundY))return false;
     auto*v=Visuals(b,true);std::string why;return v&&v->Ensure(s.kind,s.variant,why);
    }
    if(s.kind==FusionSourceObstacle313Kind::SwordQi){
     if(!World(b)||s.ownerId||s.ownerToken||s.targetPlantId||s.targetPlantToken||s.fromHypno||s.variant>1||s.row<0||s.row>=GetNativeFusionRowCount(b)||s.swordQiDamage41<0||!std::isfinite(s.swordQiRemaining41)||s.swordQiRemaining41<=0||s.swordQiRemaining41>3||!std::isfinite(s.swordQiVelocityX41)||!std::isfinite(s.swordQiVelocityY41)||!std::isfinite(s.swordQiRotation41)||std::abs(s.swordQiVelocityX41)>100||std::abs(s.swordQiVelocityY41)>100)return false;
     auto*v=Visuals(b,true);std::string why;return v&&v->Ensure(s.kind,s.variant,why);
    }
    if(s.swordQiDamage41||s.swordQiRemaining41||s.swordQiFree41||s.swordQiVelocityX41||s.swordQiVelocityY41||s.swordQiRotation41)return false;
    if(s.kind==FusionSourceObstacle313Kind::ZombieSquash)
    {
        if(!World(b)||s.row<0||s.row>=GetNativeFusionRowCount(b)||!s.ownerId||!s.ownerToken||s.variant>1||(s.squashGourmet41&&s.variant!=0)||s.squashColumn>=10||s.fromHypno||s.targetPlantId||s.targetPlantToken||!std::isfinite(s.centerX)||!std::isfinite(s.centerY)||!std::isfinite(s.groundY))return false;
        auto* v=Visuals(b,true);std::string why;if(!v||!v->Ensure(s.kind,s.variant,why)||!ClockReady(b))return false;return true;
    }
    if(s.zombieBallPlant41){if(!World(b)||!NativeSourceDamage41WorldSupported(b)||s.kind!=FusionSourceObstacle313Kind::MachineBall||s.variant||s.zombieBallDamage41!=40||s.ownerId||s.ownerToken||s.fromHypno||s.targetPlantId||s.targetPlantToken)return false;auto*v=Visuals(b,true);std::string why;return v&&v->Ensure(s.kind,0,why)&&ClockReady(b)&&EnsureNativeSourceEffect269(b,63,error);}
    if(s.zombieBallDamage41)return false;
    if(!World(b)||unsigned(s.kind)<2||unsigned(s.kind)>7||s.row<0||s.row>=GetNativeFusionRowCount(b)||!s.ownerId||!s.ownerToken||s.variant>1||!std::isfinite(s.centerX)||!std::isfinite(s.centerY)||!std::isfinite(s.groundY))return Reject("Source obstacle actual world/factory identity unavailable.",error);
    if(s.targetPlantId||s.targetPlantToken||(s.kind!=FusionSourceObstacle313Kind::KirovBomb&&s.kind!=FusionSourceObstacle313Kind::SpiderWeapon&&s.fromHypno)||(s.kind==FusionSourceObstacle313Kind::SpiderWeapon&&s.variant))return false;
    if(s.kind==FusionSourceObstacle313Kind::BossBall){if((s.sourceBirthVelocityX366!= -.75f&&s.sourceBirthVelocityX366!= -1.5f)||s.growthRenderOrder366<0)return false;}else if(s.sourceBirthVelocityX366||s.growthRenderOrder366)return false;
    std::string e;auto* v=Visuals(b,true);if(!v||!v->Ensure(s.kind,s.variant,e)){if(error)*error=e;return false;}
    for(uint16_t fx:(s.kind==FusionSourceObstacle313Kind::MachineBall||s.kind==FusionSourceObstacle313Kind::BossBall)?std::initializer_list<uint16_t>{63,64}:std::initializer_list<uint16_t>{41,42})if(NativeSourceEffectParticle269(fx)<0||!EnsureNativeSourceEffect269(b,fx,error))return false;
    if(s.kind==FusionSourceObstacle313Kind::MachineBall||s.kind==FusionSourceObstacle313Kind::BossBall){ReanimatorEnsureDefinitionLoaded(REANIM_ZOMBIE,false);if(!ClockReady(b))return Reject("MachineBall actual R/A peak unavailable.",error);}
    if(s.kind==FusionSourceObstacle313Kind::SuperBall){const uint16_t child=40;if(!EnsureNativeSourceZombieClosure280(b,std::span(&child,1),error)||!CanAllocateNativeSourceZombieBatch280(b,std::span(&child,1),error))return false;}
    return true;
}}
bool CanCreateNativeExtendedObstacle313(Board* b,const FusionSourceObstacle313Spawn& s,std::string* error)
{return Resources(b,s,error)&&b->mProjectiles.mBlock&&b->mProjectiles.mSize<b->mProjectiles.mMaxSize;}
bool InitializeNativeExtendedObstacle313(Projectile* p,const FusionSourceObstacle313Spawn& s,NativeSourceObstacle313Data& d,std::string* error)
{if(!p||!Resources(p->mBoard,s,error))return false;d={};d.kind=s.kind;d.instanceToken=p->mBoard->mProjectiles.DataArrayGetID(p);d.ownerId=s.ownerId;d.ownerToken=s.ownerToken;d.fromHypno=s.fromHypno;d.variant=s.variant;d.growthRenderOrder366=s.growthRenderOrder366;d.squashGourmet41=s.squashGourmet41;d.spiderSubmarine311=s.spiderSubmarine311;d.zombieBallPlant41=s.zombieBallPlant41;d.zombieBallDamage41=s.zombieBallDamage41;d.zombieBallStartPending41=s.zombieBallPlant41;d.jackboxPlantDamage41=s.jackboxPlantDamage41;d.jackboxZombieDamage41=s.jackboxZombieDamage41;d.kirovDamage41=s.kirovDamage41;d.kirovPlantDamageType41=s.kirovPlantDamageType41;p->mPosX=s.centerX-20;p->mPosY=s.centerY-20;p->mPosZ=0;p->mShadowY=s.groundY;p->mRenderOrder=s.renderOrder;p->mVelX=p->mVelY=p->mVelZ=p->mAccZ=0;p->mRotation=0;p->mProjectileAge=0;p->mX=int(p->mPosX);p->mY=int(p->mPosY);if(s.kind==FusionSourceObstacle313Kind::SpiderWeapon)p->mVelX=(s.fromHypno?4.f:-4.f)*float(kFusionBasePixelsX)*.01f;
if(s.kind==FusionSourceObstacle313Kind::BigSnowBall228){d.bigSnowBallDamage22841=s.bigSnowBallDamage22841;d.bigSnowBallBornFrame22841=p->mBoard->mMainCounter;
 p->mVelX=s.bigSnowBallVelocityX22841*float(kFusionBasePixelsX)*.01f;p->mVelY=-s.bigSnowBallVelocityY22841*float(GetNativeFusionPixelsY(p->mBoard))*.01f;d.velocityX=p->mVelX;d.velocityY=p->mVelY;}
if(s.kind==FusionSourceObstacle313Kind::SwordQi){d.swordQiDamage41=s.swordQiDamage41;d.swordQiRemaining41=s.swordQiRemaining41;d.swordQiFree41=s.swordQiFree41;d.swordQiBornFrame41=p->mBoard->mMainCounter;
 p->mVelX=s.swordQiVelocityX41*float(kFusionBasePixelsX)*.01f;p->mVelY=-s.swordQiVelocityY41*float(GetNativeFusionPixelsY(p->mBoard))*.01f;p->mRotation=s.swordQiRotation41;
 d.velocityX=p->mVelX;d.velocityY=p->mVelY;}
if(s.kind==FusionSourceObstacle313Kind::JackboxBomb){p->mVelX=s.jackboxVelocityX41*float(kFusionBasePixelsX)*.01f;p->mVelY=-s.jackboxVelocityY41*float(GetNativeFusionPixelsY(p->mBoard))*.01f;}
if(s.kind==FusionSourceObstacle313Kind::SuperBall){p->mVelX=-3.f*float(kFusionBasePixelsX)*.01f;p->mVelY=-2.f*float(GetNativeFusionPixelsY(p->mBoard))*.01f;}if(s.kind==FusionSourceObstacle313Kind::ZombieSquash){if(!AllocateClock(p,d)||!InitializeNativeSquashItem363(p,s.squashColumn,s.squashFire))return false;}if(s.kind==FusionSourceObstacle313Kind::MachineBall||s.kind==FusionSourceObstacle313Kind::BossBall){p->mVelX=(s.kind==FusionSourceObstacle313Kind::BossBall?s.sourceBirthVelocityX366:-.5f)*float(kFusionBasePixelsX)*.01f;if(!AllocateClock(p,d))return false;}return FusionSourceObstacle313ControllerValid(d);}
bool UpdateNativeExtendedObstacle313(Projectile* p)
{auto* d=EditNativeSourceObstacle313(p);if(!d||d->kind==FusionSourceObstacle313Kind::DrownWeapon)return false;if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING||d->failed||d->tick==p->mBoard->mMainCounter)return true;d->tick=p->mBoard->mMainCounter;bool ok=false;if(d->kind==FusionSourceObstacle313Kind::FootballFlag260){if(!UpdateNativeFootballFlag26041(p))Failed(p,"260 flag continuation unavailable");return true;}if(d->kind==FusionSourceObstacle313Kind::BigSnowBall228){if(!BigSnowBall22841(p,*d))Failed(p,"BigSnowBall228 landing receiver unavailable");return true;}if(d->kind==FusionSourceObstacle313Kind::SwordQi){if(!SwordQi41(p,*d))Failed(p,"SwordQi real root/Enter receiver unavailable");return true;}if(d->kind==FusionSourceObstacle313Kind::JackboxBomb)ok=JackboxBomb41(p,*d);else if(d->kind==FusionSourceObstacle313Kind::KirovBomb)ok=Kirov(p,*d);else if(d->kind==FusionSourceObstacle313Kind::SuperBall)ok=Super(p,*d);else if(d->kind==FusionSourceObstacle313Kind::MachineBall)ok=d->zombieBallPlant41?StepNativeSourceDiamondFireBall227_41(p,*d):Machine(p,*d);else if(d->kind==FusionSourceObstacle313Kind::BossBall)ok=BossBall366(p,*d);if(!ok&&!p->mDead)Failed(p,"Prepared source obstacle operation failed; no replay after mutation.");return true;}
bool DrawNativeExtendedObstacle313(Sexy::Graphics* g,Projectile* p){const auto* d=GetNativeSourceObstacle313(p);if(!d||d->kind==FusionSourceObstacle313Kind::DrownWeapon)return false;auto* v=Visuals(p->mBoard,false);if(v)v->Draw(g,p,*d);return true;}
bool GetNativeExtendedObstacle313Rect(const Projectile* p,Sexy::Rect& out){const auto* d=GetNativeSourceObstacle313(p);auto* v=Visuals(p?p->mBoard:nullptr,false);return d&&v&&v->Rect(p,*d,out);}
bool CaptureNativeObstacle313Clock(const Projectile* p,LawnNet::NetZombieAnimState& out)
{const auto* d=GetNativeSourceObstacle313(p);if(!d)return false;LawnNet::NetZombieAnimState c;if(d->kind!=FusionSourceObstacle313Kind::ZombieSquash&&d->kind!=FusionSourceObstacle313Kind::MachineBall&&d->kind!=FusionSourceObstacle313Kind::BossBall){out=c;return true;}const auto* r=Clock(p,*d);if(!r||r->mFrameStart<0||r->mFrameCount<=0)return false;c.mPresent=true;c.mDead=r->mDead;c.mFrameStart=uint16_t(r->mFrameStart);c.mFrameCount=uint16_t(r->mFrameCount);c.mAnimTime=r->mAnimTime;c.mAnimRate=r->mAnimRate;c.mLoopType=uint8_t(r->mLoopType);c.mLoopCount=r->mLoopCount;if(!LawnNet::NetZombieAnimStateFitsFrames(c,r->mDefinition->mTracks.tracks[0].mTransforms.count))return false;out=c;return true;}
bool AdoptNativeObstacle313Clock(Projectile* p,NativeSourceObstacle313Data& d,const LawnNet::NetZombieAnimState& c)
{auto copy=d;copy.clock=c;if(!FusionSourceObstacle313ViewValid(copy))return false;if(d.kind!=FusionSourceObstacle313Kind::ZombieSquash&&d.kind!=FusionSourceObstacle313Kind::MachineBall&&d.kind!=FusionSourceObstacle313Kind::BossBall)return true;if(!AllocateClock(p,d))return false;auto* r=Clock(p,d);if(!LawnNet::NetZombieAnimStateFitsFrames(c,r->mDefinition->mTracks.tracks[0].mTransforms.count))return false;r->mFrameStart=c.mFrameStart;r->mFrameCount=c.mFrameCount;r->mAnimTime=r->mLastFrameTime=c.mAnimTime;r->mAnimRate=c.mAnimRate;r->mLoopType=ReanimLoopType(c.mLoopType);r->mLoopCount=c.mLoopCount;d.clock=c;return true;}
bool RetireNativeSourceZombieBalls366(Board* b)
{
 if(!World(b)||b->mApp->NetIsClient()||!EnsureNativeSourceEffect269(b,63)||!EnsureNativeSourceEffect269(b,64))return false;
 std::vector<uint32_t> ids;Projectile* p=nullptr;while(b->mProjectiles.IterateNext(p)){const auto* d=GetNativeSourceObstacle313(p);if(!p->mDead&&d&&(d->kind==FusionSourceObstacle313Kind::MachineBall||d->kind==FusionSourceObstacle313Kind::BossBall))ids.push_back(b->mProjectiles.DataArrayGetID(p));}
 auto* app=b->mApp;const uint32_t epoch=GetNativeContext(b)->epoch;
 for(auto uid:ids){if(app->mBoard!=b||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;p=b->mProjectiles.DataArrayTryToGet(uid);auto* d=p?EditNativeSourceObstacle313(p):nullptr;if(p&&!p->mDead&&d&&!DieBall(p,*d))return false;}
 return true;
}
void RemoveNativeObstacle313Clock(Projectile* p,NativeSourceObstacle313Data& d){if(auto* r=Clock(p,d))RegisterNativeSourceGraphClock313(r,false);d.clockUID=0;}
#include "FusionNativeAirProjectile41.inc"

}
