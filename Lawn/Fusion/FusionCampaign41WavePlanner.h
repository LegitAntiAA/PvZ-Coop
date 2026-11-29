#pragma once
#include "FusionCampaign41Registry.h"
#include "FusionAdventureScheduler273.h"
#include <string>
#include <vector>
namespace LawnFusion
{
struct FusionCampaign41WaveInput
{
    FusionCampaign41Key key;
    int cycle=1,sourceDifficulty=2,coopDifficulty=1;
    FusionCampaign41Settings settings;
    // Actual source BoardTag values supplied by the native campaign adapter.
    bool towerDefence=false,midMap=false,bigMap=false,isEndless=false;
    bool waveLeaders=false,travel=false,ultimateEndless=false,ultimateSuperRandom=false,treasure=false,superRandom=false;
    bool shooting=false,single=false,wheatProtection=false,fruitNinja2=false,rogueShooting=false,playerShooting=false,rogueLevel=false;
    bool buff1006=false,buff1007=false,levelDataOverrides=false;
};
struct FusionCampaign41WavePlan
{
    FusionCampaign41Key key;
    int maximumWaves=0;
    std::vector<std::vector<uint16_t>> waves;
};
enum class FusionCampaign41WaveResult {Okay,Invalid,NotReady,UnsupportedContext,RandomFailed};
// Same exact transformed/forced pool as the planner, before any host RNG.
// Transactional dependency output, independent of current actor admission.
FusionCampaign41WaveResult CollectFusionCampaign41WaveDependencies(const FusionCampaign41WaveInput&,
    std::vector<uint16_t>&,std::string& error);
// InitZombie877650/869FD0/879490. No actors, clocks, profile edits or hidden
// client RNG. Every possible factory dependency is checked before host RNG.
FusionCampaign41WaveResult BuildFusionCampaign41Waves(const FusionCampaign41WaveInput&,
    const FusionAdventureScheduler273Random&,void* readinessUser,bool (*ready)(void*,uint16_t),
    FusionCampaign41WavePlan&,std::string& error);
}
