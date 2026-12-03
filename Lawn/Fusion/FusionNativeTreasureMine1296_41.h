#pragma once
#include <span>
#include "FusionSourceTreasureMine1296_41Rules.h"
class Plant;class Board;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
// Exact scene-marker fields, not positions, GridItems or a timed effect.
bool InitializeNativeSourceTreasurePoints1296_41(Board*,std::span<const SourceTreasurePoint1296_41>);
bool NativeSourceTreasureCell1296_41(const Board*,int column,int row);
bool InitializeNativeSourceTreasureMine1296_41(Plant*);
bool UpdateNativeSourceTreasureMine1296_41(Plant*);
void NativeSourceTreasureMine1296Death41(Plant*);
bool GetNativeSourceTreasureMine1296Pose41(const Plant*,SourceAttackTimelinePose41&,SourceAttackTimelinePose41&);
}
