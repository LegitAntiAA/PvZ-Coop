#pragma once
#include "FusionSourceWallNut41Rules.h"
#include "FusionPlantAttack41Timeline.h"
class Plant;class Board;
namespace LawnFusion {
bool IsNativeSourceWallNut41(const Plant*);
bool InitializeNativeSourceWallNut41(Plant*);
bool UpdateNativeSourceWallNut41(Plant*);
bool StepNativeSourceWallNutFixed41(Plant*);
bool CanActivateNativeSourceWallNut41(const Plant*);
bool ActivateNativeSourceWallNut41(Plant*);
bool TryNativeSourceWallNutDamage41(Plant*,int raw,int sourceType);
void NativeSourceWallNutOnGetSun41(Board*);
bool CanInfluenceNativeSourceWallNutByFire41(Plant*);
bool InfluenceNativeSourceWallNutByFire41(Plant*);
void ReplaceNativeSourceWallNutSprite41(Plant*);
bool GetNativeSourceWallNut41Pose(const Plant*,SourceAttackTimelinePose41&);
}
