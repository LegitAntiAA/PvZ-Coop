#include "FusionNativeSourceClock313.h"
#include "FusionNativeEffects269.h"
#include <bit>
#include "FusionNativeTravelConsumers369.h"
#include "FusionNativeUltimateMagnet944_41.h"
#include "FusionNativeSuperMachineNut1151_41.h"
#include "FusionNativeIronStrike41.h"
#include "FusionNativeMagnetSquashNut5008_41.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionSourcePumpkin41Rules.h"
#include "FusionSourcePlantGraph41.h"
#include "FusionNativeWorldRemainder269.h"
#include "FusionNativeCompanions269.h"

#include "../Projectile.h"
#include "FusionSourceSquash41Rules.h"
#include "FusionNativePoison.h"
#include "FusionSourcePortalCornHole41Rules.h"
#include "FusionNativeShooterTiming.h"
#include "../Net/NetPresentation.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeVisual.h"
#include "FusionNativeHeavyZombie313BBridge.h"
#include "FusionNativeExtendedZombie313Bridge.h"
#include "FusionNativeExtendedZombie347.h"
#include "FusionNativeJackbox309Bridge.h"
#include "FusionMiasmaCollision41.h"
#include "FusionSourceMine41Geometry.generated.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativeEquipment268.h"
#include "FusionNativeZombies.h"
#include "FusionAction266Rules.h"
#include "FusionSourceMagnetAnchors41.generated.h"
#include "FusionNativeEquipment.h"
#include "FusionNative.h"
#include "FusionNativeDefender.h"
#include "FusionNativeProducer.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeGarlic.h"
#include "FusionNativeWater268.h"
#include "FusionNativeHypno269.h"
#include "FusionNativeSummonPlants269.h"
#include "FusionZombieRules.h"
#include "FusionBasePlantRules.h"
#include "../Board.h"
#include "../Coin.h"
#include "../GridItem.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include "../../Resources.h"
#include "../../SexyAppFramework/Image.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../Sexy.TodLib/TodFoley.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>
namespace LawnFusion
{
namespace
{
bool Current(const Plant* p)
{return p&&p->mBoard&&p->mApp&&p->mApp->mBoard==p->mBoard&&IsNativeFusionBoard(p->mBoard)&&GetNativePlantData(p);}
bool Live(const Plant* p){return Current(p)&&!p->mDead&&p->mIsOnBoard&&p->mPlantHealth>0;}
bool Host(const Plant* p)
{return Current(p)&&!p->mNetGhost&&!p->mApp->NetIsClient()&&!p->mBoard->mPaused&&p->mApp->mGameScene==SCENE_PLAYING;}
bool CurrentGraphMember41(const Plant* p) {
 const auto* d=GetNativePlantData(p);if(!d)return false;
 if(FusionUsesSource41Plant(d->kind)){uint32_t tag=0;return TryGetNativeSourcePlantTags41(p,tag)&&(tag&(1u<<13));}
 return FusionEquipmentMagnetMember(d->kind);
}
FusionMagnetGraphNode GraphNode41(Plant* p) {
 const auto* d=GetNativePlantData(p);const bool bound=d&&FusionUsesSource41Plant(d->kind);
 return {d?d->kind:uint16_t(65535),p->mPlantCol,p->mRow,true,bound,bound&&CurrentGraphMember41(p)};
}
int Ticks(float seconds){return static_cast<int>(std::ceil(double(seconds)*100));}
bool Target(Zombie* z)
{return z&&!z->mDead&&!z->IsDeadOrDying()&&z->mBodyHealth>0&&!z->mMindControlled&&z->mHasHead;}
bool PumpkinTarget(Zombie* z)
{return z&&!z->mDead&&!z->mNetGhost&&!z->IsDeadOrDying()&&z->mBodyHealth>0&&!z->mMindControlled&&
    !z->IsFlying()&&z->EffectedByDamage(1U)&&!NativeWater268ZombieCaptured(z);}
int First(const Zombie* z){if(const auto* d=GetNativeSourceZombieData(z)){if(d->kind==111)return 6;if(d->kind==109)return 7;}return z->mHelmType==HELMTYPE_BUCKET?2:z->mHelmType==HELMTYPE_FOOTBALL?4:0;}
int Second(const Zombie* z){return z->mShieldType==SHIELDTYPE_DOOR?1:z->mShieldType==SHIELDTYPE_LADDER?3:0;}
int Unique(Zombie* z)
{
    if(z->mZombiePhase==PHASE_JACK_IN_THE_BOX_RUNNING)return 1;
    if(z->mZombieType==ZOMBIE_POGO&&z->IsBouncingPogo())return 2;
    if(z->mZombieType==ZOMBIE_DIGGER&&z->mHasObject)return 3;
    return 0;
}
bool Circle(float x,float y,const Sexy::Rect& rect,double radius,double pixelsY)
{
    const double dx=((std::max)(double(rect.mX),(std::min)(double(x),double(rect.mX+rect.mWidth)))-x)/kFusionBasePixelsX;
    const double dy=((std::max)(double(rect.mY),(std::min)(double(y),double(rect.mY+rect.mHeight)))-y)/pixelsY;
    return dx*dx+dy*dy<=radius*radius;
}
bool CaptureProfile(Plant* p,FusionMagnetCaptureProfile& out)
{
    auto* state=GetNativeEquipmentPlantState(p);const auto* d=GetNativePlantData(p);
    if(!state||!d||!TryGetFusionMagnetCaptureProfile(d->kind,GetNativeFireLightLevel(p),state->seaGrown,state->retainedRowRange,out))return false;
    state->retainedRowRange=static_cast<uint8_t>(out.rowRange);return true;
}
bool NativeArmorPoint(Plant* p,Zombie* z,FusionEquipmentType type,float& x,float& y)
{
    const int helm=z->GetHelmDamageIndex(),shield=z->GetShieldDamageIndex();Sexy::Image* image=nullptr;
    if(type==FusionEquipmentType::Bucket)
    {image=helm==0?IMAGE_REANIM_ZOMBIE_BUCKET1:helm==1?IMAGE_REANIM_ZOMBIE_BUCKET2:IMAGE_REANIM_ZOMBIE_BUCKET3;z->GetTrackPosition("anim_bucket",x,y);x-=IMAGE_REANIM_ZOMBIE_BUCKET1->GetWidth()/2;y-=IMAGE_REANIM_ZOMBIE_BUCKET1->GetHeight()/2;}
    else if(type==FusionEquipmentType::Helmet)
    {image=helm==0?IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET:helm==1?IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET2:IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET3;z->GetTrackPosition("zombie_football_helmet",x,y);x+=37;y-=60;}
    else if(type==FusionEquipmentType::Door)
    {image=shield==0?IMAGE_REANIM_ZOMBIE_SCREENDOOR1:shield==1?IMAGE_REANIM_ZOMBIE_SCREENDOOR2:IMAGE_REANIM_ZOMBIE_SCREENDOOR3;z->GetTrackPosition("anim_screendoor",x,y);x-=IMAGE_REANIM_ZOMBIE_SCREENDOOR1->GetWidth()/2;y-=IMAGE_REANIM_ZOMBIE_SCREENDOOR1->GetHeight()/2;}
    else if(type==FusionEquipmentType::Ladder)
    {image=shield==0?IMAGE_REANIM_ZOMBIE_LADDER_1:shield==1?IMAGE_REANIM_ZOMBIE_LADDER_1_DAMAGE1:IMAGE_REANIM_ZOMBIE_LADDER_1_DAMAGE2;x=z->mPosX+31-IMAGE_REANIM_ZOMBIE_LADDER_5->GetWidth()/2;y=z->mPosY+20;}
    else if(type==FusionEquipmentType::Jackbox)
    {image=IMAGE_REANIM_ZOMBIE_JACKBOX_BOX;z->GetTrackPosition("Zombie_jackbox_box",x,y);x-=image->GetWidth()/2;y-=image->GetHeight()/2;}
    else if(type==FusionEquipmentType::Jumper)
    {image=IMAGE_ZOMBIEPOGO;z->GetTrackPosition("Zombie_pogo_stick",x,y);x+=40-IMAGE_REANIM_ZOMBIE_LADDER_5->GetWidth()/2;y+=84;}
    else if(type==FusionEquipmentType::Pickaxe)
    {image=IMAGE_REANIM_ZOMBIE_DIGGER_PICKAXE;z->GetTrackPosition("Zombie_digger_pickaxe",x,y);x-=image->GetWidth()/2;}
    if(!image)return false;
    // Plant.DrawMagnetItems uses scale.8. TodDrawImageCelScaledF centres its
    // transform at topLeft + celSize*.4; height offset is supplied by the plant.
    x+=image->GetCelWidth()*.4f;y+=image->GetCelHeight()*.4f+PlantDrawHeightOffset(p->mBoard,p,p->mSeedType,p->mPlantCol,p->mRow);
    return std::isfinite(x)&&std::isfinite(y);
}
bool SourceCapture41(const Plant*);
void Captured(Plant* p,Coin* coin,const FusionMagnetCaptureProfile& profile,int row,float x,float y,FusionEquipmentType capturedType)
{
    p->mTargetX=Ticks(profile.cooldownSeconds);auto* visual=GetNativePlantData(p);
    if(SourceCapture41(p)){auto* c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;if(c&&TryAssignSourceAttributeCountdown41(*c,profile.cooldownSeconds,next))*c=next;p->mTargetX=0;}
    if(visual->kind!=1102){visual->batchMode=kEquipmentAttract;visual->shootSeconds=0;}
    auto* state=GetNativeEquipmentPlantState(p);const auto* item=GetNativeEquipmentData(coin);
    state->lastCapturedType=capturedType;state->targetItemId=coin->mNetId;state->targetItemToken=item->instanceToken;
    if(profile.lightBurst&&!SourceCapture41(p))
    {
        std::vector<ZombieID> victims;Zombie* z=nullptr;
        while(p->mBoard->IterateZombies(z))if(Target(z)&&z->mRow==row&&Circle(x,y,z->GetZombieRect(),1,GetNativeFusionPixelsY(p->mBoard)))victims.push_back(p->mBoard->ZombieGetID(z));
        for(auto id:victims)if((z=p->mBoard->ZombieTryToGet(id))&&Target(z))z->TakeDamage(200,1U);
    }
    LawnNet::NetTrace("Fusion equipment capture plant=%u kind=%u coin=%u captureType=%u payloadType=%u cooldown=%d row=%d tick=%d",p->mNetId,GetNativePlantData(p)->kind,coin->mNetId,unsigned(capturedType),unsigned(item->type),p->mTargetX,row,p->mBoard->mMainCounter);
}
bool SourceCapture41(const Plant* p)
{const auto* d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceMagnetCapture41Kind(d->kind);}
void SourceUpdate41(Plant*);
bool SourceTouch41(Plant* p,Zombie* z,float radius,float cx,float cy)
{
    const auto* d=GetNativeSourceZombieData(z);
    if(!d||z->mDead||z->mNetGhost||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mMindControlled)return false;
    std::array<MiasmaPoint41,8> polygon{};uint8_t n=0;bool active=false;
    if(!QueryNativeMiasmaRootCollider41(z,polygon,n,active)||!active)return false;
    const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
    for(unsigned i=0;i<n;++i){polygon[i].x=(polygon[i].x-cx)/px;polygon[i].y=(polygon[i].y-cy)/py;}
    bool hit=false;return TryMiasmaCirclePolygon41(0,0,radius,{polygon.data(),n},hit)&&hit;
}
bool SourceMagnetPlan41(Zombie* z,FusionEquipmentCapturePlan& plan,int& slot,const char*& path)
{
    const auto* d=GetNativeSourceZombieData(z);if(!d)return false;
    const auto* anchor=FindSourceMagnetAnchor41(d->kind);if(!anchor)return false;
    if(d->kind==80&&FusionUsesSource41Zombie(80)&&d->sourceFirstArmorType41==5)
    {
        if(!d->sourceFirstArmorPresent41||anchor->first!=5||!*anchor->firstPath)return false;
        plan.type=FusionEquipmentType::PortalHeart;plan.commit=FusionEquipmentCaptureCommit::Helmet;
        slot=0;path=anchor->firstPath;return true;
    }
    if(d->sourceFirstArmorType41==2||d->sourceFirstArmorType41==4){
        if(!d->sourceFirstArmorPresent41||anchor->first!=d->sourceFirstArmorType41||!*anchor->firstPath)return false;
        slot=0;path=anchor->firstPath;return TryGetFusionEquipmentArmorCapture(0,d->sourceFirstArmorType41,plan);
    }
    // Returned WallNut/TallNut buckets require their source virtual factory;
    // retain those receivers explicitly rather than transplanting a new item.
    if(d->sourceFirstArmorType41==7||d->sourceFirstArmorType41==8)return false;
    if(d->sourceSecondArmorType41==1||d->sourceSecondArmorType41==3){
        if(!d->sourceSecondArmorPresent41||anchor->second!=d->sourceSecondArmorType41||!*anchor->secondPath)return false;
        if(d->sourceSecondArmorType41==1&&d->kind!=8&&d->kind!=114)return false;
        if(d->sourceSecondArmorType41==3&&d->kind!=33)return false;
        slot=1;path=anchor->secondPath;return TryGetFusionEquipmentArmorCapture(1,d->sourceSecondArmorType41,plan);
    }
    uint8_t unique=0;if(!QueryNativeUniqueItemType41(z,unique)||!unique||unique>3||!*anchor->uniquePath)return false;
    if(unique==1&&!CanDisarmNativeJackbox309(z))return false;
    if((unique==2||unique==3)&&d->kind!=75&&!GetNativeHeavyZombie313B(z))return false;
    slot=2;path=anchor->uniquePath;return TryGetFusionEquipmentArmorCapture(2,unique,plan);
}
bool SourceMagnetCommit41(Zombie* z,int slot,FusionEquipmentType type)
{
    if(slot==0){z->mHelmHealth=0;z->mHelmType=HELMTYPE_NONE;return CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::FirstRemoved);}
    if(slot==1){
        if(type==FusionEquipmentType::Ladder){z->mShieldHealth=0;return NativeHeavyZombie313BActorLoseObject(z);}
        z->ShowDoorArms(false);z->mShieldType=SHIELDTYPE_NONE;z->mShieldHealth=0;
        return CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::SecondRemoved);
    }
    if(GetNativeSourceZombieData(z)->kind==75&&type==FusionEquipmentType::Pickaxe)return DisarmNativeSourceHypnoPickaxe75(z);
    return type==FusionEquipmentType::Jackbox?CommitNativeJackbox309Disarm(z):NativeHeavyZombie313BActorLoseObject(z);
}
bool SourceCaptureZombie41(Plant* p,Zombie* z,const FusionMagnetCaptureProfile& profile)
{
    NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!NativeSourceDamage41WorldSupported(key.board))return false;
    const auto* zd=GetNativeSourceZombieData(z);if(!zd||z->mDead||z->mMindControlled)return false;
    const auto uid=key.board->mZombies.DataArrayGetID(z);const auto token=zd->instanceToken;const auto net=z->mNetId;const int row=z->mRow;
    FusionEquipmentCapturePlan plan;int slot=-1;const char* path=nullptr;
    if(!SourceMagnetPlan41(z,plan,slot,path)||!CanCreateNativeEquipment(key.board,plan.type)||!LawnNet::NetSourceSound284Ready(key.app,83))return false;
    float x=0,y=0,ex=0,ey=0;
    if(!GetNativeSourceZombie269NodePoint(z,path,x,y)||!TryGetNativeEquipmentHoldAnchor(p,ex,ey))return false;
    if(zd->kind==80){if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return false;y-=float(GetNativeFusionPixelsY(key.board));}
    struct Victim{uint32_t uid,token;};std::vector<Victim> burst;int raw=0;
    if(profile.lightBurst){
        if(!GetNativeSourceAttackDamage41(p,raw))return false;
        Zombie* other=nullptr;while(key.board->IterateZombies(other))if(other->mRow==row&&SourceGloomStatus41(GetNativeFusionZombieStatus(other),other->mMindControlled,true)&&SourceTouch41(p,other,1,x,y)){
            const auto* d=GetNativeSourceZombieData(other);if(!CanApplyNativeSourceTypedDamage41(other,4,raw,key.kind,false))return false;
            burst.push_back({key.board->mZombies.DataArrayGetID(other),d->instanceToken});
        }
    }
    auto* coin=CreateNativeEquipmentForCapture(p,plan.type,x,y,ex,ey);if(!coin)return false;
    const auto coinId=coin->mNetId;const auto coinToken=GetNativeEquipmentData(coin)->instanceToken;
    if(!SourceMagnetCommit41(z,slot,plan.type)){if(auto*c=ResolveNativeEquipment(key.board,coinId,coinToken))RetireNativeEquipment(c,false);return false;}
    // Actual source Lantern.AttrackItem type4 area precedes base AttrackItem.
    for(const auto& hit:burst){if(!(p=ResolveNativeAttributePlant41(key)))return true;auto* other=key.board->mZombies.DataArrayTryToGet(hit.uid);const auto* d=GetNativeSourceZombieData(other);if(other&&!other->mDead&&d&&d->instanceToken==hit.token)ApplyNativeSourceTypedDamage41(other,4,raw,key.kind,false);}
    if(!(p=ResolveNativeAttributePlant41(key)))return true;coin=ResolveNativeEquipment(key.board,coinId,coinToken);if(!coin)return true;
    Captured(p,coin,profile,row,x,y,plan.type);LawnNet::NetPlaySourceSound284(key.app,83,.5f,1);
    LawnNet::NetTrace("Fusion sourceMagnet41 capture plant=%u kind=%u target=%u token=%u uid=%u coin=%u slot=%d item=%u",p->mNetId,key.kind,net,token,uid,coinId,slot,unsigned(plan.type));return true;
}
void SourceSearch41(Plant* p,const FusionMagnetCaptureProfile& profile)
{
    if(GetNativeEquipmentHeldBy(p))return;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
    float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return;y-=.5f*float(GetNativeFusionPixelsY(key.board));
    std::vector<uint32_t> targets;Zombie* z=nullptr;
    while(key.board->IterateZombies(z))if(!z->mDead&&!z->mMindControlled&&(profile.wholeWorld||
        (std::abs(z->mRow-p->mRow)<=profile.rowRange&&SourceTouch41(p,z,profile.radius,x,y))))targets.push_back(key.board->mZombies.DataArrayGetID(z));
    for(auto uid:targets){if(!(p=ResolveNativeAttributePlant41(key)))return;z=key.board->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead&&SourceCaptureZombie41(p,z,profile))return;}
    // Existing native Ladder grid carrier remains its concrete representation.
    // Its source prefab shape is not approximated by a zero-area point here.
}

bool CaptureZombie(Plant* p,Zombie* z,const FusionMagnetCaptureProfile& profile)
{
    if(SourceCapture41(p))return SourceCaptureZombie41(p,z,profile);
    if(!Target(z))return false;FusionEquipmentCapturePlan plan;
    if(!TryGetFusionEquipmentArmorCapture(0,First(z),plan)&&!TryGetFusionEquipmentArmorCapture(1,Second(z),plan)&&!TryGetFusionEquipmentArmorCapture(2,Unique(z),plan))return false;
    if(plan.preserveReturnedBucket||!CanCreateNativeEquipment(p->mBoard,plan.type))return false;
    float x=0,y=0,endX=0,endY=0;
    if(!GetNativeEquipmentPlantState(p)||!NativeArmorPoint(p,z,plan.type,x,y)||!TryGetNativeEquipmentHoldAnchor(p,endX,endY))return false;
    auto* coin=CreateNativeEquipmentForCapture(p,plan.type,x,y,endX,endY);if(!coin)return false;
    // This known native leaf cannot allocate/fail. All authoritative carrier
    // and visual admission was completed before touching the actual armor.
    p->MagnetShroomAttactItem(z);p->mMagnetItems[0].mItemType=MAGNET_ITEM_NONE;
    p->mState=STATE_READY;p->mStateCountdown=0;
    Captured(p,coin,profile,z->mRow,x,y,plan.type);return true;
}
bool CaptureLadder(Plant* p,GridItem* item,const FusionMagnetCaptureProfile& profile,float x,float y)
{
    float endX=0,endY=0;if(!TryGetNativeEquipmentHoldAnchor(p,endX,endY))return false;
    auto* coin=CreateNativeEquipmentForCapture(p,FusionEquipmentType::Ladder,x,y,endX,endY);if(!coin)return false;
    const int row=item->mGridY;item->GridItemDie();Captured(p,coin,profile,row,x,y,FusionEquipmentType::Ladder);return true;
}
void Search(Plant* p,const FusionMagnetCaptureProfile& profile)
{
    if(SourceCapture41(p)){SourceSearch41(p,profile);return;}
    if(GetNativeEquipmentHeldBy(p))return;float x=0,y=0;if(!p->GetShadowCenter(x,y))return;
    const double py=GetNativeFusionPixelsY(p->mBoard);Zombie* z=nullptr;
    // Source Physics2D order has no native equivalent; real DataArray order is
    // the deterministic native adapter, without a parallel target collection.
    while(p->mBoard->IterateZombies(z))if(Target(z)&&(profile.wholeWorld||
        (std::abs(z->mRow-p->mRow)<=profile.rowRange&&Circle(x,y-float(.5*py),z->GetZombieRect(),profile.radius,py))))
        if(CaptureZombie(p,z,profile))return;
    if(profile.wholeWorld)return; // MagnetBlover override scans zombieList only.
    GridItem* item=nullptr;
    while(p->mBoard->IterateGridItems(item))if(!item->mDead&&item->mGridItemType==GRIDITEM_LADDER&&std::abs(item->mGridY-p->mRow)<=profile.rowRange)
    {
        const float lx=float(p->mBoard->GetCellCenterX(item->mGridX,item->mGridY)),ly=float(p->mBoard->GridToPixelY(item->mGridX,item->mGridY)+50);
        if(Circle(x,y-float(.5*py),Sexy::Rect(int(lx),int(ly),0,0),profile.radius,py)&&CaptureLadder(p,item,profile,lx,ly))return;
    }
}
std::vector<Plant*> Component(Plant* p)
{
    std::vector<Plant*> all;std::vector<FusionMagnetGraphNode> nodes;Plant* other=nullptr;std::size_t own=0;
    while(p->mBoard->IteratePlants(other))if(Live(other)&&CurrentGraphMember41(other))
    {if(other==p)own=all.size();all.push_back(other);nodes.push_back(GraphNode41(other));}
    if(all.empty()||own>=all.size()||all[own]!=p)return {};
    std::vector<bool> reached(all.size(),false);reached[own]=true;bool changed=true;
    while(changed){changed=false;for(std::size_t i=0;i<all.size();++i)if(!reached[i])for(std::size_t j=0;j<all.size();++j)
        if(reached[j]&&FusionEquipmentGraphAdjacent(nodes[i].column,nodes[i].row,nodes[j].column,nodes[j].row)){reached[i]=true;changed=true;break;}}
    std::vector<Plant*> result;for(std::size_t i=0;i<all.size();++i)if(reached[i])result.push_back(all[i]);return result;
}
bool Sink(Plant* target,FusionEquipmentType type,Coin* item)
{
    const bool accepted=TryNativeEquipmentGraphSink(target,type,item);
    if(!accepted)LawnNet::NetTrace("Fusion equipment graph dependency kind=%u type=%u tick=%d",GetNativePlantData(target)->kind,unsigned(type),target->mBoard->mMainCounter);
    return accepted;
}
void Rearm(Plant* p)
{
    NativePlant41Key sourceKey;const bool source=SourceCapture41(p);if(source&&!TryBindNativePlant41(p,sourceKey))return;
    auto* state=GetNativeEquipmentPlantState(p);if(!state)return;const auto type=state->lastCapturedType;
    auto* visual=GetNativePlantData(p);
    if(visual->kind!=1102){visual->batchMode=kEquipmentIdle;visual->shootSeconds=-1;visual->idleSeconds=0;}
    auto* coin=ResolveNativeEquipment(p->mBoard,state->targetItemId,state->targetItemToken);
    state->targetItemId=0;state->targetItemToken=0;
    if(coin&&!ConsumeNativeEquipment(coin))return;
    auto group=Component(p);Plant* box=nullptr;Plant* machine=nullptr;std::vector<Plant*> hypno,sameRow;
    for(auto* q:group)
    {const auto k=GetNativePlantData(q)->kind;if(k==246&&!box)box=q;if(k==924&&!machine)machine=q;
     if(k==1157){hypno.push_back(q);if(q->mRow==p->mRow)sameRow.push_back(q);}}
    if(box)Sink(box,type,nullptr);else if(machine)Sink(machine,type,nullptr);
    else {auto& eligible=sameRow.empty()?hypno:sameRow;if(!eligible.empty())Sink(eligible[RandRangeInt(0,int(eligible.size())-1)],type,nullptr);}
    if(source&&!(p=ResolveNativeAttributePlant41(sourceKey)))return;
    state=GetNativeEquipmentPlantState(p);visual=GetNativePlantData(p);
    if(GetNativePlantData(p)->kind==1101)
    {
        if(state->seaCallbacks<static_cast<uint32_t>((std::numeric_limits<int>::max)()))++state->seaCallbacks;
        if(state&&state->seaCallbacks>=3&&!state->seaGrown){state->seaGrown=true;visual->batchMode=kEquipmentGrow;visual->shootSeconds=0;if(source)LawnNet::NetPlaySourceSound284(p->mApp,56,.5f,1);}
    }
    LawnNet::NetTrace("Fusion equipment rearm plant=%u type=%u tick=%d",p->mNetId,unsigned(type),p->mBoard->mMainCounter);
}
bool SourceRearm41(const NativePlant41Key& key)
{auto* p=ResolveNativeAttributePlant41(key);if(p)Rearm(p);return true;}
void SourceUpdate41(Plant* p)
{
    NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
    if(GetNativePlantData(p)->kind==1102&&p->mTargetY>0&&!--p->mTargetY){p->Die();return;}
    AdvanceNativeAttributeClock41(p,.01f,SourceRearm41);
    if(!(p=ResolveNativeAttributePlant41(key)))return;
    const auto* clock=EditNativeAttributeClock41(p);
    // Source Magnet.FixedUpdate performs searches at50Hz; Attribute is the
    // existing100Hz Plant.Update clock, independent of Animator speed.
    if(clock&&clock->remaining==0&&!(key.board->mMainCounter&1)){FusionMagnetCaptureProfile profile;if(CaptureProfile(p,profile))Search(p,profile);}
}

float SourceSpeed(Zombie* z)
{
    if(const auto* source=GetNativeSourceZombieData(z))
    {
        float factor=1;const auto* garlic=GetNativeZombieGarlicData(z);
        if(TryGetNativeSourceZombieStatusSpeedFactor41(z,source->kind,z->mChilledCounter>0,z->mIceTrapCounter>0,z->mButteredCounter>0,garlic&&FusionGarlicStopsWalking(*garlic),factor))return source->originSpeed*factor;
        return 0;
    }
    // Classic controls have no Unity originSpeed; their native status factor is
    // explicit. Initial fixture velocity0 is not an animation-speed override.
    return z->IsImmobilizied()?0.f:z->IsMovingAtChilledSpeed()?.5f:1.f;
}
bool SourcePumpkin41(const Plant* p) {const auto* d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceMagnetPumpkin41Kind(d->kind);}
bool SourcePumpkinBox41(Plant* p,Zombie* z) {
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));y-=1.2f*py;
 const std::array<MiasmaPoint41,4> box={{{x-1.5f*px,y-1.5f*py},{x+1.5f*px,y-1.5f*py},{x+1.5f*px,y+1.5f*py},{x-1.5f*px,y+1.5f*py}}};
 std::array<MiasmaPoint41,8> polygon{};uint8_t n=0;bool active=false;
 return QueryNativeMiasmaRootCollider41(z,polygon,n,active)&&active&&SourceMine41PolygonsTouch(box,{polygon.data(),n});
}
bool SourcePumpkinAttribute41(const NativePlant41Key& key) {
 auto* p=ResolveNativeAttributePlant41(key);if(!p)return true;
 if(auto* c=EditNativeAttributeClock41(p)){SourceAttributeClock41 next;if(TryAssignSourceAttributeCountdown41(*c,6.f,next))*c=next;}
 if(!NativeSourceDamage41WorldSupported(key.board))return true;
 RebuildNativeEquipmentGraph(key.board);const int count=GetNativeEquipmentGraphCount(p);
 struct Hit {uint32_t uid;uint16_t net;int raw;};std::vector<Hit> hits;
 Zombie* z=nullptr;while(key.board->IterateZombies(z)){
  const auto* d=GetNativeSourceZombieData(z);
  if(z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mMindControlled||std::abs(z->mRow-p->mRow)>1||!SourcePumpkinBox41(p,z))continue;
  const bool metal=SourceMagnetPumpkin41Metal(d->sourceFirstArmorType41,d->sourceSecondArmorType41,d->kind);
  uint8_t unique=0;
  if(!metal&&(!QueryNativeUniqueItemType41(z,unique)||unique<1||unique>3))continue;
  const float value=float(count*20)*d->sourceFragileValue41;
  if(!std::isfinite(value)||value<0.f||value>=2147483648.f)continue;
  int raw=int(value);float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"",zx,zy))continue;
  const int col=key.board->PixelToGridX(zx,zy);
  const bool water=key.board->IsValidGridCell(col,z->mRow)&&key.board->GetGridSquareTypeAt(col,z->mRow)==GRIDSQUARE_POOL;
  if(water){if(raw>(std::numeric_limits<int>::max)()/2)continue;raw+=raw;}
  if(!CanApplyNativeSourceTypedDamage41(z,4,raw,key.kind,false))continue;
  hits.push_back({key.board->mZombies.DataArrayGetID(z),z->mNetId,raw});
 }
 for(auto hit:hits){if(key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial)return true;
  const auto* c=GetNativeContext(key.board);if(!c||c->epoch!=key.epoch)return true;
  z=key.board->mZombies.DataArrayTryToGet(hit.uid);if(z&&!z->mDead&&z->mNetId==hit.net)ApplyNativeSourceTypedDamage41(z,4,hit.raw,key.kind,false);
 }
 return true;
}

void Pumpkin(Plant* p)
{
    if(SourcePumpkin41(p)){NativePlant41Key key;if(TryBindNativePlant41(p,key))SourcePumpkinAttribute41(key);return;}
    RebuildNativeEquipmentGraph(p->mBoard);const auto* own=GetNativeEquipmentPlantState(p);float x=0,y=0;
    if(!own||!p->GetShadowCenter(x,y))return;const double py=GetNativeFusionPixelsY(p->mBoard);
    const Sexy::Rect area(int(std::floor(x-1.5*kFusionBasePixelsX)),int(std::floor(y-1.7*py)),int(std::ceil(3*kFusionBasePixelsX)),int(std::ceil(3*py)));
    std::vector<ZombieID> targets;Zombie* z=nullptr;
    while(p->mBoard->IterateZombies(z))if(PumpkinTarget(z)&&std::abs(z->mRow-p->mRow)<=1&&area.Intersects(z->GetZombieRect()))
    {const auto* source=GetNativeSourceZombieData(z);if(FusionMagnetPumpkinMetalTarget(First(z),Second(z),Unique(z),source?source->kind:-1))targets.push_back(p->mBoard->ZombieGetID(z));}
    const auto* definition=FusionFindPlant(GetNativePlantData(p)->kind);if(!definition)return;
    for(auto id:targets)if((z=p->mBoard->ZombieTryToGet(id))&&PumpkinTarget(z))
    {
        const int col=p->mBoard->PixelToGridX(z->mPosX+60,z->mPosY);const bool water=p->mBoard->IsValidGridCell(col,z->mRow)&&p->mBoard->GetGridSquareTypeAt(col,z->mRow)==GRIDSQUARE_POOL;
        int damage=0;if(!TryGetFusionMagnetPumpkinDamage(definition->damage,own->componentSize,SourceSpeed(z),water,damage))continue;
        z->TakeDamage(damage,1U);LawnNet::NetTrace("Fusion equipment Pumpkin plant=%u target=%u damage=%d graph=%u water=%d tick=%d",p->mNetId,z->mNetId,damage,own->componentSize,water?1:0,p->mBoard->mMainCounter);
    }
}
bool SourceSunMagnetAttribute41(const NativePlant41Key& key)
{
    auto* p=ResolveNativeAttributePlant41(key);if(!p)return true;
    auto* clock=EditNativeAttributeClock41(p);if(!clock)return false;
    SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(*clock,30.f,next))return false;
    *clock=next;p->mTargetY=50;
    p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,50);return true;
}
bool ProduceSourceSunMagnetItem41(Plant* p)
{
    NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
    auto* state=GetNativeEquipmentPlantState(p);if(!state)return false;
    if(state->pendingItemDraw<0)state->pendingItemDraw=int8_t(RandRangeInt(0,5));
    FusionEquipmentType type;if(!TryGetFusionSourceSunMagnetItem41(state->pendingItemDraw,type))return false;
    float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
    y-=float(GetNativeFusionPixelsY(key.board));
    Plant* right=nullptr;
    while(key.board->IteratePlants(right))if(Live(right)&&right->mRow==p->mRow&&right->mPlantCol==p->mPlantCol+1)
    {
        const auto* d=GetNativePlantData(right);if(!d)continue;
        if(d->kind==1157&&CanUseNativeEquipmentOnPlant(right,type))return Sink(right,type,nullptr);
        if(d->kind==924&&CanUseNativeEquipmentOnPlant(right,FusionEquipmentType::Bucket))return Sink(right,FusionEquipmentType::Bucket,nullptr);
        if(d->kind==1166)
        {auto* item=CreateNativeEquipment(key.board,type,x,y);if(!item)return false;
         (void)Sink(right,FusionEquipmentType::Bucket,item);return true;}
    }
    if(!CreateNativeEquipment(key.board,type,x,y))return false;
    if(ResolveNativeAttributePlant41(key))LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1);
    return true;
}
bool ProduceItem(Plant* p)
{
    if(const auto* data=GetNativePlantData(p);data&&FusionUsesSource41Plant(data->kind)&&(data->kind==1154||data->kind==974)){
        const bool emitted=ProduceSourceSunMagnetItem41(p);
        if(emitted&&data->kind==974)StartNativeSourceSunRepair41(p);
        return emitted;
    }
    auto* state=GetNativeEquipmentPlantState(p);if(!state)return false;
    if(state->pendingItemDraw<0)state->pendingItemDraw=static_cast<int8_t>(RandRangeInt(0,9));
    int itemKind=0;FusionEquipmentType type=FusionEquipmentType::None;
    if(!TryGetFusionSunMagnetWeightedItem(state->pendingItemDraw,itemKind,type))return false;
    auto* b=p->mBoard;Plant* right=nullptr;
    while(b->IteratePlants(right))if(Live(right)&&right->mRow==p->mRow&&right->mPlantCol==p->mPlantCol+1)
    {
        const auto k=GetNativePlantData(right)->kind;
        if(k==1157){Sink(right,type,nullptr);return true;}
        if(k==924){Sink(right,FusionEquipmentType::Bucket,nullptr);return true;}
        if(k==1166)
        {float x=0,y=0;if(!right->GetShadowCenter(x,y))return false;auto* coin=CreateNativeEquipment(b,type,x,y);if(!coin)return false;Sink(right,FusionEquipmentType::Bucket,coin);return true;}
    }
    for(auto* q:Component(p))if(GetNativePlantData(q)->kind==246){Sink(q,type,nullptr);return true;}
    float x=0,y=0;if(!p->GetShadowCenter(x,y))return false;auto* coin=CreateNativeEquipment(b,type,x,y);
    if(coin)LawnNet::NetTrace("Fusion equipment SunMagnet item plant=%u coin=%u type=%u item=%d tick=%d",p->mNetId,coin->mNetId,unsigned(type),itemKind,b->mMainCounter);
    return coin!=nullptr;
}
}
bool QueryNativeUniqueItemType41(const Zombie* z,uint8_t& out) {
 if(!z||!z->mBoard||!z->mApp||z->mApp->mBoard!=z->mBoard)return false;
 const auto* d=GetNativeSourceZombieData(z);if(!d)return false;
 const auto uid=z->mBoard->mZombies.DataArrayGetID(const_cast<Zombie*>(z));
 if(!uid||z->mBoard->mZombies.DataArrayTryToGet(uid)!=z)return false;
 switch(d->kind){
 case 24:case 30:{const auto* state=GetNativeJackbox309(z);if(!state||!state->initialized||state->failed)return false;out=state->boxPresent?1:0;return true;}
 case 28:case 32:{const auto* state=GetNativeHeavyZombie313B(z);if(!state||!state->initialized||state->failed)return false;int first=0,second=0,unique=0;
  if(!GetNativeHeavyZombie313BEquipment(z,first,second,unique)||unique<0||unique>5)return false;out=uint8_t(unique);return true;}
 case 38:case 39:{const auto*s=GetNativeExtendedZombie313(z);const uint8_t expected=d->kind==38?4:5;if(!s||!s->initialized||s->failed||(s->uniqueType!=0&&s->uniqueType!=expected))return false;out=s->uniqueType;return true;}
 case 75:{const auto*s=GetNativeExtendedZombie313(z);if(!s||!s->initialized||s->failed||(s->uniqueType!=0&&s->uniqueType!=3))return false;out=s->uniqueType;return true;}
 default:out=0;return true; // Remaining pinned239 prefab/default ordinary native paths have no unique item.
 }
}
bool IsNativeEquipmentPlant(const Plant* p){const auto* d=GetNativePlantData(p);return d&&FindFusionEquipmentProfile(d->kind);}
bool QueryNativeSourceMagnetRecipients41(Plant* p,std::vector<Plant*>& out)
{
    if(!Live(p)||!CurrentGraphMember41(p))return false;
    auto result=Component(p);if(result.empty())return false;
    out=std::move(result);return true;
}
int GetNativeEquipmentGraphCount(const Plant* target)
{
    if(!Live(target)||!CurrentGraphMember41(target))return 0;
    std::vector<Plant*> plants;std::vector<FusionMagnetGraphNode> nodes;Plant* plant=nullptr;
    while(target->mBoard->IteratePlants(plant))if(Live(plant)&&CurrentGraphMember41(plant))
    {plants.push_back(plant);nodes.push_back(GraphNode41(plant));}
    std::vector<uint32_t> sizes;if(!TryGetFusionMagnetComponentSizes(nodes.data(),nodes.size(),sizes))return 0;
    const auto found=std::find(plants.begin(),plants.end(),target);
    return found==plants.end()?0:int(sizes[std::distance(plants.begin(),found)]);
}
void RebuildNativeEquipmentGraph(Board* b)
{
    if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!IsNativeFusionBoard(b))return;
    std::vector<Plant*> plants;std::vector<FusionMagnetGraphNode> nodes;Plant* p=nullptr;
    while(b->IteratePlants(p))if(Live(p)&&CurrentGraphMember41(p))
    {plants.push_back(p);nodes.push_back(GraphNode41(p));}
    std::vector<uint32_t> sizes;if(!TryGetFusionMagnetComponentSizes(nodes.data(),nodes.size(),sizes))return;
    for(std::size_t i=0;i<plants.size();++i)if(auto* state=GetNativeEquipmentPlantState(plants[i]))state->componentSize=static_cast<uint16_t>(sizes[i]);
}
void InitializeNativeEquipmentPlant(Plant* p)
{
    if(!Host(p)||!IsNativeEquipmentPlant(p))return;auto* d=GetNativePlantData(p);const auto* profile=FindFusionEquipmentProfile(d->kind);
    auto* state=GetNativeEquipmentPlantState(p);if(!state)return;*state={};
    p->mPlantHealth=p->mPlantMaxHealth=profile->maximumHealth;p->SetSleeping(false);p->mWakeUpCounter=0;
    d->animationSpeed=RandRangeFloat(.9f,1.1f);d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=0;d->batchBagCount=d->batchRageTicks=0;d->batchShotCount=0;
    p->mTargetX=Ticks(profile->initialAttributeSeconds);p->mTargetY=0;p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;
    d->productionTicks=d->pendingProductionTicks=0;p->mLaunchCounter=0;p->mState=STATE_READY;
    if(profile->family==FusionEquipmentFamily::Defender||profile->family==FusionEquipmentFamily::Pumpkin)InitializeNativeDefender(p);
    if(d->kind==1154||d->kind==974)
    {
        if(d->kind==1154)InitializeNativeProducer(p);
        if(FusionUsesSource41Plant(d->kind))
        {d->sourceAttribute41={true,10.f,-1.f,0.f,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};p->mTargetX=0;}
    }
    if(SourcePumpkin41(p)){
      d->sourceAttribute41={true,6.f,-1.f,0.f,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};p->mTargetX=0;
      if(const auto* def=FusionFindPlant(d->kind);def&&def->hasStats)p->mPlantHealth=p->mPlantMaxHealth=def->maxHealth;
    }
    if(SourceCapture41(p)){
      d->sourceAttribute41={true,d->kind==1102?.5f:0.f,-1.f,0.f,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};p->mTargetX=0;
      if(const auto* def=FusionFindPlant(d->kind);def&&def->hasStats)p->mPlantHealth=p->mPlantMaxHealth=def->maxHealth;
    }
    if(d->kind==1102){p->mDoSpecialCountdown=Ticks(.38333333f/d->animationSpeed);d->batchMode=kEquipmentBlow;d->shootSeconds=0;}
    RebuildNativeEquipmentGraph(p->mBoard);
}
bool UpdateNativeEquipmentPlant(Plant* p)
{
    if(IsNativeSourceUltimateMagnet944_41(p))return true; // Own Update already executes once after common Plant.Update.
    if(!IsNativeEquipmentPlant(p))return false;if(!Host(p)||!Live(p)||p->mSquished)return true;
    auto* d=GetNativePlantData(p);const auto* profile=FindFusionEquipmentProfile(d->kind);
    if(SourcePumpkin41(p)){AdvanceNativeAttributeClock41(p,.01f,SourcePumpkinAttribute41);return true;}
    if(SourceCapture41(p)){SourceUpdate41(p);return true;}
    if(d->kind==1102&&p->mTargetY>0&&!--p->mTargetY){p->Die();return true;}
    if(d->kind==1154||d->kind==974)
    {
        const bool source=FusionUsesSource41Plant(d->kind);NativePlant41Key key;
        if(source&&!TryBindNativePlant41(p,key))return true;
        if(d->kind==1154)UpdateNativeProducer(p);
        if(source&&!(p=ResolveNativeAttributePlant41(key)))return true;
        if(p->mTargetY>0&&!--p->mTargetY)
        {
            const bool produced=ProduceItem(p);
            if(source&&!(p=ResolveNativeAttributePlant41(key)))return true;
            if(produced){if(auto* current=GetNativeEquipmentPlantState(p))current->pendingItemDraw=-1;}
            else {p->mTargetY=1;return true;}
        }
        if(source)
        {float speed=1.f;
            if(d->kind==974){speed=(std::min)(4.f,1.f+.15f*float(GetNativeFireLightLevel(p))+.05f*float(GetNativeEquipmentGraphCount(p)));d->sourceAttack41.attributeSpeed=speed;}
            AdvanceNativeAttributeClock41(p,.01f,SourceSunMagnetAttribute41);return true;}
    }
    if(p->mTargetX>0&&!--p->mTargetX)
    {
        if(profile->family==FusionEquipmentFamily::Capture)Rearm(p);
        else if(profile->family==FusionEquipmentFamily::Pumpkin){p->mTargetX=Ticks(6);Pumpkin(p);}
        else if(d->kind==1154){p->mTargetX=Ticks(30);p->mTargetY=50;p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,50);}
    }
    if(profile->family==FusionEquipmentFamily::Capture&&!p->mTargetX)
    {FusionMagnetCaptureProfile capture;if(CaptureProfile(p,capture))Search(p,capture);}
    return true;
}
void UpdateNativeEquipmentPlantPhase(Plant* p)
{
    if(IsNativeSourceUltimateMagnet944_41(p))return;
    if(!IsNativeEquipmentPlant(p)||!Host(p)||!Live(p))return;if(SourcePumpkin41(p)){UpdateNativeSource41Defender(p);return;}auto* d=GetNativePlantData(p);d->idleSeconds+=.01f;
    if(d->shootSeconds>=0)d->shootSeconds+=.01f;
    if(d->batchMode==kEquipmentBlow&&d->shootSeconds>=1.2666667f/d->animationSpeed)
    {d->batchMode=kEquipmentBlowLoop;d->shootSeconds=0;}
    else if(d->batchMode==kEquipmentAttract||d->batchMode==kEquipmentGrow)
    {
        const float clip=d->batchMode==kEquipmentGrow?1.f:d->kind==1101?.6333333f:.68333334f;
        if(d->shootSeconds>=clip/d->animationSpeed)
        {d->batchMode=d->batchMode==kEquipmentGrow?kEquipmentIdle:kEquipmentHolding;d->shootSeconds=-1;d->idleSeconds=0;}
    }
}
bool ApplyNativeEquipmentPlantSpecial(Plant* p)
{
    if(!IsNativeEquipmentPlant(p))return false;if(GetNativePlantData(p)->kind!=1102)return true;
    if(!Host(p)||!Live(p)||p->mTargetY)return true;
    if(SourceCapture41(p)){
      if(!NativeSourceBlover41WorldSupported(p->mBoard)||!LawnNet::NetSourceSound284Ready(p->mApp,87))return true;
      NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
      std::vector<uint32_t> targets;Zombie* z=nullptr;
      while(key.board->IterateZombies(z))if(!z->mDead&&GetNativeFusionZombieStatus(z)==10)targets.push_back(key.board->mZombies.DataArrayGetID(z));
      unsigned attached=0;for(auto uid:targets){if(!(p=ResolveNativeAttributePlant41(key)))return true;z=key.board->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead&&CanAttachNativeSourceBlow41(z)&&AttachNativeSourceBlow41(z))++attached;}
      if(!(p=ResolveNativeAttributePlant41(key)))return true;
      if(key.board->mBackground==BACKGROUND_4_FOG)key.board->mFogBlownCountDown=3000;
      p->mTargetY=1000;LawnNet::NetPlaySourceSound284(key.app,87,.5f,1);
      LawnNet::NetTrace("Fusion sourceMagnetBlover41 targets=%zu attached=%u unsupported=%zu",targets.size(),attached,targets.size()-attached);return true;
    }
    Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))if(Target(z)&&z->IsFlying())z->mBlowingAway=true;
    p->mBoard->mFogBlownCountDown=4000;p->mTargetY=1000;p->mApp->PlaySample(Sexy::SOUND_BLOVER);return true;
}
void NativeEquipmentPlantRemoving(Plant* p,int)
{
    if(!Current(p)||p->mNetGhost||p->mApp->NetIsClient()||!IsNativeEquipmentPlant(p))return;
    if(IsNativeSourceUltimateMagnet944_41(p)){NativeSourceUltimateMagnet944Removing41(p);RebuildNativeEquipmentGraph(p->mBoard);return;}
    if(auto* coin=GetNativeEquipmentHeldBy(p)){if(GetNativePlantData(p)->kind==1102||(SourceCapture41(p)&&GetNativePlantData(p)->kind==1166&&GetNativeEquipmentData(coin)->weapon))ConsumeNativeEquipment(coin);else DropNativeEquipmentFromPlant(coin);}
    RebuildNativeEquipmentGraph(p->mBoard);
}
void NativeEquipmentCoinRemoving268(Coin* coin)
{
    NativeSourceUltimateMagnet944CoinRemoving41(coin);
    RemoveNativeSourceIronStrikeCoin41(coin);
    const auto* data=GetNativeEquipmentData(coin);if(!data||!coin->mBoard||coin->mApp->NetIsClient())return;
    Plant* p=nullptr;while(coin->mBoard->IteratePlants(p))if(auto* state=GetNativeEquipmentPlantState(p))
        if(state->targetItemId==coin->mNetId&&state->targetItemToken==data->instanceToken){state->targetItemId=0;state->targetItemToken=0;}
}
bool CanUseNativeEquipmentOnPlant(const Plant* p,FusionEquipmentType type)
{FusionBucketReceiverEffect effect;const auto* d=GetNativePlantData(p);return Live(p)&&d&&
    (d->kind==1151&&FusionUsesSource41Plant(1151)?FusionEquipmentTypeValid(int(type)):d->kind==1157||d->kind==1166?CanUseNativeSummonPlants269Item(p,type):d->kind==924?(FusionEquipmentTypeValid(int(type))&&CanUseNativeHypno269Item(p)):
     TryGetFusionBucketReceiverEffect(d->kind,int(type),p->mPlantHealth,p->mPlantMaxHealth,effect,FusionUsesSource41Plant(d->kind)));}
bool TryUseNativeEquipmentOnPlant(Plant* p,FusionEquipmentType type,Coin* item)
{
    if(!Host(p)||!CanUseNativeEquipmentOnPlant(p,type))return false;
    uint32_t itemToken=0;
    if(item){const auto* data=GetNativeEquipmentData(item);if(!data||data->phase==NativeEquipmentPhase::IronStrike41||data->sourceUltimate944_41.mode||data->type!=type||item->mDead||item->mBoard!=p->mBoard)return false;
        itemToken=data->instanceToken;if(!itemToken||p->mBoard->mCoins.DataArrayTryToGet(itemToken)!=item)return false;}
    if(IsNativeSourceSuperMachineNut1151_41(p))return UseNativeSourceSuperMachineNutItem1151_41(p,item);
    if(GetNativePlantData(p)->kind==924)return TryUseNativeHypno269Item(p,item);
    if(GetNativePlantData(p)->kind==1157||GetNativePlantData(p)->kind==1166)return TryUseNativeSummonPlants269Item(p,type,item);
    FusionBucketReceiverEffect effect;TryGetFusionBucketReceiverEffect(GetNativePlantData(p)->kind,int(type),p->mPlantHealth,p->mPlantMaxHealth,effect,FusionUsesSource41Plant(GetNativePlantData(p)->kind));
    const uint16_t old=p->mNetId;auto* b=p->mBoard;
    if(effect.replacementKind!=65535){if(!TryReplaceNativeEquipmentReceiver(p,effect.replacementKind,FusionUsesSource41Plant(GetNativePlantData(p)->kind)?type:FusionEquipmentType::None))return false;}
    else if(effect.sunValue){if(!EmitNativeSourceSun(p,0))return false;}
    else if(NativeSourcePlantRecoveryAllowed41(p)){p->mPlantHealth=int((std::min)(int64_t(p->mPlantMaxHealth),int64_t(p->mPlantHealth)+effect.recoverHealth));p->mEatenFlashCountdown=25;NativePlantHealthChanged(p,effect.recoverHealth,true,false);}
    if(item&&(b->mCoins.DataArrayTryToGet(itemToken)!=item||!ConsumeNativeEquipment(item)))return false;
    LawnNet::NetTrace("Fusion equipment receiver plant=%u type=%u replacement=%u recover=%d sun=%d tick=%d",old,unsigned(type),effect.replacementKind,effect.recoverHealth,effect.sunValue,b->mMainCounter);return true;
}
bool GetNativeEquipmentPlantVisualPose(const Plant* p,const char*& state,float& elapsed)
{
    if(!IsNativeEquipmentPlant(p))return false;const auto* d=GetNativePlantData(p);const auto* own=GetNativeEquipmentPlantState(p);
    state="idle";elapsed=d->idleSeconds;
    if(d->batchMode==kEquipmentBlow){state="blow";elapsed=d->shootSeconds;}
    else if(d->batchMode==kEquipmentBlowLoop){state="blowloop";elapsed=d->shootSeconds;}
    else if(d->batchMode==kEquipmentGrow){state="grow";elapsed=d->shootSeconds;}
    else if(d->batchMode==kEquipmentAttract){state="attrack";elapsed=d->shootSeconds;}
    else if(d->batchMode==kEquipmentHolding||(d->kind==1101&&own&&own->seaGrown))state="idle2";
    return std::isfinite(elapsed)&&elapsed>=0;
}
#include "FusionSourceIronStrike41.inc"
#include "FusionSourceMagnetIronCollect1494_41.inc"
#include "FusionSourceMagnetSquashNut5008_41.inc"
#include "FusionSourceUltimateMagnet944_41.inc"

}
