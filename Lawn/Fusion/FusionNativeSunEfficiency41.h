#pragma once
class Board;
namespace LawnFusion {
struct SourceDelayedAction41;
// Currency is authoritative on the existing host Board. Peers adopt currentSun.
void ApplyNativeSourceSunEfficiency41(Board*,int& amount);
int GetNativeSourceMaximumSun41(const Board*);
bool GrantNativeSourceSunPuff209_41(Board*);
void ResumeNativeSourceSunPuff209_41(Board*,const SourceDelayedAction41&);
}
