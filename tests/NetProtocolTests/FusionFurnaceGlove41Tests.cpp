#include "../../Lawn/Fusion/FusionNativePlacement.h"
#include "../../Lawn/Fusion/FusionGloveRules.h"
#include <cstdio>
using namespace LawnFusion;
int RunFusionFurnaceGlove41Tests(int& totalChecks) {
 int checks=0,failed=0;auto check=[&](bool b){++checks;if(!b){++failed;std::printf("FAIL FurnaceGlove41 %d\n",checks);}};
 const uint16_t allowed[]={35,1223,1224,1225,1226,1234,1265,1480,1481,1482,1483,5004};
 for(auto k:allowed){check(FusionSourceFlyGlove41Kind(k,true));check(!FusionSourceFlyGlove41Kind(k,false));}
 for(uint16_t k:{0,33,36,211,219,235,241,912,1492,5000,65535})check(!FusionSourceFlyGlove41Kind(k,true));
 const FusionGloveIdentity original{77,0x10077},same{77,0x10077},reused{77,0x20077},other{78,0x10078};
 check(FusionGloveIdentityMatches(original,same));check(!FusionGloveIdentityMatches(original,reused));
 check(!FusionGloveIdentityMatches(original,other));check(!FusionGloveIdentityMatches(original,{}));
 std::array<FusionGloveIdentity,kFusionBankPlayers> holds{};
 check(CanReserveFusionGlove(holds,3,0,original,0));holds[0]=original;
 check(!CanReserveFusionGlove(holds,3,1,original,0)); // Reservation remains exclusive.
 check(CanReserveFusionGlove(holds,3,1,other,0));check(!CanReserveFusionGlove(holds,1,1,other,0));
 check(!CanReserveFusionGlove(holds,3,1,other,1));
 // Only actual removal stops the owner-bound award; pickup/cancel/move are
 // deliberately absent from the pure award clock API (no reset operation).
 SourceFurnace41State state,next;bool due=false;check(TryStartSourceFurnace41Award(1223,state,10,next));state=next;
 check(TryStepSourceFurnace41Award(1223,state,11,.75f,next,due)&&!due);state=next;
 check(TryStepSourceFurnace41Award(1223,state,12,.25f,next,due)&&due&&next.awardElapsed==0.f);
 std::printf("FurnaceGlove41 pure checks=%d failed=%d NativeRuntimeNotExecuted\n",checks,failed);totalChecks+=checks;return failed;
}
