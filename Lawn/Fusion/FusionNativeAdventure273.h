#pragma once
#include "FusionAdventureSession273.h"
#include "FusionCampaign272Rules.h"
#include "FusionCampaign41Registry.h"
#include <string>
class Board;class Zombie;class Coin;
namespace LawnFusion {struct FusionCommand;}
namespace Sexy {class Graphics;}
namespace LawnFusion
{
// Shared source RNG capability. Preserves native board/host ownership guards;
// the integer upper bound is Unity-exclusive, including empty-range behavior.
int BoardRandomInteger(void* owner,int minimum,int maximum);
float BoardRandomReal(void* owner,float minimum,float maximum);
// One bounded readiness policy for host entry, remote entry and live scheduler.
// Public exposure and profile unlocks remain separate requirements.
bool NativeSourceCampaignLevelReady41(FusionCampaign41Key,uint32_t cycle,std::string* error=nullptr,int coopDifficulty=1);
bool HandleNativeSourceStarMissionSubmit41(Board*);
bool NativeSourceNpcCardBank22_41(const Board*);
bool HandleNativeSourceNpcCardCommand22_41(Board*,int slot,const FusionCommand&);
void DrawNativeSourceNpcCards22_41(Board*,Sexy::Graphics*);
bool HandleNativeSourceNpcCardPointer22_41(Board*,int button,int x,int y);
void DrawNativeSourceStarMission41(Board*,Sexy::Graphics*);
void RecordNativeSourceSunConsumed41(Board*,int32_t);
void AddNativeSourceStarMissionCount41(Board*,int level,int32_t value=1);
void ReportNativeSourceStarMissionDamage41(Board*,int report,int64_t damage,int sourceDamageType);
// Literal DamageReporter.Report (no TakeDamage/Pot policy or damage event).
void ReportNativeSourceDamageReporter41(Board*,int report,int64_t damage);
bool GetNativeSourceStarMissionResult41(const Board*,int level,uint8_t result);
void ApplyNativeSourceCampaignSunMultiplier41(Board*,int&);
bool NativeSourceCampaignFastGlove41(const Board*);
bool HandleNativeSourceNextWave45Command41(Board*,int slot);
bool HandleNativeSourceNextWave45Pointer41(Board*,int button,int x,int y);
void DrawNativeSourceNextWave45_41(Board*,Sexy::Graphics*);
bool QueryNativeSourceCampaignSettings41(const Board*,FusionCampaign41Settings&);
bool NativeSourceAdventureLevelReady41(int level,uint32_t cycle,std::string* error=nullptr);
inline bool NativeSourceAdventureLevelReady273(int level,uint32_t cycle)
{return NativeSourceAdventureLevelReady280(level,cycle);}
struct FusionCommand;
// Identifies the real source session on host and snapshot clients; legacy
// Classic-Adventure+Fusion and validation fixtures do not enable this state.
bool IsNativeSourceAdventure273(const Board*);
// Actual source Day/Night five-grass world, including INTRO resource preflight.
// This does not admit a controller/NPC family or relax native allocation pools.
bool IsNativeSourceAdventureGrassWorld281(const Board*);
// Exact imported scene/terrain for the same source session; no controller admission.
bool IsNativeSourceAdventureWorld342(const Board*);
// After stock Board initialization, before chooser/intro. Source geometry and
// economy replace stock defaults; clients adopt boot view without RNG/planning.
bool InitializeNativeSourceAdventure273(Board*,const FusionAdventureSession273& boot,std::string* error=nullptr);
// True means source session owns this path, including pause/client/error/award.
// Call instead of stock wave update, once per actual native gameplay tick.
// Clients only present the replicated tutorial. Never creates another Board.
bool UpdateNativeSourceAdventure273(Board*);
// Separate Board::UpdateSunSpawning early hook. The wave update does not tick
// this clock. Confirmed source item0 is25; first/repeat7.5s, columns3..8.
// PRIMARY: levels-ghidra-batch4.json SunUpdate0x180324340 resets0x40f00000;
// zombie-data-sun.json CoinSun.Start0x180440E40 item0 sets0x19=25.
// This supersedes the old levels-first-campaign.json subsequent7.0 entry.
bool UpdateNativeSourceAdventureSun273(Board*);
// Factory hook AFTER successful full typed initialization, once per generation.
// A friendly birth is not an enemy; no native award/WIN is committed here.
bool RegisterNativeSourceAdventureEnemy273(Zombie*);
// Actual source death, BEFORE native death animation/DropLoot/body destruction.
// NOT an unconditional DataArrayFree/board-teardown callback. Duplicate calls
// are ignored. Source1..3 has no MC conversion; friendly deaths are excluded.
bool RetireNativeSourceAdventureEnemy273(Zombie*);
bool HandleNativeSourceAdventurePointer273(Board*,int button,int x,int y);
bool HandleNativeSourceAdventureRewardCommand273(Board*,int slot,const FusionCommand&);
}
