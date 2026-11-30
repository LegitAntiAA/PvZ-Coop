#include "FusionBasePlantRules.h"
#include "FusionCatalog.h"
#include "FusionPlantTags41.h"
#include "FusionChomperRules.h"
#include "FusionShooterTiming.h"
#include <bit>
#include <cmath>
#include <limits>

namespace LawnFusion
{
namespace
{
constexpr FusionFumeProfile fumeProfiles[]={{7,0,false},{1037,5,false},{1023,0,true},{1159,0,false},{1160,0,false}};
constexpr double coldFumeEvents[]={static_cast<double>(.35f)};
constexpr double seaPuffEvents[]={static_cast<double>(.3f)};
const FusionShooterTimingProfile seaPuffTiming{19,1.5f,seaPuffEvents,1,.5,true,9};
const FusionShooterTimingProfile coldFumeTiming{1037,1.5f,coldFumeEvents,1,1,true,0xffff};
const FusionShooterTimingProfile hypnoFumeTiming{1023,1.5f,coldFumeEvents,1,1,true,0xffff};
const FusionShooterTimingProfile bucketTiming{1159,1.5f,coldFumeEvents,1,1,true,0xffff};
const FusionShooterTimingProfile helmetTiming{1160,1.5f,coldFumeEvents,1,1,true,0xffff};
constexpr double peaChomperEvent[]={static_cast<double>(.8333333f)};
const FusionShooterTimingProfile peaChomperTiming{1011,3,peaChomperEvent,1,2,true,4};
bool ShooterStatus(int status)
{
    if (status < 0) return false;
    switch (status)
    {
    case 1: case 3: case 7: case 9: case 10: case 12: case 16:
    case 20: case 21: case 22: case 23: case 24: return false;
    default: return true;
    }
}
}

const FusionShooterTimingProfile* FindSourceDerivedFume41Timing(uint16_t k,bool alternate)
{
 constexpr static double event[]={double(.35f)},air[]={double(.33333334f)},kelp[]={0,double(.5f),1};
 static const FusionShooterTimingProfile rows[]={
 {1193,1.5f,event,1,1,true,65535,"shoot","Shoot",0},
 {1291,1.5f,event,1,1,true,65535,"shoot","Shoot",0},
 {1362,1.5f,event,1,1,true,65535,"shoot","Shoot",0},
 {1393,1.5f,event,1,1,true,65535,"shoot","Shoot",0},{1428,1.5f,event,1,1,true,65535,"shoot","Shoot",0},{1492,1.5f,event,1,1,true,65535,"shoot","Shoot",0}};
 static const FusionShooterTimingProfile triple{1395,3.f,kelp,1.5,1.5,true,65535,"f(x)=sinx","Shoot",0};
 if(k==1395)return &triple;
 static const FusionShooterTimingProfile up{1393,1.5f,air,1,double(.8333333f),true,65535,"shoot2","Shoot",0};
 if(k==1393&&alternate)return &up;for(const auto&p:rows)if(p.kind==k)return &p;return nullptr;
}
const FusionFumeProfile* FindFusionFumeProfile(uint16_t kind)
{
    if(FusionUsesSource41Plant(kind)) {
        static constexpr FusionFumeProfile additional[]={{1158,0,false},{1172,0,false},{1193,0,false},{1291,0,false},{1362,0,false},{1393,0,false},{1395,0,false},{1428,0,false},{1492,0,false}};
        for(const auto& p:additional)if(p.kind==kind)return &p;
    }
    for (const auto& profile:fumeProfiles) if (profile.kind==kind) return &profile;
    return nullptr;
}
const FusionShooterTimingProfile* FindFusionBaseTimingProfile(uint16_t kind)
{
    if(FusionUsesSource41Plant(kind)&&SourceDerivedFume41Kind(kind))return FindSourceDerivedFume41Timing(kind);
    if (FusionSource41SmallPuffPlant(kind) || FindFusionFumeProfile(kind))
        if (const auto* profile=FindFusionSource41ShooterTimingProfile(kind)) return profile;
    if(kind==19)return &seaPuffTiming;
    if (kind==1159)return &bucketTiming;
    if (kind==1160)return &helmetTiming;
    if (kind==1011)return &peaChomperTiming;
    if (kind==1037) return &coldFumeTiming;
    if (kind==1023) return &hypnoFumeTiming;
    return kind==6 || kind==7 ? FindFusionShooterTimingProfile(kind) : nullptr;
}
bool TryGetFusionHypnoFumeThreshold(float health,int maximum,int armor,int armorMaximum,uint8_t mask,float& output)
{
    const int64_t total=static_cast<int64_t>(maximum)+armorMaximum;
    if (!std::isfinite(health) || health<0 || maximum<=0 || armor<0 || armorMaximum<0 || total<=0 ||
        total>(std::numeric_limits<int>::max)() || mask>127) return false;
    const int colors=std::popcount(mask);
    const volatile float combined=static_cast<float>(armor)+health;
    float threshold=combined/static_cast<float>(total);
    threshold=threshold>.5f ? 1.f : threshold+threshold;
    const volatile float adjustment=static_cast<float>(colors)*.05f;
    threshold=std::sqrt(threshold-adjustment);
    const float floor=.75f-adjustment;
    if (threshold<floor) threshold=floor;
    // Preserve source NaN comparison behavior for its negative sqrt domain:
    // NaN <= Random.value is false, so that branch damages instead of controls.
    output=threshold;
    return true;
}

bool TryGetFusionChomperTiming(float speed, FusionChomperTiming& result)
{
    return TryGetFusionChomperTiming(5,speed,result);
}

bool TryGetFusionBaseShotCounter(uint16_t kind, float speed, int& counter)
{
    const auto* timing=FindFusionBaseTimingProfile(kind);
    return timing && TryGetFusionShooterShotCounter(*timing, speed, counter);
}

float FusionBaseShootDuration(uint16_t kind, float speed)
{
    const auto* timing=FindFusionBaseTimingProfile(kind);
    return timing ? FusionShooterDuration(*timing, speed) : 0.0f;
}

bool FusionBaseCanAcquire(uint16_t kind, int status, bool sameRow,
    bool mindControlled, bool beforeDying, double deltaX)
{
    if ((kind != 6 && kind!=19 && !FindFusionFumeProfile(kind)) || !ShooterStatus(status) || !sameRow || mindControlled ||
        beforeDying || !std::isfinite(deltaX)) return false;
    return deltaX > 0 && deltaX < (kind == 6 || kind==19 ? 4.5 : 7.0) * kFusionBasePixelsX;
}

bool FusionPlantSearchUniqueZombieAllowed(int status, bool mindControlled, bool beforeDying)
{ return ShooterStatus(status) && !mindControlled && !beforeDying; }

bool FusionFumeCanHit(int status, bool sameRow, bool mindControlled, bool beforeDying, double deltaX)
{
    return ShooterStatus(status) && sameRow && !mindControlled && !beforeDying &&
        std::isfinite(deltaX) && deltaX >= 0 && deltaX <= 7.0 * kFusionBasePixelsX;
}

bool FusionChomperCanAcquire(int status, bool sameRow, bool mindControlled, bool beforeDying)
{
    if (status < 0 || !sameRow || mindControlled || beforeDying) return false;
    switch (status)
    {
    case 1: case 7: case 10: case 12: case 16:
    case 20: case 21: case 22: case 23: case 24: return false;
    default: return true;
    }
}

bool TryMakeFusionChomperRect(double x, double y, FusionBaseRect& result)
{
    if (!std::isfinite(x) || !std::isfinite(y)) return false;
    const double width = 1.5 * kFusionBasePixelsX, height = 1.5 * kFusionBasePixelsY;
    result = {x + .75 * kFusionBasePixelsX, y - 1.25 * kFusionBasePixelsY, width, height};
    return true;
}

bool TryMakeFusionPuffRect(double x, double y, FusionBaseRect& result)
{
    if (!std::isfinite(x) || !std::isfinite(y)) return false;
    const double width = .32 * kFusionBasePixelsX, height = .43096197 * kFusionBasePixelsY;
    result = {x - width / 2, y + .08048099 * kFusionBasePixelsY - height / 2, width, height};
    return true;
}

bool FusionPuffLifetimeExpired(int ageTicks) { return ageTicks < 0 || ageTicks > 75; }
bool FusionSource41SmallPuffPlant(uint16_t kind)
{return kind==6||kind==19||kind==1431;}
bool FusionSource41SmallPuffWaterPlant(uint16_t kind)
{
    uint32_t tags=0;
    return FusionSource41SmallPuffPlant(kind)&&Source41Generated::TryGetPlantTags41(kind,tags)&&
        (tags&Source41Generated::Tag41_waterPlant)!=0;
}
bool TryGetFusionFumeHitPolicy41(uint16_t kind,FusionFumeHitPolicy41& out,bool source41)
{
    if(!source41)return false;
    FusionFumeHitPolicy41 value;
    switch(kind) {
    case 7:case 1023:break;
    case 1037:value.damageType=3;value.coldLevelsAfterDamage=5;break;
    case 1158:value.multiplier=FusionFumeMultiplier41::IronDouble;break;
    case 1159:value.multiplier=FusionFumeMultiplier41::FirstArmorObjectTriple;break;
    case 1160:value.damageType=6;break;
    case 1172:value.addPoisonAfterDamage=true;break;
    default:return false;
    }
    out=value;return true;
}
bool FusionZombieWithIron41(uint16_t kind,int first,int second)
{
    if(first==2||first==4||first==7||first==8||second==1||second==3||second==6)return true;
    switch(kind) {
    case 14:case 16:case 18:case 29:case 38:case 39:case 40:
    case 108:case 119:case 200:case 201:case 210:case 219:case 221:case 222:
    case 237:case 250:case 310:case 311:case 312:case 313:case 314:case 321:case 322:case 323:return true;
    default:return false;
    }
}
bool TryGetFusionFumeDamage41(const FusionFumeHitPolicy41& p,int raw,uint16_t kind,
    int first,int second,bool firstObject,int& out)
{
    if(raw<0||first<0||second<0)return false;
    int factor=1;
    if(p.multiplier==FusionFumeMultiplier41::FirstArmorObjectTriple&&firstObject)factor=3;
    if(p.multiplier==FusionFumeMultiplier41::IronDouble&&FusionZombieWithIron41(kind,first,second))factor=2;
    const int64_t value=int64_t(raw)*factor;
    // Reviewed ordinary actor stats fit this domain; overflowing foreign
    // mutable attack values are unbound, not silently saturated or wrapped.
    if(value>(std::numeric_limits<int>::max)())return false;
    out=static_cast<int>(value);return true;
}
bool FusionFumeOrdinaryTarget41(int status,bool row,bool mind,double dx,double range,bool acquisition)
{
    if(status<0||status>48||!row||mind||!std::isfinite(dx)||!std::isfinite(range)||range<=0)return false;
    switch(status){case 1:case 3:case 7:case 9:case 10:case 12:case 16:case 20:case 21:case 22:case 23:case 24:case 44:return false;}
    return acquisition?dx>0&&dx<range:dx>=0&&dx<=range;
}

bool TryGetFusionFumeEffect41(uint16_t kind,uint16_t& sourceFx)
{
    uint16_t value=0;
    switch(kind){case 7:value=19;break;case 1023:value=21;break;case 1037:value=30;break;
    case 1158:value=91;break;case 1159:value=92;break;case 1160:value=93;break;case 1172:value=94;break;
    default:return false;}
    sourceFx=value;return true;
}

}
