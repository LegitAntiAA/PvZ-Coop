#ifndef LAWN_FUSION_NATIVE_LOBBER_H
#define LAWN_FUSION_NATIVE_LOBBER_H
#include "FusionLobberRules.h"
#include "../../SexyAppFramework/Rect.h"
class Plant;
class Board;
class Projectile;
class Zombie;
namespace LawnFusion
{
// Shared real Projectile factory for source child volleys and subcontrollers.
Projectile* EmitNativeLobberChild(Board* board,int row,float baseline,const FusionLobberLaunch& launch,
    uint16_t kind,int damage,bool enhanced,uint8_t variant=0);
Projectile* EmitNativeSource41LobberChild(Board*,int row,float baseline,const FusionLobberLaunch&,uint16_t kind,int damage,int fromType);
Projectile* EmitNativeSource41CapturedLobberChild(Board*,int row,float baseline,const FusionLobberLaunch&,uint16_t kind,int damage,int fromType,const Plant* actualEmitter);
struct FusionShooterTimingProfile;
// Root-owned typed source facts/accepted operation; no scale/ID inference.
// FNS33 persists current isSmall from real shrink and restores it on clients.
bool NativeSource41ZombieIsSmall(const Zombie* zombie);
bool NativeSource41ZombieHasFirstArmor(const Zombie* zombie);
int NativeSource41ZombieFirstArmorType(const Zombie* zombie);
bool CanApplyNativeSource41ZombieBeSmall(const Zombie* zombie,float scale);
bool ApplyNativeSource41ZombieBeSmall(Zombie* zombie,float scale);
struct NativePoisonRecipient41;
bool ApplyNativeSource41ZombieBeSmallAllocated41(const NativePoisonRecipient41&,float scale);
bool IsNativeLobber(const Plant* plant);
void UpdateNativeSourceWinterMelonStage41(Plant*); // Actual Bullet176 parent continuation.
bool InitializeNativeSourceWinterMelon95741(Plant*);
bool UpdateNativeSourceWinterMelon95741(Plant*); // Owns Shooter/Animator, including inactive frames.
bool TryActivateNativeSourceWinterMelon95741(Plant*); // Actual free Mouse.TrySummon.
bool InitializeNativeSourceThrower8_41(Plant*);
bool UpdateNativeSourceThrower8_41(Plant*);
bool RestoreNativeSourceThrower8_41AttackClock(Plant*);
bool RefreshNativeSourceThrower8_41PotEffect(Plant*);
Projectile* ShootNativeSourceThrower8_41(Plant*,bool alternate=false);
Projectile* PublicShootNativeSourceThrower41(Plant*); // Actual virtual Shoot1 only; no parent/Event5/Active gate.
void NativeSourceDoomCorn1411ZombieEvent2(Zombie*); // Once at genuine Event2, before effects/actions disappear.
void FastShootNativeSourceIceCabbage1375_41(Plant*);
bool CanEmitNativeSourceLobberCopy41(Board*,uint16_t kind,int report,int damage,bool enhanced=false,uint8_t status=0);
Projectile* EmitNativeSourceLobberCopy41(Board*,int row,float baseline,const FusionLobberLaunch&,uint16_t kind,int damage,int report,bool enhanced=false,uint8_t status=0);
bool MakeNativeSourceLobberThrowTo41(Board*,float x,float y,Zombie*,float flight,FusionLobberLaunch&);
struct SourceAttackTimelinePose41;
bool GetNativeSourceThrower8_41Pose(const Plant*,SourceAttackTimelinePose41&,float& potShootSpeed,float& fireSeconds);
float NativeSourceLobberShadowY41(Board*,float x,int row);
Projectile* EmitNativeSourceSpringMelon111_41(Board*,int row,float baseline,const FusionLobberLaunch&,int raw,int report,uint8_t status=0,int shootingLevel=0,bool enhanced=false,const Plant*owner=nullptr,bool copied=false);
Projectile* EmitNativeSourceMagmaButter221_41(Plant*,int row,float baseline,const FusionLobberLaunch&,int raw);
Projectile* EmitNativeSourceWinterMelon176_41(Board*,int row,float baseline,const FusionLobberLaunch&,int damage,int fromType,float rootScale,bool melonSputter,const Plant* actualEmitter=nullptr);
bool TryActivateNativeGoldCabbage(Plant* plant);
void FireNativeGoldCabbageVolley(Plant* plant);
const FusionShooterTimingProfile* GetNativeLobberTimingProfile(const Plant* plant);
void InitializeNativeLobber(Plant* plant);
bool ResetNativeLobberLaunchCounter(Plant* plant);
void BeginNativeLobberShot(Plant* plant, Zombie* target);
void UpdateNativeLobberPhase(Plant* plant);
//1196 ShootUpdate precedes its own timer288 step; consumes stock UpdateShooter.
bool UpdateNativeSourceMelonFume1196(Plant*);
Zombie* FindNativeLobberTarget(Plant* plant, int row);
bool FireNativeLobberProjectile(Plant* plant);
bool IsNativeLobberProjectile(const Projectile* projectile);
bool GetNativeLobberProjectileCenter(const Projectile* projectile, float& x, float& y);
bool GetNativeLobberProjectileRect(const Projectile* projectile, Sexy::Rect& rect);
bool UpdateNativeLobberMotion(Projectile* projectile);
bool ApplyNativeLobberImpact(Projectile* projectile, Zombie* target);
// One existing native vertical axis: legacy heightVelZ or source-planarVelY.
// Changing lanes preserves the world root while rebasing its ground shadow.
bool SetNativeLobberRetarget(Projectile* projectile,int targetRow,float velocityX,float downwardVelocity,float gravity);
void NativeLobberPlantRemoved(Plant* plant);
}
#endif
