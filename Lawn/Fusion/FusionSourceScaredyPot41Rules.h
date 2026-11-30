#pragma once
#include <cstdint>
#include <vector>
#include <cmath>
namespace LawnFusion {
struct SourceScaredyPot41Ref {uint16_t id=0;uint32_t token=0;};
struct SourceScaredyPot41State {bool ready=false;float effect=0,timer=0;std::vector<SourceScaredyPot41Ref> recipients;};
inline bool SourceScaredyPot41StateValid(const SourceScaredyPot41State& s)
{
    if(!std::isfinite(s.effect)||!std::isfinite(s.timer)||s.effect<0||s.effect>1||s.timer<0||s.timer>1||s.recipients.size()>65535)return false;
    if(!s.ready)return s.effect==0&&s.timer==0&&s.recipients.empty();
    for(size_t i=0;i<s.recipients.size();++i){if(!s.recipients[i].id||!s.recipients[i].token)return false;for(size_t j=0;j<i;++j)if(s.recipients[i].id==s.recipients[j].id&&s.recipients[i].token==s.recipients[j].token)return false;}
    return true;
}
inline bool SourceScaredyPotLineage41(uint16_t k)
{constexpr uint16_t ids[]={9,930,972,1024,1038,1042,1171,1201,1274,1294,1425,1452,1497,1500};for(auto v:ids)if(v==k)return true;return false;}
// Exact DataAsset.layer != Default rows from current4.1 cache, not actor admission.
inline bool SourceScaredyPotBodyLayer41(uint16_t k)
{constexpr uint16_t excluded[]={12,24,27,35,211,226,235,241,366,911,912,922,935,936,939,950,962,967,978,1082,1087,1088,1089,1091,1092,1097,1098,1099,1110,1112,1114,1125,1130,1133,1136,1137,1164,1169,1184,1190,1195,1200,1202,1204,1205,1216,1223,1224,1225,1226,1234,1243,1244,1255,1265,1273,1287,1288,1289,1299,1311,1318,1323,1324,1327,1334,1349,1350,1352,1357,1359,1360,1361,1371,1372,1374,1380,1404,1405,1407,1413,1426,1435,1436,1437,1442,1444,1454,1460,1464,1471,1473,1474,1480,1481,1482,1483,1486,1492,1493,3502,5000,5004,5005};for(auto v:excluded)if(v==k)return false;return true;}
}
