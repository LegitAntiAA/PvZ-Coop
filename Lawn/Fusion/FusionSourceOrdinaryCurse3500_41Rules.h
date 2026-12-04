#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionPlantAttack41Timeline.h"
#include "FusionShooterParent41Rules.h"
#include "FusionAttributeClock41Rules.h"
namespace LawnFusion {
inline bool SourceOrdinaryCurse3500Kind41(uint16_t kind){return kind==3500||kind==3501||kind==3502;}
inline bool SourceOrdinaryCurse3500AttackValid41(const SourcePlantAttack41State&s){return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.baseDamage&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&SourceAttackTimeline41Valid(SourcePlantAttack41Policy::Unbound,s.timeline);}
inline bool SourceOrdinaryCurse3500ClockValid41(const SourceAttributeClock41&c){return SourceAttributeClock41Valid(c)&&c.maximum==-1&&!c.completionPending&&c.remaining>=0&&c.last>=0;}
}
