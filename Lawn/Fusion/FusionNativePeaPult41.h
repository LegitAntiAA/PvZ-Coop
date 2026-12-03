#pragma once
class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourcePeaPult41(const Plant*);
bool CanInvokeNativeSourcePeaPult41(const Plant*);
struct NativeSnapshotFrame;void ProjectNativeSourcePeaPult41Frame(NativeSnapshotFrame&);
bool InitializeNativeSourcePeaPult41(Plant*);
bool UpdateNativeSourcePeaPult41(Plant*);
bool InvokeNativeSourcePeaPult41(Plant*,bool animShoot,Projectile*&);
bool GetNativeSourcePeaPult41Pose(const Plant*,SourceAttackTimelinePose41&);
bool NativeSourcePeaPultBeforeProjectileDie41(Projectile*);
bool StepNativeSourcePeaPultReceiver267_41(Projectile*);
}
