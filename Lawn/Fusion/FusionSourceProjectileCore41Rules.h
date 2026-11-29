#pragma once
#include <cmath>
#include <cstdint>
#include <limits>
namespace LawnFusionGenerated41 {
// These are views/operation results over the real native actor and canonical
// metadata. None owns an actor, update loop, random source, or ticking clock.
inline bool SourceMovingWay41Valid(unsigned way){return way<=17;}
struct SourceExistAnchor41 {int nativeAge=0;float seconds=0;};
struct SourceProjectileCore41View {
    bool revision41=false;int fromType=-1;unsigned movingWay=0;
    uint32_t nativeAge=0,existAnchorAge=0;float existBaseSeconds=0;
};
inline bool TrySampleSourceExist41(unsigned way,int actualNativeAge,
    const SourceExistAnchor41& anchor,float& out)
{
    if(!SourceMovingWay41Valid(way)||anchor.nativeAge<0||actualNativeAge<anchor.nativeAge||!std::isfinite(anchor.seconds)||anchor.seconds<0)return false;
    const float value=way==11?anchor.seconds:anchor.seconds+float(actualNativeAge-anchor.nativeAge)*.01f;
    if(!std::isfinite(value))return false;out=value;return true;
}
inline bool TryRebaseSourceExist41(unsigned oldWay,unsigned newWay,int actualNativeAge,
    const SourceExistAnchor41& before,SourceExistAnchor41& out)
{
    float value=0;if(!SourceMovingWay41Valid(newWay)||!TrySampleSourceExist41(oldWay,actualNativeAge,before,value))return false;
    out={actualNativeAge,value};return true;
}
template<class PlantTypeKnown,class ProjectileAdmitted>
inline bool SourceProjectileCore41Domain(const SourceProjectileCore41View& v,unsigned kind,
    PlantTypeKnown plantTypeKnown,ProjectileAdmitted projectileAdmitted)
{
    if(!v.revision41)return v.fromType==-1&&v.movingWay==0&&v.nativeAge==0&&v.existAnchorAge==0&&v.existBaseSeconds==0;
    if(!projectileAdmitted(kind)||!plantTypeKnown(v.fromType)||!SourceMovingWay41Valid(v.movingWay)||
       v.nativeAge>uint32_t((std::numeric_limits<int>::max)())||v.existAnchorAge>v.nativeAge)return false;
    float seconds=0;return TrySampleSourceExist41(v.movingWay,int(v.nativeAge),{int(v.existAnchorAge),v.existBaseSeconds},seconds);
}
template<class PlantTypeKnown,class ProjectileAdmitted>
inline bool TryCaptureSourceProjectileCore41(const SourceProjectileCore41View& before,unsigned kind,
    uint32_t contextUid,uint32_t actualUid,int actualNativeAge,PlantTypeKnown plantTypeKnown,
    ProjectileAdmitted projectileAdmitted,SourceProjectileCore41View& out)
{
    if(!contextUid||contextUid!=actualUid||actualNativeAge<0)return false;
    auto next=before;
    if(next.revision41)next.nativeAge=uint32_t(actualNativeAge);
    if(!SourceProjectileCore41Domain(next,kind,plantTypeKnown,projectileAdmitted))return false;
    out=next;return true;
}
inline bool TrySourceBaseLifetime41(unsigned way,float seconds,bool& expired)
{
    if(!SourceMovingWay41Valid(way)||!std::isfinite(seconds))return false;
    expired=(way==1&&seconds>.75f)||seconds>20.f;return true;
}
struct SourceVelocity41 {float x=0,y=0,gravityDrop=0,appliedDrop=0;};
inline bool TryRestoreSourceGravity41(const SourceVelocity41& before,SourceVelocity41& out)
{
    if(!std::isfinite(before.x)||!std::isfinite(before.y)||!std::isfinite(before.gravityDrop)||!std::isfinite(before.appliedDrop))return false;
    auto next=before;next.y+=before.appliedDrop;next.appliedDrop=0;
    if(!std::isfinite(next.y))return false;out=next;return true;
}
inline bool TryAdvanceSourceVelocity41(unsigned way,bool hugeGravity,float fixedDt,
    const SourceVelocity41& afterPositionUpdate,float accelerationX,float accelerationY,
    float physicsGravityY,SourceVelocity41& out)
{
    const auto& before=afterPositionUpdate;
    if(!SourceMovingWay41Valid(way)||!std::isfinite(fixedDt)||fixedDt<0||
       !std::isfinite(before.x)||!std::isfinite(before.y)||!std::isfinite(before.gravityDrop)||!std::isfinite(before.appliedDrop)||
       !std::isfinite(accelerationX)||!std::isfinite(accelerationY)||!std::isfinite(physicsGravityY)||before.appliedDrop!=0)return false;
    auto next=before;next.x+=accelerationX*fixedDt;
    if(hugeGravity&&way==8)next.y+=(accelerationY+accelerationY)*fixedDt;
    else {
        next.y+=accelerationY*fixedDt;
        if(hugeGravity&&way!=11&&way!=9&&way!=10){next.gravityDrop+=fixedDt*std::abs(physicsGravityY);next.y-=next.gravityDrop;next.appliedDrop=next.gravityDrop;}
        else next.gravityDrop=0;
    }
    if(!std::isfinite(next.x)||!std::isfinite(next.y)||!std::isfinite(next.gravityDrop)||!std::isfinite(next.appliedDrop))return false;
    out=next;return true;
}
enum class SourceSplitDecision41 {Keep,ReturnRight,Retire};
inline bool TrySourceSplitDecision41(float x,float y,float minX,float minY,float maxX,float maxY,SourceSplitDecision41& out)
{
    if(!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(minX)||!std::isfinite(minY)||!std::isfinite(maxX)||!std::isfinite(maxY)||minX>maxX||minY>maxY)return false;
    out=x<minX?SourceSplitDecision41::ReturnRight:(x>maxX||y<minY||y>maxY)?SourceSplitDecision41::Retire:SourceSplitDecision41::Keep;return true;
}
}
