#pragma once
#include "FusionCampaign41Registry.h"
#include "FusionAdventureScheduler273.h"
#include "FusionConveyor305Rules.h"

namespace LawnFusion
{
// Source planning owns all wave identities. This binds a fully validated plan
// to the existing host scheduler; it never manufactures an old campaign plan.
FusionAdventureScheduler273Result InitializeFusionCampaign41Scheduler(
    FusionAdventureScheduler273State&,bool host,FusionCampaign41Key,int cycle,int sourceDifficulty,
    int coopDifficulty,const FusionCampaign41Settings&,std::span<const std::vector<uint16_t>>,
    void* readinessUser,bool (*ready)(void*,uint16_t));
// Profile lifetime is the caller's stack frame; pool storage belongs to the
// immutable descriptor. Existing native queue/packet ownership is unchanged.
bool StepFusionCampaign41Conveyor(FusionCampaign41Key,const FusionCampaign41Settings&,
    FusionConveyor305State&,std::span<const FusionPlantId> queued,float seconds,bool paused,
    const FusionConveyor305RandomIndex&,FusionConveyor305Step&);
}
