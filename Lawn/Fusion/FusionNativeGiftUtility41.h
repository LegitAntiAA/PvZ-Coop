#pragma once
class Plant;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceGiftUtility41(const Plant*);
bool InitializeNativeSourceGiftUtility41(Plant*);
bool UpdateNativeSourceGiftUtility41(Plant*);
bool GetNativeSourceGiftUtilityPose41(const Plant*,SourceAttackTimelinePose41&);
}
