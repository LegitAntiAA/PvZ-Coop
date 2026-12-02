#pragma once
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <span>
namespace LawnFusion {
// New source state on the existing native Plant. Health remains in Plant;
// these source fields have no equivalent native counter or health slot.
struct SourcePlantDamage41State {
    bool ready=false;
    float defence=1;
    int shield=0;
    bool undead=false;
    float flashCountDown=0; // Actual Plant+208; independent of GetDamage readiness/flashTime+204.
    float lastTakeDamageTime=0; // Actual Plant+210, advanced by base PlantUpdate.
    std::array<float,8> timers{};
    uint8_t jigsawMask=0;
    bool hasEffect101=false;
    float effect101=0;
    float fragileRemaining101=0; // Actual Fragile_plant lifetime; independent of curse103.
    bool operator==(const SourcePlantDamage41State&) const=default;
};
inline bool SourcePlantDamage41StateValid(const SourcePlantDamage41State& s)
{
    if(!std::isfinite(s.flashCountDown)||s.flashCountDown<0)return false;
    if(!s.ready){auto neutral=s;neutral.flashCountDown=0;return neutral==SourcePlantDamage41State{};}
    if(!std::isfinite(s.defence)||!std::isfinite(s.lastTakeDamageTime)||s.lastTakeDamageTime<0||s.shield<0||!std::isfinite(s.effect101)||(!s.hasEffect101&&s.effect101!=0))return false;
    if(!std::isfinite(s.fragileRemaining101)||s.fragileRemaining101<0||s.fragileRemaining101>15||(!s.hasEffect101&&s.fragileRemaining101!=0))return false;
    for(float timer:s.timers)if(!std::isfinite(timer)||timer<0)return false;
    return true;
}
inline bool TryStepSourcePlantFlash41(const SourcePlantDamage41State& before,float fixedDelta,SourcePlantDamage41State& after)
{
 if(!SourcePlantDamage41StateValid(before)||!std::isfinite(fixedDelta)||fixedDelta<0)return false;
 auto next=before;
 // Exact Plant.FlashUpdate: IronCurtain returns before this independent
 // countdown, including actors whose GetDamage implementation is overridden.
 if(next.timers[3]<=0&&next.flashCountDown>0){next.flashCountDown-=fixedDelta;if(next.flashCountDown<=0)next.flashCountDown=0;}
 after=next;return true;
}
inline bool TryStepSourcePlantTimers41(const SourcePlantDamage41State& before,float elapsed,
    SourcePlantDamage41State& after,bool& ironCurtainExpired)
{
    if(!before.ready||!SourcePlantDamage41StateValid(before)||!std::isfinite(elapsed)||elapsed<0)return false;
    auto s=before;bool expired=false;s.lastTakeDamageTime+=elapsed;
    for(std::size_t i=0;i<s.timers.size();++i)if(s.timers[i]>0)
    {
        s.timers[i]-=elapsed;
        if(s.timers[i]<=0){s.timers[i]=0;expired|=i==3;}
    }
    after=s;ironCurtainExpired=expired;return true;
}
inline int SourcePlantDamage41Subtract(int health,int damage)
{
    return std::bit_cast<int>(std::bit_cast<uint32_t>(health)-std::bit_cast<uint32_t>(damage));
}
// Literal operation order from Plant.GetDamage1804CD420. All world/effect
// facts must be bound before use; this helper supplies no default-world query.
struct SourcePlantDamage41Facts {
    int health=0,maximum=0,shield=0,potKind=-1;
    float defence=1,ultimate2000Level=0,effect101=0,travelReduction=0;
    bool ultimate2000=false,advanced4006=false,advanced1015=false,isConnected=false;
    bool timer6=false,lowHealthBuff29=false,aura212=false,jigsaw3=false,timer1=false;
    bool doubleDamage=false,debuff1012=false,hasEffect101=false;
};
inline float PlantDamageF32(float value){volatile float rounded=value;return rounded;}
inline int PlantDamageSourceInt32(float value)
{
    // Source x64 CVTTSS2SI yields integer-indefinite for out-of-range input.
    if(!std::isfinite(value)||value>=2147483648.0f||value<-2147483648.0f)
        return (std::numeric_limits<int>::min)();
    return static_cast<int>(value);
}
inline bool TrySourcePlantGetDamage41(int raw,const SourcePlantDamage41Facts& f,
    std::span<const float> randomValues,int& result,std::size_t& randomUsed)
{
    if(f.maximum<=0||f.shield<0||!std::isfinite(f.defence)||
       !std::isfinite(f.ultimate2000Level)||!std::isfinite(f.effect101)||!std::isfinite(f.travelReduction))return false;
    std::size_t used=0;
    auto random=[&](float& value){if(used>=randomValues.size())return false;value=randomValues[used++];return std::isfinite(value)&&value>=0&&value<=1;};
    float value=PlantDamageF32(static_cast<float>(raw)),roll=0;
    if(f.ultimate2000){if(!random(roll))return false;
        if(roll<PlantDamageF32(f.ultimate2000Level*.3f)){result=1;randomUsed=used;return true;}}
    if(f.advanced4006){if(!random(roll))return false;if(roll<.2f){result=1;randomUsed=used;return true;}}
    if(raw>0&&f.advanced1015&&f.isConnected){value=PlantDamageF32(static_cast<float>(raw)*.5f);if(value<=1)value=1;}
    if(f.timer6)value=PlantDamageF32(value*.1f);
    value=PlantDamageF32(value*f.defence);
    if(static_cast<float>(f.health)<PlantDamageF32(static_cast<float>(f.maximum)*.3f)&&f.lowHealthBuff29)
        value=PlantDamageF32(value*.5f);
    if(f.shield>0)value=PlantDamageF32(value*.8f);
    if(f.aura212)value=PlantDamageF32(value*.1f);
    if(f.potKind==1311)value=PlantDamageF32(value*.8f);
    if(f.jigsaw3)value=PlantDamageF32(value*.85f);
    if(f.timer1)value=PlantDamageF32(value*3.0f);
    if(f.doubleDamage)value=PlantDamageF32(value+value);
    if(f.debuff1012)value=PlantDamageF32(value*1.5f);
    if(f.hasEffect101)value=PlantDamageF32(value*PlantDamageF32(f.effect101+1));
    value=PlantDamageF32(value-PlantDamageF32(value*f.travelReduction));
    const float finalValue=1.0f<=value?value:1.0f;
    result=PlantDamageSourceInt32(finalValue);randomUsed=used;return true;
}
}
