#pragma once
#include "FusionShooterTiming.h"
#include "FusionGeneratedKernel41Rules.h"
#include <cstdint>
#include <limits>

namespace LawnFusion {
// These are actual subclass fields, not aliases of Shooter/Attribute clocks.
struct SourceSpruce41State {
    bool ready=false;
    uint8_t phase=0; // Actual recovery/action status25, otherwise ordinary0.
    float lotusRecoverRemaining=0; // LotusSpruce +270
    int32_t magazine=0;             // WaterBallista +280
    float fillingRemaining=0;       // WaterBallista +284
    int32_t thornsFromType=0;      // ThornsSpruce +270
};
inline bool SourceSpruce41Kind(uint16_t k)
{switch(k){case 947:case 1217:case 1219:case 1220:case 1221:case 1247:case 1254:case 1260:case 1406:return true;default:return false;}}
inline bool SourceSpruce41ClockKind(uint16_t k){return k==947||k==1221;}
inline bool SourceSpruce41Automatic(uint16_t k){return SourceSpruce41Kind(k)&&k!=1221&&k!=1406;}
inline bool SourceSpruce41StateValid(uint16_t k,const SourceSpruce41State&s)
{
    if(s.phase!=0&&s.phase!=25)return false;
    if(s.phase&&k!=1221&&k!=1406)return false;
    if(!s.ready)return s.phase==0&& s.lotusRecoverRemaining==0&&s.magazine==0&&s.fillingRemaining==0&&s.thornsFromType==0;
    return SourceSpruce41Kind(k)&&std::isfinite(s.lotusRecoverRemaining)&&std::isfinite(s.fillingRemaining)&&
        (k==1221?(s.lotusRecoverRemaining>=-.02f&&s.lotusRecoverRemaining<=1):s.lotusRecoverRemaining==0)&&
        (k==1254?(s.magazine>=0&&s.magazine<=4&&s.fillingRemaining>=-.02f&&s.fillingRemaining<=3):s.magazine==0&&s.fillingRemaining==0)&&
        (k==1406?(s.thornsFromType>=-1&&s.thornsFromType<=65535):s.thornsFromType==0);
}
inline constexpr double sourceSpruce41Event[]={double(.41666666f)};
inline constexpr double sourceBallista41Event[]={double(1.f)};
inline constexpr double sourceWaterBallista41Event[]={double(.6666667f)};
inline constexpr double sourceLotus41Event[]={double(1.5f)};
inline constexpr FusionShooterTimingProfile sourceSpruce41Timing[]={
    {947,1.5f,sourceSpruce41Event,1.,double(.6666667f),true,142,"shoot","body/zi_dan/flower",.1f},
    {1217,3.f,sourceSpruce41Event,1.,double(.6666667f),true,128,"shoot","body/zi_dan",.1f},
    {1219,1.5f,sourceSpruce41Event,1.,double(.6666667f),true,134,"shoot","body/zi_dan/wate",.1f},
    {1220,3.f,sourceSpruce41Event,1.,double(.6666667f),true,136,"shoot","body/zi_dan/flower",.1f},
    {1221,0.f,sourceLotus41Event,1.,double(1.6666666f),true,139,"recover","body/3",0},
    {1247,3.f,sourceBallista41Event,1.,double(2.f),true,148,"shoot","zidan",0},
    {1254,1.f,sourceWaterBallista41Event,1.5,double(1.1666666f),true,149,"shoot","z2",0},
    {1254,1.f,sourceWaterBallista41Event,1.5,double(1.1666666f),true,150,"shoot2","z2",0},
    {1260,3.f,sourceSpruce41Event,1.,double(.6666667f),true,151,"shoot","body/zi_dan/zi_dan",.1f},
    {1406,0.f,sourceSpruce41Event,1.,double(.6666667f),true,224,"shoot","body",0}
};
inline const FusionShooterTimingProfile* FindSourceSpruce41Timing(uint16_t k,bool alternate=false)
{for(const auto&p:sourceSpruce41Timing)if(p.kind==k&&((p.projectileKind==150)==alternate||k!=1254))return &p;return nullptr;}
struct SourceSpruce41Box {uint16_t kind;float sx,sy,w,h,x,y;};
// Actual root BoxCollider2D and root localScale. SetBullet overwrites root position.
inline constexpr SourceSpruce41Box sourceSpruce41Boxes[]={
    {94,.7768318f,.7768319f,1.29076f,1.302192f,-.00829649f,.006222397f},
    {128,1,1,.76975906f,.8691353f,.026566327f,-.06543234f},
    {134,.4f,.4f,1.2623625f,1.2836785f,.02765736f,.03315091f},
    {135,.4f,.4f,1.2623625f,1.2836785f,.02765736f,.03315091f},
    {136,.7768318f,.7768319f,1.29076f,1.302192f,-.00829649f,.006222397f},
    {138,.7768318f,.7768319f,1.29076f,1.302192f,-.00829649f,.006222397f},
    {139,1,1,.4316392f,.40597498f,0,0},
    {142,.7768318f,.7768319f,1.29076f,1.302192f,-.00829649f,.006222397f},
    {148,1,1,1.2989802f,.10142982f,.17193198f,.011886999f},
    {149,1,1,1.2989802f,.10142982f,.17193198f,.011886999f},
    {150,1,1,1.2989802f,.10142982f,.17193198f,.011886999f},
    {151,1,1,.96707606f,.10142982f,.0059798956f,.011886999f},
    {224,1.1341388f,1.1341388f,.59006286f,.5450561f,0,-.02182585f}
};
inline const SourceSpruce41Box* FindSourceSpruce41Box(uint16_t k)
{for(const auto&b:sourceSpruce41Boxes)if(b.kind==k)return &b;return nullptr;}
inline bool SourceSpruce41Projectile(uint16_t k){return k!=94&&FindSourceSpruce41Box(k);}
inline bool SourceSpruce41OwnsPayload(uint16_t parent,uint16_t bullet)
{switch(parent){case 947:return bullet==142;case 1217:return bullet==128;case 1219:return bullet==134||bullet==135;case 1220:return bullet==136||bullet==138;case 1221:return bullet==139;case 1247:return bullet==148;case 1254:return bullet==149||bullet==150;case 1260:return bullet==151;case 1402:case 1406:return bullet==101||bullet==224;default:return false;}}
inline int SourceSpruce41Cap(uint16_t k)
{return k==148||k==149||k==150?3:k==128||k==136||k==138||k==151?2:k==142?(std::numeric_limits<int>::max)():1;}
}
