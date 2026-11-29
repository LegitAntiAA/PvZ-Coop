#include "FusionCampaign41Adapter.h"

namespace LawnFusion
{
FusionAdventureScheduler273Result InitializeFusionCampaign41Scheduler(
    FusionAdventureScheduler273State& state,bool host,FusionCampaign41Key key,int cycle,int sourceDifficulty,
    int coop,const FusionCampaign41Settings& settings,std::span<const std::vector<uint16_t>> waves,
    void* user,bool (*ready)(void*,uint16_t))
{
    const auto* descriptor=FindFusionCampaign41(key);int count=0;
    if(!descriptor||!TryGetFusionCampaign41Waves(key,cycle,coop,count)||waves.size()!=size_t(count))
        return FusionAdventureScheduler273Result::Invalid;
    return InitializeFusionAdventurePrepared41(state,host,key.mode,key.level,cycle,sourceDifficulty,
        descriptor->rows,coop,waves,settings.firstWave,settings.waveInterval,4.2f,1.8f,5,user,ready);
}
bool StepFusionCampaign41Conveyor(FusionCampaign41Key key,const FusionCampaign41Settings& settings,
    FusionConveyor305State& state,std::span<const FusionPlantId> queued,float seconds,bool paused,
    const FusionConveyor305RandomIndex& random,FusionConveyor305Step& result)
{
    const auto* descriptor=FindFusionCampaign41(key);
    if(!descriptor||!FusionCampaign41HasTag(settings,FusionCampaign41Field::isConvey))return false;
    const FusionConveyor305Profile profile{0,settings.conveyorInterval,descriptor->conveyor};
    return StepFusionConveyor305(profile,state,queued,seconds,paused,random,result);
}
}
