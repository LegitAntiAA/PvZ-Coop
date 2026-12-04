#pragma once
#include <cstdint>
namespace LawnFusion {
// Actual InitData effects, not MoveWay9/cannonPos semantics. Ordinary later
// way0/2 setters/movers do not re-enable these components. Source-only caller.
inline bool SourceCannonBirthDisablesShadow41(uint16_t kind){
 switch(kind){case 65:case 68:case 69:case 73:case 83:case 84:case 166:case 184:case 187:case 192:return true;default:return false;}
}
inline bool SourceCannonBirthDisablesCollider41(uint16_t kind){return kind==80||SourceCannonBirthDisablesShadow41(kind);}
}
