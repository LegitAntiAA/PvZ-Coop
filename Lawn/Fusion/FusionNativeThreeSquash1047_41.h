#pragma once
class Plant;class Board;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;struct SourceDelayedAction41;
bool IsNativeSourceThreePeaterLeaf41(const Plant*);
bool InitializeNativeSourceThreePeaterLeaf41(Plant*);
bool UpdateNativeSourceThreePeaterLeaf41(Plant*);
bool InvokeNativeSourceThreePeaterLeaf41(Plant*,bool anim,Projectile*&);
bool GetNativeSourceThreePeaterLeafPose41(const Plant*,SourceAttackTimelinePose41&);
void NativeSourceFlyingThree962Removing41(Plant*,int sourceReason);
void ResumeNativeSourceThreePeaterLeafExtra41(Board*,const SourceDelayedAction41&);
}
