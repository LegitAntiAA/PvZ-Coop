#pragma once
class Plant;class Board;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceUltimateFurnace5004_41(const Plant*);
bool InitializeNativeSourceUltimateFurnace5004_41(Plant*);
bool UpdateNativeSourceUltimateFurnace5004_41(Plant*);
void NativeSourceUltimateFurnace5004Moved41(Plant*);
void InfluenceNativeSourceUltimateFurnace5004ByIce41(Plant*);
bool UpdateNativeSourceFurnaceEssenceWaits5004_41(Board*,float delta);
bool GetNativeSourceUltimateFurnace5004Pose41(const Plant*,SourceAttackTimelinePose41&);
}
