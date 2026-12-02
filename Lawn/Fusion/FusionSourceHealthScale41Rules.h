#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion {
struct SourceZombieHealthScale41 {
 int64_t health=0,maximum=0;int first=0,firstMaximum=0,second=0,secondMaximum=0;
};
// Actual Lawnf.SetZombieHealth: LONG/I32 -> F32 multiply -> truncation back
// to the respective source integer. No minimum HP or fractional-health alias.
inline bool TrySourceZombieHealthScale41(const SourceZombieHealthScale41&in,float factor,SourceZombieHealthScale41&out)
{
 if(!std::isfinite(factor)||factor<=0)return false;auto next=in;
 const auto wide=[&](int64_t value,int64_t&result){const volatile float source=float(value);const volatile float product=source*factor;
  if(!std::isfinite(product)||double(product)<-9223372036854775808.||double(product)>=9223372036854775808.)return false;result=int64_t(product);return true;};
 const auto narrow=[&](int value,int&result){const volatile float source=float(value);const volatile float product=source*factor;
  if(!std::isfinite(product)||double(product)<-2147483648.||double(product)>=2147483648.)return false;result=int(product);return true;};
 if(!wide(in.health,next.health)||!wide(in.maximum,next.maximum)||!narrow(in.first,next.first)||!narrow(in.firstMaximum,next.firstMaximum)||
    !narrow(in.second,next.second)||!narrow(in.secondMaximum,next.secondMaximum))return false;
 out=next;return true;
}
}
