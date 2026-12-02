#pragma once
#include "FusionPlantAttack41Rules.h"
namespace LawnFusion
{
bool SourceAttackTimeline41Valid(SourcePlantAttack41Policy,const SourceAttackTimeline41&);
bool TryInitializeSourceAttackTimeline41(SourcePlantAttack41State&,SourceAttackPhase41 initial=SourceAttackPhase41::Idle);
bool TrySetSourceAttackTimelineInputs41(SourcePlantAttack41State&,bool shootTrigger,bool nearZombie);
// Advances only to the first event/transition/fade boundary. Caller commits this
// state BEFORE its real synchronous AnimShoot callback, then re-reads parameters.
// delta0 freezes even pending zero-time transitions. False leaves all outputs intact.
bool TryStepSourceAttackTimeline41(SourcePlantAttack41State&,float speedParameter,float sourceDelta,
    float& advanced,bool& animShoot);
struct SourceAttackTimelinePose41
{
    const char* state=nullptr;float seconds=0;
    const char* outgoing=nullptr;float outgoingSeconds=0,incomingWeight=1;
};
// ShootSpeed states sample the integrated phase with ShootSpeed=1; Speed states
// divide only the supplied sampling time by Speed. No animation clock is owned here.
// Client presentation only: advances a COPY using canonical tick delta, without
// source callbacks/ledger/timer changes. Stops at the next real AnimShoot marker;
// only a newly adopted authoritative snapshot may release that barrier.
bool TryProjectSourceAttackTimeline41(SourcePlantAttack41State&,float speedParameter,
    float sourceDelta,bool& waitingForSourceEvent);
bool TryGetSourceAttackTimelinePose41(const SourcePlantAttack41State&,float speedParameter,SourceAttackTimelinePose41&);
}
