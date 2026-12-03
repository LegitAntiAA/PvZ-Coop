#pragma once
class Plant;class Zombie;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourcePuffSquash1370_41(const Plant*);
bool InitializeNativeSourcePuffSquash1370_41(Plant*);
bool UpdateNativeSourcePuffSquash1370_41(Plant*);
bool CrashedNativeSourcePuffSquash1370_41(Plant*,Zombie*);
void NativeSourcePuffSquash1370Projected41(Plant*);
bool GetNativeSourcePuffSquash1370Pose41(const Plant*,SourceAttackTimelinePose41&);
}
