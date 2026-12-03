#pragma once
#include <cstdint>
namespace LawnFusion {
// Actual effective OnCreate/OnMove PotEffects calls. Values are pinned PE f32,
// including SunCabbage3.3 versus Pot.UniqueEffect's independent literal3.33.
inline bool SourceCabbagePot41Values(uint16_t k,float&original,float&enhanced)
{
 switch(k){
 case 26:case 1113:case 1118:case 1124:case 1134:case 1135:case 1281:
 case 1375:case 1378:case 1398:case 1489:case 1490:original=3.f;enhanced=2.f;return true;
 case 914:case 952:original=2.f;enhanced=1.5f;return true;
 case 1111:original=5.f;enhanced=3.3f;return true;
 case 1126:original=5.f;enhanced=3.33f;return true;
 case 1399:original=15.f;enhanced=10.f;return true;
 case 1439:original=2.25f;enhanced=1.5f;return true;
 case 1491:original=1.f;enhanced=.67f;return true;
 case 1499:original=1.5f;enhanced=1.f;return true;
 default:return false;
 }
}
inline bool SourceCabbagePot41Kind(uint16_t k)
{float a=0,b=0;return SourceCabbagePot41Values(k,a,b);}
inline bool SourceCornPot41Kind(uint16_t k)
{
 switch(k){case 943:case 914:case 952:case 28:case 1113:case 1117:case 1121:case 1126:case 1138:case 1139:
 case 1203:case 1209:case 1210:case 1211:case 1363:case 1376:case 1400:case 1411:case 1434:return true;
 default:return false;}
}
inline bool SourceMelonPot41Kind(uint16_t k)
{
 switch(k){case 914:case 952:case 32:case 1496:case 1500:case 957:case 1116:case 1119:case 1121:case 1124:case 1126:case 1141:case 1142:
 case 1149:case 940:case 1196:case 1314:case 1315:case 1316:case 1343:case 1408:case 1433:return true;
 default:return false;}
}
inline bool SourcePotPlainLobber41Kind(uint16_t k)
{return SourceCabbagePot41Kind(k)&&k!=914&&k!=952&&k!=1375&&k!=1378&&k!=1439&&k!=1491&&k!=1499;}
inline bool SourcePotMovedBase41Kind(uint16_t k)
{
 switch(k){case 1372:case 1460:case 936:case 978:case 27:case 1112:case 1114:case 1125:case 1130:case 1133:case 1136:case 1137:
 case 1184:case 1243:case 1287:case 1311:case 1357:case 1380:case 1404:case 1405:case 1437:
 case 1442:case 1454:case 1474:case 1493:case 5005:return true;default:return false;}
}
inline bool SourcePotUniqueCabbage41Interval(uint16_t k,float&v)
{
 switch(k){case 26:case 936:case 1113:case 1118:case 1124:case 1134:case 1135:case 1281:
 case 1375:case 1378:case 1398:v=2.f;return true;
 case 914:case 952:case 934:case 955:case 1439:v=1.5f;return true;
 case 1111:case 1126:v=3.33f;return true;
 case 1499:v=1.f;return true;case 1399:v=10.f;return true;case 1491:v=.67f;return true;default:return false;}
}
}
