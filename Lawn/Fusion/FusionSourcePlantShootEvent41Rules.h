#pragma once
#include <cstdint>
namespace LawnFusion {
// Actual EventManager registration order; host-only delegate state, not a clock.
struct SourcePlantShootSubscription41 {uint32_t uid=0,token=0;uint16_t kind=0xffff,netId=0;};
inline bool SourcePot41EventListenerKind(uint16_t kind){return kind==986||kind==1404||kind==1405||kind==1442||kind==1473||kind==1493;}
inline bool SourcePot41PeaWhitelist(uint16_t kind)
{constexpr uint16_t ids[]={0,301,1423,1271,901,907,971,985,1001,1005,1008,1017,1020,1030,1032,1034,1090,1105,1106,1107,1108,1165,1168,1194,1208,1267,1268,1269,1270,1292,1306,1319,1320,1321,1322,1331,1385,1386,1387,1388,1412,1443,1471,5001};for(auto id:ids)if(id==kind)return true;return false;}
inline bool SourcePot41FumeKind(uint16_t kind)
{constexpr uint16_t ids[]={7,904,910,924,933,940,949,967,991,1023,1025,1026,1037,1043,1046,1070,1071,1072,1158,1159,1160,1172,1193,1196,1245,1291,1298,1300,1312,1346,1350,1356,1358,1362,1369,1389,1393,1395,1396,1428,1438,1445,1447,1453,1458,1472,1484,1492,1493,1498};for(auto id:ids)if(id==kind)return true;return false;}
inline bool SourcePot41SniperKind(uint16_t kind)
{constexpr uint16_t ids[]={986,1109,1167,1329,1424,1429,1448};for(auto id:ids)if(id==kind)return true;return false;}
inline bool SourcePot41SerializedIsLily(uint16_t kind)
{constexpr uint16_t ids[]={12,366,950,1473};for(auto id:ids)if(id==kind)return true;return false;}
inline bool SourcePot41FlyingType(uint16_t kind)
{constexpr uint16_t ids[]={35,211,235,241,912,939,962,1082,1204,1216,1223,1224,1225,1226,1234,1244,1255,1265,1273,1359,1360,1361,1374,1426,1471,1480,1481,1482,1483,1486,1492,5000,5004};for(auto id:ids)if(id==kind)return true;return false;}
}
