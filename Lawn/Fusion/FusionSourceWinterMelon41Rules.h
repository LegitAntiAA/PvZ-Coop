#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion {
struct SourceWinterCloud41State {
 bool ready=false,melonSputter=false;
 uint8_t status=35; // Actual PlantStatus35/36/37, copied by AnimSummon.
 float shootTimer=0; // Actual Cloud+38; native Projectile owns the root age.
};
inline bool SourceWinterCloud41Valid(const SourceWinterCloud41State&s)
{return std::isfinite(s.shootTimer)&&s.shootTimer>=0.f&&s.shootTimer<=.5f&&s.status>=35&&s.status<=37&&
 (s.ready||(!s.melonSputter&&s.status==35&&s.shootTimer==0.f));}
inline bool SourceWinterCloud41Fresh(const SourceWinterCloud41State&s)
{return !s.ready&&SourceWinterCloud41Valid(s);}
inline uint8_t SourceWinterMelon41Status(int32_t stacks)
{return stacks>60?37:stacks>30?36:35;}
inline int SourceWinterCloud41Density(int columns,uint8_t status)
{return status==35?columns/3:status==36?columns/2:columns;}
inline bool SourceWinterMelon176Scale41Valid(float value)
{return std::isfinite(value)&&value>=.16f&&value<=.4f;}
}
