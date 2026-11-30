#pragma once
#include <cstdint>
namespace LawnFusion {
// Actual Source4.1 virtual KnockBack lineage, only shared RET1803ED8E0.
// No actor admission and no inference from strength, metal, or native carrier.
inline constexpr uint16_t kSourceKnockBackEmpty41[]={43,44,45,46,54,60,63,69,70,88,132,134,135,212,218,220,221,222,223,225,228,229,230,231,232,235,241,244,246,247,251,252,254,255,259,260,261,305,306,336,337,338,339};
inline bool FusionSourceKnockBackEmpty41(uint16_t kind)
{for(auto id:kSourceKnockBackEmpty41)if(id==kind)return true;return false;}
}
