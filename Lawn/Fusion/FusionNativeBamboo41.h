#pragma once
#include "FusionSourceBamboo41Rules.h"
class Plant;class Board;
namespace LawnFusion {
bool IsNativeBamboo41(const Plant*);
bool InitializeNativeBamboo41(Plant*);
bool UpdateNativeBamboo41(Plant*);
// Existing CreateFreeze recipient phase: typed virtual InfluenceByIceShroom.
void InfluenceNativeBamboo41ByIce(Plant*);
bool ChargeNativeBamboo41(Plant*);
// Source Bamboo.Instead returns false; keep the numeric source GetDamage,
// shield and undead pipeline but do not redirect to legacy protectors.
bool NativeBamboo41UsesOwnDamage(const Plant*);
bool GetNativeBamboo41Visual(const Plant*,unsigned& crack,bool& ice);
}
