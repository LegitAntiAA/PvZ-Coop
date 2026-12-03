#pragma once
#include <cstdint>
class Plant;class Projectile;class Zombie;class Board;
namespace LawnFusion {
bool IsNativeSourceUltimateTorch41(const Plant*);
bool InitializeNativeSourceUltimateTorch41(Plant*);
bool UpdateNativeSourceUltimateTorch41(Plant*);
void RemoveNativeSourceUltimateTorch41(Plant*);
bool NativeSourceUltimateTorchDie41(Plant*);
bool NativeSourceUltimateTorchContact41(Plant*,Projectile*);
bool EmitNativeSourceUltimateTorchConversion41(Plant*,Projectile*,uint16_t kind,int raw);
bool ConvertNativeSourceUltimateTorchStar41(Plant*,Projectile*,uint16_t kind,int raw);
bool StepNativeSourceUltimateStar41(Projectile*);
bool MoveNativeSourceLunarStar41(Projectile*);
bool HitNativeSourceUltimateTorchProjectile41(Projectile*,Zombie*);
bool TrackNativeSourceUltimateStar41(Projectile*);
bool CollideNativeSourceUltimateStar41(Projectile*);
void NativeSourceUltimateTorchConversionCommitted41(Plant*);
bool IsNativeSourceUltimateTorchConverted41(const Projectile*);
bool MoveNativeSourceUltimateTorchConverted41(Projectile*);
bool HitNativeSourceUltimateTorchConverted41(Projectile*,Zombie*);
}
