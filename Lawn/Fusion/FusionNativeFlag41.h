#pragma once
#include "FusionNative313Snapshot.h"
#include <string>
class Zombie; class Board;
namespace LawnFusion {
// Defined next to the existing SpeedFactor in NativeZombies; no status alias.
bool QueryNativeFlag41AnimatorSpeed(const Zombie*,float&);
bool EnsureNativeFlag41Resources(Board*,std::string* error=nullptr);
bool InitializeNativeFlag41(Zombie*);
bool UpdateNativeFlag41(Zombie*);
bool UpdateNativeFlag41Rates(Zombie*);
void RemoveNativeFlag41(Zombie*);
bool CaptureNativeFlag41(const Zombie*,NativeSourceGraph313Snapshot&);
bool AdoptNativeFlag41(Zombie*,const NativeSourceGraph313Snapshot&,std::string* error=nullptr);
bool GetNativeFlag41Presentation(const Zombie*,const char*&,float&,const char*&,float&,float&);
}
