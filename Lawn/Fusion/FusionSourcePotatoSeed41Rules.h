#pragma once
#include <cstdint>
namespace LawnFusion {
// Actual PotatoSeed.theColumn/theRow. Its Vx/Vy/detaVy are projected into
// existing native Projectile velocity/acceleration, not duplicated here.
struct SourcePotatoSeed41State {uint8_t column=255,row=255;};
inline bool SourcePotatoSeed41Fresh(const SourcePotatoSeed41State&s)
{return s.column==255&&s.row==255;}
inline bool SourcePotatoSeed41Valid(const SourcePotatoSeed41State&s)
{return s.column<10&&s.row<6;}
}
