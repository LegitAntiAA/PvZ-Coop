#ifndef LAWN_FUSION_NATIVE_POISON_H
#define LAWN_FUSION_NATIVE_POISON_H

#include "FusionPoisonRules.h"
class Zombie;
class Board;
class LawnApp;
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
// Actual nonvirtual DamagedByPoison, independent of the PoisonEffect pulse clock.
bool CanDamageNativeSourcePoison41(Zombie*,float multiplier=1);
bool DamageNativeSourcePoison41(Zombie*,float multiplier=1);
// Capture before a callback, then continue on that same allocated recipient.
// Native mDead is allowed after base Type11; a recycled/disposed UID is not.
struct NativePoisonRecipient41
{
    LawnApp* app=nullptr;Board* board=nullptr;
    uint64_t lifetimeSerial=0;
    uint32_t epoch=0,localUID=0,instanceToken=0;
    uint16_t netId=0,kind=0xffff;
};
bool CaptureNativePoisonRecipient41(Zombie*,NativePoisonRecipient41&);
bool CanSetNativePoison41(Zombie*,float sourceSeconds=10);
bool SetNativeSourceKelpedAllocated41(const NativePoisonRecipient41&,float seconds,bool land);
bool AddNativeSourceSeaTimerAllocated41(const NativePoisonRecipient41&,float seconds);
Zombie* ResolveNativePoisonRecipient41(const NativePoisonRecipient41&); // Same allocated generation, including a synchronous lethal tail.
bool WarmNativeSourceZombieAllocated41(const NativePoisonRecipient41&); // Actual Zombie.Warm: RemoveBuff2/10/0/4, after lethal damage too.
bool DamageNativeSourcePoisonAllocated41(const NativePoisonRecipient41&,float multiplier=1); // Actual DamagedByPoison on the retained allocation.
bool RemoveNativePoisonAllocated41(const NativePoisonRecipient41&); // Actual RemoveBuff4; no creation or untimed-stack removal.
bool SetNativePoisonAllocated41(const NativePoisonRecipient41&,float sourceSeconds=10);
bool AddNativePoisonLevelAllocated41(const NativePoisonRecipient41&); // Actual virtual AddPoisonLevel61 on the same retained generation.
// Actual direct poisonLevel=max(old,minimum), then the separate virtual SetPoison.
bool SetNativePoisonMinimum41(Zombie*,int minimum);
// Actual direct I32 poisonLevel += delta; no virtual AddPoisonLevel/reaction.
bool AddNativeSourcePoisonLevelsDirectAllocated41(const NativePoisonRecipient41&,int delta);
void WarmNativePoison41(Zombie*); // Exact RemoveBuff4: only an existing timed effect is removed.

}
#endif
