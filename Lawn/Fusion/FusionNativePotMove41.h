#pragma once
class Plant;
namespace LawnFusion {
// Actual Plant+154/+140/+21B and root position writes; no timer reset/RNG.
bool InitializeNativeSourcePotEffects41(Plant*);
bool ApplyNativeSourcePotEffectsMoved41(Plant*,int originalColumn,int originalRow);
void ApplyNativeSourcePotEffectsRemoving41(Plant*);
float GetNativeSourceLobberInterval41(Plant*,float original);
int GetNativeSourceCornDenominator41(const Plant*,int original);
bool GetNativeSourceMelonSputter41(const Plant*,bool original=false);
}
