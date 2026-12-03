#pragma once
#include <string>
#include <cstdint>
class Zombie;class Projectile;class Board;
namespace LawnFusion
{
// Actual Zombie.TotalAllHealth: maximum bodyB8 + firstC4 + secondCC, NOT current HP or a six-field sum.
bool TryGetNativeSourceTotalAllHealth41(const Zombie*,int64_t&);
// Base GetDamage only; family virtual overrides/caps are applied by their
// typed bridge after this result. Source212 protection respects fix/MC.
bool ResolveNativeSourceBaseDamageLong41(Zombie*,int raw,bool fix,int64_t&resolved,int report,bool commit);
bool ResolveNativeSourceBaseDamage315(Zombie*,int raw,bool fix,int& resolved,int sourceReportType=-1);
bool ApplyNativeSourceTypedDamage313(Zombie*,int sourceType,int raw,bool fix=false,int sourceReportType=-1);
bool InitializeNativeSource41DamageFacts(Zombie*);
bool SetNativeSourceZombieLevel41(Zombie*,int level);
// Base calculator includes explicit Source219 all-type level cap at its wrapper.
bool SetNativeSourceTakeDamageMultiplier41(Zombie*,float);
bool SetNativeSourceFragileValue41(Zombie*,float);
bool SetNativeSourceArmor41(Zombie*,float);
// Exact bound ArmorBonus2/3 dictionary entries. Existing aggregate is the
// real Zombie.armorF4; each previous key is canonical, never a second total.
bool ModifyNativeSourceZombieArmor41(Zombie*,uint8_t key,float value,bool add=false,float limit=0);
bool CanRecoverNativeSourceZombie41(const Zombie*,float value);
bool RecoverNativeSourceZombie41(Zombie*,float value);
bool ApplyNativeSourceFlyArmor41(Zombie*);
bool SetNativeSourceFragile41(Zombie*,bool);
bool NativeSourceDamage41WorldSupported(const Board*);
// Whole operation preflight: run BEFORE Jala/particles/RNG in compiled callbacks.
bool CanApplyNativeSourceTypedDamage41(Zombie*,int sourceType,int raw,int fromType=-1,bool fix=false);
bool ApplyNativeSourceTypedDamage41(Zombie*,int sourceType,int raw,int fromType=-1,bool fix=false);
bool CanApplyNativeSourceProjectileDamage41(Projectile*,Zombie*,int sourceType,int raw,int fromType,bool fix);
bool ApplyNativeSourceProjectileDamage41(Projectile*,Zombie*,int sourceType,int raw,int fromType,bool fix);
// Genuine source Charred, with independent source shield damage and type12
// fallback. No native18U/burn substitution and no native integer-HP threshold.
bool CanApplyNativeSourceCharred315(Zombie*,int,std::string* error=nullptr,int sourceReportType=-1,bool fix=false);
bool ApplyNativeSourceCharred315(Zombie*,int,int sourceReportType=-1,bool fix=false);
// Zombie.ForceCarred bypasses virtual Charred/TakeDamage, and clears both
// armor current-health fields before the genuine SetCarred/Die2 continuation.
bool CanForceNativeSourceCarred41(Zombie*,int sourceReportType);
bool ForceNativeSourceCarred41(Zombie*,int sourceReportType);
}
