#pragma once
class Zombie;
namespace LawnFusion {
// Actual boss field; unsupported worlds do not invent its value.
bool NativeSourceSnowBossStand22841(const Zombie*,bool& stand);
bool TryGetNativeSourceSnowBoss22841(const Zombie*,bool& boss);
}
