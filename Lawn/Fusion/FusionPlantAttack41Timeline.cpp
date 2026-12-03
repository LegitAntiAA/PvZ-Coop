#include "FusionPlantAttack41Timeline.h"
#include "FusionSourceGraph313.h"
#include "FusionSourcePumpkinAttack41Rules.h"
#include "FusionSourcePeaPumpkin41Rules.h"
#include "FusionSourceSquashDrone41Rules.h"
#include "FusionSourceShooter33Rules.h"
#include "FusionSourceGatling41Rules.h"
#include "FusionSourcePlantGraph41.h"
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
        {"scaredgrow","scaredgrow",1.0166667f,1,false,1,false,nullptr,0,nullptr,0,-1},
        {"idle","idle",2.f,1,true,1,false,nullptr,0,nullptr,0,-1},
        {"shoot","shoot",.5f,1,false,1,false,nullptr,0,nullptr,0,-1}};
    return unsigned(p)<7?&states[unsigned(p)]:nullptr;
}
// Native per-kind validation binds ready DamageOnly timelines to actual1448
// (phases0..4) or1478 (phases5/6). Other actors remain fresh-neutral.
bool Scaredy(SourcePlantAttack41Policy p){return p==SourcePlantAttack41Policy::PeaScaredy1425||p==SourcePlantAttack41Policy::DamageOnly;}
bool Cattail(Phase p){return p==Phase::CattailIdle||p==Phase::CattailShoot;}
bool Shooting(Phase p){return p==Phase::Shoot||p==Phase::CattailShoot;}
float ShotMarker(Phase p){return p==Phase::CattailShoot?.33333334f:.3f;}
bool PhaseAllowed(SourcePlantAttack41Policy p,Phase q){return State(q)&&(Cattail(q)?p==SourcePlantAttack41Policy::DamageOnly:(Scaredy(p)||q==Phase::Idle||q==Phase::Shoot));}
float ShootFade(SourcePlantAttack41Policy p){return p==SourcePlantAttack41Policy::DamageOnly?.25f:p==SourcePlantAttack41Policy::PeaScaredy1425?.05f:.1f;}
float Rate(const SourcePlantAttack41State& s,Phase p,float speed){return p==Phase::Shoot&&s.policy!=SourcePlantAttack41Policy::DamageOnly?(s.shootSpeedWritten?s.shootSpeed:1.f):speed;}
void ClearFade(SourceAttackTimeline41& t)
{t.blending=false;t.outgoing=Phase::Idle;t.outgoingLoops=0;t.outgoingSeconds=t.fadeElapsed=t.fadeDuration=0;}
void Enter(SourceAttackTimeline41& t,Phase p,float fade)
{
    if(fade>0){t.blending=true;t.outgoing=t.phase;t.outgoingLoops=t.loops;t.outgoingSeconds=t.seconds;t.fadeElapsed=0;t.fadeDuration=fade;}
    else ClearFade(t);
    t.phase=p;t.loops=0;t.seconds=0;t.shotConsumed=false;
    if(Shooting(p))t.shootQueued=false;
}
bool Immediate(SourcePlantAttack41State& s)
{
    auto& t=s.timeline;if(t.blending)return false; // Actual InterruptionSource=0.
    switch(t.phase)
    {
    case Phase::CattailIdle:if(t.shootQueued){Enter(t,Phase::CattailShoot,.25f);return true;}break;
    case Phase::CattailShoot:if(t.seconds>=.375f){Enter(t,Phase::CattailIdle,.25f);return true;}break;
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
    if(SourcePlantGraph41TimelineStructural(p,t))return true;
    if(SourceGatling41TimelineStructural(p,t))return true;
    if(p==SourcePlantAttack41Policy::Shooter&&t.ready)return SourceShooter33TimelineStructural41(p,t);
    if(p==SourcePlantAttack41Policy::Thrower&&t.ready){
        // Structural bounds only. Exact8 kind/duration/marker/fade domains are
        // bound by the native outer validator to FusionSourceThrower41Rules.
        const auto phase=unsigned(t.phase),outgoing=unsigned(t.outgoing);
        if(phase<7||phase>10||!std::isfinite(t.seconds)||t.seconds<0||t.seconds>2||t.nearZombie||
           (phase!=7&&t.loops)||!std::isfinite(t.outgoingSeconds)||!std::isfinite(t.fadeElapsed)||!std::isfinite(t.fadeDuration))return false;
        if(!t.blending)return outgoing==0&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration;
        return outgoing>=7&&outgoing<=10&&(outgoing==7||!t.outgoingLoops)&&t.outgoingSeconds>=0&&t.outgoingSeconds<=2&&
            t.fadeElapsed>=0&&t.fadeElapsed<t.fadeDuration&&t.fadeDuration>0&&t.fadeDuration<=.25f;
    }
    if(t.shoot2Queued)return false;
    if(t.ready&&SourcePeaPumpkinPhase41(t.phase))return SourcePeaPumpkinTimeline41Structural(p,t);
    if(t.ready&&SourceSquashDrone41Phase(t.phase))return SourceSquashDrone41TimelineValid(p,t);
    if(t.ready&&SourcePumpkinPhase41(t.phase))return SourcePumpkinTimeline41Structural(p,t);
    if(!t.ready)return t.phase==Phase::Idle&&!t.loops&&t.seconds==0&&!t.shootQueued&&!t.nearZombie&&!t.shotConsumed&&
        !t.blending&&t.outgoing==Phase::Idle&&!t.outgoingLoops&&t.outgoingSeconds==0&&t.fadeElapsed==0&&t.fadeDuration==0;
    if(!Mutable(p)||!PhaseAllowed(p,t.phase)||!FusionSourceGraph313CursorValid(*State(t.phase),{t.loops,t.seconds})||
       (!Shooting(t.phase)&&t.shotConsumed)||(Shooting(t.phase)&&((t.seconds>=ShotMarker(t.phase))!=t.shotConsumed)))return false;
    if(Cattail(t.phase)&&t.nearZombie)return false;
    if(!t.blending)return t.outgoing==Phase::Idle&&!t.outgoingLoops&&t.outgoingSeconds==0&&t.fadeElapsed==0&&t.fadeDuration==0;
    if(!PhaseAllowed(p,t.outgoing)||!FusionSourceGraph313CursorValid(*State(t.outgoing),{t.outgoingLoops,t.outgoingSeconds})||
       !std::isfinite(t.fadeElapsed)||t.fadeElapsed<0||t.fadeElapsed>=t.fadeDuration)return false;
    if(Cattail(t.phase)!=Cattail(t.outgoing))return false;
    float expected=0;
    if((t.outgoing==Phase::CattailIdle&&t.phase==Phase::CattailShoot)||(t.outgoing==Phase::CattailShoot&&t.phase==Phase::CattailIdle))expected=.25f;
    if(t.outgoing==Phase::Idle&&t.phase==Phase::Shoot)expected=ShootFade(p);
    if(Scaredy(p)&&
       ((t.outgoing==Phase::Idle&&t.phase==Phase::Scared)||(t.outgoing==Phase::Scared&&t.phase==Phase::ScaredIdle)||
        (t.outgoing==Phase::ScaredIdle&&t.phase==Phase::ScaredGrow)||(t.outgoing==Phase::ScaredGrow&&t.phase==Phase::Idle)))expected=.25f;
    return expected>0&&t.fadeDuration==expected;
}
bool TryInitializeSourceAttackTimeline41(SourcePlantAttack41State& s,Phase initial)
{
    if(!SourcePlantAttack41StateValid(s)||!Mutable(s.policy)||s.timeline.ready||
       (initial!=Phase::Idle&&(initial!=Phase::CattailIdle||s.policy!=SourcePlantAttack41Policy::DamageOnly)))return false;
    auto next=s;next.timeline.ready=true;next.timeline.phase=initial;s=std::move(next);return true;
}
bool TrySetSourceAttackTimelineInputs41(SourcePlantAttack41State& s,bool shoot,bool nearZombie)
{
    if(!SourcePlantAttack41StateValid(s)||!s.timeline.ready||(Cattail(s.timeline.phase)&&nearZombie))return false;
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
    if(Shooting(t.phase)&&!t.shotConsumed){const float mark=ShotMarker(t.phase);limit((mark-t.seconds)/rate,Marker,mark);}
    if(!t.blending)
    {
        if(t.phase==Phase::Shoot)limit((.5f-t.seconds)/rate,Exit,.5f);
        if(t.phase==Phase::CattailShoot)limit((.375f-t.seconds)/rate,Exit,.375f);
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
    const bool due=Shooting(t.phase)&&!t.shotConsumed&&t.seconds>=ShotMarker(t.phase);
    if(due)t.shotConsumed=true;
    if(!SourcePlantAttack41StateValid(next))return false;
    s=std::move(next);advanced=take;event=due;return true;
}
bool TryProjectSourceAttackTimeline41(SourcePlantAttack41State& s,float speed,float dt,bool& waiting)
{
    if(!SourcePlantAttack41StateValid(s)||!s.timeline.ready||!std::isfinite(speed)||speed<=0||
       !std::isfinite(dt)||dt<0||dt>1)return false;
    if(waiting)return Shooting(s.timeline.phase)&&s.timeline.shotConsumed&&s.timeline.seconds==ShotMarker(s.timeline.phase);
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
    const auto*current=State(t.phase);if(!current)return false;
    pose.state=current->name;pose.seconds=seconds(t.phase,t.seconds);
    if(t.blending){const auto*previous=State(t.outgoing);if(!previous)return false;pose.outgoing=previous->name;pose.outgoingSeconds=seconds(t.outgoing,t.outgoingSeconds);pose.incomingWeight=t.fadeElapsed/t.fadeDuration;}
    if(!std::isfinite(pose.seconds)||!std::isfinite(pose.outgoingSeconds))return false;out=pose;return true;
}
}
