#pragma once
#include "FusionSourcePortal41Rules.h"
class Zombie;
namespace LawnFusion {
bool CanSetNativeSourcePortaled41(const Zombie*,float sourceSeconds=1.5f);
bool SetNativeSourcePortaled41(Zombie*,float sourceSeconds=1.5f);
bool NativeSourcePortaled41(const Zombie*);
void UpdateNativeSourcePortalEffect41(Zombie*);
// Root binds this directly to NativeSourceZombieData.sourcePortal41.
SourcePortalEffect41State* EditNativeSourcePortalEffect41(Zombie*);
const SourcePortalEffect41State* ReadNativeSourcePortalEffect41(const Zombie*);
bool CanSetNativeSourceEmbered41(const Zombie*);
bool SetNativeSourceEmbered41(Zombie*,bool ultimate=false);
struct NativePoisonRecipient41;
bool SetNativeSourceEmberedAllocated41(const NativePoisonRecipient41&,bool ultimate=false);
bool SetNativeSourcePortaledAllocated41(const NativePoisonRecipient41&,float sourceSeconds);
}
