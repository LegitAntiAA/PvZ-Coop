#include "FusionNativeProjectileBuff369.h"
#include "FusionNativeSummonPlants269.h"
#include "FusionNativeHostileProjectile.h"
#include "FusionNativeJackbox309Bridge.h"
#include "FusionNativeZombies.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativeHeavyZombie313BBridge.h"
#include "FusionNativeFireActionBatch.h"
#include <climits>
#include "FusionNativeSnowGun363.h"
#include "FusionHostileProjectileRules.h"
#include "FusionBasePlantRules.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionPlantTags41.h"
#include "FusionSourceZombieTypes313.h"
#include "SpecialZombie269Rules.h"
#include "FusionEquipmentRules.h"
#include "FusionNativeCompanions269.h"
#include "FusionFireActionBatchRules.h"
#include "FusionNativeWorldActors269.h"
#include "FusionNativeZombieVisual.h"
#include "FusionMiasmaCollision41.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativeWater268.h"
#include "FusionNative.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeDefender.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeBasePlants.h"
#include "FusionNativeUmbrellaBatch.h"
#include "FusionNativeVisual.h"
#include "FusionNativeEffects269.h"
#include "FusionNativeZombie313Dispatch.h"
#include "../Net/NetPresentation.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>

namespace LawnFusion
{
namespace
{
bool Touches(const FusionRecipientRect& a,const Sexy::Rect& b)
{ return a.x<=b.mX+b.mWidth&&a.x+a.width>=b.mX&&a.y<=b.mY+b.mHeight&&a.y+a.height>=b.mY; }
// Bullet_basketball.HitPlant: source damage -> FlashOnce -> Die. The
// existing health-changed presentation supplies native flash; no stock impact
// callback or sound is dispatched for this source-only body.
bool SourceBasketballPlantImpact41(Projectile* p,Plant* target)
{
    const auto* data=GetNativeProjectileData(p);
    if(!data||!data->sourceRevision41||data->kind!=58)return false;
    auto* b=p->mBoard;auto* app=p->mApp;const auto* td=GetNativePlantData(target);
    if(data->hitLatched||p->mDead||p->mNetGhost||!b||!app||app->mBoard!=b||app->NetIsClient()||
       !CanApplyNativeFusionGameplay(b))return true;
    if(!td||target->mBoard!=b||target->mDead||!target->mIsOnBoard||target->mPlantHealth<=0||
       !NativeSourcePlantDamage41WorldSupported(b)||!NativeProjectileMetadataValid(*data,p->mProjectileType,p->mMotionType))return true;
    const auto* context=GetNativeContext(b);if(!context)return true;
    const uint64_t lifetime=GetNativeContextLifetimeSerial41(b);
    const uint32_t epoch=context->epoch,uid=b->mProjectiles.DataArrayGetID(p),targetUid=b->mPlants.DataArrayGetID(target),token=td->instanceToken;
    const uint16_t id=p->mNetId,targetId=target->mNetId;const int damage=data->damage;
    if(!lifetime||!uid||!targetUid||!token||!id||!targetId)return true;
    GetNativeProjectileData(p)->hitLatched=true; // Consume before virtual damage can recurse.
    ApplyNativeSourcePlantDamage(target,damage,0);
    // Damage can retire either generation, or replace the entire Board.
    if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=lifetime)return true;
    context=GetNativeContext(b);if(!context||context->epoch!=epoch)return true;
    auto* retained=b->mPlants.DataArrayTryToGet(targetUid);const auto* retainedData=GetNativePlantData(retained);
    const bool sameTarget=retained&&retained->mNetId==targetId&&retainedData&&retainedData->instanceToken==token;
    p=b->mProjectiles.DataArrayTryToGet(uid);data=GetNativeProjectileData(p);
    if(!p||p->mNetId!=id||p->mDead||!data||!data->sourceRevision41||data->kind!=58)return true;
    LawnNet::NetTrace("Fusion source41 basketball impact projectile=%u plant=%u token=%u damage=%d targetRetained=%d tick=%d",
        id,targetId,token,damage,sameTarget?1:0,b->mMainCounter);
    p->Die();return true;
}
struct CherryTarget41 {uint32_t uid=0,token=0;uint16_t id=0;};
struct SourceCherry41
{
    LawnApp* app;Board* board;uint64_t serial;uint32_t epoch,uid;uint16_t id;
    int raw,report,row;float x,y;CherryTarget41 selected;bool fragile101=false;
    SourceCherry41(Projectile* p,Plant* target,bool contact):app(p->mApp),board(p->mBoard),
        serial(GetNativeContextLifetimeSerial41(board)),epoch(GetNativeContext(board)->epoch),
        uid(board->mProjectiles.DataArrayGetID(p)),id(p->mNetId),raw(GetNativeProjectileData(p)->damage),
        report(GetNativeProjectileData(p)->sourceFromType41),row(target?target->mRow:p->mRow),
        x(p->mPosX+20-(contact?float(.5*kFusionBasePixelsX):0)),
        y(p->mPosY+p->mPosZ+20+(contact?float(.2*GetNativeFusionPixelsY(board)):0))
    {if(target)selected=PlantRef(target);
     Zombie*z=nullptr;while(board->IterateZombies(z))if(!z->mDead&&!NativeSourceDeathIgnoresGarlic313(z)&&
      GetNativeFusionZombieKind(z)==249&&FusionUsesSource41Zombie(249)&&GetNativeFusionZombieStatus(z)==43){fragile101=true;break;}}
    bool Same()const {const auto* c=app&&app->mBoard==board&&serial&&GetNativeContextLifetimeSerial41(board)==serial?GetNativeContext(board):nullptr;return c&&c->epoch==epoch;}
    Projectile* P()const {if(!Same())return nullptr;auto* p=board->mProjectiles.DataArrayTryToGet(uid);const auto* d=GetNativeProjectileData(p);
        return p&&p->mNetId==id&&!p->mDead&&d&&d->kind==3&&d->sourceRevision41&&(NativeSourceProjectilePhysicalMode41(*d)||d->sourceMovingWay41==8||((d->sourceShootByZombie41||d->sourceFromType41==903)&&(d->sourceMovingWay41==0||d->sourceMovingWay41==6)))? p:nullptr;}
    bool Playing()const {auto* p=P();return p&&!app->NetIsClient()&&!p->mNetGhost&&!board->mPaused&&CanApplyNativeFusionGameplay(board);}
    CherryTarget41 PlantRef(Plant* p)const {const auto* d=GetNativePlantData(p);return p&&d?CherryTarget41{board->mPlants.DataArrayGetID(p),d->instanceToken,p->mNetId}:CherryTarget41{};}
    CherryTarget41 ZombieRef(Zombie* z)const {const auto* d=GetNativeSourceZombieData(z);return z&&d?CherryTarget41{board->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId}:CherryTarget41{};}
    Plant* PlantAt(CherryTarget41 r)const {if(!Same()||!r.uid||!r.token)return nullptr;auto* p=board->mPlants.DataArrayTryToGet(r.uid);const auto* d=GetNativePlantData(p);
        return p&&p->mNetId==r.id&&!p->mDead&&p->mIsOnBoard&&d&&d->instanceToken==r.token?p:nullptr;}
    Zombie* ZombieAt(CherryTarget41 r)const {if(!Same()||!r.uid||!r.token)return nullptr;auto* z=board->mZombies.DataArrayTryToGet(r.uid);const auto* d=GetNativeSourceZombieData(z);
        return z&&z->mNetId==r.id&&!z->mDead&&d&&d->instanceToken==r.token?z:nullptr;}
    bool Single(Plant* p)const
    {
        const auto* d=GetNativePlantData(p);uint32_t tags=0;bool pumpkin=false,nut=false,spike=false;int level=0;
        if(TryGetNativeSourcePlantTags41(p,tags))
        {pumpkin=(tags&Source41Generated::Tag41_pumpkinPlant)!=0;nut=(tags&Source41Generated::Tag41_nutPlant)!=0;}
        else {TryGetSpecialZombie269SourcePlantTraits(d->kind,spike,nut,level);pumpkin=FusionSuperCherryPlantPumpkin(d->kind);}
        return FusionSource41SuperCherrySingleTarget(d->kind,pumpkin,nut,FusionSourcePlantIsBigNut313(d->kind));
    }
    bool Plan(Plant* p,FusionSuperCherryPlantPlan& plan,bool& earlyIgnore)const
    {
        const auto* d=GetNativePlantData(p);if(!d||!d->instanceToken)return false;
        const Source41Generated::PlantTags41* traits=nullptr;
        for(const auto& t:Source41Generated::plantTags41)if(t.kind==d->kind){traits=&t;break;}
        if(!traits)return false;
        const bool caltrop=(traits->categoryMask&Source41Generated::Tag41_caltropPlant)!=0;
        const bool flying=(traits->categoryMask&Source41Generated::Tag41_flyingPlant)!=0;
        earlyIgnore=caltrop||flying;
        if(fragile101&&!earlyIgnore&&!CanAddNativeSourcePlantFragile101_41(p))return false;
        bool protectedCell=false,graph=false;Plant* cover=nullptr;
        while(board->mPlants.IterateNext(cover))if(!cover->mDead&&cover->mIsOnBoard&&cover->mPlantCol==p->mPlantCol&&cover->mRow==p->mRow)
            if(const auto* c=GetNativePlantData(cover);c&&(c->kind==922||c->kind==1164||c->kind==1169))protectedCell=true;
        if(d->kind==911)
        {
            std::vector<Plant*> component{p};
            for(size_t n=0;n<component.size();++n){Plant* member=nullptr;while(board->mPlants.IterateNext(member))
                if(!member->mDead&&member->mIsOnBoard&&GetNativePlantData(member)&&FusionEquipmentMagnetMember(GetNativePlantData(member)->kind)&&
                   std::find(component.begin(),component.end(),member)==component.end()&&
                   FusionEquipmentGraphAdjacent(component[n]->mPlantCol,component[n]->mRow,member->mPlantCol,member->mRow))component.push_back(member);}
            for(auto* member:component){const auto k=GetNativePlantData(member)->kind;if(k==935||k==1097)graph=true;}
        }
        return TryPlanFusionSource41SuperCherryPlantHit(d->kind,caltrop,flying,protectedCell,graph,plan)&&
            (plan.effect!=FusionSuperCherryPlantEffect::RecoverPot||(d->kind==5005?CanApplyNativeSourcePotFire41(p):CanApplyNativeSourceCherryPotRecovery41(p)));
    }
    bool PlantHit(CherryTarget41 ref)
    {
        auto* q=PlantAt(ref);if(!q)return true;FusionSuperCherryPlantPlan plan;bool early=false;if(!Plan(q,plan,early))return false;
        // Actual PlantTakeDamage debits RealTakeDamage before ID dispatch,
        // after TypeMgr's caltrop/flying early returns. It bypasses GetDamage.
        if(fragile101&&!early&&!AddNativeSourcePlantFragile101_41(q))return false;
        const auto state=GetNativePlantData(q)->sourceDamage41;
        if(!early&&state.hasEffect101)
        {const float value=1000.f*state.effect101*.1f;if(!std::isfinite(value)||value<0||value>2147483520.f)return false;
         if(!ApplyNativeSourcePlantRealDamage41(q,int(value)))return false;
         if(!Playing())return false;q=PlantAt(ref);if(!q)return true;}
        if(plan.effect==FusionSuperCherryPlantEffect::RecoverPot){
            if(GetNativePlantData(q)->kind==5005)(void)ApplyNativeSourceDragonPotRecovery41(q,false);
            else (void)ApplyNativeSourceCherryPotRecovery41(q,false);
        }
        else if(plan.effect==FusionSuperCherryPlantEffect::Heal){if(FusionUsesSource41Plant(GetNativePlantData(q)->kind))(void)RecoverNativeSourcePlantTyped41(q,plan.amount,15);else RecoverNativeCompanions269Plant(q,plan.amount);}
        else if(plan.effect==FusionSuperCherryPlantEffect::Damage)ApplyNativeSourcePlantDamage(q,plan.amount,15);
        return Playing();
    }
    bool Gather(std::vector<CherryTarget41>& plants,std::vector<CherryTarget41>& zombies)const
    {
        plants.clear();zombies.clear();const double py=GetNativeFusionPixelsY(board),ratio=kFusionBasePixelsY/py;
        // Native's established root-collider projection is the physical-query
        // adapter. This is a second pass after direct/orthogonal callbacks.
        if(PlantAt(selected)){Plant* q=nullptr;while(board->mPlants.IterateNext(q))
            if(!q->mDead&&q->mIsOnBoard&&GetNativePlantData(q)&&std::abs(q->mRow-row)<=1&&NativeSourcePlantColliderEnabled(q))
            {const auto r=q->GetPlantRect();if(FusionFireCircleTouchesRect(x,y,1.5,r.mX,y+(r.mY-y)*ratio,r.mWidth,r.mHeight*ratio))plants.push_back(PlantRef(q));}}
        Zombie* z=nullptr;while(board->mZombies.IterateNext(z))
        {
            if(z->mDead)continue;const auto* d=GetNativeSourceZombieData(z);if(!d)return false;
            // The actual249 Fragile101 writer and actual237 receiver are
            // admitted explicitly below; old actors still require source code.
            if((d->kind==249&&!FusionUsesSource41Zombie(249))||(d->kind==237&&!FusionUsesSource41Zombie(237))||(selected.uid&&d->kind==223&&!FusionUsesSource41Zombie(223)))return false;
            const bool submarine=d->kind==237&&FusionUsesSource41Zombie(237)&&!z->mMindControlled;
            if(NativeSourceDeathIgnoresGarlic313(z)||(!z->mMindControlled&&!submarine)||std::abs(z->mRow-row)>1)continue;
            std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool active=false;
            if(!QueryNativeMiasmaRootCollider41(z,points,count,active))return false;if(!active)continue;
            for(unsigned i=0;i<count;++i){points[i].x=float((points[i].x-x)/kFusionBasePixelsX);points[i].y=float((points[i].y-y)/py);}
            bool touches=false;if(!TryMiasmaCirclePolygon41(0,0,1.5,{points.data(),count},touches))return false;
            if(touches&&(submarine||d->kind==107||FusionPuffLove269CanSplash(GetNativeFusionZombieStatus(z),z->mRow-row,false,false)))zombies.push_back(ZombieRef(z));
        }
        return true;
    }
    bool PaperBoost41(bool commit)const
    {
        auto*target=PlantAt(selected);if(!target)return true;bool active=false;Zombie*z=nullptr;
        while(board->mZombies.IterateNext(z))if(!z->mDead&&GetNativeFusionZombieKind(z)==223&&!z->mMindControlled&&
            FusionUsesSource41Zombie(223)&&GetNativeFusionZombieStatus(z)!=4){active=true;break;}
        if(!active)return true;if(!EnsureNativeNpc41Effect(board,167))return false;
        const int col=target->mPlantCol,row=target->mRow;std::vector<CherryTarget41>cross;Plant*q=nullptr;
        while(board->mPlants.IterateNext(q))if(!q->mDead&&q->mIsOnBoard&&GetNativePlantData(q)&&NativeSourcePlantListed41(q)&&
            ((q->mPlantCol==col&&std::abs(q->mRow-row)<=1)||(q->mRow==row&&std::abs(q->mPlantCol-col)<=1)))cross.push_back(PlantRef(q));
        for(auto ref:cross)if(auto*p=PlantAt(ref);p&&!NativeSourcePlantDamage41WorldSupported(p->mBoard))return false;
        if(!commit)return true;float px=0,py=0;if(!target->GetShadowCenter(px,py))return false;
        SpawnNativeNpc41Effect(board,167,px,py-.7f*float(GetNativeFusionPixelsY(board)),target->mRenderOrder+1,true);
        // Actual BombCherry.PaperExplode precedes ordinary plant damage and
        // independently captures all component identities in the cross.
        for(auto ref:cross){if(!Playing())return false;if(auto*p=PlantAt(ref))ApplyNativeSourcePlantDamage(p,300,GetNativeProjectileData(P())->sourceShootByZombie41?22:15);}
        return Playing();
    }
    bool Preflight()const
    {
        if(!Playing()||!PrepareNativeSourceSuperCherry41(board)||!std::isfinite(x)||!std::isfinite(y))return false;
        const auto* d=GetNativeProjectileData(P());if(!d)return false;
        const bool source135=report==903&&!d->sourceShootByZombie41&&!d->sourceCapturedAttack41&&GetNativeContext(board)->sourceChomperCherry135From41.contains(uid);
        if(report!=-1&&!source135)return false;
        if(!(d->specialType==13&&raw==60)&&!(d->sourceShootByZombie41&&!d->specialType&&raw>=0)&&!source135)return false;
        if(!PaperBoost41(false))return false;
        std::vector<CherryTarget41> plants,zombies;if(!Gather(plants,zombies))return false;
        if(auto* target=PlantAt(selected)){plants.push_back(selected);Plant* q=nullptr;while(board->mPlants.IterateNext(q))
            if(q!=target&&!q->mDead&&q->mIsOnBoard&&GetNativePlantData(q)&&FusionSuperCherryCollateralCell(q->mPlantCol-target->mPlantCol,q->mRow-target->mRow))plants.push_back(PlantRef(q));}
        for(auto r:plants)if(auto* q=PlantAt(r)){FusionSuperCherryPlantPlan plan;bool early=false;if(!Plan(q,plan,early))return false;}
        for(auto r:zombies)if(auto* z=ZombieAt(r);z&&!(GetNativeFusionZombieKind(z)==237&&!z->mMindControlled)&&!CanApplyNativeSourceTypedDamage41(z,10,GetNativeFusionZombieKind(z)==107?raw/2:raw,report,false))return false;
        return true;
    }
    void Commit()
    {
        GetNativeProjectileData(P())->hitLatched=true;
        SpawnNativeNpc41Effect(board,14,x,y,int(RENDER_LAYER_TOP),true);if(!Playing())return;
        LawnNet::NetPlaySourceSound284(app,40,.2f,1.f);if(!Playing())return;
        if(!PaperBoost41(true))return;
        if(auto* target=PlantAt(selected))
        {
            const bool single=Single(target);const int col=target->mPlantCol,targetRow=target->mRow;
            std::vector<CherryTarget41> direct{selected};Plant* q=nullptr;
            if(!single)while(board->mPlants.IterateNext(q))if(q!=target&&!q->mDead&&q->mIsOnBoard&&GetNativePlantData(q)&&FusionSuperCherryCollateralCell(q->mPlantCol-col,q->mRow-targetRow))direct.push_back(PlantRef(q));
            for(auto ref:direct)if(!PlantHit(ref))return;
            if(single){if(auto* p=P())p->Die();return;}
        }
        // Unity queries the overlap only after direct plant callbacks. Do not
        // deduplicate a surviving direct target from this actual second pass.
        std::vector<CherryTarget41> plants,zombies;if(!Playing()||!Gather(plants,zombies))return;
        for(auto ref:plants)if(!PlantHit(ref))return;
        for(auto ref:zombies)
        {
            if(!Playing())return;auto* z=ZombieAt(ref);if(!z)continue;
            if(GetNativeFusionZombieKind(z)==237&&!z->mMindControlled){
                auto*d=GetNativeSourceZombieData(z);if(d->originSpeed<4.f)d->originSpeed+=.1f;
                const int64_t hp=int64_t(d->health)+int64_t(raw/2);d->health=float((std::min)(hp,int64_t(z->mBodyMaxHealth)));
                z->mBodyHealth=NativeSourceZombieLivenessHealth(d->health);
                // Exact following virtual KillByCaltrop dispatch is base RET
                // for CherrySubmarine; it is not a damage/flash substitute.
                continue;
            }
            const int amount=GetNativeFusionZombieKind(z)==107?raw/2:raw;
            if(!CanApplyNativeSourceTypedDamage41(z,10,amount,report,false)||!ApplyNativeSourceTypedDamage41(z,10,amount,report,false))return;
        }
        if(auto* p=P()){LawnNet::NetTrace("Fusion source41 CatapultCherry immediate projectile=%u rawNpc=%d rawPlant=1000 npcType=10 plantType=15 report=%d tick=%d",id,raw,report,board->mMainCounter);p->Die();}
    }
};
bool SourceSuperCherryImpact41(Projectile* p,Plant* target,bool contact)
{
    const auto* d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->kind!=3)return false;
    if(d->hitLatched||!p->mBoard||!GetNativeContext(p->mBoard)||(target&&target->mBoard!=p->mBoard))return true;
    SourceCherry41 operation(p,target,contact);if(operation.Preflight())operation.Commit();return true;
}

}

Projectile* CreateNativeSourceNpcCherry41(Zombie* z,int row,float x,float y,int raw,uint8_t status)
{
    const auto* parent=GetNativeSourceZombieData(z);
    if(!z||!parent||(!SourceGatlingPaper41Kind(parent->kind)&&parent->kind!=223)||!FusionUsesSource41Zombie(parent->kind)||z->mDead||z->mNetGhost||
       !z->mBoard||!z->mApp||z->mApp->mBoard!=z->mBoard||z->mApp->NetIsClient()||!CanApplyNativeFusionGameplay(z->mBoard)||
       row!=z->mRow||!std::isfinite(x)||!std::isfinite(y)||(raw!=300&&raw!=1000&&raw!=1800)||(status!=0&&status!=6))return nullptr;
    NativeProjectileData d;d.kind=3;d.damage=raw;d.isZombieBullet=!z->mMindControlled;
    if(!PrepareNativeProjectileSource41(d,-1,z->IsWalkingBackwards()?0:6))return nullptr;
    d.sourceShootByZombie41=true;d.sourceBulletStatus41=status;
    if(!NativeProjectileMetadataValid(d,PROJECTILE_PEA,MOTION_STRAIGHT)||!EnsureNativeProjectileVisuals(z->mBoard,3)||
       !PrepareNativeSourceSuperCherry41(z->mBoard)||z->mBoard->mProjectiles.mSize>=z->mBoard->mProjectiles.mMaxSize)return nullptr;
    auto* p=z->mBoard->AddProjectile(int(x-20),int(y-20),z->mRenderOrder-1,row,PROJECTILE_PEA);if(!p)return nullptr;
    p->mMotionType=MOTION_STRAIGHT;p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=0;p->mShadowY=y;
    p->mVelX=float((d.sourceMovingWay41==0?1:-1)*.06*kFusionBasePixelsX);p->mVelY=p->mVelZ=p->mAccZ=0;
    p->mX=int(p->mPosX);p->mY=int(p->mPosY);p->mRotation=p->mRotationSpeed=0;
    if(!AttachNativeProjectile(z->mBoard,p,d)){p->Die();return nullptr;}
    if(parent->kind==223)p->mVelX*=2; // Actual AnimShoot doubles source uniqueSpeed after setting raw300.
    LawnNet::NetPlaySourceSound284(z->mApp,uint16_t(RandRangeInt(3,4)),.5f);return p;
}
bool PrepareNativeSourceSuperCherry41(Board* b)
{return NativeSourceDamage41WorldSupported(b)&&EnsureNativeNpc41Effect(b,14)&&LawnNet::NetSourceSound284Ready(b->mApp,40);}

bool IsNativeSourceSuperCherryProjectile(const Projectile* p)
{
    const auto* d=GetNativeProjectileData(p);
    if(d&&d->kind==3&&d->sourceRevision41&&(NativeSourceProjectilePhysicalMode41(*d)||d->sourceShootByZombie41||(d->sourceFromType41==903&&!d->sourceShootByZombie41)))return NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
    if(d&&d->kind==3&&NativeProjectileValidationDamage369(*d)==300&&d->isZombieBullet&&d->goldAttracted&&(d->specialType==4||d->specialType==5))
        return NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
    return d&&d->isZombieBullet&&(FusionSuperCherryProjectileMetadataValid(d->kind,NativeProjectileValidationDamage369(*d),
        d->specialType,true,p->mProjectileType,p->mMotionType)||FusionCatapultCherry343MetadataValid(
        d->kind,NativeProjectileValidationDamage369(*d),d->specialType,true,p->mProjectileType,p->mMotionType))&&
        NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
}
bool UpdateNativeSourceSuperCherryProjectile(Projectile* p,NativeSuperCherryContact contact)
{
    // Way13 keeps the genuine catapult gravity/trajectory below; all contact
    // paths share the actual SuperCherryBullet -> BombCherry continuation.
    if(!IsNativeSourceSuperCherryProjectile(p)||!contact||GetNativeProjectileData(p)->specialType==13)return false;
    auto* b=p->mBoard;
    if(p->mDead||p->mNetGhost||!b||!b->mApp||b->mApp->NetIsClient()||!CanApplyNativeFusionGameplay(b))return true;
    if(UpdateNativeSuperCherryStart(p))return true;
    const double py=GetNativeFusionPixelsY(b),px=kFusionBasePixelsX;
    const double sx=(p->mPosX+20-b->GetCellCenterX(0,0))/px-4.8;
    const double sy=2.3-(p->mPosY+20-(b->GridToPixelY(0,0)+50))/py;
    const double maxX=1.35*(b->GetColumnCount()-1)-4.8+1.85,minY=2.3-(b->GridToPixelY(0,GetNativeFusionRowCount(b)-1)-b->GridToPixelY(0,0))/py-.6;
    // Bullet.MoveDieUpdate422CF0: non-throwing right margin is exactly+1.
    if(!std::isfinite(sx)||!std::isfinite(sy)||sx< -12||sx>maxX+1||sy<minY||sy>6.5)
    {p->Die();return true;}
    if(GetNativeProjectileData(p)->goldAttracted)
    {if(!MoveNativeGoldMagnet269Projectile(p))return true;}
    else
    {p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);}
    FusionRecipientRect rect;
    if(!TryMakeFusionShooterBatchProjectileRect(3,p->mPosX+20,p->mPosY+20,rect)){p->Die();return true;}
    const double ratio=py/kFusionBasePixelsY;
    rect.y=p->mPosY+20+(rect.y-p->mPosY-20)*ratio;rect.height*=ratio;
    Plant* plant=nullptr;
    while(b->mPlants.IterateNext(plant))
    {
        const auto* target=GetNativePlantData(plant);
        if(!target||plant->mDead||plant->mPlantHealth<=0||
            (target->kind==1456&&FusionUsesSource41Plant(1456)?(p->mRow!=plant->mRow||!NativeSourcePlantColliderEnabled(plant)||NativeSourceSeaChomper41Short(plant)):!FusionSuperCherryPlantCollides(target->kind,p->mRow,plant->mRow,NativeSourcePlantColliderEnabled(plant)))||
            !Touches(rect,plant->GetPlantRect()))continue;
        if(TryReflectNativeSuperCherryProjectile(p,plant))return true;
        contact(p,SelectNativeSuperCherryPlantTarget(p,plant),true);
        return true; // A refused birth must never fall through to stock enemy collision.
    }
    Zombie* zombie=nullptr;
    while(b->mZombies.IterateNext(zombie))
    {
        const int status=GetNativeFusionZombieStatus(zombie);
        if(zombie->mDead||zombie->IsDeadOrDying()||zombie->mBodyHealth<=0||!zombie->mMindControlled||
            zombie->mRow!=p->mRow||NativeWater268ZombieCaptured(zombie)||status==7||status==10||status==12||
            (status>=20&&status<=24)||!Touches(rect,zombie->GetZombieRect()))continue;
        contact(p,nullptr,false);return true;
    }
    return true;
}

bool CanInvokeNativeSourceHostileCherry3Land41(const Projectile*source)
{auto*p=const_cast<Projectile*>(source);const auto*d=GetNativeProjectileData(p);if(!p||!d||!d->sourceRevision41||d->kind!=3||!d->isZombieBullet||d->hitLatched||!IsNativeSourceSuperCherryProjectile(p))return false;SourceCherry41 operation(p,nullptr,false);return operation.Preflight();}
bool InvokeNativeSourceHostileCherry3Land41(Projectile*p)
{if(!CanInvokeNativeSourceHostileCherry3Land41(p))return false;return SourceSuperCherryImpact41(p,nullptr,false);}

bool QueueNativeSuperCherryStart(Projectile* p,Plant* target,bool plantContact)
{
    if(!IsNativeSourceSuperCherryProjectile(p)||p->mDead||p->mNetGhost||
       !p->mBoard||p->mBoard->mApp->NetIsClient()||!CanApplyNativeFusionGameplay(p->mBoard))return false;
    if(SourceSuperCherryImpact41(p,target,plantContact))return true;
    auto* context=GetNativeContext(p->mBoard);
    if(!context||(target&&(target->mBoard!=p->mBoard||!target->mNetId)))return false;
    const uint32_t uid=p->mBoard->mProjectiles.DataArrayGetID(p);
    if(!uid)return false;
    NativeSuperCherryStart start;
    start.birthAge=p->mProjectileAge;
    // A plant collision may select no remaining cover. This still retains the
    // source HitPlant offset; zombie contact uses the unshifted BombCherry.
    start.plantContact=plantContact;
    if(target){start.targetGeneration=p->mBoard->mPlants.DataArrayGetID(target);start.targetId=target->mNetId;}
    context->superCherryStarts.try_emplace(uid,start);
    GetNativeProjectileData(p)->hitLatched=true;
    p->mVelX=p->mVelY=p->mVelZ=0;
    LawnNet::NetTrace("Fusion SuperCherry Start queued projectile=%u target=%u generation=%u age=%d tick=%d",
        p->mNetId,start.targetId,start.targetGeneration,start.birthAge,p->mBoard->mMainCounter);
    return true;
}

bool UpdateNativeSuperCherryStart(Projectile* p)
{
    auto* context=GetNativeContext(p?p->mBoard:nullptr);
    if(!context||!p||p->mDead||p->mNetGhost||p->mBoard->mApp->NetIsClient())return false;
    const uint32_t uid=p->mBoard->mProjectiles.DataArrayGetID(p);
    const auto found=context->superCherryStarts.find(uid);
    if(found==context->superCherryStarts.end())return false;
    const auto start=found->second;
    if(p->mProjectileAge<=start.birthAge)return true;
    context->superCherryStarts.erase(found); // Consume before damage can recurse.
    auto* target=start.targetGeneration?p->mBoard->mPlants.DataArrayTryToGet(start.targetGeneration):nullptr;
    if(target&&target->mNetId!=start.targetId)target=nullptr;
    ApplyNativeSuperCherryProjectileImpact(p,target,start.plantContact);
    return true;
}

namespace {
void BlackJackbox233Curse41(Plant*p){SetNativeSourcePlantCurse41(p,10.f,false);}
bool BlackJackbox233Impact41(Projectile*p,int row,bool apply=true)
{
 const auto*d=GetNativeProjectileData(p);if(!d||d->kind!=233||!d->sourceRevision41)return false;
 auto*b=p->mBoard;auto*app=p->mApp;const auto*c=GetNativeContext(b);if(!c||d->hitLatched||p->mDead)return true;
 const auto uid=b->mProjectiles.DataArrayGetID(p);const auto id=p->mNetId;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=c->epoch;
 NativeJackbox300Explosion e;e.ownerId=id;e.ownerToken=uid;e.sourceKind=253;e.row=row;e.controlled=!d->isZombieBullet;e.renderOrder=p->mRenderOrder;e.centerX=e.shadowX=p->mPosX+20;e.centerY=e.shadowY=p->mPosY+p->mPosZ+20;
 e.capturedZombieDamage41=e.capturedPlantDamage41=d->damage;e.plantAfter41=BlackJackbox233Curse41;
 if(!CanEmitNativeSourceZombieExplosion343(b,e,nullptr,21))return apply;if(!apply)return true;GetNativeProjectileData(p)->hitLatched=true;
 if(!EmitNativeSourceZombieExplosion343(b,e,21))return true;
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
 p=b->mProjectiles.DataArrayTryToGet(uid);if(p&&!p->mDead&&p->mNetId==id)p->Die();return true;
}
}
bool ApplyNativeSourceBasketballPlantHit41(Projectile*p,Plant*target){return SourceBasketballPlantImpact41(p,target);}
bool ApplyNativeSourceBlackJackbox233PlantHit41(Projectile*p,Plant*target){return target&&BlackJackbox233Impact41(p,target->mRow);}
bool CanInvokeNativeSourceBlackJackbox233Land41(const Projectile*source)
{auto*p=const_cast<Projectile*>(source);const auto*d=GetNativeProjectileData(p);return p&&d&&d->sourceRevision41&&d->kind==233&&!d->hitLatched&&!p->mDead&&!p->mNetGhost&&p->mApp&&!p->mApp->NetIsClient()&&p->mApp->mBoard==p->mBoard&&NativeSourceDamage41WorldSupported(p->mBoard)&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType)&&BlackJackbox233Impact41(p,p->mRow,false);}
bool ApplyNativeSourceBlackJackbox233Hit41(Projectile*p,int actualRow){return BlackJackbox233Impact41(p,actualRow);}
Projectile* CreateNativeSourceBlackJackbox233(Zombie*z,float x,float y)
{
 const auto*d=GetNativeSourceZombieData(z);if(!z||!d||d->kind!=253||!FusionUsesSource41Zombie(253)||z->mDead||!NativeSourceDamage41WorldSupported(z->mBoard))return nullptr;
 auto*b=z->mBoard;const int attack=GetNativeSourceZombieBiteDamage(z,50);if(attack<0||attack>INT_MAX/20)return nullptr;
 float tx=float(b->GetCellCenterX(z->mMindControlled?b->GetColumnCount()-1:0,z->mRow)),ty=float(b->GetPosYBasedOnRow(tx,z->mRow)+79);
 if(!z->mMindControlled){Plant*q=nullptr;while(b->IteratePlants(q)){const auto*pd=GetNativePlantData(q);uint32_t tags=0;if(q->mDead||!q->mIsOnBoard||q->mRow!=z->mRow||!pd||!TryGetNativeSourcePlantTags41(q,tags)||(tags&(Source41Generated::Tag41_flyingPlant|Source41Generated::Tag41_potPlant)))continue;
   if(!GetNativeBasePlantGroundAnchor(q,tx,ty))return nullptr;ty-=.75f*float(GetNativeFusionPixelsY(b));break;}}
 const float gravity=14.715f*float(GetNativeFusionPixelsY(b))*.0001f;
 return SpawnNativeSourcePlanarProjectile(b,233,z->mRow,attack*20,x,y,(tx-x)/150.f,(ty-y)/150.f-gravity*75.f,gravity,!z->mMindControlled,true);
}

bool IsNativeSourcePlanarProjectile(const Projectile* p)
{
    const auto* d=GetNativeProjectileData(p);
    return IsNativeSnowBall363(p)||(d&&(d->kind==58||d->kind==59||(d->sourceRevision41&&d->kind==233)||FusionCatapultCherry343MetadataValid(d->kind,NativeProjectileValidationDamage369(*d),d->specialType,d->isZombieBullet,p->mProjectileType,p->mMotionType))&&d->specialType==13);
}
Projectile* SpawnNativeSourcePlanarProjectile(Board* b,uint16_t kind,int row,int damage,
    float x,float y,float vx,float vy,float gravity,bool hostile,bool source41)
{
    if(!CanApplyNativeFusionGameplay(b)||b->mApp->NetIsClient()||row<0||row>=GetNativeFusionRowCount(b)||
        (kind!=58&&kind!=59&&kind!=3&&kind!=233)||(kind==233&&!source41)||damage<=0||(kind==3&&(damage!=60||!hostile))||(kind==58&&!hostile)||(kind==59&&hostile)||
        !std::isfinite(x)||!std::isfinite(y)||!std::isfinite(vx)||!std::isfinite(vy)||
        !std::isfinite(gravity)||gravity<=0||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return nullptr;
    if(source41&&!NativeSourceDamage41WorldSupported(b))return nullptr;
    const uint16_t visuals[]={kind};std::string error;
    if(!EnsureNativeVisuals(b,{},visuals,&error))return nullptr;
    const auto type=kind==58?PROJECTILE_BASKETBALL:kind==3||kind==233?PROJECTILE_PEA:PROJECTILE_MELON;
    auto* p=b->AddProjectile(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,type);
    if(!p)return nullptr;
    NativeProjectileData data;data.kind=kind;data.damage=damage;data.specialType=13;data.isZombieBullet=hostile;
    p->mMotionType=MOTION_LOBBED;
    // Actual source NPC emitter has NoPlant reportType; never manufacture a
    // parent plant identity. The physical legacy representative remains13.
    if(source41&&!PrepareNativeProjectileSource41(data,-1,8)){p->Die();return nullptr;}
    if(kind==233)data.sourceShootByZombie41=true;
    if(!AttachNativeProjectile(b,p,data)){p->Die();return nullptr;}
    p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=0;
    p->mVelX=vx;p->mVelY=vy;p->mVelZ=0;p->mAccZ=gravity;
    p->mShadowY=float(b->GetPosYBasedOnRow(x,row)+79);
    p->mX=int(p->mPosX);p->mY=int(p->mPosY);
    p->mRotation=p->mRotationSpeed=0;
    LawnNet::NetTrace("Fusion native planar factory id=%u kind=%u row=%d damage=%d hostile=%d way=13 x=%.9g y=%.9g vx=%.9g vy=%.9g gravity=%.9g tick=%d",
        p->mNetId,kind,row,damage,hostile?1:0,x,y,vx,vy,gravity,b->mMainCounter);
    return p;
}
Projectile* TryMakeNativeHostileCatapult343(Board* b,Plant* target,int row,float x,float y,uint16_t kind,bool source41)
{
    if(kind!=3&&kind!=58)return nullptr;
    if(!b||!target||target->mBoard!=b||target->mDead||!target->mIsOnBoard||target->mRow!=row)return nullptr;
    float tx=0,ty=0;if(!target->GetShadowCenter(tx,ty))return nullptr;
    FusionHostilePlanarShot shot;
    if(!TryMakeFusionHostileBasketballShot(x,y,tx,ty,shot,GetNativeFusionPixelsY(b)))return nullptr;
    auto* p=SpawnNativeSourcePlanarProjectile(b,kind,row,60,float(shot.x),float(shot.y),
        float(shot.velocityX),float(shot.velocityY),float(shot.gravityY),true,source41);
    if(p)p->mShadowY=ty;
    return p;
}
Projectile* TryMakeNativeHostileBasketball(Board* b,Plant* target,int row,float x,float y,bool source41)
{return TryMakeNativeHostileCatapult343(b,target,row,x,y,58,source41);}
bool UpdateNativeSourcePlanarProjectile(Projectile* p)
{
    if(UpdateNativeSnowBall363(p))return true;
    if(!IsNativeSourcePlanarProjectile(p))return false;
    auto* b=p->mBoard;
    if(p->mDead||p->mNetGhost||!b||!b->mApp||b->mApp->NetIsClient()||!CanApplyNativeFusionGameplay(b))return true;
    if(UpdateNativeSuperCherryStart(p))return true;
    AdvanceNativeUmbrellaProjectiles(p);
    if(p->mDead)return true;
    const auto*physical=GetNativeProjectileData(p);const bool paperPhysics=physical&&physical->sourceRevision41&&physical->kind==3&&physical->sourceShootByZombie41&&physical->sourceMovingWay41==8;
    if(paperPhysics&&(b->mMainCounter&1))return true;
    FusionHostilePlanarShot shot{p->mPosX+20.,p->mPosY+20.,p->mVelX,p->mVelY,p->mAccZ};
    if(paperPhysics){shot.velocityY+=2*shot.gravityY;shot.x+=2*shot.velocityX;shot.y+=2*shot.velocityY;if(!FusionHostilePlanarShotValid(shot)){p->Die();return true;}}
    else if(!AdvanceFusionHostilePlanarShot(shot)){p->Die();return true;}
    p->mPosX=float(shot.x-20);p->mPosY=float(shot.y-20);p->mVelX=float(shot.velocityX);p->mVelY=float(shot.velocityY);
    p->mX=int(p->mPosX);p->mY=int(p->mPosY);
    auto* data=GetNativeProjectileData(p);
    FusionRecipientRect rect;
    if(!TryMakeFusionHostileProjectileRect(data->kind,shot.x,shot.y,GetNativeFusionPixelsY(b),rect)){p->Die();return true;}
    if(!data->hitLatched)
    {
        if(data->isZombieBullet)
        {
            Plant* plant=nullptr;
            while(b->mPlants.IterateNext(plant))
            {
                const auto* target=GetNativePlantData(plant);
                if(plant->mDead||!plant->mIsOnBoard||plant->mPlantHealth<=0||plant->mRow!=p->mRow||
                    !target||target->kind==254||!NativeSourcePlantColliderEnabled(plant)||!Touches(rect,plant->GetPlantRect()))continue;
                if(TryInterceptNativeUmbrella(p,plant))return true;
                if(GetNativeProjectileData(p)->kind==233)return BlackJackbox233Impact41(p,plant->mRow);
                if(SourceBasketballPlantImpact41(p,plant))return true;
                data=GetNativeProjectileData(p);
                if(data->kind==3)
                {
                    if(TryReflectNativeSuperCherryProjectile(p,plant))return true;
                    QueueNativeSuperCherryStart(p,SelectNativeSuperCherryPlantTarget(p,plant),true);
                    return true;
                }
                data->hitLatched=true;
                const int damage=data->damage;
                ApplyNativeSourcePlantDamage(plant,damage,0);
                LawnNet::NetTrace("Fusion native hostile plant hit projectile=%u plant=%u damage=%d tick=%d",p->mNetId,plant->mNetId,damage,b->mMainCounter);
                p->Die();return true;
            }
            if(data->kind==3||data->kind==233)
            {
                Zombie* z=nullptr;
                while(b->mZombies.IterateNext(z))
                {
                    const int status=GetNativeFusionZombieStatus(z);NativeZombie313Semantics target;
                    if(z->mDead||!z->mMindControlled||z->mRow!=p->mRow||GetNativeFusionZombieHealth(z)<=0||
                       !FusionDayZombie273ProjectileCanHit(status)||NativeWater268ZombieCaptured(z)||
                       (GetNativeZombie313Semantics(z,target)&&!target.colliderEnabled)||!Touches(rect,z->GetZombieRect()))continue;
                    if(data->kind==233)return BlackJackbox233Impact41(p,z->mRow);
                    QueueNativeSuperCherryStart(p,nullptr,false);
                    return true;
                }
            }
        }
        else
        {
            if(data->kind==233){Zombie*z=nullptr;while(b->IterateZombies(z)){NativeZombie313Semantics target;const int status=GetNativeFusionZombieStatus(z);if(z->mDead||z->mMindControlled||z->mRow!=p->mRow||GetNativeFusionZombieHealth(z)<=0||!FusionDayZombie273ProjectileCanHit(status)||NativeWater268ZombieCaptured(z)||(GetNativeZombie313Semantics(z,target)&&!target.colliderEnabled)||!Touches(rect,z->GetZombieRect()))continue;return BlackJackbox233Impact41(p,z->mRow);}}
            Zombie* zombie=nullptr;
            while(b->mZombies.IterateNext(zombie))
                if(!zombie->mDead&&!zombie->mMindControlled&&zombie->mBodyHealth>0&&zombie->mRow==p->mRow&&
                    Touches(rect,zombie->GetZombieRect())&&data->kind!=233&&ApplyNativeUmbrellaProjectileImpact(p,zombie))return true;
        }
    }
    // The source tests the moving root against LandY+.5 only while falling.
    if(shot.velocityY>0&&shot.y>p->mShadowY-.5*GetNativeFusionPixelsY(b))
    {
        if(data->kind==233)return BlackJackbox233Impact41(p,p->mRow);
        if(data->kind==3){QueueNativeSuperCherryStart(p,nullptr,false);return true;}
        if(data->kind==59)ApplyNativeUmbrellaProjectileImpact(p,nullptr);
        if(!p->mDead)p->Die();
    }
    return true;
}
}
