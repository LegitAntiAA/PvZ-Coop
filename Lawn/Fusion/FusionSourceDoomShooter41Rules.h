#pragma once
#include <span>
#include "FusionShulk268Rules.h"
#include "FusionMiasmaRootShapes41.h"
#include "FusionGeneratedKernel41Rules.h"
#include "FusionShooterParent41Rules.h"
#include "FusionShooterTiming.h"
#include <array>
#include <cmath>
namespace LawnFusion {
inline bool SourceDoomProjectile41Kind(uint16_t k){return k==23||k==123||k==124||k==125||k==126||k==194||k==195;}
inline bool SourceDoomShooter41Kind(uint16_t k){return k==907||k==930||k==971||k==972||k==1194||k==1440;}
inline bool SourceDoomShooter41MainKind(uint16_t k){return k==907||k==971||k==1194||k==1440;}
struct SourceDoomShooter41State {bool ready=false;float countdown=0,interval=0,extraCountdown=0;SourceShooterParent41State parent;};
inline bool SourceDoomShooter41StateValid(const SourceDoomShooter41State& s)
{return SourceShooterParent41StateValid(s.parent)&&std::isfinite(s.countdown)&&std::isfinite(s.interval)&&std::isfinite(s.extraCountdown)&&s.extraCountdown>=0&&s.extraCountdown<=.2f&&(s.ready?(s.interval>0&&s.interval<=20&&s.countdown>=0&&s.countdown<=60):(s.countdown==0&&s.interval==0&&s.extraCountdown==0&&SourceShooterParent41Fresh(s.parent)));}
inline constexpr double sourceDoomShooter41Events[]={double(.33333334f),double(.5f),double(.6666667f),double(.8333333f)};
inline constexpr double sourceDoomPea41Event[]={double(.6666667f)},sourceDoomThree41Event[]={double(.5f)};
inline constexpr FusionShooterTimingProfile sourceDoomShooter41Timings[]={
    {907,1.5f,sourceDoomShooter41Events,1,1,true,23,"shoot"},
    {971,1.5f,sourceDoomShooter41Events,1,1,true,194,"shoot"},
    {1194,1.5f,sourceDoomPea41Event,2,1,true,123,"shoot"},
    {1440,1.5f,sourceDoomThree41Event,double(1.1f),1,true,123,"shoot"}};
inline const FusionShooterTimingProfile* FindSourceDoomShooter41Timing(uint16_t k)
{for(const auto& p:sourceDoomShooter41Timings)if(p.kind==k)return &p;return nullptr;}
inline bool SourceDoomProjectile41Status(unsigned s){return s==0||s==6;}
inline bool SourceDoomProjectile41Touches(uint16_t k,float x,float y,float px,float py,std::span<const MiasmaPoint41> points,bool& touch)
{
    if(!SourceDoomProjectile41Kind(k)||px<=0||py<=0||points.size()<3||points.size()>8)return false;
    std::array<MiasmaPoint41,8> local;for(size_t i=0;i<points.size();++i)local[i]={(points[i].x-x)/px,-(points[i].y-y)/py};
    const double size=(k==123||k==124)?.4:(k==126||k==195?8.:4.)*.124992006;
    return FusionShulkBoxPolygon41(-size*.5,-size*.5,size*.5,size*.5,std::span<const MiasmaPoint41>(local.data(),points.size()),touch);
}
inline bool SourceDoomProjectile41Target(unsigned way,int status,int rowDelta,bool controlled,bool hostile=false)
{return controlled==hostile&&GeneratedKernel41GroundStatus(status)&&(way==5||rowDelta==0);}
}
