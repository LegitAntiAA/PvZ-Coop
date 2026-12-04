#include "FusionCampaign272Rules.h"
#include "FusionCampaign342Rules.h"
#include "FusionZombieRules.h"
#include "../Net/NetGameplayPolicy.h"
#include <algorithm>

namespace LawnFusion
{
namespace
{
#include "generated/FusionSourceLevels272.inc"
#include "generated/FusionCampaignMainNpc41.inc"
}

const FusionSourceAdventure272* FindFusionSourceAdventure272(int level)
{return level>=1&&level<=45?&adventure272[level-1]:nullptr;}
bool NativeSourceAdventureLevelReady280(int level,uint32_t cycle,std::string* error)
{return NativeSourceAdventureLevelReady342(level,cycle,error);}

const FusionSourceChallenge272* FindFusionSourceChallenge272(int level)
{return level>=1&&level<=122?&challenges272[level-1]:nullptr;}
std::span<const FusionSourceZombieWeight272> FusionSourceZombieWeights272()
{return zombieWeights272;}

bool TryGetFusionSourceAdventureWaves272(int level,int cycle,int& waves)
{
    const auto* config=FindFusionSourceAdventure272(level);
    if(!config||cycle<1)return false;
    waves=config->firstCycleWaves+(cycle>1?10:0);return true;
}
bool TryGetFusionCoopAdventureWaves272(int level,int cycle,int difficulty,int& waves)
{
 int base=0;if(difficulty<1||difficulty>10||!TryGetFusionSourceAdventureWaves272(level,cycle,base))return false;
 waves=LawnNet::DifficultyWaveCount(base,difficulty,LawnNet::kGameplayMaximumWaves);return true;
}
bool BuildFusionCoopAdventureRoster272(int level,int difficulty,std::vector<uint16_t>& roster)
{
 const auto* source=FindFusionSourceAdventure272(level);if(!source||difficulty<1||difficulty>10)return false;
 // Both additive stages below belong only to raised co-op difficulty. Baseline
 // and authored conveyors must not acquire extra actors or readiness dependencies.
 if(difficulty==1||source->conveyor)
 {
  roster.assign(source->allowedZombieKinds.begin(),source->allowedZombieKinds.end());return true;
 }
 std::vector<uint16_t> next;
 const auto main=[](uint16_t k){
  for(const auto& r:campaignMainNpc41)if(r.kind==k)return true;return false;
 };
 for(auto k:source->allowedZombieKinds)if(main(k))next.push_back(k);
 if(difficulty>1&&!source->conveyor)
 {
  // Classic unlocks introductions through difficulty*5. Fusion omits each
  // native tenth (boss) slot, so project that same frontier into source IDs.
  const int frontier=difficulty*5-difficulty/2;
  for(const auto& weight:zombieWeights272)
  {
   const auto kind=weight.kind;if(!main(kind))continue;
   if(std::find(next.begin(),next.end(),kind)!=next.end())continue;
   if((kind==14||kind==27||kind==200||kind==214)&&source->rows!=6)continue;
   // Keep Classic's unavailable-air-counter and night vehicle restrictions.
   if(kind==25||kind==26||kind==29||kind==205||kind==206)continue;
   if((source->scene==1||source->scene==3)&&(kind==16||kind==18||kind==201))continue;
   if(source->scene==4)
   {
    bool roof=false;for(int id=37;id<=45;++id)roof|=FusionSourceAdventureAllowsZombie272(id,kind);
    if(!roof)continue;
   }
   for(int id=1;id<=frontier;++id)if(FusionSourceAdventureAllowsZombie272(id,kind))
   {next.push_back(kind);break;}
  }
 }
 // Existing authored rosters/45 descriptors stay intact. This native
 // expansion admits only joined main-code actors; source costs/categories
 // still govern weighted selection and the original difficulty wave budgets.
 const int frontier=(std::max)(level,difficulty>1?difficulty*5-difficulty/2:level);
 for(const auto& candidate:campaignMainNpc41)
 {
  const auto kind=candidate.kind;if(!main(kind)||kind==1||kind==60)continue; // Flag remains forced by source;60 is the physical NPC projectile dependency.
  if(candidate.introduction>frontier||std::find(next.begin(),next.end(),kind)!=next.end())continue;
  const auto* profile=FindFusionZombieProfile(kind);if(!profile||GetNativeSourceZombieCarrier(kind)<0)continue;
  if((profile->waterOnly||kind==14||kind==17||kind==19||kind==27||kind==113||kind==200||kind==214)&&source->rows!=6)continue;
  if((source->scene==1||source->scene==3)&&(kind==16||kind==18||kind==201))continue;
  next.push_back(kind);
 }
 roster=std::move(next);return true;
}
bool TryProjectFusionSourceAdventure272(int level,FusionSourceNativeProjection272& output)
{
    const auto* config=FindFusionSourceAdventure272(level);if(!config)return false;
    output={((level-1)/9)*10+(level-1)%9+1,config->scene};return true;
}
bool TryGetFusionSourceBaseUnlock272(uint16_t kind,int& completed)
{
    if(kind<std::size(baseUnlocks272)){completed=baseUnlocks272[kind];return true;}
    const auto rule=std::find_if(std::begin(adventureSpecialUnlocks272),std::end(adventureSpecialUnlocks272),
        [=](const auto& entry){return entry.kind==kind;});
    if(rule==std::end(adventureSpecialUnlocks272))return false;
    completed=rule->completed;return true;
}
bool FusionSourceAdventureAllowsZombie272(int level,uint16_t kind)
{
    const auto* config=FindFusionSourceAdventure272(level);
    return config&&std::find(config->allowedZombieKinds.begin(),config->allowedZombieKinds.end(),kind)!=config->allowedZombieKinds.end();
}
bool TryGetFusionSourceWaveBudget272(int level,int cycle,int wave,int sourceDifficulty,int& output,int coopDifficulty)
{
    int count=0;
    if(!TryGetFusionCoopAdventureWaves272(level,cycle,coopDifficulty,count)||wave<1||wave>count||sourceDifficulty<0||sourceDifficulty>5)return false;
    constexpr int multiplier[]={1,3,5,7,10,10};
    const int budget=(std::max)(1,wave*multiplier[sourceDifficulty]/3);
    output=budget*(wave%10==0||wave==count?2:1);return true;
}
bool TryGetFusionSourceZombieWeightTotal272(int level,int& total)
{
    if(!FindFusionSourceAdventure272(level))return false;
    int sum=0;
    for(const auto& row:zombieWeights272)if(FusionSourceAdventureAllowsZombie272(level,row.kind))sum+=row.weight;
    if(sum<=0)return false;
    total=sum;return true;
}
bool TryPickFusionSourceAdventureZombie272(int level,int draw,uint16_t& kind)
{
    int total=0;if(!TryGetFusionSourceZombieWeightTotal272(level,total)||draw<1||draw>total)return false;
    int sum=0;
    for(const auto& row:zombieWeights272)
        if(FusionSourceAdventureAllowsZombie272(level,row.kind))
        {
            sum+=row.weight;
            if(draw<=sum){kind=row.kind;return true;}
        }
    return false;
}
bool TryResolveFusionSourceAdventurePick272(int remaining,uint16_t chosen,FusionSourceWavePick272& pick)
{
    if(remaining<=0)return false;
    for(const auto& row:zombieWeights272)
        if(row.kind==chosen)
        {pick={remaining<row.cost?uint16_t(0):chosen,remaining-row.cost};return true;}
    return false;
}
bool TryGetFusionSourceFinalWaveKinds272(int level,int cycle,int wave,std::span<const uint16_t>& kinds)
{
    int count=0;
    if(!TryGetFusionSourceAdventureWaves272(level,cycle,count)||wave<1||wave>count)return false;
    // All ordinary Adventure allow-lists are below212. Source separately skips
    //212 and218..224 during the guaranteed append; none occur in these tables.
    kinds=wave==count?FindFusionSourceAdventure272(level)->allowedZombieKinds:std::span<const uint16_t>{};
    return true;
}
}
