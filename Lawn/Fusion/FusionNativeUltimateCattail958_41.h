#pragma once
class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceUltimateCattail958_41(const Plant*);
bool InitializeNativeSourceUltimateCattail958_41(Plant*);
bool UpdateNativeSourceUltimateCattail958_41(Plant*);
bool ChargeNativeSourceUltimateCattail958_41(Plant*,int value=1);
bool CanInvokeNativeSourceUltimateCattail958_41(const Plant*);
bool InvokeNativeSourceUltimateCattail958_41(Plant*,bool animShoot,Projectile*&);
bool InvokeNativeSourceUltimateCattail958Shoot2_41(Plant*,Projectile*&);
bool GetNativeSourceUltimateCattail958Pose41(const Plant*,SourceAttackTimelinePose41&);
}
