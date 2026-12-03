#pragma once
class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceMelonScaredy1500_41(const Plant*);
bool InitializeNativeSourceMelonScaredy1500_41(Plant*);
bool UpdateNativeSourceMelonScaredy1500_41(Plant*);
bool CanInvokeNativeSourceMelonScaredy1500_41(const Plant*);
bool InvokeNativeSourceMelonScaredy1500_41(Plant*,bool animShoot,Projectile*&);
bool GetNativeSourceMelonScaredy1500Pose41(const Plant*,SourceAttackTimelinePose41&);
}
