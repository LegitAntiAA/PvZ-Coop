#pragma once
#include "FusionSourceGarg41Rules.h"
#include "FusionZombieControl41.h"
#include "FusionSourceGraph313.h"
#include <string>
class Board;class Zombie;
namespace LawnFusion {
struct NativeExtendedZombie313State;
struct NativeExtendedZombie313Hooks;
bool NativeGarg41ControlAllowed(const Zombie*,FusionControlOperation41);
bool NativeGarg41JalaAllowed(const Zombie*);
bool NativeGarg41EmberAllowed(const Zombie*);
bool NativeGarg41KnockBackNoop(const Zombie*);
bool NativeGarg41RawDamage(Zombie*,int raw,bool fix,int& transformed,bool& immune);
bool ApplyNativeGarg41Body(Zombie*,int damage);
bool ApplyNativeGarg41FirstArmor(Zombie*,int damage,int& overflow);
bool CanNativeGarg41Event(Zombie*,FusionSourceGraph313Event,std::string* error=nullptr);
}
