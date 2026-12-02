#pragma once
#include <bit>
#include <cstdint>
namespace LawnFusion {
inline bool SourceShield43Family41(uint16_t kind){return kind==43||kind==1470;}
inline bool SourceShieldReflectionOwner41(uint16_t kind){return SourceShield43Family41(kind)||kind==1467;}
inline int SourceWaterShield1470Energy41(int energy,int value)
{const int32_t n=std::bit_cast<int32_t>(uint32_t(energy)+uint32_t(value));return n>0?n:0;}
inline int SourceWaterShield1470Damage41(int raw,int energy){return energy>0?(raw/2>1?raw/2:1):raw;}
inline bool SourceShieldReflectionForce1000_41(uint16_t kind){return kind==3||kind==23||kind==194;}
inline int SourceShieldReflectionDebit41(uint16_t kind,int raw){return SourceShieldReflectionForce1000_41(kind)?500:raw/2;}
}
