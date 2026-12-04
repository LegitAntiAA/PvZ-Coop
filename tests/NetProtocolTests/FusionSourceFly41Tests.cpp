#include "../../Lawn/Fusion/FusionNativePlacement.h"
#include <cstdio>
#include <array>
using namespace LawnFusion;
int RunFusionSourceFly41Tests(int& totalChecks) {
    int checks=0,failed=0;auto check=[&](bool v){++checks;if(!v){++failed;std::printf("FAIL Fly41 check=%d\n",checks);}};
    const std::array<uint16_t,33> source={35,211,235,241,912,939,962,1082,1204,1216,1223,1224,1225,1226,1234,1244,1255,1265,1273,1359,1360,1361,1374,1426,1471,1480,1481,1482,1483,1486,1492,5000,5004};
    for(auto kind:source){check(FusionSourceFlyLayer41Kind(kind));check(FusionSourceFlyLayer41Active(kind,true));check(!FusionSourceFlyLayer41Active(kind,false));}
    for(uint16_t kind:{0,1,3,12,27,33,34,36,37,38,39,40,41,42,43,45,1222,1227,1251,1484,65535})
    {check(!FusionSourceFlyLayer41Kind(kind));check(!FusionSourceFlyLayer41Active(kind,true));}
    // Source incoming35+emptyFly is direct even with a body/under/pumpkin.
    // Those occupancy values are intentionally not inputs to EmptyFly policy.
    check(FusionSourceFlyDirect41Allowed(true,false,false,true,false));
    check(!FusionSourceFlyDirect41Allowed(true,false,false,true,true));
    // A compound kind is not granted a paid ordinary card by layer identity.
    check(!FusionSourceFlyDirect41Allowed(true,false,false,false,false));
    check(FusionSourceFlyDirect41Allowed(true,false,true,false,false));
    check(FusionSourceFlyDirect41Allowed(true,true,false,false,false));
    check(!FusionSourceFlyDirect41Allowed(false,true,true,true,false));
    // Layer metadata alone does not opt all33 into Glove. The12 actual
    // Furnace profiles include joined1234/5004 with their own controllers.
    check(FusionSourceFlyGlove41Kind(35,true));check(!FusionSourceFlyGlove41Kind(35,false));
    for(auto kind:source)if(kind!=35) {
        const bool furnace=kind==1234||kind==5004||kind==1223||kind==1224||kind==1225||kind==1226||kind==1265||
            kind==1480||kind==1481||kind==1482||kind==1483;
        check(FusionSourceFlyGlove41Kind(kind,true)==furnace);
    }
    check(!FusionSourceFlyGlove41Kind(36,true));
    std::printf("SourceFly41 pure checks=%d failed=%d NativeRuntimeNotExecuted\n",checks,failed);totalChecks+=checks;return failed;
}
