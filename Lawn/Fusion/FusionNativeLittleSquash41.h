#pragma once
class Plant;class Projectile;class Board;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
Projectile* CreateNativeSourceNuclear181At41(Board*,int row,float x,float y,float angle,int raw,int report);
Projectile*CreateNativeSourceLittleSquash978_41(Plant*,int capturedMaximum);
bool UpdateNativeSourceLittleSquash41(Projectile*);
bool GetNativeSourceLittleSquash41Pose(const Projectile*,SourceAttackTimelinePose41&);
}
