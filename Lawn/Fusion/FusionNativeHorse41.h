#pragma once
#include "FusionNativeNextZombie343State.h"
class Zombie;
namespace LawnFusion {
// Source root colliders and actual component generations, shared by horse
// receivers and the inherited UltimatePaper.CrashEntity entry.
bool CaptureNativeSourceCrashContacts41(Zombie*,std::vector<NativeEternal41Contact>&);
bool ApplyNativeSourceBaseCrashContact41(Zombie*,const NativeEternal41Contact&,float localKnockback,bool& returnedPlant,bool inWater=false);
bool ApplyNativeSourceHorseRiderBody41(Zombie*,int damage);
bool ApplyNativeSourceHorseRiderArmor41(Zombie*,int damage,int& remaining);
bool ApplyNativeSourceHorseRiderDie41(Zombie*,int& reason,bool& consumed);
bool NativeSourceHorseRiderDefersBase41(const Zombie*);
bool BindNativeSourceHorse69Captain41(Zombie* horse,Zombie* captain);
bool ResolveNativeSourceHorse69Raw41(Zombie*,int raw,int& result);
bool BeginNativeSourceHorseFade41(Zombie*);
bool UpdateNativeSourceHorseFade41(Zombie*);
bool NativeSourceSummonedHorse232WorldContact41(const Zombie*);
bool HandleNativeSourceSummonedHorse232Edge41(Zombie*);
int NativeSourceHorseFadeAlpha41(const Zombie*,int ordinaryAlpha);
}
