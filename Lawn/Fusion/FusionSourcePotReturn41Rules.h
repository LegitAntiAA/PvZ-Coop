#pragma once
#include <cstdint>
#include "FusionSourceLanternPea41Rules.h"
namespace LawnFusion {
// Actual virtual73 implementations already admitted by the current Source41
// cohort. This is a return contract, not actor/cohort admission.
inline bool SourcePot41PublicShootKind(uint16_t kind)
{if(SourceLanternPea41Kind(kind))return true;constexpr uint16_t ids[]={311,909,1423,1271,252,996,1076,901,1432,1471,1445,985,1407,0,907,971,1001,1008,1017,1020,1030,1032,1034,1090,1105,1106,1107,1108,1165,1168,1194,1267,1268,1269,1270,1292,1306,1319,1320,1321,1322,1331,1385,1386,1387,1388,1412};for(auto id:ids)if(id==kind)return true;return false;}
inline bool SourcePot41ReturnsRear(uint16_t kind)
{return kind==1107||kind==1108||kind==1269||kind==1321;}
}
