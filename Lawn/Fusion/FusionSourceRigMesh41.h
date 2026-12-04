#pragma once
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>
namespace LawnFusion {
// Only live angular physics state. Static bones, weights and constraint
// parameters belong to the immutable source resource, never the snapshot.
struct SourceRigAngularHistory41 {
 float previousTipX=0,previousTipY=0,offset=0,velocity=0;
};
struct SourceRigHistory41 {
 bool ready=false;
 float remainder=0;
 float effectsLocalX=0,effectsLocalY=0;
 std::vector<SourceRigAngularHistory41> angular;
};
inline bool SourceRigHistoryFresh41(const SourceRigHistory41&s)
{return !s.ready&&s.remainder==0&&s.effectsLocalX==0&&s.effectsLocalY==0&&s.angular.empty();}
inline bool SourceHypnoCattailRigHistoryValid41(uint16_t kind,bool source,const SourceRigHistory41&s)
{
 if(!source||(kind!=993&&kind!=994)||!s.ready)return SourceRigHistoryFresh41(s);
 if(!std::isfinite(s.effectsLocalX)||!std::isfinite(s.effectsLocalY)||!std::isfinite(s.remainder)||s.remainder<0||s.remainder>=1.f/60.f||s.angular.size()!=185)return false;
 for(const auto&v:s.angular)if(!std::isfinite(v.previousTipX)||!std::isfinite(v.previousTipY)||!std::isfinite(v.offset)||!std::isfinite(v.velocity))return false;
 return true;
}
// Animation clocks are read from the actor's three real source tracks.
struct SourceRigTrackInput41 {
 const char*animation=nullptr;
 const char*previous=nullptr;
 float time=0,previousTime=0,mix=1;
 bool loop=false,previousLoop=false;
};
struct SourceRigInput41 {
 std::array<SourceRigTrackInput41,3>tracks;
 // (a*x+c*y+tx,b*x+d*y+ty), skeleton coordinates -> source world.
 // Includes the actual prefab scale and SkeletonData.scale exactly once.
 std::array<double,6>root{1,0,0,1,0,0};
 bool effectsOverride=false;
 std::array<double,2>effectsLocal{};
 float effectsLocalScale=1.5f;
 float brightness=1;
 bool tintBlack=false;
};
}
