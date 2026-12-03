#include "FusionNativeElementWallNut41.h"
#ifndef LAWN_FUSION_NATIVE_DEFENDER_H
#define LAWN_FUSION_NATIVE_DEFENDER_H

#include "FusionDefenderRules.h"
#include <string>
#include <cstdint>
class Board;
class Plant;
class Zombie;

namespace LawnFusion
{
void NativeSourceXXSPotCreated41(Plant*);
void NativeSourceXXSPotMoved41(Plant*,int originalColumn,int originalRow);
bool UpdateNativeSourceHypnoPumpkin41(Plant*);
bool PrefixNativeSourceHypnoPumpkinDamage41(Plant*,int raw); // True consumes/refuses the native continuation.
bool InsteadNativeSourceHypnoPumpkinDamage41(Plant*,int raw); // Call only after genuine base Instead failed.
void NativeSourceHypnoPumpkinMoved41(Plant*);
void NativeSourceHypnoPumpkinDeathMust41(Plant*,int reason);
bool NativeSourcePumpkinCrashed41(Plant*);
bool UpdateNativeSourcePumpkin41(Plant*); // Own Update before disabled/held returns.
void NativeSourcePumpkinAfterMix41(Plant*,uint16_t oldParent);
void NativeSourceIfvPumpkinDeathMust41(Plant*,int reason);
// Actual callbacks share the existing DamageInfo/Event2 publishers.
void NativeSourceThreePumpkinDamage41(Plant*,Zombie*,int report,int64_t resolvedDamage);
void NativeSourceJalaPumpkinDeath41(Plant*,Zombie*);
bool ReceiveNativeSourcePumpkinEnergy41(Plant*,int value);
bool TryActivateNativeSourcePumpkin41(Plant*);
// Preview/commit the actual first IcePumpkin StoragedCool before freeze receivers.
bool TryNativeSourcePumpkinFreezeStorage41(Board*,float x,float y,bool commit,bool& consumed);
bool IsNativeDefender(const Plant* plant);
bool RecoverNativeDefender41(Plant*,int amount);
bool RecoverNativeSourcePlant41(Plant*,int amount);
bool RecoverNativeSourcePlant41(Plant*,float amount);
struct NativePlant41Key;
bool RecoverNativeSourcePlantAllocated41(const NativePlant41Key&,int amount);
bool RecoverNativeSourcePlantTyped41(Plant*,int amount,int sourceType);
bool CanApplyNativeSourceCherryPotRecovery41(Plant*);
bool ApplyNativeSourceCherryPotRecovery41(Plant*,bool real=false);
bool CanApplyNativeSourcePotFire41(Plant*);
bool ApplyNativeSourcePotFire41(Plant*);
bool CanApplyNativeSourcePotFireRow41(Board*,int row);
void ApplyNativeSourcePotFireRow41(Board*,int row);
bool ApplyNativeSourceDragonPotRecovery41(Plant*,bool real=false);
bool InitializeNativeSourcePotBuff41(Plant*);
void UpdateNativeSourcePotBuffs41(Board*);
void NativeSourceDragonPotDeath41(Plant*,int reason);
void RemoveNativeSourceThreePot41(Plant*);
bool SetNativeSourceCherryFastShoot41(Plant*);
void UpdateNativeSourceCherryFastShoot41(Board*);
bool AddNativeSourcePlantShield41(Plant*,float value);
void ReceiveNativeSourceMachineRecovery41(Plant*,int value,bool donorNut);
bool TryNativeSourceGoldNutSkill41(Plant*);
bool TryGetNativeSourceLimitDamage41(const Plant*,int& limit);
// Exact source base family: metadata extends the existing real native actor.
bool IsNativeSource41Defender(const Plant*);
bool CanApplyNativeSource41Defender(Board*,uint16_t,std::string* error=nullptr);
// Common health/cooldown projection never owns a derived ability phase.
void MaintainNativeSource41Defender(Plant*);
bool UpdateNativeSource41Defender(Plant*);
// Source BloverPot.Start async continuation, independent of Active/disabled.
void UpdateNativeSourceBloverPots41(Board*);
bool UpdateNativeSourceScaredyNut41(Plant*);
bool NativeSource41PotBlocksCrush(const Plant*);
void NativeSource41DefenderTryDisabled(Plant*);
// Root shared projection applies this source .1Y lift after undoing the
// stock flowerpot artwork padding; node/box/draw queries use the same basis.
bool NativeSource41PotRaisesPlant(const Plant*);
// Source Mouse.TryEatSeashroom, real paid packet operation, no new actor.
bool ApplyNativeSource41DefenderFeed(Plant*,uint16_t incoming);

void InitializeNativeDefender(Plant* plant);
void NativeDefenderHealthChanged(Plant* plant);
// Read the actual native under-slot. No cached support actor/bonus or second clock.
uint16_t GetNativeDefenderPotKind(Plant* plant);
float GetNativeDefenderLobberInterval(Plant* plant, float original);
int GetNativeDefenderCornDenominator(Plant* plant, int original);
// Capture this at projectile emission, never re-read the pot at impact.
bool GetNativeDefenderMelonEnhanced(Plant* plant);
void NativeDefenderBeforeBite(Zombie* biter, Plant* victim, int actualBiteDamage);
// Caller maps a known source damage type0/1/2; default/unknown native damage stays native.
bool NativeDefenderBlocksDamage(Plant* plant, int sourceDamageType);
void NativeDefenderElementPulse(Board* board, FusionDefenderElement element, int row = -1);
bool CanUseNativeDefenderBucket(const Plant* plant, int sourceBucketType, FusionDefenderBucketEffect& effect);
// Root owns authentic item lease/token checks and consumption. A1027 upgrade
// requires a fresh prepared1028 actor in the same cell before this commit;
// this helper allocates/debits nothing and never invents a fusion recipe.
bool ApplyNativeDefenderBucket(Plant* plant, int sourceBucketType, Plant* preparedReplacement = nullptr);
}
#endif
