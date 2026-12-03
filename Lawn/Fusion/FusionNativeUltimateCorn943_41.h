#pragma once
class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceUltimateCorn943_41(const Plant*);
bool InitializeNativeSourceUltimateCorn943_41(Plant*);
bool UpdateNativeSourceUltimateCorn943_41(Plant*);
bool CanInvokeNativeSourceUltimateCorn943_41(const Plant*);
bool InvokeNativeSourceUltimateCorn943_41(Plant*,bool animShoot,bool alternate,Projectile*&returned);
bool GetNativeSourceUltimateCorn943Pose41(const Plant*,SourceAttackTimelinePose41&);
}
