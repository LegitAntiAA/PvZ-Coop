#pragma once
#include <cstdint>
class LawnApp;class Projectile;class Board;
namespace LawnNet {bool NetSmokeOrdinary7Enabled(LawnApp*);bool NetSmokeUpdateFusionOrdinary7(LawnApp*);void NetSmokeObserveOrdinary7Damage(Projectile*,uint16_t target,uint32_t token,int damage,uint32_t nativeFlags,float beforeTotal,float afterTotal);void NetSmokeObserveOrdinary7Effect(Board*,uint16_t source,uint32_t system,float x,float y,int order);}
