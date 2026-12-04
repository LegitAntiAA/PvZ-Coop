#include "FusionCold41Tests.h"
#include "../../Lawn/Fusion/FusionColdRules.h"
#include "../../Lawn/Fusion/FusionFireRules.h"
#include <cstdio>
#include <limits>
#include <initializer_list>
namespace {
FusionCold41TestResult result;
void Check(bool ok,int line){++result.mChecks;if(!ok){++result.mFailures;std::printf("[FAIL] Cold41 line=%d\n",line);}}
#define C(x) Check(!!(x),__LINE__)
bool Same(const LawnFusion::FusionColdState& a,const LawnFusion::FusionColdState& b)
{return a.level==b.level&&a.threshold==b.threshold&&a.chilledTicks==b.chilledTicks&&a.frozenTicks==b.frozenTicks;}
}
FusionCold41TestResult RunFusionCold41Tests(){
 using namespace LawnFusion; result={};
 const FusionColdPolicy ref{},normal{FusionColdSimulation::Source41,false,false},snow{FusionColdSimulation::Source41,true,true};
 const FusionColdState sentinel{37,300,29,17};FusionColdState out=sentinel,state;int damage=99;
 // Source pins: AddfreezeLevel702A80, virtualSetCold696280,
 // SetFreeze6A6960/7108D0, ColdEffect.ctor3EED00. See source-pins.json.
 C(!FusionColdStateValid(0,500,0,0));
 for(int threshold=100;threshold<=1000;threshold+=100){
  C(FusionColdStateValid(0,threshold,0,0,normal.simulation));
  C(FusionColdStateValid(5000,threshold,1499,500,normal.simulation));
  C(FusionColdStateValid(0,threshold,0,0)==(threshold<=400));
 }
 for(int bad:{0,99,101,999,1001,1100})C(!FusionColdStateValid(0,bad,0,0,normal.simulation));
 C(TryAddFusionColdLevels({390,400,0,0},10,out)&&Same(out,{0,400,1400,400}));
 C(TrySetFusionColdSlow({0,100,1400,400},out)&&out.chilledTicks==1000);
 C(TrySetFusionColdFreeze({0,100,17,100},400,out)&&Same(out,{0,100,17,400}));
 C(TrySetFusionColdSlow({0,100,1400,400},out,normal)&&out.chilledTicks==1400);
 C(TrySetFusionColdFreeze({0,100,17,100},400,out,normal)&&Same(out,{0,100,1400,400}));
 C(TrySetFusionColdFreeze({0,100,1490,500},100,out,normal)&&Same(out,{0,100,1490,500}));
 for(int level:{-2,-1,0}){
  C(!FusionColdVirtualCallAllowed(snow,false,level));C(!FusionColdVirtualCallAllowed(snow,true,level));
  C(TrySetFusionColdSlow(sentinel,out,snow,level)&&Same(out,sentinel));
  C(TrySetFusionColdFreeze(sentinel,400,out,snow,level)&&Same(out,sentinel));
 }
 for(int level:{1,2,100}){
  C(FusionColdVirtualCallAllowed(snow,false,level));C(FusionColdVirtualCallAllowed(snow,true,level));
  C(TrySetFusionColdSlow({},out,snow,level)&&Same(out,{0,100,1000,0}));
  C(TrySetFusionColdFreeze({},400,out,snow,level)&&Same(out,{0,100,0,400}));
 }
 C(TrySetFusionColdFreeze({2,100,88,100},400,out,snow,1)&&Same(out,{2,100,88,400}));
 C(TryEndFusionColdFreeze(out,state,normal.simulation)&&Same(state,{0,100,88,0}));
 const FusionColdPolicy independent{FusionColdSimulation::Source41,true,false};
 C(TrySetFusionColdFreeze({},400,out,independent,0)&&Same(out,{0,100,0,400}));
 C(TryAddFusionColdLevels({90,100,0,0},10,out,snow,0)&&Same(out,{0,200,0,0}));
 C(TryAddFusionColdLevels({90,100,0,0},10,out,snow,1)&&Same(out,{0,200,0,400}));
 C(TryPrepareFusionColdHit(15,{90,100,0,0},20,out,damage,snow,0)&&damage==20&&Same(out,{0,200,0,0}));
 C(TryPrepareFusionColdHit(15,{90,100,0,0},20,out,damage,snow,1)&&damage==80&&Same(out,{0,200,0,400}));
 C(TryPrepareFusionColdHit(97,{80,100,0,0},20,out,damage,snow,0)&&damage==40&&Same(out,{0,200,0,0}));
 C(TryPrepareFusionColdHit(97,{80,100,0,0},20,out,damage,snow,1)&&damage==160&&Same(out,{0,200,0,400}));
 C(TryAddFusionColdLevels({999,1000,0,2},1000,out,snow,1)&&Same(out,{1999,1000,0,2}));
 // Ten consecutive real threshold transitions, with thaw between callbacks.
 state={};
 for(int cycle=1;cycle<=12;++cycle){
  const int previous=state.threshold;
  C(TryAddFusionColdLevels(state,previous,out,normal));
  C(out.level==0&&out.threshold==(previous<1000?previous+100:1000)&&out.frozenTicks==400);
  C(TryEndFusionColdFreeze(out,state,normal.simulation));state.chilledTicks=0;
 }
 C(state.threshold==1000);
 C(TryWarmFusionColdState({12,1000,1400,400},out,normal.simulation)&&Same(out,{0,1000,0,0}));
 out=sentinel;C(!TryWarmFusionColdState({12,1000,1400,400},out)&&Same(out,sentinel));
 C(TryGetFusionColdHitDamage(15,20,false,damage)&&damage==20);
 C(TryGetFusionColdHitDamage(15,20,true,damage)&&damage==80);
 // Invalid requests are transactional, including damage overflow after a
 // predicted successful freeze; suppressed Snow freeze can remain in range.
 out=sentinel;damage=99;
 C(!TryPrepareFusionColdHit(15,{90,100,0,0},(std::numeric_limits<int>::max)(),out,damage,normal)&&Same(out,sentinel)&&damage==99);
 C(TryPrepareFusionColdHit(15,{90,100,0,0},(std::numeric_limits<int>::max)(),out,damage,snow,0)&&damage==(std::numeric_limits<int>::max)());
 for(int amount:{0,-1}){out=sentinel;C(!TryAddFusionColdLevels({},amount,out,normal)&&Same(out,sentinel));}
 out=sentinel;C(!TryAddFusionColdLevels({(std::numeric_limits<int>::max)(),100,0,0},1,out,normal)&&Same(out,sentinel));
 C(FusionColdFreezeLimit(normal.simulation)==3000&&FusionColdSlowLimit(normal.simulation)==4000);
 C(FusionColdFreezeLimit(ref.simulation)==500&&FusionColdSlowLimit(ref.simulation)==1500);
 C(TrySetFusionColdFreeze({},3000,out,normal)&&Same(out,{0,100,4000,3000}));
 C(TrySetFusionColdSlow({},out,normal,1,4000)&&Same(out,{0,100,4000,0}));
 for(int ticks:{0,-1,3001}){out=sentinel;C(!TrySetFusionColdFreeze({},ticks,out,normal)&&Same(out,sentinel));}
 for(int ticks:{0,-1,501}){out=sentinel;C(!TrySetFusionColdFreeze({},ticks,out,ref)&&Same(out,sentinel));}
 out=sentinel;C(!TrySetFusionColdSlow({},out,ref,1,1501)&&Same(out,sentinel));
 out=sentinel;C(!TrySetFusionColdSlow({},out,normal,1,4001)&&Same(out,sentinel));
 out=sentinel;damage=99;C(!TryPrepareFusionColdHit(999,{},20,out,damage,normal)&&Same(out,sentinel)&&damage==99);
 out=sentinel;C(!TryEndFusionColdFreeze({0,1000,0,0},out)&&Same(out,sentinel));
 const FusionColdPolicy bad{FusionColdSimulation(9),false,false};out=sentinel;
 C(!TryAddFusionColdLevels({},10,out,bad)&&Same(out,sentinel));
 std::printf("[Cold41] checks=%d failures=%d\n",result.mChecks,result.mFailures);return result;
}
