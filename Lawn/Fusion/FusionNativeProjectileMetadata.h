#include "FusionSourceSetBulletChild41Rules.h"
#include "FusionSourceSquashTail4Rules.h"
#include "FusionPlantAttack41Rules.h"
#include "FusionSourcePotReturn41Rules.h"
#include "FusionNativeProjectileBuff369.h"
#ifndef LAWN_FUSION_NATIVE_PROJECTILE_METADATA_H
#define LAWN_FUSION_NATIVE_PROJECTILE_METADATA_H
#include "FusionNative.h"
#include "FusionGeneratedKernel41Rules.h"
#include "FusionSourcePuff41Rules.h"
#include "FusionGeneratedLobber41Rules.h"
#include "FusionBatchActionRules.h"
#include "FusionFireRules.h"
#include "FusionLobberRules.h"
#include "FusionSplitShooterRules.h"
#include "FusionStraightProjectileRules.h"
#include "FusionSourceSpruce41Rules.h"
#include "FusionRecipientShooterRules.h"
#include "FusionShooterBatchRules.h"
#include "FusionFireActionBatchRules.h"
#include "FusionShooter267Rules.h"
#include "FusionWater268Rules.h"
#include "FusionCannon268Rules.h"
#include "FusionShulk268Rules.h"
#include "FusionSummon269Rules.h"
#include "FusionSummonPlants269Rules.h"
#include "FusionRemainingLeaves269Rules.h"
#include "FusionMorePlants269BackendRules.h"
#include "FusionLastPlants269Rules.h"
#include "FusionHostileProjectileRules.h"
#include "FusionSnowGun363Rules.h"
#include "FusionDayZombie273Rules.h"
#include <limits>

namespace LawnFusion
{
inline bool NativeMore269MetadataValid(const NativeProjectileData& d,ProjectileType type,ProjectileMotion motion)
{return !d.sunOnHit&&!d.effectVariant&&!d.melonEnhanced&&!d.isZombieBullet&&!d.hitLatched&&!d.umbrellaed&&!d.goldAttracted&&
 FusionMore269ProjectileMetadataValid(d.kind,NativeProjectileValidationDamage369(d),d.fireState,d.specialType,type,motion,d.lastTorchId,d.lastTorchToken);}
inline bool NativeWater268Metadata(const NativeProjectileData& d)
{return d.kind==20||d.kind==29||d.kind==32||d.kind==34||d.kind==35||d.kind==41||d.kind==42||(d.kind==37&&(d.specialType==6||d.specialType==7));}
inline bool NativeCannon268Metadata(const NativeProjectileData& d)
{return IsFusionCannon268Way14(d.kind)||FindFusionCannon268ProjectileProfile(d.kind)||d.kind==85;}
inline bool NativeNew268ProjectileExtrasClear(const NativeProjectileData& d)
{return !d.sunOnHit&&!d.fireState&&!d.lastTorchId&&!d.lastTorchToken&&!d.melonEnhanced&&!d.effectVariant;}
inline bool NativeSourceTowerFlat41Tuple(const NativeProjectileData&d)
{return d.sourceRevision41&&d.sourceFromType41==-1&&d.sourceCapturedAttack41&&
 (d.kind==3||d.kind==8||d.kind==9||d.kind==10||d.kind==50)&&(d.sourceMovingWay41==0||d.sourceMovingWay41==6)&&
 SourceCapturedAttack41Report(-1,d.kind,d.lastTorchId,d.lastTorchToken);}
inline bool NativeSourceUltimateGatling927ProjectileTuple41(const NativeProjectileData&d)
{return d.sourceRevision41&&FusionUsesSource41Plant(927)&&(d.kind==93||d.kind==0)&&d.sourceFromType41==927&&d.sourceMovingWay41==0&&!d.sourceCapturedAttack41&&!d.sourceParentId41&&!d.sourceParentToken41;}
inline bool NativeSourceHypnoCattail228Tuple41(const NativeProjectileData&d)
{return d.sourceRevision41&&d.kind==228&&(d.sourceFromType41==993||d.sourceFromType41==994)&&FusionUsesSource41Plant(uint16_t(d.sourceFromType41))&&d.sourceMovingWay41==3&&!d.sourceCapturedAttack41&&!d.sourceParentId41&&!d.sourceParentToken41;}
inline bool NativeSourceUltimateCattail958ProjectileTuple41(const NativeProjectileData&d)
{return d.sourceRevision41&&FusionUsesSource41Plant(958)&&((d.kind==180&&(d.sourceFromType41==-1||d.sourceFromType41==958))||(d.kind==20&&d.sourceFromType41==958))&&d.sourceMovingWay41==3&&!d.sourceCapturedAttack41&&!d.sourceParentId41&&!d.sourceParentToken41;}
inline bool NativeSourceIronPeaAir116Tuple41(const NativeProjectileData&d)
{return d.sourceRevision41&&d.kind==116&&d.sourceFromType41==942&&FusionUsesSource41Plant(942)&&d.sourceMovingWay41==3&&!d.sourceCapturedAttack41&&!d.sourceParentId41&&!d.sourceParentToken41;}
inline bool NativeSourceUltimateFume24Tuple41(const NativeProjectileData&d)
{return d.sourceRevision41&&d.kind==24&&d.sourceFromType41==904&&!d.sourceCapturedAttack41&&!d.sourceParentId41&&!d.sourceParentToken41&&d.sourceMovingWay41==0;}
inline bool NativeSourceHamburger243ProjectileTuple41(const NativeProjectileData&d)
{return d.sourceRevision41&&((d.sourceFromType41==243&&SourceHamburger243Payload41(d.kind))||(d.sourceFromType41==1047&&d.kind==28));} // Shared actual Bullet_squash, no actor-kind substitution.
inline ProjectileType NativeSourceHamburger243Carrier41(uint16_t kind)
{
 if(kind==9||kind==21)return PROJECTILE_PUFF;
 if(kind==15||kind==24)return PROJECTILE_SNOWPEA;
 if(SourceHamburger243FirePayload41(kind))return PROJECTILE_FIREBALL;
 if(kind==37)return PROJECTILE_SPIKE;if(kind==39)return PROJECTILE_STAR;if(kind==55)return PROJECTILE_BUTTER;
 if(kind==59||kind==86)return PROJECTILE_MELON;if(kind==60)return PROJECTILE_WINTERMELON;
 return PROJECTILE_PEA;
}
inline bool NativeSourceWaterPea343Tuple41(const NativeProjectileData&d)
{return d.sourceRevision41&&!d.sourceShootByZombie41&&d.sourceFromType41==-1&&!d.sourceParentId41&&!d.sourceParentToken41&&
 !d.sourceCapturedAttack41&&!d.sourceUnmodifiedDamage369&&!d.sourceSteelAttack370&&!d.sourceSteelFactor370&&!d.sourceSteelHits370&&
 !d.sunOnHit&&!d.fireState&&!d.lastTorchId&&!d.lastTorchToken&&!d.melonEnhanced&&!d.effectVariant&&
 (d.kind==0&&FusionUsesSource41Zombie(113)||d.kind==3&&FusionUsesSource41Zombie(214));}
inline bool NativeSourceSolarLunar41Tuple(const NativeProjectileData&d)
{return d.sourceRevision41&&((d.sourceFromType41==934&&d.kind==75)||(d.sourceFromType41==955&&d.kind==169)||(d.sourceFromType41==302&&d.kind==170))&&FusionUsesSource41Plant(uint16_t(d.sourceFromType41));}
inline bool NativeSourceCabbageCannon41Tuple(const NativeProjectileData&d)
{return d.sourceRevision41&&((d.sourceFromType41==1342&&d.kind==52)||(d.sourceFromType41==966&&d.kind==188))&&FusionUsesSource41Plant(uint16_t(d.sourceFromType41));}
inline bool NativeCabbageFume1369Copy41(const NativeProjectileData& d){const bool origin=(FusionUsesSource41Plant(1369)&&(d.sourceFromType41==-1||d.sourceFromType41==1369))||(FusionUsesSource41Plant(1417)&&SourceCabbageCaltrop1417Class41(d.kind)&&(d.sourceFromType41==-1||d.sourceFromType41==1417));return origin&&SourceSetBulletChild41Payload(d.kind)&&d.sourceRevision41&&d.sourceMovingWay41==8&&d.sourceCapturedAttack41&&!d.isZombieBullet&&!d.sourceShootByZombie41;}
inline ProjectileType NativeProjectileMetadataTypeRaw(const NativeProjectileData& data)
{
 if(data.sourceRevision41&&data.kind==247)return PROJECTILE_PEA;
 if(NativeSourceUltimateGatling927ProjectileTuple41(data))return PROJECTILE_PEA;
 if(NativeSourceHypnoCattail228Tuple41(data))return PROJECTILE_SPIKE;
 if(NativeSourceUltimateCattail958ProjectileTuple41(data))return PROJECTILE_SPIKE;
 if(NativeSourceIronPeaAir116Tuple41(data))return PROJECTILE_PEA;
 if(data.sourceRevision41&&SourceSquashDoomClass41(data.kind))return PROJECTILE_PEA;
    if(data.sourceRevision41&&SourceUltimateTorchFlat41(data.kind)&&!data.fireState&&data.lastTorchId&&data.lastTorchToken)return data.kind==27||data.kind==87||data.kind==105||data.kind==107?PROJECTILE_FIREBALL:PROJECTILE_PEA;
    if(NativeCabbageFume1369Copy41(data)&&(data.kind==166||data.kind==187))return PROJECTILE_COBBIG;
    if(NativeCabbageFume1369Copy41(data)&&
       (data.kind!=166&&data.kind!=187&&SourceSetBulletChild41Standalone41(data.kind)))return PROJECTILE_PEA;
    if(data.sourceRevision41&&SourceCactus4ProjectileOrigin41(data.sourceFromType41,data.kind))return PROJECTILE_SPIKE;
    if(data.sourceRevision41&&data.sourceShootByZombie41&&data.sourceFromType41==-1&&
       (data.kind==0||data.kind==1||data.kind==11||data.kind==15))return PROJECTILE_PEA;
    if(data.sourceRevision41&&data.kind==152)return PROJECTILE_PEA;
    if(data.sourceRevision41&&data.kind==198)return PROJECTILE_SPIKE;
    if(NativeSourceUltimateFume24Tuple41(data))return PROJECTILE_SNOWPEA;
    if(NativeSourceHamburger243ProjectileTuple41(data))return NativeSourceHamburger243Carrier41(data.kind);
    if(data.sourceRevision41&&data.kind==3&&data.sourceFromType41==903)return PROJECTILE_PEA;
    if(data.sourceRevision41&&data.sourceFromType41==312&&(data.kind==261||data.kind==262))return PROJECTILE_PEA;
    if(data.sourceRevision41&&data.kind==240&&data.sourceFromType41==309)return PROJECTILE_PEA;
    if(data.sourceRevision41&&data.kind==164)return PROJECTILE_PEA;
    if(NativeSourceTowerFlat41Tuple(data))return data.kind==50?PROJECTILE_FIREBALL:data.kind==9?PROJECTILE_PUFF:PROJECTILE_PEA;
    if(data.sourceRevision41&&data.sourceFromType41==235&&(data.kind==130||data.kind==131))return PROJECTILE_PEA;
    if(data.sourceRevision41&&data.kind==143&&data.sourceFromType41==-1)return PROJECTILE_PEA;
    if(data.sourceRevision41&&data.kind==229)return PROJECTILE_PEA;
    if(data.sourceRevision41&&SourceShooterGrowth3ProjectileOrigin41(data.sourceFromType41,data.kind))
        return data.kind==9?PROJECTILE_PUFF:data.kind==37?PROJECTILE_SPIKE:PROJECTILE_PEA;
    if(data.sourceRevision41&&data.kind==12)return PROJECTILE_PEA;
    if(data.sourceRevision41&&SourceShooterGraphLeafProjectileOrigin41(data.sourceFromType41,data.kind))return PROJECTILE_PEA;
    if(data.sourceRevision41&&(data.kind==1||data.kind==3)&&data.sourceShootByZombie41&&data.sourceFromType41==-1&&!data.sourceParentId41&&!data.sourceParentToken41)return PROJECTILE_PEA;
    if(data.sourceRevision41&&((data.kind==2&&(data.sourceMovingWay41==10||data.sourceMovingWay41==16))||(data.kind==97&&!data.fireState)||data.kind==171||data.kind==210||data.kind==208||data.kind==129||data.kind==18&&data.sourceFromType41==987))return PROJECTILE_PEA;
    if(data.sourceRevision41&&(data.kind==181||data.kind==193))return PROJECTILE_PEA;
    if(data.sourceRevision41&&SourceShooterGroup41Origin(data.sourceFromType41,data.kind)&&!data.fireState)return data.kind==9?PROJECTILE_PUFF:PROJECTILE_PEA;
    if(data.sourceRevision41&&data.kind==263)return PROJECTILE_PEA;
    if(data.sourceRevision41&&SourceDoomProjectile41Kind(data.kind))return PROJECTILE_PEA;
    if(data.sourceRevision41&&(data.kind==234||data.kind==253))return PROJECTILE_SPIKE;
    if(data.sourceRevision41&&FindGeneratedLobber41(data.kind))
    {const auto* p=FindFusionSource41LobberProjectileProfile(data.kind);return p?p->nativeType:PROJECTILE_PEA;}
    if(data.sourceRevision41)if(const auto* p=FindGeneratedKernel41(data.kind))return p->butterCarrier?PROJECTILE_BUTTER:PROJECTILE_KERNEL;
    if(const auto* p=FindFusionSource41LobberProjectileProfile(data.kind))return p->nativeType;
    if(data.sourceRevision41&&data.kind==92)return data.sourceFromType41==1170?PROJECTILE_PUFF:PROJECTILE_PEA;
    if(data.sourceRevision41&&data.kind==155)return PROJECTILE_PUFF;
    if(data.kind==91)return PROJECTILE_SPIKE;
    if(data.kind==30)return PROJECTILE_PEA;
    if(FusionStar269ProjectileClass(data.kind))return PROJECTILE_STAR;
    if(NativeWater268Metadata(data))return data.kind==34||data.kind==35||data.kind==37?PROJECTILE_SPIKE:(data.kind==41||data.kind==42)?PROJECTILE_STAR:PROJECTILE_PEA;
    if(IsFusionCannon268Way14(data.kind))return PROJECTILE_COBBIG;
    if(data.kind==85)return PROJECTILE_KERNEL;
    if(const auto* p=FindFusionCannon268ProjectileProfile(data.kind))return p->nativeType;
    if(data.kind==6||data.kind==89||data.kind==94)return PROJECTILE_PEA;
    if(data.kind==58&&data.specialType==13)return PROJECTILE_BASKETBALL;
    if(data.kind==47)return PROJECTILE_SPIKE;
    if(data.kind==87)return PROJECTILE_FIREBALL;
    const auto* straight = FindFusionStraightProjectileProfile(data.kind);
    const auto* lobber = FindFusionLobberProjectileProfile(data.kind);
    return data.kind == 37 || data.kind == 38 || data.kind == 100 || data.kind == 102 ? PROJECTILE_SPIKE :
        data.kind == 39 || data.kind == 40 || data.kind == 46 ? PROJECTILE_STAR :
        data.fireState && data.kind != 8 ? PROJECTILE_FIREBALL : straight ? straight->nativeType :
        lobber ? lobber->nativeType : data.kind == 9 || data.kind == 13 || data.kind == 14 ? PROJECTILE_PUFF : PROJECTILE_PEA;
}

inline bool NativeSourcePotWay2Shape41(const NativeProjectileData& d)
{
 // Actual source MoveWay replacement preserves class/report/damage/status.
 // specialType0 is the native normal alias after replacing a rear manager.
 return d.sourceRevision41&&d.sourceMovingWay41==2&&d.sourceCapturedAttack41&&d.specialType==0&&
  !d.isZombieBullet&&!d.sourceShootByZombie41&&d.damage>=1&&
  ((d.sourceFromType41>=0&&SourcePot41PublicShootKind(uint16_t(d.sourceFromType41)))||
   (d.sourceFromType41==-1&&d.lastTorchId&&d.lastTorchToken&&SourceCapturedAttack41Report(-1,d.kind,d.lastTorchId,d.lastTorchToken)));
}
inline ProjectileType NativeProjectileMetadataType(const NativeProjectileData&data)
{
 if(NativeSourceProjectilePhysicalMode41(data)&&data.kind==180&&FusionUsesSource41Plant(958))return PROJECTILE_SPIKE;
 if(NativeSourceProjectilePhysicalMode41(data)&&data.sourceShootByZombie41&&(data.kind==0||data.kind==1||data.kind==11||data.kind==15))return PROJECTILE_PEA;
 if(NativeSourceProjectilePhysicalMode41(data)&&SourceSetBulletChild41Payload(data.kind)){
  const auto shape=NativeSourceProjectileClass41Shape(data,-1,8);return NativeProjectileMetadataTypeRaw(shape);
 }
 return NativeProjectileMetadataTypeRaw(data);
}
inline ProjectileMotion NativeProjectileMetadataMotion(const NativeProjectileData& data)
{
 if(data.sourceRevision41&&FindSourceFreshBulletCtor41(data.kind)&&data.lastTorchId&&data.lastTorchToken&&data.sourceMovingWay41==2)return MOTION_THREEPEATER;
 if(data.sourceRevision41&&data.kind==247){switch(data.sourceMovingWay41){case 2:return MOTION_THREEPEATER;case 5:return MOTION_STAR;case 6:return MOTION_BACKWARDS;case 8:return MOTION_LOBBED;default:return MOTION_STRAIGHT;}}
 if(NativeSourceUltimateGatling927ProjectileTuple41(data))return MOTION_STRAIGHT;
 if(NativeSourceHypnoCattail228Tuple41(data))return MOTION_HOMING;
 if(NativeSourceUltimateCattail958ProjectileTuple41(data))return MOTION_HOMING;
    if(NativeSourceIronPeaAir116Tuple41(data))return MOTION_HOMING;
    if(data.sourceRevision41&&SourceSquashDoomClass41(data.kind)){switch(data.sourceMovingWay41){case 2:return MOTION_THREEPEATER;case 3:case 12:return MOTION_HOMING;case 5:case 16:return MOTION_STAR;case 6:case 7:return MOTION_BACKWARDS;case 8:case 13:case 14:return MOTION_LOBBED;default:return MOTION_STRAIGHT;}}
    if(data.sourceRevision41&&data.kind==90&&data.sourceMovingWay41==8&&(data.sourceFromType41==-1||data.sourceFromType41==961))return MOTION_LOBBED;
    if(data.sourceRevision41&&SourceUltimateTorchFlat41(data.kind)&&!(data.kind==0&&data.fireState)&&data.lastTorchId&&data.lastTorchToken){switch(data.sourceMovingWay41){case 2:return MOTION_THREEPEATER;case 3:case 12:return MOTION_HOMING;case 5:case 16:return MOTION_STAR;case 6:case 7:return MOTION_BACKWARDS;case 8:case 13:case 14:return MOTION_LOBBED;default:return MOTION_STRAIGHT;}}
    if(NativeSourceProjectilePhysicalMode41(data)){switch(data.sourceMovingWay41){case 1:return MOTION_PUFF;case 2:return MOTION_THREEPEATER;case 3:case 12:return MOTION_HOMING;case 5:case 16:return MOTION_STAR;case 6:return MOTION_BACKWARDS;case 8:case 13:case 14:return MOTION_LOBBED;default:return MOTION_STRAIGHT;}}
    if(data.sourceRevision41&&(SourceUltimateTorchStar41(data.kind)||SourceUltimateStarClass41(data.kind)||data.kind==249))return data.specialType==6?MOTION_HOMING:MOTION_STAR;
    if(data.sourceRevision41&&(data.kind==98||data.kind==99))return data.sourceMovingWay41==2?MOTION_THREEPEATER:MOTION_STRAIGHT;
    if(NativeCabbageFume1369Copy41(data))return MOTION_LOBBED;
    if(data.sourceRevision41&&SourceCactus4ProjectileOrigin41(data.sourceFromType41,data.kind))return data.sourceMovingWay41==5?MOTION_STAR:MOTION_STRAIGHT;
    if(NativeSourceHamburger243ProjectileTuple41(data)&&data.sourceMovingWay41==2)return MOTION_THREEPEATER;
    if(NativeSourceUltimateFume24Tuple41(data))return MOTION_STRAIGHT;
    if(NativeSourceHamburger243ProjectileTuple41(data))return data.kind==39&&data.sourceMovingWay41!=0?(data.sourceMovingWay41==3?MOTION_HOMING:MOTION_STAR):MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.sourceFromType41==312&&(data.kind==261||data.kind==262))return MOTION_STAR;
    if(NativeSourceWaterPea343Tuple41(data))return data.sourceMovingWay41==6&&data.kind==0?MOTION_BACKWARDS:MOTION_STRAIGHT;
    if(SourceCactusSquashSpike41(data))return MOTION_LOBBED;
    if(data.sourceRevision41&&data.kind==152)return MOTION_LOBBED;
    if(data.sourceRevision41&&data.kind==198)return MOTION_HOMING;
    if(data.sourceRevision41&&data.kind==240&&data.sourceFromType41==309)return data.sourceMovingWay41==3?MOTION_HOMING:MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.kind==3&&data.sourceFromType41==903)return data.sourceCapturedAttack41?(data.sourceMovingWay41==8?MOTION_LOBBED:data.sourceMovingWay41==5?MOTION_STAR:MOTION_STRAIGHT):data.sourceMovingWay41==6?MOTION_BACKWARDS:MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.kind==164)return MOTION_LOBBED;
    if(NativeSourceTowerFlat41Tuple(data))return data.sourceMovingWay41==6?MOTION_BACKWARDS:MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.sourceFromType41==235&&(data.kind==130||data.kind==131))return MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.kind==143&&data.sourceFromType41==-1)return MOTION_LOBBED;
    if(data.sourceRevision41&&data.kind==229)return data.sourceMovingWay41==6?MOTION_BACKWARDS:MOTION_STRAIGHT;
    if(data.sourceRevision41&&SourceShooterGrowth3ProjectileOrigin41(data.sourceFromType41,data.kind))
        return data.kind==20||data.kind==37?MOTION_HOMING:MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.sourceShootByZombie41&&data.sourceFromType41==-1&&!data.specialType&&
       (data.kind==1||data.kind==3)&&!data.sourceParentId41&&!data.sourceParentToken41){
        if(data.sourceMovingWay41==8)return MOTION_LOBBED;
        if(data.kind==1&&data.sourceMovingWay41==6)return MOTION_BACKWARDS;
        // Paper3 shares this source tuple but retains its straight native body.
        // Raw physical-axis validation below also admits the actual249 body.
    }
    if(data.sourceRevision41&&data.kind==3&&data.sourceFromType41==901)return data.sourceMovingWay41==5||data.sourceMovingWay41==16?MOTION_STAR:data.sourceMovingWay41==2?MOTION_THREEPEATER:MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.kind==7)return data.sourceMovingWay41==5?MOTION_STAR:data.sourceMovingWay41==2?MOTION_THREEPEATER:data.sourceMovingWay41==6?MOTION_BACKWARDS:MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.kind==12)return data.sourceMovingWay41==2?MOTION_THREEPEATER:MOTION_STRAIGHT;
    if(data.sourceRevision41&&SourceShooterGraphLeafProjectileOrigin41(data.sourceFromType41,data.kind))return data.sourceMovingWay41==12?MOTION_HOMING:MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.kind==210)return data.sourceMovingWay41==12?MOTION_HOMING:MOTION_STAR;
    if(data.sourceRevision41&&(data.kind==129||data.kind==208||data.kind==18&&data.sourceFromType41==987))return data.sourceMovingWay41==5?MOTION_STAR:MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.kind==97&&!data.fireState)return data.sourceMovingWay41==3?MOTION_HOMING:MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.kind==2&&data.sourceMovingWay41==16)return MOTION_STAR;
    if(data.sourceRevision41&&((data.kind==2&&data.sourceMovingWay41==10)||data.kind==171))return MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.kind==0&&(data.sourceFromType41==1435||data.sourceFromType41==1347)&&data.sourceMovingWay41==2)return MOTION_THREEPEATER;
    if(NativeSourcePotWay2Shape41(data))return MOTION_THREEPEATER;
    if(data.sourceRevision41&&data.kind==87&&(data.sourceFromType41==962||data.sourceFromType41==999||data.sourceFromType41==5000)&&data.sourceMovingWay41==2)return MOTION_THREEPEATER;
    if(data.sourceRevision41&&data.kind==204)return data.sourceMovingWay41==16?MOTION_STAR:data.sourceMovingWay41==2?MOTION_THREEPEATER:MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.kind==181)return MOTION_STAR;
    if(data.sourceRevision41&&data.kind==233)return MOTION_LOBBED;
    if(data.sourceRevision41&&(SourceSpruce41Projectile(data.kind)||(data.kind==94&&data.sourceMovingWay41==14)||(data.kind==101&&data.sourceParentId41)))return data.sourceMovingWay41==12?MOTION_HOMING:(data.sourceMovingWay41==5||data.sourceMovingWay41==14)?MOTION_STAR:MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.kind==206)return data.specialType==1?MOTION_BACKWARDS:(data.specialType==3||data.specialType==4)?MOTION_THREEPEATER:MOTION_STRAIGHT;
    if(data.sourceRevision41&&(data.kind==246||data.kind==104||data.kind==146||data.kind==243))return data.specialType==6?MOTION_HOMING:MOTION_STAR;
    if(data.sourceRevision41&&(data.kind==256||data.kind==114||(data.kind==11&&data.sourceFromType41==-1)))return data.sourceMovingWay41==6?MOTION_BACKWARDS:MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.kind==101&&data.sourceMovingWay41==6)return MOTION_BACKWARDS;
    if(data.sourceRevision41&&data.kind==92)return data.sourceFromType41==1170?MOTION_PUFF:MOTION_STRAIGHT;
    if(data.sourceRevision41&&SourceShooterGroup41Origin(data.sourceFromType41,data.kind))return data.sourceMovingWay41==5?MOTION_STAR:data.sourceMovingWay41==2?MOTION_THREEPEATER:MOTION_STRAIGHT;
    if(data.sourceRevision41&&SourceDoomProjectile41Kind(data.kind))return MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.kind==257)return MOTION_STAR;
    if(data.sourceRevision41&&data.kind==253)return MOTION_HOMING;
    if(data.sourceRevision41&&data.kind==234)return MOTION_STRAIGHT;
    if(data.sourceRevision41&&(data.kind==9||data.kind==155))return data.sourceMovingWay41==1?MOTION_PUFF:MOTION_STRAIGHT;
    if(data.sourceRevision41&&FindGeneratedLobber41(data.kind))return MOTION_LOBBED;
    if(data.sourceRevision41&&FindGeneratedKernel41(data.kind))return MOTION_LOBBED;
    if(FusionSource41LobberProjectile(data.kind))return MOTION_LOBBED;
    if(data.sourceUnmodifiedDamage369){NativeProjectileData raw;if(!NormalizeNativeTravelProjectile369(data,raw))return MOTION_STRAIGHT;return NativeProjectileMetadataMotion(raw);}
    if((data.kind==0||data.kind==1||data.kind==11||(data.kind==15&&data.sourceShootByZombie41))&&data.specialType==9)return MOTION_BACKWARDS;
    if(data.kind==3&&data.specialType==9)return MOTION_BACKWARDS;
    if(data.kind==3&&data.specialType==13)return MOTION_LOBBED;
    if(data.kind==101&&data.specialType==17)return MOTION_LOBBED;
    if(data.kind==91)return data.specialType==6?MOTION_HOMING:MOTION_STRAIGHT;
    if(data.kind==30)return data.sourceRevision41&&(data.specialType==4||data.specialType==5)?MOTION_THREEPEATER:data.specialType==2?MOTION_STAR:MOTION_STRAIGHT;
    if((data.kind==0||data.kind==10)&&data.specialType==2&&data.lastTorchId&&data.lastTorchToken)return MOTION_STAR;
    // Typed frames carry source way, while the raw native body carries its
    // physical axis. Preserve the existing Lobber representative when source
    // Butter40/way0 overlaps Hamburger's real planar Butter40/way0.
    const auto moreType=FusionMore269ProjectileType(data.kind,data.fireState);
    const auto moreMotion=FusionMore269ProjectileMotion(data.kind);
    if(NativeMore269MetadataValid(data,moreType,moreMotion)&&
       !FusionLobberProjectileMetadataValid(data.kind,data.damage,data.sunOnHit,moreType))return moreMotion;
    if(data.kind==51)return MOTION_STAR;
    if(data.sourceRevision41&&data.kind==8&&data.sourceFromType41==1348&&data.sourceMovingWay41==5)return MOTION_STAR;
    if(data.sourceRevision41&&data.kind==263)return MOTION_LOBBED;
    if(data.kind==8&&data.specialType==16&&data.effectVariant==3)return MOTION_HOMING;
    if(data.kind==37&&data.specialType==12)return MOTION_STAR;
    if(NativeWater268Metadata(data))return data.specialType==6?MOTION_HOMING:
        data.kind==41||data.kind==42||data.specialType==7?MOTION_STAR:data.specialType==255?MOTION_LOBBED:
        data.specialType==4||data.specialType==5?MOTION_THREEPEATER:MOTION_STRAIGHT;
    if(NativeCannon268Metadata(data))return data.kind==85?MOTION_STRAIGHT:MOTION_LOBBED;
    if(data.kind==6||data.kind==89)return MOTION_STRAIGHT;
    if(data.kind==94)return data.specialType==16?MOTION_HOMING:MOTION_STAR;
    if((data.kind==58||data.kind==59)&&data.specialType==13)return MOTION_LOBBED;
    if((data.kind==28||data.kind==36)&&data.specialType==255)return MOTION_LOBBED;
    if(data.kind==7&&data.specialType==2)return MOTION_STAR;
    if((data.kind==28||data.kind==36||data.kind==87||data.kind==98||data.kind==99)&&
        (data.specialType==4||data.specialType==5))return MOTION_THREEPEATER;
    if (data.kind == 4 || data.kind == 5) return MOTION_STRAIGHT;
    if (data.kind == 39 || data.kind == 40 || data.kind == 46 || ((data.kind == 100 || data.kind == 102) && data.specialType == 18) ||
        ((data.kind == 0 || data.kind == 15 || data.kind == 97) && data.specialType == 15)) return MOTION_STAR;
    if (data.kind == 92) return MOTION_PUFF;
    if (data.kind == 28 && data.specialType == 1) return MOTION_LOBBED;
    if (data.kind == 12 && (data.specialType == kFusionThreeUpper || data.specialType == kFusionThreeLower)) return MOTION_THREEPEATER;
    if ((data.kind == 0 || data.kind == 15 || data.kind == 97 || data.kind==105 || data.kind==108 || data.kind==109 || data.kind==177) &&
        (data.specialType == kFusionThreeUpper || data.specialType == kFusionThreeLower))
        return MOTION_THREEPEATER;
    if (FindFusionLobberProjectileProfile(data.kind)) return MOTION_LOBBED;
    return data.specialType == 1 ? MOTION_BACKWARDS : MOTION_STRAIGHT;
}

// Current captured fields already serialize damage; never query the parent ledger.
inline bool NativeSource1425ProjectileMetadata41(const NativeProjectileData& d,ProjectileType type,ProjectileMotion motion)
{
    if(!FusionUsesSource41Plant(1425)||!d.sourceRevision41||!NativeProjectileSource41FieldsValid(d)||
       !Source1425CapturedDamage41(d.kind,d.damage,d.fireState,d.sourceFromType41,d.lastTorchId&&d.lastTorchToken)||
       ((d.lastTorchId==0)!=(d.lastTorchToken==0))||d.sunOnHit||d.melonEnhanced||d.effectVariant||d.isZombieBullet||
       d.hitLatched||d.umbrellaed||d.goldAttracted||d.sourceUnmodifiedDamage369||d.sourceSteelAttack370||d.sourceSteelFactor370||d.sourceSteelHits370)return false;
    if(type!=NativeProjectileMetadataType(d)||(!d.lastTorchId&&d.damage<21))return false;
    if(d.specialType==0)return motion==MOTION_STRAIGHT&&d.sourceMovingWay41==0;
    return d.sourceFromType41==-1&&(d.specialType==3||d.specialType==4)&&motion==MOTION_THREEPEATER&&d.sourceMovingWay41==2;
}
inline bool NativeSourceSpruce41Metadata(const NativeProjectileData& d,ProjectileType type,ProjectileMotion motion)
{
    if(d.kind==101||d.kind==224)return false; // Owned by the actual SnowBall class contract below.
    const bool spin=d.kind==94&&d.sourceMovingWay41==14&&d.sourceFromType41==1217;
    const bool snow=(d.kind==101||d.kind==224)&&d.sourceParentId41&&d.sourceParentToken41&&FusionUsesSource41Plant(1406);
    if(!d.sourceRevision41||(!SourceSpruce41Projectile(d.kind)&&!spin&&!snow)||!NativeProjectileSource41FieldsValid(d)||
       d.damage<0||type!=PROJECTILE_PEA||!NativeNew268ProjectileExtrasClear(d)||d.hitLatched||d.umbrellaed||d.goldAttracted||d.sourceShootByZombie41||
       ((d.sourceParentId41==0)!=(d.sourceParentToken41==0)))return false;
    if(spin)return FusionUsesSource41Plant(1217)&&!d.isZombieBullet&&d.specialType==2&&motion==MOTION_STAR;
    if(snow)return d.sourceMovingWay41==5&&d.specialType==2&&motion==MOTION_STAR&&d.isZombieBullet==(d.kind==101)&&
        (d.sourceFromType41==-1||FusionFindPlant(d.sourceFromType41));
    if(d.isZombieBullet||d.sourceFromType41<0||!FusionUsesSource41Plant(uint16_t(d.sourceFromType41))||
       !SourceSpruce41OwnsPayload(uint16_t(d.sourceFromType41),d.kind))return false;
    if((d.kind==142||d.kind==151)&&(!d.sourceParentId41||!d.sourceParentToken41))return false;
    if(d.kind==142)return d.sourceMovingWay41==12&&d.specialType==16&&motion==MOTION_HOMING;
    if(d.kind==136||d.kind==138)return (d.sourceMovingWay41==0&&!d.specialType&&motion==MOTION_STRAIGHT)||
        (d.sourceMovingWay41==14&&d.specialType==2&&motion==MOTION_STAR);
    return d.sourceMovingWay41==0&&!d.specialType&&motion==MOTION_STRAIGHT;
}

// Exact Bullet_snowBall class, with actual parent refs retained for ThornsSpruce.
inline bool NativeSourceSnowBall41Metadata(const NativeProjectileData&d,ProjectileType type,ProjectileMotion motion)
{
    if(NativeCabbageFume1369Copy41(d)&&d.kind==224)return type==PROJECTILE_PEA&&motion==MOTION_LOBBED;
 if(!d.sourceRevision41||(d.kind!=101&&d.kind!=224)||!NativeProjectileSource41FieldsValid(d)||d.damage<0||type!=PROJECTILE_PEA||
  !NativeNew268ProjectileExtrasClear(d)||d.hitLatched||d.umbrellaed||d.goldAttracted||d.sourceCapturedAttack41||
  d.sourceUnmodifiedDamage369||d.sourceSteelAttack370||d.sourceSteelFactor370||d.sourceSteelHits370||
  ((d.sourceParentId41==0)!=(d.sourceParentToken41==0)))return false;
 if(!d.sourceParentId41&&d.kind==224&&!d.isZombieBullet&&!d.sourceShootByZombie41&&!d.specialType&&d.sourceMovingWay41==8&&motion==MOTION_LOBBED&&
    ((d.sourceFromType41==1409&&FusionUsesSource41Plant(1409))||(d.sourceFromType41==1369&&FusionUsesSource41Plant(1369))))return true;
 if(d.sourceParentId41){
   if(d.sourceShootByZombie41||!(FusionUsesSource41Plant(1406)||(d.sourceFromType41==1416&&FusionUsesSource41Plant(1416)))||(d.sourceFromType41!=-1&&!FusionFindPlant(d.sourceFromType41)))return false;
  return (d.sourceMovingWay41==5&&d.specialType==2&&motion==MOTION_STAR&&d.isZombieBullet==(d.kind==101))||
   (d.sourceMovingWay41==0&&!d.specialType&&motion==MOTION_STRAIGHT&&!d.isZombieBullet);
 }
  return d.kind==101&&d.sourceFromType41==-1&&!d.specialType&&(!d.sourceShootByZombie41||d.sourceMovingWay41==0||d.sourceMovingWay41==6)&&
    ((d.sourceMovingWay41==0&&motion==MOTION_STRAIGHT)||(d.sourceMovingWay41==6&&motion==MOTION_BACKWARDS)||
     (d.sourceMovingWay41==8&&motion==MOTION_LOBBED));
}

// Shared admission contract for native allocation, pure metadata and body preflight.
// The frame has no physics copy; its canonical motion is refined by the raw body.
inline bool NormalizeNativeCapturedAttack41(const NativeProjectileData& in,NativeProjectileData& out)
{
    if(!in.sourceCapturedAttack41||!NativeProjectileSource41FieldsValid(in))return false;
    auto copy=in;copy.sourceCapturedAttack41=false;int nominal=0;
    if(in.sourceFromType41==1425&&in.kind==0&&!in.fireState&&!in.lastTorchId)copy.damage=21;
    else if(SourceCapturedAttack41FireShape(in.kind,in.fireState,in.kind==0&&in.effectVariant==1,nominal))copy.damage=nominal;
    else if(const auto*p=FindFusionSource41LobberProjectileProfile(in.kind))copy.damage=p->damage;
    else if(const auto*p=FindFusionStraightProjectileProfile(in.kind))copy.damage=p->damage;
    else if(SourceStar41CoreProjectile(in.kind))copy.damage=20;
    else if(SourceCannon41Projectile(in.kind)||FindGeneratedKernel41(in.kind)||FindGeneratedLobber41(in.kind)||SourceDoomProjectile41Kind(in.kind))copy.damage=0;
    else if(in.kind==29||in.kind==115||in.kind==263||in.kind==87)copy.damage=0;
    else if(in.kind==164||in.kind==85)copy.damage=0;
    else if(in.kind==171||in.kind==129||in.kind==207||in.kind==208||in.kind==210)copy.damage=0;
    else if(in.kind==168)copy.damage=80;
    else if(in.kind==178)copy.damage=20;
    else if(in.kind==93)copy.damage=80;
    else if(in.kind==90)copy.damage=80;
    else if(in.kind==95)copy.damage=20;
    else if(in.kind==193)copy.damage=20;
    else if(in.kind==181)copy.damage=0;
    else if(in.kind==37)copy.damage=30;
    else if(in.kind==2||in.kind==13)copy.damage=20;
    else return false;
    out=copy;return true;
}
inline bool NativeSourceGoldCoin932Tuple41(const NativeProjectileData&d)
{return d.sourceRevision41&&(d.kind==98||d.kind==99)&&d.sourceFromType41==-1&&!d.sourceCapturedAttack41&&d.damage>=0&&
 (d.sourceMovingWay41==0||d.kind==98&&d.sourceMovingWay41==2)&&!d.specialType&&!d.sourceBulletStatus41&&!d.sourceRogueStatus41&&
 d.lastTorchId&&d.lastTorchToken&&d.goldAttracted&&!d.sourceParentId41&&!d.sourceParentToken41&&!d.sunOnHit&&!d.fireState&&!d.melonEnhanced&&!d.effectVariant&&
 !d.isZombieBullet&&!d.sourceShootByZombie41&&!d.hitLatched&&!d.umbrellaed&&!d.sourceUnmodifiedDamage369&&!d.sourceSteelAttack370&&!d.sourceSteelFactor370&&!d.sourceSteelHits370;}
inline bool NativeSourceUltimateTorchFlatTuple41(const NativeProjectileData&d,ProjectileType type,ProjectileMotion motion)
{
 if(!d.sourceRevision41||!SourceUltimateTorchFlat41(d.kind)||((d.lastTorchId==0)!=(d.lastTorchToken==0))||!FusionUsesSource41Plant(948)||
  !d.sourceCapturedAttack41||d.damage<0||!NativeProjectileSource41FieldsValid(d)||!SourceCapturedAttack41Report(d.sourceFromType41,d.kind,d.lastTorchId,d.lastTorchToken)||
  d.sunOnHit||d.fireState||d.melonEnhanced||d.effectVariant||d.sourceUnmodifiedDamage369||d.sourceSteelAttack370||d.sourceSteelFactor370||d.sourceSteelHits370||
  d.isZombieBullet||d.sourceParentId41||d.sourceParentToken41||d.umbrellaed||d.hitLatched)return false;
 const auto carrier=d.kind==27||d.kind==87||d.kind==105||d.kind==107?PROJECTILE_FIREBALL:PROJECTILE_PEA;
 return (d.sourceMovingWay41==0||d.sourceMovingWay41==2||d.sourceMovingWay41==3||d.sourceMovingWay41==5||d.sourceMovingWay41==6||d.sourceMovingWay41==7||d.sourceMovingWay41==8||d.sourceMovingWay41==12||d.sourceMovingWay41==16)&&type==carrier&&motion==NativeProjectileMetadataMotion(d)&&d.specialType==(d.sourceMovingWay41==3?6:d.sourceMovingWay41==5?2:d.sourceMovingWay41==6?9:d.sourceMovingWay41==7?1:d.sourceMovingWay41==16?15:0);
}
inline bool NativeProjectileMetadataValidClassRaw41(const NativeProjectileData& data,
    ProjectileType type, ProjectileMotion motion)
{
    if(data.sourceRevision41&&data.kind==247)return NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&data.sourceFromType41==-1&&data.sourceCapturedAttack41&&
        data.sourcePierceMaxHits41==999999&&!data.sourceParentId41&&!data.sourceParentToken41&&!data.sourceShootByZombie41&&!data.isZombieBullet&&
        !data.sourceAttributeCount41&&!data.sourceBulletStatus41&&NativeNew268ProjectileExtrasClear(data)&&!data.umbrellaed&&!data.hitLatched&&
        (data.sourceMovingWay41==0||data.sourceMovingWay41==2||data.sourceMovingWay41==5||data.sourceMovingWay41==6||data.sourceMovingWay41==8)&&
        data.specialType==(data.sourceMovingWay41==5?2:data.sourceMovingWay41==6?9:0)&&type==PROJECTILE_PEA&&motion==NativeProjectileMetadataMotion(data);
    if(NativeSourceUltimateTorchFlatTuple41(data,type,motion))return true;
    if(data.sourceRevision41&&SourceSquashDoomClass41(data.kind))return FusionUsesSource41Plant(902)&&NativeProjectileSource41FieldsValid(data)&&data.sourceCapturedAttack41&&data.damage>=0&&SourceCapturedAttack41Report(data.sourceFromType41,data.kind,data.lastTorchId,data.lastTorchToken)&&!data.sunOnHit&&!data.fireState&&!data.melonEnhanced&&!data.effectVariant&&!data.sourcePierceMaxHits41&&!data.isZombieBullet&&!data.sourceParentId41&&!data.sourceParentToken41&&!data.umbrellaed&&!data.hitLatched&&!data.sourceSteelAttack370&&!data.sourceSteelFactor370&&!data.sourceSteelHits370&&!data.sourceUnmodifiedDamage369&&type==PROJECTILE_PEA&&motion==NativeProjectileMetadataMotion(data)&&data.specialType==(data.sourceMovingWay41==3?6:data.sourceMovingWay41==5?2:data.sourceMovingWay41==6?9:data.sourceMovingWay41==7?1:data.sourceMovingWay41==16?15:0);
    if(NativeSourceUltimateGatling927ProjectileTuple41(data))return NativeProjectileSource41FieldsValid(data)&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.goldAttracted&&data.damage>=0&&!data.sourcePierceMaxHits41&&!data.specialType&&type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT;
    if(NativeSourceHypnoCattail228Tuple41(data))return NativeProjectileSource41FieldsValid(data)&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.goldAttracted&&data.damage>=0&&!data.sourcePierceMaxHits41&&data.specialType==6&&data.sourceBulletStatus41==0&&type==PROJECTILE_SPIKE&&motion==MOTION_HOMING;
    if(NativeSourceUltimateCattail958ProjectileTuple41(data))return NativeProjectileSource41FieldsValid(data)&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.goldAttracted&&data.damage>=0&&!data.sourcePierceMaxHits41&&data.specialType==6&&type==PROJECTILE_SPIKE&&motion==MOTION_HOMING;
    if(NativeSourceUltimateFume24Tuple41(data))return FusionUsesSource41Plant(904)&&NativeProjectileSource41FieldsValid(data)&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.goldAttracted&&data.damage>=0&&data.sourcePierceMaxHits41==3&&type==PROJECTILE_SNOWPEA&&motion==MOTION_STRAIGHT;
    if(data.sourceRevision41&&(data.kind==98||data.kind==99))return FusionUsesSource41Plant(932)&&NativeSourceGoldCoin932Tuple41(data)&&NativeProjectileSource41FieldsValid(data)&&type==PROJECTILE_PEA&&motion==NativeProjectileMetadataMotion(data);
    if(NativeSourceHamburger243ProjectileTuple41(data))return FusionUsesSource41Plant(uint16_t(data.sourceFromType41))&&
        NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&data.sourceCapturedAttack41&&!data.isZombieBullet&&!data.sourceShootByZombie41&&
        !data.sourceParentId41&&!data.sourceParentToken41&&!data.sourceAttributeCount41&&!data.sourceBulletStatus41&&
        !data.sunOnHit&&!data.fireState&&!data.melonEnhanced&&!data.effectVariant&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&
        ((SourceHamburger243FirePayload41(data.kind)&&data.lastTorchId&&data.lastTorchToken)||(!SourceHamburger243FirePayload41(data.kind)&&!data.lastTorchId&&!data.lastTorchToken))&&
        data.sourcePierceMaxHits41==(data.kind==24?3:0)&&
        ((data.sourceMovingWay41==0&&!data.specialType)||(data.kind==28&&(data.sourceMovingWay41==15||data.sourceFromType41==1047&&data.sourceMovingWay41==2)&&!data.specialType)||
         (data.kind==39&&((data.sourceMovingWay41==5&&data.specialType==2)||(data.sourceMovingWay41==6&&data.specialType==9)||
          (data.sourceMovingWay41==3&&data.specialType==6)||(data.sourceMovingWay41==11&&data.specialType==10))))&&
        type==NativeSourceHamburger243Carrier41(data.kind)&&motion==NativeProjectileMetadataMotion(data);
    if(data.sourceRevision41&&data.sourceFromType41==312&&(data.kind==261||data.kind==262))return FusionUsesSource41Plant(312)&&
        NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&data.sourceCapturedAttack41&&!data.isZombieBullet&&!data.sourceShootByZombie41&&
        NativeNew268ProjectileExtrasClear(data)&&!data.sourceAttributeCount41&&!data.sourceBulletStatus41&&data.sourceMovingWay41==5&&data.specialType==2&&
        !data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&type==PROJECTILE_PEA&&motion==MOTION_STAR&&
        ((data.sourceParentId41==0)==(data.sourceParentToken41==0))&&
        (data.kind==261?(data.sourceNormalSpeed41==11.f&&!data.sourcePierceMaxHits41&&data.sourceExistBaseSeconds41==0.f):
         (data.sourceNormalSpeed41==6.f&&data.sourcePierceMaxHits41==99999&&data.sourceExistBaseSeconds41==18.9f));
    if(data.sourceRevision41&&data.kind==240&&data.sourceFromType41==309)return FusionUsesSource41Plant(309)&&
        NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&data.sourceCapturedAttack41&&!data.isZombieBullet&&!data.sourceShootByZombie41&&
        NativeNew268ProjectileExtrasClear(data)&&!data.sourceParentId41&&!data.sourceParentToken41&&!data.sourceAttributeCount41&&!data.sourcePierceMaxHits41&&
        !data.sourceBulletStatus41&&!data.specialType&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&type==PROJECTILE_PEA&&
        data.sourceTrackSpeed41==5.f&&((data.sourceMovingWay41==3&&data.sourceNormalSpeed41==6.f&&motion==MOTION_HOMING)||
        (data.sourceMovingWay41==16&&(data.sourceNormalSpeed41==6.f||(data.sourceNormalSpeed41>=12.f&&data.sourceNormalSpeed41<=14.f))&&motion==MOTION_STRAIGHT));
    if(NativeSourceIronPeaAir116Tuple41(data))return NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&data.sourceNormalSpeed41==6.f&&data.sourceTrackSpeed41==12.5f&&
        !data.isZombieBullet&&!data.sourceShootByZombie41&&!data.specialType&&!data.sourceAttributeCount41&&!data.sourcePierceMaxHits41&&!data.sourceBulletStatus41&&
        NativeNew268ProjectileExtrasClear(data)&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&type==PROJECTILE_PEA&&motion==MOTION_HOMING;
    if(data.sourceRevision41&&data.kind==89)return FusionUsesSource41Plant(921)&&NativeProjectileSource41FieldsValid(data)&&data.damage==300&&data.sourceFromType41==-1&&data.sourceMovingWay41==0&&data.sourceNormalSpeed41==6.f&&
        !data.sourceCapturedAttack41&&!data.sourceShootByZombie41&&!data.isZombieBullet&&!data.sourceParentId41&&!data.sourceParentToken41&&!data.sourceAttributeCount41&&!data.sourcePierceMaxHits41&&!data.sourceBulletStatus41&&!data.specialType&&NativeNew268ProjectileExtrasClear(data)&&!data.umbrellaed&&!data.goldAttracted&&type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.kind==3&&data.sourceFromType41==903&&data.sourceCapturedAttack41)return FusionUsesSource41Plant(903)&&NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&
        !data.sourceShootByZombie41&&!data.isZombieBullet&&!data.sourceParentId41&&!data.sourceParentToken41&&!data.sourceAttributeCount41&&!data.sourcePierceMaxHits41&&!data.sourceBulletStatus41&&!data.specialType&&NativeNew268ProjectileExtrasClear(data)&&!data.umbrellaed&&!data.goldAttracted&&
        (data.sourceMovingWay41==0&&data.sourceNormalSpeed41==6.f||data.sourceMovingWay41==5&&data.sourceNormalSpeed41>=6.f&&data.sourceNormalSpeed41<=14.f||data.sourceMovingWay41==8&&data.sourceNormalSpeed41==6.f)&&type==PROJECTILE_PEA&&motion==NativeProjectileMetadataMotion(data);
    // NPC135 reports the literal plant903 even though it has no plant owner.
    if(data.sourceRevision41&&data.kind==3&&data.sourceFromType41==903)return FusionUsesSource41Zombie(135)&&
        NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&!data.sourceCapturedAttack41&&!data.sourceShootByZombie41&&
        !data.sourceParentId41&&!data.sourceParentToken41&&!data.sourceAttributeCount41&&!data.sourcePierceMaxHits41&&
        !data.sourceBulletStatus41&&!data.specialType&&NativeNew268ProjectileExtrasClear(data)&&
        !data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&(data.sourceMovingWay41==0||data.sourceMovingWay41==6)&&
        type==PROJECTILE_PEA&&motion==NativeProjectileMetadataMotion(data);

    if(data.sourceRevision41&&data.kind==164)return FusionUsesSource41Plant(365)&&NativeProjectileSource41FieldsValid(data)&&data.sourceFromType41==-1&&
        data.sourceMovingWay41==8&&data.damage>=0&&!data.specialType&&!data.sourceBulletStatus41&&NativeNew268ProjectileExtrasClear(data)&&
        !data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&type==PROJECTILE_PEA&&motion==MOTION_LOBBED;

    if(NativeSourceTowerFlat41Tuple(data))return NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&
        NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.specialType&&
        !data.sourceParentId41&&!data.sourceParentToken41&&!data.sourceAttributeCount41&&!data.sourcePierceMaxHits41&&
        !data.umbrellaed&&!data.goldAttracted&&type==NativeProjectileMetadataType(data)&&motion==NativeProjectileMetadataMotion(data)&&
        (data.kind==8?(data.sourceBulletStatus41==0||data.sourceBulletStatus41==3):!data.sourceBulletStatus41);
    if(data.sourceRevision41&&data.sourceFromType41==960&&data.kind==182)return FusionUsesSource41Plant(960)&&
        NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&data.sourceCapturedAttack41&&!data.isZombieBullet&&!data.sourceShootByZombie41&&
        ((data.sourceParentId41==0)==(data.sourceParentToken41==0))&&!data.specialType&&!data.sourceBulletStatus41&&data.sourceNormalSpeed41==6.f&&
        (data.sourceMovingWay41==0||data.sourceMovingWay41==15)&&NativeNew268ProjectileExtrasClear(data)&&
        !data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT;

    if(data.sourceRevision41&&data.sourceFromType41==235&&(data.kind==130||data.kind==131))return FusionUsesSource41Plant(235)&&
        NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&data.sourceCapturedAttack41&&!data.sourceShootByZombie41&&!data.isZombieBullet&&
        !data.sourceParentId41&&!data.sourceParentToken41&&!data.sourcePierceMaxHits41&&!data.sourceAttributeCount41&&!data.specialType&&
        data.sourceBulletStatus41==(data.kind==131?5:0)&&data.sourceMovingWay41==0&&NativeNew268ProjectileExtrasClear(data)&&
        !data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT;
    if(data.sourceRevision41&&(data.sourceFromType41==1347||data.sourceFromType41==979)&&data.kind==0)return FusionUsesSource41Plant(uint16_t(data.sourceFromType41))&&
        NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&data.sourceCapturedAttack41&&!data.isZombieBullet&&!data.sourceShootByZombie41&&
        !data.sourceParentId41&&!data.sourceParentToken41&&!data.sourcePierceMaxHits41&&!data.sourceAttributeCount41&&!data.specialType&&
        !data.sourceBulletStatus41&&(data.sourceMovingWay41==0||(data.sourceFromType41==1347&&data.sourceMovingWay41==2))&&NativeNew268ProjectileExtrasClear(data)&&
        !data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&type==PROJECTILE_PEA&&motion==NativeProjectileMetadataMotion(data);
    if(data.sourceRevision41&&data.sourceFromType41==939&&data.kind==3)return FusionUsesSource41Plant(939)&&
        NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&data.sourceCapturedAttack41&&!data.sourceShootByZombie41&&!data.isZombieBullet&&
        !data.sourceParentId41&&!data.sourceParentToken41&&!data.sourcePierceMaxHits41&&!data.sourceAttributeCount41&&!data.specialType&&
        !data.sourceBulletStatus41&&data.sourceMovingWay41==0&&NativeNew268ProjectileExtrasClear(data)&&
        !data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT;
    if(data.sourceRevision41&&data.kind==143&&data.sourceFromType41==-1)return FusionUsesSource41Zombie(228)&&
        NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&!data.sourceCapturedAttack41&&!data.sourceShootByZombie41&&
        !data.sourceParentId41&&!data.sourceParentToken41&&!data.sourceBulletStatus41&&!data.specialType&&
        !data.sunOnHit&&!data.fireState&&!data.melonEnhanced&&!data.effectVariant&&!data.lastTorchId&&!data.lastTorchToken&&
        !data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&NativeNew268ProjectileExtrasClear(data)&&
        data.sourceMovingWay41==8&&type==PROJECTILE_PEA&&motion==MOTION_LOBBED;
    if(data.sourceRevision41&&data.kind==229)return (FusionUsesSource41Zombie(229)||FusionUsesSource41Zombie(230))&&
        NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&data.sourceFromType41==-1&&!data.sourceCapturedAttack41&&
        !data.sourceParentId41&&!data.sourceParentToken41&&!data.sourceBulletStatus41&&!data.specialType&&
        !data.sunOnHit&&!data.fireState&&!data.melonEnhanced&&!data.effectVariant&&!data.lastTorchId&&!data.lastTorchToken&&
        !data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&NativeNew268ProjectileExtrasClear(data)&&
        (data.sourceMovingWay41==0||data.sourceMovingWay41==6)&&type==PROJECTILE_PEA&&motion==NativeProjectileMetadataMotion(data);
    if(data.sourceRevision41&&SourceShooterGrowth3ProjectileOrigin41(data.sourceFromType41,data.kind))return
        NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&data.sourceCapturedAttack41&&NativeNew268ProjectileExtrasClear(data)&&
        !data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&
        !data.specialType&&!data.sunOnHit&&!data.fireState&&!data.melonEnhanced&&!data.effectVariant&&
        !data.lastTorchId&&!data.lastTorchToken&&!data.sourceParentId41&&!data.sourceParentToken41&&
        !data.sourcePierceMaxHits41&&!data.sourceAttributeCount41&&
        data.sourceMovingWay41==(data.kind==20||data.kind==37?3:0)&&
        type==NativeProjectileMetadataType(data)&&motion==NativeProjectileMetadataMotion(data);
    if(data.sourceRevision41&&SourceShooterGraphLeafProjectileOrigin41(data.sourceFromType41,data.kind))return
        NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&type==PROJECTILE_PEA&&NativeNew268ProjectileExtrasClear(data)&&
        !data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&
        !data.specialType&&!data.sourceParentId41&&!data.sourceParentToken41&&
        (data.kind==207?(data.sourcePierceMaxHits41==0||data.sourcePierceMaxHits41==3):!data.sourcePierceMaxHits41)&&
        (data.kind==8?(data.sourceMovingWay41==12&&motion==MOTION_HOMING):(data.sourceMovingWay41==0&&motion==MOTION_STRAIGHT));
    if(data.sourceRevision41&&data.kind==12)return NativeProjectileSource41FieldsValid(data)&&data.sourceFromType41==-1&&data.damage==5&&
        type==PROJECTILE_PEA&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.sourceCapturedAttack41&&
        !data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&!data.sourceParentId41&&!data.sourceParentToken41&&
        (data.sourcePierceMaxHits41==0||data.sourcePierceMaxHits41==(std::numeric_limits<int>::max)())&&
        ((data.sourceMovingWay41==0&&!data.specialType&&motion==MOTION_STRAIGHT)||
         (data.sourceMovingWay41==2&&(data.specialType==kFusionThreeUpper||data.specialType==kFusionThreeLower)&&motion==MOTION_THREEPEATER));
    if(data.sourceRevision41&&(data.kind==1||data.kind==3)&&data.sourceShootByZombie41&&
       data.sourceFromType41==-1&&!data.specialType&&!data.sourceBulletStatus41&&
       !data.sourceParentId41&&!data.sourceParentToken41&&data.damage>=0&&
       NativeProjectileSource41FieldsValid(data)&&type==PROJECTILE_PEA&&NativeNew268ProjectileExtrasClear(data)&&
       !data.sourceCapturedAttack41&&!data.umbrellaed&&!data.goldAttracted&&
       !data.sourceUnmodifiedDamage369&&!data.sourceSteelAttack370&&!data.sourceSteelFactor370&&!data.sourceSteelHits370&&
       ((data.sourceMovingWay41==6&&(motion==MOTION_BACKWARDS||(data.kind==3&&motion==MOTION_STRAIGHT)))||
        (data.sourceMovingWay41==8&&motion==MOTION_LOBBED)||
        (data.sourceMovingWay41==0&&motion==MOTION_STRAIGHT)))return true;
    if(data.sourceRevision41&&data.kind==2&&data.sourceMovingWay41==16)return
        NativeProjectileSource41FieldsValid(data)&&FusionUsesSource41Plant(1423)&&data.sourceFromType41==1423&&data.damage>=0&&
        data.sourcePierceMaxHits41==(std::numeric_limits<int>::max)()&&type==PROJECTILE_PEA&&motion==MOTION_STAR&&
        NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&
        !data.umbrellaed&&!data.goldAttracted&&data.specialType==15&&!data.sourceParentId41&&!data.sourceParentToken41;
    if(data.sourceRevision41&&((data.kind==2&&data.sourceMovingWay41==10)||data.kind==171))return
        NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT&&
        NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.sourceShootByZombie41&&
        !data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&!data.specialType&&!data.sourceParentId41&&!data.sourceParentToken41&&
        (data.kind==171?(data.sourceFromType41==1312&&data.sourceMovingWay41==0&&data.sourcePierceMaxHits41==1000000):
         ((data.sourceFromType41==1004||data.sourceFromType41==1423)?data.sourcePierceMaxHits41==(std::numeric_limits<int>::max)():
          data.sourceFromType41==1295&&(data.sourcePierceMaxHits41==3||data.sourcePierceMaxHits41==5||data.sourcePierceMaxHits41==7)));
    if(data.sourceRevision41&&(data.kind==210||data.kind==129||data.kind==208||data.kind==18&&data.sourceFromType41==987))return
        NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&type==PROJECTILE_PEA&&NativeNew268ProjectileExtrasClear(data)&&
        !data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&
        !data.specialType&&!data.sourceParentId41&&!data.sourceParentToken41&&
        (data.kind==210?(data.sourceFromType41==989&&(data.sourcePierceMaxHits41==0||data.sourcePierceMaxHits41==(std::numeric_limits<int>::max)())&&
          ((data.sourceMovingWay41==12&&motion==MOTION_HOMING)||(data.sourceMovingWay41==5&&motion==MOTION_STAR))):
         (data.sourceFromType41==(data.kind==129?237:987)&&(data.sourcePierceMaxHits41==0||
          data.sourcePierceMaxHits41==(data.kind==208?(std::numeric_limits<int>::max)():3))&&
          ((data.sourceMovingWay41==0&&motion==MOTION_STRAIGHT)||(data.kind==129&&data.sourceMovingWay41==5&&motion==MOTION_STAR))));
    if(data.sourceRevision41&&data.kind==97&&!data.fireState)return NativeProjectileSource41FieldsValid(data)&&
        data.damage>=0&&type==PROJECTILE_PEA&&!data.specialType&&!data.sourcePierceMaxHits41&&NativeNew268ProjectileExtrasClear(data)&&
        !data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&
        ((data.sourceMovingWay41==0&&motion==MOTION_STRAIGHT)||(data.sourceMovingWay41==3&&motion==MOTION_HOMING));

    if(data.sourceRevision41&&((data.kind==55&&data.sourceFromType41==1363)||(data.kind==186&&data.sourceFromType41==1343)||
       ((data.kind==196||data.kind==197)&&data.sourceFromType41==1363)||
       (data.kind==200&&data.sourceFromType41==1375)||((data.kind==242||data.kind==52)&&data.sourceFromType41==1439)||
       (data.kind==203&&data.sourceFromType41==1378)||(data.kind==260&&data.sourceFromType41==1491)||(data.kind==120&&data.sourceFromType41==1210)||
       (data.kind==59&&data.sourceFromType41>=0&&FindSourceThrowerEmission41(uint16_t(data.sourceFromType41))))){
        const auto*profile=FindFusionSource41LobberProjectileProfile(data.kind);
        return profile&&NativeProjectileSource41FieldsValid(data)&&data.sourceCapturedAttack41&&
            FusionUsesSource41Plant(uint16_t(data.sourceFromType41))&&data.damage>=0&&data.sourceMovingWay41==8&&
            type==profile->nativeType&&motion==MOTION_LOBBED&&
            (data.kind==242?(data.sourceBulletStatus41==0||data.sourceBulletStatus41==9):data.kind==203?data.sourceBulletStatus41<=2:data.sourceBulletStatus41==0)&&
            (data.kind==200?data.sourcePierceMaxHits41>=2:
             data.kind==260?(data.sourcePierceMaxHits41>=1&&data.sourcePierceMaxHits41<=3&&!data.sourceParentId41&&!data.sourceParentToken41):
             (!data.sourcePierceMaxHits41&&!data.sourceParentId41&&!data.sourceParentToken41))&&
            !data.sunOnHit&&!data.specialType&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&
            ((data.kind==186||data.kind==59)||!data.melonEnhanced)&&!data.effectVariant&&!data.isZombieBullet&&
            !data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    }
    if(data.sourceRevision41&&data.kind==0&&data.sourceFromType41==1435)return FusionUsesSource41Plant(1435)&&
        NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&type==PROJECTILE_PEA&&motion==MOTION_THREEPEATER&&
        data.sourceMovingWay41==2&&!data.sourceCapturedAttack41&&!data.specialType&&!data.sourceBulletStatus41&&
        NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&
        !data.umbrellaed&&!data.goldAttracted&&!data.sourceParentId41&&!data.sourceParentToken41;
    if(NativeSourcePotWay2Shape41(data)){
        if(motion!=MOTION_THREEPEATER||!NativeProjectileSource41FieldsValid(data))return false;
        // A structural witness only: validate the same class through its
        // existing normal-way tuple. Never feed nominal witness damage/motion
        // to gameplay or replace the actual Source damage backing field.
        auto shape=data;shape.sourceMovingWay41=0;
        return NativeProjectileMetadataValidClassRaw41(shape,type,NativeProjectileMetadataMotion(shape));
    }
    if(NativeSourceWaterPea343Tuple41(data))return data.damage>=0&&NativeProjectileSource41FieldsValid(data)&&
        NativeNew268ProjectileExtrasClear(data)&&!data.sourceCapturedAttack41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&
        !data.sourceBulletStatus41&&type==PROJECTILE_PEA&&
        (data.kind==0?(data.specialType==0&&data.sourceMovingWay41==0&&motion==MOTION_STRAIGHT||data.specialType==9&&data.sourceMovingWay41==6&&motion==MOTION_BACKWARDS):
          !data.specialType&&(data.sourceMovingWay41==0||data.sourceMovingWay41==6)&&motion==MOTION_STRAIGHT);
    if(data.sourceRevision41&&data.kind==256)return
        FusionUsesSource41Zombie(99)&&NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&data.sourceFromType41==-1&&
        !data.specialType&&!data.sourceBulletStatus41&&type==PROJECTILE_PEA&&
        ((data.sourceMovingWay41==0&&motion==MOTION_STRAIGHT)||(data.sourceMovingWay41==6&&motion==MOTION_BACKWARDS))&&
        !data.sunOnHit&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&!data.melonEnhanced&&!data.effectVariant&&
        data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&!data.sourceParentId41&&!data.sourceParentToken41;
    if(data.sourceRevision41&&data.kind==11&&data.sourceFromType41==-1)return
        (data.sourceShootByZombie41?FusionUsesSource41Zombie(108):(FusionUsesSource41Zombie(70)||FusionUsesSource41Zombie(251)||FusionUsesSource41Zombie(252)))&&NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&
        (!data.specialType||(data.sourceShootByZombie41&&data.specialType==9&&data.sourceMovingWay41==6))&&!data.sourceBulletStatus41&&type==PROJECTILE_PEA&&
        ((data.sourceMovingWay41==0&&motion==MOTION_STRAIGHT)||(data.sourceMovingWay41==6&&motion==MOTION_BACKWARDS))&&
        !data.sunOnHit&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&!data.melonEnhanced&&data.effectVariant<=1&&
        !data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&!data.sourceParentId41&&!data.sourceParentToken41;
    if(data.sourceRevision41&&data.kind==114)return FusionUsesSource41Zombie(52)&&NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&
        (data.sourceFromType41==-1||FusionFindPlant(data.sourceFromType41))&&!data.specialType&&!data.sourceBulletStatus41&&type==PROJECTILE_PEA&&
        ((data.sourceMovingWay41==0&&motion==MOTION_STRAIGHT)||(data.sourceMovingWay41==6&&motion==MOTION_BACKWARDS))&&
        NativeNew268ProjectileExtrasClear(data)&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&!data.sourceParentId41&&!data.sourceParentToken41;
    if(data.sourceRevision41&&data.kind==176)return FusionUsesSource41Plant(957)&&NativeProjectileSource41FieldsValid(data)&&
        data.damage>=0&&data.damage<=(std::numeric_limits<int>::max)()/4&&type==PROJECTILE_WINTERMELON&&motion==MOTION_LOBBED&&
        data.sourceMovingWay41==8&&!data.sourceBulletStatus41&&!data.specialType&&!data.sunOnHit&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&
        !data.effectVariant&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&
        !data.sourceUnmodifiedDamage369&&!data.sourceSteelAttack370&&!data.sourceSteelFactor370&&!data.sourceSteelHits370&&
        ((data.sourceFromType41==957&&data.sourceCapturedAttack41&&data.sourceParentId41&&data.sourceParentToken41)||
         (data.sourceFromType41==-1&&!data.sourceCapturedAttack41&&!data.sourceParentId41&&!data.sourceParentToken41&&data.damage==300));
    if(data.sourceRevision41&&data.kind==233)return NativeProjectileSource41FieldsValid(data)&&data.sourceFromType41==-1&&data.sourceMovingWay41==8&&data.sourceShootByZombie41&&data.sourceBulletStatus41==0&&data.damage>=0&&NativeNew268ProjectileExtrasClear(data)&&data.specialType==13&&type==PROJECTILE_PEA&&motion==MOTION_LOBBED&&!data.umbrellaed&&!data.goldAttracted;
    if(NativeSourceSpruce41Metadata(data,type,motion))return true;
    if(NativeSourceSolarLunar41Tuple(data)||NativeSourceCabbageCannon41Tuple(data))return NativeProjectileSource41FieldsValid(data)&&data.sourceCapturedAttack41&&data.damage>=0&&
        data.sourceMovingWay41==8&&type==PROJECTILE_PEA&&motion==MOTION_LOBBED&&NativeNew268ProjectileExtrasClear(data)&&
        !data.specialType&&!data.sourceBulletStatus41&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&
        !data.sourceParentId41&&!data.sourceParentToken41;
    if(data.sourceRevision41&&SourceSetBulletChild41CopiedOnly41(data.kind)&&!(data.kind==58&&data.specialType==13)&&!NativeCabbageFume1369Copy41(data))return false;
    if(NativeCabbageFume1369Copy41(data))return NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&type==NativeProjectileMetadataType(data)&&motion==MOTION_LOBBED&&!data.sunOnHit&&!data.specialType&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&!data.sourceParentId41&&!data.sourceParentToken41;
    if(data.sourcePeaFumeBoosts41){if(!NativeProjectileSource41FieldsValid(data))return false;auto base=data;base.damage=data.sourcePeaFumeBaseDamage41;base.sourcePeaFumeBoosts41=0;base.sourcePeaFumeBaseDamage41=0;return NativeProjectileMetadataValidClassRaw41(base,type,motion);}
    // Actual1478 captures current attack into own253, including continuations
    // whose still-allocated owner is held. No nominal damage witness is needed.
    if(data.sourceRevision41&&data.kind==253)return NativeProjectileSource41FieldsValid(data)&&
        SourceCapturedAttack41Origin(data.sourceFromType41,253)&&data.damage>=0&&
        NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&
        data.specialType==6&&data.sourceMovingWay41==3&&type==PROJECTILE_SPIKE&&motion==MOTION_HOMING;
    if(data.sourceRevision41&&data.kind==0&&data.sourceFromType41==1271&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken)return FusionUsesSource41Plant(1271)&&
        NativeProjectileSource41FieldsValid(data)&&data.sourceCapturedAttack41&&data.damage>=0&&type==PROJECTILE_PEA&&!data.specialType&&!data.sourceBulletStatus41&&
        ((data.sourceMovingWay41==0&&motion==MOTION_STRAIGHT)||(data.sourceMovingWay41==2&&motion==MOTION_THREEPEATER))&&NativeNew268ProjectileExtrasClear(data)&&
        !data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&!data.sourceParentId41&&!data.sourceParentToken41;
    if(data.sourceRevision41&&data.kind==3&&data.sourceFromType41==901)return FusionUsesSource41Plant(901)&&NativeProjectileSource41FieldsValid(data)&&data.sourceCapturedAttack41&&data.damage>=0&&
        ((data.sourceMovingWay41==0&&!data.specialType&&motion==MOTION_STRAIGHT)||
         (data.sourceMovingWay41==5&&!data.specialType&&motion==MOTION_STAR)||(data.sourceMovingWay41==16&&data.specialType==15&&motion==MOTION_STAR))&&
        type==PROJECTILE_PEA&&!data.sourceBulletStatus41&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.sourceShootByZombie41&&
        !data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&!data.sourceParentId41&&!data.sourceParentToken41;
    if(data.sourceRevision41&&data.kind==7)return (FusionUsesSource41Plant(1432)||FusionUsesSource41Plant(368)||FusionUsesSource41Plant(1007)||FusionUsesSource41Plant(1240))&&NativeProjectileSource41FieldsValid(data)&&data.sourceCapturedAttack41&&data.damage>=0&&
        ((data.sourceFromType41==1432&&data.sourceMovingWay41==0&&motion==MOTION_STRAIGHT)||
         (data.sourceFromType41==1240&&FusionUsesSource41Plant(1240)&&((data.sourceMovingWay41==0&&motion==MOTION_STRAIGHT)||(data.sourceMovingWay41==2&&motion==MOTION_THREEPEATER)))||
         (data.sourceFromType41==1007&&FusionUsesSource41Plant(1007)&&((data.sourceMovingWay41==0&&motion==MOTION_STRAIGHT)||(data.sourceMovingWay41==5&&motion==MOTION_STAR)))||
         (data.sourceFromType41==-1&&((data.sourceMovingWay41==0&&motion==MOTION_STRAIGHT)||(data.sourceMovingWay41==5&&motion==MOTION_STAR)||
          (FusionUsesSource41Plant(368)&&((data.sourceMovingWay41==2&&motion==MOTION_THREEPEATER)||(data.sourceMovingWay41==6&&motion==MOTION_BACKWARDS))))))&&
        type==PROJECTILE_PEA&&!data.specialType&&!data.sourceBulletStatus41&&NativeNew268ProjectileExtrasClear(data)&&
        !data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&!data.sourceParentId41&&!data.sourceParentToken41;
    if(data.sourceRevision41&&data.kind==92&&data.sourceFromType41==1170)return FusionUsesSource41Plant(1170)&&NativeProjectileSource41FieldsValid(data)&&data.sourceCapturedAttack41&&data.damage>=0&&
        data.sourceMovingWay41==1&&type==PROJECTILE_PUFF&&motion==MOTION_PUFF&&!data.specialType&&!data.sourceBulletStatus41&&NativeNew268ProjectileExtrasClear(data)&&
        !data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&!data.sourceParentId41&&!data.sourceParentToken41;
    if(data.sourceRevision41&&data.kind==111)return NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&data.sourceMovingWay41==8&&
        (data.sourceBulletStatus41==0||data.sourceBulletStatus41==7)&&type==PROJECTILE_MELON&&motion==MOTION_LOBBED&&data.sourceCapturedAttack41&&
        (data.sourceFromType41==-1||FusionUsesSource41Plant(uint16_t(data.sourceFromType41)))&&data.sourceFromType41>=-1&&
        (data.sourcePierceMaxHits41==0||data.sourcePierceMaxHits41==99999)&&!data.sourceParentId41&&!data.sourceParentToken41&&
        !data.sunOnHit&&!data.specialType&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&!data.effectVariant&&
        !data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&SourceUltimateMelon914Payload41(data.kind)){
        const auto*profile=FindFusionSource41LobberProjectileProfile(data.kind);
        return profile&&NativeProjectileSource41FieldsValid(data)&&data.sourceMovingWay41==8&&data.damage>=0&&
            type==profile->nativeType&&motion==MOTION_LOBBED&&data.sourceCapturedAttack41&&
            SourceCapturedAttack41Report(data.sourceFromType41,data.kind,0,0)&&
            !data.sunOnHit&&!data.specialType&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&
            ((data.kind==162||data.kind==212)?data.effectVariant<=1:!data.effectVariant)&&!data.isZombieBullet&&!data.sourceShootByZombie41&&
            !data.hitLatched&&!data.goldAttracted&&!data.sourceParentId41&&!data.sourceParentToken41;
    }
    if(data.sourceRevision41&&FindGeneratedLobber41(data.kind)&&!(data.kind==58&&data.specialType==13))
    {
        const auto* p=FindFusionSource41LobberProjectileProfile(data.kind);const auto* g=FindGeneratedLobber41(data.kind);
        return p&&data.sourceMovingWay41==8&&data.damage>=0&&type==p->nativeType&&motion==MOTION_LOBBED&&
            !data.sunOnHit&&!data.specialType&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&
            (!data.melonEnhanced||g->splashMode!=255||data.kind==174||data.kind==223||(data.sourceCapturedAttack41&&data.kind>=61&&data.kind<=64))&&(data.kind==157?data.effectVariant<=1:!data.effectVariant)&&!data.isZombieBullet&&!data.hitLatched&&
            !data.goldAttracted;
    }
    if(data.sourceCapturedAttack41){NativeProjectileData shape;return NormalizeNativeCapturedAttack41(data,shape)&&NativeProjectileMetadataValidClassRaw41(shape,type,motion);}
    // PeaSquash captures actual currentAttack/90 before the parent can Die8.
    // Keep the real way5 trajectory through ordinary Pea heating as well.
    if(data.sourceRevision41&&data.kind==0&&data.sourceFromType41==1366)return
        FusionUsesSource41Plant(1366)&&NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&
        data.sourceMovingWay41==5&&!data.specialType&&motion==MOTION_STAR&&data.fireState<=3&&
        type==(data.fireState?PROJECTILE_FIREBALL:PROJECTILE_PEA)&&!data.sunOnHit&&!data.melonEnhanced&&!data.effectVariant&&
        (data.fireState?(data.lastTorchId&&data.lastTorchToken):(!data.lastTorchId&&!data.lastTorchToken))&&
        !data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&SourceShooterGroup41Origin(data.sourceFromType41,data.kind)&&!data.fireState)return NativeProjectileSource41FieldsValid(data)&&FusionUsesSource41Plant(uint16_t(data.sourceFromType41))&&data.damage>=0&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&type==(data.kind==9?PROJECTILE_PUFF:PROJECTILE_PEA)&&((data.sourceFromType41==1300&&data.sourceMovingWay41==5&&!data.specialType&&motion==MOTION_STAR)||(data.sourceFromType41!=1300&&((data.sourceMovingWay41==0&&!data.specialType&&motion==MOTION_STRAIGHT)||(data.sourceMovingWay41==2&&(data.specialType==4||data.specialType==5)&&motion==MOTION_THREEPEATER))));
    if(data.sourceRevision41&&data.kind==8&&data.sourceFromType41==1348)return NativeProjectileSource41FieldsValid(data)&&FusionUsesSource41Plant(1348)&&data.damage>=0&&data.sourceMovingWay41==5&&data.sourceBulletStatus41==3&&type==PROJECTILE_PEA&&motion==MOTION_STAR&&NativeNew268ProjectileExtrasClear(data)&&!data.specialType&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&data.kind==165)return FusionUsesSource41Plant(954)&&NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&
        data.sourceFromType41== -1&&data.sourceMovingWay41==0&&data.sourceBulletStatus41==0&&type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT&&
        data.specialType==0&&!data.fireState&&!data.sunOnHit&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.melonEnhanced&&!data.effectVariant&&
        !data.lastTorchId&&!data.lastTorchToken&&!data.umbrellaed&&!data.goldAttracted;

    if(data.sourceRevision41&&data.kind==263)return NativeProjectileSource41FieldsValid(data)&&FusionUsesSource41Plant(1492)&&data.sourceFromType41==1492&&data.sourceMovingWay41==8&&data.damage>=0&&type==PROJECTILE_PEA&&motion==MOTION_LOBBED&&NativeNew268ProjectileExtrasClear(data)&&!data.specialType&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&((data.sourceFromType41==1165||data.sourceFromType41==1168||data.sourceFromType41==1407||data.sourceFromType41==1445||data.sourceFromType41==1471)&&(data.kind==0||data.kind==15||data.kind==97)||data.sourceFromType41==1292&&data.kind==153||data.sourceFromType41==1331&&(data.kind==178||data.kind==179))&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken)return NativeProjectileSource41FieldsValid(data)&&SourceCapturedAttack41Origin(data.sourceFromType41,data.kind)&&data.damage>=0&&type==PROJECTILE_PEA&&((data.sourceMovingWay41==16&&data.specialType==15&&motion==MOTION_STAR)||(data.sourceMovingWay41==0&&!data.specialType&&motion==MOTION_STRAIGHT))&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&data.kind==257)return NativeProjectileSource41FieldsValid(data)&&FusionUsesSource41Plant(1484)&&
        data.sourceFromType41==1484&&data.sourceMovingWay41==5&&data.sourceCapturedAttack41&&data.damage>=0&&
        data.sourcePierceMaxHits41==10&&data.sourceTrackSpeed41==10&&data.sourceNormalSpeed41==5&&
        type==PROJECTILE_PEA&&motion==MOTION_STAR&&!data.specialType&&!data.sourceBulletStatus41&&NativeNew268ProjectileExtrasClear(data)&&
        !data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&!data.sourceParentId41&&!data.sourceParentToken41;
    if(data.sourceRevision41&&data.kind==204)return NativeProjectileSource41FieldsValid(data)&&SourceCapturedAttack41Origin(data.sourceFromType41,204)&&
        data.damage>=0&&type==PROJECTILE_PEA&&((data.sourceMovingWay41==16&&data.specialType==15&&motion==MOTION_STAR)||
        (data.sourceMovingWay41==0&&!data.specialType&&motion==MOTION_STRAIGHT))&&NativeNew268ProjectileExtrasClear(data)&&
        !data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&data.kind==87)return NativeProjectileSource41FieldsValid(data)&&SourceCapturedAttack41Origin(data.sourceFromType41,87)&&data.damage>=0&&type==PROJECTILE_FIREBALL&&((data.sourceMovingWay41==0&&!data.specialType&&motion==MOTION_STRAIGHT)||(data.sourceMovingWay41==2&&((data.sourceFromType41==919&&(data.specialType==4||data.specialType==5))||((data.sourceFromType41==962||data.sourceFromType41==999||data.sourceFromType41==5000)&&!data.specialType))&&motion==MOTION_THREEPEATER))&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&data.kind==181)
        return NativeProjectileSource41FieldsValid(data)&&(data.sourceFromType41==965||data.sourceFromType41==959)&&FusionUsesSource41Plant(uint16_t(data.sourceFromType41))&&data.sourceMovingWay41==5&&
            !data.sourceBulletStatus41&&!data.specialType&&data.damage>=0&&type==PROJECTILE_PEA&&motion==MOTION_STAR&&
            NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&
            !data.sourceParentId41&&!data.sourceParentToken41&&!data.sourcePierceMaxHits41;
    if(data.sourceRevision41&&data.kind==193)
        return NativeProjectileSource41FieldsValid(data)&&FusionUsesSource41Plant(1356)&&data.sourceFromType41==1356&&
            data.sourceMovingWay41==0&&!data.specialType&&data.damage>=0&&type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT&&
            NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&data.kind==209)return NativeProjectileSource41FieldsValid(data)&&FusionUsesSource41Plant(988)&&data.sourceFromType41==988&&data.sourceMovingWay41==0&&!data.sourceCapturedAttack41&&data.damage==0&&data.sourceNormalSpeed41==12.f&&data.sourcePierceMaxHits41==(std::numeric_limits<int>::max)()&&type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&data.kind==90&&data.sourceFromType41==942)return FusionUsesSource41Plant(942)&&NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&data.sourceMovingWay41==0&&!data.sourceCapturedAttack41&&!data.sourceParentId41&&!data.sourceParentToken41&&!data.sourceShootByZombie41&&!data.sourceBulletStatus41&&type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&data.kind==90&&data.sourceMovingWay41==8)return FusionUsesSource41Plant(961)&&NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&(data.sourceFromType41==-1||data.sourceFromType41==961)&&!data.sourceCapturedAttack41&&!data.sourceParentId41&&!data.sourceParentToken41&&!data.sourceShootByZombie41&&!data.sourceBulletStatus41&&type==PROJECTILE_PEA&&motion==MOTION_LOBBED&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&(data.kind==90||data.kind==95))
        return NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&data.sourceMovingWay41==0&&data.specialType==0&&
            (data.kind==90?data.sourceFromType41==1152:(data.sourceFromType41==929||data.sourceFromType41==988))&&FusionUsesSource41Plant(uint16_t(data.sourceFromType41))&&
            type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT&&NativeNew268ProjectileExtrasClear(data)&&
            !data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&data.kind==3&&data.sourceShootByZombie41)return
        NativeProjectileSource41FieldsValid(data)&&data.sourceFromType41==-1&&!data.sourceCapturedAttack41&&
        (((data.damage==300||data.damage==1000||data.damage==1800)&&!data.specialType&&
          (data.sourceMovingWay41==0||data.sourceMovingWay41==6)&&(data.sourceBulletStatus41==0||data.sourceBulletStatus41==6)&&motion==MOTION_STRAIGHT)||
         (data.damage==60&&data.sourceMovingWay41==8&&data.specialType==13&&!data.sourceBulletStatus41&&data.isZombieBullet&&motion==MOTION_LOBBED))&&
        type==PROJECTILE_PEA&&!data.sunOnHit&&!data.fireState&&!data.melonEnhanced&&
        !data.effectVariant&&!data.lastTorchId&&!data.lastTorchToken&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&data.kind==3&&data.lastTorchId&&data.lastTorchToken)return FusionUsesSource41Plant(1428)&&data.damage>=0&&data.sourceMovingWay41==0&&!data.specialType&&!data.sourceBulletStatus41&&type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT&&!data.sunOnHit&&!data.fireState&&!data.melonEnhanced&&data.effectVariant<=1&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&SourceDoomProjectile41Kind(data.kind))
        return NativeProjectileSource41FieldsValid(data)&&data.damage>=0&&type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT&&
            data.specialType==0&&(data.sourceMovingWay41==0||data.sourceMovingWay41==2||data.sourceMovingWay41==5||(data.kind==194&&data.sourceShootByZombie41&&data.sourceFromType41==-1&&!data.sourceBulletStatus41&&data.sourceMovingWay41==6))&&
            !data.sunOnHit&&!data.fireState&&((data.kind==124||data.kind==125)?(data.sourceBulletStatus41==6&&data.lastTorchId&&data.lastTorchToken):(!data.lastTorchId&&!data.lastTorchToken))&&!data.melonEnhanced&&!data.effectVariant&&
            (!data.isZombieBullet||(data.kind==194&&data.sourceShootByZombie41&&data.sourceFromType41==-1&&!data.sourceBulletStatus41&&!data.sourceCapturedAttack41&&(data.sourceMovingWay41==0||data.sourceMovingWay41==6)))&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&data.kind==110)return FusionUsesSource41Plant(1199)&&data.damage>=0&&
        (data.sourceFromType41!=1425||(data.damage>=50&&data.damage<=655532))&&!data.fireState&&data.lastTorchId&&data.lastTorchToken&&
        !data.sunOnHit&&!data.melonEnhanced&&!data.effectVariant&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&
        type==PROJECTILE_PEA&&FusionSource41SharedProjectilePhaseValid(110,data.specialType,motion);
    if(NativeSource1425ProjectileMetadata41(data,type,motion))return true;
    if(data.sourceRevision41&&data.kind==92)return FusionUsesSource41Plant(1171)&&data.sourceFromType41==1171&&data.sourceMovingWay41==0&&data.damage>=0&&type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&(data.kind==206||(data.kind==177&&data.lastTorchId)))return FusionUsesSource41Plant(1391)&&data.damage==(data.kind==206?60:30)&&data.fireState==(data.kind==206?1:0)&&data.lastTorchId&&data.lastTorchToken&&!data.sunOnHit&&!data.melonEnhanced&&!data.effectVariant&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&type==(data.kind==206?PROJECTILE_FIREBALL:PROJECTILE_PEA)&&FusionSource41SharedProjectilePhaseValid(177,data.specialType,motion);
    if(data.sourceRevision41&&data.kind==153)return !data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&!data.sunOnHit&&!data.melonEnhanced&&!data.effectVariant&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&type==PROJECTILE_PEA&&FusionSplitProjectilePhaseValid(153,data.specialType,motion)&&
        (data.sourceShootByZombie41?(data.sourceFromType41==-1&&data.sourceMovingWay41==0&&!data.specialType&&data.damage==20&&(FusionUsesSource41Zombie(100)||FusionUsesSource41Zombie(130))):(data.damage==30&&data.sourceMovingWay41==(data.specialType==1?7:0)));
    if(data.sourceRevision41&&data.kind==154)return FusionUsesSource41Plant(1394)&&data.damage==60&&data.fireState==1&&data.lastTorchId&&data.lastTorchToken&&!data.sourceShootByZombie41&&!data.sunOnHit&&!data.melonEnhanced&&!data.effectVariant&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&type==PROJECTILE_FIREBALL&&FusionSplitProjectilePhaseValid(154,data.specialType,motion)&&data.sourceMovingWay41==(data.specialType==1?7:0);
    if(data.kind==127)
        return data.sourceRevision41&&FusionUsesSource41Plant(36)&&data.sourceFromType41==36&&data.sourceMovingWay41==0&&
            data.damage==20&&type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT&&
            !data.sunOnHit&&!data.specialType&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&
            !data.melonEnhanced&&!data.effectVariant&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&data.kind==155)return FusionUsesSource41Plant(1274)&&data.sourceFromType41==1274&&data.damage>=0&&data.sourceMovingWay41==0&&type==PROJECTILE_PUFF&&motion==MOTION_STRAIGHT&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&data.kind==9)
        return data.damage>=0&&type==PROJECTILE_PUFF&&SourcePuff41PhaseValid(data.sourceMovingWay41,motion==MOTION_STRAIGHT,motion==MOTION_PUFF,!data.specialType)&&
            !data.sunOnHit&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&!data.melonEnhanced&&!data.effectVariant&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&FindGeneratedKernel41(data.kind))
        return data.sourceMovingWay41==8&&data.damage>=0&&type==(FindGeneratedKernel41(data.kind)->butterCarrier?PROJECTILE_BUTTER:PROJECTILE_KERNEL)&&motion==MOTION_LOBBED&&
            !data.sunOnHit&&!data.specialType&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&!data.melonEnhanced&&
            !data.effectVariant&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(const auto* source=FindFusionSource41LobberProjectileProfile(data.kind))
        return FusionUsesSource41Plant(source->kind)&&FusionFindBullet(data.kind)&&
            FusionSource41LobberMetadataValid(data.kind,data.damage,data.sunOnHit,type)&&motion==MOTION_LOBBED&&
            !data.specialType&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&!data.isZombieBullet&&!data.hitLatched&&
            !data.umbrellaed&&!data.goldAttracted&&(data.kind==157?data.effectVariant<=1:!data.effectVariant)&&
            ((data.kind==172||data.kind==173)||!data.melonEnhanced);
    if(NativeMore269MetadataValid(data,type,motion))return true;
    if(FusionSource41SharedProjectile(data.kind))
        return FusionStraightProjectileMetadataValid(data.kind,type,data.damage,0) && !data.sunOnHit &&
            FusionSource41SharedProjectilePhaseValid(data.kind,data.specialType,motion) &&
            (data.kind!=175||(!data.specialType?(!data.sourceRevision41||data.sourceMovingWay41==0):
                (data.sourceRevision41&&data.sourceMovingWay41==(data.specialType==1?7:0)))) && !data.fireState && !data.lastTorchId && !data.lastTorchToken &&
            !data.melonEnhanced && !data.effectVariant && !data.isZombieBullet && !data.hitLatched &&
            !data.umbrellaed && !data.goldAttracted;

    if(data.sourceRevision41&&data.kind==14)return data.damage>=0&&(data.sourceFromType41==924||data.sourceFromType41==1026)&&
        FusionUsesSource41Plant(uint16_t(data.sourceFromType41))&&data.sourceMovingWay41==0&&NativeNew268ProjectileExtrasClear(data)&&
        !data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&type==PROJECTILE_PUFF&&motion==MOTION_STRAIGHT;
    if(data.kind==14)return FusionHypno269ProjectileMetadataValid(data.kind,data.damage,data.specialType)&&
        !data.sunOnHit&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&!data.melonEnhanced&&!data.effectVariant&&
        type==PROJECTILE_PUFF&&motion==MOTION_STRAIGHT;
    if((data.kind==75||data.kind==53)&&data.damage==300&&data.specialType==13)
        return data.sunOnHit==(data.kind==53?5:0)&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&
            !data.melonEnhanced&&!data.effectVariant&&type==PROJECTILE_CABBAGE&&motion==MOTION_LOBBED;
    if(data.sourceRevision41&&data.kind==152)return ((data.sourceFromType41==1455&&FusionUsesSource41Plant(1455)&&!data.sourceCapturedAttack41)||(data.sourceFromType41==-1&&FusionUsesSource41Plant(1303)&&data.sourceCapturedAttack41))&&NativeProjectileSource41FieldsValid(data)&&data.sourceMovingWay41==8&&data.damage>=0&&data.specialType==0&&(data.sourceBulletStatus41==0||data.sourceBulletStatus41==6)&&!data.sourceParentId41&&!data.sourceParentToken41&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.sourceShootByZombie41&&!data.umbrellaed&&!data.goldAttracted&&type==PROJECTILE_PEA&&motion==MOTION_LOBBED;
    if(data.sourceRevision41&&(data.kind==264||data.kind==265||data.kind==266||data.kind==267))return NativeProjectileSource41FieldsValid(data)&&data.sourceFromType41==((data.kind==264||data.kind==265)?1496:1499)&&FusionUsesSource41Plant(uint16_t(data.sourceFromType41))&&data.sourceMovingWay41==8&&data.sourceCapturedAttack41&&data.sourceParentId41&&data.sourceParentToken41&&data.damage>=0&&type==((data.kind==264||data.kind==265)?PROJECTILE_MELON:PROJECTILE_CABBAGE)&&motion==MOTION_LOBBED&&!data.specialType&&!data.sunOnHit&&!data.fireState&&!data.effectVariant&&!data.lastTorchId&&!data.lastTorchToken&&!data.isZombieBullet&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&data.kind==137)return NativeProjectileSource41FieldsValid(data)&&data.sourceMovingWay41==8&&((FusionUsesSource41Plant(1227)&&data.sourceFromType41==1227&&data.sourceCapturedAttack41&&data.sourceParentId41&&data.sourceParentToken41&&data.damage==0)||(((FusionUsesSource41Plant(1234)&&data.damage==5)||(FusionUsesSource41Plant(5004)&&data.damage==10))&&data.sourceFromType41==-1&&!data.sourceCapturedAttack41&&((data.sourceParentId41==0)==(data.sourceParentToken41==0))))&&type==PROJECTILE_CABBAGE&&motion==MOTION_LOBBED&&!data.specialType&&!data.sunOnHit&&!data.fireState&&!data.effectVariant&&!data.lastTorchId&&!data.lastTorchToken&&!data.isZombieBullet&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&data.kind==268)return NativeProjectileSource41FieldsValid(data)&&FusionUsesSource41Plant(1500)&&data.sourceFromType41==1500&&data.sourceMovingWay41==8&&data.sourceCapturedAttack41&&data.sourceParentId41&&data.sourceParentToken41&&data.damage>=0&&type==PROJECTILE_MELON&&motion==MOTION_LOBBED&&!data.specialType&&!data.sunOnHit&&!data.fireState&&!data.effectVariant&&!data.lastTorchId&&!data.lastTorchToken&&!data.isZombieBullet&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&SourceCactus4ProjectileOrigin41(data.sourceFromType41,data.kind))return
        FusionUsesSource41Plant(uint16_t(data.sourceFromType41))&&
        (data.sourceFromType41==904?!data.sourceCapturedAttack41&&!data.sourceParentId41&&!data.sourceParentToken41:data.sourceCapturedAttack41&&data.sourceParentId41&&data.sourceParentToken41)&&
        data.sourcePierceMaxHits41==(data.kind==100?1000000:data.kind==38||data.kind==102?3:1)&&
        ((data.specialType==0&&(data.sourceMovingWay41==0||data.sourceMovingWay41==4)&&motion==MOTION_STRAIGHT)||
         (SourceUltimateCactus4Kind41(uint16_t(data.sourceFromType41))&&data.specialType==7&&data.sourceMovingWay41==5&&motion==MOTION_STAR))&&
        NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.goldAttracted&&data.damage>=0&&type==PROJECTILE_SPIKE;
    if(data.sourceRevision41&&data.kind==198&&data.sourceFromType41!=975)return false;
    if(data.sourceRevision41&&(data.kind==34||data.kind==198||data.kind==35||data.kind==37||data.kind==234))return
        NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.goldAttracted&&data.damage>=0&&type==PROJECTILE_SPIKE&&
        ((data.specialType==6&&data.sourceMovingWay41==3&&motion==MOTION_HOMING)||
         (data.kind==37&&data.specialType==7&&data.sourceMovingWay41==5&&motion==MOTION_STAR)||
         ((data.kind==37||data.kind==234)&&data.specialType==0&&(data.sourceMovingWay41==0||data.sourceMovingWay41==4)&&motion==MOTION_STRAIGHT));
    if(data.sourceRevision41&&(data.kind==32||data.kind==115)&&data.damage>=0&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&type==PROJECTILE_PEA&&
       ((data.sourceFromType41==-1&&!data.sourceParentId41&&!data.sourceParentToken41&&(FusionUsesSource41Plant(941)||FusionUsesSource41Plant(1066)))||
        (data.kind==115&&data.sourceFromType41==5003&&FusionUsesSource41Plant(5003)))&&
       ((data.sourceMovingWay41==0&&!data.specialType&&motion==MOTION_STRAIGHT)||(data.sourceMovingWay41==2&&(data.specialType==4||data.specialType==5)&&motion==MOTION_THREEPEATER)||(data.sourceMovingWay41==15&&data.specialType==255&&motion==MOTION_LOBBED)))return true;
    if(data.sourceRevision41&&(data.kind==29||data.kind==115)&&data.sourceFromType41==1377)return FusionUsesSource41Plant(1377)&&data.damage==0&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&type==PROJECTILE_PEA&&((data.sourceMovingWay41==8&&data.specialType==0&&motion==MOTION_LOBBED)||(data.kind==115&&data.sourceMovingWay41==15&&data.specialType==255&&motion==MOTION_LOBBED));
    if(data.sourceRevision41&&data.kind==32)return NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&data.damage>=0&&data.sourceFromType41==-1&&type==PROJECTILE_PEA&&
        ((data.specialType==0&&data.sourceMovingWay41==0&&motion==MOTION_STRAIGHT)||((data.specialType==4||data.specialType==5)&&data.sourceMovingWay41==2&&motion==MOTION_THREEPEATER)||(data.specialType==255&&data.sourceMovingWay41==15&&motion==MOTION_LOBBED));
    if(data.sourceRevision41&&data.kind==29)return NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&data.damage>=0&&data.sourceFromType41==-1&&type==PROJECTILE_PEA&&
        ((data.specialType==0&&data.sourceMovingWay41==0&&motion==MOTION_STRAIGHT)||((data.specialType==4||data.specialType==5)&&data.sourceMovingWay41==2&&motion==MOTION_THREEPEATER));
    if(NativeWater268Metadata(data))return NativeNew268ProjectileExtrasClear(data)&&
        FusionWater268ProjectileMetadataValid(data.kind,data.damage,data.specialType)&&
        type==NativeProjectileMetadataType(data)&&motion==NativeProjectileMetadataMotion(data);
    if(SourceCactusSquashSpike41(data))return NativeProjectileSource41FieldsValid(data)&&NativeNew268ProjectileExtrasClear(data)&&data.damage>=0&&type==PROJECTILE_SPIKE&&motion==MOTION_LOBBED&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&SourceCannon41Projectile(data.kind))return NativeProjectileSource41FieldsValid(data)&&(data.kind!=187||data.sourceBulletStatus41==1)&&(data.kind==184?(FusionUsesSource41Plant(304)&&data.sourceFromType41==-1&&data.damage>=0):(data.damage==0&&SourceCapturedAttack41Origin(data.sourceFromType41,data.kind)))&&data.sourceMovingWay41==9&&data.specialType==14&&type==PROJECTILE_COBBIG&&motion==MOTION_LOBBED&&!data.fireState&&!data.sunOnHit&&!data.lastTorchId&&!data.lastTorchToken&&!data.melonEnhanced&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&(data.kind==73?data.effectVariant<=1:!data.effectVariant);
    if(data.sourceRevision41&&data.kind==85)return FusionUsesSource41Plant(915)&&NativeProjectileSource41FieldsValid(data)&&data.sourceFromType41==-1&&data.damage==0&&data.sourceNormalSpeed41>=6.f&&data.sourceMovingWay41==0&&!data.specialType&&type==PROJECTILE_KERNEL&&motion==MOTION_STRAIGHT&&NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(NativeCannon268Metadata(data))return !data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&
        FusionCannon268ProjectileMetadataValid(data.kind,data.damage,data.sunOnHit,data.specialType,data.effectVariant,data.melonEnhanced,type,motion);
    if(data.sourceRevision41&&data.kind==94)return NativeNew268ProjectileExtrasClear(data)&&
        FusionUsesSource41Plant(1177)&&data.sourceFromType41==1177&&data.damage==16&&type==PROJECTILE_PEA&&
        ((data.specialType==16&&data.sourceMovingWay41==12&&motion==MOTION_HOMING)||
         (data.specialType==2&&data.sourceMovingWay41==5&&motion==MOTION_STAR));
    if(data.kind==89||data.kind==94)return NativeNew268ProjectileExtrasClear(data)&&
        type==PROJECTILE_PEA&&FusionChomper268ProjectileMetadataValid(data.kind,data.damage,data.specialType)&&
        (data.kind==89?motion==MOTION_STRAIGHT:data.specialType==16?motion==MOTION_HOMING:motion==MOTION_STAR);
    if(data.sourceRevision41&&data.kind>=4&&data.kind<=6&&data.sourceFromType41==1013)return FusionUsesSource41Plant(1013)&&data.sourceMovingWay41==10&&data.damage==80&&type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT&&data.specialType==1&&!data.sunOnHit&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&!data.melonEnhanced&&!data.effectVariant&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if(data.sourceRevision41&&data.kind==4&&data.sourceFromType41==1452)return FusionUsesSource41Plant(1452)&&data.sourceMovingWay41==10&&data.damage>=0&&type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT&&data.specialType==1&&!data.sunOnHit&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&!data.melonEnhanced&&!data.effectVariant&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted;
    if (data.kind==4 || data.kind==5 || data.kind==6)
        return (!data.sourceRevision41||(FusionUsesSource41Plant(1011)&&data.kind==4&&data.sourceFromType41==1011&&data.sourceMovingWay41==10))&&data.damage==80 && !data.sunOnHit && data.specialType==1 && !data.fireState &&
            !data.lastTorchId && !data.lastTorchToken && !data.melonEnhanced && !data.effectVariant &&
            type==PROJECTILE_PEA && motion==MOTION_STRAIGHT;
    if ((data.kind>=61&&data.kind<=64)||data.kind==71||data.kind==75||data.kind==86)
    {
        if(data.specialType||data.fireState||data.lastTorchId||data.lastTorchToken||
            (data.melonEnhanced&&!(data.kind>=61&&data.kind<=64)&&data.kind!=71&&data.kind!=86)||
            (data.kind==71?data.effectVariant>1:data.kind==75?
                (data.effectVariant>1||data.damage!=(data.effectVariant?160:80)):data.effectVariant!=0))return false;
        return motion==MOTION_LOBBED&&FusionLobberProjectileMetadataValid(data.kind,data.damage,data.sunOnHit,type);
    }
    if (data.kind == 12 || data.kind == 28)
        return !data.lastTorchId && !data.lastTorchToken && !data.melonEnhanced && !data.effectVariant &&
            FusionFireActionProjectileMetadataValid(data.kind,data.damage,data.sunOnHit,data.specialType,data.fireState,type,motion);
    const bool batchShot = data.kind == 3 || data.kind == 23 || data.kind == 38 || data.kind == 40 || data.kind == 100 ||
        (data.kind==39&&data.damage==40) || data.kind == 11 || data.kind == 90 || data.kind == 46 || data.kind == 92 ||
        data.kind == 95 || data.kind == 102 || ((data.kind == 0 || data.kind == 15 || data.kind == 97) && data.specialType >= 15);
    if (batchShot)
    {
        if (data.melonEnhanced || data.effectVariant > 1 || (data.effectVariant &&
            data.kind!=23&&data.kind!=38&&data.kind!=40&&(data.kind != 0 || !data.fireState))) return false;
        if(data.kind==23&&data.damage!=(data.effectVariant?1800:300))return false;
        if (data.fireState)
            return data.kind == 0 && type == PROJECTILE_FIREBALL &&
                FusionShooterBatchProjectileMetadataValid(data.kind,20,0,data.specialType,PROJECTILE_PEA,motion) &&
                FusionFireProjectileMetadataValid(data.kind,data.damage,data.sunOnHit,data.fireState,
                    data.lastTorchId,data.lastTorchToken,type,data.effectVariant == 1);
        return ((!data.lastTorchId && !data.lastTorchToken) ||
            ((data.kind == 15 || data.kind == 97) && data.lastTorchId && data.lastTorchToken)) &&
            FusionShooterBatchProjectileMetadataValid(data.kind,data.damage,data.sunOnHit,data.specialType,type,motion);
    }
    if ((data.kind == 15 || data.kind == 97) &&
        (data.specialType == kFusionThreeUpper || data.specialType == kFusionThreeLower))
        return !data.fireState && data.lastTorchId && data.lastTorchToken && !data.melonEnhanced && !data.effectVariant &&
            motion == MOTION_THREEPEATER && FusionFireProjectileMetadataValid(data.kind,data.damage,data.sunOnHit,0,
                data.lastTorchId,data.lastTorchToken,type);
    if (data.kind == 37 || data.kind == 39)
        return !data.fireState && !data.lastTorchId && !data.lastTorchToken && !data.melonEnhanced && !data.effectVariant &&
            FusionRecipientProjectileMetadataValid(data.kind,data.damage,data.sunOnHit,data.specialType,type,motion);
    if (data.melonEnhanced && (data.kind != 59 && data.kind != 60 && data.kind != 66 &&
        data.kind != 67 && data.kind != 70 && data.kind != 81 && data.kind != 82)) return false;
    if (data.kind == 13 ? data.effectVariant > 6 :
        data.kind == 0 && data.fireState ? data.effectVariant > 1 : data.effectVariant != 0) return false;
    const bool batch = data.kind == 13 || (data.kind == 9 && motion == MOTION_STRAIGHT) ||
        (data.kind == 0 && (data.specialType == kFusionThreeUpper || data.specialType == kFusionThreeLower));
    if (batch && data.kind == 0 && data.fireState)
        return !data.melonEnhanced && motion == MOTION_THREEPEATER &&
            FusionFireProjectileMetadataValid(data.kind,data.damage,data.sunOnHit,data.fireState,
                data.lastTorchId,data.lastTorchToken,type,data.effectVariant == 1);
    if (batch)
        return !data.fireState && !data.lastTorchId && !data.lastTorchToken && !data.melonEnhanced &&
            type == (data.kind == 0 ? PROJECTILE_PEA : PROJECTILE_PUFF) &&
            FusionBatchProjectileMetadataValid(data.kind,data.damage,data.sunOnHit,data.specialType,data.effectVariant,motion);
    if (data.kind == 9 && motion != MOTION_PUFF) return false;
    if ((data.kind == 2 || data.kind == 8) && motion != MOTION_STRAIGHT) return false;
    if (!FusionFireProjectileMetadataValid(data.kind,data.damage,data.sunOnHit,data.fireState,
        data.lastTorchId,data.lastTorchToken,type,data.kind == 0 && data.effectVariant == 1)) return false;
    if(data.kind==105||data.kind==108||data.kind==109)
        return ((data.specialType==0||data.specialType==2)&&motion==MOTION_STRAIGHT)||
            (data.specialType==1&&motion==MOTION_BACKWARDS)||
            ((data.specialType==kFusionThreeUpper||data.specialType==kFusionThreeLower)&&motion==MOTION_THREEPEATER);
    if (FindFusionStraightProjectileProfile(data.kind))
        return FusionSplitProjectilePhaseValid(data.kind,data.specialType,motion);
    return !data.specialType && (!FindFusionLobberProjectileProfile(data.kind) || motion == MOTION_LOBBED);
}
inline bool NativeStar269MetadataValid(const NativeProjectileData& d,ProjectileType type,ProjectileMotion motion,
    const NativeStar269ProjectileState* state=nullptr)
{
    if(state&&!NativeSourceStarHitFilterLists41Valid(*state,d.sourceRevision41))return false;
    if(!d.sourceRevision41&&(SourceUltimateTorchStar41(d.kind)||d.kind==249||d.kind==189||d.kind==250||d.kind==251))return false;
    if(d.sourceRevision41&&d.kind==249){
        const bool initial=d.sourceMovingWay41==5&&d.specialType==2||d.sourceMovingWay41==6&&d.specialType==9;
        const bool orbit=state&&state->ownerId&&d.sourceMovingWay41==11&&d.specialType==10;
        const bool tracking=d.sourceMovingWay41==3&&d.specialType==6;
        return FusionUsesSource41Plant(311)&&NativeProjectileSource41FieldsValid(d)&&d.sourceFromType41==311&&d.sourceCapturedAttack41&&d.damage>=0&&
          ((d.lastTorchId==0)==(d.lastTorchToken==0))&&!d.sunOnHit&&!d.fireState&&!d.melonEnhanced&&!d.effectVariant&&!d.sourceUnmodifiedDamage369&&
          !d.isZombieBullet&&!d.sourceShootByZombie41&&!d.sourceParentId41&&!d.sourceParentToken41&&!d.hitLatched&&!d.umbrellaed&&
          type==PROJECTILE_STAR&&(initial||orbit||tracking)&&motion==(tracking?MOTION_HOMING:MOTION_STAR)&&
          (!state||NativeStar269ProjectileStateValid(d.kind,d.specialType,*state,true));
    }
    if(d.sourceRevision41&&(SourceUltimateTorchStar41(d.kind)||SourceUltimateStarClass41(d.kind))){
        const bool initial=d.sourceMovingWay41==5&&d.specialType==2||d.sourceMovingWay41==6&&d.specialType==9;
        const bool orbit=state&&state->ownerId&&d.sourceMovingWay41==11&&d.specialType==10;
        const bool tracking=d.sourceMovingWay41==3&&d.specialType==6;
        return FusionUsesSource41Plant(948)&&NativeProjectileSource41FieldsValid(d)&&d.sourceCapturedAttack41&&d.damage>=0&&
         (!SourceUltimateTorchStar41(d.kind)||d.lastTorchId&&d.lastTorchToken)&&!d.sunOnHit&&!d.fireState&&!d.melonEnhanced&&(d.kind==189?d.effectVariant<=1:!d.effectVariant)&&
         !d.sourceUnmodifiedDamage369&&!d.isZombieBullet&&!d.sourceShootByZombie41&&((d.sourceFromType41==909&&d.kind==49&&FusionUsesSource41Plant(909))||(!d.sourceParentId41&&!d.sourceParentToken41))&&!d.hitLatched&&!d.umbrellaed&&
         type==PROJECTILE_STAR&&(initial||orbit||tracking)&&motion==(tracking?MOTION_HOMING:MOTION_STAR)&&(!state||NativeStar269ProjectileStateValid(d.kind,d.specialType,*state,d.sourceRevision41));
    }
    if(NativeSourceHamburger243ProjectileTuple41(d)&&d.kind==39)return NativeProjectileMetadataValidClassRaw41(d,type,motion)&&(!state||NativeStar269ProjectileStateValid(d.kind,d.specialType,*state,d.sourceRevision41));
    if(d.kind==146){
        const bool initial=d.sourceMovingWay41==5&&d.specialType==2||d.sourceMovingWay41==6&&d.specialType==9;
        const bool orbit=state&&state->ownerId&&d.sourceMovingWay41==11&&d.specialType==10;
        const bool tracking=d.sourceMovingWay41==3&&d.specialType==6;
        return FusionUsesSource41Plant(1198)&&d.sourceRevision41&&d.sourceFromType41==1198&&d.sourceCapturedAttack41&&NativeProjectileSource41FieldsValid(d)&&d.damage>=0&&
            !d.fireState&&!d.lastTorchId&&!d.lastTorchToken&&!d.sunOnHit&&!d.melonEnhanced&&!d.effectVariant&&!d.isZombieBullet&&!d.hitLatched&&!d.umbrellaed&&
            type==PROJECTILE_STAR&&(initial||orbit||tracking)&&motion==(tracking?MOTION_HOMING:MOTION_STAR)&&(!state||NativeStar269ProjectileStateValid(d.kind,d.specialType,*state,d.sourceRevision41));
    }
    if(d.sourceUnmodifiedDamage369){NativeProjectileData raw;return NormalizeNativeTravelProjectile369(d,raw)&&NativeStar269MetadataValid(raw,type,motion,state);}
    if(d.sourceCapturedAttack41){NativeProjectileData shape;return NormalizeNativeCapturedAttack41(d,shape)&&NativeStar269MetadataValid(shape,type,motion,state);}

    if(d.kind==243&&!d.sourceRevision41)return false;
    if(state&&state->backwardShot41&&!d.sourceRevision41)return false;
    if(d.sourceRevision41&&SourceStar41CoreProjectile(d.kind)){
        const bool initial=(d.sourceMovingWay41==5&&d.specialType==2)||(d.sourceMovingWay41==6&&d.specialType==9);
        const bool orbit=state&&state->ownerId&&d.sourceMovingWay41==11&&d.specialType==10;
        const bool tracking=(state||d.kind==104)&&d.sourceMovingWay41==3&&d.specialType==6;
        if(!initial&&!orbit&&!tracking)return false;
    }
    if(d.kind==104)return d.sourceRevision41&&FusionUsesSource41Plant(1197)&&(d.damage==40||state&&state->accelerated&&d.damage>=0)&&d.fireState==1&&d.lastTorchId&&d.lastTorchToken&&!d.sunOnHit&&!d.melonEnhanced&&!d.effectVariant&&!d.isZombieBullet&&!d.hitLatched&&!d.umbrellaed&&type==PROJECTILE_STAR&&motion==(d.specialType==6?MOTION_HOMING:MOTION_STAR)&&(!state||NativeStar269ProjectileStateValid(d.kind,d.specialType,*state,d.sourceRevision41));
    const int maximum=d.kind==49?400:120;
    if(!FusionStar269ProjectileClass(d.kind)||type!=PROJECTILE_STAR||d.damage<0||(!d.sourceRevision41&&d.damage>(state&&state->accelerated?maximum*3:maximum))||
        d.sunOnHit||d.fireState||d.lastTorchId||d.lastTorchToken||d.melonEnhanced||d.isZombieBullet||d.hitLatched||d.umbrellaed||
        (d.effectVariant&&(d.kind==48||d.kind==49?d.effectVariant!=4:d.kind!=40||d.effectVariant!=1)))return false;
    if(state)
        return NativeStar269ProjectileStateValid(d.kind,d.specialType,*state,d.sourceRevision41)&&
            motion==(d.specialType==6?MOTION_HOMING:MOTION_STAR)&&
            (d.specialType==0||d.specialType==1||d.specialType==2||d.specialType==9||d.specialType==6||d.specialType==10);
    return motion==MOTION_STAR&&(d.specialType==0||d.specialType==1||d.specialType==2||d.specialType==9);
}
inline bool NativeDay273ProjectileMetadataValid(const NativeProjectileData& data,
    ProjectileType type,ProjectileMotion motion)
{
    if(data.kind==15&&(!data.sourceRevision41||!data.sourceShootByZombie41||data.sourceFromType41!=-1||
        data.sourceMovingWay41!=(data.specialType==9?6:0)))return false;
    return FusionDayZombie273ProjectileTuple(data.kind,data.damage,data.specialType,data.isZombieBullet)&&
        type==PROJECTILE_PEA&&motion==(data.specialType==9?MOTION_BACKWARDS:MOTION_STRAIGHT)&&
        NativeNew268ProjectileExtrasClear(data)&&!data.umbrellaed&&!data.goldAttracted&&
        (!data.hitLatched||data.isZombieBullet);
}
inline bool NativeProjectileMetadataValidClassSchema41(const NativeProjectileData&,ProjectileType,ProjectileMotion,const NativeStar269ProjectileState* star=nullptr);
inline bool NativeProjectileMetadataValidCore(const NativeProjectileData&data,ProjectileType type,ProjectileMotion motion,const NativeStar269ProjectileState*star=nullptr)
{
 if(!NativeSourceProjectileNeedsClassSchema41(data))return NativeProjectileMetadataValidClassRaw41(data,type,motion);
 if(!NativeProjectileSource41FieldsValid(data)||data.damage<0||type!=NativeProjectileMetadataType(data)||motion!=NativeProjectileMetadataMotion(data))return false;
 if(data.sourcePeaFumeBoosts41){auto base=data;base.damage=data.sourcePeaFumeBaseDamage41;base.sourcePeaFumeBoosts41=0;base.sourcePeaFumeBaseDamage41=0;return NativeProjectileMetadataValidCore(base,type,motion,star);}
 // This disjunction is a class-payload SHAPE schema. No projected report/way is
 // ever assigned to a live projectile, callback, source clock or wire record.
 const auto accepts=[&](int report,uint8_t way,bool inheritedTorch){
  const auto shape=NativeSourceProjectileClass41Shape(data,report,way,inheritedTorch);
  const auto carrier=FusionStar269ProjectileClass(shape.kind)?(shape.specialType==6?MOTION_HOMING:MOTION_STAR):NativeProjectileMetadataMotion(shape);
  return NativeProjectileMetadataValidClassSchema41(shape,type,carrier,star);
 };
 // Exact new NULL-owner/report927 and958 factory tuples need their ACTUAL
 // report even when no captured-origin dictionary entry is involved.
 for(uint8_t way:sourceBulletClass41WitnessWays)for(bool inheritedTorch:{true,false})if(accepts(data.sourceFromType41,way,inheritedTorch))return true;
 for(int report:SourceBulletClass41Reports(data.kind))for(uint8_t way:sourceBulletClass41WitnessWays)for(bool inheritedTorch:{true,false}){
  const auto shape=NativeSourceProjectileClass41Shape(data,report,way,inheritedTorch);
  // Factory Star carriers remain STAR/HOMING even when a witness way is a
  // runtime physical mode. This copy validates class shape, never live motion.
  const auto carrier=FusionStar269ProjectileClass(shape.kind)?(shape.specialType==6?MOTION_HOMING:MOTION_STAR):NativeProjectileMetadataMotion(shape);
  if(NativeProjectileMetadataValidClassSchema41(shape,type,carrier,star))return true;
 }
 return false;
}
inline bool NativeProjectileMetadataValidClassSchema41(const NativeProjectileData& data,
    ProjectileType type,ProjectileMotion motion,const NativeStar269ProjectileState* star)
{
    if(data.sourceRevision41&&data.kind==247)return !star&&NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(data.sourceRevision41&&(SourceUltimateTorchStar41(data.kind)||SourceUltimateStarClass41(data.kind)||data.kind==249))return NativeStar269MetadataValid(data,type,motion,star);
    if(!star&&NativeSourceUltimateTorchFlatTuple41(data,type,motion))return true;
    if(!star&&data.sourceRevision41&&(data.kind==98||data.kind==99))return NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(!star&&(NativeSourceSolarLunar41Tuple(data)||NativeSourceCabbageCannon41Tuple(data)))return NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(!star&&NativeCabbageFume1369Copy41(data))return NativeProjectileMetadataValidClassRaw41(data,type,motion);

    if(NativeSourceUltimateGatling927ProjectileTuple41(data))return NativeProjectileMetadataValidClassRaw41(data,type,motion)&&!star;
    if(NativeSourceUltimateCattail958ProjectileTuple41(data))return NativeProjectileMetadataValidClassRaw41(data,type,motion)&&!star;
    if(NativeSourceUltimateFume24Tuple41(data))return NativeProjectileMetadataValidClassRaw41(data,type,motion)&&!star;
    if(NativeSourceHamburger243ProjectileTuple41(data))return NativeProjectileMetadataValidClassRaw41(data,type,motion)&&(!star||(data.kind==39&&NativeStar269ProjectileStateValid(data.kind,data.specialType,*star,data.sourceRevision41)));
    if(!star&&NativeSourceWaterPea343Tuple41(data))return NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(!star&&SourceCactusSquashSpike41(data))return NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(!star&&data.sourceRevision41&&data.kind==152)return NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(!star&&data.sourceRevision41&&data.kind==146)return NativeStar269MetadataValid(data,type,motion);
    if(!star&&data.sourceRevision41&&data.kind==89)return NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(!star&&data.sourceRevision41&&data.kind==3&&data.sourceFromType41==903)return NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(!star&&data.sourceRevision41&&data.kind==92&&data.sourceFromType41==1170)return NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(!star&&data.sourceRevision41&&data.sourceFromType41==312&&(data.kind==261||data.kind==262))return NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(!star&&data.sourceRevision41&&data.kind==240&&data.sourceFromType41==309)return NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(!star&&NativeSourceTowerFlat41Tuple(data))return NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(!NativeProjectileSource41FieldsValid(data))return false;
    if(data.sourcePeaFumeBoosts41){if(!NativeProjectileSource41FieldsValid(data))return false;auto base=data;base.damage=data.sourcePeaFumeBaseDamage41;base.sourcePeaFumeBoosts41=0;base.sourcePeaFumeBaseDamage41=0;return NativeProjectileMetadataValidClassSchema41(base,type,motion,star);}
    if(!star&&data.sourceRevision41&&(data.kind==256||data.kind==114||(data.kind==11&&data.sourceFromType41==-1)))return !data.sourceCapturedAttack41&&!data.sourceUnmodifiedDamage369&&!data.sourceSteelAttack370&&!data.sourceSteelFactor370&&!data.sourceSteelHits370&&NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(!star&&data.sourceRevision41&&data.kind==209)return NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(!star&&data.sourceRevision41&&data.kind==233)return NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(!star&&data.sourceRevision41&&(SourceShooterGrowth3ProjectileOrigin41(data.sourceFromType41,data.kind)||
       data.sourceFromType41==960&&data.kind==182||data.sourceFromType41==235&&(data.kind==130||data.kind==131)||
       (data.sourceFromType41==901||data.sourceFromType41==939)&&data.kind==3))return NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(!star&&data.sourceRevision41&&SourceShooterGraphLeafProjectileOrigin41(data.sourceFromType41,data.kind))return NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(!star&&data.sourceRevision41&&(data.kind==12||(data.kind==2&&(data.sourceMovingWay41==10||data.sourceMovingWay41==16))||data.kind==171||data.kind==210||data.kind==129||data.kind==208||
       data.kind==18&&data.sourceFromType41==987||(data.kind==1||data.kind==3)&&data.sourceShootByZombie41))return NativeProjectileMetadataValidClassRaw41(data,type,motion);
    if(!star&&NativeSourceSnowBall41Metadata(data,type,motion))return true;
    if(!star&&NativeSourceSpruce41Metadata(data,type,motion))return true;
    if(data.sourceUnmodifiedDamage369){NativeProjectileData raw;return NormalizeNativeTravelProjectile369(data,raw)&&NativeProjectileMetadataValidClassSchema41(raw,type,motion,star);}
    if(data.sourceRevision41&&(data.kind==101||data.kind==224))return false;
    if(!star&&NativeDay273ProjectileMetadataValid(data,type,motion))return true;
    if(data.kind==101)return !star&&NativeNew268ProjectileExtrasClear(data)&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&FusionSnowBall363Metadata(data.kind,data.damage,data.specialType,type,motion);
    if(data.sourceRevision41&&data.kind==91)return type==PROJECTILE_SPIKE&&data.damage>=0&&!data.isZombieBullet&&data.sourceFromType41==926&&NativeNew268ProjectileExtrasClear(data)&&!data.sunOnHit&&!data.fireState&&!data.melonEnhanced&&!data.effectVariant&&
       ((data.sourceMovingWay41==3&&data.specialType==6&&motion==MOTION_HOMING)||((data.sourceMovingWay41==0||data.sourceMovingWay41==11)&&!data.specialType&&motion==MOTION_STRAIGHT));
    if(data.kind==91)return type==PROJECTILE_SPIKE&&motion==(data.specialType==6?MOTION_HOMING:MOTION_STRAIGHT)&&
        (data.specialType==0||data.specialType==6||data.specialType==10)&&
        (data.damage==160||data.damage==480||data.damage==800)&&
        NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&!star;
    if(data.sourceRevision41&&(data.kind==2||data.kind==232))return data.damage>=0&&type==PROJECTILE_PEA&&motion==MOTION_STRAIGHT&&
        data.sourceMovingWay41==1&&!data.specialType&&!data.sunOnHit&&!data.fireState&&!data.melonEnhanced&&!data.effectVariant&&
        !data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&!star&&
        (data.kind==232?(data.lastTorchId&&data.lastTorchToken):(!data.lastTorchId&&!data.lastTorchToken));
    if(data.sourceRevision41&&data.kind==30)return (FusionUsesSource41Plant(1056)||FusionUsesSource41Plant(1430))&&data.damage>=0&&data.sourceFromType41==-1&&
        data.fireState==1&&data.lastTorchId&&data.lastTorchToken&&!data.sunOnHit&&!data.melonEnhanced&&!data.effectVariant&&
        !data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&!star&&type==PROJECTILE_PEA&&
        ((data.specialType==0&&data.sourceMovingWay41==0&&motion==MOTION_STRAIGHT)||
         ((data.specialType==4||data.specialType==5)&&data.sourceMovingWay41==2&&motion==MOTION_THREEPEATER));
    if(data.kind==30)return FusionLastPlants269KelpProjectileValid(data.kind,data.damage,data.specialType)&&
        type==PROJECTILE_PEA&&motion==(data.specialType==2?MOTION_STAR:MOTION_STRAIGHT)&&
        data.fireState==1&&data.lastTorchId&&data.lastTorchToken&&!data.sunOnHit&&!data.melonEnhanced&&
        !data.effectVariant&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&!star;
    // Source KelpTorch's way2 keeps its actual planar STAR body and source stamp.
    if(data.specialType==2&&motion==MOTION_STAR&&data.lastTorchId&&data.lastTorchToken&&
        !data.sunOnHit&&!data.melonEnhanced&&!data.effectVariant&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&!data.goldAttracted&&!star&&
        ((data.kind==0&&((!data.fireState&&data.damage==20&&type==PROJECTILE_PEA)||(data.fireState==1&&data.damage==40&&type==PROJECTILE_FIREBALL)))||
         (data.kind==10&&data.fireState==1&&data.damage==40&&type==PROJECTILE_FIREBALL)))return true;
    if(data.kind==51&&data.sourceRevision41)return FusionUsesSource41Plant(249)&&data.sourceFromType41==249&&data.damage>=0&&!data.fireState&&!data.sunOnHit&&!data.lastTorchId&&!data.lastTorchToken&&!data.melonEnhanced&&!data.effectVariant&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed&&type==PROJECTILE_PEA&&motion==MOTION_STAR&&((data.specialType==2&&data.sourceMovingWay41==5)||(data.specialType==9&&data.sourceMovingWay41==6));
    if(data.kind==51||(data.kind==8&&data.specialType==16&&data.effectVariant==3))
        return FusionRemainingLeaves269ProjectileValid(data.kind,data.damage,data.specialType,data.effectVariant,type,motion)&&
            !data.goldAttracted&&!data.isZombieBullet&&!data.sunOnHit&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&
            !data.melonEnhanced&&!data.umbrellaed&&!data.hitLatched;
    if(data.goldAttracted)
    {
        auto original=data;original.goldAttracted=false;
        if(star&&(data.specialType==6||data.specialType==10))
            return NativeProjectileMetadataValidClassSchema41(original,type,motion,star);
        if((data.specialType!=4&&data.specialType!=5)||motion!=MOTION_THREEPEATER||!FusionGoldMagnet269Planar(type,motion))return false;
        original.specialType=0;
        if(star)return NativeStar269MetadataValid(original,type,MOTION_STAR,star);
        return NativeProjectileMetadataValidClassSchema41(original,type,NativeProjectileMetadataMotion(original))||
            (original.kind==9&&NativeProjectileMetadataValidClassSchema41(original,type,MOTION_PUFF));
    }
    if(star)return NativeStar269MetadataValid(data,type,motion,star);
    if(data.kind==3)return NativeNew268ProjectileExtrasClear(data)&&(!data.hitLatched||data.isZombieBullet)&&!data.umbrellaed&&!data.goldAttracted&&
        (FusionSuperCherryProjectileMetadataValid(data.kind,data.damage,data.specialType,data.isZombieBullet,type,motion)||
         FusionCatapultCherry343MetadataValid(data.kind,data.damage,data.specialType,data.isZombieBullet,type,motion));
    if(data.kind==37&&(data.specialType==8||data.specialType==12))return type==PROJECTILE_SPIKE&&motion==(data.specialType==12?MOTION_STAR:MOTION_STRAIGHT)&&data.damage==20&&
        NativeNew268ProjectileExtrasClear(data)&&!data.isZombieBullet&&!data.hitLatched&&!data.umbrellaed;
    if(data.kind==58)
        return data.specialType==13&&data.damage==60&&data.isZombieBullet&&!data.umbrellaed&&
            !data.sunOnHit&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&
            !data.melonEnhanced&&!data.effectVariant&&type==PROJECTILE_BASKETBALL&&motion==MOTION_LOBBED;
    if(data.kind==59&&data.specialType==13)
        return !data.isZombieBullet&&!data.sunOnHit&&!data.fireState&&!data.lastTorchId&&!data.lastTorchToken&&
            !data.melonEnhanced&&!data.effectVariant&&type==PROJECTILE_MELON&&motion==MOTION_LOBBED&&
            (data.umbrellaed?(data.damage==140||data.damage==280):(data.damage==80||data.damage==160));
    if(data.isZombieBullet||data.hitLatched)return false;
    if(data.umbrellaed)
    {
        if((!FindFusionLobberProjectileProfile(data.kind)&&!FindFusionSource41LobberProjectileProfile(data.kind))||motion!=MOTION_LOBBED||data.damage<0)return false;
        // Source int damage truncates after the one-shot float multiplier1.75.
        // Reconstruct its only possible integer input, then validate the full
        // original family contract. Unrelated kinds cannot claim this flag.
        const int64_t base=(static_cast<int64_t>(data.damage)*4+6)/7;
        if(base>(std::numeric_limits<int>::max)()||base*7/4!=data.damage)return false;
        auto original=data;original.damage=static_cast<int>(base);original.umbrellaed=false;
        return NativeProjectileMetadataValidClassRaw41(original,type,motion);
    }
    const bool newShot=data.kind==7||data.kind==36||data.kind==47||data.kind==87||data.kind==93||
        data.kind==98||data.kind==99||(data.kind==11&&data.effectVariant==1)||
        (data.kind==28&&data.specialType!=1);
    if(newShot)
        return !data.sunOnHit&&!data.melonEnhanced&&((data.lastTorchId==0)==(data.lastTorchToken==0))&&
            FusionShooter267ProjectileMetadataValid(data.kind,data.damage,data.specialType,data.fireState,
                data.effectVariant,type,motion);
    return NativeProjectileMetadataValidClassRaw41(data,type,motion);
}
// Constructor-class payload schema: actual shared SetBullet/SetDamage can create
// these class defaults independently of any particular producer's nominal raw.
// Real mutable typed fields still pass NativeProjectileSource41FieldsValid.
inline bool NativeSourceFreshBulletClass41CtorValid(const NativeProjectileData&d,ProjectileType type,ProjectileMotion motion,const NativeStar269ProjectileState*star)
{
 if(!d.sourceRevision41||!FusionUsesSource41Plant(313)||!FindSourceFreshBulletCtor41(d.kind)||!NativeProjectileSource41FieldsValid(d)||d.damage<0||
  !SourceFreshBulletCtorMax41Valid(d.kind,d.sourcePierceMaxHits41)||d.sourceShootByZombie41||d.isZombieBullet||d.sunOnHit||d.fireState||d.melonEnhanced||
  d.umbrellaed||d.hitLatched||d.sourceAttributeCount41||d.sourceBulletStatus41||d.sourceUnmodifiedDamage369||d.sourceSteelAttack370||d.sourceSteelFactor370||d.sourceSteelHits370)return false;
 const bool initializing=!d.sourceCapturedAttack41&&d.sourceFromType41==-1&&!d.sourceParentId41&&!d.sourceParentToken41&&!d.lastTorchId&&!d.lastTorchToken&&d.damage==0;
 if(!initializing&&!d.sourceCapturedAttack41)return false;
 if(d.effectVariant>(d.kind==13?6:d.kind==189?1:0))return false;
 if(d.kind!=145&&d.sourceRogueStatus41)return false;
 const uint8_t way=d.sourceMovingWay41;
 const uint8_t special=way==3||way==12?6:way==5?2:way==6?9:way==7?1:way==11?10:way==16?15:0;
 if(d.specialType!=special||type!=NativeProjectileMetadataType(d)||motion!=NativeProjectileMetadataMotion(d))return false;
 if(FusionStar269ProjectileClass(d.kind))return star?(NativeSourceStarHitFilterLists41Valid(*star,true)&&NativeStar269ProjectileStateValid(d.kind,d.specialType,*star,true)):initializing;
 return !star;
}
inline bool NativeProjectileMetadataValidOriginal41(const NativeProjectileData&data,ProjectileType type,ProjectileMotion motion,const NativeStar269ProjectileState*star=nullptr)
{
 if(!NativeSourceProjectileNeedsClassSchema41(data))return NativeProjectileMetadataValidClassSchema41(data,type,motion,star);
 if(star&&!NativeStar269ProjectileStateValid(data.kind,data.specialType,*star,data.sourceRevision41))return false;
 // Keep actual factory carriers (e.g. rear Star/MOTION_STAR) valid. The
 // runtime mover reads current Source way; no class or source payload changes.
 if(NativeProjectileMetadataValidClassSchema41(data,type,motion,star))return true;
 return NativeProjectileMetadataValidCore(data,type,motion,star);
}

inline bool NativeProjectileMetadataValid(const NativeProjectileData&data,ProjectileType type,ProjectileMotion motion,const NativeStar269ProjectileState*star=nullptr)
{
 if(NativeProjectileMetadataValidOriginal41(data,type,motion,star))return true;
 return NativeSourceFreshBulletClass41CtorValid(data,type,motion,star);
}

}
#endif
