#pragma once
class Plant;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceLanternPea41(const Plant*);
bool CanActivateNativeSourceLanternPea41(const Plant*);
bool ClickNativeSourceLanternPea41(Plant*);
bool CanAimNativeSourceLanternSplit984_41(const Plant*);
bool AimNativeSourceLanternSplit984_41(Plant*,int column,int row);
void NativeSourceLanternPea41Removing(Plant*);
bool GetNativeSourceLanternPea41Pose(const Plant*,SourceAttackTimelinePose41&);
bool IsNativeSourceLanternController41(const Plant*);
bool UpdateNativeSourceLanternController41(Plant*);
void NativeSourceUltimatePlantern949Removing41(Plant*,int reason);
bool InitializeNativeSourcePlantLight31641(Plant*);
bool UpdateNativeSourcePlantLight31641(Plant*);
bool GetNativeSourcePlantLight31641(const Plant*,int&);
bool GetNativeSourceGoldPlantern982Amplification41(const Plant*,float&);
// Actual AdjustLightLevel old-/new+ projection; preserves the cached316 value.
bool NativeSourceLantern41GridMoved(Plant*,int originalColumn,int originalRow);
}
