#pragma once
#include <cstdint>
namespace LawnFusion {
inline bool SourceCactus4Kind41(uint16_t kind){return kind==21||kind==1079||kind==1103;}
// Actual persistent Animator.rise, plus LanternCactus.Update renderer.enabled.
struct SourceCactus4_41State {bool rise=false,lanternGlow=false;};
inline bool SourceCactus4_41Fresh(const SourceCactus4_41State&s){return !s.rise&&!s.lanternGlow;}
inline bool SourceCactus4_41FieldsValid(uint16_t kind,bool source,const SourceCactus4_41State&s)
{return !source||!SourceCactus4Kind41(kind)?SourceCactus4_41Fresh(s):kind==1079||!s.lanternGlow;}
inline bool SourceCactus4ProjectileOrigin41(int from,uint16_t kind)
{return from==21&&kind==37||from==1103&&kind==47||from==1079&&(kind==38||kind==106);}
}
