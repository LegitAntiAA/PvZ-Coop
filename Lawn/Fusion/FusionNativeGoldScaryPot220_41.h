#pragma once
#include <cstdint>
#include <string>
class Plant;class Board;class GridItem;
namespace Sexy {class Graphics;}
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceGoldScaryPot220_41(const Plant*);
bool InitializeNativeSourceGoldScaryPot220_41(Plant*);
bool UpdateNativeSourceGoldScaryPot220_41(Plant*);
bool GetNativeSourceGoldScaryPotPose220_41(const Plant*,SourceAttackTimelinePose41&);
bool CanFeedNativeSourceGoldScaryPot220_41(const Plant*,uint16_t donorKind);
bool FeedNativeSourceGoldScaryPot220_41(Plant*,uint16_t donorKind);
bool HitNativeSourceGoldScaryPot220_41(Plant*);
bool EnsureNativeSourceScaryPotGoldGrid220_41(Board*,std::string* error=nullptr);
bool DrawNativeSourceScaryPotGoldGrid220_41(GridItem*,Sexy::Graphics*);
void UpdateNativeSourceScaryPotGoldGrid220_41(GridItem*);
}
