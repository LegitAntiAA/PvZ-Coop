#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion {
// Host Board owns active DelayAction clips. No Plant pointer or lifetime is
// retained: StarHypno.OnEat appends these AFTER its own Die0.
enum class SourceDelayedAction41Kind:uint8_t {StarHypnoVolley=1};
struct SourceDelayedAction41 {
    SourceDelayedAction41Kind kind=SourceDelayedAction41Kind::StarHypnoVolley;
    float remaining=0;
    int initialNativeTick=0;
    uint32_t epoch=0,targetFullUid=0,targetToken=0;
    uint16_t targetNetId=0,targetKind=0;
    int capturedDamage=0;
    uint8_t index=0;
};
inline bool SourceDelayedAction41Valid(const SourceDelayedAction41& action)
{
    return action.kind==SourceDelayedAction41Kind::StarHypnoVolley&&
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=5.9f&&
        action.targetFullUid&&action.targetToken&&action.targetNetId&&
        action.capturedDamage>=0&&action.index<60;
}
}
