#pragma once
#include "FusionSourceWallNutWeapons41Rules.h"
class Plant;class Board;
namespace LawnFusion {
struct SourceDelayedAction41;struct SourceAttackTimelinePose41;
bool IsNativeSourceWallNutWeapon41(const Plant*);
bool InitializeNativeSourceWallNutWeapon41(Plant*);
bool UpdateNativeSourceWallNutWeapon41(Plant*);
bool TryNativeSourceWallNutWeaponDamage41(Plant*,int raw,int sourceType);
void SaveNativeSourceMelonNutDamage41(Plant*,int resolvedDamage);
bool GetNativeSourceWallNutWeaponPose41(const Plant*,SourceAttackTimelinePose41&);
void ResumeNativeSourceMelonNutShield41(Board*,const SourceDelayedAction41&);
}
