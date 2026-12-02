#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion {
// Appended SourceAttackPhase41 values. The shared Scaredy stepper never owns
// these cursors; only the per-profile Thrower receiver advances them.
constexpr uint8_t kSourceThrowerIdle41=7,kSourceThrowerShoot41=8,
 kSourceThrowerShoot2_41=9,kSourceThrowerGrow41=10;
struct SourceThrower41Profile {
 uint16_t kind,primary,secondary;
 float interval,flightSeconds;
 const char*muzzle;const char*secondaryState;
 float duration,marker,entryFade,exitAt,exitFade;
 float secondDuration,secondMarker,secondEntryFade,secondExitAt,secondExitFade;
 bool secondSpeed,anyState,secondaryFirst,grow,fireLayer,potShootSpeed;
};
inline constexpr SourceThrower41Profile sourceThrower41Profiles[]={
 {1210,119,120,3,1,"Cabbagepult_basket/Cornpult_kernal","shoot2",1,.4f,0,1,0,1,.4f,0,1,0,false,false,false,true,false,false},
 {1343,186,0,3,1.5f,"Cabbagepult_cabbage/Cabbagepult_cabbage_1","",1,.33333334f,.25f,.9419855f,.09945357f,0,0,0,0,0,false,true,false,false,false,false},
 {1363,196,197,3,1.5f,"Cabbagepult_cabbage/Cabbagepult_cabbage_1","shoot 0",1,.33333334f,.25f,.9419855f,.09945357f,1,.33333334f,.25f,.75f,.25f,true,true,false,false,false,false},
 {1375,200,0,3,1.5f,"Shoot","",1,.31666666f,.1f,1,0,0,0,0,0,0,false,false,false,false,true,false},
 {1378,203,0,3,1.5f,"Shoot","",1,.33333334f,.25f,.9419855f,.09945357f,0,0,0,0,0,false,true,false,false,false,false},
 {1411,225,226,3,1.5f,"Shoot","shoot2",1,.33333334f,.25f,.9419855f,.09945357f,1,.33333334f,.25f,.98127574f,.018724263f,true,false,true,false,false,false},
 {1439,242,0,2.25f,1.5f,"Shoot","",.5f,.25f,.1f,1,0,0,0,0,0,0,false,false,false,false,true,false},
 {1491,260,0,1,1.5f,"Shoot","",1,.31666666f,0,1,0,0,0,0,0,0,false,false,false,false,false,true},
};
inline const SourceThrower41Profile* FindSourceThrower41(uint16_t kind)
{for(const auto&p:sourceThrower41Profiles)if(p.kind==kind)return &p;return nullptr;}
inline float SourceThrower41Duration(const SourceThrower41Profile&p,uint8_t phase)
{return phase==kSourceThrowerIdle41||phase==kSourceThrowerGrow41?2.f:phase==kSourceThrowerShoot2_41?p.secondDuration:p.duration;}
inline float SourceThrower41Marker(const SourceThrower41Profile&p,uint8_t phase)
{return phase==kSourceThrowerShoot2_41?p.secondMarker:p.marker;}
inline const char*SourceThrower41StateName(const SourceThrower41Profile&p,uint8_t phase)
{return phase==kSourceThrowerIdle41?"idle":phase==kSourceThrowerGrow41?"grow":phase==kSourceThrowerShoot2_41?p.secondaryState:"shoot";}
inline float SourceThrower41PotSpeed(const SourceThrower41Profile&p,float interval,float speedAdder,float animationSpeed)
{
 if(!p.potShootSpeed)return animationSpeed;
 const float divisor=(std::fmax)(.01f,1.f+speedAdder);
 const float deadline=(std::fmax)(.04f,interval/divisor*.95f-.06f);
 return (std::fmax)(animationSpeed,p.duration/deadline);
}
// Independent actual IEnumerator fields for1375. startedNativeTick only
// anchors its first yield to the existing native clock; it never ticks itself.
struct SourceIceCabbage41State {
 uint8_t phase=0;float elapsed=0,restoreSpeed=0,remaining=0;int32_t startedNativeTick=0;
};
inline bool SourceIceCabbage41Valid(const SourceIceCabbage41State&s)
{
 if(!std::isfinite(s.elapsed)||!std::isfinite(s.restoreSpeed)||!std::isfinite(s.remaining))return false;
 if(!s.phase)return !s.elapsed&&!s.restoreSpeed&&!s.remaining&&!s.startedNativeTick;
 if(s.phase>2||s.startedNativeTick<0||s.restoreSpeed<.9f||s.restoreSpeed>1.1f)return false;
 return s.phase==1?s.elapsed>=0&&s.elapsed<=3.011f&&s.remaining==0:
  s.elapsed>=3&&s.elapsed<=3.011f&&s.remaining>=0&&s.remaining<=1.5f;
}
}
