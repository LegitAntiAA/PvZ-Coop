#include "../../Lawn/Fusion/FusionFriendlyHint377Rules.h"
#include <array>
#include <iostream>
#include <limits>
int RunFusionFriendlyHint377Tests(int& totalChecks)
{
    using LawnFusion::FusionFriendlyHint377;int checks=0,failures=0;
    const auto check=[&](bool ok,const char* why){++checks;if(!ok){++failures;std::cerr<<why<<'\n';}};
    int block=0,other=0;FusionFriendlyHint377 hint;
    check(hint.NeedsScan(0,&block)&&hint.MayHaveFriendly(),"new context unknown");
    hint.Scanned(0,&block,false);
    check(!hint.NeedsScan(0,&block)&&!hint.MayHaveFriendly(),"same-step negative reuse");
    hint.FriendlyAssigned();check(hint.MayHaveFriendly()&&!hint.NeedsScan(0,&block),"same-tick Hypno positive");
    check(hint.NeedsScan(1,&block),"next step refresh");
    hint.Scanned(1,&block,false);hint.FriendlyAssigned();check(hint.MayHaveFriendly(),"friendly birth positive");
    check(hint.MayHaveFriendly(),"false/death/free only retain extra scans");
    hint.Scanned(2,&block,false);check(!hint.MayHaveFriendly(),"next step after free");
    hint.FriendlyAssigned();check(hint.MayHaveFriendly(),"same slot new-generation friendly birth");
    hint.Scanned(2,&block,false);hint.Invalidate();check(hint.NeedsScan(2,&block)&&hint.MayHaveFriendly(),"raw restore same counter");
    hint.Scanned(2,&block,false);check(hint.NeedsScan(2,&other),"changed allocated block");
    hint.Scanned((std::numeric_limits<int>::max)(),&block,false);
    check(hint.NeedsScan((std::numeric_limits<int>::min)(),&block),"counter wrap comparison only");
    hint.Scanned(0,&block,false);hint.FriendlyAssigned();check(hint.MayHaveFriendly(),"counter reuse/pause honors positive");
    std::array<bool,9> flags{};
    for(unsigned mask=0;mask<512;++mask)
    {
        hint.Invalidate();bool any=false;
        for(unsigned i=0;i<flags.size();++i){flags[i]=(mask&(1u<<i))!=0;any|=flags[i];}
        check(hint.NeedsScan(17,&block),"unknown population scans");
        hint.Scanned(17,&block,any);check(hint.MayHaveFriendly()==any,"fresh proof equals raw allocated flags");
        for(unsigned i=0;i<flags.size();++i)
        {
            const bool before=flags[i];flags[i]=true;hint.FriendlyAssigned();
            check(hint.MayHaveFriendly(),"every same-step gain visible");flags[i]=before;
        }
        hint.Invalidate();any=false;for(auto& value:flags){value=!value;any|=value;}
        check(hint.NeedsScan(17,&block),"raw restore invalidation");
        hint.Scanned(17,&block,any);check(hint.MayHaveFriendly()==any,"postrestore scan correct");
    }
    totalChecks=checks;return failures;
}
