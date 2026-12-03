#pragma once
#include <cstdint>
namespace LawnFusion {
struct SourceSubMelon41State {int32_t damage=0;bool doom=false;};
inline bool SourceSubMelon41Fresh(const SourceSubMelon41State&s){return !s.damage&&!s.doom;}
inline bool SourceSubMelon41Valid(const SourceSubMelon41State&s){return s.damage>=0;}
// Actual nonloop default idle clip root-Y Hermite. run is never triggered by this
// MonoBehaviour; constant X/Z curves contribute no delta. Original root scale.3.
inline double SourceSubMelon41RootY(double time){
 const double t=(time<0?0:time>2?2:time),u=t<1?t:t-1,a=t<1?-.115:-.495238,b=t<1?-.495238:-.115,in=t<1?1.1920929e-7:-1.1920929e-7;
 return (2*u*u*u-3*u*u+1)*a+(-2*u*u*u+3*u*u)*b+(u*u*u-u*u)*in;
}
}
