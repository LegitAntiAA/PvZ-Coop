#pragma once
class Plant;class Board;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;struct SourceDelayedAction41;
bool IsNativeSourceThreeSquash1047_41(const Plant*);
bool InitializeNativeSourceThreeSquash1047_41(Plant*);
bool UpdateNativeSourceThreeSquash1047_41(Plant*);
bool InvokeNativeSourceThreeSquash1047_41(Plant*,bool anim,Projectile*&);
bool GetNativeSourceThreeSquash1047Pose41(const Plant*,SourceAttackTimelinePose41&);
void ResumeNativeSourceThreeSquash1047Extra41(Board*,const SourceDelayedAction41&);
}
