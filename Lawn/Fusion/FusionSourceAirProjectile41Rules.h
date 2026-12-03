#pragma once
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
namespace LawnFusion {
struct SourceAirProjectile41State {int32_t health=0;float flashTimer=0;bool dying=false;};
inline bool SourceAirProjectile41Fresh(const SourceAirProjectile41State&s)
{return !s.health&&!s.flashTimer&&!s.dying;}
inline bool SourceAirProjectile41Valid(const SourceAirProjectile41State&s)
{return std::isfinite(s.flashTimer)&&s.flashTimer>=0&&s.flashTimer<=.2f;}
inline int32_t SourceAirProjectile41Subtract(int32_t value,int32_t raw)
{return std::bit_cast<int32_t>(uint32_t(value)-uint32_t(raw));}
inline int32_t SourceAirProjectile41Overflow(int32_t before,int32_t raw)
{const int32_t delta=SourceAirProjectile41Subtract(raw,before);return delta<0?0:delta;}
inline int32_t SourceAirProjectile41ToInt(int64_t value)
{return value>(std::numeric_limits<int32_t>::max)()?(std::numeric_limits<int32_t>::max)():std::bit_cast<int32_t>(uint32_t(value));}
}
