#pragma once
#include <cstdint>
namespace LawnFusion {
// Actual TypeMgr.IsBossZombieType8DCE80: source category0 OR category15.
inline constexpr uint16_t kSourceZombieBossOrGarg41[]={35,36,38,39,43,44,46,76,88,121,122,123,124,212,218,219,220,221,222,223,224,228,229,230,231,233,234,235,240,241,243,244,249,254,259,260,261,336,337,338,339};
inline constexpr uint16_t kSourceZombieLeaderCategory41[]={212,218,219,220,221,222,223,224,228,229,230,234,243,244,249,259};
inline bool SourceZombieLeaderCategory41(uint16_t kind){for(auto id:kSourceZombieLeaderCategory41)if(id==kind)return true;return false;}
inline bool SourceZombieBossOrGarg41(uint16_t kind)
{for(auto id:kSourceZombieBossOrGarg41)if(id==kind)return true;return false;}
}
