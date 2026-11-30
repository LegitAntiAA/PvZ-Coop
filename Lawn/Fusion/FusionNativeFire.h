#ifndef LAWN_FUSION_NATIVE_FIRE_H
#define LAWN_FUSION_NATIVE_FIRE_H
class Board;
class Plant;
class Projectile;
class Zombie;
#include <cstdint>
namespace LawnFusion
{
bool UpdateNativeSourceTorch41(Plant*);
bool InitializeNativeSourceDoomTorch41(Plant*);
bool CanChargeNativeSourceDoomTorch41(const Plant*,float sourceSeconds);
bool ChargeNativeSourceDoomTorch41(Plant*,float sourceSeconds);
void UpdateNativeSourceDoomTorchCharge41(Plant*);
bool HandleNativeTorchwood(Plant* plant);
// One already-observed physical contact. Policy must be the REAL source kind;
// success commits actual metadata/fresh allocation before retiring the input.
bool TryConvertNativeTorchProjectile(Plant*,Projectile*,uint16_t sourceTorchKind,bool& counted);
// Actual IceBlover KeepEffect: captured caller stamp survives its preceding Die.
bool ConvertNativeSourceBloverSnow97_41(Board*,Projectile*,uint16_t callerKind,uint16_t callerId,uint32_t callerToken);
bool ConvertNativeSourceKelpTorch41(Plant*,Projectile*);
bool IsNativeHotProjectile(const Projectile* projectile);
bool ApplyNativeSourcePurple110Impact41(Projectile*,Zombie*);
bool ApplyNativeSourceFireZombieDamage41(Projectile*,Zombie*,bool warm,int primarySourceType=0);
bool ApplyNativeFireImpact(Projectile* projectile, Zombie* primary);
void NativeWarmAfterDamage(Zombie* target);
// Source Zombie.JalaedExplode: radius1 at source Shadow+Y.7, rows+/-1,
// excludes the source, shieldless damage, optional Warm after each hit.
void ApplyNativeFireSourceExplosion(Zombie* source,int damage = 100,bool warm = true);
// Source BombCherry.Explode: one heal per overlapping CherryNut collider.
void HealNativeCherryNutFromCircle(Board* board,double centerX,double centerY,int row,
    int amount = 100,double radius = 1.5);
}
#endif
