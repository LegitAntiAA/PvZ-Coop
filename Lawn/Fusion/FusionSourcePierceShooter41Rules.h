#pragma once
#include "FusionShooterTiming.h"
#include <cstdint>
namespace LawnFusion {
inline bool SourcePierceShooter41Kind(uint16_t kind){return kind==1356||kind==1488;}
inline constexpr double sourcePierceShooter41Event1356[]={double(.33333334f)};
inline constexpr double sourcePierceShooter41Event1488[]={double(.25f)};
inline constexpr FusionShooterTimingProfile sourcePierceShooter41Timings[]={
 {1356,1.5f,sourcePierceShooter41Event1356,1.,double(.5833333f),true,193,"shoot","FumeShroom_head/FumeShroom_head_1"},
 {1488,1.f,sourcePierceShooter41Event1488,1.,double(.5f),false,37,"shoot","S"},
};
inline const FusionShooterTimingProfile* FindSourcePierceShooter41Timing(uint16_t kind)
{for(const auto& p:sourcePierceShooter41Timings)if(p.kind==kind)return &p;return nullptr;}
}
