#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
namespace LawnFusion {
struct SourceIronVector41 {
 float x=0,y=0,z=0;
 SourceIronVector41 operator+(SourceIronVector41 b)const{return {x+b.x,y+b.y,z+b.z};}
 SourceIronVector41 operator-(SourceIronVector41 b)const{return {x-b.x,y-b.y,z-b.z};}
 SourceIronVector41 operator*(float f)const{return {x*f,y*f,z*f};}
 SourceIronVector41 operator/(float f)const{return {x/f,y/f,z/f};}
};
inline float SourceIronDot41(SourceIronVector41 a,SourceIronVector41 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float SourceIronLength41(SourceIronVector41 a){return std::sqrt(SourceIronDot41(a,a));}
inline bool SourceIronVector41Finite(SourceIronVector41 a){return std::isfinite(a.x)&&std::isfinite(a.y)&&std::isfinite(a.z);}
// Exact MagnetSquash.IronCurve557FE0, source Vector3 and its analytic velocity.
inline SourceIronVector41 SourceIronCurve41(SourceIronVector41 start,SourceIronVector41 startVelocity,
 SourceIronVector41 end,SourceIronVector41 endVelocity,float elapsed,float duration,SourceIronVector41& velocity)
{
 const float t=std::clamp(elapsed/duration,0.f,1.f),t2=t*t,t3=t2*t;
 const float a=6*t2-6*t,b=(3*t2-4*t+1)*duration,c=-6*t2+6*t,d=(3*t2-2*t)*duration;
 velocity=(start*a+startVelocity*b+end*c+endVelocity*d)/duration;
 return start*(2*t3-3*t2+1)+startVelocity*((t3-2*t2+t)*duration)+end*(-2*t3+3*t2)+endVelocity*((t3-t2)*duration);
}
// Actual StrikeIron target tracking is Vector3.SmoothDamp(.06,Infinity,delta).
inline SourceIronVector41 SourceIronSmoothAim41(SourceIronVector41 current,SourceIronVector41 target,
 SourceIronVector41& velocity,float delta)
{
 const float omega=2.f/.06f,x=omega*delta,decay=1.f/(x*.48f*x+x+1.f+x*.235f*x*x);
 const auto change=current-target,temp=(velocity+change*omega)*delta;
 velocity=(velocity-temp*omega)*decay;auto result=(current-change)+(change+temp)*decay;
 if(SourceIronDot41(target-current,result-target)>0){result=target;velocity={};}return result;
}
struct SourceIronStrike41State {
 bool ready=false,aimed=false,impact=false;
 uint8_t attempts=0;
 uint32_t batch=0,targetToken=0;uint16_t targetId=0;
 int32_t damage=0;
 float elapsed=0,moveBegin=0,moveDuration=0,currentZ=0,impactElapsed=0;
 SourceIronVector41 contact;std::array<float,4> impactBasis{};
 SourceIronVector41 start,moveStart,moveVelocity,aim,aimVelocity,velocity,hitVelocity;
 std::array<float,4> originalBasis{};
};
inline bool SourceIronStrike41Fresh(const SourceIronStrike41State&s)
{
 if(s.ready||s.aimed||s.impact||s.attempts||s.batch||s.targetToken||s.targetId||s.damage||s.elapsed||s.moveBegin||s.moveDuration||s.currentZ||s.impactElapsed)return false;
 const SourceIronVector41 points[]={s.start,s.moveStart,s.moveVelocity,s.aim,s.aimVelocity,s.velocity,s.hitVelocity,s.contact};
 for(auto p:points)if(p.x||p.y||p.z)return false;for(float f:s.originalBasis)if(f)return false;for(float f:s.impactBasis)if(f)return false;return true;
}
inline bool SourceIronStrike41Valid(const SourceIronStrike41State&s)
{
 if(!s.ready||!s.batch||s.damage<0||s.attempts>4||bool(s.targetId)!=bool(s.targetToken)||!std::isfinite(s.elapsed)||s.elapsed<0||
  !std::isfinite(s.moveBegin)||s.moveBegin<0||s.moveBegin>s.elapsed||!std::isfinite(s.moveDuration)||s.moveDuration<.7f||!std::isfinite(s.currentZ)||!std::isfinite(s.impactElapsed)||s.impactElapsed<0||s.impactElapsed>.191f)return false;
 const SourceIronVector41 points[]={s.start,s.moveStart,s.moveVelocity,s.aim,s.aimVelocity,s.velocity,s.hitVelocity,s.contact};
 for(auto p:points)if(!SourceIronVector41Finite(p))return false;for(float f:s.originalBasis)if(!std::isfinite(f))return false;for(float f:s.impactBasis)if(!std::isfinite(f))return false;
 return std::abs(double(s.originalBasis[0])*s.originalBasis[3]-double(s.originalBasis[1])*s.originalBasis[2])>1e-12;
}
}
