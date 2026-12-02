#pragma once
#include "FusionSourceDelayedAction41Rules.h"
#include "FusionSourceHypnoBite41Rules.h"
#include "FusionNativeEatEffect41.h"
class Board;class Plant;class Zombie;
namespace LawnFusion {
bool InitializeNativeSourceHypnoBite41(Plant*);
bool UpdateNativeSourceHypnoBite41(Plant*);
bool NativeSourceHypnoBite41OwnsReaction(const Plant*);
NativeSourceEatResult41 ApplyNativeSourceHypnoBite41(Zombie*,Plant*);
bool TryNativeSourceMoneyHypnoSkill41(Plant*);
// Once per host native100Hz gameplay tick. DelayAction.Update runs its
// original list backwards; newly appended clips wait for the next update.
void UpdateNativeSourceDelayedActions41(Board*);
}
