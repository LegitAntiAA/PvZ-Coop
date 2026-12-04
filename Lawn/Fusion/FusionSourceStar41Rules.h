#pragma once
#include <span>
#include "FusionGeneratedKernel41Rules.h"
#include "FusionShooterTiming.h"
#include "FusionMiasmaCollision41.h"
#include "FusionShulk268Rules.h"
#include <array>
#include <limits>
namespace LawnFusion {
struct SourceStar41Profile {uint16_t kind,projectile;};
inline constexpr SourceStar41Profile sourceStar41Profiles[]={
    {1457,243},{976,199},{1081,40},{1104,48},{1083,41},{1085,42},{1461,246},{1201,39},{23,39},{1093,45},{1094,43},{1095,44},{1096,46},{1183,39}
};
inline const SourceStar41Profile* FindSourceStar41(uint16_t kind)
{for(const auto& p:sourceStar41Profiles)if(p.kind==kind)return &p;return nullptr;}

inline constexpr double sourceStar41Events23[]={double(0.41666666f)};
inline constexpr double sourceStar41Events1093[]={double(0.41666666f)};
inline constexpr double sourceStar41Events1094[]={double(0.41666666f)};
inline constexpr double sourceStar41Events1095[]={double(0.41666666f)};
inline constexpr double sourceStar41Events1096[]={double(0.41666666f)};
inline constexpr double sourceStar41Events1183[]={double(0.25f)};
inline constexpr double sourceSeaStar41MatureEvents[]={double(.41666666f),double(.6666667f)};
inline constexpr FusionShooterTimingProfile sourceSeaStar41MatureTiming={1083,1.5f,sourceSeaStar41MatureEvents,1,double(.8333333f),true,41,"shoot2"};
inline constexpr FusionShooterTimingProfile sourceStar41Timings[]={
    {1457,1.5f,sourceStar41Events23,double(1.1f),double(.6666667f),true,243,"shoot"},
    {976,1.5f,sourceStar41Events23,double(1.1f),double(.6666667f),true,199,"shoot"},
    {1081,3.f,sourceStar41Events23,double(1.1f),double(.6666667f),true,40,"shoot"},
    {1104,3.f,sourceStar41Events23,double(1.1f),double(.6666667f),true,48,"shoot"},
    {1083,1.5f,sourceStar41Events23,double(1.1f),double(.6666667f),true,41,"shoot"},
    {1085,1.5f,sourceStar41Events23,double(1.1f),double(.6666667f),true,42,"shoot"},
    {1461,1.5f,sourceStar41Events23,double(1.1f),double(.6666667f),true,246,"shoot"},
    {23,1.5f,sourceStar41Events23,double(1.1f),double(0.6666667f),true,39,"shoot"},
    {1093,1.5f,sourceStar41Events1093,double(1.1f),double(0.6666667f),true,45,"shoot"},
    {1094,1.5f,sourceStar41Events1094,double(1.1f),double(0.6666667f),true,43,"shoot"},
    {1095,1.5f,sourceStar41Events1095,double(1.1f),double(0.6666667f),true,44,"shoot"},
    {1096,1.5f,sourceStar41Events1096,double(1.1f),double(0.6666667f),true,46,"shoot"},
    {1183,2.25f,sourceStar41Events1183,double(1.0f),double(0.5f),true,39,"shoot"}
};
inline const FusionShooterTimingProfile* FindSourceStar41Timing(uint16_t kind)
{for(const auto& p:sourceStar41Timings)if(p.kind==kind)return &p;return nullptr;}

inline bool SourceStar41CoreProjectile(uint16_t kind)
{return kind==249||kind==144||kind==147||kind==189||kind==190||kind==250||kind==251||kind==254||kind==255||kind==49||kind==243||kind==199||kind==40||kind==41||kind==42||kind==104||kind==146||kind==191||kind==246||kind==39||kind==43||kind==44||kind==45||kind==46||kind==48;}
inline bool SourceStar41CanHit(int status,bool controlled,int rowDelta,uint8_t sourceWay)
{return !controlled&&GeneratedKernel41GroundStatus(status)&&(sourceWay!=6||!rowDelta);}
inline int SourceStar41HitType(uint16_t kind,uint8_t sourceWay,bool backward)
{return (kind==39||kind==40||kind==48||kind==246||kind==104||kind==146||kind==191)&&(sourceWay==6||backward)?4:0;}
inline bool TrySourceStar41Damage(uint16_t kind,int raw,int first,int second,int secondHealth,int& out)
{
    if(!SourceStar41CoreProjectile(kind)||raw<0||secondHealth<0)return false;
    int64_t damage=raw;
    if(kind==45&&(first==2||first==4||first==7||first==8||second==1||second==3||second==6))damage*=2;
    if(kind==46)damage+=secondHealth;
    if(damage>(std::numeric_limits<int>::max)())return false;out=int(damage);return true;
}
// Exact source root BoxCollider2D .32703882x.31575292 at scale1.7. Child spin never
// rotates the root. Transform the real source NPC polygon into bullet space.
inline bool SourceStar41Touches(double x,double y,double angle,double px,double py,
    std::span<const MiasmaPoint41> points,bool& touches)
{
    if(!std::isfinite(x+y+angle+px+py)||px<=0||py<=0||points.size()<3||points.size()>8)return false;
    std::array<MiasmaPoint41,8> local;const double c=std::cos(angle),s=std::sin(angle);
    for(size_t i=0;i<points.size();++i){const double dx=(points[i].x-x)/px,dy=-(points[i].y-y)/py;local[i]={float(c*dx+s*dy),float(-s*dx+c*dy)};}
    constexpr double hw=.32703882*1.7*.5,hh=.31575292*1.7*.5;
    return FusionShulkBoxPolygon41(-hw,-hh,hw,hh,std::span<const MiasmaPoint41>(local.data(),points.size()),touches);
}
inline bool SourceStar41RayTouches(double x,double y,double dx,double dy,
    std::span<const MiasmaPoint41> points)
{
    if(!std::isfinite(x+y+dx+dy)||(!dx&&!dy)||points.size()<3)return false;
    bool inside=false;
    for(size_t i=0,j=points.size()-1;i<points.size();j=i++){
        const auto a=points[j],b=points[i];const double ex=b.x-a.x,ey=b.y-a.y,den=dx*ey-dy*ex;
        if(den){const double t=((a.x-x)*ey-(a.y-y)*ex)/den,u=((a.x-x)*dy-(a.y-y)*dx)/den;if(t>=0&&u>=0&&u<=1)return true;}
        if((a.y>y)!=(b.y>y))if(x<(double(b.x)-a.x)*(y-a.y)/(double(b.y)-a.y)+a.x)inside=!inside;
    }
    return inside;
}
}
