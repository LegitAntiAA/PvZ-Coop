#pragma once
#include <cstdint>
namespace LawnFusion {
// Complete source4.1 recipe graph; CanMixInto(2,kind) reads AllDescendants.
// This is eligibility only: it admits no actor, recipe or Source cohort member.
inline bool SourceCherryPot41BuffKind(uint16_t kind)
{switch(kind){case 901:case 903:case 917:case 921:case 922:case 939:case 944:case 953:case 958:case 959:case 965:case 966:case 974:case 979:case 996:case 1001:case 1002:case 1003:case 1005:case 1008:case 1016:case 1017:case 1108:case 1162:case 1164:case 1166:case 1178:case 1179:case 1207:case 1212:case 1243:case 1244:case 1274:case 1330:case 1331:case 1332:case 1333:case 1344:case 1428:case 1451:case 5005:return true;default:return false;}}
}
