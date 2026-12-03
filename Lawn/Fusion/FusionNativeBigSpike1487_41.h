#pragma once
class Plant;class Board;
namespace Sexy {class Graphics;}
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceBigSpike1487_41(const Plant*);
bool InitializeNativeSourceBigSpike1487_41(Plant*);
bool UpdateNativeSourceBigSpike1487_41(Plant*);
bool GetNativeSourceBigSpike1487Pose41(const Plant*,SourceAttackTimelinePose41&);
bool GetNativeSourceBigSpike1487RenderRow41(const Plant*,unsigned slot,int&row);
bool EnsureNativeSourceBigSpike1487Visual41(Board*);
bool DrawNativeSourceBigSpike1487Visual41(Sexy::Graphics*,Plant*,int row);
}
