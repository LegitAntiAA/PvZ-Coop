#ifndef LAWN_FUSION_NATIVE_GARLIC_H
#define LAWN_FUSION_NATIVE_GARLIC_H
#include "FusionGarlicRules.h"
class Board;
class Plant;
class Zombie;
namespace LawnFusion
{
enum class NativeGarlicBiteResult { NotGarlic, HandledBlocked, Started };
bool IsNativeGarlicPlant(const Plant* plant);
bool IsNativeSource41GarlicKind(uint16_t kind);
bool IsNativeSource41GarlicPlant(const Plant* plant);
bool IsNativeSource41GarlicTapPlant(const Plant* plant);
bool TryActivateNativeSource41Garlic(Plant* plant,int slot);
bool IsNativeSource41FreePeaTapPlant(const Plant*);
bool NativeSourceFreePeaTap41WorldSupported(const Board*);
bool InitializeNativeSourceFreePeaTap41Clock(Plant*);
// False means an owned source phase was refused, not a legacy fallthrough.
bool UpdateNativeSourceFreePeaTap41Clock(Plant*,float scaledDelta);
bool QueryNativeSourceFreePeaTap41Remaining(const Plant*,float& seconds);
bool TryActivateNativeSource41FreePea(Plant*,int slot);
// New source entry consumes only the reviewed Garlic5 EatEffect branch.
// Empty/suppressed/blocked virtual66 still consumes the ordinary bite.
NativeGarlicBiteResult BeginNativeSource41GarlicBite(Zombie*,Plant*,int& plantDamage,
    bool reducedByModifier=false,bool poisonAlreadyApplied=false);
// Implemented in Root-owned Native.cpp with policy-aware typed97 admission.
GarlicActionState* GetOrCreateNativeZombieGarlicData(Zombie*,FusionGarlicPolicy);
bool CanBeginNativeGarlicBite(Zombie* zombie, Plant* victim, const GarlicActionState& state);
// Root applies plantDamage through the existing EatPlant health/death path.
// Both HandledBlocked and Started consume the ordinary4-damage bite.
NativeGarlicBiteResult BeginNativeGarlicBite(Zombie* zombie, Plant* victim, GarlicActionState& state, int& plantDamage);
bool BeginNativeGarlicEffect(Zombie* zombie,uint16_t waitTicks,bool certainRow);
// Direct source Garliced(false,certain): no plant bite and no delayed wait.
bool BeginNativeGarliced(Zombie* zombie,bool certainRow = false);
// Source virtual67; independent of delayed virtual66 and legacy timed actions.
bool BeginNativeSourceGarliced41(Zombie*,bool certainRow=false);
// Caller owns state by full native generation and calls once per host tick.
// Speed is the existing effective movement speed: only0 stalls row progress.
bool UpdateNativeGarlicAction(Zombie* zombie, GarlicActionState& state, float effectiveMovementSpeed);
// Snapshot-only client adoption: image/sorting presentation, never a timer/RNG.
bool RestoreNativeGarlicPresentation(Zombie* zombie, const GarlicActionState& state);
bool BeginNativeSourceRowDuration313(Zombie*,float sourceSeconds);
// Source70B280/75C930: adjacent compatible terrain, immediate SetTransform.
bool MoveNativeSourceAdjacentRow41(Zombie*,bool logicalOnly=false,bool terrainAtSourceColumn=false); // virtual31: logical row/sorting, preserving source world axis.
bool MoveNativeSourceZombieToRow41(Zombie*,int targetRow);
// Actual inherited Garlic.AnimSuperShoot; separate from global1355 EatEffect.
bool ApplyNativeSourceDoomGarlicSuper41(Plant*);
// Exact Zombie.Die garlicDoom prefix; Root calls only at real BaseDie boundary.
bool CanConsumeNativeGarlicDoom41(Zombie*);
bool ConsumeNativeGarlicDoom41(Zombie*,int& sourceReason);
void NativeGarlicHealthChanged(Plant* plant);
}
#endif
