#pragma once
#include <cmath>
#include <cstdint>
class Projectile;
namespace LawnFusion {
// Actual LittleCabbageSquash fields: row/position/age live on the native AUX.
// x=2,y=7 are source constants at every actual203 land, not extra state.
struct SourceLittleCabbage41State {
 bool ready=false;
 int32_t damage=0,report=-1;
 uint8_t splitDepth=0,eventMask=0;
 float speed=1,dy=0;
};
inline constexpr float kSourceLittleCabbage41Events[]={.48333332f,1.4666667f,2.1333334f};
inline constexpr int kSourceLittleCabbage41MaxAge=225;
inline bool SourceLittleCabbage41Fresh(const SourceLittleCabbage41State&s)
{return !s.ready&&s.damage==0&&s.report==-1&&!s.splitDepth&&!s.eventMask&&s.speed==1&&s.dy==0;}
inline bool SourceLittleCabbage41Valid(const SourceLittleCabbage41State&s)
{
 if(!s.ready)return SourceLittleCabbage41Fresh(s);
 const bool progress=s.eventMask==0||s.eventMask==1||s.eventMask==3||s.eventMask==7;
 return s.damage>=0&&s.report==1378&&s.splitDepth<=2&&progress&&(s.splitDepth<2||!s.eventMask)&&
  std::isfinite(s.speed)&&s.speed>=.95f&&s.speed<=1.05f&&(s.eventMask||s.speed==1)&&std::isfinite(s.dy)&&s.dy>=0;
}
// Root renderer bridge: own model, actual base idle speed2 plus additive shoot
// layer1 weight1. clipSeconds is an exact shoot-event cursor, not render time.
bool GetNativeSourceLittleCabbage41NodePoint(const Projectile*,const char* path,float clipSeconds,float&x,float&y);
}
