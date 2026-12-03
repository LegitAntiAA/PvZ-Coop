#pragma once
class Plant;class Projectile;class Zombie;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceCabbageCannon41(const Plant*);
bool InitializeNativeSourceCabbageCannon41(Plant*);
bool UpdateNativeSourceCabbageCannon41(Plant*);
bool RestoreNativeSourceCabbageCannonClock41(Plant*);
bool CanInvokeNativeSourceCabbageCannon41(const Plant*);
bool InvokeNativeSourceCabbageCannon41(Plant*,bool animShoot,Projectile*&returned);
Zombie* SearchNativeSourceCabbageCannon41(Plant*); // Actual virtual ThrowerSearchZombie.
bool GetNativeSourceCabbageCannonPose41(const Plant*,SourceAttackTimelinePose41&);
}
