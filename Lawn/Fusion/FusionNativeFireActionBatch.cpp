#include "FusionGeneratedKernel41Rules.h"
#include "FusionSourceCabbageFume1369_41.h"
#include "FusionNativeThrowLandEvent17_41.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativeWorldRemainder269.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeLobber.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeEffects269.h"
#include "FusionNativeIFVBlover961_41.h"
#include "FusionNativePuffChomper1459_41.h"
#include "FusionSourceKnockBack41.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeExtendedZombie347.h"
#include "FusionMiasmaCollision41.h"
#include "FusionNativeProjectileBuff369.h"
#include "FusionNativeTravelConsumers369.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativePlantwalker41.h"
#include "FusionNativeGarg41.h"
#include "FusionSourceSquash41Rules.h"
#include "FusionSourceTorch41Rules.h"
#include "FusionNativeCompanions269.h"
#include "FusionNativeShooter267.h"
#include "FusionNativeShooterBatch.h"
#include "FusionShooter267Rules.h"
#include "FusionNative.h"
#include "FusionNativeAdventure273.h"
#include "FusionNativeZombies.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeSummonPlants269.h"
#include "FusionAction266Rules.h"
#include "FusionAnimation.h"
#include "FusionSourceMine41Geometry.generated.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativeTravelUltimate370.h"
#include "FusionNativeZombie313Dispatch.h"
#include "FusionNativeMorePlants269Backend.h"
#include "FusionNativeUmbrellaBatch.h"
#include "FusionNativeSeaLantern267.h"
#include "FusionNativeFire.h"
#include "FusionNativeUltimateTorch41.h"
#include "FusionNativeCold.h"
#include "FusionNativePoison.h"
#include "FusionNativeGarlic.h"
#include "FusionSourceChomper41Rules.h"
#include "FusionNativePlantDisable363.h"
#include "FusionZombieControl41.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativeBasePlants.h"
#include "FusionNativePlacement.h"
#include "FusionNativeVisual.h"
#include "FusionNativeDeath.h"
#include "FusionNativeAction266.h"
#include "FusionDefenderRules.h"
#include "FusionNativeDefender.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionStraightProjectileRules.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../Board.h"
#include "../Net/NetCommon.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include "../../Resources.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../Sexy.TodLib/TodParticle.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <unordered_set>
#include <vector>

namespace LawnFusion
{
namespace
{
constexpr double PX=72.0/1.35,PY=100.0/1.67;
constexpr double SquashScale=.061242823;
constexpr double SquashImageY=2.25*SquashScale;
constexpr double SquashShadowY=10.0*SquashScale;
bool Current(const GameObject* o)
{ return o&&o->mApp&&o->mBoard&&o->mApp->mBoard==o->mBoard&&IsNativeFusionBoard(o->mBoard)&&NativeFusionBackgroundValid(static_cast<uint8_t>(o->mBoard->mBackground)); }
bool Host(const GameObject* o)
{ return Current(o)&&!o->mApp->NetIsClient()&&!o->mNetGhost; }
bool Playing(const GameObject* o)
{ return Host(o)&&!o->mBoard->mPaused&&o->mApp->mGameScene==SCENE_PLAYING; }
const FusionFireActionProfile* Profile(const Plant* p)
{
    const auto* d=GetNativePlantData(p);
    static const FusionFireActionProfile hypno{1176,FusionFireActionFamily::Blover,300,true};
    if(d&&d->kind==1176&&FusionUsesSource41Plant(1176))return Current(p)&&GetNativeSeedForPlant(d->kind)==p->mSeedType?&hypno:nullptr;
    static const FusionFireActionProfile sun{1348,FusionFireActionFamily::Blover,300,true};
    if(d&&d->kind==1348&&FusionUsesSource41Plant(1348))return Current(p)&&GetNativeSeedForPlant(d->kind)==p->mSeedType?&sun:nullptr;
    static const FusionFireActionProfile garlic{1181,FusionFireActionFamily::Blover,300,true};
    if(d&&d->kind==1181&&FusionUsesSource41Plant(1181))return Current(p)&&GetNativeSeedForPlant(d->kind)==p->mSeedType?&garlic:nullptr;
    static const FusionFireActionProfile sea{1086,FusionFireActionFamily::Blover,300,true};
    const auto* profile=d?(d->kind==1086&&FusionUsesSource41Plant(1086)?&sea:FindFusionFireActionProfile(d->kind)):nullptr;
    return Current(p)&&profile&&profile->enabled&&GetNativeSeedForPlant(d->kind)==p->mSeedType?profile:nullptr;
}
bool Target(Zombie* z)
{
    return Host(z)&&!z->mDead&&!z->IsDeadOrDying()&&IsNativeFusionGroundZombie(z)&&
        !z->mMindControlled&&!z->IsFlying()&&(!GetNativeSourceZombieData(z)||(!z->mInPool&&!z->mOnHighGround));
}
int Ticks(double key,float speed)
{ int ticks=0;return TryGetFusionFireActionTicks(key,speed,ticks)?ticks:0; }
void Ground(Plant* p,float& x,float& y)
{
    x=static_cast<float>(p->mBoard->GetCellCenterX(p->mPlantCol,p->mRow));
    y=static_cast<float>(p->mBoard->GridToPixelY(p->mPlantCol,p->mRow)+50);
    p->GetShadowCenter(x,y);
}
void Particle(Board* b,float x,float y,ParticleEffect effect)
{
    b->mApp->AddTodParticle(x,y,RENDER_LAYER_TOP,effect);
    LawnNet::NetBroadcastParticle(b->mApp,x,y,RENDER_LAYER_TOP,effect);
}
bool Area(Plant* p,Zombie* z,double width)
{
    if(!Target(z)||z->mBoard!=p->mBoard||z->mRow!=p->mRow)return false;
    float x=0,y=0;Ground(p,x,y);const auto r=z->GetZombieRect();
    return r.mX<=x+width*.5*PX&&r.mX+r.mWidth>=x-width*.5*PX&&
        r.mY<=y+width*.5*PY&&r.mY+r.mHeight>=y-width*.5*PY;
}
void MoveKnockBackCore41(Zombie*z,double distance,float x,bool real)
{
    auto* b=z->mBoard;
    const double origin=b->GetCellCenterX(0,z->mRow);
    const double sourceX=(x-origin)/PX-4.8;
    // Zombie.Awake copies Board.zombieMaxX, not the plant vision boundary.
    const double right=1.35*(b->GetColumnCount()-1)-4.8+4.0;
    if(const auto* d=GetNativeSourceZombieData(z);d&&FusionUsesSource41Zombie(d->kind)&&(d->kind==256||d->kind==257))distance/=5.; // Actual675E10/PE CB70=5.
    double moved=sourceX;
    // Actual virtual79 accepts signed distances too. Keep the reference231
    // pure policy unchanged; only admitted source41 actors use source math.
    const auto* source=GetNativeSourceZombieData(z);
    if(real||(source&&FusionUsesSource41Zombie(source->kind))){if(!std::isfinite(distance))return;const double edge=right-2.2;moved=sourceX>edge?sourceX:(std::min)(sourceX+distance,edge);}
    else if(!TryGetFusionFireKnockBack(sourceX,right,distance,moved))return;
    z->mPosX+=static_cast<float>((moved-sourceX)*PX);z->mX=static_cast<int>(z->mPosX);
}
void KnockBack(Zombie* z,double distance,bool real=false)
{
    if(!real){const auto*d=GetNativeSourceZombieData(z);if(d&&d->kind==233&&FusionUsesSource41Zombie(233)){if(NativeGarg41KnockBackNoop(z))return;real=true;}}
    bool source313=false;if(!real&&NativeZombie313StatusTarget(z,FusionExtendedEffect313::Knockback,source313)&&!source313)return;
    float x=0,y=0;if(!GetNativeBaseZombieGroundAnchor(z,x,y))return;
    MoveKnockBackCore41(z,distance,x,real);
}
bool SpawnRight(Plant* p,uint16_t kind,int first)
{
    auto provenance=*GetNativePlantData(p);provenance.kind=kind;
    for(int c=first;c<p->mBoard->GetColumnCount();++c)
        if(TrySpawnNativeFusionPlant(p->mBoard,c,p->mRow,provenance))return true;
    return false;
}

bool PrepareSource41ThreeChild(const NativeProjectileData& input,uint8_t phase,NativeProjectileData& child)
{
    if(!input.sourceRevision41)return true; // Reference231 path is byte-for-byte untouched.
    if(input.isZombieBullet||
       !NativeProjectileSource41FieldsValid(input)||(phase!=0&&phase!=3&&phase!=4))return false;
    // Actual CreateInheritedBullet creates a fresh SetBullet, copies Damage+20
    // and C4 ONLY. Report is InitData -1, clocks0; side calls explicitly useway2.
    child.sourceShootByZombie41=input.sourceShootByZombie41;
    if(!PrepareNativeProjectileSource41(child,-1,phase==3||phase==4?2:0))return false;child.sourceCapturedAttack41=input.sourceCapturedAttack41;return NativeProjectileSource41FieldsValid(child);
}

Projectile* Emit(Plant* p,uint16_t kind,int damage,int row,uint8_t special,
    float x,float y,uint8_t fire=0,const NativeProjectileData* inherited=nullptr)
{
    auto* b=p->mBoard;
    NativeProjectileData data;data.kind=kind;data.damage=damage;data.specialType=special;data.fireState=fire;
    if(fire){data.lastTorchId=p->mNetId;data.lastTorchToken=GetNativePlantData(p)->instanceToken;data.effectVariant=kind==0&&!inherited?1:0;}
    if (inherited)
    {
        const int base=NativeProjectileValidationDamage369(*inherited)+20;
        data.damage=inherited->damage+20;
        data.sourceUnmodifiedDamage369=data.damage==base?0:base;
        data.isZombieBullet=inherited->isZombieBullet;
        if(!PrepareSource41ThreeChild(*inherited,special,data))return nullptr;
    }
    if(!inherited&&FusionUsesSource41Plant(1063)&&GetNativePlantData(p)->kind==1063&&kind==28)
        if(!PrepareNativeProjectileSource41(data,1063,0))return nullptr;
    const auto type=fire?PROJECTILE_FIREBALL:PROJECTILE_PEA;
    const auto motion=special==3||special==4?MOTION_THREEPEATER:MOTION_STRAIGHT;
    if(!NativeProjectileMetadataValid(data,type,motion))return nullptr;
    auto* shot=b->AddProjectile(static_cast<int>(x-20),static_cast<int>(y-20),p->mRenderOrder+1,row,type);
    if(!shot)return nullptr;
    shot->mPosX=x-20;shot->mPosY=y-20;shot->mX=static_cast<int>(shot->mPosX);shot->mY=static_cast<int>(shot->mPosY);
    shot->mVelX=3.2f;shot->mVelY=0;shot->mPosZ=0;shot->mShadowY=y;
    shot->mMotionType=motion;
    if(!shot->mNetId)shot->mNetId=b->NetAllocId();
    if(!shot->mNetId||!AttachNativeTravelProjectile369(p,shot,data)){shot->Die();return nullptr;}
    return shot;
}
bool EmitThree(Plant* p,uint16_t kind,int damage,bool hot)
{
    if(!Playing(p)||p->mDead||!p->mNetId||p->mBoard->mProjectiles.mSize+3>p->mBoard->mProjectiles.mMaxSize||
        !EnsureNativeProjectileVisuals(p->mBoard,kind))return false;
    float x=0,y=0;Ground(p,x,y);
    // Native-art muzzle adaptation: reuse this actor's native shadow and the
    // established Threepeater head height, not an editor prefab root position.
    y-=static_cast<float>(.8*PY);
    struct Shot { int row;uint8_t phase;float x; };
    Shot specs[3]={{p->mRow,0,x},
        {p->mRow? p->mRow-1:p->mRow,static_cast<uint8_t>(p->mRow?3:0),x},
        {p->mRow+1<kNativeFusionRows?p->mRow+1:p->mRow,static_cast<uint8_t>(p->mRow+1<kNativeFusionRows?4:0),x}};
    // Source ThreeTorch emits edge-lane extras immediately at X+.5. ThreeSpike
    // instead queues its one missing edge shot for.2s in the native field.
    if(hot)
    {
        if(!p->mRow)specs[1].x+=static_cast<float>(.5*PX);
        if(p->mRow+1==kNativeFusionRows)specs[2].x+=static_cast<float>(.5*PX);
    }
    std::vector<Projectile*> staged;
    for(int i=0;i<3;++i)
    {
        if(!hot&&i&&specs[i].phase==0){p->mDoSpecialCountdown=21;continue;}
        auto* shot=Emit(p,kind,damage,specs[i].row,specs[i].phase,specs[i].x,y,hot?1:0);
        if(!shot){for(auto* old:staged)old->Die();return false;}staged.push_back(shot);
    }
    LawnNet::NetTrace("Fusion native FireAction three plant=%u kind=%u payload=%u count=%zu hot=%d tick=%d",
        p->mNetId,GetNativePlantData(p)->kind,kind,staged.size(),hot?1:0,p->mBoard->mMainCounter);
    return true;
}
void EmitSquash(Plant* p)
{
    if(p->mBoard->mProjectiles.mSize>=p->mBoard->mProjectiles.mMaxSize||!EnsureNativeProjectileVisuals(p->mBoard,28))return;
    NativeProjectileData admission;admission.kind=28;admission.damage=40;
    if(!NativeProjectileMetadataValid(admission,PROJECTILE_PEA,MOTION_STRAIGHT))return;
    float x=0,y=0;Ground(p,x,y);y-=static_cast<float>(.5*PY);
    // Resource/capacity admission precedes the source two velocity draws.
    const float vx=RandRangeFloat(1.5f,1.9f)*.8f,vy=RandRangeFloat(4.8f,5.2f)*.8f;
    auto* shot=Emit(p,28,40,p->mRow,0,x,y);if(!shot)return;
    shot->mVelX=vx*static_cast<float>(PX*.01);
    shot->mVelZ=-vy*static_cast<float>(PY*.01);
    shot->mAccZ=static_cast<float>(9.8*PY*.0001);
    shot->mShadowY=y+static_cast<float>(SquashShadowY*PY);
    LawnNet::NetTrace("Fusion native FireAction squash born plant=%u projectile=%u vx=%.9g vz=%.9g acc=%.9g tick=%d",
        p->mNetId,shot->mNetId,shot->mVelX,shot->mVelZ,shot->mAccZ,p->mBoard->mMainCounter);
}
void Burst(Board* b,float x,float y,int row,int damage,double radius,bool explosive=true,bool sameRow=false)
{
    std::vector<ZombieID> ids;Zombie* z=nullptr;
    while(b->IterateZombies(z))
    {
        if(!Target(z)||(sameRow?z->mRow!=row:std::abs(z->mRow-row)>1))continue;const auto r=z->GetZombieRect();
        if(FusionFireCircleTouchesRect(x,y,radius,r.mX,r.mY,r.mWidth,r.mHeight))ids.push_back(b->ZombieGetID(z));
    }
    for(auto id:ids)if((z=b->ZombieTryToGet(id))&&Target(z))
    {if(explosive)ApplyNativeFusionPotatoDamage(z,damage);else z->TakeDamage(damage,2U);}
    Particle(b,x,y,PARTICLE_POTATO_MINE);
}
// CherryJalapeno.OnTriggerStay4DEB10 adds an actual Normal hit ONLY for
// NewYear48 after its ordinary explosion and KnockBack. Receiver version owns
// this seam; unported1179 otherwise retains its existing native231 controller.
enum class Runner48Contact41 {Other,Handled,OwnerGone};
Runner48Contact41 Source48RunnerContact41(Plant* p,Zombie* target,float x,float y)
{
    const auto* zd=GetNativeSourceZombieData(target);
    if(!zd||zd->kind!=48||!FusionUsesSource41Zombie(48))return Runner48Contact41::Other;
    auto* b=p->mBoard;auto* app=p->mApp;const auto* pd=GetNativePlantData(p);
    const auto* definition=FusionFindPlant(1179);const auto* context=GetNativeContext(b);
    if(!pd||pd->kind!=1179||!definition||!context||!Playing(p)||!Target(target)||definition->damage!=300)return Runner48Contact41::Handled;
    const int extra=definition->damage*15; // Existing1179 current attack300 matches exact source DataAsset.
    if(!CanApplyNativeSourceTypedDamage41(target,0,extra,1179,false))return Runner48Contact41::Handled;
    const uint64_t serial=GetNativeContextLifetimeSerial41(b);const uint32_t epoch=context->epoch;
    const uint32_t uid=b->mPlants.DataArrayGetID(p),token=pd->instanceToken,zuid=b->mZombies.DataArrayGetID(target),ztoken=zd->instanceToken;
    const uint16_t id=p->mNetId,zid=target->mNetId;const int row=p->mRow;
    if(!serial||!uid||!token||!zuid||!ztoken)return Runner48Contact41::Handled;
    const auto same=[&](){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return false;const auto* c=GetNativeContext(b);return c&&c->epoch==epoch;};
    const auto plant=[&]()->Plant*{if(!same())return nullptr;auto* current=b->mPlants.DataArrayTryToGet(uid);const auto* d=GetNativePlantData(current);return current&&!current->mDead&&current->mNetId==id&&d&&d->instanceToken==token?current:nullptr;};
    const auto zombie=[&]()->Zombie*{if(!same())return nullptr;auto* current=b->mZombies.DataArrayTryToGet(zuid);const auto* d=GetNativeSourceZombieData(current);return current&&!current->mDead&&current->mNetId==zid&&d&&d->kind==48&&d->instanceToken==ztoken?current:nullptr;};
    Burst(b,x,y,row,300,1.5);if(!plant())return Runner48Contact41::OwnerGone;
    HealNativeCherryNutFromCircle(b,x,y,row,100,1.5);if(!plant())return Runner48Contact41::OwnerGone;
    target=zombie();if(!target)return Runner48Contact41::Handled;KnockBack(target,.8);if(!plant())return Runner48Contact41::OwnerGone;
    target=zombie();if(!target)return Runner48Contact41::Handled;
    if(CanApplyNativeSourceTypedDamage41(target,0,extra,1179,false))ApplyNativeSourceTypedDamage41(target,0,extra,1179,false);
    return plant()?Runner48Contact41::Handled:Runner48Contact41::OwnerGone;
}
bool AuxTarget(Plant* p)
{
    float x=0,y=0;Ground(p,x,y);const double max=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*PX;
    Zombie* z=nullptr;
    while(p->mBoard->IterateZombies(z))
    {
        float zx=0,zy=0;
        if(Target(z)&&std::abs(z->mRow-p->mRow)<=1&&GetNativeBaseZombieGroundAnchor(z,zx,zy)&&zx>x&&zx<max)return true;
    }
    return false;
}
}

bool IsNativeSourceBlover41Plant(const Plant* p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceBlover41Kind(d->kind);}
bool NativeSourceBlover41WorldSupported(const Board* b)
{
    const auto*c=GetNativeContext(b);return NativeSourceDamage41WorldSupported(b)&&NativeFusionBackgroundValid(static_cast<uint8_t>(b->mBackground))&&c&&c->sourceCampaign41Enabled&&
        FusionCampaign41OrdinaryActorMode(c->sourceCampaign41Key.mode)&&c->adventure.enabled&&!c->adventureTeardown;
}
bool NativeSourceBlown41BlocksHorizontal(const Zombie* z)
{
    const auto*d=GetNativeSourceZombieData(z);
    return d&&FusionUsesSource41Zombie(d->kind)&&std::any_of(d->sourceBlows41.begin(),d->sourceBlows41.end(),[](const auto&s){return s.mode==0;});
}
bool CanAttachNativeSourceBlow41(const Zombie* z)
{
    const auto*d=GetNativeSourceZombieData(z);uint8_t mode=2;
    return d&&!z->mDead&&FusionUsesSource41Zombie(d->kind)&&NativeSourceBlover41WorldSupported(z->mBoard)&&
        d->sourceBlows41.size()<65535&&TryGetSourceBlow41Mode(d->kind,GetNativeFusionZombieStatus(z),NativeSourceBlown41BlocksHorizontal(z),mode);
}
bool AttachNativeSourceBlow41(Zombie* z)
{
    if(!CanAttachNativeSourceBlow41(z))return false;
    auto*d=GetNativeSourceZombieData(z);uint8_t mode=2;
    if(d->kind==250&&!IsNativeSourcePortalBalloon250Fake41(z))return true; // Actual Blow.Start destroys only this component.
    if(!TryGetSourceBlow41Mode(d->kind,GetNativeFusionZombieStatus(z),NativeSourceBlown41BlocksHorizontal(z),mode))return false;
    const float vision=1.35f*float(z->mBoard->GetColumnCount()-1)-4.8f+4.f;
    if(!mode)AddNativeSourceStarMissionCount41(z->mBoard,40);
    const float force=GetNativeSourceStarMissionResult41(z->mBoard,40,1)?1.2f:1.f;
    d->sourceBlows41.push_back({0,vision,force,mode});return true;
}
void StartNativeSourceCactusBlover41(Plant*p){
 const auto*d=GetNativePlantData(p);if(!d||(d->kind!=1082&&d->kind!=912)||!FusionUsesSource41Plant(d->kind)||!Playing(p))return;
 std::vector<uint32_t> ids;Zombie*z=nullptr;while(p->mBoard->IterateZombies(z))if(!z->mDead&&GetNativeFusionZombieStatus(z)==10)ids.push_back(p->mBoard->mZombies.DataArrayGetID(z));
 int attached=0;for(auto uid:ids)if((z=p->mBoard->mZombies.DataArrayTryToGet(uid))&&!z->mDead&&AttachNativeSourceBlow41(z))++attached;
 p->mBoard->mFogBlownCountDown=3000;LawnNet::NetPlaySourceSound284(p->mApp,87,.5f,1.f);
 LawnNet::NetTrace("Fusion source CactusBlover startup kind=%u flying=%zu attachedActualBlow=%d unsupportedFlying=%zu",d->kind,ids.size(),attached,ids.size()-size_t(attached));
}
void UpdateNativeSourceBlows41(Zombie* z)
{
    auto*d=GetNativeSourceZombieData(z);if(!d||d->sourceBlows41.empty()||z->mDead||z->mNetGhost||z->mApp->NetIsClient()||
        z->mBoard->mPaused||z->mApp->mGameScene!=SCENE_PLAYING||!NativeSourceBlover41WorldSupported(z->mBoard))return;
    float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return;
    const double origin=z->mBoard->GetCellCenterX(0,z->mRow);float sourceX=float((x-origin)/PX-4.8);
    // Each source component executes independently, in actual insertion order.
    // Removal destroys this component; it does not kill or retarget the NPC.
    for(size_t i=0;i<d->sourceBlows41.size();){float after=0;bool remove=false;
        if(!TryStepSourceBlow41(d->sourceBlows41[i],sourceX,.01f,after,remove))return;
        z->mPosX+=float(double(after-sourceX)*PX);sourceX=after;
        if(remove){d->sourceBlows41.erase(d->sourceBlows41.begin()+i);continue;}++i;
    }
    z->mX=int(z->mPosX);
    // Zombie.OverRangeDie compares the root with Board.deadRight/Left and
    // dispatches Die(2). Default0 never destroys its own component.
    const float right=1.35f*float(z->mBoard->GetColumnCount()-1)-4.8f+4.f;
    if(NativeSourceBlown41BlocksHorizontal(z)&&(sourceX>right||sourceX< -10.f))
        (void)RetireNativeSourceZombie313(z,2);
}
struct SourceBloverPulseCall41 {
    LawnApp* app;Board* board;uint64_t serial;uint32_t epoch,uid,token;uint16_t kind,id;
    explicit SourceBloverPulseCall41(Plant*p):app(p->mApp),board(p->mBoard),serial(GetNativeContextLifetimeSerial41(board)),epoch(GetNativeContext(board)->epoch),uid(board->mPlants.DataArrayGetID(p)),token(GetNativePlantData(p)->instanceToken),kind(GetNativePlantData(p)->kind),id(p->mNetId){}
    bool Same()const{const auto*c=app&&app->mBoard==board&&GetNativeContextLifetimeSerial41(board)==serial?GetNativeContext(board):nullptr;return c&&c->epoch==epoch;}
    Plant* P()const{auto*p=Same()?board->mPlants.DataArrayTryToGet(uid):nullptr;const auto*d=GetNativePlantData(p);return p&&!p->mDead&&d&&p->mNetId==id&&d->instanceToken==token?p:nullptr;}
};
bool SourceBloverPulseTarget41(Zombie*z)
{
    if(!z||z->mDead||!GetNativeSourceZombieData(z)||z->mMindControlled)return false;
    const int s=GetNativeFusionZombieStatus(z);return s!=1&&s!=12&&s!=21&&s!=23&&s!=24&&s!=44;
}
bool SourceBloverPulse41(Plant*p)
{
    SourceBloverPulseCall41 key(p);const bool ice=key.kind!=1275;int raw=0;
    if(!GetNativeSourceAttackDamage41(p,raw))return false;
    std::vector<uint32_t> victims;Zombie*z=nullptr;
    while(key.board->IterateZombies(z))if(SourceBloverPulseTarget41(z)){
        if(ice?!CanApplyNativeSourceTypedDamage41(z,3,raw,key.kind,false):!CanApplyNativeSourceCharred315(z,raw,nullptr,key.kind))return false;
        if(ice&&FusionZombieControlPolicy41(GetNativeSourceZombieData(z)->kind,FusionControlOperation41::SetCold)==FusionControlVirtual41::Held)return false;
        victims.push_back(key.board->mZombies.DataArrayGetID(z));
    }
    bool hit=false;
    for(auto uid:victims){if(!(p=key.P()))return true;z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d)continue;const auto token=d->instanceToken;
        if(ice)(void)ApplyNativeSourceTypedDamage41(z,3,raw,key.kind,false);else (void)ApplyNativeSourceCharred315(z,raw,key.kind);hit=true;
        if(!(p=key.P()))return true;z=key.board->mZombies.DataArrayTryToGet(uid);d=GetNativeSourceZombieData(z);
        if(ice&&z&&d&&d->instanceToken==token)AddNativeColdLevel(z,20,0);
    }
    if(!ice&&hit&&key.P())LawnNet::NetPlaySourceSound284(key.app,70,.5f,1);
    return true;
}
bool UpdateSourceBloverPulse41(Plant*p)
{
    if(!IsNativeSourceBlover41Plant(p)||!SourceBlover41PulseKind(GetNativePlantData(p)->kind))return false;
    if(!Playing(p)||p->mDead||!NativeSourceBlover41WorldSupported(p->mBoard)||NativePlantDisabled363(p))return true;
    auto*d=GetNativePlantData(p);if(!d->sourceBloverPulse41.begun)return true;
    SourceBloverPulseCall41 key(p);auto& state=d->sourceBloverPulse41;state.countdown-=.01f;
    if(state.countdown<0){state.countdown=1;++state.pulses;(void)SourceBloverPulse41(p);if(!(p=key.P()))return true;}
    const bool finished=GetNativePlantData(p)->sourceBloverPulse41.pulses>=10;
    if(finished)p->Die(); // Actual base KeepEffect dies BEFORE derived Ice's conversion loop.
    if(key.kind!=1275&&key.Same()){
        std::vector<uint32_t> snow;Projectile*q=nullptr;
        while(key.board->mProjectiles.IterateNext(q)){const auto*shot=GetNativeProjectileData(q);if(!q->mDead&&shot&&shot->sourceRevision41&&shot->kind==15&&!shot->isZombieBullet)snow.push_back(key.board->mProjectiles.DataArrayGetID(q));}
        for(auto uid:snow){if(!key.Same())return true;q=key.board->mProjectiles.DataArrayTryToGet(uid);if(q&&!q->mDead)(void)ConvertNativeSourceBloverSnow97_41(key.board,q,key.kind,key.id,key.token);}
    }
    return true;
}

#include "FusionSourceBloverDrag41.inc"
bool ApplyNativeSourceBlover41Special(Plant* p)
{
    if(!IsNativeSourceBlover41Plant(p))return false;if(!Playing(p)||p->mDead||!NativeSourceBlover41WorldSupported(p->mBoard))return true;
    if(p->mState==STATE_DOINGSPECIAL||GetNativePlantData(p)->sourceBloverPulse41.begun)return true;const auto*d=GetNativePlantData(p);const uint16_t kind=d->kind;
    if(!LawnNet::NetSourceSound284Ready(p->mApp,87))return true;
    SourceBloverPulseCall41 key(p);std::vector<uint32_t> targets;Zombie*z=nullptr;
    while(p->mBoard->IterateZombies(z))if(!z->mDead&&!z->mMindControlled&&(kind==1181||GetNativeFusionZombieStatus(z)==10||(kind==1086&&z->mRow==p->mRow))){
        if(kind==1181){FusionPoison41Inputs poison;const auto*s=GetNativeSourceZombieData(z);FusionGarlicNpcPolicy41 garlic;
            if(!s||!QueryNativePoison41Inputs(z,poison)||!TryGetFusionGarlicNpcPolicy41(s->kind,garlic))return true;}
        if((kind!=1181||GetNativeFusionZombieStatus(z)==10)&&!CanAttachNativeSourceBlow41(z))return true;
        targets.push_back(p->mBoard->mZombies.DataArrayGetID(z));
    }
    if(kind==1080){const auto*c=GetNativeContext(p->mBoard);if(!c||c->temporaryLightDeadlines.size()>=65535||p->mBoard->mMainCounter>(std::numeric_limits<int>::max)()-3000)return true;}
    LawnNet::NetPlaySourceSound284(p->mApp,87,.5f,1.f);
    for(auto uid:targets){if(!(p=key.P()))return true;z=key.board->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead)continue;
        const auto*s=GetNativeSourceZombieData(z);const uint32_t token=s?s->instanceToken:0;const bool air=GetNativeFusionZombieStatus(z)==10;
        if(kind!=1181||air)(void)AttachNativeSourceBlow41(z);
        if(kind==1181){(void)SetNativePoisonMinimum41(z,5);if(!key.Same())return true;
            z=key.board->mZombies.DataArrayTryToGet(uid);s=GetNativeSourceZombieData(z);
            if(z&&!z->mDead&&s&&s->instanceToken==token&&!air)(void)BeginNativeSourceGarliced41(z,false);}
    }
    if(!(p=key.P()))return true;
    // Source FogMgr.Blown leases30s. Native fog owns rendering and snapshots.
    if(p->mBoard->mBackground==BACKGROUND_4_FOG)p->mBoard->mFogBlownCountDown=3000;
    p->mState=STATE_DOINGSPECIAL;p->mStateCountdown=200;p->mDisappearCountdown=201;
    if(kind==1080)(void)AddNativeFireLight(p->mBoard,3000);
    if(kind==1176){GetNativePlantData(p)->batchMode=9;p->mStateCountdown=500;p->mDisappearCountdown=501;(void)SourceHypnoBlover41Drag(p,true);if(!(p=key.P()))return true;}
    if(kind==1348){auto*d=GetNativePlantData(p);d->batchMode=1;d->batchShotCount=1;p->mStateCountdown=p->mDisappearCountdown=0;p->mLaunchCounter=2;(void)EmitNativeSourceBloverSun41(p,1);}
    if(SourceBlover41PulseKind(kind)){GetNativePlantData(p)->sourceBloverPulse41.begun=true;p->mState=STATE_READY;p->mStateCountdown=p->mDisappearCountdown=0;}
    LawnNet::NetTrace("Fusion sourceBlover41 event plant=%u kind=%u components=%zu delay=2 tick=%d",p->mNetId,kind,targets.size(),p->mBoard->mMainCounter);return true;
}

#include "FusionSourceCherryRunner41.inc"
bool IsNativeFireAction(const Plant* p){return Profile(p)!=nullptr;}
void InitializeNativeFireAction(Plant* p)
{
    if(IsNativeShooter267(p)){InitializeNativeShooter267(p);return;}
    const auto* profile=Profile(p);if(!profile||!Host(p))return;
    if(IsNativeSourceBlover41Plant(p)&&!NativeSourceBlover41WorldSupported(p->mBoard))return;
    auto* d=GetNativePlantData(p);p->mPlantMaxHealth=p->mPlantHealth=profile->maximumHealth;
    p->mIsAsleep=false;p->mWakeUpCounter=0;p->mDoSpecialCountdown=0;p->mDisappearCountdown=0;
    p->mTargetX=p->mTargetY=0;
    if(profile->family==FusionFireActionFamily::Caltrop){InitializeNativeBatchAction(p);return;}
    if(profile->family==FusionFireActionFamily::BloverShell)InitializeNativeDefender(p);
    d->animationSpeed=RandRangeFloat(.9f,1.1f);
    if(IsNativeSourceBlover41Plant(p)&&SourceBlover41PulseKind(d->kind))d->sourceBloverPulse41={1,0,false};
    p->mLaunchCounter=0;p->mStateCountdown=0;p->mState=STATE_NOTREADY;d->shootSeconds=-1;
    if(IsNativeSourceCherryRunner41(p)){if(!InitializeSourceCherryRunner41(p))p->Die(255);return;}
    if(profile->family==FusionFireActionFamily::Blover)
    {p->mDoSpecialCountdown=Ticks(static_cast<double>(.48333332f),d->kind==1086?1:d->animationSpeed);d->shootSeconds=0;}
    else if(profile->family==FusionFireActionFamily::FireGround)
        p->mLaunchCounter=Ticks(static_cast<double>(RandRangeFloat(.2f,.8f)),d->kind==1061&&FusionUsesSource41Plant(1061)?d->animationSpeed:1);
    else if(profile->family==FusionFireActionFamily::Obsidian)p->mLaunchCounter=100;
    else if(profile->family==FusionFireActionFamily::CherryRunner)
    {p->mStateCountdown=100;p->mTargetX=p->mX;}
    else if(profile->family==FusionFireActionFamily::BloverShell)p->mLaunchCounter=3000;
    LawnNet::NetTrace("Fusion native FireAction init id=%u token=%u kind=%u hp=%d launch=%d special=%d speed=%.9g",
        p->mNetId,d->instanceToken,d->kind,p->mPlantHealth,p->mLaunchCounter,p->mDoSpecialCountdown,d->animationSpeed);
}
void UpdateNativeFireLight(Board* b)
{
    auto* c=GetNativeContext(b);if(!c||!b->mApp||b->mApp->NetIsClient()||b->mPaused)return;
    std::erase_if(c->temporaryLightDeadlines,[&](int until){return until<=b->mMainCounter;});
    c->temporaryLightLevel=static_cast<uint16_t>(c->temporaryLightDeadlines.size());
}
bool AddNativeFireLight(Board* b,int ticks)
{
    auto* c=GetNativeContext(b);
    if(!c||!b->mApp||b->mApp->NetIsClient()||b->mPaused||ticks<=0||
        b->mMainCounter>(std::numeric_limits<int>::max)()-ticks||c->temporaryLightDeadlines.size()>=65535)return false;
    c->temporaryLightDeadlines.push_back(b->mMainCounter+ticks);
    c->temporaryLightLevel=static_cast<uint16_t>(c->temporaryLightDeadlines.size());
    LawnNet::NetTrace("Fusion native FireAction light count=%u until=%d tick=%d",c->temporaryLightLevel,b->mMainCounter+ticks,b->mMainCounter);
    return true;
}
int GetNativeFireLightLevel(const Plant* p)
{
    if(!Current(p))return 0;const auto* c=GetNativeContext(p->mBoard);if(!c)return 0;
    int level=GetNativeTravelLight369(p->mBoard)+c->temporaryLightLevel+GetNativeAction266LightContribution(p)+GetNativeUmbrella267LightContribution(p);
    int terrainLight=0;if(QueryNativeSourceTerrainLight41(p->mBoard,p->mPlantCol,p->mRow,terrainLight))return level+terrainLight;
    Plant* other=nullptr;
    while(p->mBoard->IteratePlants(other))
    {
        const auto* d=GetNativePlantData(other);
        const int radius=d&&d->kind==20?1:NativeSeaLantern267LightRadius(other);
        if(radius>0&&!other->mDead&&other->mIsOnBoard&&other->mPlantHealth>0&&
            std::abs(other->mPlantCol-p->mPlantCol)<=radius&&std::abs(other->mRow-p->mRow)<=radius)++level;
    }
    return level;
}
bool EmitNativeFireThree(Plant* p,const NativeProjectileData* inherited)
{
    if (!FusionUsesSource41Plant(1055) || !inherited) return EmitThree(p,0,30,true);
    auto* data=GetNativePlantData(p);
    if (!data || !Playing(p) || p->mDead || data->batchShotCount>2) return false;
    const int count=data->batchShotCount+1;
    if (p->mBoard->mProjectiles.mSize+count>p->mBoard->mProjectiles.mMaxSize ||
        !EnsureNativeProjectileVisuals(p->mBoard,0)) return false;
    float x=0,y=0; if (!GetNativeSourcePlantNodePoint(p,"",x,y)) return false;
    const int rows=GetNativeFusionRowCount(p->mBoard);
    std::vector<Projectile*> staged;
    auto emit=[&](int row,uint8_t phase,float shift)
    {
        auto* shot=Emit(p,0,NativeProjectileValidationDamage369(*inherited)+20,row,phase,x+shift,y,1,inherited);
        if (shot) staged.push_back(shot);
        return shot!=nullptr;
    };
    bool complete=true;
    if (data->batchShotCount!=1) complete=emit(p->mRow,0,0);
    if (data->batchShotCount!=0)
    {
        complete=emit(p->mRow?p->mRow-1:p->mRow,p->mRow?kFusionThreeUpper:0,p->mRow?0:float(.5*PX))&&complete;
        complete=emit(p->mRow+1<rows?p->mRow+1:p->mRow,p->mRow+1<rows?kFusionThreeLower:0,p->mRow+1<rows?0:float(.5*PX))&&complete;
    }
    if (!complete) { for (auto* shot:staged) shot->Die(); return false; }
    data->batchShotCount=(data->batchShotCount+1)%3; return true;
}
void NativeFireConversionCommitted(Plant* p)
{
    if(IsNativeSourceUltimateTorch41(p)){NativeSourceUltimateTorchConversionCommitted41(p);return;}
    NativeCherryTorch269ConversionCommitted(p);
    const auto* d=GetNativePlantData(p);if(!d||!Playing(p)||(d->kind!=1059&&d->kind!=1061&&d->kind!=902))return;
    if(d->kind==902)
    {
        if(p->mTargetX<(std::numeric_limits<int>::max)())++p->mTargetX;
        GetNativePlantData(p)->batchShotCount=static_cast<uint32_t>(p->mTargetX);
        if(p->mTargetX>NativeTravelUltimate370TorchLimit(p))
        {
            if(!SpawnRight(p,1054,p->mPlantCol+1))NativeTravelUltimate370TorchFailure(p);
            p->mTargetX=0;GetNativePlantData(p)->batchShotCount=0;
        }
        return;
    }
    const int before=p->mTargetX;int after=before;bool attempt=false;
    if(!TryAdvanceFusionTorchCount(d->kind,before,false,after,attempt))return;
    p->mTargetX=after;
    if(attempt)
    {
        const bool made=SpawnRight(p,d->kind==1059?1057:1155,p->mPlantCol+1);
        if(d->kind==1059&&made)p->mTargetX=0;
        LawnNet::NetTrace("Fusion native FireAction spawn plant=%u kind=%u count=%d success=%d tick=%d",p->mNetId,d->kind,before+1,made?1:0,p->mBoard->mMainCounter);
    }
}
bool UpdateNativeFireAction(Plant* p)
{
    if(IsNativeSourceBlover41Plant(p)&&GetNativePlantData(p)->kind==1176&&GetNativePlantData(p)->batchMode==9){if(!Playing(p))return true;if(p->mStateCountdown<=0){p->Die(0);return true;}return SourceHypnoBlover41Drag(p,false);}
    if(IsNativeSourceBlover41Plant(p)&&GetNativePlantData(p)->kind==1348&&GetNativePlantData(p)->batchMode==1){
        if(!Playing(p)||NativePlantDisabled363(p))return true;
        if(--p->mLaunchCounter<=0){auto*d=GetNativePlantData(p);if(d->batchShotCount>=72){p->Die(0);return true;}
            p->mLaunchCounter=2;const int shot=++d->batchShotCount;(void)EmitNativeSourceBloverSun41(p,shot);}
        return true;
    }
    if(UpdateSourceBloverPulse41(p))return true;
    if(UpdateSourceCherryRunner41(p))return true;
    if(IsNativeShooter267(p))return UpdateNativeShooter267(p);
    const auto* profile=Profile(p);if(!profile)return false;
    const bool caltrop=profile->family==FusionFireActionFamily::Caltrop;
    if(!Playing(p)||p->mDead)return !caltrop;
    auto* d=GetNativePlantData(p);
    if(caltrop)
    {
        if(d->kind!=1064)return false;
        if(p->mTargetY>0)
        {
            --p->mTargetY;
            const int full=Ticks(1.0,d->animationSpeed)+1,event=Ticks(.5,d->animationSpeed);
            if(p->mTargetY==full-event)EmitThree(p,12,5,false);
            if(!p->mTargetY)p->mState=STATE_NOTREADY;
        }
        if(--p->mTargetX<0)
        {
            p->mTargetX=static_cast<int>(std::floor(static_cast<double>(1.5f+RandRangeFloat(-.1f,.1f))*100));
            if(AuxTarget(p)){p->mState=STATE_READY;p->mTargetY=Ticks(1.0,d->animationSpeed)+1;}
        }
        return false;
    }
    if(FusionFireTorchKind(d->kind))HandleNativeTorchwood(p);
    if(d->kind==1052)
    {
        if(p->mLaunchCounter>0)--p->mLaunchCounter;
        else
        {
            p->mLaunchCounter=150;std::vector<ZombieID> ids;Zombie* z=nullptr;
            while(p->mBoard->IterateZombies(z))if(Area(p,z,4))ids.push_back(p->mBoard->ZombieGetID(z));
            for(auto id:ids)if((z=p->mBoard->ZombieTryToGet(id))&&Target(z)){z->TakeDamage(40,2U);NativeWarmAfterDamage(z);}
            if(!ids.empty())LawnNet::NetTrace("Fusion native FireAction aura plant=%u hits=%zu damage=40 tick=%d",p->mNetId,ids.size(),p->mBoard->mMainCounter);
        }
    }
    else if(profile->family==FusionFireActionFamily::FireGround)
    {
        if(p->mLaunchCounter>0&&!--p->mLaunchCounter)
        {
            p->mLaunchCounter=100;Zombie* z=nullptr;
            while(p->mBoard->IterateZombies(z))if(Area(p,z,1)){z->TakeDamage(20,2U);NativeWarmAfterDamage(z);}
        }
    }
    else if(profile->family==FusionFireActionFamily::Blover)
    {if(p->mState==STATE_DOINGSPECIAL&&!p->mStateCountdown)p->Die();}
    else if(profile->family==FusionFireActionFamily::BloverShell)
    {if(!--p->mLaunchCounter){SpawnRight(p,22,p->mPlantCol);p->mLaunchCounter=3000;}}
    else if(profile->family==FusionFireActionFamily::Obsidian)
    {
        if(!--p->mLaunchCounter)
        {
            p->mLaunchCounter=100;p->mPlantHealth-=p->mPlantMaxHealth/5;
            p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,25);
            LawnNet::NetTrace("Fusion native FireAction obsidian plant=%u hp=%d tick=%d",p->mNetId,p->mPlantHealth,p->mBoard->mMainCounter);
        }
        if(p->mPlantHealth>0&&p->mPlantHealth<p->mPlantMaxHealth/5&&p->mState!=STATE_DOINGSPECIAL)
        {
            p->mState=STATE_DOINGSPECIAL;
            p->mDoSpecialCountdown=Ticks(static_cast<double>(.6666667f)/static_cast<double>(.8f),d->animationSpeed)+1;
            p->mDisappearCountdown=p->mDoSpecialCountdown+1;
        }
    }
    else if(profile->family==FusionFireActionFamily::CherryRunner)
    {
        if(p->mState!=STATE_DOINGSPECIAL&&!p->mStateCountdown)
        {
            p->mState=STATE_DOINGSPECIAL;
            // The runner dies at the source right boundary. Keep the vanilla
            // STATE_DOINGSPECIAL cleanup from retiring it on the next update.
            p->mDisappearCountdown=2000;
        }
        if(p->mState==STATE_DOINGSPECIAL)
        {
            ++p->mLaunchCounter;p->mX=p->mTargetX+static_cast<int>(p->mLaunchCounter*.1*PX);
            const double limit=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*PX;
            float x=0,y=0;Ground(p,x,y);if(x>limit){p->Die();return true;}
            if((p->mBoard->mMainCounter&1)==0)
            {
                std::vector<ZombieID> ids;Zombie* z=nullptr;const auto body=p->GetPlantRect();
                while(p->mBoard->IterateZombies(z))if(Target(z)&&z->mRow==p->mRow&&body.Intersects(z->GetZombieRect()))ids.push_back(p->mBoard->ZombieGetID(z));
                for(auto id:ids)if((z=p->mBoard->ZombieTryToGet(id))&&Target(z))
                {
                    float zx=0,zy=0;GetNativeBaseZombieGroundAnchor(z,zx,zy);
                    const auto source48=Source48RunnerContact41(p,z,zx,zy);
                    if(source48==Runner48Contact41::OwnerGone)return true;
                    if(source48==Runner48Contact41::Handled)continue;
                    Burst(p->mBoard,zx,zy,p->mRow,300,1.5);
                    HealNativeCherryNutFromCircle(p->mBoard,zx,zy,p->mRow,100,1.5);
                    KnockBack(z,.8);
                }
            }
        }
    }
    return true;
}
bool ApplyNativeFireActionSpecial(Plant* p)
{
    if(ApplyNativeSourceBlover41Special(p))return true;
    const auto* profile=Profile(p);if(!profile)return false;
    if(!Playing(p)||p->mDead)return true;
    const auto* d=GetNativePlantData(p);
    if(profile->family==FusionFireActionFamily::Blover)
    {
        if(p->mState==STATE_DOINGSPECIAL)return true;
        p->mState=STATE_DOINGSPECIAL;p->mStateCountdown=200;p->mDisappearCountdown=201;
        Zombie* z=nullptr;
        while(p->mBoard->IterateZombies(z))
            if(!z->mDead&&!z->IsDeadOrDying()&&!z->mMindControlled&&z->IsFlying())z->mBlowingAway=true;
        // The existing native flying actor owns its blow-away motion. No source
        // Flying NPC AI or water/fog background is admitted by this day slice.
        p->mBoard->mFogBlownCountDown=4000;p->mApp->PlaySample(Sexy::SOUND_BLOVER);
        if(d->kind==1080)AddNativeFireLight(p->mBoard);
        LawnNet::NetTrace("Fusion native FireAction blow plant=%u kind=%u disappear=200 tick=%d",p->mNetId,d->kind,p->mBoard->mMainCounter);
        return true;
    }
    if(d->kind==1064)
    {
        float x=0,y=0;Ground(p,x,y);y-=static_cast<float>(.8*PY);
        if(p->mBoard->mProjectiles.mSize<p->mBoard->mProjectiles.mMaxSize&&EnsureNativeProjectileVisuals(p->mBoard,12))
            Emit(p,12,5,p->mRow,0,x,y);
        return true;
    }
    if(profile->family==FusionFireActionFamily::Obsidian){p->Die();return true;}
    return false;
}
void UpdateNativeFireActionPhase(Plant* p)
{
    if(const auto*d=GetNativePlantData(p);d&&FusionUsesSource41Plant(d->kind)&&SourceTorch41MainKind(d->kind))return;
    if(IsNativeShooter267(p)){UpdateNativeShooter267Phase(p);return;}
    const auto* profile=Profile(p);if(!profile||!Host(p)||p->mDead)return;
    auto* d=GetNativePlantData(p);
    // Caltrop's shared phase already advances this same native idle clock.
    if(profile->family!=FusionFireActionFamily::Caltrop)d->idleSeconds+=.01f;
    if(profile->family==FusionFireActionFamily::Blover)
    {
        const float speed=d->kind==1086?1:d->animationSpeed;
        const int event=Ticks(static_cast<double>(.48333332f),speed);
        if(IsNativeSourceBlover41Plant(p)&&((d->kind==1348&&d->batchMode==1)||(d->kind==1176&&d->batchMode==9))){d->shootSeconds+=.01f;return;}
        if(IsNativeSourceBlover41Plant(p)&&SourceBlover41PulseKind(d->kind)&&d->sourceBloverPulse41.begun){d->shootSeconds+=.01f;return;}
        d->shootSeconds=p->mState==STATE_DOINGSPECIAL?
            .48333332f/speed+(200-p->mStateCountdown)*.01f:
            (event-p->mDoSpecialCountdown)*.01f;
    }
    else if(d->kind==1064&&p->mState==STATE_READY)
        d->shootSeconds=(Ticks(1.0,d->animationSpeed)+1-p->mTargetY)*.01f;
    else if(profile->family==FusionFireActionFamily::CherryRunner)
        d->shootSeconds=p->mState==STATE_DOINGSPECIAL?p->mLaunchCounter*.01f:-1;
    else if(profile->family==FusionFireActionFamily::Obsidian)
        d->shootSeconds=p->mState==STATE_DOINGSPECIAL?
            (Ticks(static_cast<double>(.6666667f)/static_cast<double>(.8f),d->animationSpeed)-p->mDoSpecialCountdown)*.01f:-1;
}
void NativeFireActionPlantRemoving(Plant* p,int reason)
{
    NativeShooter267PlantRemoving(p,reason);
    if(IsNativeSourceUltimateTorch41(p)){if(Host(p)&&FusionDeathReasonHasEffects(reason))(void)NativeSourceUltimateTorchDie41(p);return;}
    const auto* profile=Profile(p);
    if(!profile||!Host(p)||!FusionDeathReasonHasEffects(reason))return;
    const auto kind=GetNativePlantData(p)->kind;
    if(kind==1052||kind==1053)ApplyNativeBatchFireRow(p->mBoard,p->mRow,1800,false);
    else if(kind==1173)
    {
        float x=0,y=0;Ground(p,x,y);
        ApplyNativeBatchFireRow(p->mBoard,p->mRow,1800,true);
        ApplyNativeColdBoardFreeze(p->mBoard,x,y);
    }
}
bool NativeFireActionUntargetable(const Plant* p)
{
    const auto* d=GetNativePlantData(p);
    if(NativeSourcePuffChomper1459Started41(p))return true; // Actual RemoveFromList, independent of live allocation.
    if(d&&d->kind==250&&FusionUsesSource41Plant(250))return true; // Actual prefab has no collider.
    return Profile(p)&&(d->kind==1179||IsNativeSourceCherryRunner41(p))&&p->mState==STATE_DOINGSPECIAL;
}
bool NativeFireActionInvincible(const Plant* p)
{ const auto* d=GetNativePlantData(p);return Profile(p)&&(IsNativeSourceCherryRunner41(p)||FusionFireActionInvincible(d->kind)); }
void RestoreNativeFireActionPresentation(Plant* p)
{
    const auto* d=GetNativePlantData(p);
    // RemoveFromList means no source grid occupancy. The native actor must
    // remain on board to receive UpdateAbilities and authoritative snapshots;
    // NativeFireActionUntargetable excludes it from grid/target queries.
    if(Profile(p)&&(d->kind==1179||IsNativeSourceCherryRunner41(p)))p->mIsOnBoard=true;
}
void NativeFireActionHealthChanged(Plant* p)
{
    const auto* d=GetNativePlantData(p);if(!d||d->kind!=1091||!Host(p)||p->mDead)return;
    auto* state=GetNativePlantData(p);uint8_t next=state->damageStage;
    if(TryGetFusionDefenderDamageStage(p->mPlantHealth,p->mPlantMaxHealth,next,next))state->damageStage=next;
}
bool GetNativeFireActionVisualPose(const Plant* p,const char*& state,float& elapsed)
{
    if(const auto*d=GetNativePlantData(p);d&&FusionUsesSource41Plant(d->kind)&&SourceTorch41MainKind(d->kind)){state=d->kind==1389&&d->sourceTorchFume41.phase==1?"shoot":"idle";elapsed=d->kind==1389&&d->sourceTorchFume41.phase?d->sourceTorchFume41.seconds:d->idleSeconds;return true;}
    if(IsNativeShooter267(p))return GetNativeShooter267VisualPose(p,state,elapsed);
    const auto* profile=Profile(p);if(!profile)return false;
    const auto* d=GetNativePlantData(p);state="idle";elapsed=d->idleSeconds;
    if(profile->family==FusionFireActionFamily::Caltrop&&d->kind!=1064)return false;
    if(profile->family==FusionFireActionFamily::Blover)
    {
        const float duration=d->kind==1086?.8333333f:(d->kind==1080?.7f:.68333334f)/d->animationSpeed;
        if(d->shootSeconds<duration){state="blow";elapsed=(std::max)(d->shootSeconds,0.0f);}
        else{state="blowloop";elapsed=d->shootSeconds-duration;}
    }
    else if(d->kind==1064)
    {
        if(p->mState!=STATE_READY)return false;state="summon";elapsed=(std::max)(d->shootSeconds,0.0f);
    }
    else if(d->kind==1053)state="idle_advanced";
    else if(d->kind==1059)state="idle_squash";
    else if(d->kind==1173&&p->mState==STATE_DOINGSPECIAL){state="explode";elapsed=(std::max)(d->shootSeconds,0.0f);}
    else if(d->kind==1179&&!IsNativeSourceCherryRunner41(p)&&p->mState==STATE_DOINGSPECIAL){state="fire";elapsed=(std::max)(d->shootSeconds,0.0f);}
    return std::isfinite(elapsed)&&elapsed>=0;
}
bool ApplyNativeFireCaltropStrike(Plant* p)
{
    const auto* d=GetNativePlantData(p);
    if(!d||(d->kind!=1062&&d->kind!=1063))return false;
    if(!Playing(p)||p->mDead)return true;
    std::vector<ZombieID> ids;Zombie* z=nullptr;
    while(p->mBoard->IterateZombies(z))if(Area(p,z,1))ids.push_back(p->mBoard->ZombieGetID(z));
    for(auto id:ids)if((z=p->mBoard->ZombieTryToGet(id))&&Target(z))
    {
        z->TakeDamage(20,1U);
        if(d->kind==1062)NativeWarmAfterDamage(z);
        else KnockBack(z,.2);
    }
    if(d->kind==1063&&!ids.empty())EmitSquash(p);
    LawnNet::NetTrace("Fusion native FireAction caltrop plant=%u kind=%u hits=%zu damage=20 tick=%d",p->mNetId,d->kind,ids.size(),p->mBoard->mMainCounter);
    return true;
}
bool CanEmitNativeSourceCaltropSquash41(Plant* p,float x,float y)
{
 const auto* d=GetNativePlantData(p);
 return p&&d&&d->kind==1063&&FusionUsesSource41Plant(1063)&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mNetGhost&&!p->mApp->NetIsClient()&&
  std::isfinite(x)&&std::isfinite(y)&&p->mBoard->mProjectiles.mSize<p->mBoard->mProjectiles.mMaxSize&&EnsureNativeProjectileVisuals(p->mBoard,28);
}
bool EmitNativeSourceCaltropSquash41(Plant* p,float x,float y,int currentAttack)
{
 if(!CanEmitNativeSourceCaltropSquash41(p,x,y))return false;
 if(currentAttack<0||int64_t(currentAttack)*2>(std::numeric_limits<int>::max)())return false;
 const int raw=currentAttack*2;const double py=GetNativeFusionPixelsY(p->mBoard);
 y-=float(.5*py);
 // Reuse the existing native bouncing Squash physics. Source birth keeps its
 // actual kind28/way0/from1063 and fresh common C4 attachment, including the
 // still-allocated dead parent generation of a synchronous Die0 continuation.
 const float vx=RandRangeFloat(1.8f,2.f),vy=RandRangeFloat(4.8f,5.2f)*.8f;
 auto* shot=Emit(p,28,raw,p->mRow,0,x,y);if(!shot)return false;
 shot->mVelX=float(vx*PX*.01);shot->mVelZ=float(-vy*py*.01);shot->mAccZ=float(9.8*py*.0001);shot->mShadowY=float(y+SquashShadowY*py);return true;
}
void ApplyNativeSourceCaltropKnockBack41(Zombie* z,float distance){if(z&&!z->mDead)KnockBack(z,distance);}
namespace {
bool SourceKnockBackNonzeroReasonNoop41(const NativePoisonRecipient41&key,Zombie*z)
{
 // Actual virtual79 reasons0/1/2/3 share the RET table and Legion status27 RET;
 // Armed state1 RET. MachineNut/Loon reason1 forwards base without the
 // separate reason0 originSpeed write. BlackFlag's /5 is in the shared core.
 return FusionSourceKnockBackEmpty41(key.kind)||NativeGarg41KnockBackNoop(z)||
  ((key.kind==226||key.kind==243)&&GetNativeFusionZombieStatus(z)==27);
}
}
bool CanApplyNativeSourceKnockBackAllocated41(const NativePoisonRecipient41&key)
{return CanApplyNativeSourceKnockBackAllocated41(key,1);}
bool CanApplyNativeSourceKnockBackAllocated41(const NativePoisonRecipient41&key,uint8_t reason)
{
 if(reason!=0&&reason!=1&&reason!=2&&reason!=3)return false;
 auto*z=ResolveNativePoisonRecipient41(key);if(!z||!FusionUsesSource41Zombie(key.kind))return false;
 if(SourceKnockBackNonzeroReasonNoop41(key,z))return true;
 float x=0,y=0;return QueryNativeSourceZombieShadowAllocated41(key,x,y);
}
bool ApplyNativeSourceKnockBackAllocated41(const NativePoisonRecipient41&key,float distance)
{return ApplyNativeSourceKnockBackAllocated41(key,distance,1);}
bool ApplyNativeSourceKnockBackAllocated41(const NativePoisonRecipient41&key,float distance,uint8_t reason)
{
 if(reason!=0&&reason!=1&&reason!=2&&reason!=3)return false;
 if(!std::isfinite(distance))return false;auto*z=ResolveNativePoisonRecipient41(key);if(!z||!FusionUsesSource41Zombie(key.kind))return false;
 if(SourceKnockBackNonzeroReasonNoop41(key,z))return true;
 float x=0,y=0;if(!QueryNativeSourceZombieShadowAllocated41(key,x,y)||(z=ResolveNativePoisonRecipient41(key))==nullptr)return false;
 MoveKnockBackCore41(z,distance,x,true);
 if(reason==0&&(key.kind==40||key.kind==210||key.kind==219))if((z=ResolveNativePoisonRecipient41(key)))GetNativeSourceZombieData(z)->originSpeed=0; // Actual MachineNutZombie inherited override;89/90 map0 to1.
 return true;
}

bool ApplyNativeSourceRealKnockBack41(Zombie* z,float distance)
{
 const auto* d=GetNativeSourceZombieData(z);
 if(!d||!z->mApp||z->mApp->mBoard!=z->mBoard||z->mDead||z->mNetGhost||z->mApp->NetIsClient()||!std::isfinite(distance))return false;
 if(d->kind==44||d->kind==46||d->kind==244)return true; // Actual ZombieBoss/UltimateSword overrides are RET.
 float x=0,y=0;if(!GetNativeBaseZombieGroundAnchor(z,x,y))return false;
 KnockBack(z,distance,true);return true;
}
namespace {
bool SourceCaltropSquash28(const Projectile* p)
{const auto* d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==28&&d->sourceFromType41==1063;}
bool SourceCaltropSquashLand41(Projectile* p)
{
 const auto shot=*GetNativeProjectileData(p);auto* app=p->mApp;auto* board=p->mBoard;
 const auto serial=GetNativeContextLifetimeSerial41(board);const auto epoch=GetNativeContext(board)->epoch;
 const auto same=[&]{return app->mBoard==board&&GetNativeContextLifetimeSerial41(board)==serial&&GetNativeContext(board)&&GetNativeContext(board)->epoch==epoch;};
 float x=0,y=0;if(!GetNativeFireActionProjectileCenter(p,x,y))return false;
 std::vector<uint32_t> victims;Zombie* z=nullptr;
 while(board->IterateZombies(z))
 {
  const auto* d=GetNativeSourceZombieData(z);const int status=GetNativeFusionZombieStatus(z);
  if(!d||z->mDead||z->mMindControlled||z->mRow!=p->mRow||status==10||status==12)continue;
  std::array<MiasmaPoint41,8> points;uint8_t n=0;bool enabled=false,hit=false;
  if(!QueryNativeMiasmaRootCollider41(z,points,n,enabled))return false;if(!enabled)continue;
  for(unsigned i=0;i<n;++i){points[i].x=float((points[i].x-x)/PX);points[i].y=float((points[i].y-y)/GetNativeFusionPixelsY(board));}
  if(!TryMiasmaCirclePolygon41(0,0,.5,{points.data(),n},hit))return false;if(!hit)continue;
  if(!CanApplyNativeSourceTypedDamage41(z,1,shot.damage,shot.sourceFromType41,false))return false;
  victims.push_back(board->mZombies.DataArrayGetID(z));
 }
 for(auto uid:victims){if(!same())return true;z=board->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead)ApplyNativeSourceTypedDamage41(z,1,shot.damage,shot.sourceFromType41,false);}
 if(same()&&!victims.empty())LawnNet::NetPlaySourceSound284(app,uint16_t(RandRangeInt(0,2)),.5f,1.f);return true;
}
}
bool IsNativeFireActionProjectile(const Projectile* p)
{
    const auto* extended=GetNativeProjectileData(p);
    if(extended&&extended->kind==28&&IsNativeMore269Projectile(p))return true;
    if(extended&&(extended->kind==36||extended->kind==28&&(extended->specialType==4||extended->specialType==5||extended->specialType==255)))
        return NativeProjectileMetadataValid(*extended,p->mProjectileType,p->mMotionType);
    const auto* d=GetNativeProjectileData(p);
    return Current(p)&&d&&FusionFireActionProjectileMetadataValid(d->kind,NativeProjectileValidationDamage369(*d),d->sunOnHit,
        d->specialType,d->fireState,p->mProjectileType,p->mMotionType)&&!d->lastTorchId&&!d->lastTorchToken;
}
bool GetNativeFireActionProjectileCenter(const Projectile* p,float& x,float& y)
{
    if(!IsNativeFireActionProjectile(p))return false;
    x=p->mPosX+20;y=p->mPosY+p->mPosZ+20;
    return std::isfinite(x)&&std::isfinite(y);
}
bool GetNativeFireActionProjectileRect(const Projectile* p,Sexy::Rect& result)
{
    if(!IsNativeFireActionProjectile(p))return false;
    const auto kind=GetNativeProjectileData(p)->kind;
    float x=0,y=0;if(!GetNativeFireActionProjectileCenter(p,x,y))return false;
    const double scale=kind==12?.3:SquashScale;
    const double ox=(kind==12?.7128571:-.062675)*scale;
    const double oy=(kind==12?1.6495185:kind==36?2.3980184:1.7461257)*scale;
    const double w=(kind==12?2.0941527:3.4891138)*scale*PX;
    const double py=GetNativeFusionPixelsY(p->mBoard);
    const double h=(kind==12?1.1823587:kind==36?14.196761:13.317838)*scale*py;
    result=Sexy::Rect(static_cast<int>(std::floor(x+ox*PX-w*.5)),static_cast<int>(std::floor(y-oy*py-h*.5)),
        static_cast<int>(std::ceil(w)),static_cast<int>(std::ceil(h)));
    return true;
}
bool MoveNativeFireActionProjectile(Projectile* p)
{
    if(!IsNativeFireActionProjectile(p))return false;
    if(!Playing(p)||p->mDead)return true;
    const auto* d=GetNativeProjectileData(p);auto* b=p->mBoard;
    const double py=GetNativeFusionPixelsY(b);
    const double pitch=GetNativeFusionRowCount(b)==6?85.:100.;
    const double sx=(p->mPosX+20-b->GetCellCenterX(0,p->mRow))/PX-4.8;
    const double sy=2.3-(p->mPosY+20-(b->GridToPixelY(0,0)+50))/py;
    if(p->mProjectileAge>2000||sx>1.35*(b->GetColumnCount()-1)-4.8+1.85+3.85||sx< -8.65||
        sy<2.3-pitch/py*(GetNativeFusionRowCount(b)-1)-.6-2.85||sy>9.35){p->Die();return true;}
    p->mPosX+=p->mVelX;
    if(d->kind==12)
    {
        float dy=0;if(d->specialType)TryGetFusionThreeVerticalStep(d->specialType,(std::max)(p->mProjectileAge-1,0),dy);
        dy=static_cast<float>(dy*pitch/100.);
        p->mVelY=dy;p->mPosY+=dy;p->mShadowY+=dy;
    }
    else if(d->specialType==4||d->specialType==5)
    {
        float dy=0;
        TryGetFusionShooter267ThreeVerticalStep(d->specialType,(std::max)(p->mProjectileAge-1,0),dy,pitch);
        p->mVelY=dy;p->mPosY+=dy;p->mShadowY+=dy;
    }
    else if(d->specialType==1||d->specialType==255||(d->kind==28&&d->specialType==0))
    {
        float z=p->mPosZ,v=p->mVelZ;bool bounce=false;
        const float ground=static_cast<float>((SquashImageY+SquashShadowY-.15)*py);
        if(!TryStepFusionSquashProjectile(p->mPosZ,p->mVelZ,p->mAccZ,ground,z,v,bounce)){p->Die();return true;}
        p->mPosZ=z;p->mVelZ=v;
        if(bounce)
        {
            if(d->kind==36)
            {
                // CherrySquashBullet overrides only the landing callback;
                // BombCherry defaults its own1800, radius2 and source row.
                Burst(p->mBoard,p->mPosX+20,p->mPosY+20,p->mRow,1800,2,true);
                HealNativeCherryNutFromCircle(p->mBoard,p->mPosX+20,p->mPosY+20,p->mRow,100,2);
            }
            else if(SourceCaltropSquash28(p)){(void)SourceCaltropSquashLand41(p);return true;}
            else Burst(p->mBoard,p->mPosX+20,p->mPosY+20,p->mRow,d->damage,.5,false,true);
            LawnNet::NetTrace("Fusion native Squash267 landing id=%u payload=%u damage=%d row=%d tick=%d",p->mNetId,d->kind,d->damage,p->mRow,p->mBoard->mMainCounter);
        }
    }
    return true;
}
bool HandleNativeFireActionProjectileCollision(Projectile* p)
{
    if(!IsNativeFireActionProjectile(p))return false;
    if(!Playing(p)||p->mDead)return true;
    const auto* d=GetNativeProjectileData(p);if((d->kind==28||d->kind==36)&&(d->specialType==1||d->specialType==255))return true;
    Sexy::Rect rect;if(!GetNativeFireActionProjectileRect(p,rect))return true;
    auto* c=GetNativeContext(p->mBoard);if(!c)return true;
    const auto generation=p->mBoard->mProjectiles.DataArrayGetID(p);
    std::unordered_set<uint32_t> touching;
    Zombie* z=nullptr;
    while(p->mBoard->IterateZombies(z))
    {
        if(!Target(z)||z->mRow!=p->mRow||!rect.Intersects(z->GetZombieRect()))continue;
        const auto target=p->mBoard->mZombies.DataArrayGetID(z);touching.insert(target);
        const auto previous=c->fireContacts.find(generation);
        if(previous!=c->fireContacts.end()&&previous->second.contains(target))continue;
        p->DoImpact(z);
        if(p->mDead||d->kind==28||d->kind==36)break;
    }
    // Only current contact episodes are retained: exiting and entering again
    // is a new Unity OnTriggerEnter, unlike the rolling lifetime hit history.
    if(!p->mDead)c->fireContacts[generation]=std::move(touching);
    return true;
}
bool ApplyNativeFireActionProjectileImpact(Projectile* p,Zombie* z)
{
    if(!IsNativeFireActionProjectile(p))return false;
    if(!Playing(p)||p->mDead||!Target(z)||z->mBoard!=p->mBoard||z->mRow!=p->mRow)return true;
    if(SourceCaltropSquash28(p))
    {
        auto* d=GetNativeProjectileData(p);if(d->specialType==1||d->specialType==255)return true;
        if(!CanApplyNativeSourceProjectileDamage41(p,z,0,d->damage,d->sourceFromType41,false))return true;
        auto* app=p->mApp;auto* board=p->mBoard;const auto serial=GetNativeContextLifetimeSerial41(board);const auto epoch=GetNativeContext(board)->epoch;const auto uid=board->mProjectiles.DataArrayGetID(p);
        const auto shot=*d;p->PlayImpactSound(z);
        ApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false);
        if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||!GetNativeContext(board)||GetNativeContext(board)->epoch!=epoch)return true;
        p=board->mProjectiles.DataArrayTryToGet(uid);if(!p||p->mDead)return true;
        if(!ChangeNativeProjectileSourceMovingWay41(p,15))return true;
        d=GetNativeProjectileData(p);d->specialType=1;p->mMotionType=MOTION_LOBBED;p->mVelX=float(2.5*PX*.01);p->mVelZ*= -.75f;return true;
    }
    auto* d=GetNativeProjectileData(p);p->PlayImpactSound(z);
    if(d->kind==12)z->TakeDamage(5,1U);
    else if(d->specialType!=1&&d->specialType!=255)
    {
        z->TakeDamage(d->damage,0U);
        const bool extended=d->kind==36||d->specialType==4||d->specialType==5||p->mRotationSpeed>0;
        d->specialType=extended?255:1;p->mMotionType=MOTION_LOBBED;p->mVelZ*= -.75f;
        if(extended){p->mVelX=p->mRotationSpeed;p->mVelY=0;}
    }
    LawnNet::NetTrace("Fusion native FireAction impact projectile=%u kind=%u target=%u phase=%u damage=%d tick=%d",
        p->mNetId,d->kind,z->mNetId,d->specialType,d->damage,p->mBoard->mMainCounter);
    return true;
}
#include "FusionSourceIFVBlover961_41.inc"

}
