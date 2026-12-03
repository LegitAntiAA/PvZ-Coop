#pragma once
class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceUltimateFume904_41(const Plant*);
bool InitializeNativeSourceUltimateFume904_41(Plant*);
bool UpdateNativeSourceUltimateFume904_41(Plant*);
bool CanInvokeNativeSourceUltimateFume904_41(const Plant*);
bool InvokeNativeSourceUltimateFume904_41(Plant*,bool animShoot,Projectile*&);
bool GetNativeSourceUltimateFume904Pose41(const Plant*,SourceAttackTimelinePose41&);
}
