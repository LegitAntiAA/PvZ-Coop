#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion {
// Actual CannonExplodeSplat fields and Rigidbody2D velocity. Position/rotation/age
// belong to the existing AUX carrier; gravityScale=1, linearDrag=0 in PopCorn.
struct SourceCannonExplodeSplat41State {
 bool ready=false;int32_t damage=0,report=0;uint8_t variant=0;
 float velocityX=0,velocityY=0;
};
inline bool SourceCannonExplodeSplat41Fresh(const SourceCannonExplodeSplat41State&s)
{return !s.ready&&!s.damage&&!s.report&&!s.variant&&!s.velocityX&&!s.velocityY;}
inline bool SourceCannonExplodeSplat41Valid(const SourceCannonExplodeSplat41State&s)
{return s.ready&&s.damage>=0&&s.report>=-1&&s.variant<=2&&std::isfinite(s.velocityX)&&s.velocityX>=-2&&s.velocityX<=2&&std::isfinite(s.velocityY)&&s.velocityY<=5;}
}
