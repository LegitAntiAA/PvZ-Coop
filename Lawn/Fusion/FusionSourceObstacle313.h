#pragma once
#include "FusionSourceAirProjectile41Rules.h"
#include <cstdint>
#include <cmath>
#include "../Net/NetCommon.h"
class Board;class Projectile;class Zombie;class Plant;
namespace LawnFusion
{
enum class FusionSourceObstacle313Kind:uint8_t {DrownWeapon=1,KirovBomb=2,SuperBall=3,MachineBall=4,SpiderWeapon=5,BossBall=6,ZombieSquash=7,JackboxBomb=8,SwordQi=9,BigSnowBall228=10,FootballFlag260=11};
struct FusionSourceObstacle313View
{
    FusionSourceObstacle313Kind kind=FusionSourceObstacle313Kind::DrownWeapon;
    uint32_t instanceToken=0;
    uint16_t ownerId=0,targetPlantId=0;
    uint32_t ownerToken=0,targetPlantToken=0;
    bool landed=false,hit=false,fromHypno=false,exploded=false;
    int bigSnowBallDamage22841=0;
    int swordQiDamage41=0;float swordQiRemaining41=0;bool swordQiFree41=false;
    int jackboxPlantDamage41=0,jackboxZombieDamage41=0;
    int kirovDamage41=0,kirovPlantDamageType41=0; //0damage=legacy; new real KirovBomb captures source fields.
    bool drownSource41=false,drownFree41=false,drownCold41=false;int drownDamageAdder41=0;
    bool zombieBallPlant41=false;int32_t zombieBallDamage41=0;float zombieBallTimer41=0;bool zombieBallStartPending41=false;
    bool spiderSubmarine311=false;
    uint8_t variant=0;uint16_t hitCount=0;
    bool drownLongFlash=false; // Big Drown:5s warning vs .3s bullet flash, origin below.
    uint32_t lastHitAge=0; // Actual raw-age flash origin; no independent timer.
    int32_t ageTicks=0; // Snapshot mirror of actual Projectile.mProjectileAge.
    float velocityX=0,velocityY=0,velocityZ=0,accelerationZ=0;
    uint8_t squashPhase=0,squashColumn=0;uint32_t squashPhaseAge=0;bool squashFire=false;
    bool squashGourmet41=false; // Captured parent kind133; survives real parent retirement.
    LawnNet::NetZombieAnimState clock; // Genuine MachineBall Animator only.
    SourceAirProjectile41State air41; // Genuine AirProjectile base: HP28/flash48/dying50, types1/5 only.
};
inline bool FusionSourceObstacle313ControllerValid(const FusionSourceObstacle313View& d)
{
    if(d.kind==FusionSourceObstacle313Kind::DrownWeapon||d.kind==FusionSourceObstacle313Kind::SpiderWeapon){if(!SourceAirProjectile41Valid(d.air41))return false;}else if(!SourceAirProjectile41Fresh(d.air41))return false;
    if(d.zombieBallPlant41){if(d.kind!=FusionSourceObstacle313Kind::MachineBall||d.variant||d.zombieBallDamage41!=40||!std::isfinite(d.zombieBallTimer41)||d.zombieBallTimer41<0||d.zombieBallTimer41>1.5f||d.ownerId||d.ownerToken||d.targetPlantId||d.targetPlantToken||d.fromHypno||d.hitCount||d.lastHitAge||d.landed||d.hit||d.exploded)return false;}
    else if(d.zombieBallDamage41||d.zombieBallTimer41||d.zombieBallStartPending41)return false;
    if(d.bigSnowBallDamage22841<0||(d.kind!=FusionSourceObstacle313Kind::BigSnowBall228&&d.bigSnowBallDamage22841))return false;
    if(d.kind==FusionSourceObstacle313Kind::SwordQi){if(d.swordQiDamage41<0||!std::isfinite(d.swordQiRemaining41)||d.swordQiRemaining41<0||d.swordQiRemaining41>3)return false;}
    else if(d.swordQiDamage41||d.swordQiRemaining41||d.swordQiFree41)return false;
    if(d.kind==FusionSourceObstacle313Kind::JackboxBomb){if(d.jackboxPlantDamage41!=500||d.jackboxZombieDamage41!=1800)return false;}else if(d.jackboxPlantDamage41||d.jackboxZombieDamage41)return false;
    if(d.kirovDamage41&&(d.kind!=FusionSourceObstacle313Kind::KirovBomb||d.variant||(d.kirovDamage41!=300&&d.kirovDamage41!=500)||(d.kirovPlantDamageType41!=0&&d.kirovPlantDamageType41!=16)))return false;
    if(!d.kirovDamage41&&d.kirovPlantDamageType41)return false;
    if(d.spiderSubmarine311&&(d.kind!=FusionSourceObstacle313Kind::SpiderWeapon||d.fromHypno))return false;
    if((d.drownSource41||d.drownDamageAdder41)&&(d.kind!=FusionSourceObstacle313Kind::DrownWeapon||d.variant>1||!d.drownSource41))return false;
    if(d.drownCold41&&(!d.drownSource41||d.kind!=FusionSourceObstacle313Kind::DrownWeapon||d.variant||d.drownFree41||d.drownDamageAdder41))return false;
    if(d.drownFree41&&(!d.drownSource41||d.variant||d.targetPlantId||d.targetPlantToken||d.drownDamageAdder41))return false;
    if(d.variant&&d.drownDamageAdder41)return false;
    if(d.drownDamageAdder41!=0&&d.drownDamageAdder41!=100&&d.drownDamageAdder41!=300)return false;
    if(d.kind!=FusionSourceObstacle313Kind::ZombieSquash&&(d.squashPhase||d.squashColumn||d.squashPhaseAge||d.squashFire||d.squashGourmet41))return false;
    if(!d.instanceToken||((d.kind==FusionSourceObstacle313Kind::SwordQi||d.kind==FusionSourceObstacle313Kind::BigSnowBall228||d.zombieBallPlant41)?(d.ownerId||d.ownerToken):(!d.ownerId||!d.ownerToken))||bool(d.targetPlantId)!=bool(d.targetPlantToken)||
       (d.drownLongFlash&&(d.kind!=FusionSourceObstacle313Kind::DrownWeapon||!(d.variant&2))))return false;
    if(d.kind==FusionSourceObstacle313Kind::FootballFlag260)return !d.targetPlantId&&!d.targetPlantToken&&!d.landed&&!d.hit&&!d.fromHypno&&!d.exploded&&
        (d.variant&3)<3&&!(d.variant&~uint8_t(7))&&!d.hitCount&&!d.lastHitAge&&!d.drownLongFlash;
    if(d.kind==FusionSourceObstacle313Kind::BigSnowBall228)return !d.targetPlantId&&!d.targetPlantToken&&!d.hit&&!d.fromHypno&&!d.exploded&&!d.variant&&!d.hitCount&&!d.lastHitAge&&!d.drownLongFlash;
    if(d.kind==FusionSourceObstacle313Kind::SwordQi)return !d.targetPlantId&&!d.targetPlantToken&&!d.landed&&!d.hit&&!d.fromHypno&&!d.exploded&&d.variant<=1&&!d.hitCount&&!d.lastHitAge&&!d.drownLongFlash;
    if(d.kind==FusionSourceObstacle313Kind::JackboxBomb)return !d.targetPlantId&&!d.targetPlantToken&&!d.landed&&!d.hit&&!d.variant&&!d.hitCount&&!d.lastHitAge&&!d.drownLongFlash;
    if(d.kind==FusionSourceObstacle313Kind::ZombieSquash)return !d.targetPlantId&&!d.targetPlantToken&&!d.fromHypno&&!d.landed&&!d.hit&&!d.exploded&&!d.hitCount&&!d.lastHitAge&&!d.drownLongFlash&&d.variant<=1&&d.squashPhase<=4&&d.squashColumn<10&&(!d.squashFire||d.variant==1)&&(!d.squashGourmet41||d.variant==0);
    if(d.kind==FusionSourceObstacle313Kind::DrownWeapon)return !d.fromHypno&&d.variant<=3&&d.hitCount<=301&&
        (!(d.variant&1)||!d.targetPlantId)&&((d.variant&2)?!d.hit:(!d.exploded&&!d.hitCount&&!d.lastHitAge&&!d.drownLongFlash));
    if(d.kind==FusionSourceObstacle313Kind::KirovBomb)return !d.targetPlantId&&!d.targetPlantToken&&!d.landed&&!d.hit&&d.variant<=1&&!d.hitCount&&!d.lastHitAge;
    if(d.kind==FusionSourceObstacle313Kind::SpiderWeapon)return !d.targetPlantId&&!d.targetPlantToken&&!d.landed&&!d.hit&&!d.variant&&!d.hitCount&&!d.lastHitAge;
    if(d.kind==FusionSourceObstacle313Kind::SuperBall)return !d.targetPlantId&&!d.targetPlantToken&&!d.landed&&!d.hit&&!d.fromHypno&&d.variant<=1&&!d.hitCount&&!d.lastHitAge;
    if(d.kind==FusionSourceObstacle313Kind::BossBall)return !d.targetPlantId&&!d.targetPlantToken&&!d.landed&&!d.hit&&!d.fromHypno&&d.variant<=1&&!d.hitCount&&!d.lastHitAge;
    if(d.kind==FusionSourceObstacle313Kind::MachineBall)return !d.targetPlantId&&!d.targetPlantToken&&!d.landed&&!d.hit&&!d.fromHypno&&d.variant<=1&&d.hitCount<=31&&(!d.hitCount?d.lastHitAge==0:true);
    return false;
}
inline bool FusionSourceObstacle313ViewValid(const FusionSourceObstacle313View& d)
{
    if(!FusionSourceObstacle313ControllerValid(d)||d.ageTicks<0||d.lastHitAge>uint32_t(d.ageTicks)||d.squashPhaseAge>uint32_t(d.ageTicks)||
       !std::isfinite(d.velocityX)||!std::isfinite(d.velocityY)||!std::isfinite(d.velocityZ)||!std::isfinite(d.accelerationZ)||
       std::abs(d.velocityX)>100000||std::abs(d.velocityY)>100000||std::abs(d.velocityZ)>100000||std::abs(d.accelerationZ)>100000)return false;const auto& c=d.clock;
    if(!std::isfinite(c.mAnimTime)||c.mAnimTime<0||c.mAnimTime>1||!std::isfinite(c.mAnimRate)||std::abs(c.mAnimRate)>10000||c.mLoopType>5||!LawnNet::NetZombieAnimStateFitsFrames(c,65535))return false;
    if(!c.mPresent&&(c.mDead||c.mFrameStart||c.mFrameCount||c.mAnimTime||c.mAnimRate||c.mLoopType||c.mLoopCount))return false;
    return (d.kind==FusionSourceObstacle313Kind::ZombieSquash||d.kind==FusionSourceObstacle313Kind::MachineBall||d.kind==FusionSourceObstacle313Kind::BossBall)?c.mPresent&&!c.mDead:!c.mPresent;
}
struct FusionSourceObstacle313Spawn
{
    FusionSourceObstacle313Kind kind=FusionSourceObstacle313Kind::DrownWeapon;
    uint16_t ownerId=0,targetPlantId=0;
    uint32_t ownerToken=0,targetPlantToken=0;
    int row=0;
    float centerX=0,centerY=0;
    float groundY=0; // New2/3/4: copied into raw Projectile.mShadowY, no second position cache.
    int renderOrder=0; // Source factory sorting: Kirov row+1, Super owner+1, Machine owner exactly.
    bool fromHypno=false;
    int bigSnowBallDamage22841=0;
    int swordQiDamage41=0;float swordQiRemaining41=0;bool swordQiFree41=false;
    float bigSnowBallVelocityX22841=0,bigSnowBallVelocityY22841=0;
    float swordQiVelocityX41=0,swordQiVelocityY41=0,swordQiRotation41=0; // Actual birth Vector3.v.xy and Instantiate rotation; raw native pose owns them after birth.
    int jackboxPlantDamage41=0,jackboxZombieDamage41=0;float jackboxVelocityX41=0,jackboxVelocityY41=0;
    int kirovDamage41=0,kirovPlantDamageType41=0;
    bool drownSource41=false,drownFree41=false,drownCold41=false;int drownDamageAdder41=0;
    bool zombieBallPlant41=false;int32_t zombieBallDamage41=0;
    bool spiderSubmarine311=false;
    uint8_t variant=0; // SuperBall0=43/1=212; Machine/BossBall0=fire/1=ice.
    uint8_t squashColumn=0;bool squashFire=false; // Genuine selected cell + prefab/cold birth input.
    bool squashGourmet41=false; // Source133 exact parent capture, independent of visual variant.
    float sourceBirthVelocityX366=0; // BossBall only: Awake(-.5/-1)*Start1.5, source units/sec.
    int growthRenderOrder366=0; // HOST birth input: source row-layer mapping after Bigger1s; raw order is canonical.
};
using CanSpawnSourceObstacle313=bool(*)(Board*,const FusionSourceObstacle313Spawn&);
using SpawnSourceObstacle313=Projectile*(*)(Board*,const FusionSourceObstacle313Spawn&);
}
