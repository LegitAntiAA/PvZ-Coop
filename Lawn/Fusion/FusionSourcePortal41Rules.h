#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace LawnFusion {
// PortalEffect: BaseEffect.totalDuration+1C and PortalEffect.duration+30.
// D24010 copies totalDuration during replacement; remaining takes max.
struct SourcePortalEffect41State {bool present=false;float elapsed=0,remaining=0;};
inline bool SourcePortalEffect41Valid(const SourcePortalEffect41State& s)
{return std::isfinite(s.elapsed)&&s.elapsed>=0&&std::isfinite(s.remaining)&&s.remaining>=0&&
 (s.present||(s.elapsed==0&&s.remaining==0));}
inline bool SourcePortalBoss41(uint16_t k)
{switch(k){case 43:case 44:case 46:case 212:case 218:case 219:case 220:case 221:case 222:case 223:case 224:case 228:case 229:case 230:case 231:case 234:case 235:case 243:case 244:case 249:case 259:case 260:case 261:case 339:return true;default:return false;}}
inline bool SourcePortalNoOp41(uint16_t k){return k==54||k==60;}
inline bool TryAttachSourcePortal41(SourcePortalEffect41State& s,float seconds)
{if(!SourcePortalEffect41Valid(s)||!std::isfinite(seconds)||seconds<0)return false;
 s.remaining=s.present?(std::max)(seconds,s.remaining):seconds;s.present=true;return true;}
}
