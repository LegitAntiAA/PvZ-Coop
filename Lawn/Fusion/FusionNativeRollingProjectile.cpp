#include "FusionAnimation.h"
#include "FusionSourceMine41Geometry.generated.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeEffects269.h"
#include "FusionSourceChomper41Rules.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeZombies.h"
#include "FusionShulk268Rules.h"
#include "FusionSource41ArmorFacts.h"
#include "../Net/NetPresentation.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "FusionNativeProjectileBuff369.h"
#include "FusionNativeRollingProjectile.h"
#include "FusionRollingProjectileRules.h"
#include "FusionNative.h"
#include "FusionShooterTiming.h"
#include "FusionNativeVisual.h"
#include "FusionNativeWater268.h"
#include "FusionNativeProjectileMetadata.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/TodParticle.h"
#include <algorithm>
#include <cmath>
#include <vector>

namespace LawnFusion
{
namespace
{
bool Host(Projectile* projectile)
{
    return projectile && projectile->mApp && !projectile->mApp->NetIsClient() &&
        !projectile->mNetGhost && !projectile->mDead && IsNativeRollingProjectile(projectile);
}
bool Overlaps(const Sexy::Rect& a, const Sexy::Rect& b)
{
    return a.mX <= b.mX + b.mWidth && a.mX + a.mWidth >= b.mX &&
        a.mY <= b.mY + b.mHeight && a.mY + a.mHeight >= b.mY;
}
bool SourceNut41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&(d->kind==2||d->kind==232);}
bool SourceChomperBlock41(const Projectile* p)
{const auto* d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&((d->kind==4&&(d->sourceFromType41==1011||d->sourceFromType41==1452))||(d->kind>=4&&d->kind<=6&&d->sourceFromType41==1013))&&d->sourceMovingWay41==10&&FusionUsesSource41Plant(uint16_t(d->sourceFromType41));}
bool SourceChomperBlockTouches41(const Projectile* p,Zombie* z)
{
 FusionAnimationBoxCollider303 box;std::array<MiasmaPoint41,4> shot;std::array<MiasmaPoint41,8> points;uint8_t count=0;bool enabled=false;
 if(!GetNativeSourceProjectileBox41(p,box)||!QueryNativeMiasmaRootCollider41(z,points,count,enabled)||!enabled)return false;
 for(unsigned i=0;i<4;++i)shot[i]={float(p->mPosX+20+box.corners[i][0]*kFusionBasePixelsX),float(p->mPosY+p->mPosZ+20-box.corners[i][1]*GetNativeFusionPixelsY(p->mBoard))};
 return SourceMine41PolygonsTouch({shot.data(),4},{points.data(),count});
}
bool Expired(Projectile* projectile)
{
    float x = 0, y = 0;
    if (!GetNativeRollingProjectileCenter(projectile, x, y)) return true;
    Board* board = projectile->mBoard;
    const double sourceX = (x - board->GetCellCenterX(0,0)) / kFusionRollingPixelsX - 4.8;
    if(GetNativeProjectileData(projectile)->kind==6||SourceNut41(projectile))
    {
        const double py=GetNativeFusionPixelsY(board),pitch=GetNativeFusionRowCount(board)==6?85.:100.;
        const double sourceY=2.3-(y-(board->GridToPixelY(0,0)+50))/py;
        return projectile->mProjectileAge>2000||sourceX< -12||sourceX>1.35*(board->GetColumnCount()-1)-4.8+3.85||
            sourceY<2.3-pitch/py*(GetNativeFusionRowCount(board)-1)-.6||sourceY>6.5;
    }
    const double sourceY = 2.3 - (y - (board->GridToPixelY(0,0) + 50)) / kFusionRollingPixelsY;
    return FusionRollingProjectileExpired(sourceX, sourceY, projectile->mProjectileAge, -10,
        1.35 * (board->GetColumnCount() - 1) - 4.8 + 1.85, 2.3 - 1.67 * (kNativeFusionRows - 1) - .6, 6.5);
}
}

bool IsNativeRollingProjectile(const Projectile* projectile)
{
    const auto* data = GetNativeProjectileData(projectile);
    if(SourceChomperBlock41(projectile)||SourceNut41(projectile))return NativeProjectileMetadataValid(*data,projectile->mProjectileType,projectile->mMotionType);
    return data && !data->sunOnHit && projectile->mProjectileType == PROJECTILE_PEA &&
        ((data->kind==2&&NativeProjectileValidationDamage369(*data)==20&&!data->specialType)||
        ((data->kind==4||data->kind==5||data->kind==6)&&NativeProjectileValidationDamage369(*data)==80&&data->specialType==1));
}

bool NativeRollingProjectileCanHit(const Projectile* projectile, Zombie* zombie)
{
    if(SourceNut41(projectile)){
        const auto*d=GetNativeSourceZombieData(zombie);if(!zombie||!d||zombie->mDead||zombie->mNetGhost||zombie->mBoard!=projectile->mBoard||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||
            !FusionRollingProjectileCanHit(GetNativeFusionZombieStatus(zombie),zombie->mRow==projectile->mRow,zombie->mMindControlled,false,GetNativeFusionZombieHealth(zombie)))return false;
        float x=0,y=0;FusionRollingRect box;if(!GetNativeRollingProjectileCenter(projectile,x,y)||!TryMakeFusionRollingRect(2,x,y,box))return false;
        const double ratio=GetNativeFusionPixelsY(projectile->mBoard)/kFusionRollingPixelsY;box.y=y+(box.y-y)*ratio;box.height*=ratio;
        std::array<MiasmaPoint41,8> points;uint8_t count=0;bool active=false,touch=false;
        return QueryNativeMiasmaRootCollider41(zombie,points,count,active)&&active&&FusionShulkBoxPolygon41(box.x,box.y,box.x+box.width,box.y+box.height,{points.data(),count},touch)&&touch;
    }
    if(SourceChomperBlock41(projectile))
    {
        const auto* d=GetNativeSourceZombieData(zombie);
        return zombie&&d&&!zombie->mDead&&!zombie->mNetGhost&&zombie->mBoard==projectile->mBoard&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&
            SourceChomperBlock41Target(GetNativeFusionZombieStatus(zombie),zombie->mRow==projectile->mRow,zombie->mMindControlled,GetNativeFusionZombieHealth(zombie))&&SourceChomperBlockTouches41(projectile,zombie);
    }
    return IsNativeRollingProjectile(projectile) && zombie && zombie->mBoard == projectile->mBoard &&
        !zombie->mDead && !zombie->IsDeadOrDying() && !NativeWater268ZombieCaptured(zombie) &&
        IsNativeFusionGroundZombie(zombie) && FusionRollingProjectileCanHit(GetNativeFusionZombieStatus(zombie),
            zombie->mRow == projectile->mRow, zombie->mMindControlled, zombie->IsFlying(),
            GetNativeFusionZombieHealth(zombie));
}

bool InitializeNativeChomperBlockMotion(Plant* plant,Projectile* projectile,float centerY)
{
    float x=0,ground=0;
    if(!plant||!projectile||projectile->mBoard!=plant->mBoard||!IsNativeRollingProjectile(projectile)||
       !std::isfinite(centerY)||!plant->GetShadowCenter(x,ground))return false;
    const double py=GetNativeFusionPixelsY(plant->mBoard);
    const float landedY=float(ground-.1*py);
    projectile->mPosY=landedY-20;
    projectile->mPosZ=(std::min)(0.0f,centerY-landedY);
    projectile->mVelX=kFusionRollingPixelsPerTick;
    projectile->mVelY=0;
    projectile->mVelZ=projectile->mPosZ<0?float(9.8*.02*py*.01):0;
    projectile->mAccZ=float(9.8*py*.01*.01);
    projectile->mShadowY=float(ground+.1*py);
    projectile->mRotation=projectile->mRotationSpeed=0;
    projectile->mX=int(projectile->mPosX);projectile->mY=int(projectile->mPosY+projectile->mPosZ);
    return true;
}

bool LaunchNativeChomperBlock(Plant* plant,uint16_t kind)
{
    const auto* source=GetNativePlantData(plant);
    if(!source||source->kind!=1011||(kind!=4&&kind!=5)||!plant->mApp||plant->mApp->NetIsClient()||plant->mNetGhost||plant->mDead)return false;
    auto* b=plant->mBoard;
    if(b->mProjectiles.mSize>=b->mProjectiles.mMaxSize||!EnsureNativeProjectileVisuals(b,kind))return false;
    const bool source41=FusionUsesSource41Plant(1011)&&SourceChomper41SimpleKind(1011);
    if(source41&&kind!=4)return false;
    float x=0,y=0;
    if(source41){if(!GetNativeSourcePlantNodePoint(plant,"Shoot",x,y))return false;}
    else {if(!plant->GetShadowCenter(x,y))return false;x+=float(.7722*kFusionRollingPixelsX);y-=float(.54*kFusionRollingPixelsY);}
    auto* p=b->AddProjectile(int(x-20),int(y-20),plant->mRenderOrder-1,plant->mRow,PROJECTILE_PEA);
    if(!p)return false;
    NativeProjectileData d;d.kind=kind;d.damage=80;d.specialType=1;
    if(source41&&!PrepareNativeProjectileSource41(d,1011,10)){p->Die();return false;}
    p->mMotionType=MOTION_STRAIGHT;
    if(!AttachNativeTravelProjectile369(plant,p,d)){p->Die();return false;}
    p->mPosX=x-20;
    if(!InitializeNativeChomperBlockMotion(plant,p,y)){p->Die();return false;}
    LawnNet::NetTrace("Fusion native PeaChomper fire plant=%u projectile=%u payload=%u damage=80 way=1 tick=%d",plant->mNetId,p->mNetId,kind,b->mMainCounter);
    return true;
}

void CreateNativeRollingProjectile(Plant* plant, Projectile* projectile)
{
    const auto* data = GetNativePlantData(plant);
    const auto* profile = data ? FindFusionShooterTimingProfile(data->kind) : nullptr;
    if (!profile || profile->projectileKind != 2 || !plant->mApp || plant->mApp->NetIsClient() || plant->mNetGhost ||
        !projectile || projectile->mNetGhost || projectile->mBoard != plant->mBoard) return;
    float x = 0, ground = 0;
    NativeProjectileData bullet; bullet.kind = 2;
    if(FusionUsesSource41Plant(data->kind)){
        if(!GetNativeSourceAttackDamage41(plant,bullet.damage)||!PrepareNativeProjectileSource41(bullet,data->kind,1)||!MarkNativeSourceCapturedAttack41(bullet,plant)){projectile->Die();return;}
    }
    if (!plant->GetShadowCenter(x, ground) || !AttachNativeTravelProjectile369(plant,projectile,bullet))
    { projectile->Die(); return; }
    const float centerX = static_cast<float>(x + .785 * kFusionRollingPixelsX);
    const float landedY = static_cast<float>(ground - .1 * kFusionRollingPixelsY);
    projectile->mPosX = centerX - 20;
    projectile->mPosY = landedY - 20;
    projectile->mPosZ = static_cast<float>(-(.69888 - .1) * kFusionRollingPixelsY);
    projectile->mVelX = kFusionRollingPixelsPerTick;
    projectile->mVelY = 0;
    projectile->mVelZ = kFusionRollingStartVelocity;
    projectile->mAccZ = kFusionRollingGravityPerTick;
    projectile->mShadowY = static_cast<float>(ground + .1 * kFusionRollingPixelsY);
    projectile->mRotation = projectile->mRotationSpeed = 0;
    projectile->mMotionType = MOTION_STRAIGHT;
    projectile->mX = static_cast<int>(projectile->mPosX);
    projectile->mY = static_cast<int>(projectile->mPosY + projectile->mPosZ);
    LawnNet::NetTrace("Fusion native rolling create plant=%u id=%u kind=2 damage=20 vx=%.9g vyStart=%.9g acc=%.9g z=%.9g",
        plant->mNetId, projectile->mNetId, projectile->mVelX, projectile->mVelZ, projectile->mAccZ, projectile->mPosZ);
}

bool GetNativeRollingProjectileCenter(const Projectile* projectile, float& x, float& y)
{
    if (!IsNativeRollingProjectile(projectile)) return false;
    const float px = projectile->mPosX + 20, py = projectile->mPosY + projectile->mPosZ + 20;
    if (!std::isfinite(px) || !std::isfinite(py)) return false;
    x = px; y = py;
    return true;
}

bool GetNativeRollingProjectileRect(const Projectile* projectile, Sexy::Rect& rect)
{
    if (!IsNativeRollingProjectile(projectile)) return false;
    float x = 0, y = 0;
    FusionRollingRect bounds;
    if (!GetNativeRollingProjectileCenter(projectile, x, y) || !TryMakeFusionRollingRect(GetNativeProjectileData(projectile)->kind==232?2:GetNativeProjectileData(projectile)->kind,x, y, bounds))
    { rect = Sexy::Rect(0,0,0,0); return true; }
    if(GetNativeProjectileData(projectile)->kind==6||SourceNut41(projectile))
    {const double ratio=GetNativeFusionPixelsY(projectile->mBoard)/kFusionRollingPixelsY;bounds.y=y+(bounds.y-y)*ratio;bounds.height*=ratio;}
    const int left = static_cast<int>(std::floor(bounds.x)), top = static_cast<int>(std::floor(bounds.y));
    rect = Sexy::Rect(left, top, static_cast<int>(std::ceil(bounds.x + bounds.width)) - left,
        static_cast<int>(std::ceil(bounds.y + bounds.height)) - top);
    return true;
}

bool UpdateNativeRollingProjectileMotion(Projectile* projectile)
{
    if (!IsNativeRollingProjectile(projectile)) return false;
    if (Host(projectile) && !AdvanceFusionRollingMotion(
        {projectile->mVelX, projectile->mAccZ, (GetNativeProjectileData(projectile)->kind==2||GetNativeProjectileData(projectile)->kind==232)?kFusionRollingRadiansPerTick:0.0f},
        projectile->mPosX, projectile->mPosZ, projectile->mVelZ, projectile->mRotation)) projectile->Die();
    return true;
}

bool HandleNativeRollingProjectileCollision(Projectile* projectile)
{
    if (!IsNativeRollingProjectile(projectile)) return false;
    if (!Host(projectile)) return true;
    if (Expired(projectile)) { projectile->Die(); return true; }
    Sexy::Rect rect;
    if (!GetNativeRollingProjectileRect(projectile, rect)) return true;
    // Visit every overlapping actor, not just FindCollisionTarget's first one.
    std::vector<ZombieID> targets;
    Zombie* zombie = nullptr;
    while (projectile->mBoard->IterateZombies(zombie))
        if (NativeRollingProjectileCanHit(projectile, zombie) && (SourceChomperBlock41(projectile)||SourceNut41(projectile)||Overlaps(rect, zombie->GetZombieRect())))
            targets.push_back(projectile->mBoard->ZombieGetID(zombie));
    for (ZombieID id : targets)
        if (auto* target = projectile->mBoard->ZombieTryToGet(id)) {projectile->DoImpact(target);if(projectile->mDead)break;}
    return true;
}

bool ApplyNativeRollingProjectileImpact(Projectile* projectile, Zombie* zombie)
{
    if (!IsNativeRollingProjectile(projectile)) return false;
    if (!Host(projectile) || !NativeRollingProjectileCanHit(projectile, zombie)) return true;
    if(SourceChomperBlock41(projectile)||SourceNut41(projectile))
    {
        const bool nut=SourceNut41(projectile);const auto shot=*GetNativeProjectileData(projectile);const bool knock=SourceChomperBlock41(projectile)&&(shot.kind==5||shot.kind==6);
        if(!CanApplyNativeSourceProjectileDamage41(projectile,zombie,0,shot.damage,shot.sourceFromType41,false))return true;
        auto* app=projectile->mApp;auto* board=projectile->mBoard;const auto serial=GetNativeContextLifetimeSerial41(board);const auto epoch=GetNativeContext(board)->epoch;
        const uint32_t pid=board->mProjectiles.DataArrayGetID(projectile),zid=board->mZombies.DataArrayGetID(zombie);
        float x=0,y=0;if(!GetNativeRollingProjectileCenter(projectile,x,y))return true;const int order=projectile->mRenderOrder;
        if(!RememberFusionRollingHit(GetNativeContext(board)->rollingHits,pid,zid))return true;
        FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan sound;const auto* zd=GetNativeSourceZombieData(zombie);
        bool material=zd&&QueryNativeSource41ArmorFacts(zombie,facts)&&TryPlanGarlic177ImpactSound41(zd->kind,facts,sound);
        // Existing native sound remains available for older admitted native NPCs;
        // a picture/material certificate cannot suppress the gameplay hit.
        if(!material)projectile->PlayImpactSound(zombie);
        (void)ApplyNativeSourceProjectileDamage41(projectile,zombie,0,shot.damage,shot.sourceFromType41,false);
        if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||!GetNativeContext(board)||GetNativeContext(board)->epoch!=epoch)return true;
        if(auto* target=board->mZombies.DataArrayTryToGet(zid))
            if(const auto* current=GetNativeSourceZombieData(target);current&&QueryNativeSource41ArmorFacts(target,facts)){material=TryPlanGarlic177ImpactSound41(current->kind,facts,sound);if(knock)ApplyNativeSourceCaltropKnockBack41(target,.25f);}
        if(!nut)SpawnNativeSourceEffect269(board,12,x,y,order+1,true);else {app->AddTodParticle(x,y,order+1,PARTICLE_PEA_SPLAT);LawnNet::NetBroadcastParticle(app,x,y,order+1,PARTICLE_PEA_SPLAT);}
        if(material)for(uint8_t i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(app,static_cast<uint16_t>(sound.first[i]+Sexy::Rand(sound.count[i])),.5f,1.f);
        if(nut)if(auto*p=board->mProjectiles.DataArrayTryToGet(pid);p&&!p->mDead)
            if(FusionProjectileHitCount(GetNativeContext(board)->rollingHits,pid)>=size_t(shot.sourcePierceMaxHits41))p->Die();
        return true; // Actual source Nut/232 callback is Type0 + PS7 + material sound, no Warm.
    }
    auto* context = GetNativeContext(projectile->mBoard);
    const uint32_t projectileId = projectile->mBoard->mProjectiles.DataArrayGetID(projectile);
    const uint32_t zombieId = static_cast<uint32_t>(projectile->mBoard->ZombieGetID(zombie));
    if (!context || !RememberFusionRollingHit(context->rollingHits, projectileId, zombieId)) return true;
    const int damage=GetNativeProjectileData(projectile)->damage;
    projectile->PlayImpactSound(zombie);
    zombie->TakeDamage(damage, 0U);
    float x = 0, y = 0;
    if (GetNativeRollingProjectileCenter(projectile, x, y))
        projectile->mApp->AddTodParticle(x, y, projectile->mRenderOrder + 1, PARTICLE_PEA_SPLAT);
    LawnNet::NetTrace("Fusion native rolling hit id=%u target=%u generation=%u damage=%d visited=%zu deadProjectile=%d",
        projectile->mNetId, zombie->mNetId, zombieId, damage, context->rollingHits[projectileId].size(), projectile->mDead);
    return true; // Source NutBullet never retires on a successful hit.
}

void RetireNativeRollingProjectile(Projectile* projectile)
{
    if (!Host(projectile)) return;
    if (auto* context = GetNativeContext(projectile->mBoard))
        context->rollingHits.erase(projectile->mBoard->mProjectiles.DataArrayGetID(projectile));
}
}
