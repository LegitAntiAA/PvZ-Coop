#include "FusionAttributeClock41Rules.h"
#ifndef LAWN_FUSION_ACTION267_RULES_H
#define LAWN_FUSION_ACTION267_RULES_H
#include <cstdint>
#include "FusionShooterTiming.h"
namespace LawnFusion
{
bool IsFusionAction267Kind(uint16_t kind);
bool IsFusionObsidian267Kind(uint16_t kind);
// Source Awake564BC0, events564D00/5AFB00. The old1500 tick counter
// remains exclusive to reference231 actors.
inline bool SourceObsidian41Kind(uint16_t k){return k==931||k==913||k==925;}
inline bool SourceObsidian41ClockValid(const SourceAttributeClock41& c){
 return c.ready&&c.remaining>=0.f&&c.remaining<=15.f&&c.last>=0.f&&c.last<=15.f&&c.maximum==-1.f&&
  !c.completionPending&&!c.revision;
}
bool TryGetSourceObsidian41Damage(uint16_t,int incoming,int type,int recipients,int& applied,bool& shared);
bool FusionAction267PlantStateValid(uint16_t kind,uint32_t stored,uint16_t rage,uint16_t bag,uint8_t mode);
bool TryGetFusionObsidian267Damage(uint16_t kind,int incoming,int sourceType,int recipients,int& applied,bool& shared);
bool TryAdvanceFusionObsidian267Store(uint32_t before,int incoming,uint32_t& after,bool& explode);
bool TryGetFusionSolar267Cycle(int sun,float multiplier,int& ticks);
bool TryGetFusionSeaSun267Item(uint8_t stage,uint16_t& item);
int FusionAction267MaximumProductionTicks(uint16_t kind);
float FusionAction267MaximumDuration(uint16_t kind,float speed);
const FusionShooterTimingProfile* FindFusionAction267TimingProfile(uint16_t kind);
}
#endif
