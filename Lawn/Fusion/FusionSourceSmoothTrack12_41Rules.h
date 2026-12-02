#pragma once
#include <algorithm>
#include <cmath>
#include <limits>
namespace LawnFusion {
// Current4.1 Mathf.SmoothDamp1827BFFA0, f32 operation order retained.
// velocity is Bullet.angularVelocity110 in degrees/second, not a second clock.
inline float SourceSmoothTrack12Damp41(float current,float target,float&velocity,float dt)
{
 const float smooth=.15f,omega=2.f/smooth,x=omega*dt;
 const float decay=1.f/(x*.48f*x+x+1.f+x*.235f*x*x);
 const float maxChange=smooth*(std::numeric_limits<float>::max)();
 const float change=(std::clamp)(current-target,-maxChange,maxChange);
 const float temp=(change*omega+velocity)*dt;
 float result=(temp+change)*decay+(current-change);
 velocity=(velocity-temp*omega)*decay;
 if((target-current>0)==(target<result)){velocity=(target-target)/dt;result=target;}
 return result;
}
inline bool SourceSmoothTrack12Aim41(float currentDegrees,float desiredDegrees,float&angularVelocity,
 float dt,float&angleDegrees)
{
 if(!std::isfinite(currentDegrees)||!std::isfinite(desiredDegrees)||!std::isfinite(angularVelocity)||
    !std::isfinite(dt)||dt<=0||dt>1)return false;
 float delta=desiredDegrees-currentDegrees;
 delta=delta-std::floor(delta/360.f)*360.f;delta=(std::clamp)(delta,0.f,360.f);
 if(delta>180.f)delta-=360.f;
 angleDegrees=SourceSmoothTrack12Damp41(currentDegrees,currentDegrees+delta,angularVelocity,dt);
 return std::isfinite(angleDegrees)&&std::isfinite(angularVelocity);
}
}
