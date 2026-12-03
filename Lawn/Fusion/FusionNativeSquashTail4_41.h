#pragma once
class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceSquashTail4_41(const Plant*);
bool InitializeNativeSourceSquashTail4_41(Plant*);
bool UpdateNativeSourceSquashTail4_41(Plant*);
bool GetNativeSourceSquashTail4Pose41(const Plant*,SourceAttackTimelinePose41&);
bool NativeSourceSquashTail4Invincible41(const Plant*);
}
