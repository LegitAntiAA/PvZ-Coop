#pragma once
#include <array>
#include <cmath>
#include <cstdint>
namespace LawnFusion {
struct SourceLoonNut41State {int32_t damage=0,hitCount=0;uint8_t direction=0;bool hit=false;};
inline bool SourceLoonNut41Fresh(const SourceLoonNut41State&s){return !s.damage&&!s.hitCount&&!s.direction&&!s.hit;}
inline bool SourceLoonNut41Valid(const SourceLoonNut41State&s){return s.damage>=0&&s.hitCount>=0&&s.direction<=2;}
struct SourceLoonNut41Profile {uint16_t kind;const char*resource;const char*package;};
inline constexpr std::array<SourceLoonNut41Profile,12> sourceLoonNut41Profiles={{
 {1048,"Resources/Board/Loon/LoonCaltropNut.prefab","aux-source41-loon-1048"},
 {1003,"Resources/Board/Loon/LoonCherryNut.prefab","aux-source41-loon-1003"},
 {1012,"Resources/Board/Loon/LoonChomperNut.prefab","aux-source41-loon-1012"},
 {1236,"Resources/Board/Loon/LoonDoomNut.prefab","aux-source41-loon-1236"},
 {1235,"Resources/Board/Loon/LoonFireNut.prefab","aux-source41-loon-1235"},
 {1147,"Resources/Board/Loon/LoonHypnoNut.prefab","aux-source41-loon-1147"},
 {1189,"Resources/Board/Loon/LoonIceNut.prefab","aux-source41-loon-1189"},
 {1215,"Resources/Board/Loon/LoonPortalNut.prefab","aux-source41-loon-1215"},
 {1250,"Resources/Board/Loon/LoonSquashNut.prefab","aux-source41-loon-1250"},
 {3,"Resources/Board/Loon/LoonWallNut.prefab","aux-source41-loon-3"},
 {1006,"Resources/Board/Loon/LoonSunNut.prefab","aux-source41-loon-1006"},
 {931,"Resources/Board/Loon/LoonObsidianWallNut.prefab","aux-source41-loon-931"},
}};
inline int SourceLoonNut41Variant(uint16_t kind){for(unsigned i=0;i<sourceLoonNut41Profiles.size();++i)if(sourceLoonNut41Profiles[i].kind==kind)return int(i);return -1;}
inline bool SourceLoonNut41PayloadReady(uint16_t kind){return kind==3||kind==1003||kind==1006||kind==1012;}
// The exact two-key authored root curve, with the original f32 tangents.
inline float SourceLoonNut41RootPosition(float seconds){const float loops=std::floor(seconds),t=seconds-loops,t2=t*t,t3=t2*t;return loops*11.846666f+(t3-2*t2+t)*11.846666f+(-2*t3+3*t2)*11.846666f+(t3-t2)*11.84667f;}
}
