#pragma once
#include "FusionSourceLoonNut41Rules.h"
class Board;class Projectile;
namespace LawnFusion {
struct NativePlant41Key;
enum class NativeSourceLoonNut41Probe:uint8_t {Unavailable,SourceNull,Ready};
NativeSourceLoonNut41Probe ProbeNativeSourceLoonNut41(Board*,int column,int row,uint16_t sourcePlantKind,const NativePlant41Key* continuation=nullptr);
bool CanCreateNativeSourceLoonNut41(Board*,int column,int row,uint16_t sourcePlantKind,const NativePlant41Key* continuation=nullptr);
Projectile* CreateNativeSourceLoonNut41(Board*,int column,int row,uint16_t sourcePlantKind,const NativePlant41Key* continuation=nullptr);
bool SetNativeSourceLoonNutDamage41(Projectile*,int actualDamage);
bool SetNativeSourceLoonNutDirection41(Projectile*,uint8_t actualDirection);
}
