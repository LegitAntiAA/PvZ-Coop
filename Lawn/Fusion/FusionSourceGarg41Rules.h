#pragma once
#include <cstdint>
namespace LawnFusion {
constexpr bool FusionSourceGargFamily41Kind(uint16_t kind)
{return kind==76||kind==233||kind==240||kind==241;}
// Actual ArmedGargantuar.EyeType: Red0/Blue1/Green2/Yellow3.
constexpr bool SourceArmedEye23341Valid(uint16_t kind,uint8_t eye)
{return eye<=3&&(kind==233||eye==0);}
enum SourceGoldGarg241Flag41:uint8_t {
 SourceGoldGargPurified241=1,SourceGoldGargPardoded241=2,
 SourceGoldGargBigCrash241=4,SourceGoldGargWudi241=8
};
// Four actual bools at+688..691. No derived phase/scale/list alias.
constexpr bool SourceGoldGarg241FlagsValid(uint16_t kind,uint8_t flags)
{return !(flags&~15u)&&(kind==241||flags==0);}
}
