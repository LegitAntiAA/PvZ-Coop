#pragma once
#include <cstdint>
namespace LawnFusion {
// Lawnf.IsUltiPlant889190: explicit true/false cases precede RedPlant membership.
// RedPlant is TypeManager8DDCC0's typed source asset category, not a name range.
inline constexpr uint16_t sourceRedPlants41[]={300,301,302,303,304,305,306,307,308,309,310,311,312,313};
inline bool SourceIsUltiPlant41(int k)
{
    if(k==0x390||k==0x396)return false;
    if((k>=900&&k<1000)||k>=5000)return true;
    constexpr int direct[]={216,219,227,234,240,242,1109,1151,1165,1167,1168,
        1271,1272,1290,1292,1329,1331,1405,1407,1423,1424,1429,1432,1445,
        1448,1471,1473,1478,1484};
    for(int id:direct)if(k==id)return true;
    for(uint16_t id:sourceRedPlants41)if(k==id)return true;
    return false;
}
}
