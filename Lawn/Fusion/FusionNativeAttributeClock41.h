#pragma once
#include "FusionAttributeClock41Rules.h"
#include "FusionNativeBase41Bridge.h"
class Plant;
namespace LawnFusion {
// Root's exact NativePlantData member binding; never retain this pointer
// across a callback. It is not a clock, cache or parallel state container.
SourceAttributeClock41* EditNativeAttributeClock41(Plant*);
Plant* ResolveNativeAttributePlant41(const NativePlant41Key&);
using NativeAttributeCallback41=bool(*)(const NativePlant41Key&);
enum class NativeAttributeStep41Result {NotReady,PausedOrGhost,Advanced,CallbackRetired,Refused};
// Called once by the admitted actor's existing host100Hz update. elapsed is
// exact source attributeSpeed*WorkSpeed*scaledDelta, not animationSpeed.
NativeAttributeStep41Result AdvanceNativeAttributeClock41(Plant*,float elapsed,NativeAttributeCallback41);
}
