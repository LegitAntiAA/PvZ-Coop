#ifndef LAWN_FUSION_NATIVE_SHOOTER_BATCH_H
#define LAWN_FUSION_NATIVE_SHOOTER_BATCH_H

#include "FusionShooterBatchRules.h"
#include <array>
#include "FusionSourceGatling41Rules.h"
#include "FusionSourceThreeGatling1271_41Rules.h"
#include "FusionSourceNutGatling1423_41Rules.h"
#include "FusionSourceBloverGatling41Rules.h"
#include "FusionSourcePeaMineGatling41Rules.h"
#include "FusionSourceGloomGatling41Rules.h"
#include "FusionSourceSPThree41Rules.h"
#include "FusionSourceGatlingLeaves41Rules.h"
#include "../../SexyAppFramework/Rect.h"
class Board;
class Plant;
class Projectile;
class Zombie;

namespace LawnFusion
{
struct NativePlant41Key;
struct NativePlantData;
struct SourceAttackTimelinePose41;
Projectile* EmitNativeSourcePeaMine1007Shot41(const NativePlant41Key&,int raw,float x,float y,float angle,uint8_t way,bool allocated=false);
bool NativeSourcePeaMine1007Shootable41(Plant*);
bool IsNativeSourcePotatoPuff1170_41(const Plant*);
bool InitializeNativeSourcePotatoPuff1170_41(Plant*);
bool UpdateNativeSourcePotatoPuff1170_41(Plant*);
void NativeSourcePotatoPuff1170Removing41(Plant*,int reason);
bool GetNativeSourcePotatoPuff1170Pose41(const Plant*,SourceAttackTimelinePose41&);
Projectile* CreateNativeSourceThreeSpikeShot41(Plant*,float x,float y,int row,uint8_t way);
struct SourceAttackTimelinePose41;
bool IsNativeSourceShooter33Plant41(const Plant*);
bool SetNativeSourceMagicSnowUpgrade1021_41(Board*);
bool RestoreNativeSourceShooter33Clock41(Plant*);
void NativeSourceShooter33HealthChanged41(Plant*);
bool GetNativeSourceShooter33Pose41(const Plant*,SourceAttackTimelinePose41&,bool& additive,float& layerWeight);
bool IsNativeSourceGatlingLeaf41(const Plant*);
bool UpdateNativeSourceGatlingLeaf41(Plant*);
bool GetNativeSourceGatlingLeaf41Pose(const Plant*,SourceAttackTimelinePose41&);
bool IsNativeSourceSPThree41(const Plant*);
bool UpdateNativeSourceSPThree41(Plant*);
bool GetNativeSourceSPThree41Pose(const Plant*,SourceAttackTimelinePose41&);
void NativeSourceSPThree41Removing(Plant*,int reason);
bool IsNativeSourceGloomGatling41(const Plant*);
bool UpdateNativeSourceGloomGatling41(Plant*);
bool GetNativeSourceGloomGatling41Pose(const Plant*,SourceAttackTimelinePose41&);
// Actual Bullet.shootingfloat316 on ordinary Roof; caller owns real fixed phase and virtual HitLand.
bool StepNativeSourceFlatBulletRoof41(Projectile*,float fixedDelta,bool& landed);
float GetNativeSourceBulletLandY41(Board*,float x,int row);
bool IsNativeSourcePeaMineGatling41(const Plant*);
bool UpdateNativeSourcePeaMineGatling41(Plant*);
void NativeSourcePeaMineGatling41Removing(Plant*,int reason);
bool GetNativeSourcePeaMineGatling41Pose(const Plant*,SourceAttackTimelinePose41&);
bool IsNativeSourceBloverGatling41(const Plant*);
bool UpdateNativeSourceBloverGatling41(Plant*);
bool BindNativeSourceBloverGatling41(Plant*,Plant*host);
void NativeSourceBloverGatling41Removing(Plant*);
bool GetNativeSourceBloverGatling41Pose(const Plant*,SourceAttackTimelinePose41&);
bool IsNativeSourceNutGatling1423_41(const Plant*);
bool GetNativeSourceNutGatling1423Pose41(const Plant*,SourceAttackTimelinePose41&);
bool IsNativeSourceThreeGatling1271_41(const Plant*);
bool UpdateNativeSourceThreeGatling1271_41(Plant*);
bool GetNativeSourceThreeGatling1271Pose41(const Plant*,int layer,SourceAttackTimelinePose41&);
bool IsNativeSourceGatling41(const Plant*);
bool InitializeNativeSourceGatling41(Plant*);
bool UpdateNativeSourceGatling41(Plant*);
bool NativeSourceGatling41PublicShoot1(Plant*,Projectile*&);
bool NativeSourceGatling41AnimShoot(Plant*,Projectile*&);
void NativeSourceGatling41HealthChanged(Plant*);
bool GetNativeSourceGatling41Pose(const Plant*,SourceAttackTimelinePose41&);
Projectile* CreateNativeSourceNpcDoom41(Zombie*,uint16_t kind,int row,float x,float y,int raw);
void UpdateNativeSourceNpcDoom41(Board*);
bool EmitNativeSourceBloverSun41(Plant*,int shot);
Projectile* EmitNativeSourceFloatingSpore41(Plant*,float x,float y,int capturedDamage);
bool NativeSourceDoomShooter41WorldSupported(const Board*);
bool InitializeNativeSourceDoomShooter41Plant(Plant*);
Projectile* LaunchNativeSourceDoom41(Plant*,uint16_t kind,int damage,int row,uint8_t way,uint8_t status,float x,float y,int report);
struct SourceDelayedAction41;
void ResumeNativeSourceSniperCattail41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourceGloomGatling41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourceSPThree41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourceCherryUltimate901_41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourceThreeGatling1271_41(Board*,const SourceDelayedAction41&);
bool NativeSourceSniper41WorldSupported(const Board*);
bool NativeSourceSniper41PublicShoot1(Plant*); // Real virtual73 only; no parent counter/Event5.
bool InitializeNativeSourceSniper41Plant(Plant*);
bool IsNativeSourceScaredyPot41(const Plant*);
void InitializeNativeSourceScaredyPot41(Plant*);
void UpdateNativeSourceScaredyPot41(Plant*);
void RemoveNativeSourceScaredyPot41(Plant*);
bool ApplyNativeSourceLaserModifiers41(Plant*,int row,float x,float y,float length);
bool GetNativeSourceTimeBombTransform41(const Zombie*,std::array<float,6>&);
bool CanSetNativeSourceTimeBomb41(Zombie*,int raw,int report);
bool SetNativeSourceTimeBomb41(Zombie*,int raw,int report);
bool ChargeNativeSourceTimeBomb41(Zombie*,int raw);
bool UpdateNativeSourceTimeBomb41(Zombie*);
bool TryNativeSourceSwordShieldHit1467_41(Plant*,Zombie*);
bool TryNativeSourceSwordHit1469_41(Plant*,Zombie*,bool big);
void NativeSourceSwordAfterShoot1_1469_41(Plant*);
bool ChargeNativeSourceSword1469_41(Plant*);
void InfluenceNativeSourceSwordByIce1469_41(Plant*);
bool IsNativeSourceDirectTail8Plant41(const Plant*);
bool RestoreNativeSourceDirectTail8Clock41(Plant*);
bool ChangeNativeSourceAllPeater1347Type41(Plant*);
void ResumeNativeSourceDirectTail8_41(Board*,const SourceDelayedAction41&);
bool GetNativeSourceDirectTail8Pose41(const Plant*,SourceAttackTimelinePose41&,bool secondary=false);
bool CaptureNativeSourceDirectTail8Target41(Plant*,NativePlantData&);
bool IsNativeSourceShooterController41(const Plant*);
bool IsNativeSourceShooterTail5_41(const Plant*);
bool IsNativeSourceJalaGatling312_41(const Plant*);
bool IsNativeSourceBambooDragon979_41(const Plant*);
bool NativeSourceShield43Guarding41(const Plant*);
bool ChargeNativeSourceWaterShield1470_41(Plant*);
void InfluenceNativeSourceWaterShield1470ByIce41(Plant*);
bool TryReflectNativeSourceShieldProjectile41(Projectile*,Plant*);
bool ApplyNativeSourceDayPea41Impact(Projectile*,Zombie*);
bool NativeSourceShield43Counter41(Plant*,Zombie*);
void NativeSourceShield43IntroOver41(Plant*);
void ResumeNativeSourceBambooDragon979_41(Board*,const SourceDelayedAction41&);
bool RestoreNativeSourceShooterTail5Clock41(Plant*);
bool RestoreNativeSourceJalaGatling312Clock41(Plant*);
bool RestoreNativeSourceBambooDragon979Clock41(Plant*);
bool GetNativeSourceShooterTail5Pose41(const Plant*,SourceAttackTimelinePose41&);
bool GetNativeSourceJalaGatling312Pose41(const Plant*,SourceAttackTimelinePose41&,bool secondary);
bool GetNativeSourceBambooDragon979Pose41(const Plant*,SourceAttackTimelinePose41&);
bool TryActivateNativeSourceJalaGatling312_41(Plant*);
bool IsNativeShooterBatch(const Plant* plant);
const FusionShooterTimingProfile* GetNativeShooterBatchTimingProfile(const Plant* plant);
void InitializeNativeShooterBatch(Plant* plant);
// Called after the existing native counters decrement. true suppresses the
// vanilla family branch; common native collision/death still runs normally.
bool UpdateNativeShooterBatch(Plant* plant);
void UpdateNativeShooterBatchPhase(Plant* plant);
bool DispatchNativeShooterBatchShot(Plant* plant);
bool ApplyNativeShooterBatchSpecial(Plant* plant);
bool GetNativeShooterBatchVisualPose(const Plant* plant,const char*& state,float& elapsed);
bool GetNativeShooterBatchBaseVisualPose(const Plant* plant,const char*& state,float& elapsed);
bool NativeShooterBatchInvulnerable(const Plant* plant);
bool IsNativeSourceGatlingRage41(const Plant*);
bool StartNativeSourceGatlingSuper41(Plant*,float seconds=5);
bool SetNativeSourceGatlingKeepShooting41(Plant*,bool);
// Hook after the existing Chomper controller accepts a real swallowed target.
void NativeShooterBatchChomperSwallowed(Plant* plant);

// Shared source92 primitive. The caller owns source initial20s/self75 policy;
// this creates exactly one real projectile and never damages its source plant.
bool LaunchNativePotatoPuff(Plant* plant,int damage);
bool IsNativeShooterBatchProjectile(const Projectile* projectile);
bool IsNativeSourceJalaGatling312Projectile41(const Projectile*);
bool IsNativeSourceShadow210_41(const Projectile*); // Own SmoothTrack12 angular velocity; skip stock spin.
bool IsNativeSourceSmoothTrack12Projectile41(const Projectile*); // Genuine210 and242's actual smallSun8.
bool NativeSourceUltimateCactusStopped41(const Plant*);
bool NativeSourceUltimateCactusKilled41(Plant*,Zombie*);
bool IsNativeSourceCactus4_41Plant(const Plant*);
bool RestoreNativeSourceCactus4_41Clock(Plant*);
bool GetNativeSourceCactus4_41Pose(const Plant*,SourceAttackTimelinePose41&);
bool InvokeNativeSourceCactus4AnimShoot2_41(Plant*,Projectile*&);
bool IsNativeSourceShooterGrowth3_41Plant(const Plant*);
bool IsNativeSourceShooterGrowth3Projectile41(const Projectile*);
bool RestoreNativeSourceShooterGrowth3_41Clock(Plant*);
bool GetNativeSourceShooterGrowth3_41Pose(const Plant*,SourceAttackTimelinePose41&,bool& additive,float& weight);
bool GrowNativeSourceSeaCactus1076_41(Plant*);
bool ChargeNativeSourceFireSea996_41(Plant*,int count);
void NativeSourceCattailGirl252DieEvent41(Plant*,int reason);
void NativeSourceCattailGirlParentDie41(Plant*,int reason);
bool MoveNativeSourceTrack3Velocity41(Projectile*);
bool IsNativeSourceIronPeaAir116_41(const Projectile*);
bool CanInvokeNativeSourceIronPeaAir116Land41(const Projectile*);
Projectile* CreateNativeSourceIronPeaAir116_41(Plant*,float x,float y,float angleRadians,int raw);
bool ApplyNativeSourceIronPeaAir116Impact41(Projectile*,Zombie*);
bool IsNativeSourceShooterGraphLeaf41Plant(const Plant*);
bool RestoreNativeSourceShooterGraphLeaf41Clock(Plant*);
bool GetNativeSourceShooterGraphLeaf41Pose(const Plant*,SourceAttackTimelinePose41&,bool& additive,float& weight);
Projectile* CreateNativeSourceShadow210_41(Plant*,float x,float y,float angle,float vx,float vy,float trackSpeed);
Projectile* CreateNativeSourceColdSplit3_41(Plant*,uint16_t kind,int raw,float x,float y,float angle,uint8_t way);
bool InvokeNativeSourceShooter33AnimShoot2_41(Plant*,Projectile*& returned);
bool GetNativeShooterBatchProjectileCenter(const Projectile*,float& x,float& y);
bool GetNativeShooterBatchProjectileRect(const Projectile*,Sexy::Rect& rect);
bool MoveNativeShooterBatchProjectile(Projectile* projectile);
bool NativeShooterBatchProjectileExpired(const Projectile* projectile);
bool NativeShooterBatchProjectileCanHit(const Projectile* projectile,Zombie* zombie);
bool HandleNativeShooterBatchProjectileCollision(Projectile* projectile);
bool ApplyNativeSourceCabbagePuffPotato7Hit1369_41(Projectile*,Zombie*);
bool ApplyNativeShooterBatchProjectileImpact(Projectile* projectile,Zombie* zombie);
// CheckPlant's immediate Rebound and HitPlant's target selection precede the
// source BombCherry.Start continuation. Root queues that continuation on the
// real native carrier age, retaining selected target UID/full generation.
bool TryReflectNativeSuperCherryProjectile(Projectile*,Plant* attacked);
Plant* SelectNativeSuperCherryPlantTarget(Projectile*,Plant* attacked);
bool ApplyNativeSuperCherryProjectileImpact(Projectile*,Plant* selectedTarget,bool plantContact=true);
bool CanInvokeNativeSourceShooterAnimShoot41(const Plant*);
bool InvokeNativeSourceShooterAnimShoot41(Plant*,Projectile*& returned); // Actual protected Shooter.AnimShoot and virtual Shoot1.
bool QueryNativeSourceShooterInterval41(const Plant*,float& interval); // Actual current field of supported recipients.
bool CanShootNativeSourcePotBonus41(const Plant*);
bool ShootNativeSourcePotBonus41(Plant*,bool animShoot,Projectile*& returned);

// Actual Source41 finite Sword/PassionFruit family; shared Shooter parent only
// for genuine AnimShoot/fastShoot, direct Sword clip markers bypass Event5.
bool EatNativeSourceSea960_41(Plant*,int count);
bool CanFeedNativeSourceSea960_41(const Plant*,uint16_t incomingKind);
bool FeedNativeSourceSea960_41(Plant*,uint16_t incomingKind);
bool GetNativeSourceSea960DamageInput41(Plant*,int& raw,bool& skipBase);
bool TryNativeSourceSea960Instead41(Plant*,int raw);
bool GetNativeSourceSea960Stem41(const Plant*,float& x,float& y,int& row);
bool IsNativeSourceSniperLeaves41Plant(const Plant*);
bool RestoreNativeSourceSniperLeaves41Clock(Plant*);
bool InvokeNativeSourceSniperLeaves41Shoot1(Plant*);
bool GetNativeSourceSniperLeaves41Pose(const Plant*,SourceAttackTimelinePose41&,const char*& base,float& baseSeconds,bool& additive);
bool IsNativeSourceSeaMelee5Plant41(const Plant*);
bool RestoreNativeSourceSeaMelee5Clock41(Plant*);
bool GetNativeSourceSeaMelee5Pose41(const Plant*,unsigned layer,SourceAttackTimelinePose41&,bool& additive,float& weight);
bool InvokeNativeSourcePassionFruit235Super41(Plant*,Projectile*& returned);
void NativeSourceDrone939DieEvent41(Plant*,int reason);
enum class NativeSourceSeaFeed41Result:uint8_t {None,Matched,Refused};
NativeSourceSeaFeed41Result FeedNativeSourceSeaCell41(Board*,int col,int row);

}
#endif

namespace LawnFusion {void ResumeNativeSourceSniperGatling309_41(Board*,const SourceDelayedAction41&);
bool GetNativeSourceSniperLeaves41SecondaryPose(const Plant*,SourceAttackTimelinePose41&);}

namespace LawnFusion {struct NativePlantData;void CaptureNativeSourceSniperLeaves41Target(const Plant*,NativePlantData&);}

namespace LawnFusion {
void RemoveNativeSourceBigSniper946Lines41(Plant*);
bool CanAimNativeSourceBigSniper946_41(const Plant*);
bool AimNativeSourceBigSniper946_41(Plant*,int column,int row);
}

namespace LawnFusion { bool IsNativeSourceHamburger243Projectile41(const Projectile*); }

namespace LawnFusion {
bool IsNativeSourceHamburger243Plant41(const Plant*);
bool CanFeedNativeSourceHamburger243_41(const Plant*,uint16_t actualFood);
bool FeedNativeSourceHamburger243_41(Plant*,uint16_t actualFood);
bool GetNativeSourceHamburger243Pose41(const Plant*,SourceAttackTimelinePose41&);
bool RestoreNativeSourceHamburger243Clock41(Plant*);
}
