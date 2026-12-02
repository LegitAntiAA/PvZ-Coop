#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion {
// Actual FlyingDragon fields. Age is the existing AUX Projectile age; this
// anchor records its single Animator.SetTrigger("shoot") transition.
struct SourceFlyingDragon979_41State {
 bool ready=false;uint8_t status=0;float speed=10.f,moreX=0;bool attack=false;int32_t shootAnchorAge=-1;
};
inline bool SourceFlyingDragon979Fresh41(const SourceFlyingDragon979_41State&s)
{return !s.ready&&!s.status&&s.speed==10.f&&!s.moreX&&!s.attack&&s.shootAnchorAge==-1;}
inline bool SourceFlyingDragon979Valid41(const SourceFlyingDragon979_41State&s,int age)
{
 return s.ready&&s.status<=2&&std::isfinite(s.speed)&&std::isfinite(s.moreX)&&s.moreX>=0&&
  (s.status?(s.attack&&s.shootAnchorAge>=0&&s.shootAnchorAge<=age):(!s.attack&&s.shootAnchorAge==-1));
}
}
