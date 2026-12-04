#pragma once
#include "../../Lawn/Fusion/FusionNativeWire.h"

namespace LawnFusion::Test
{
// Explicit test fixture capture of the native HP pair. This is called only by
// positive fixture constructors, never by validators, codecs or negative mutations.
inline void CaptureNativePlantHealthFixture41(NativePlantData& plant,int health=300,int maximum=300)
{
    if(FusionUsesSource41Plant(plant.kind))
    {plant.sourceSnapshotHealth41=health;plant.sourceSnapshotMaximum41=maximum;}
}
}

// Keep the FAILED assertion and stop only dependent fixture operations. A failed
// positive encode/decode must not turn a unit failure into unchecked array access.
#define FUSION_REQUIRE_NATIVE_FIXTURE(check, expression, ...) \
    do { const bool fixtureReady742=!!(expression); check(fixtureReady742); \
         if(!fixtureReady742)return __VA_ARGS__; } while(false)
