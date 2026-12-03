#pragma once
class Plant;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceApple223_41(const Plant*);
bool InitializeNativeSourceApple223_41(Plant*);
bool UpdateNativeSourceApple223_41(Plant*);
bool InsteadNativeSourceApple223_41(Plant*,int raw);
bool GetNativeSourceApple223Pose41(const Plant*,SourceAttackTimelinePose41&);
}
