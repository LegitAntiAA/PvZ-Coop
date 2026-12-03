#pragma once
#include <cstdint>
class Board;class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceIFVBlover961_41(const Plant*);
bool InitializeNativeSourceIFVBlover961_41(Plant*);
bool UpdateNativeSourceIFVBlover961_41(Plant*);
bool CanAimNativeSourceIFVBlover961_41(const Plant*);
bool AimNativeSourceIFVBlover961_41(Plant*,int column,int row,bool all);
bool UpdateNativeSourceIFVWingman961_41(Projectile*);
bool GetNativeSourceIFVBlover961Pose41(const Plant*,SourceAttackTimelinePose41&);
bool GetNativeSourceIFVWingman961Pose41(const Projectile*,SourceAttackTimelinePose41&);
Projectile* CreateNativeSourceIFVIronPea90_41(Board*,int row,float x,float y,int raw);
bool IsNativeSourceIFVIronPea90_41(const Projectile*);
bool MoveNativeSourceIFVIronPea90_41(Projectile*);
bool CollideNativeSourceIFVIronPea90_41(Projectile*);
}
