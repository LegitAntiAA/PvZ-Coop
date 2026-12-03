#pragma once
class Plant;class Board;
namespace LawnFusion {
struct SourceDelayedAction41;struct SourceAttackTimelinePose41;
bool IsNativeSourceUltimateGloom910_41(const Plant*);
bool InitializeNativeSourceUltimateGloom910_41(Plant*);
bool UpdateNativeSourceUltimateGloom910_41(Plant*);
bool GetNativeSourceUltimateGloom910Pose41(const Plant*,SourceAttackTimelinePose41&);
void ResumeNativeSourceUltimateGloom910_41(Board*,const SourceDelayedAction41&);
void RemoveNativeSourceUltimateGloom910_41(Plant*,int reason);
bool TryNativeSourceUltimateGloom910Damage41(Plant*,int raw,int sourceType);
}
