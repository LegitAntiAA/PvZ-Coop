#ifndef LAWN_FUSION_NATIVE_COLD_H
#define LAWN_FUSION_NATIVE_COLD_H

#include "FusionColdRules.h"
#include "FusionZombieControl41.h"
class Plant;
class Board;
class Projectile;
class Zombie;

namespace LawnFusion
{
struct NativePoisonRecipient41;
bool ApplyNativeColdFreezeAllocated41(const NativePoisonRecipient41&,int ticks,int sourceControlLevel=0);
bool ApplyNativeColdSlowAllocated41(const NativePoisonRecipient41&,int ticks,int sourceControlLevel=0);
struct FusionColdDamageContext
{
    uint16_t projectileKind = 0;
    FusionColdDamageDelivery delivery = FusionColdDamageDelivery::ProjectileProfile;
    int sourceControlLevel=0; // Ephemeral post-damage virtual SetCold argument.
};
bool IsNativeIceShroom(const Plant* plant);
bool UpdateNativeColdContact(Plant* plant);
void InitializeNativeIceShroom(Plant* plant);
bool ApplyNativeIceShroom(Plant* plant);
// Source Board.CreateFreeze, with no required plant and no caller retirement.
// x/y are the caller's canonical Board-space effect position.
bool ApplyNativeColdBoardFreeze(Board* board, float x, float y);
bool IsNativeColdProjectile(const Projectile* projectile);
bool PrepareNativeColdHit(Projectile* projectile,Zombie* target,int& damage,FusionColdDamageContext& context,
    int sourceForce=0,int sourceControlLevel=0);
void NativeColdDamageAfterShield(Zombie* target, const FusionColdDamageContext& context, bool shieldPassed);
// Shared source cold-slow effect after the caller admits a susceptible hit.
FusionColdPolicy GetNativeColdPolicy(const Zombie* target);
bool HasNativeSource41Controls(const Zombie* target);
bool NativeSource41ControlAllowed(const Zombie* target,FusionControlOperation41 operation,int controlLevel=0);
void ApplyNativeColdSlow(Zombie* target,int sourceControlLevel=0);
// Local source SetFreeze only. No global Board freeze/defender pulse or damage.
bool ApplyNativeColdFreeze(Zombie* target,int ticks,int sourceControlLevel=0);
// Explicit source SetCold duration; existing default slow API stays unchanged.
bool ApplyNativeColdSlowFor41(Zombie* target,int ticks,int sourceControlLevel=0,bool allowControlled=false);
bool AddNativeColdLevel(Zombie* target,int amount,int sourceForce=0,bool allowControlled=false);
bool AddNativeColdLevelAllocated41(const NativePoisonRecipient41&,int amount,int sourceForce=0,bool allowControlled=false);
bool UnfreezeNativeSourceAllocated41(const NativePoisonRecipient41&);
bool UnfreezeNativeSource41(Zombie*); // Actual Unfreezing -> RemoveBuff2; preserves accumulation and chilled.
void NativeColdFreezeExpired(Zombie* target);
bool HandleNativeColdPiercingCollision(Projectile* projectile);
bool ApplyNativeColdPiercingImpact(Projectile* projectile, Zombie* target);
// Only an actual source land callback; ordinary lifetime retirement stays Die.
bool ApplyNativeColdProjectileLand(Projectile* projectile);
void RetireNativeColdProjectile(Projectile* projectile);
}
#endif
