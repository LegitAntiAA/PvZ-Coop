#ifndef LAWN_FUSION_NATIVE_BATCH_ACTIONS_H
#define LAWN_FUSION_NATIVE_BATCH_ACTIONS_H
#include "FusionBatchActionRules.h"
#include "../../SexyAppFramework/Rect.h"
class Board;
class Plant;
class Projectile;
class Zombie;
namespace LawnFusion
{
struct SourceAttackTimelinePose41;
bool IsNativeSourceThreeSpike41(const Plant*);
void InitializeNativeSourceThreeSpike41(Plant*);
bool UpdateNativeSourceThreeSpike41(Plant*);
bool GetNativeSourceThreeSpikePose41(const Plant*,SourceAttackTimelinePose41&);
bool FeedNativeSourceScaredySea41(Plant*);
bool FeedNativeSourceSeaFed41(Plant*);
bool IsNativeBatchAction(const Plant* plant);
const FusionShooterTimingProfile* GetNativeBatchTimingProfile(const Plant* plant);
void InitializeNativeBatchAction(Plant* plant);
// Once after a fresh real factory commit, never from initialization previews,
// ghost binds, snapshot apply, or ordinary glove movement.
void NativeBatchPlantPlaced(Plant* plant);
// After UpdateShooting and native mStateCountdown--, before vanilla family/
// UpdateShooter. true suppresses those family branches, not common DoSpecial.
bool UpdateNativeBatchAction(Plant* plant);
bool UpdateNativeSourceSpread41(Plant*);
void UpdateNativeSourceCaltropWaterSpeed41(Plant*);
void UpdateNativeBatchActionPhase(Plant* plant);
bool DispatchNativeBatchShot(Plant* plant);
bool ApplyNativeBatchSpecial(Plant* plant);
// Existing native counters own the source60s manual cooldown; no auto-fire.
bool TryActivateNativeDoomFume(Plant* plant);
bool IsNativePlantActivationTarget(const Plant* plant);
// First canonical removal, after mDead=true, with255 as silent rollback.
void NativeBatchPlantRemoving(Plant* plant,int sourceReason);
// SunSquash actual DieEvent, including water8 and fallback-only reason7.
bool NativeSourceSquashLeafRemoving41(Plant*,int sourceReason);
// First canonical native death entry; consumes the source tag before any blast.
void NativeBatchZombieDying(Zombie* zombie);
// Synchronous continuations may finish after their first kill awards the level.
void ApplyNativeBatchFireRow(Board* board,int row,int damage=1800,bool fix=false);
void ApplyNativeBatchDoomAt(Board* board,float nativeShadowX,float nativeShadowY,int col,int row,
    int damage=1800,bool setPit=true,bool iceDoom=false);
// Source41 synchronous ordinary-world continuation; callers preflight before
// retiring their source actor. Explicit reportType is never inferred from UID.
// Ephemeral source Action<Zombie> continuation. No world state/clock/VM.
struct NativeSourceBlastAfter41 {bool (*ready)(Zombie*,void*)=nullptr;void (*apply)(Zombie*,void*)=nullptr;void* context=nullptr;bool receiveDestroyed=false;void (*beforeDamage)(Zombie*,void*)=nullptr;bool overrideDefaultCallback=false;};
bool CanApplyNativeSourceJala41(Board*,int row,int raw,int reportType,const NativeSourceBlastAfter41* after=nullptr,bool fix=false);
bool ApplyNativeSourceJala41(Board*,int row,int raw,int reportType,const NativeSourceBlastAfter41* after=nullptr,bool fix=false);
// BoardAction.SetSmallDoom48B270: opposite team, radius1.5, typed10/plant18, report-1.
bool CanApplyNativeSourceSmallDoom41(Board*,float x,float y,int row,bool sourceFriendly,int raw=1800);
bool ApplyNativeSourceSmallDoom41(Board*,float x,float y,int row,bool sourceFriendly,int raw=1800);
bool CanApplyNativeSourceDoom41(Board*,float x,float y,int col,int row,bool setPit,bool iceDoom,int raw,int reportType,const NativeSourceBlastAfter41* after=nullptr);
// Actual SetDoom(setPit=false,iceDoom=true,effect0/2); no stock visual alias.
bool ApplyNativeSourceIceDoomNoPit41(Board*,float x,float y,int row,int raw,int reportType,uint8_t effect=0);
bool ApplyNativeSourceDoom41(Board*,float x,float y,int col,int row,bool setPit,bool iceDoom,int raw,int reportType,const NativeSourceBlastAfter41* after=nullptr);
bool HandleNativeBatchPlantEaten(Zombie* zombie, Plant* plant);
bool NativeBatchPlantUntargetable(const Plant* plant);
bool NativeNecroflame228_41(const Plant*);
bool NativeBatchPlantInvincible(const Plant* plant);
// Contact actors use their actual source collider envelope for native chewing.
bool GetNativeBatchContactPlantRect(const Plant* plant,Sexy::Rect& rect);
bool GetNativeBatchVisualPose(const Plant* plant, const char*& state, float& elapsed);
bool IsNativeBatchProjectile(const Projectile* projectile);
bool GetNativeBatchProjectileCenter(const Projectile* projectile, float& x, float& y);
// Called from Projectile.UpdateNormalMotion's movement branch. Only changes
// existing velocity/position once; normal shared collision remains its caller.
bool MoveNativeBatchProjectile(Projectile* projectile);
bool IsNativeSource41Projectile(const Projectile* projectile);
bool MoveNativeSource41Projectile(Projectile* projectile);
bool ApplyNativeBatchProjectileImpact(Projectile* projectile, Zombie* zombie);
bool GetNativeBatchProjectileRect(const Projectile* projectile, Sexy::Rect& rect);
bool NativeBatchProjectileCanHit(const Projectile* projectile, Zombie* zombie);
bool NativeBatchProjectileExpired(const Projectile* projectile);
}
#endif
