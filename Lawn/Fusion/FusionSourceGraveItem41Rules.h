#pragma once
#include "FusionCatalog.h"
#include <cmath>
#include <cstdint>
#include <vector>
namespace LawnFusion {
struct SourceGraveRise41 {uint16_t kind=0;float offsetY=-3;};
struct NativeSourceGraveItem41State {bool ready=false;uint8_t variant=0;float health=800;std::vector<SourceGraveRise41> rises;};
inline bool NativeSourceGraveItem41Valid(const NativeSourceGraveItem41State&s)
{
 if(!s.ready)return !s.variant&&s.health==800&&s.rises.empty();
 if(s.variant>=10||!std::isfinite(s.health)||s.rises.size()>256)return false;
 for(const auto&r:s.rises)if(!FusionFindZombie(r.kind)||!std::isfinite(r.offsetY)||r.offsetY< -3||r.offsetY>0)return false;
 return true;
}
template<class B>void WriteNativeSourceGraveItem41(B&b,const NativeSourceGraveItem41State&s)
{b.WriteU8(s.ready);if(!s.ready)return;b.WriteU8(s.variant);b.WriteF32(s.health);b.WriteU16(uint16_t(s.rises.size()));for(const auto&r:s.rises){b.WriteU16(r.kind);b.WriteF32(r.offsetY);}}
template<class B>bool ReadNativeSourceGraveItem41(B&b,NativeSourceGraveItem41State&s)
{
 if(b.Remaining()<1)return false;const auto ready=b.ReadU8Or();if(ready>1)return false;s={};s.ready=ready!=0;if(!s.ready)return true;
 if(b.Remaining()<7)return false;s.variant=b.ReadU8Or();s.health=b.ReadF32Or();const auto n=b.ReadU16Or();if(n>256||b.Remaining()<size_t(n)*6)return false;
 for(unsigned i=0;i<n;++i){SourceGraveRise41 r;r.kind=b.ReadU16Or();r.offsetY=b.ReadF32Or();s.rises.push_back(r);}return NativeSourceGraveItem41Valid(s);
}
}
