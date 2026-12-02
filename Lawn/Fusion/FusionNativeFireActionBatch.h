#ifndef LAWN_FUSION_NATIVE_FIRE_ACTION_BATCH_H
#define LAWN_FUSION_NATIVE_FIRE_ACTION_BATCH_H
#include "FusionFireActionBatchRules.h"
#include "FusionSourceBlow41Rules.h"
#include "FusionSourceCherryRunner41Rules.h"
#include "../../SexyAppFramework/Rect.h"
class Board;
class Plant;
class Projectile;
class Zombie;
namespace LawnFusion
{
struct NativeProjectileData;
bool IsNativeSourceBlover41Plant(const Plant*);
bool NativeSourceBlover41WorldSupported(const Board*);
bool NativeSourceBlown41BlocksHorizontal(const Zombie*);
bool CanAttachNativeSourceBlow41(const Zombie*);
bool AttachNativeSourceBlow41(Zombie*);
bool SetNativeSourceLoveEffect41(Zombie*,bool active);
void UpdateNativeSourceBlows41(Zombie*);
bool IsNativeSourceCherryRunner41(const Plant*);
bool NativeSourcePlantListed41(const Plant*); // Real source list membership, independent of native allocation.
bool IsNativeFireAction(const Plant* plant);
void InitializeNativeFireAction(Plant* plant);
// Host only, after common stateCountdown decrement; false lets the shared
// Caltrop family continue. No independent simulation/entity storage is owned.
bool UpdateNativeFireAction(Plant* plant);
void UpdateNativeFireActionPhase(Plant* plant);
void StartNativeSourceCactusBlover41(Plant*);
bool ApplyNativeFireActionSpecial(Plant* plant);
void NativeFireActionPlantRemoving(Plant* plant,int sourceReason);
bool NativeFireActionUntargetable(const Plant* plant);
bool NativeFireActionInvincible(const Plant* plant);
bool GetNativeFireActionVisualPose(const Plant* plant,const char*& state,float& elapsed);
void RestoreNativeFireActionPresentation(Plant* plant);
void NativeFireActionHealthChanged(Plant* plant);
int GetNativeFireLightLevel(const Plant* plant);
// Source Board.TempAddLightLevel leases survive the originating Blover. Host
// deadlines use actual Board ticks; clients read the authoritative count only.
void UpdateNativeFireLight(Board* board);
bool AddNativeFireLight(Board* board,int ticks = 3000);
// Shared Caltrop dispatcher invokes this before its ordinary HitArea fallback.
bool ApplyNativeFireCaltropStrike(Plant* plant);
bool CanEmitNativeSourceCaltropSquash41(Plant*,float rootX,float rootY);
bool EmitNativeSourceCaltropSquash41(Plant*,float rootX,float rootY,int capturedAttack);
void ApplyNativeSourceCaltropKnockBack41(Zombie*,float sourceDistance);
struct NativePoisonRecipient41;
// Actual virtual79 with reason1; continuation may retain a lethal recipient.
bool CanApplyNativeSourceKnockBackAllocated41(const NativePoisonRecipient41&);
bool CanApplyNativeSourceKnockBackAllocated41(const NativePoisonRecipient41&,uint8_t sourceReason);
bool ApplyNativeSourceKnockBackAllocated41(const NativePoisonRecipient41&,float sourceDistance);
bool ApplyNativeSourceKnockBackAllocated41(const NativePoisonRecipient41&,float sourceDistance,uint8_t sourceReason);
// Actual slot78 RealKnockBack accepts signed distance and bypasses slot79 RET.
bool ApplyNativeSourceRealKnockBack41(Zombie*,float sourceDistance);
bool EmitNativeFireThree(Plant* plant, const NativeProjectileData* inherited = nullptr);
void NativeFireConversionCommitted(Plant* plant);
bool IsNativeFireActionProjectile(const Projectile* projectile);
bool GetNativeFireActionProjectileCenter(const Projectile* projectile,float& x,float& y);
bool GetNativeFireActionProjectileRect(const Projectile* projectile,Sexy::Rect& rect);
bool MoveNativeFireActionProjectile(Projectile* projectile);
bool HandleNativeFireActionProjectileCollision(Projectile* projectile);
bool ApplyNativeFireActionProjectileImpact(Projectile* projectile,Zombie* target);
}
#endif
