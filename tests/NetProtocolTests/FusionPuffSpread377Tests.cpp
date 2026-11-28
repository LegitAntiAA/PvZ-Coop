#include "../../Lawn/Fusion/FusionPuffSpread377Rules.h"
#include <cstdio>
#include <initializer_list>

int RunFusionPuffSpread377Tests(int& totalChecks)
{
    using namespace LawnFusion;
    int checks=0,failures=0;
    const auto check=[&](bool valid,const char* name)
    {++checks;if(!valid){++failures;std::printf("FAIL puff-spread377 %s\n",name);}};
    const FusionPuffSpread377Offset fume[][6]={
        {{1,0}},{{1,0},{1,0},{2,0}},{{1,0},{1,0},{1,0},{2,0},{2,0},{3,0}}};
    const FusionPuffSpread377Offset scaredy[][6]={
        {{1,0}},{{1,0},{0,1},{0,-1}},{{1,0},{1,0},{0,1},{0,-1},{0,1},{0,-1}}};
    for(uint16_t incoming:{7,9})for(std::size_t oldCount=1;oldCount<=3;++oldCount)
    {
        FusionPuffSpread377Plan plan;
        check(TryPlanFusionPuffSpread377(6,incoming,oldCount,plan),"source operation admitted");
        const std::size_t expectedCount=oldCount*(oldCount+1)/2;
        check(plan.count==expectedCount,"source child attempt count");
        const auto* expected=incoming==7?fume[oldCount-1]:scaredy[oldCount-1];
        for(std::size_t i=0;i<expectedCount;++i)
            check(plan.children[i].column==expected[i].column&&plan.children[i].row==expected[i].row,
                "source ordered child offset");
    }
    FusionPuffSpread377Plan unchanged;unchanged.count=5;unchanged.children[0]={8,9};
    for(uint16_t existing:{7,9,908})
        check(!TryPlanFusionPuffSpread377(existing,6,1,unchanged),"reverse or hybrid parent rejected");
    for(uint16_t incoming:{0,1,6,908})
        check(!TryPlanFusionPuffSpread377(6,incoming,1,unchanged),"ordinary recipes unaffected");
    for(std::size_t count:{std::size_t(0),std::size_t(4),std::size_t(-1)})
        check(!TryPlanFusionPuffSpread377(6,9,count,unchanged),"invalid recipient count rejected");
    check(unchanged.count==5&&unchanged.children[0].column==8&&unchanged.children[0].row==9,
        "rejection leaves output untouched");
    totalChecks+=checks;
    std::printf("FusionPuffSpread377: passed=%d failed=%d\n",checks-failures,failures);return failures;
}
#ifdef FUSION_PUFF_SPREAD377_STANDALONE
int main(){int checks=0;return RunFusionPuffSpread377Tests(checks)?1:0;}
#endif
