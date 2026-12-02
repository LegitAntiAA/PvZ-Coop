#include "FusionShulk268Rules.h"
#include "FusionBasePlantRules.h"
#include <cmath>
#include <bit>
#include <array>
#include <algorithm>
#include <limits>
#include "FusionMiasmaRootShapes41.h"
namespace LawnFusion
{
namespace
{
constexpr double events[]={double(.6666667f)};
constexpr FusionShooterTimingProfile twin{1177,1.5f,events,1,1,false,94,"shoot2"};
bool Box(uint16_t k,double& ox,double& oy,double& hw,double& hh)
{if(k==89){ox=-.003484249*.276256;oy=-.07547948*.276256;hw=2.2239718*.276256*.5;hh=1.7006075*.276256*.5;return true;}
if(k==94){ox=oy=0;hw=.7768318*.5;hh=.7768319*.5;return true;}return false;}
}
bool FusionShulkCore41Kind(uint16_t kind){return kind==33||kind==1177||kind==1218||kind==1416;}
bool TryFusionShulkMelee41(int attack,int count,bool completeDamage,int& damage)
{if(attack<0||count<=0)return false;damage=completeDamage?attack:(std::max)(1,attack/count);return true;}
bool TryFusionShulkShield41(int shield,int maximum,bool doubled,int& result)
{
    if(shield<0||maximum<=0||maximum>(std::numeric_limits<int>::max)()/2)return false;
    const int cap=doubled?maximum*2:maximum;
    if(shield>=cap){result=cap;return true;}
    const auto sum=uint32_t(shield)+uint32_t(doubled?10:5);
    const int recovered=std::bit_cast<int>(sum);result=recovered>cap?cap:recovered;return true;
}
bool FusionShulkBoxPolygon41(double left,double top,double right,double bottom,std::span<const MiasmaPoint41> points,bool& touches)
{
    if(!std::isfinite(left+top+right+bottom)||left>=right||top>=bottom||points.size()<3)return false;
    for(auto p:points)if(!std::isfinite(p.x)||!std::isfinite(p.y))return false;
    bool inside=false;const double cx=(left+right)/2,cy=(top+bottom)/2;
    for(size_t i=0,j=points.size()-1;i<points.size();j=i++){
        const auto a=points[j],b=points[i];const double dx=double(b.x)-a.x,dy=double(b.y)-a.y;double lo=0,hi=1;
        const auto clip=[&](double p,double q){if(p==0)return q>=0;const double r=q/p;if(p<0)lo=(std::max)(lo,r);else hi=(std::min)(hi,r);return lo<=hi;};
        if(clip(-dx,a.x-left)&&clip(dx,right-a.x)&&clip(-dy,a.y-top)&&clip(dy,bottom-a.y)){touches=true;return true;}
        if((a.y>cy)!=(b.y>cy))if(cx<(double(b.x)-a.x)*(cy-a.y)/(double(b.y)-a.y)+a.x)inside=!inside;
    }
    touches=inside;return true;
}


namespace {bool LeafGroundStatus41(int s)
{
    if(s==44)return false;
    if(s>=3&&s<=13)return s==4||s==5||s==6||s==8||s==11;
    if(s>=16&&s<=24)return s==17||s==18||s==19||s==22;
    return true; // Exact Lawnf.InLandStatus888D80, not a guessed status range.
}}
bool FusionShulkLeaf41Target(int s,bool mc,bool beforeDying,bool alive)
{return !mc&&!beforeDying&&alive&&s!=1&&LeafGroundStatus41(s);}
bool FusionShulkLeaf41CanHit(int s,bool mc,bool beforeDying,bool alive,bool tracking,bool currentTarget)
{
    // SmoothTrack={GroundFilter,TargetOnly,LifeOnly}; Free={GroundFilter}.
    // CanSearch always asks Alive, whereas CanHit asks it only for LifeOnly.
    return !mc&&LeafGroundStatus41(s)&&(!tracking||(currentTarget&&!beforeDying&&alive&&s!=1));
}
bool TryStepFusionShulkSmooth41(float current,float target,float velocity,float dt,float& degrees,float& nextVelocity)
{
    if(!std::isfinite(current)||!std::isfinite(target)||!std::isfinite(velocity)||!std::isfinite(dt)||dt<=0)return false;
    float delta=target-current;delta-=(std::floor)(delta/360.f)*360.f;
    delta=(std::clamp)(delta,0.f,360.f);if(delta>180.f)delta-=360.f;
    const float destination=current+delta,omega=2.f/.15f,x=omega*dt;
    const float decay=1.f/(1.f+x+.48f*x*x+.235f*x*x*x);
    const float change=current-destination,temp=(velocity+omega*change)*dt;
    float v=(velocity-omega*temp)*decay,result=destination+(change+temp)*decay;
    if((destination-current>0.f)==(result>destination)){result=destination;v=(result-destination)/dt;}
    if(!std::isfinite(result)||!std::isfinite(v))return false;degrees=result;nextVelocity=v;return true;
}
namespace {constexpr double leafSx=.7768318,leafSy=.7768319,leafOx=-.00829649*leafSx,leafOy=.006222397*leafSy,leafHw=1.29076*leafSx*.5,leafHh=1.302192*leafSy*.5;}
bool TryMakeFusionShulkLeaf41Rect(double x,double y,double a,double py,FusionRecipientRect& out)
{
    if(!std::isfinite(x+y+a+py)||py<=0)return false;const double c=std::cos(a),s=std::sin(a);
    const double hw=(std::abs(c)*leafHw+std::abs(s)*leafHh)*kFusionBasePixelsX,hh=(std::abs(s)*leafHw+std::abs(c)*leafHh)*py;
    out={x+(c*leafOx-s*leafOy)*kFusionBasePixelsX-hw,y-(s*leafOx+c*leafOy)*py-hh,2*hw,2*hh};return true;
}
bool FusionShulkLeaf41Touches(double x,double y,double a,double py,std::span<const MiasmaPoint41> polygon,bool& touches)
{
    if(!std::isfinite(x+y+a+py)||py<=0||polygon.size()<3||polygon.size()>8)return false;
    std::array<MiasmaPoint41,8> local;const double c=std::cos(a),s=std::sin(a);
    for(size_t i=0;i<polygon.size();++i){const double dx=(polygon[i].x-x)/kFusionBasePixelsX,dy=-(polygon[i].y-y)/py;
        local[i]={float(c*dx+s*dy),float(-s*dx+c*dy)};}
    return FusionShulkBoxPolygon41(leafOx-leafHw,leafOy-leafHh,leafOx+leafHw,leafOy+leafHh,{local.data(),polygon.size()},touches);
}

bool IsFusionShulk268Kind(uint16_t k){return k==33||k==1177||k==1218||k==1416;}
bool FusionShulk268Target(int s,int row,bool mc,bool collider,bool alive)
{return !row&&!mc&&collider&&alive&&s>=0&&s<=24&&s!=1&&s!=3&&s!=7&&s!=9&&s!=10&&s!=12&&s!=16&&s<20;}
const FusionShooterTimingProfile* FindFusionShulk268Timing(uint16_t k){return k==1177?&twin:nullptr;}
bool TryGetFusionShulk268PhaseTicks(uint16_t k,uint8_t mode,int& ticks)
{
    if(!IsFusionShulk268Kind(k)||mode>4)return false;
    const double seconds=mode==1?double(.6666667f)*double(k!=1177?.93912727f:.9516668f):mode==3?double(k!=1177?.25f:.23648873f):mode==4?.25:0;
    ticks=int(std::ceil(seconds*100));return true;
}
bool TryStepFusionShulk268Steering(double cx,double cy,double tx,double ty,bool target,float& vx,float& vy)
{
    if(!std::isfinite(cx+cy+tx+ty))return false;
    const double cl=std::hypot(cx,cy),tl=std::hypot(tx,ty),a=target?.1:.01;
    double x=(cl?cx/cl:0)*(1-a)+(tl?tx/tl:0)*a,y=(cl?cy/cl:0)*(1-a)+(tl?ty/tl:0)*a;
    const double length=std::hypot(x,y);vx=length?float(x/length*8):0;vy=length?float(y/length*8):0;return true;
}
bool FusionShulk268StateValid(uint16_t k,uint32_t shots,uint16_t rage,uint16_t bag,uint8_t mode)
{return IsFusionShulk268Kind(k)&&!rage&&bag<=1&&mode<=4&&(k==1177||!shots);}
bool FusionShulk268ClockStateValid(uint16_t k,int search,int phase,float speed,float seconds,uint8_t mode)
{
    int maximum=0;if(!TryGetFusionShulk268PhaseTicks(k,mode,maximum)||search<0||search>51||phase<0||phase>maximum||!std::isfinite(speed)||speed<.9f||speed>1.1f||!std::isfinite(seconds))return false;
    return k!=1177?seconds==-1:seconds==-1||(seconds>=0&&seconds<=1.f);
}
bool FusionChomper268ProjectileMetadataValid(uint16_t k,int damage,uint8_t way)
{return k==89?damage==300&&way==0:k==94&&damage==10&&(way==16||way==2);}
bool TryMakeFusionChomper268ProjectileRect(uint16_t k,double x,double y,double a,double py,FusionRecipientRect& out)
{
    double ox=0,oy=0,hw=0,hh=0;if(!std::isfinite(x+y+a+py)||py<=0||!Box(k,ox,oy,hw,hh))return false;
    const double c=std::cos(a),s=std::sin(a),w=(std::abs(c)*hw+std::abs(s)*hh)*kFusionBasePixelsX,h=(std::abs(s)*hw+std::abs(c)*hh)*py;
    out={x+(c*ox-s*oy)*kFusionBasePixelsX-w,y-(s*ox+c*oy)*py-h,2*w,2*h};return true;
}
bool FusionChomper268ProjectileTouchesRect(uint16_t k,double x,double y,double a,double py,const FusionRecipientRect& r)
{
    double ox=0,oy=0,hw=0,hh=0;if(!std::isfinite(x+y+a+py+r.x+r.y+r.width+r.height)||py<=0||r.width<=0||r.height<=0||!Box(k,ox,oy,hw,hh))return false;
    const double c=std::cos(a),s=std::sin(a),dx=(r.x+r.width*.5-x)/kFusionBasePixelsX-(c*ox-s*oy),dy=-(r.y+r.height*.5-y)/py-(s*ox+c*oy),rx=r.width*.5/kFusionBasePixelsX,ry=r.height*.5/py;
    return std::abs(dx)<=rx+std::abs(c)*hw+std::abs(s)*hh&&std::abs(dy)<=ry+std::abs(s)*hw+std::abs(c)*hh&&std::abs(dx*c+dy*s)<=hw+rx*std::abs(c)+ry*std::abs(s)&&std::abs(-dx*s+dy*c)<=hh+rx*std::abs(s)+ry*std::abs(c);
}
}
