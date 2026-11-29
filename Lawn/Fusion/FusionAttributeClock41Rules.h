#pragma once
#include <cstdint>
namespace LawnFusion {
// Source Plant fields +1F0/+1F4/+1F8/+1FC/+200. The revision carries
// source int32 bits; equality and wrapping increment preserve the source ABI.
struct SourceAttributeClock41 {
    bool ready=false;
    float remaining=0,maximum=-1,last=0;
    bool completionPending=false;
    uint32_t revision=0;
};
struct SourceAttributeDispatch41 {bool due=false;uint32_t revision=0;};
// Shared source Awake564BC0 and Mouse759750 free-Pea operation. This is a
// capability table; runtime/codec still require the admitted source cohort.
bool SourceFreePeaTap41Kind(uint16_t kind);
bool TryGetSourceFreePeaTap41Result(uint16_t kind,uint16_t& result);
bool TryInitSourceFreePeaTap41Clock(const SourceAttributeClock41&,SourceAttributeClock41&);
bool SourceFreePeaTap41ClockValid(const SourceAttributeClock41&);
bool SourceFreePeaTap41Ready(const SourceAttributeClock41&);
bool SourceAttributeClock41Valid(const SourceAttributeClock41&);
// Source SetAttributeCountdown4D2D20 and property setter4D7C90 are distinct.
bool TrySetSourceAttributeClock41(const SourceAttributeClock41&,float remaining,float maximum,SourceAttributeClock41&);
bool TryAssignSourceAttributeCountdown41(const SourceAttributeClock41&,float value,SourceAttributeClock41&);
// Commit prefix before callback; read the fresh same-generation state again
// before Finish. Never retain a metadata reference across the callback.
bool TryBeginSourceAttributeStep41(const SourceAttributeClock41&,float elapsed,SourceAttributeClock41&,SourceAttributeDispatch41&);
bool TryFinishSourceAttributeStep41(const SourceAttributeClock41& afterCallback,const SourceAttributeDispatch41&,SourceAttributeClock41&);
}
