#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion {
struct SourceFireOcean41State {bool ready=false;int32_t damage=0,report=0;float remaining=0,soundRemaining=0;};
inline bool SourceFireOcean41Fresh(const SourceFireOcean41State&s){return !s.ready&&!s.damage&&!s.report&&!s.remaining&&!s.soundRemaining;}
inline bool SourceFireOcean41Valid(const SourceFireOcean41State&s){return s.ready&&s.damage>=0&&s.report>=-1&&std::isfinite(s.remaining)&&std::abs(s.remaining)<=4294967296.f&&std::isfinite(s.soundRemaining)&&s.soundRemaining>=-.011f&&s.soundRemaining<=10;}
inline bool SourceFireOcean41Status(int s){return s>=0&&s!=3&&s!=9&&s!=10&&s!=12&&s!=16&&s!=20&&s!=21&&s!=23&&s!=24&&s!=44;}
}
