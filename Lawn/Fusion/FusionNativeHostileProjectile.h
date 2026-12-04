#ifndef LAWN_FUSION_NATIVE_HOSTILE_PROJECTILE_H
#define LAWN_FUSION_NATIVE_HOSTILE_PROJECTILE_H

#include <cstdint>
class Board;
class Plant;
class Projectile;class Zombie;

namespace LawnFusion
{
struct NativeSuperCherryStart
{
    uint32_t targetGeneration=0;
    uint16_t targetId=0;
    int birthAge=0;
    bool plantContact=false;
};
Projectile* CreateNativeSourceBlackJackbox233(Zombie*,float shootX,float shootY);
Projectile* SpawnNativeSourcePlanarProjectile(Board* board,uint16_t kind,int row,int damage,
    float centerX,float centerY,float velocityX,float velocityY,float gravityY,bool isZombieBullet,bool sourceRevision41=false);
Projectile* TryMakeNativeHostileCatapult343(Board*,Plant*,int row,float shootX,float shootY,uint16_t bulletKind,bool sourceRevision41=false);
Projectile* TryMakeNativeHostileBasketball(Board* board,Plant* target,int row,
    float rawShootCenterX,float rawShootY,bool sourceRevision41=false);
// Contact captures the selected target full generation and commits a real
// BombCherry birth. Its Start continuation must not run inside this contact.
using NativeSuperCherryContact=bool(*)(Projectile*,Plant* selectedTarget,bool plantContact);
bool IsNativeSourceSuperCherryProjectile(const Projectile*);
bool UpdateNativeSourceSuperCherryProjectile(Projectile*,NativeSuperCherryContact);
// Existing carrier remains alive until its next native Update; no world clock.
bool QueueNativeSuperCherryStart(Projectile*,Plant* selectedTarget,bool plantContact);
bool CanInvokeNativeSourceHostileCherry3Land41(const Projectile*);
bool InvokeNativeSourceHostileCherry3Land41(Projectile*);
// Source41 contact executes immediately; the Reference231 queue remains below.
bool PrepareNativeSourceSuperCherry41(Board*);
Projectile* CreateNativeSourceNpcCherry41(Zombie*,int row,float x,float y,int raw,uint8_t status=0);
bool UpdateNativeSuperCherryStart(Projectile*);
bool IsNativeSourcePlanarProjectile(const Projectile* projectile);
bool UpdateNativeSourcePlanarProjectile(Projectile* projectile);
bool ApplyNativeSourceBasketballPlantHit41(Projectile*,Plant*);
bool ApplyNativeSourceBlackJackbox233PlantHit41(Projectile*,Plant*);
bool ApplyNativeSourceBlackJackbox233Hit41(Projectile*,int actualRow);
bool CanInvokeNativeSourceBlackJackbox233Land41(const Projectile*);
}

#endif
