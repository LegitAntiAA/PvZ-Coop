#pragma once
#include <cstdint>
class Board;class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceDiamondImitater227_41(const Plant*);
bool InitializeNativeSourceDiamondImitater227_41(Plant*);
bool StartNativeSourceDiamondImitater227_41(Plant*);
bool UpdateNativeSourceDiamondImitater227_41(Plant*);
bool GetNativeSourceDiamondImitater227Pose41(const Plant*,SourceAttackTimelinePose41&);
// Actual ZombieBall class/FireBall prefab, plant59=true. Coordinates are native
// board pixels at the actual Instantiate root; no living Plant/NPC owner.
bool CanCreateNativeSourceDiamondFireBall227_41(Board*,int row,float x,float y);
Projectile* CreateNativeSourceDiamondFireBall227_41(Board*,int row,float x,float y);
}
