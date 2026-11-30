#include "FusionAttributeClock41Rules.h"
#include <algorithm>
#include <cmath>
namespace LawnFusion {
namespace {
// Actual source literal182A9D050, pinned in source-clock-contract.json.
constexpr float minimum=0.0001f;
float Assign(const SourceAttributeClock41& state,float value) {
    return state.maximum>=0.f&&state.remaining<=0.f&&value>0.f?
        (std::max)(state.maximum,minimum):value;
}
}
bool SourceFreePeaTap41Kind(uint16_t kind)
{return kind==1008||kind==1108||kind==1320||kind==1321||kind==1105||kind==1107;}
bool TryGetSourceFreePeaTap41Result(uint16_t kind,uint16_t& result)
{
    switch(kind){case 1105:result=1107;break;case 1107:result=1106;break;case 1008:result=1108;break;case 1108:result=1017;break;
        case 1320:result=1321;break;case 1321:result=1322;break;default:return false;}
    return true;
}
bool TryInitSourceFreePeaTap41Clock(const SourceAttributeClock41& before,SourceAttributeClock41& out)
{
    if(before.ready||!SourceAttributeClock41Valid(before))return false;
    auto initialized=before;initialized.ready=true;
    return TryAssignSourceAttributeCountdown41(initialized,15.f,out);
}
bool SourceFreePeaTap41Ready(const SourceAttributeClock41& state)
{return state.ready&&SourceFreePeaTap41ClockValid(state)&&state.remaining==0.f;}
bool SourceFreePeaTap41ClockValid(const SourceAttributeClock41& s)
{
    return s.ready&&SourceAttributeClock41Valid(s)&&s.remaining>=0.f&&s.remaining<=15.f&&
        s.maximum==-1.f&&s.last>=0.f&&s.last<=15.f&&!s.completionPending&&!s.revision;
}
bool SourceAttributeClock41Valid(const SourceAttributeClock41& s) {
    if(!std::isfinite(s.remaining)||!std::isfinite(s.maximum)||!std::isfinite(s.last))return false;
    return s.ready||(s.remaining==0.f&&s.maximum==-1.f&&s.last==0.f&&!s.completionPending&&!s.revision);
}
bool TrySetSourceAttributeClock41(const SourceAttributeClock41& s,float remaining,float maximum,SourceAttributeClock41& out) {
    if(!s.ready||!SourceAttributeClock41Valid(s)||!std::isfinite(remaining)||!std::isfinite(maximum))return false;
    auto next=s;++next.revision;
    if(maximum>=0.f)next.maximum=(std::max)(remaining,maximum);
    next.completionPending=remaining==0.f;
    next.remaining=remaining;next.last=remaining;out=next;return true;
}
bool TryAssignSourceAttributeCountdown41(const SourceAttributeClock41& s,float value,SourceAttributeClock41& out) {
    if(!s.ready||!SourceAttributeClock41Valid(s)||!std::isfinite(value))return false;
    auto next=s;next.remaining=Assign(next,value);out=next;return true;
}
bool TryBeginSourceAttributeStep41(const SourceAttributeClock41& s,float elapsed,SourceAttributeClock41& out,SourceAttributeDispatch41& dispatch) {
    if(!s.ready||!SourceAttributeClock41Valid(s)||!std::isfinite(elapsed)||elapsed<0.f)return false;
    auto next=s;SourceAttributeDispatch41 event;
    if(next.maximum>=0.f&&next.remaining>0.f&&next.last<=0.f)
        next.remaining=Assign(next,(std::max)(next.maximum,minimum));
    if(next.remaining>0.f||next.completionPending) {
        if(next.remaining>0.f) {
            const float value=next.remaining-elapsed;
            if(!std::isfinite(value))return false;
            next.remaining=Assign(next,value);
        }
        if(next.remaining<=0.f) {
            next.completionPending=false;
            next.remaining=Assign(next,0.f);
            event={true,next.revision};
        }
    }
    if(!event.due)next.last=next.remaining;
    out=next;dispatch=event;return true;
}
bool TryFinishSourceAttributeStep41(const SourceAttributeClock41& after,const SourceAttributeDispatch41& event,SourceAttributeClock41& out) {
    if(!after.ready||!SourceAttributeClock41Valid(after)||!event.due)return false;
    auto next=after;
    if(next.maximum>=0.f&&next.remaining>0.f&&next.revision==event.revision)
        next.remaining=Assign(next,(std::max)(next.maximum,minimum));
    next.last=next.remaining;out=next;return true;
}
}
