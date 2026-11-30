#pragma once
#include <cmath>
#include <cstdint>
#include <span>
namespace LawnFusion {
struct GeneratedKernel41Profile {uint16_t kind;float scale,width,height,offsetX,offsetY,rootX,rootY;const char* prefab;bool butterCarrier=false;};
inline constexpr GeneratedKernel41Profile generatedKernel41Profiles[]={
    {113,0.2f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,0.f,0.f,"Resources/bullet/prefabs/Bullet_smallButter.prefab",true},
    {140,1.0f,0.37224346f,0.3554712f,0.0f,0.0f,0.f,0.f,"Resources/bullet/prefabs/Bullet_kernal_ultimate.prefab",true},
    {225,0.4f,1.2586598f,0.51232433f,-0.012087107f,-0.022978932f,0.f,0.f,"Resources/bullet/prefabs/Bullet_kernal_doom.prefab",false},
    {226,0.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,0.f,0.f,"Resources/bullet/prefabs/Bullet_butter_doom.prefab",true},
    {54,0.4f,1.2586598f,0.51232433f,-0.012087107f,-0.022978932f,0.0f,0.0f,"Resources/bullet/prefabs/Bullet_kernal.prefab"},
    {76,0.4f,1.2586598f,0.51232433f,-0.012087107f,-0.022978932f,0.0f,0.0f,"Resources/bullet/prefabs/Bullet_silverKernal.prefab"},
    {77,0.4f,1.2586598f,0.51232433f,-0.012087107f,-0.022978932f,0.0f,0.0f,"Resources/bullet/prefabs/Bullet_goldKernal.prefab"},
    {112,0.2f,1.2586598f,0.51232433f,-0.012087107f,-0.022978932f,0.0f,0.0f,"Resources/bullet/prefabs/Bullet_smallKernal.prefab"},
    {117,0.4f,1.2586598f,0.51232433f,-0.012087107f,-0.022978932f,0.0f,0.0f,"Resources/bullet/prefabs/Bullet_kernal_magnet.prefab"},
    {119,0.4f,1.0787985f,1.1213596f,-0.012087107f,-0.022978932f,2.193f,1.699f,"Resources/bullet/prefabs/Bullet_kernal_portal.prefab"},
    {121,0.4f,1.2586598f,0.51232433f,-0.012087107f,-0.022978932f,0.0f,0.0f,"Resources/bullet/prefabs/Bullet_kernal_iron.prefab"},
    {55,0.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,0.0f,0.0f,"Resources/bullet/prefabs/Bullet_butter.prefab",true},
    {201,0.4f,1.2586598f,0.51232433f,-0.012087107f,-0.022978932f,0.0f,0.0f,"Resources/bullet/prefabs/Bullet_kernal_ice.prefab",false},
    {202,0.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,0.0f,0.0f,"Resources/bullet/prefabs/Bullet_butter_ice.prefab",true},
    {220,0.4f,1.2586598f,0.51232433f,-0.012087107f,-0.022978932f,0.0f,0.0f,"Resources/bullet/prefabs/Bullet_kernal_jala.prefab",false},
};
inline const GeneratedKernel41Profile* FindGeneratedKernel41(uint16_t kind)
{for(const auto& p:generatedKernel41Profiles)if(p.kind==kind)return &p;return nullptr;}
// Actual Bullet_cabbage.RotateUpdate at50Hz. Native counter is the existing
// authoritative Board clock; no accumulator or independent particle clock.
inline float GeneratedKernel41RotationStep(int boardTick,float vx,unsigned sourceWay)
{return boardTick>=0&&(boardTick%2)==0?(vx<=0&&sourceWay!=0?1.f:-1.f)*float(3.14159265358979323846/30.):0.f;}
inline bool GeneratedKernel41GroundStatus(int s)
{switch(s){case 0:case 1:case 2:case 4:case 5:case 6:case 8:case 11:case 14:case 15:case 17:case 18:case 19:case 22:case 25:return true;default:return s>25&&s!=44;}}
inline bool GeneratedKernel41Target(uint16_t kind,int status,int rowDelta,bool friendly,bool healthPositive)
{return healthPositive&&!friendly&&GeneratedKernel41GroundStatus(status)&&(!rowDelta||kind==44||kind==46);}
struct GeneratedKernel41Rect {double left,top,right,bottom;};
inline bool TryGeneratedKernel41Rect(uint16_t kind,double x,double y,double px,double py,GeneratedKernel41Rect& out)
{
 const auto* p=FindGeneratedKernel41(kind);
 if(!p||!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(px)||!std::isfinite(py)||px<=0||py<=0)return false;
 const GeneratedKernel41Rect r{x+(p->offsetX-p->width*.5)*p->scale*px,y-(p->offsetY+p->height*.5)*p->scale*py,
 x+(p->offsetX+p->width*.5)*p->scale*px,y-(p->offsetY-p->height*.5)*p->scale*py};
 if(!std::isfinite(r.left)||!std::isfinite(r.top)||!std::isfinite(r.right)||!std::isfinite(r.bottom))return false;
 out=r;return true;
}
// Exact axis-aligned source root box against the current source root polygon.
// Segment clipping and containment also cover concave source collider paths.
template<class Point> bool GeneratedKernel41Touches(const GeneratedKernel41Rect& r,std::span<const Point> ps)
{
 if(ps.size()<3||!std::isfinite(r.left)||!std::isfinite(r.top)||!std::isfinite(r.right)||!std::isfinite(r.bottom)||r.left>=r.right||r.top>=r.bottom)return false;
 for(auto p:ps)if(!std::isfinite(p.x)||!std::isfinite(p.y))return false;
 bool inside=false;
 for(std::size_t i=0,j=ps.size()-1;i<ps.size();j=i++)
 {
  const auto a=ps[j],b=ps[i];
  if(a.x>=r.left&&a.x<=r.right&&a.y>=r.top&&a.y<=r.bottom)return true;
  if((a.y>r.top)!=(b.y>r.top))if(r.left<(double(b.x)-a.x)*(r.top-a.y)/(double(b.y)-a.y)+a.x)inside=!inside;
  double lo=0,hi=1;const double dx=double(b.x)-a.x,dy=double(b.y)-a.y;
  const double p[4]={-dx,dx,-dy,dy},q[4]={double(a.x)-r.left,r.right-a.x,double(a.y)-r.top,r.bottom-a.y};bool edge=true;
  for(int k=0;k<4&&edge;++k){if(p[k]==0){if(q[k]<0)edge=false;}else{const double t=q[k]/p[k];if(p[k]<0){if(t>hi)edge=false;else if(t>lo)lo=t;}else{if(t<lo)edge=false;else if(t<hi)hi=t;}}}
  if(edge)return true;
 }
 return inside;
}
}
