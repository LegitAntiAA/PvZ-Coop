#pragma once
class Plant;
namespace LawnFusion {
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
