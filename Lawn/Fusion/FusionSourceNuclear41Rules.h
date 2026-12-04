#pragma once
#include "FusionMiasmaRootShapes41.h"
#include "FusionShulk268Rules.h"
#include "FusionGeneratedKernel41Rules.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <span>
namespace LawnFusion {
// Source Radiation+24/+28/+2C/+30 and its ParticleSystem.Start lifetime.
struct SourceRadiation41State {
 float timer=0,lifeTimer=0,particleLife=0;
 int32_t fromType=-1,damage=0;
};
inline bool SourceRadiation41Fresh(const SourceRadiation41State&s)
{return !s.timer&&!s.lifeTimer&&!s.particleLife&&s.fromType==-1&&!s.damage;}
inline bool SourceRadiation41Valid(const SourceRadiation41State&s)
{return std::isfinite(s.timer)&&s.timer>=0&&s.timer<=.5f&&std::isfinite(s.lifeTimer)&&s.lifeTimer>=0&&s.lifeTimer<=10&&std::isfinite(s.particleLife)&&s.particleLife>=s.lifeTimer&&s.particleLife<=10&&s.damage>=0&&(s.fromType==965||s.fromType==959);}
inline bool SourceNuclear41Life(float countdown,bool advanced30,float& life)
{
 if(!std::isfinite(countdown)||countdown<0||countdown>30)return false;
 const float fraction=(std::max)(0.f,(std::min)(1.f,1.f-countdown/30.f));
 life=(advanced30?10.f:7.f)-7.f*fraction;return std::isfinite(life)&&life>=0;
}
inline bool SourceRadiation41Damage(int raw,float life,bool firstArmor,int& result)
{
 if(raw<0||!std::isfinite(life)||life<0)return false;
 float value=float(raw)*life;if(!firstArmor)value*=3.f;
 if(!std::isfinite(value)||double(value)>=double((std::numeric_limits<int>::max)())+1)return false;
 result=int(value);return true;
}
inline bool SourceNuclear41Touches(float x,float y,float angle,float px,float py,std::span<const MiasmaPoint41> points,bool& touch)
{
 if(!std::isfinite(angle)||px<=0||py<=0||points.size()<3||points.size()>8)return false;
 const float c=std::cos(angle),s=std::sin(angle);std::array<MiasmaPoint41,8> local{};
 for(size_t i=0;i<points.size();++i){const float dx=(points[i].x-x)/px,dy=-(points[i].y-y)/py;local[i]={c*dx+s*dy,-s*dx+c*dy};}
 // Bullet_nuclear root BoxCollider2D.size=(4,4), root scale=.124992006.
 constexpr double half=2.*.124992006;
 return FusionShulkBoxPolygon41(-half,-half,half,half,std::span<const MiasmaPoint41>(local.data(),points.size()),touch);
}
}
