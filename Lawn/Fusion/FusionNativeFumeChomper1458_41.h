#pragma once
class Plant;class Board;
namespace LawnFusion {
struct SourceAttackTimelinePose41;struct SourceDelayedAction41;
bool IsNativeSourceFumeChomper1458_41(const Plant*);
bool InitializeNativeSourceFumeChomper1458_41(Plant*);
bool UpdateNativeSourceFumeChomper1458_41(Plant*);
bool GetNativeSourceFumeChomper1458Pose41(const Plant*,SourceAttackTimelinePose41&);
void ResumeNativeSourceFumeChomper1458_41(Board*,const SourceDelayedAction41&);
}
