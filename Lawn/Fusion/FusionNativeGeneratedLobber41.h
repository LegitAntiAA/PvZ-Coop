#pragma once
#include <cstdint>
class Board;class Projectile;class Zombie;
namespace LawnFusion {
struct FusionLobberLaunch;
bool IsNativeGeneratedLobber41(const Projectile*);
bool PrepareNativeGeneratedLobber41(Board*,uint16_t kind);
bool EnsureNativeGeneratedLobber41Effects(Board*,uint16_t kind);
bool NativeGeneratedLobber41Contact(Projectile*);
bool ApplyNativeGeneratedLobber41Impact(Projectile*,Zombie*);
bool CanInvokeNativeSourceGeneratedLobberLand41(const Projectile*);
bool InvokeNativeSourceGeneratedLobberLand41(Projectile*);
bool CanInvokeNativeSourceMelonClassLand41(const Projectile*);
bool InvokeNativeSourceMelonClassLand41(Projectile*);
bool ApplyNativeSourceSnowBall41LandingSplash(Projectile*);
bool UpdateNativeSourceSquashResidue41(Projectile*);
bool UpdateNativeSourceLittleCabbage41(Projectile*);
Projectile* EmitNativeSource41LobberChild(Board*,int row,float baseline,const FusionLobberLaunch&,uint16_t kind,int damage,int fromType);
}
