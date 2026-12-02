#pragma once
#include "FusionMiasmaRootShapes41.h"
#include <array>
#include <vector>
#include <cmath>
#include <cstdint>
#include <span>
namespace LawnFusion {
struct SourceConnectPortal41Node {
 float x=0; // Actual group Transform.position in Board pixels.
 uint8_t shotsRemaining=0;
 int32_t nextShotAge=-1; // Actual UniTask wait projected onto existing carrier age.
};
struct SourceConnectPortal41Ball {
 float x=0,y=0,moveSpeed=0,rotateSpeed=0,angle=0;
 uint8_t portal=0,direction=0; // Actual portal reference and Direction enum0/1.
};
struct SourceConnectPortal41State {
 bool ready=false;
 int32_t damage=0,expireAge=0;
 uint8_t portalCount=0;
 float inY=0,outY=0; // Actual world positions after prefab.scale.2 /Rotate90.
 std::array<SourceConnectPortal41Node,5> nodes{};
 std::vector<SourceConnectPortal41Ball> balls; // Real main.balls insertion order.
};
inline bool SourceConnectPortal41StateValid(const SourceConnectPortal41State&s)
{
 if(!std::isfinite(s.inY)||!std::isfinite(s.outY)||std::abs(s.inY)>4096||std::abs(s.outY)>4096||s.damage<0||s.balls.size()>400)return false;
 if(!s.ready){
  if(s.damage||s.expireAge||s.portalCount||s.inY||s.outY||!s.balls.empty())return false;
  for(auto n:s.nodes)if(n.x||n.shotsRemaining||n.nextShotAge!=-1)return false;return true;
 }
 if(!s.portalCount||s.portalCount>5||s.expireAge!=400||s.inY<=s.outY)return false;
 for(unsigned i=0;i<s.nodes.size();++i){const auto&n=s.nodes[i];
  if(!std::isfinite(n.x)||std::abs(n.x)>4096||n.shotsRemaining>80||n.nextShotAge< -1||n.nextShotAge>s.expireAge+20)return false;
  if(i>=s.portalCount&&(n.x||n.shotsRemaining||n.nextShotAge!=-1))return false;
  if(i<s.portalCount&&bool(n.shotsRemaining)!=(n.nextShotAge>=0))return false;
 }
 for(auto b:s.balls)if(!std::isfinite(b.x)||!std::isfinite(b.y)||!std::isfinite(b.moveSpeed)||!std::isfinite(b.rotateSpeed)||!std::isfinite(b.angle)||
   std::abs(b.x)>4096||std::abs(b.y)>4096||std::abs(b.angle)>6.283186f||b.moveSpeed<8.f||b.moveSpeed>12.f||std::abs(b.rotateSpeed)<4.f||std::abs(b.rotateSpeed)>9.f||b.portal>=s.portalCount||b.direction>1)return false;
 return true;
}
// Exact Physics2D.RaycastAll segment shape; input coordinates are source
// world units relative to origin. Return normalized ray distance, including0
// when the ray starts inside the actual collider polygon.
inline bool TrySourceConnectPortal41RayPolygon(float dx,float dy,std::span<const MiasmaPoint41> polygon,float&distance)
{
 if(!std::isfinite(dx)||!std::isfinite(dy)||polygon.size()<3)return false;
 bool inside=false,onEdge=false;float best=2.f;
 for(size_t i=0,j=polygon.size()-1;i<polygon.size();j=i++){
  const auto a=polygon[j],b=polygon[i];if(!std::isfinite(a.x)||!std::isfinite(a.y)||!std::isfinite(b.x)||!std::isfinite(b.y))return false;
  if((a.y>0)!=(b.y>0))if(0<(b.x-a.x)*(-a.y)/(b.y-a.y)+a.x)inside=!inside;
  const float ex=b.x-a.x,ey=b.y-a.y,den=dx*ey-dy*ex;
  if(a.x*ey-a.y*ex==0&&a.x*b.x+a.y*b.y<=0)onEdge=true;
  if(den!=0){const float t=(a.x*ey-a.y*ex)/den,u=(a.x*dy-a.y*dx)/den;if(t>=0&&t<=1&&u>=0&&u<=1&&t<best)best=t;}
 }
 distance=inside||onEdge?0.f:best;return true;
}
}
