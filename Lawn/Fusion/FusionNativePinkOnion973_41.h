#pragma once
class Plant;class Zombie;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourcePinkOnion973_41(const Plant*);
bool InitializeNativeSourcePinkOnion973_41(Plant*);
bool UpdateNativeSourcePinkOnion973_41(Plant*);
bool SetNativeSourcePinkOnion973Main41(Plant*);
bool IsNativeSourcePinkOnion973Main41(const Plant*);
bool GetNativeSourcePinkOnion973Pose41(const Plant*,SourceAttackTimelinePose41&);
void NativeSourcePinkOnion973ZombieRemoving41(Zombie*);
}
