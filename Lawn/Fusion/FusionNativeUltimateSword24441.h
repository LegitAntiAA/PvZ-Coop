#pragma once
#include <cstdint>
class Board;class Zombie;
namespace LawnFusion {
// Exact global SetActive writers; this is deliberately not a refcount.
enum SourceSwordTool24441:uint8_t {SourceShovel24441=1,SourceGlove24441=2,SourceHammer24441=4};
uint8_t GetNativeSourceSwordTools24441(const Board*);
bool SetNativeSourceSwordTools24441(Board*,uint8_t mask);
bool NativeSourceSwordTool24441Allowed(const Board*,uint8_t tool);
bool PrepareNativeSword244BeforeHealth41(Zombie*);
bool NativeSword244DamageInput41(const Zombie*,int&sourceType,bool&fix,bool&immune);
bool ApplyNativeSword244Body41(Zombie*,int raw);
bool NativeSword244DieEvent41(Zombie*);
}
