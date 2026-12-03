#pragma once
#include <cstdint>
#include <vector>
#include <utility>
namespace LawnFusion
{
// HOST AI only. Context key is LOCAL full generation; context owns epoch.
// No fields belong in FNS, animation sampling, or client simulation.
struct NativeEternal41Contact
{
 uint32_t uid=0,token=0;uint16_t net=0,kind=0;int64_t collider=0;bool zombie=false;
 bool operator==(const NativeEternal41Contact&)const=default;
};
struct NativeLegionExplosionJob41 {uint32_t id=0;int column=0,index=-2,row=0;float seconds=0;};
struct NativeSwordToolJob24441 {NativeEternal41Contact target;int damage=0;bool shovel=false;float seconds=0;};
struct NativeNextZombie343State
{
    bool remainingStarted6_41=false,remainingDeath6_41=false;int32_t chomperBites13541=0,jacksonTurns26141=0;int impKingDieFrame23441=-1;
    bool insteadMachineNutStarted41=false,ultimateHorseStarted41=false,ultimateHorseBaseDie41=false,ultimateHorseShootable22941=false;
    float ultimateHorseRun22941=0;
    bool horseBossJumping23141=false,horseBossMoving23141=false;uint8_t horseBossSkill23141=0;int horseBossRest23141=3;
    std::vector<std::pair<int,int>>horseBossTargets23141;
    float horseBossStartX23141=0,horseBossStartY23141=0,horseBossMoveElapsed23141=0;
    float horseBossMoveX23141=0,horseBossMoveY23141=0,horseBossTargetX23141=0,horseBossTargetY23141=0;
    bool swordInvulnerable24441=false,swordDied24441=false;
    std::vector<NativeSwordToolJob24441>swordTools24441;std::vector<uint16_t>swordShovelled24441;
    std::vector<NativeEternal41Contact>swordEnter24441;std::vector<std::pair<int,float>>swordExplosions24441;
    float snowBossTimer22841=30; // Actual private bossTimer2BC, host only.
    int32_t snowAttribute22841=100;std::vector<float>snowVolleys22841;
    bool fleetStarted41=false,legionSuppressStart41=false,legionRetired41=false,legionBodyRemoved41=false;
    NativeEternal41Contact legionPair41{},legionNext41{}; // Actual nullable Legion references, full generations.
    int32_t legionRevives41=0,sniperShots24641=0;
    int legionStartColumn41=0,legionEndColumn41=0,sniperRow24641=-1;
    uint32_t legionExplosionNext41=0;std::vector<NativeLegionExplosionJob41>legionExplosions41;
    float voodooSeconds24741=10;
    bool sniperShooting24641=false,voodooExpired24741=false;
    float dolphinModeSeconds24941=10;int32_t dolphinShots24941=0;bool dolphinJumping24941=false; // Actual HOST clocks.
    bool boatSubStarted41=false,impStarted41=false; // HOST ONLY actual deferred Start, keyed by full local generation.
    bool gargStarted41=false,goldGrowing241_41=false; // HOST ONLY actual Start / stopped Bigger coroutine.
    std::vector<NativeEternal41Contact>goldChildren241_41; // Actual List<Zombie>, full generations; not an alive scan.
    float goldCheckSeconds241_41=0;int goldCheckSteps241_41=0,goldAttributeCount241_41=0;
    bool machineStarted41=false,machineListening41=false; // HOST ONLY actual Start and Event20 registration.
    float machineArmor12_41=0,machineBreakSeconds41=0; // HOST ONLY prior key12 and UniTask elapsed seconds.
    int machineArmorResetFrame41=-1,machineBreakFrame41=-1;uint8_t machineBreakPhase41=0;
    int32_t machineShots99_41=0; // HOST ONLY actual unchecked attributeCount.
    bool horseSummoned41=false; // HOST ONLY actual SuperHorse.summoned one-shot (bodyHP<max/2).
    uint32_t horseCaptain69=0,horseCaptainToken69=0;uint16_t horseCaptainNet69=0; // HOST ONLY actual nullable SuperHorse object generation.
    uint32_t portalBalloonChild250=0,portalBalloonChildToken250=0;uint16_t portalBalloonChildNet250=0;
    bool portalBalloonStarted250=false,portalBalloonFake250=false; // HOST ONLY actual Start/fake/fakeTarget; fake implies source isSplited+revived.
    int32_t portalDoorShots52=0; // HOST ONLY actual unchecked shootCount, may pass4 while frozen.
    int64_t dummySecond54=0;int dummyTakeTimes54=0;float dummyLastTake54=0,dummyUpdate54=0,dummyCurrentDps54=0;
    std::vector<float>dummyQueue54; // HOST ONLY actual chronological Queue<float>, max10.
    std::vector<NativeEternal41Contact> eternalQueue41; // HOST ONLY actual332 Queue<Plant> generations, max4.
    float eternalStartX41=0,eternalStartY41=0,eternalTargetX41=0,eternalTargetY41=0,eternalTimer41=0;
    int eternalRemaining41=0,eternalMoveTick41=-1;bool eternalBetween41=false,eternalAlternate41=true;
    std::vector<NativeEternal41Contact> eternalContacts41; // HOST ONLY actual component Enter/Exit generations.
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
