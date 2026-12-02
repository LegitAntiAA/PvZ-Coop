#pragma once
#include "FusionSourceGraph313.h"
#include <cstdint>
#include <string>
class Zombie;
namespace LawnFusion {
struct FusionSourceDeathBudget319;
inline bool SourceFleet5Kind41(uint16_t k){return k==226||k==243||k==246||k==247||k==255;}
inline bool SourceLegionKind41(uint16_t k){return k==226||k==243;}
bool NativeLegionFake41(const Zombie*);
bool NativeSniperShooting24641(const Zombie*);
bool CanApplyNativeVoodoo24741(Zombie*,int type,int raw,int report,bool fix);
bool ApplyNativeVoodoo24741(Zombie*,int type,int raw,int report,bool fix);
bool SetNativeVoodooType24741(Zombie*,int32_t actualZombieType);
bool ApplyNativeFleetBody41(Zombie*,int damage);
bool ApplyNativeLegionArmor41(Zombie*,int damage,int& overflow);
bool BeforeNativeLegionDeath41(Zombie*,int& reason,bool& proceed);
bool CanRetireNativeFleet41(Zombie*,int reason);
bool PlanNativeTrain25541Death(Zombie*,FusionSourceDeathBudget319&,std::string* error=nullptr);
bool NativeFleetGraphExit41(Zombie*);
}
