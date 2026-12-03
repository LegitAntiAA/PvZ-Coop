#pragma once
#include <cstdint>
class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
Projectile* EmitNativeSourceThreeMine1240Bullet41(Plant*,int raw,int row,uint8_t way,float x,float y);
bool InitializeNativeSourceThreeMine1240_41(Plant*);
bool UpdateNativeSourceThreeMine1240_41(Plant*);
bool CrashedNativeSourceThreeMine1240_41(Plant*);
bool NativeSourceThreeMine1240Invincible41(const Plant*);
bool GetNativeSourceThreeMine1240BodyPose41(const Plant*,SourceAttackTimelinePose41&);
}
