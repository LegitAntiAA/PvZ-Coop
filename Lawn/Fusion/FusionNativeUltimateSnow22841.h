#pragma once
class Zombie;
namespace LawnFusion {
// AnimUIOver.Die actual snowBoss initialization; source fields only.
bool InitializeNativeSourceSnowBoss22841(Zombie*,int maximumHealth);
// Actual boss field; unsupported worlds do not invent its value.
bool NativeSourceSnowBossStand22841(const Zombie*,bool& stand);
bool TryGetNativeSourceSnowBoss22841(const Zombie*,bool& boss);
}
