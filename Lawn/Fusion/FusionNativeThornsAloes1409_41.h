#pragma once
class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceThornsAloes1409_41(const Plant*);
bool InitializeNativeSourceThornsAloes1409_41(Plant*);
bool UpdateNativeSourceThornsAloes1409_41(Plant*);
bool InvokeNativeSourceThornsAloes1409_41(Plant*,bool animation,Projectile*&);
bool GetNativeSourceThornsAloes1409Pose41(const Plant*,SourceAttackTimelinePose41&);
bool ChargeNativeSourceThornsAloes1409_41(Plant*);
void InfluenceNativeSourceThornsAloes1409ByIce41(Plant*);
bool RestoreNativeSourceThornsAloes1409Clock41(Plant*);
}
