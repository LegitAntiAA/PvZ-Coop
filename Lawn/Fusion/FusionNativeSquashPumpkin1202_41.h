#pragma once
#include <cstdint>
class Plant;class Board;class Projectile;
namespace LawnFusion {
struct NativePlant41Key;
bool NativeSourceSquashPumpkin1202Holds41(const Plant*);
bool NativeSourceSquashPumpkin1202Attribute41(const NativePlant41Key&);
Projectile* CreateNativeSourceLittleSquash1202_41(Plant*,uint16_t report,int capturedDamage);
}
