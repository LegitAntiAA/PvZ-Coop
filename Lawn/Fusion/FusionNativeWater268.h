#ifndef LAWN_FUSION_NATIVE_WATER268_H
#define LAWN_FUSION_NATIVE_WATER268_H
#include <cstdint>
#include "../../SexyAppFramework/Rect.h"
class Board;class Plant;class Zombie;class Projectile;
namespace LawnFusion
{
struct NativeProjectileData;
// Admission is deliberately narrower than the source family catalog until
// every additional source controller/leaf has a production implementation.
bool IsNativeWater268ImplementedKind(uint16_t kind);
bool InitializeNativeWater268Plant(Plant* plant);
bool UpdateNativeWater268Plant(Plant* plant);
bool UpdateNativeWater268Phase(Plant* plant);
bool DispatchNativeWater268Events(Plant* plant);
bool ApplyNativeWater268Special(Plant* plant);
bool ExplodeNativeKelpPuff41(Plant*);
void NativeWater268PlantRemoving(Plant* plant,int sourceReason);
void NativeSourceTangle41Removing(Plant*);
// Target-hidden policy for existing native holds. New actual Tangle keeps its collider.
bool NativeWater268ZombieCaptured(const Zombie* zombie);
bool NativeWater268ZombieMovementHeld(const Zombie* zombie);
void NativeWater268ZombieRemoving(Zombie* zombie);
bool GetNativeWater268VisualPose(const Plant* plant,const char*& state,float& seconds);
bool GetNativeWater268GrabAnchor(const Plant* plant,float& x,float& y);
bool GetNativeWater268GrabVisualPose(const Plant* plant,const char*& state,float& seconds);
bool GetNativeWater268ShootingVisualPose(const Plant* plant,const char*& state,float& seconds);
const struct FusionShooterTimingProfile* GetNativeWater268Timing(const Plant* plant);
bool SetNativeWater268Grap(Zombie* zombie);
void TickNativeWater268ZombieState(Zombie* zombie);
float GetNativeWater268GrapSpeedFactor(const Zombie* zombie);
Projectile* SpawnNativeWater268Homing(Board* board,uint16_t kind,int row,int damage,
    float centerX,float centerY,float angleRadians);
Zombie* FindNativeSourceCattail41Target(Plant*);
Projectile* CreateNativeSourceTrack41(Plant*,uint16_t kind,int row,int raw,float x,float y,float angle,uint8_t way);
Projectile* CreateNativeSourceGoldIce34_41(Board*,int row,int raw,float x,float y,uint32_t targetFullUid);
Projectile* CreateNativeSourceCactus4Projectile41(Plant*,uint16_t kind,int raw,float x,float y,uint8_t way,int maxHits,bool actualFromPlant=false,float angle=0);
Projectile* SpawnNativeSourceCactus41(Plant*,float x,float y,int rawDamage,bool airborne);
Projectile* SpawnNativeSourceCactusFree41(Plant*,float x,float y,float angleRadians,int rawDamage);
// Shared actual Kelp29/FireKelp30 collision and movement.
bool CaptureNativeSourceCactusFromPlant41(const Projectile*,NativeProjectileData&);
bool UpdateSourceKelp29(Projectile*);
bool SourceKelp29Impact(Projectile*,Zombie*);
bool NativeSourceFireSputter41Allowed(Zombie*);
bool NativeSourceProjectileCircle41Touches(Projectile*,Zombie*,float radius);
bool IsNativeWater268Projectile(const Projectile* projectile);
bool GetNativeWater268ProjectileRect(const Projectile* projectile,Sexy::Rect& rect);
bool UpdateNativeWater268Projectile(Projectile* projectile);
bool ApplyNativeWater268ProjectileImpact(Projectile* projectile,Zombie* target);
}
#endif
