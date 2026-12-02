#pragma once
#include <cstdint>
namespace LawnFusion {
// Actual Bullet_squashMelon.ExtraEffect: the flattened child0 sprite survives
// Bullet.Die and one1s scheduler callback emits59 then calls its HitLand.
// Position/row/age belong to the real native AUX carrier, never another clock.
struct SourceSquashResidue41State {
 bool ready=false;int32_t damage=0,report=-1;bool melonSputter=false;
};
inline bool SourceSquashResidue41Valid(const SourceSquashResidue41State&s)
{return s.ready?s.damage>=0&&s.report==1343:!s.damage&&s.report==-1&&!s.melonSputter;}
}
