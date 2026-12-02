#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion {
struct SourceJalaPuff41Shield {
 float x=0,y=0;
 uint8_t row=0;
 bool bound=false;
};
inline bool SourceJalaPuff41ShieldValid(const SourceJalaPuff41Shield& s)
{return std::isfinite(s.x)&&std::isfinite(s.y)&&s.row<=5;}
inline bool SourceJalaPuff41ShieldNeutral(const SourceJalaPuff41Shield& s)
{return s.x==0.f&&s.y==0.f&&!s.row&&!s.bound;}
}
