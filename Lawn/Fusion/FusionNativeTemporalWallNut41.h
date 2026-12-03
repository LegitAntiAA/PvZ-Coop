#pragma once
#include "FusionSourceTemporalWallNut41Rules.h"
class Plant;
class Zombie;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceTemporalWallNut41(const Plant*);
bool InitializeNativeSourceTemporalWallNut41(Plant*);
bool UpdateNativeSourceTemporalWallNut41(Plant*);
void UpdateNativeSourcePortalNutSnapshot1215_41(Plant*); // Own Update tail, after actual base Plant.Update/Die.
bool TryNativeSourceTemporalWallNutDamage41(Plant*,int raw,int sourceType);
bool TryNativeSourcePortalNutDie1215_41(Plant*,int reason);
bool CanNativeSourcePortalNutBite1215_41(Zombie*,Plant*);
bool ApplyNativeSourcePortalNutBite1215_41(Zombie*,Plant*);
void RemoveNativeSourceTemporalWallNut41(Plant*);
bool GetNativeSourceTemporalWallNutPose41(const Plant*,SourceAttackTimelinePose41&);
bool NativeSourceSquashNut1250CollidersEnabled41(const Plant*);
}
