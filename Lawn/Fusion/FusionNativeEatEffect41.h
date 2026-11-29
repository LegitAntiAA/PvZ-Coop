#pragma once
class Plant;
class Zombie;
namespace LawnFusion
{
enum class NativeSourceEatResult41 { Unbound,ContinueBite,SkipBite,ActorsRetired };
// Read-only. Prevents carrier/Reference231 reactions in AnimateChewSound;
// the operation itself runs once, from EatPlant.
bool NativeSourceEatEffect41OwnsReaction(Zombie*,Plant*);
// ContinueBite retains the native health/stage/death pipeline. Garlic replaces
// ordinaryBiteDamage through its existing source66 planner, without debiting HP.
NativeSourceEatResult41 ApplyNativeSourceEatEffect41(Zombie*,Plant*,int& ordinaryBiteDamage);
}
