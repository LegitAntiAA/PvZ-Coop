#pragma once
#include <cstdint>
#include <span>
#include <string>

namespace LawnFusion
{
// Source mode is part of identity. Old mode0 progress is never reinterpreted.
struct FusionCampaign41Key
{
    uint8_t mode=0;
    uint16_t level=0;
    bool operator==(const FusionCampaign41Key&) const=default;
};
enum class FusionCampaign41Field : uint8_t
{
    CardBank,FirstWave,AdventureBuff,Money,SeedCount,SeedRainPool,Sun,WaveInterval,
    ZombieCount,ZombieDamage,ZombieHealth,ZombieSpeed,
    bungiBattle,disableInInterlude,disableSelectCard,disableSummonZombie,isColumn,
    isConvey,isHammerZombie,isIndestructible,isLoonGame,isSeedRain,lessMoney,
    lessSun,plantingZombie,smallZombie,snowBoss,ConveyorInterval,RedLineColumn
};
enum class FusionCampaign41Operation : uint8_t { Assign,Add,Half };
struct FusionCampaign41SetupOp
{
    FusionCampaign41Field field;
    FusionCampaign41Operation operation;
    float value;
};
struct FusionCampaign41Descriptor
{
    FusionCampaign41Key key;
    uint8_t scene,rows,columns;
    uint16_t firstCycleWaves,basePlant;
    std::span<const uint16_t> roster,conveyor;
    std::span<const FusionCampaign41SetupOp> setup;
    bool registeredLevelData;
};
std::span<const FusionCampaign41Descriptor> FusionCampaign41Descriptors();
const FusionCampaign41Descriptor* FindFusionCampaign41(FusionCampaign41Key);

// A typed projection of SetupBoard, applied over the existing global scene
// setup. These are source fields, never offsets into the native Board.
struct FusionCampaign41Settings
{
    int sun=500,money=3000,seedCount=-1,adventureBuff=-1;
    float conveyorInterval=6,firstWave=15,waveInterval=30;
    float zombieHealth=1,zombieDamage=1,zombieSpeed=1,zombieCount=1;
    bool cardBank=true,seedRainPool=false;
    int redLineColumn=5;bool redLineVisible=false; // Actual BoardConfig.ctor98BF10; SetRedLine creates visibility.
    uint32_t tags=0;
};
uint32_t FusionCampaign41TagBit(FusionCampaign41Field);
bool FusionCampaign41HasTag(const FusionCampaign41Settings&,FusionCampaign41Field);
// Transactional, including invalid enum/nonfinite/overflow input.
bool FusionCampaign41InitialSettings(FusionCampaign41Key,FusionCampaign41Settings&);
// Existing source actor rules for ordinary native story and Star strategy
// boards. Mode8 has a separate registered-LevelData/weather contract.
constexpr bool FusionCampaign41OrdinaryActorMode(uint8_t mode){return mode==0||mode==8||mode==10;}
bool ApplyFusionCampaign41Setup(const FusionCampaign41Descriptor&,
    const FusionCampaign41Settings& before,FusionCampaign41Settings& after);
bool TryGetFusionCampaign41Waves(FusionCampaign41Key,int cycle,int coopDifficulty,int&);
// InitZombie877650 count setup and per-wave arithmetic, before source helper
// insertions, filters and kind replacements. Not a complete wave generator.
bool TryGetFusionCampaign41WaveBudget(const FusionCampaign41Settings&,int sourceDifficulty,
    int wave,bool huge,int coopDifficulty,int&);
struct FusionCampaign41Readiness
{
    void* user=nullptr;
    bool (*zombie)(void*,uint16_t)=nullptr;
    bool (*plant)(void*,uint16_t)=nullptr;
    bool (*tag)(void*,FusionCampaign41Field)=nullptr;
};
// Descriptor dependencies only, plus the common tenth-wave Flag1. A source
// planner must still preflight all actual transformed/forced wave kinds before
// adoption. This does not certify callback/lifecycle or complete wave closure.
bool PreflightFusionCampaign41(const FusionCampaign41Descriptor&,const FusionCampaign41Settings&,
    const FusionCampaign41Readiness&,std::string& error);
}
