#pragma once
#include <cstdint>
class Projectile;class Zombie;class Board;
namespace LawnFusion {
struct FusionLobberLaunch;
bool EnsureNativeGeneratedKernel41Effects(Board*,uint16_t kind);
bool IsNativeGeneratedKernel41(const Projectile*);
// Called after the existing Lobber position/gravity integration, not a mover.
bool NativeGeneratedKernel41Contact(Projectile*);
bool ApplyNativeGeneratedKernel41Impact(Projectile*,Zombie*);
bool CanInvokeNativeSourceGeneratedKernelLand41(const Projectile*);
bool InvokeNativeSourceGeneratedKernelLand41(Projectile*);
// Explicit source birth. Existing child API remains legacy by default.
Projectile* EmitNativeSource41KernelChild(Board*,int row,float baseline,const FusionLobberLaunch&,uint16_t kind,int damage,int fromType);
}
