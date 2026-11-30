#pragma once
#include <cmath>
namespace LawnFusion {
struct NativeCrater41State {bool ready=false,embered=false;float maximum=180,elapsed=0,recover=0;};
inline bool NativeCrater41StateValid(const NativeCrater41State&s){return std::isfinite(s.maximum)&&s.maximum>0&&s.maximum<=180&&std::isfinite(s.elapsed)&&s.elapsed>=0&&s.elapsed<=s.maximum+.03f&&std::isfinite(s.recover)&&s.recover>=0&&s.recover<=1&& (s.ready||(!s.embered&&s.maximum==180&&s.elapsed==0&&s.recover==0));}
template<class Buffer>void WriteNativeCrater41(Buffer&b,const NativeCrater41State&s){b.WriteU8(s.ready);b.WriteU8(s.embered);b.WriteF32(s.maximum);b.WriteF32(s.elapsed);b.WriteF32(s.recover);}
template<class Buffer>bool ReadNativeCrater41(Buffer&b,NativeCrater41State&s){if(b.Remaining()<14)return false;auto r=b.ReadU8Or(),e=b.ReadU8Or();s.ready=r!=0;s.embered=e!=0;s.maximum=b.ReadF32Or();s.elapsed=b.ReadF32Or();s.recover=b.ReadF32Or();return r<=1&&e<=1&&NativeCrater41StateValid(s);}
}
