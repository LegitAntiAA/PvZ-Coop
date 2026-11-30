#ifndef LAWN_FUSION_NATIVE_POISON_H
#define LAWN_FUSION_NATIVE_POISON_H

#include "FusionPoisonRules.h"
class Zombie;
class Board;
namespace LawnFusion
{
int GetNativePoisonLevel(const Zombie* zombie);
bool AddNativePoisonLevel(Zombie* zombie);
bool SetNativePoison(Zombie* zombie,int ticks = kFusionPoisonDefaultDurationTicks);
void WarmNativePoison(Zombie* zombie);
// Called once from the canonical host Zombie update. Frozen/buttered actors
// still advance this source status; ghosts adopt metadata without ticking it.
void UpdateNativePoison(Zombie* zombie);
// Source SetKelped duration/land modifier; independent of legacy water grap stacks.
bool SetNativeSourceKelped41(Zombie*,float seconds,bool land);
float GetNativeSourceKelpedSpeed41(const Zombie*);
void UpdateNativeSourceKelped41(Zombie*);

// Root binds exact source traits/virtual eligibility; false keeps capability
// closed. Never infer ultiEmbered/Ember from sprite tint. Unhandled mode5000 is closed.
bool QueryNativePoison41Inputs(const Zombie*,FusionPoison41Inputs&);
bool NativePoison41WorldSupported(const Board*);
bool AddNativePoisonLevel41(Zombie*);
bool SetNativePoison41(Zombie*,float sourceSeconds=10);
// Actual direct poisonLevel=max(old,minimum), then the separate virtual SetPoison.
bool SetNativePoisonMinimum41(Zombie*,int minimum);
void WarmNativePoison41(Zombie*); // Exact RemoveBuff4: only an existing timed effect is removed.

}
#endif
