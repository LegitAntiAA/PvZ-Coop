#pragma once
#include <array>
#include <algorithm>
#include <cstdint>
#include <cmath>
namespace LawnFusion {
struct SourceStormPoint33941 {
 float x=0,y=0;
 bool operator==(const SourceStormPoint33941&)const=default;
};
struct SourceStormQuaternion33941 {
 float x=0,y=0,z=0,w=1;
 bool operator==(const SourceStormQuaternion33941&)const=default;
};
struct SourceStorm339State41 {
 uint8_t skill=0,homeRow=0,tridentRow=0,rushStep=0;
 bool ready=false,dead=false,eventHandled=false,throwRecovered=false,tridentLanded=false,weaponVisible=true,thrownPresent=false;
 float stateTime=0,summonTime=0,groundTime=0,damageTime=0,afterimageTime=0,flightDuration=0,pickupTime=-1,ballAge=0,ballFadeTime=-1;
 SourceStormPoint33941 home{},trident{},flightStart{},moveStart{},moveEnd{},flightTipOffset{},pickupStart{},weapon{};
 SourceStormQuaternion33941 flightRotation{},landingRotation{},pickupRotation{},weaponRotation{};
 uint16_t lightningTarget=0;uint32_t lightningTargetToken=0;
 bool operator==(const SourceStorm339State41&)const=default;
};
inline bool SourceStorm339State41Valid(const SourceStorm339State41&s)
{
 if(s.skill>11||s.homeRow>5||s.tridentRow>5||s.rushStep>10||(!s.lightningTarget!=!s.lightningTargetToken))return false;
 if(s.stateTime<0||s.summonTime<0||s.groundTime<0||s.damageTime<0||s.afterimageTime<0||s.flightDuration<0||s.ballAge<0||
  (s.pickupTime<0&&s.pickupTime!=-1)||(s.ballFadeTime<0&&s.ballFadeTime!=-1))return false;
 for(float t:{s.stateTime,s.summonTime,s.groundTime,s.damageTime,s.afterimageTime,s.flightDuration,s.pickupTime,s.ballAge,s.ballFadeTime})
  if(!std::isfinite(t)||t< -1||t>1000000)return false;
 for(auto p:{s.home,s.trident,s.flightStart,s.moveStart,s.moveEnd,s.flightTipOffset,s.pickupStart,s.weapon})
  if(!std::isfinite(p.x)||!std::isfinite(p.y)||std::abs(p.x)>1000000||std::abs(p.y)>1000000)return false;
 for(auto q:{s.flightRotation,s.landingRotation,s.pickupRotation,s.weaponRotation}){
  if(!std::isfinite(q.x)||!std::isfinite(q.y)||!std::isfinite(q.z)||!std::isfinite(q.w))return false;
  const double n=double(q.x)*q.x+double(q.y)*q.y+double(q.z)*q.z+double(q.w)*q.w;if(n<.99||n>1.01)return false;
 }
 return !s.dead||!s.ready;
}
inline float Storm339Clamp01(float p){return (std::min)((std::max)(p,0.f),1.f);}
inline float Storm339Smooth(float p){p=Storm339Clamp01(p);return p*p*(3.f-2.f*p);}
inline SourceStormPoint33941 Storm339Lerp(SourceStormPoint33941 a,SourceStormPoint33941 b,float t)
{t=Storm339Clamp01(t);return {a.x+(b.x-a.x)*t,a.y+(b.y-a.y)*t};}
inline SourceStormQuaternion33941 Storm339Slerp(SourceStormQuaternion33941 a,SourceStormQuaternion33941 b,float t)
{
 t=Storm339Clamp01(t);float dot=a.x*b.x+a.y*b.y+a.z*b.z+a.w*b.w;
 if(dot<0){dot=-dot;b={-b.x,-b.y,-b.z,-b.w};}
 float x=1-t,y=t;if(dot<.9995f){const float theta=std::acos((std::min)(dot,1.f)),den=std::sin(theta);x=std::sin((1-t)*theta)/den;y=std::sin(t*theta)/den;}
 SourceStormQuaternion33941 q{a.x*x+b.x*y,a.y*x+b.y*y,a.z*x+b.z*y,a.w*x+b.w*y};
 const float n=std::sqrt(q.x*q.x+q.y*q.y+q.z*q.z+q.w*q.w);return {q.x/n,q.y/n,q.z/n,q.w/n};
}
inline SourceStormQuaternion33941 Storm339RotateZ(float a)
{return {0,0,std::sin(a*.5f),std::cos(a*.5f)};}
inline SourceStormPoint33941 Storm339Rotate(SourceStormQuaternion33941 q,SourceStormPoint33941 p)
{return {(1-2*q.y*q.y-2*q.z*q.z)*p.x+(2*q.x*q.y-2*q.z*q.w)*p.y,(2*q.x*q.y+2*q.z*q.w)*p.x+(1-2*q.x*q.x-2*q.z*q.z)*p.y};}
}
