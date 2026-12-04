#include "FusionSeaLantern267Tests.h"
#include "../../Lawn/Fusion/FusionSeaLantern267Rules.h"
#include <cstdio>
#include <initializer_list>
FusionSeaLantern267TestResult RunFusionSeaLantern267Tests()
{
    using namespace LawnFusion;FusionSeaLantern267TestResult result{};
#define CHECK(...) do{++result.mChecks;if(!(__VA_ARGS__)){++result.mFailures;std::printf("SeaLantern267:%d %s\n",__LINE__,#__VA_ARGS__);}}while(0)
    CHECK(kFusionSeaLantern267GrowthTicks==3001);
    CHECK(FusionSeaLantern267LightRadius(0)==1&&FusionSeaLantern267LightRadius(1)==2);
    CHECK(FusionSeaLantern267LightRadius(2)==0&&FusionSeaLantern267LightRadius(255)==0);
    // Actual source light316 owns the f32 growth clock; native legacy production is neutral.
    for(uint8_t mode:{0,1,2,3})CHECK(FusionSeaLantern267StateValid(1078,0,0,0,mode,0,0));
    for(int remaining:{-1,1,1500,3001,3002})CHECK(!FusionSeaLantern267StateValid(1078,0,0,0,0,remaining,0));
    CHECK(!FusionSeaLantern267StateValid(65535,0,0,0,0,0,0));
    for(uint8_t mode:{4,255})CHECK(!FusionSeaLantern267StateValid(1078,0,0,0,mode,0,0));
    CHECK(!FusionSeaLantern267StateValid(1078,1,0,0,0,0,0));
    CHECK(!FusionSeaLantern267StateValid(1078,0,1,0,0,0,0));
    CHECK(!FusionSeaLantern267StateValid(1078,0,0,1,0,0,0));
    CHECK(!FusionSeaLantern267StateValid(1078,0,0,0,0,0,1));

#undef CHECK
    return result;
}
