#pragma once
#include <cstdint>
#include <vector>
namespace LawnFusion
{
// HOST AI only. Context key is LOCAL full generation; context owns epoch.
// No fields belong in FNS, animation sampling, or client simulation.
struct NativeNextZombie343State
{
    float projectileHeldVx60=0,projectileHeldVy60=0;int projectileTick60=-1;
    float submarineVelocityX41=0;
    uint32_t jacksonChildren41[8]{};bool jacksonMoonWalkFinished41=false;
    float nutMixCountdown41=0;uint32_t nutDamageCount41=0;
    bool jackboxRevived41=false;uint8_t jackboxLives41=3;
    uint16_t lostBreakTicks41=0;uint8_t lostBreakPhase41=0;
    float attributeCountdown=0;
    float endoflameBud41=15,endoflameBloom41=30,endoflameMorph41=0;
    uint16_t endoflameFireDelay41=0; // Actual destroy-cancelled100ms delayed damage callback.
    float paperGunSeconds41=0;uint8_t paperGunEvent41=0; //302 independent gun event, host-only gameplay clock.
    uint8_t sandDodgeCount41=3;std::vector<uint32_t> sandIgnoredPlants41; // Exact67 Physics2D.IgnoreCollision full target generations, HOST ONLY.
    uint8_t elephantBites41=0;
    bool elephantAttack241=false;
    int pickaxeRiseColumn41=2;bool pickaxeReleased41=false;std::vector<uint16_t> pickaxeCaptured41;
    float pickaxeCharge41=0;
    int pickaxeTick41=-1;
    float snowTargetX363=0,snowTargetY363=0; //49 source cached world point, host-private.
    bool snowShooting363=false;
    int attributeTick=-1;
    bool initialized=false,failed=false,deathConsumed=false;
};
}
