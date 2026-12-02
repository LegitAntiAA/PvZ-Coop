#pragma once
#include "FusionMiasmaRootShapes41.h"
#include <cmath>
#include <limits>
namespace LawnFusion {
// Physics2D.RaycastAll with positive infinite distance, using the actual
// source polygon relative to origin. No finite range or broad AABB alias.
inline bool TrySourceInfiniteRayPolygon41(double dx,double dy,std::span<const MiasmaPoint41> polygon,double&distance)
{
 if(!std::isfinite(dx)||!std::isfinite(dy)||(dx==0&&dy==0)||polygon.size()<3)return false;
 bool inside=false,onEdge=false;double best=(std::numeric_limits<double>::infinity)();
 for(size_t i=0,j=polygon.size()-1;i<polygon.size();j=i++){
  const auto a=polygon[j],b=polygon[i];if(!std::isfinite(a.x)||!std::isfinite(a.y)||!std::isfinite(b.x)||!std::isfinite(b.y))return false;
  if((a.y>0)!=(b.y>0))if(0<(double(b.x)-a.x)*(-a.y)/(double(b.y)-a.y)+a.x)inside=!inside;
  const double ex=double(b.x)-a.x,ey=double(b.y)-a.y,den=dx*ey-dy*ex;
  if(double(a.x)*ey-double(a.y)*ex==0&&double(a.x)*b.x+double(a.y)*b.y<=0)onEdge=true;
  if(den!=0){const double t=(double(a.x)*ey-double(a.y)*ex)/den,u=(double(a.x)*dy-double(a.y)*dx)/den;
   if(t>=0&&u>=0&&u<=1&&t<best)best=t;}
 }
 distance=inside||onEdge?0.:best;return true;
}
}
