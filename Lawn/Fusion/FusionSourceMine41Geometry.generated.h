#pragma once
#include "FusionMiasmaRootShapes41.h"
#include <span>
#include <cmath>
#include <algorithm>
namespace LawnFusion {
struct SourceMine41Box {uint16_t kind;float x,y,w,h;};
inline constexpr SourceMine41Box kSourceMine41Boxes[]={
 {4,-0.0036468506f,2.3133245f,4.4992228f,3.172227f},
 {4,0.14004302f,1.7730463f,1.941916f,2.0576062f},
 {1009,0.023256421f,1.963951f,4.7382994f,3.4183552f},
 {1009,0.030763984f,1.1792899f,2.2100537f,1.9229224f},
 {1231,-0.0036468506f,2.3133245f,4.4992228f,3.172227f},
 {1231,0.14004302f,1.7730463f,1.941916f,2.0576062f},
 {1422,-0.0036468506f,2.3133245f,4.4992228f,3.172227f},
 {1422,0.14004302f,1.7730463f,1.941916f,2.0576062f},
};
inline bool SourceMine41PolygonsTouch(std::span<const MiasmaPoint41> a,std::span<const MiasmaPoint41> b) {
 if(a.size()<3||b.size()<3)return false;
 auto cross=[](MiasmaPoint41 a,MiasmaPoint41 b,MiasmaPoint41 c){return (double(b.x)-a.x)*(double(c.y)-a.y)-(double(b.y)-a.y)*(double(c.x)-a.x);};
 auto contains=[](std::span<const MiasmaPoint41> p,MiasmaPoint41 q){bool in=false;for(size_t i=0,j=p.size()-1;i<p.size();j=i++)if((p[i].y>q.y)!=(p[j].y>q.y)&&q.x<(double(p[j].x)-p[i].x)*(q.y-p[i].y)/(double(p[j].y)-p[i].y)+p[i].x)in=!in;return in;};
 for(auto p:a)if(!std::isfinite(p.x)||!std::isfinite(p.y))return false;for(auto p:b)if(!std::isfinite(p.x)||!std::isfinite(p.y))return false;
 for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j){auto p=a[i],q=a[(i+1)%a.size()],r=b[j],s=b[(j+1)%b.size()];
  if((std::max)(p.x,q.x)<(std::min)(r.x,s.x)||(std::max)(r.x,s.x)<(std::min)(p.x,q.x)||(std::max)(p.y,q.y)<(std::min)(r.y,s.y)||(std::max)(r.y,s.y)<(std::min)(p.y,q.y))continue;
  const double x=cross(p,q,r),y=cross(p,q,s),z=cross(r,s,p),w=cross(r,s,q);if(((x<=0&&y>=0)||(x>=0&&y<=0))&&((z<=0&&w>=0)||(z>=0&&w<=0)))return true;}
 return contains(a,b.front())||contains(b,a.front());}

}
