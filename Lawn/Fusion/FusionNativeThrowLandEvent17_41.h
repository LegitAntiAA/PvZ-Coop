#pragma once
#include <cstdint>
class Plant;class Projectile;class Board;class LawnApp;
namespace LawnFusion {
using NativeThrowLandEvent17Callback41=void(*)(Plant*,Projectile*);
struct NativeThrowLandEvent17Subscription41 {
 uint32_t uid=0,token=0;uint16_t kind=0xffff,netId=0;
 NativeThrowLandEvent17Callback41 callback=nullptr;
};
bool RegisterNativeSourceThrowLandEvent17_41(Plant*,NativeThrowLandEvent17Callback41);
void UnregisterNativeSourceThrowLandEvent17_41(Plant*,NativeThrowLandEvent17Callback41);
// MoveWay_throw.PositionUpdate: virtual HitLand first, then Event17 on the same
// allocated object. An ordinary native Die is permitted; recycled UIDs are not.
void DispatchNativeSourceThrowLandEvent17_41(Projectile*);
class NativeSourceThrowLandEvent17Scope41 {
 Board* board=nullptr;LawnApp* app=nullptr;uint64_t serial=0;
 uint32_t epoch=0,uid=0;uint16_t netId=0,kind=0;
public:
 explicit NativeSourceThrowLandEvent17Scope41(Projectile*);
 ~NativeSourceThrowLandEvent17Scope41();
 NativeSourceThrowLandEvent17Scope41(const NativeSourceThrowLandEvent17Scope41&)=delete;
 NativeSourceThrowLandEvent17Scope41&operator=(const NativeSourceThrowLandEvent17Scope41&)=delete;
};
}
