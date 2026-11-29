#include "FusionBucketReceivers274Tests.h"
#include "../../Lawn/Fusion/FusionEquipmentRules.h"
#include <cstdio>
#include <limits>
#include <utility>

int RunFusionBucketReceivers274Tests(int& checks)
{
    using namespace LawnFusion;int failures=0;
    const auto check=[&](bool okay,int line){++checks;if(!okay){++failures;std::printf("FusionBucketReceivers274Tests:%d failed\n",line);}};
#define CHECK(x) check(bool(x),__LINE__)
    // A wounded source actor still becomes a fresh replacement. Neither its
    // remaining health nor the item enum may accidentally become a heal value.
    for(const uint16_t kind:{uint16_t(0),uint16_t(3)})
    {
        const int maximum=kind==0?300:4000;
        for(const int health:{1,maximum/2,maximum})
        {
            FusionBucketReceiverEffect effect{77,88,99};
            CHECK(TryGetFusionBucketReceiverEffect(kind,int(FusionEquipmentType::Bucket),health,maximum,effect));
            CHECK(effect.replacementKind==(kind==0?1020:1029));
            CHECK(effect.recoverHealth==0&&effect.sunValue==0);
        }
        for(int type=-1;type<=256;++type)
        {
            if(type==int(FusionEquipmentType::Bucket))continue;
            FusionBucketReceiverEffect effect{77,88,99};
            CHECK(!TryGetFusionBucketReceiverEffect(kind,type,maximum,maximum,effect));
            CHECK(effect.replacementKind==77&&effect.recoverHealth==88&&effect.sunValue==99);
        }
        for(const int health:{(std::numeric_limits<int>::min)(),-1,0,maximum+1,(std::numeric_limits<int>::max)()})
        {
            FusionBucketReceiverEffect effect{77,88,99};
            CHECK(!TryGetFusionBucketReceiverEffect(kind,0,health,maximum,effect));
            CHECK(effect.replacementKind==77&&effect.recoverHealth==88&&effect.sunValue==99);
        }
        for(const int maximumBad:{(std::numeric_limits<int>::min)(),-1,0})
        {
            FusionBucketReceiverEffect effect{77,88,99};
            CHECK(!TryGetFusionBucketReceiverEffect(kind,0,1,maximumBad,effect));
            CHECK(effect.replacementKind==77&&effect.recoverHealth==88&&effect.sunValue==99);
        }
    }
    // Catalog relatives and stock SeedType aliases are not the two source
    // base identities. They must not acquire this new item replacement path.
    for(const uint16_t kind:{uint16_t(1),uint16_t(2),uint16_t(1000),uint16_t(1004),uint16_t(65535)})
    {
        FusionBucketReceiverEffect effect{77,88,99};
        CHECK(!TryGetFusionBucketReceiverEffect(kind,0,1,300,effect));
        CHECK(effect.replacementKind==77&&effect.recoverHealth==88&&effect.sunValue==99);
    }
    FusionBucketReceiverEffect effect;
    CHECK(TryGetFusionBucketReceiverEffect(1029,0,1,8000,effect));
    CHECK(effect.replacementKind==65535&&effect.recoverHealth==500&&!effect.sunValue);
    CHECK(TryGetFusionBucketReceiverEffect(1027,1,8000,8000,effect));
    CHECK(effect.replacementKind==1028&&!effect.recoverHealth&&!effect.sunValue);
    CHECK(!TryGetFusionBucketReceiverEffect(1027,0,8000,8000,effect));
    CHECK(effect.replacementKind==1028&&!effect.recoverHealth&&!effect.sunValue);
    // Source41 item upgrades are genuine Bucket operations, not seed recipes.
    for(const auto pair:{std::pair<uint16_t,uint16_t>{1209,1211},{1314,1315},{1489,1490},{1158,1159}})
    {
        FusionBucketReceiverEffect next{77,88,99};
        CHECK(!TryGetFusionBucketReceiverEffect(pair.first,0,150,300,next));
        CHECK(next.replacementKind==77&&next.recoverHealth==88&&next.sunValue==99);
        CHECK(TryGetFusionBucketReceiverEffect(pair.first,0,150,300,next,true));
        CHECK(next.replacementKind==pair.second&&next.recoverHealth==0&&next.sunValue==0);
        CHECK(!TryGetFusionBucketReceiverEffect(pair.first,1,150,300,next,true));
    }
    // Helmet225 is a distinct real item: the second Fume upgrade must not
    // be revalidated as Bucket224 after its first UseItem check succeeds.
    for(int type=-1;type<=256;++type)
    {
        FusionBucketReceiverEffect next{77,88,99};
        const bool accepted=TryGetFusionBucketReceiverEffect(1159,type,150,300,next,true);
        CHECK(accepted==(type==int(FusionEquipmentType::Helmet)));
        CHECK(accepted?(next.replacementKind==1160&&!next.recoverHealth&&!next.sunValue):
            (next.replacementKind==77&&next.recoverHealth==88&&next.sunValue==99));
    }
    FusionBucketReceiverEffect helmet{77,88,99};
    CHECK(!TryGetFusionBucketReceiverEffect(1159,int(FusionEquipmentType::Helmet),150,300,helmet));
    CHECK(helmet.replacementKind==77&&helmet.recoverHealth==88&&helmet.sunValue==99);
    // The middle source-tagged plant must connect both established magnets.
    for(const uint16_t kind:{uint16_t(1209),uint16_t(1211),uint16_t(1314),uint16_t(1315),uint16_t(1489),uint16_t(1490)})
    {
        FusionMagnetGraphNode bridge[]={{1092,0,0},{kind,1,0},{1092,2,0}};
        std::vector<uint32_t> sizes;
        CHECK(TryGetFusionMagnetComponentSizes(bridge,3,sizes));
        CHECK((sizes==std::vector<uint32_t>{3,3,3}));
        bridge[1].live=false;
        CHECK(TryGetFusionMagnetComponentSizes(bridge,3,sizes));
        CHECK((sizes==std::vector<uint32_t>{1,0,1}));
    }
    FusionMagnetGraphNode puff[]={{1092,0,0},{1280,1,0},{1092,2,0}};
    std::vector<uint32_t> disconnected;
    CHECK(TryGetFusionMagnetComponentSizes(puff,3,disconnected));
    CHECK((disconnected==std::vector<uint32_t>{1,0,1}));
#undef CHECK
    return failures;
}
