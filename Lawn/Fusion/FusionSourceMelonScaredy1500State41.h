#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion {
struct SourceMelonScaredy1500State41 {
 bool scared=false,chargedShotPending=false,releasingCharge=false,chargeReady=false;
 float chargeTime=0;
};
inline bool SourceMelonScaredy1500Fresh41(const SourceMelonScaredy1500State41&s)
{return !s.scared&&!s.chargedShotPending&&!s.releasingCharge&&!s.chargeReady&&!s.chargeTime;}
inline bool SourceMelonScaredy1500FieldsValid41(uint16_t kind,bool source,const SourceMelonScaredy1500State41&s)
{return source&&kind==1500?std::isfinite(s.chargeTime)&&s.chargeTime>=0&&s.chargeTime<=10:SourceMelonScaredy1500Fresh41(s);}
// Actual268 child Sprite localScale/rotation. For265/267 the same typed
// carrier stores the created ROOT localScale, which also scales its Circle58.
struct SourcePultSprite41 {float x=1,y=1,angle=0;};
inline bool SourcePultSpriteFresh41(const SourcePultSprite41&s){return s.x==1&&s.y==1&&s.angle==0;}
inline bool SourcePultSpriteValid41(uint16_t kind,bool source,const SourcePultSprite41&s)
{return source&&(kind==268||kind==265||kind==267)?std::isfinite(s.x)&&std::isfinite(s.y)&&std::isfinite(s.angle)&&s.x>=0&&s.y>=0&&((kind!=265&&kind!=267)||s.angle==0)&&s.angle>=-3.141593f&&s.angle<=3.141593f:SourcePultSpriteFresh41(s);}
}
