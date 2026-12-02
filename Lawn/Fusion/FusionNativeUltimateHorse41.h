#pragma once
#include "FusionSourceGraph313.h"
#include <cstdint>
class Zombie;
namespace LawnFusion {
bool NativeHorseBossOwnsMove41(const Zombie*);
inline bool SourceUltimateHorse41Kind(uint16_t kind){return kind==229||kind==230||kind==231;}
bool NativeUltimateHorseDefersBase41(const Zombie*);
bool ApplyNativeUltimateHorseDie41(Zombie*,int& reason,bool& consumed);
bool ApplyNativeUltimateHorseBody41(Zombie*,int raw);
bool PreflightNativeUltimateHorseShot41(Zombie*);
}
