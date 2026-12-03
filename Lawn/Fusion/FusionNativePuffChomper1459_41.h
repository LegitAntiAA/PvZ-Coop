#pragma once
class Plant;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourcePuffChomper1459_41(const Plant*);
bool InitializeNativeSourcePuffChomper1459_41(Plant*);
bool UpdateNativeSourcePuffChomper1459_41(Plant*);
bool NativeSourcePuffChomper1459Started41(const Plant*);
bool NativeSourcePuffChomper1459Ground41(const Plant*,float&,float&);
void AdoptNativeSourcePuffChomper1459Position41(Plant*);
void NativeSourcePuffChomper1459Moved41(Plant*);
bool GetNativeSourcePuffChomper1459Pose41(const Plant*,SourceAttackTimelinePose41&);
}
