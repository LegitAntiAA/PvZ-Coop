#pragma once
#include "FusionMiasmaRootShapes41.h"
#include "FusionZombieRules.h"
#include "FusionZombieControl41.h"
#include <cmath>
#include <algorithm>
namespace LawnFusion {
// Existing native conversion callbacks retain their published behavior.
inline constexpr uint16_t kMiasmaLegacyConversionKinds41[]={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,55,84,85,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,200,201,202,203,204,205,206,207,208,209,210,211,212,213,214,215,216,217,218,219,220,221,222,223,224};
inline bool MiasmaLegacyConversionKind41(uint16_t kind)
{for(auto value:kMiasmaLegacyConversionKinds41)if(value==kind)return true;return false;}
enum class MiasmaLayerEvent41:uint8_t {OrdinaryFactory,FriendlyFactory,Convert};
inline bool TryMiasmaLayerEvent41(uint16_t kind,MiasmaSourceLayer41 before,
    MiasmaLayerEvent41 event,bool alreadyControlled,int status,bool buff13,int controlLevel,
    MiasmaSourceLayer41& after)
{
    if(FindMiasmaRootShape41(kind).empty()||!MiasmaSourceLayerValid41(before))return false;
    auto result=before;
    if(event==MiasmaLayerEvent41::OrdinaryFactory)result=MiasmaSourceLayer41::Zombie;
    else if(event==MiasmaLayerEvent41::FriendlyFactory)result=MiasmaSourceLayer41::Plant;
    else if(event==MiasmaLayerEvent41::Convert)
    {
        bool callsBase=true;
        if(MiasmaLegacyConversionKind41(kind))switch(kind){case 41:case 42:case 43:case 44:case 46:case 212:case 218:case 219:
        case 220:case 221:case 222:case 223:case 224:callsBase=false;break;
        case 38:case 39:callsBase=controlLevel>0;break;default:break;}
        else
        {
            const auto policy=FusionZombieControlPolicy41(kind,FusionControlOperation41::SetMindControl);
            if(policy==FusionControlVirtual41::Base)callsBase=true;
            else if(policy==FusionControlVirtual41::Empty)callsBase=false;
            else if(policy==FusionControlVirtual41::PositiveLevel)callsBase=FusionZombieControlAllowed41(policy,controlLevel);
            else return false; // No unknown override becomes an inferred base call.
        }
        if(callsBase&&!alreadyControlled&&status!=1&&!buff13)result=MiasmaSourceLayer41::Plant;
    }
    else return false;
    after=result;return true;
}
// Vertices and circle share SOURCE WORLD units; caller projects actual current
// source root pose first. One polygon path (all current97 have exactly one).
// No AABB test can replace this for rotated boxes or concave source polygons.
inline bool TryMiasmaCirclePolygon41(double cx,double cy,double radius,
    std::span<const MiasmaPoint41> points,bool& touches)
{
    if(!std::isfinite(cx)||!std::isfinite(cy)||!std::isfinite(radius)||radius<=0||points.size()<3)return false;
    for(auto p:points)if(!std::isfinite(p.x)||!std::isfinite(p.y))return false;
    const double rr=radius*radius;if(!std::isfinite(rr))return false;
    bool inside=false,edge=false;
    for(std::size_t i=0,j=points.size()-1;i<points.size();j=i++)
    {
        const auto a=points[j],b=points[i];
        const double dx=double(b.x)-a.x,dy=double(b.y)-a.y,den=dx*dx+dy*dy;
        const double t=den>0?(std::clamp)(((cx-a.x)*dx+(cy-a.y)*dy)/den,0.,1.):0;
        const double ex=cx-(a.x+t*dx),ey=cy-(a.y+t*dy);
        if(ex*ex+ey*ey<=rr)edge=true;
        if((a.y>cy)!=(b.y>cy))
            if(cx<(double(b.x)-a.x)*(cy-a.y)/(double(b.y)-a.y)+a.x)inside=!inside;
    }
    touches=inside||edge;return true;
}
}
