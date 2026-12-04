#pragma once
#include "FusionShooterParent41Rules.h"
#include "FusionPlantAttack41Rules.h"
#include "FusionPlantAttack41Timeline.h"
#include "FusionAttributeClock41Rules.h"
#include "FusionNativePoison.h"
#include <cmath>
#include <vector>
namespace LawnFusion {
inline bool SourceButterSpeed41Valid(bool source,float speed)
{return std::isfinite(speed)&&(source?(speed==0.f||speed==.5f||speed==1.f):speed==1.f);}
// Host-only actual HashSet<Zombie>. Managed members are full allocated generations.
struct NativeCornCaltrop1337Contacts41 {uint32_t token=0,epoch=0;uint64_t lifetime=0;std::vector<NativePoisonRecipient41> members;};
inline bool SourceCornCaltrop1337AttackValid41(const SourcePlantAttack41State&s)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&!s.timeline.ready&&SourceAttackTimeline41Valid(SourcePlantAttack41Policy::Unbound,s.timeline);}
inline bool SourceCornCaltrop1337ClockValid41(const SourceAttributeClock41&c)
{return SourceAttributeClock41Valid(c)&&c.maximum==-1&&!c.revision&&!c.completionPending&&c.remaining>=0&&c.remaining<=3&&c.last>=0&&c.last<=3&&(c.ready||(!c.remaining&&!c.last));}
}
