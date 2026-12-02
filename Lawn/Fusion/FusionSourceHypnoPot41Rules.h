#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace LawnFusion {
inline bool TrySourceZombieArmorEntry41(float aggregate,float previous,float value,bool add,float limit,float& nextEntry,float& nextAggregate)
{
 if(!std::isfinite(aggregate)||!std::isfinite(previous)||!std::isfinite(value)||!std::isfinite(limit))return false;
 float entry=add?value+previous:value;if(limit>0)entry=(std::min)(limit,entry);
 // Actual70D450: store key, then (new-old)+current armor, clamp lower0.
 const float delta=entry-previous;const float total=(std::max)(0.f,delta+aggregate);
 if(!std::isfinite(entry)||!std::isfinite(total))return false;nextEntry=entry;nextAggregate=total;return true;
}
// Existing callers retain the original key3 helper name; the arithmetic is
// actual ModifyArmor dictionary replacement for every independently stored key.
inline bool TrySourceZombieArmor3_41(float aggregate,float previous,float value,bool add,float limit,float& nextEntry,float& nextAggregate)
{return TrySourceZombieArmorEntry41(aggregate,previous,value,add,limit,nextEntry,nextAggregate);}
// Actual effective virtual slot69 from source239 inventory. RET is proven by
// shared body3ED8E0, not by absence of a native per-actor implementation.
inline bool SourceRecoveryFirstArmorRet41(uint16_t kind)
{
 constexpr uint16_t ids[]={0,1,3,5,6,7,8,10,14,15,16,17,18,19,20,24,25,26,27,28,31,32,33,35,36,37,38,39,40,41,42,44,45,46,47,49,50,51,52,53,54,56,57,59,60,62,63,64,65,67,68,69,70,71,72,73,74,76,77,81,83,86,88,89,90,95,96,97,98,100,101,102,104,108,112,113,115,116,117,120,122,123,124,125,130,131,132,133,135,200,201,203,205,206,207,208,210,211,213,214,217,219,221,222,224,226,228,229,231,232,234,235,236,237,238,239,240,242,243,244,245,247,249,252,254,255,258,259,260,261,300,301,302,307,308,309,310,311,312,313,314,321,322,323,327,328,329,330,331,332,336,337,338,339};for(auto id:ids)if(id==kind)return true;return false;
}
}
