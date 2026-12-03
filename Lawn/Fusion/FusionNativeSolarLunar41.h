#pragma once
#include <cstdint>
class Board;class Plant;class Projectile;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceSolarLunar41(const Plant*);
bool InitializeNativeSourceSolarLunar41(Plant*);
bool UpdateNativeSourceSolarLunar41(Plant*);
bool InvokeNativeSourceSolarLunar41(Plant*,bool animation,Projectile*&);
bool RestoreNativeSourceSolarLunarClock41(Plant*);
bool RefreshNativeSourceSolarLunarPot41(Plant*);
bool GetNativeSourceSolarLunarPose41(const Plant*,SourceAttackTimelinePose41&);
bool CanActivateNativeSourceSolarLunarSkill41(const Plant*);
bool ActivateNativeSourceSolarLunarSkill41(Plant*);
bool NativeSourceSolarLunarPresent41(const Board*,bool lunar);
bool CanCreateNativeSourceSolarLunar41(Board*,bool lunar);
bool CreateNativeSourceSolarLunar41(Board*,bool lunar);
bool RefreshNativeSourceSolar41(Board*);
bool RefreshNativeSourceLunar41(Board*,bool extend);
void UpdateNativeSourceSolarLunarBoard41(Board*);
bool UpdateNativeSourceSolarLunarAux41(Projectile*);
}
