#pragma once
#include <cstdint>
#include <array>
#include <vector>
class Board;class LawnApp;class Projectile;
namespace LawnFusion {
struct NativeSourceAirProjectile41Key {
 Board*board=nullptr;LawnApp*app=nullptr;
 uint64_t lifetimeSerial=0;uint32_t epoch=0,uid=0,instanceToken=0;
 uint16_t id=0;uint8_t kind=0;
};
// Actual component shape in Board pixels, before integer/AABB rounding.
// A disabled shape is retained, but must not participate in overlap queries.
enum class NativeSourceAirCollider41Shape:uint8_t {Box,Circle};
struct NativeSourceAirCollider41 {
 NativeSourceAirCollider41Shape shape=NativeSourceAirCollider41Shape::Box;
 bool hasCol=false,enabled=false;
 std::array<std::array<float,2>,4>corners{};
 float centerX=0,centerY=0,radius=0;
};
bool QueryNativeSourceAirProjectileCollider41(const NativeSourceAirProjectile41Key&,NativeSourceAirCollider41&);
// Host candidate snapshot in native collider-registration order, using the
// existing obstacle storage. It is not Bullet.targetProjectiles (default null).
bool CaptureNativeSourceAirProjectileList41(Board*,std::vector<NativeSourceAirProjectile41Key>&);
bool TryBindNativeSourceAirProjectile41(Projectile*,NativeSourceAirProjectile41Key&);
// No HP/team/enabled policy. A missing component and unavailable geometry are
// different outcomes; the bool result reports capability, hasCol the reference.
bool QueryNativeSourceAirProjectileCenter41(const NativeSourceAirProjectile41Key&,float&x,float&y,bool&hasCol,bool&enabled);
bool DamageNativeSourceAirProjectile41(const NativeSourceAirProjectile41Key&,int raw,int*overflow=nullptr);
bool DieNativeSourceAirProjectile41(const NativeSourceAirProjectile41Key&);
// Existing real Drown OnTriggerEnter writes HP directly; no FlashUpdate alias.
bool SubtractNativeSourceDrownProjectileHealth41(Projectile*,int raw);
bool InitializeNativeSourceAirProjectile41(Projectile*); // Actual birth only, not client adoption.
}
