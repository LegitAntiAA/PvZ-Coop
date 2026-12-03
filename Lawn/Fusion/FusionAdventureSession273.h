#pragma once
#include "FusionAdventureProgress273.h"
#include "FusionSourceIndestructible45Rules.h"
#include "FusionSourceHammer19Rules.h"
#include "FusionSourceNpcCards22Rules.h"
#include <cstdint>

namespace LawnNet { class NetBuffer; }
namespace LawnFusion
{
// Replicated view of the one native Board. Wave plans, RNG and health caches
// belong to the host scheduler and are never reconstructed by a client.
struct FusionAdventureSession273
{
    bool enabled=false;
    uint8_t sourceDifficulty=2;
    uint8_t coopDifficulty=1; // Frozen host choice, independent of source tutorial tiers.
    FusionAdventureProfile273 profile;
    FusionAdventureRun273 run;
    uint16_t wave=0,maximumWaves=0;
    float countdown=0,hugeElapsed=0;
    bool hugeWarning=false,schedulerFailed=false;
    uint8_t sourceMode41=0; // Actual source0/8/10 key; mode0 native/classic progress is not reused.
    SourceStarMission41View sourceStarMission41;
    uint8_t sourceHammerEffect19_41=0;
    SourceNpcCards22View41 sourceNpcCards22_41;
    uint8_t sourceIndestructible45Phase41=0;
};
bool FusionAdventureSessionValid273(const FusionAdventureSession273&);
bool EncodeFusionAdventureSession273(const FusionAdventureSession273&,LawnNet::NetBuffer&);
// Transactional: failed input changes neither the cursor nor the destination.
bool DecodeFusionAdventureSession273(LawnNet::NetBuffer&,FusionAdventureSession273&);
}
