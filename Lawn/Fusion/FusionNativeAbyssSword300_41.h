#pragma once
#include <cstdint>
class Plant;class Projectile;
namespace LawnFusion {
struct NativePlant41Key;struct SourceAttackTimelinePose41;
bool IsNativeSourceAbyssSword300_41(const Plant*);
bool InitializeNativeSourceAbyssSword300_41(Plant*);
bool UpdateNativeSourceAbyssSword300_41(Plant*);
bool CanInvokeNativeSourceAbyssSword300_41(const Plant*);
bool InvokeNativeSourceAbyssSword300_41(Plant*,bool animShoot,Projectile*&returned);
bool GetNativeSourceAbyssSword300Pose41(const Plant*,SourceAttackTimelinePose41&);
bool CanCreateNativeSourceBigSword300_41(const NativePlant41Key&);
Projectile* CreateNativeSourceBigSword300_41(const NativePlant41Key&);
bool UpdateNativeSourceBigSword300_41(Projectile*);
void RetainNativeSourceAbyssSword300Damage41(Plant*);
bool HasNativeSourceSwordStarfruitTarget41(Plant*);
}
