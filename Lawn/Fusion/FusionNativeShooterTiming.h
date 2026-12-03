#include "FusionPlantAttack41Rules.h"
#include "FusionPlantAttack41Timeline.h"
#include "FusionShooterParent41Rules.h"
#ifndef LAWN_FUSION_NATIVE_SHOOTER_TIMING_H
#define LAWN_FUSION_NATIVE_SHOOTER_TIMING_H
#include "FusionSourcePlantDamageAlias41.h"

#include "FusionShooterTiming.h"
#include <optional>
class Plant;
class Board;

namespace LawnFusion
{
bool InitializeNativeShooterTiming(Plant* plant, const FusionShooterTimingProfile& profile,
    bool wakeMushroomBeforeInitialFraction);
bool ResetNativeShooterLaunchCounter(Plant* plant, const FusionShooterTimingProfile& profile);
bool BeginNativeShooterShot(Plant* plant, const FusionShooterTimingProfile& profile);
void UpdateNativeShooterPhase(Plant* plant, const FusionShooterTimingProfile& profile);
// Handles a registered native timeline after mShootingCounter--. The caller
// skips its legacy firing branches but still runs native idle-animation cleanup.
bool DispatchNativeShooterEvents(Plant* plant);
// Source birth only: use the same captured f32 countdown before native tick quantization.
// No lazy initialization of existing actors or reconstruction from integer counters.
bool InitializeNativeSourceAttack41(Plant*,SourcePlantAttack41Policy,float actualInitialCountdown);
struct SourceAttack41View {int damage=0;float interval=0,speedAdder=0,attributeSpeed=0,countdown=0;bool shootSpeedWritten=false;float shootSpeed=0;};
bool QueryNativeSourceAttack41(const Plant*,SourceAttack41View&);
// Capture actual current source attack at emission, including key27/Jala/self modifiers.
bool GetNativeSourceAttackDamage41(const Plant*,int& damage);
bool SetNativeSourceUltimateIce2Modifier52_41(Plant*,float value);
bool SetNativeSourceAttackModifier27_41(Plant*,float value);
// Actual TorchSea Summon: permanent key54 +1 capped11, not a timed lease.
bool GrowNativeSourceSeaShroom41(Plant*);
bool SetNativeSourceImitateWheat18_41(Plant*,int32_t count);
bool SetNativeSourceAttackDamage41(Plant*,int value);
bool ModifyNativeSourcePlantDamage41(Plant*,uint8_t key,float value,bool add=false,std::optional<float> maximum={});
bool ModifyTempNativeSourcePlantDamage41(Plant*,uint8_t key,float value,float seconds,bool stack=true);
// Once from canonical host Board phase BEFORE Plant.Update/held/disabled returns.
// UniTask cancellation is owner destruction, not disabled Animator or Glove.
bool CanSetNativeSourcePortalBalloon102_41(Plant*);
bool SetNativeSourcePortalBalloon102_41(Plant*);
bool HasNativeSourcePortalBalloon102_41(const Plant*);
void UpdateNativeSourcePlantDamageModifiers41(Board*);
bool PrepareNativeSource930Shot41(Plant*,SourceAttackEmission41&);
bool PrepareNativeSource1425Shot41(Plant*,SourceAttackEmission41&);
bool ApplyNativeSource1425Scared41(Plant*);
bool AddNativeSourceJalaCornLease41(Plant*,float sourceSeconds);
bool AddNativeSourceSunRepairLease31_41(Plant*);
bool StepNativeSourceAttack41(Plant*,float sourceDelta,float resolvedWorkSpeed,bool advanceCountdown);
// Explicit source adapters, never an implicit successful/no-op default. Caller
// supplies the real source Shootable, parent AnimShoot event/counter dispatch,
// Shoot1 factory tail and (930 only) ScaredyDoom.ScaredEvent.
struct SourceAttackTimelineCallbacks41
{
    bool (*bindingsReady)(Plant*)=nullptr; // Read-only ordinary-world/model/operation preflight.
    bool (*shootable)(Plant*)=nullptr;
    bool (*queryTalent43)(Plant*,bool&)=nullptr; // Actual read-only CheckTalent43; never guessed from coop difficulty.
    bool (*queryTravel2004)(Plant*,bool&)=nullptr; // Called ONLY after false Talent43, at exact counter threshold.
    void (*onPlantShootEvent5)(Plant*)=nullptr; // Real eligible listeners; no unconditional empty sink.
    void (*emitShoot1)(Plant*,const SourceAttackEmission41&)=nullptr;
    void (*scared930)(Plant*)=nullptr;
};
bool InitializeNativeSourceAttackTimeline41(Plant*,const SourceAttackTimelineCallbacks41&);
bool QueryNativeSourceAttackTimeline41(const Plant*,SourceAttackTimelinePose41&);
// Client-only local presentation cache; neither state nor clock is serialized.
// Adopt after each real canonical Attach, tick once in NetClientTick(.01),
// including paused ticks (which only prune stale full generations).
bool AdoptNativeSourceAttackPresentation41(Plant*);
void TickNativeSourceAttackPresentation41(Board*);

// Called once from actual source Update clock, not a second independent timer.
// Performs .95..1.05 RNG reset BEFORE real Shootable, as the managed source does.
bool UpdateNativeSourceAttackClock41(Plant*,float sourceDelta,float resolvedWorkSpeed,bool advanceCountdown,const SourceAttackTimelineCallbacks41&);
// Call from actual source Fixed/GetNearZombies result, including repeated true
// results. ScaredEvent is not an entry-only animation callback.
bool SetNativeSourceAttackNear41(Plant*,bool nearZombie,const SourceAttackTimelineCallbacks41&);
// Host advances; clients only adopt serialized phase. False is a binding/state
// failure in an already owned route, never permission to run a legacy fallback.
bool AdvanceNativeSourceAttackTimeline41(Plant*,float sourceDelta,const SourceAttackTimelineCallbacks41&);
// Called after existing source baseFixed, before actual Scaredy.GetNearZombies.
// FastShoot's direct callback does not reset/dispatch the Animator marker.
bool AdvanceNativeSourceShooterFixed41(Plant*,float fixedDelta,bool sourceActive,const SourceAttackTimelineCallbacks41&);


// Ordinary1425 built-in consumer. Requires real source BoardTag query below;
// no mode/defaultzero is a substitute. Root's immutable-campaign adapter owns it.
bool TryQueryNativeSourceScaredyDream41(const Board*,bool&); // Exact unregistered mode0/Day0 path candidate; Root review required.
bool IsNativeSource930Plant41(const Plant*);
bool InitializeNativeSource930Plant41(Plant*);
bool UpdateNativeSource930Plant41(Plant*);
bool IsNativeSource1425Plant41(const Plant*);
bool CanCreateNativeSource1425Plant41(Board*);
bool InitializeNativeSource1425Plant41(Plant*);
bool NativeSourcePlantShootEvent5Bindings41(Board*);
// Exact EventManager subscription lifetime; call only from real Source Start/Die.
bool RegisterNativeSourcePlantShootListener41(Plant*);
bool OnNativeSourcePortalSniperShootEvent986_41(Plant* listener,Plant* emitter);
void RemoveNativeSourcePlantShootListener41(Plant*,int reason);
bool DispatchNativeSourcePlantShootEvent5_41(Plant*);
bool GiveNativeSourceFumePotBuff41(Plant*); // Actual explicit FumePot.GiveBuff caller; no invented Event5.
bool DispatchNativeSourcePlantOnShoot41(Plant*,bool thrower=false);
bool QueryNativeSourceSniperLilyCollider41(const Plant*,bool& enabled);
bool RestoreNativeSource1425AttackClock41(Plant*); // Last realDisable363 lease removed only.
bool UpdateNativeSource1425Plant41(Plant*); // true owns route, including refused bindings/client/pause.
bool QueryNativeSource1425Near41(Plant*,bool&);
bool QueryNativeSource1425Shootable41(Plant*,bool&);
bool QueryNativeSourceScaredyShootable41(Plant*,bool&);
bool AddNativeSourcePotSpeedLease41(Plant*,float value);

}
#endif
