#pragma once
#include "../../Lawn/Fusion/FusionNativeWire.h"
#include "../../Lawn/Fusion/FusionPlantTags41.h"

namespace LawnFusion::Test
{
// Explicit test fixture capture of the native HP pair. This is called only by
// positive fixture constructors, never by validators, codecs or negative mutations.
inline void CaptureNativePlantHealthFixture41(NativePlantData& plant,int health=300,int maximum=300)
{
    if(FusionUsesSource41Plant(plant.kind))
    {plant.sourceSnapshotHealth41=health;plant.sourceSnapshotMaximum41=maximum;}
}
// Finite positive fixture birth only. Call before negative mutations; never a
// repair operation for received DTOs. Unknown kinds and already bound state fail.
inline bool TryInitializeNativePlantFixture41(NativePlantData& plant)
{
    switch(plant.kind){case 4:case 5:case 6:case 7:case 1004:case 926:case 1104:break;default:return false;}
    if(!FusionUsesSource41Plant(plant.kind)||plant.sourceAttack41.policy!=SourcePlantAttack41Policy::Unbound||
       plant.sourceTagsReady41||plant.sourceDamage41.ready||plant.sourceAttribute41.ready)return false;
    const auto* definition=FusionFindPlant(plant.kind);if(!definition||!definition->hasStats)return false;
    auto fresh=plant;const bool shooter=plant.kind==1004||plant.kind==926;
    if(!TryInitializeSourcePlantAttack41(shooter?SourcePlantAttack41Policy::Shooter:SourcePlantAttack41Policy::DamageOnly,
        definition->damage,shooter?definition->attackIntervalSeconds:0,shooter?definition->attackIntervalSeconds*.5f:0,fresh.sourceAttack41))return false;
    if(!Source41Generated::TryGetPlantTags41(plant.kind,fresh.sourceTags41))return false;
    fresh.sourceTagsReady41=true;fresh.sourceDamage41.ready=true;
    if(shooter){fresh.sourceAttack41.timeline.ready=true;fresh.sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;fresh.shootSeconds=-1;}
    if(plant.kind==4)fresh.sourceAttribute41={true,15,-1,0,false,0};
    if(plant.kind==5){fresh.sourceAttribute41.ready=true;fresh.sourceChomperDerived41.digestInterval=30;}
    if(plant.kind==926)fresh.sourceAttribute41.ready=true;
    CaptureNativePlantHealthFixture41(fresh,definition->maxHealth,definition->maxHealth);
    if(!NativePlantSourceAttack41Valid(fresh)||!NativePlantSourceAttribute41Valid(fresh))return false;
    plant=std::move(fresh);return true;
}

}

// Keep the FAILED assertion and stop only dependent fixture operations. A failed
// positive encode/decode must not turn a unit failure into unchecked array access.
#define FUSION_REQUIRE_NATIVE_FIXTURE(check, expression, ...) \
    do { const bool fixtureReady742=!!(expression); check(fixtureReady742); \
         if(!fixtureReady742)return __VA_ARGS__; } while(false)
