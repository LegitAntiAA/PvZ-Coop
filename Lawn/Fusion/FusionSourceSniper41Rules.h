#pragma once
#include "FusionShooterParent41Rules.h"
#include "FusionShooterTiming.h"
#include <bit>
#include <cmath>
namespace LawnFusion {
inline bool SourceSniper41RequestsExtraShot(bool critical,bool ultimate50){return critical&&ultimate50;}
inline bool SourceSniper41Kind(uint16_t k){return k==986||k==1109||k==1424||k==1429||k==1448||k==1329||k==1478||k==1167;}
struct SourceSniper41State {
    bool ready=false,crosshair=false;
    float countdown=0,angleDegrees=0,crosshairX=0,crosshairY=0;
    float attackInterval=0; // Actual1448 mutable attackInterval; NearZombie belongs to its existing timeline.
    int32_t shots=0,crosshairOrder=0;
    SourceShooterParent41State parent;
};
inline bool SourceSniper41StateValid(const SourceSniper41State& s)
{
    if(!std::isfinite(s.attackInterval)||s.attackInterval<0||s.attackInterval>3)return false;
    if(!SourceShooterParent41StateValid(s.parent)||!std::isfinite(s.countdown)||!std::isfinite(s.angleDegrees)||!std::isfinite(s.crosshairX)||!std::isfinite(s.crosshairY))return false;
    if(!s.ready)return s.attackInterval==0&&!s.crosshair&&s.countdown==0&&s.angleDegrees==0&&s.crosshairX==0&&s.crosshairY==0&&!s.shots&&!s.crosshairOrder&&SourceShooterParent41Fresh(s.parent);
    return s.countdown>=0&&s.countdown<=3.151f;
}
inline bool TrySourceSniper41Shot(int32_t previous,int damage,int32_t& after,int& raw,int& type)
{
    if(damage<0)return false;
    const int32_t next=std::bit_cast<int32_t>(std::bit_cast<uint32_t>(previous)+1u);
    after=next;const bool critical=next%6==0;raw=critical?1000000:damage;type=critical?14:4;return true;
}
inline bool SourceSniper41Boss(uint16_t k)
{constexpr uint16_t kinds[]={43,44,46,212,218,219,220,221,222,223,224,228,229,230,231,234,235,243,244,249,259,260,261,339};for(auto v:kinds)if(v==k)return true;return false;}
// Actual4.1 root controllers. 1478 uses its own base-layer idle/shoot timeline.
inline constexpr double sourceSniper41Event1109[]={double(.25f)},sourceSniper41Event1424[]={double(.41666666f)},sourceSniper41Event1448[]={double(.3f)},sourceSniper41Event1478[]={double(.33333334f)},sourceSniper41Event1167[]={double(.75f)};
inline constexpr FusionShooterTimingProfile sourceSniper41Timings[]={
    {986,3,sourceSniper41Event1109,double(1.3f),double(.33333334f),true,0xffff,"shoot"},
    {1109,3,sourceSniper41Event1109,double(1.3f),double(.33333334f),true,0xffff,"shoot"},
    {1424,3,sourceSniper41Event1424,1,double(.98333335f),true,0xffff,"shoot"},
    {1429,3,sourceSniper41Event1109,double(1.3f),double(.33333334f),true,0xffff,"shoot"},
    {1448,3,sourceSniper41Event1448,1,double(.5f),true,0xffff,"shoot"},
    {1329,3,sourceSniper41Event1109,double(1.3f),double(.33333334f),true,0xffff,"shoot"},
    {1478,1.5f,sourceSniper41Event1478,1,double(.5f),true,253,"shoot"},
    {1167,3,sourceSniper41Event1167,2,1,true,0xffff,"shoot"}};
inline const FusionShooterTimingProfile* FindSourceSniper41Timing(uint16_t k){for(const auto&p:sourceSniper41Timings)if(p.kind==k)return &p;return nullptr;}
}
