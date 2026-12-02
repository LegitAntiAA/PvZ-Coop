#include "FusionPlantAttack41Timeline.h"
#include "FusionSourceGraph313.h"
#include <algorithm>
#include <cmath>
namespace LawnFusion
{
namespace
{
using Phase=SourceAttackPhase41;
bool Mutable(SourcePlantAttack41Policy p){return p==SourcePlantAttack41Policy::DamageOnly||p==SourcePlantAttack41Policy::GatlingDoom930||p==SourcePlantAttack41Policy::PeaScaredy1425;}
const FusionSourceGraph313State* State(Phase p)
{
    // Exact exported controller durations; no global graph or source enum alias.
    static const FusionSourceGraph313State states[]={
        {"idle","idle",1.5f,1,true,1,false,nullptr,0,nullptr,0,-1},
        {"shoot","shoot",.5f,1,false,1,false,nullptr,0,nullptr,0,-1},
        {"scared","scared",1,1,false,1,false,nullptr,0,nullptr,0,-1},
        {"scaredidle","scaredidle",1.5166667f,1,true,1,false,nullptr,0,nullptr,0,-1},
        {"scaredgrow","scaredgrow",1.0166667f,1,false,1,false,nullptr,0,nullptr,0,-1}};
    return unsigned(p)<5?&states[unsigned(p)]:nullptr;
}
// A ready DamageOnly timeline is actual1448; the native per-kind validator owns
// this binding. Other DamageOnly actors keep the existing fresh-neutral timeline.
bool Scaredy(SourcePlantAttack41Policy p){return p==SourcePlantAttack41Policy::PeaScaredy1425||p==SourcePlantAttack41Policy::DamageOnly;}
bool PhaseAllowed(SourcePlantAttack41Policy p,Phase q){return State(q)&&(Scaredy(p)||q==Phase::Idle||q==Phase::Shoot);}
float ShootFade(SourcePlantAttack41Policy p){return p==SourcePlantAttack41Policy::DamageOnly?.25f:p==SourcePlantAttack41Policy::PeaScaredy1425?.05f:.1f;}
float Rate(const SourcePlantAttack41State& s,Phase p,float speed){return p==Phase::Shoot&&s.policy!=SourcePlantAttack41Policy::DamageOnly?(s.shootSpeedWritten?s.shootSpeed:1.f):speed;}
void ClearFade(SourceAttackTimeline41& t)
{t.blending=false;t.outgoing=Phase::Idle;t.outgoingLoops=0;t.outgoingSeconds=t.fadeElapsed=t.fadeDuration=0;}
void Enter(SourceAttackTimeline41& t,Phase p,float fade)
{
    if(fade>0){t.blending=true;t.outgoing=t.phase;t.outgoingLoops=t.loops;t.outgoingSeconds=t.seconds;t.fadeElapsed=0;t.fadeDuration=fade;}
    else ClearFade(t);
    t.phase=p;t.loops=0;t.seconds=0;t.shotConsumed=false;
    if(p==Phase::Shoot)t.shootQueued=false;
}
bool Immediate(SourcePlantAttack41State& s)
{
    auto& t=s.timeline;if(t.blending)return false; // Actual InterruptionSource=0.
    switch(t.phase)
    {
    case Phase::Idle:
        if(Scaredy(s.policy)&&t.nearZombie){Enter(t,Phase::Scared,.25f);return true;}
        if(t.shootQueued){Enter(t,Phase::Shoot,ShootFade(s.policy));return true;}break;
    case Phase::Shoot:if(t.seconds>=.5f){Enter(t,Phase::Idle,0);return true;}break;
    case Phase::Scared:if(t.seconds>=.75f){Enter(t,Phase::ScaredIdle,.25f);return true;}break;
    case Phase::ScaredIdle:if(!t.nearZombie){Enter(t,Phase::ScaredGrow,.25f);return true;}break;
    case Phase::ScaredGrow:if(t.seconds>=.75f*State(Phase::ScaredGrow)->duration){Enter(t,Phase::Idle,.25f);return true;}break;
    }
    return false;
}
}
bool SourceAttackTimeline41Valid(SourcePlantAttack41Policy p,const SourceAttackTimeline41& t)
{
    if(!t.ready)return t.phase==Phase::Idle&&!t.loops&&t.seconds==0&&!t.shootQueued&&!t.nearZombie&&!t.shotConsumed&&
        !t.blending&&t.outgoing==Phase::Idle&&!t.outgoingLoops&&t.outgoingSeconds==0&&t.fadeElapsed==0&&t.fadeDuration==0;
    if(!Mutable(p)||!PhaseAllowed(p,t.phase)||!FusionSourceGraph313CursorValid(*State(t.phase),{t.loops,t.seconds})||
       (t.phase!=Phase::Shoot&&t.shotConsumed)||(t.phase==Phase::Shoot&&((t.seconds>=.3f)!=t.shotConsumed)))return false;
    if(!t.blending)return t.outgoing==Phase::Idle&&!t.outgoingLoops&&t.outgoingSeconds==0&&t.fadeElapsed==0&&t.fadeDuration==0;
    if(!PhaseAllowed(p,t.outgoing)||!FusionSourceGraph313CursorValid(*State(t.outgoing),{t.outgoingLoops,t.outgoingSeconds})||
       !std::isfinite(t.fadeElapsed)||t.fadeElapsed<0||t.fadeElapsed>=t.fadeDuration)return false;
    float expected=0;
    if(t.outgoing==Phase::Idle&&t.phase==Phase::Shoot)expected=ShootFade(p);
    if(Scaredy(p)&&
       ((t.outgoing==Phase::Idle&&t.phase==Phase::Scared)||(t.outgoing==Phase::Scared&&t.phase==Phase::ScaredIdle)||
        (t.outgoing==Phase::ScaredIdle&&t.phase==Phase::ScaredGrow)||(t.outgoing==Phase::ScaredGrow&&t.phase==Phase::Idle)))expected=.25f;
    return expected>0&&t.fadeDuration==expected;
}
bool TryInitializeSourceAttackTimeline41(SourcePlantAttack41State& s)
{
    if(!SourcePlantAttack41StateValid(s)||!Mutable(s.policy)||s.timeline.ready)return false;
    auto next=s;next.timeline.ready=true;s=std::move(next);return true;
}
bool TrySetSourceAttackTimelineInputs41(SourcePlantAttack41State& s,bool shoot,bool nearZombie)
{
    if(!SourcePlantAttack41StateValid(s)||!s.timeline.ready)return false;
    s.timeline.shootQueued=s.timeline.shootQueued||shoot;s.timeline.nearZombie=nearZombie;return true;
}
bool TryStepSourceAttackTimeline41(SourcePlantAttack41State& s,float speed,float dt,float& advanced,bool& event)
{
    if(!SourcePlantAttack41StateValid(s)||!s.timeline.ready||!std::isfinite(speed)||speed<=0||!std::isfinite(dt)||dt<0||dt>1)return false;
    if(dt==0){advanced=0;event=false;return true;}
    auto next=s;auto& t=next.timeline;
    // At most shoot->idle->next entry, or one fear edge; no arbitrary controller loop.
    for(unsigned i=0;i<3&&Immediate(next);++i){}
    const auto* state=State(t.phase);float take=dt;
    enum Boundary {None,Marker,Exit,Fade} boundary=None;float threshold=0;
    const float rate=Rate(next,t.phase,speed);
    const auto limit=[&](float seconds,Boundary which,float clip){if(seconds>=0&&seconds<=take){take=seconds;boundary=which;threshold=clip;}};
    if(t.phase==Phase::Shoot&&!t.shotConsumed)limit((.3f-t.seconds)/rate,Marker,.3f);
    if(!t.blending)
    {
        if(t.phase==Phase::Shoot)limit((.5f-t.seconds)/rate,Exit,.5f);
        if(t.phase==Phase::Scared)limit((.75f-t.seconds)/rate,Exit,.75f);
        if(t.phase==Phase::ScaredGrow){const float edge=.75f*state->duration;limit((edge-t.seconds)/rate,Exit,edge);}
    }
    if(t.blending)limit(t.fadeDuration-t.fadeElapsed,Fade,0);
    FusionSourceGraph313Cursor cursor;
    if(!AdvanceFusionSourceGraph313(*state,{t.loops,t.seconds},rate,take,cursor))return false;
    t.loops=cursor.loop;t.seconds=cursor.seconds;
    if(boundary==Marker||boundary==Exit)t.seconds=threshold; // Exact known serialized boundary.
    if(t.blending)
    {
        FusionSourceGraph313Cursor outgoing;
        if(!AdvanceFusionSourceGraph313(*State(t.outgoing),{t.outgoingLoops,t.outgoingSeconds},Rate(next,t.outgoing,speed),take,outgoing))return false;
        t.outgoingLoops=outgoing.loop;t.outgoingSeconds=outgoing.seconds;t.fadeElapsed=t.fadeElapsed+take;
        if(boundary==Fade||t.fadeElapsed>=t.fadeDuration)ClearFade(t);
    }
    // A simultaneous fade boundary must not swallow the source event.
    const bool due=t.phase==Phase::Shoot&&!t.shotConsumed&&t.seconds>=.3f;
    if(due)t.shotConsumed=true;
    if(!SourcePlantAttack41StateValid(next))return false;
    s=std::move(next);advanced=take;event=due;return true;
}
bool TryProjectSourceAttackTimeline41(SourcePlantAttack41State& s,float speed,float dt,bool& waiting)
{
    if(!SourcePlantAttack41StateValid(s)||!s.timeline.ready||!std::isfinite(speed)||speed<=0||
       !std::isfinite(dt)||dt<0||dt>1)return false;
    if(waiting)return s.timeline.phase==Phase::Shoot&&s.timeline.shotConsumed&&s.timeline.seconds==.3f;
    if(dt==0)return true;
    auto next=s;float remaining=dt;bool barrier=false;
    for(unsigned n=0;remaining>0&&n<256;++n)
    {
        float used=0;bool event=false;
        if(!TryStepSourceAttackTimeline41(next,speed,remaining,used,event)||used<0||used>remaining)return false;
        remaining=remaining-used;
        if(event){barrier=true;break;}
        if(used==0)return false;
    }
    if(remaining>0&&!barrier)return false;
    s=std::move(next);waiting=barrier;return true;
}
bool TryGetSourceAttackTimelinePose41(const SourcePlantAttack41State& s,float speed,SourceAttackTimelinePose41& out)
{
    if(!SourcePlantAttack41StateValid(s)||!s.timeline.ready||!std::isfinite(speed)||speed<=0)return false;
    const auto& t=s.timeline;SourceAttackTimelinePose41 pose;
    const auto seconds=[&](Phase p,float phase){return p==Phase::Shoot&&s.policy!=SourcePlantAttack41Policy::DamageOnly?phase:phase/speed;};
    pose.state=State(t.phase)->name;pose.seconds=seconds(t.phase,t.seconds);
    if(t.blending){pose.outgoing=State(t.outgoing)->name;pose.outgoingSeconds=seconds(t.outgoing,t.outgoingSeconds);pose.incomingWeight=t.fadeElapsed/t.fadeDuration;}
    if(!std::isfinite(pose.seconds)||!std::isfinite(pose.outgoingSeconds))return false;out=pose;return true;
}
}
