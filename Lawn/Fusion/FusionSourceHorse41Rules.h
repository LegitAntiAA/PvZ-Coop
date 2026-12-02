#pragma once
#include <algorithm>
#include <cstdint>
namespace LawnFusion {
constexpr bool FusionHorseReceiver41Kind(uint16_t kind){return kind==69||kind==232;}
constexpr bool FusionHorseFade41Kind(uint16_t kind){return kind==232||kind==70||kind==251||kind==252;}
// Zombie.FadeDeath: material _Fade=1, subtract fixedDeltaTime=.02f, yield;
// its F32 remainder stays positive after fifty subtractions (51 real yields).
// Existing native fade counter records the number of these yields remaining.
inline int FusionHorseFade41Alpha(int remaining)
{
 if(remaining<0)return 255;float value=1.f;
 for(int i=remaining;i<51;++i)value-=.02f;
 return int((std::clamp)(value,0.f,1.f)*255.f);
}
}
