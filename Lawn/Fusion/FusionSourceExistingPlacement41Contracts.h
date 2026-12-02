#pragma once
#include <cstdint>
namespace LawnFusion {
// Actual effective Plant.OnMove overrides. No unsupported override is silently
// treated as base RET. Source-native callbacks cover current admitted overrides; inactive bodies remain explicit.
inline bool SourceExistingOnMove41Supported(uint16_t kind)
{
 constexpr uint16_t deferred[]={239,302,313,361,914,934,936,937,940,943,951,952,955,975,978,1234,1244,1372,1460,1496,1499,1500,4000,4001,5004};
 for(auto held:deferred)if(kind==held)return false;return true;
}
}
