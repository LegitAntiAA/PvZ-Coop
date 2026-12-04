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
LawnFusion::FusionColdPolicy BoundVirtual41(uint16_t kind,int status,bool beforeDying=false)
{
#ifdef F213_BASELINE_DISPATCH
 // Reproduce the current native adapter: it binds only kind, losing status.
 (void)status;(void)beforeDying;return LawnFusion::GetFusionColdPolicy41(kind);
#else
 return LawnFusion::GetFusionColdPolicy41(kind,status,beforeDying);
#endif
}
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
 C(FusionColdFreezeRequestLimit(normal.simulation)==3000&&FusionColdSlowRequestLimit(normal.simulation)==4000);
 C(FusionColdFreezeLimit(normal.simulation)==4125&&FusionColdSlowLimit(normal.simulation)==5125);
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
 // Actual effective-RVA regressions. Expected results are source call chains,
 // not values copied from the native adapter or its policies.
 for(uint16_t kind:{25,29,119,250}){
  const auto flying=BoundVirtual41(kind,10);
  C(TrySetFusionColdFreeze({},400,out,flying)&&Same(out,{0,100,1400,0}));
  C(TrySetFusionColdFreeze({7,300,1900,200},100,out,flying)&&Same(out,{7,300,1900,200}));
  C(TryAddFusionColdLevels({99,100,0,0},1,out,flying)&&Same(out,{0,200,1400,0}));
  C(TrySetFusionColdFreeze({},400,out,BoundVirtual41(kind,0))&&Same(out,{0,100,1400,400}));
  C(TrySetFusionColdFreeze(sentinel,400,out,BoundVirtual41(kind,1))&&Same(out,sentinel));
 }
 for(uint16_t kind:{15,203,223,242,300,301,302}){
  const auto reading=BoundVirtual41(kind,5);
  C(TrySetFusionColdFreeze(sentinel,400,out,reading,99)&&Same(out,sentinel));
  C(TryAddFusionColdLevels({99,100,0,0},1,out,reading,99)&&Same(out,{0,200,0,0}));
  C(TrySetFusionColdFreeze({},400,out,BoundVirtual41(kind,0),99)&&Same(out,{0,100,1400,400}));
  C(TrySetFusionColdSlow({},out,reading,0,400)&&Same(out,{0,100,400,0})); // Only Freeze is status5-guarded.
 }
 for(uint16_t kind:{37,235}){
  C(TrySetFusionColdFreeze({},400,out,BoundVirtual41(kind,0))&&Same(out,{0,100,1400,400}));
  for(int status:{1,3,5,9,10,12,13,16})
   C(TrySetFusionColdFreeze({},400,out,BoundVirtual41(kind,status))&&Same(out,{0,100,1400,0}));
 }
 for(uint16_t kind:{26,205,206})for(int status:{0,1,10,12,13})
  C(TrySetFusionColdFreeze({},400,out,BoundVirtual41(kind,status))&&Same(out,{0,100,1400,0}));
 for(uint16_t kind:{32,34,209,324,325,326}){
  C(TrySetFusionColdFreeze({},400,out,BoundVirtual41(kind,0,false))&&Same(out,{0,100,1400,400}));
  C(TrySetFusionColdFreeze({},400,out,BoundVirtual41(kind,0,true))&&Same(out,{0,100,1500,0}));
  for(int status:{1,3,5,10,12,13})
   C(TrySetFusionColdFreeze({},100,out,BoundVirtual41(kind,status))&&Same(out,{0,100,1500,0}));
 }
 for(int status:{1,12,13})
  C(TrySetFusionColdFreeze(sentinel,400,out,BoundVirtual41(0,status))&&Same(out,sentinel));
 for(int status:{3,9,10,16})
  C(TrySetFusionColdFreeze({},400,out,BoundVirtual41(0,status))&&Same(out,{0,100,1000,0}));
 C(TrySetFusionColdSlow({},out,BoundVirtual41(28,12))&&Same(out,{}));
 C(TrySetFusionColdFreeze({},400,out,BoundVirtual41(28,12))&&Same(out,{}));
 C(TrySetFusionColdFreeze({},400,out,BoundVirtual41(213,16))&&Same(out,{}));
 for(uint16_t kind:{44,46,221})
  C(TrySetFusionColdFreeze({},400,out,BoundVirtual41(kind,5))&&Same(out,{}));
 for(uint16_t kind:{44,46})C(TrySetFusionColdSlow({},out,BoundVirtual41(kind,5))&&Same(out,{}));
 for(uint16_t kind:{43,212}){
  C(TrySetFusionColdSlow({},out,BoundVirtual41(kind,0),0,1000)&&Same(out,{0,100,500,0}));
  C(TrySetFusionColdFreeze({},400,out,BoundVirtual41(kind,0))&&Same(out,{0,100,600,200}));
  C(TryAddFusionColdLevels({99,100,0,0},1,out,BoundVirtual41(kind,0))&&Same(out,{0,200,600,200}));
  C(TrySetFusionColdFreeze({},101,out,BoundVirtual41(kind,0))&&Same(out,{0,100,526,51}));
 }
 for(uint16_t kind:{97,98})for(int level:{-2,-1,0,1,2}){
  C(TrySetFusionColdSlow({},out,BoundVirtual41(kind,0),level)&&Same(out,{0,100,level==0?0:1000,0}));
  C(TrySetFusionColdFreeze({},400,out,BoundVirtual41(kind,0),level)&&Same(out,{0,100,0,level==0?0:400}));
 }
 for(auto policy:{BoundVirtual41(250,10),BoundVirtual41(223,5),BoundVirtual41(32,0,true)}){
  for(int ticks:{-1,0,3001}){out=sentinel;C(!TrySetFusionColdFreeze({},ticks,out,policy)&&Same(out,sentinel));}
  out=sentinel;C(!TryAddFusionColdLevels({(std::numeric_limits<int>::max)(),100,0,0},1,out,policy)&&Same(out,sentinel));
 }
 // Base source world tails: Zombie.SetFreeze7108D0, actual222 root-radius,
 // UltiEmbered(+148), StarAdvanture.GetResult(17,First). No Travel1011 world.
 for(bool ulti:{false,true})for(bool star:{false,true}){
  const auto bound=BindFusionColdWorld41(normal,false,ulti,star);
  const int maximum=ulti?(star?4125:3750):(star?3300:3000);
  C(TrySetFusionColdFreeze({},3000,out,bound)&&Same(out,{0,100,maximum+1000,maximum}));
  out=sentinel;C(!TrySetFusionColdFreeze({},3001,out,bound)&&Same(out,sentinel));
  out=sentinel;C(!TrySetFusionColdFreeze({},4125,out,bound)&&Same(out,sentinel));
  C(TrySetFusionColdSlow({},out,bound,0,4000)&&out.chilledTicks==4000); // No Freeze multipliers on direct Cold.
  out=sentinel;C(!TrySetFusionColdSlow({},out,bound,0,4001)&&Same(out,sentinel));
 }
 const auto maximumWorld=BindFusionColdWorld41(normal,false,true,true);
 C(TrySetFusionColdFreeze({31,100,5125,4125},1,out,maximumWorld)&&Same(out,{31,100,5125,4125}));
 C(FusionColdStateValid(0,100,5125,4125,normal.simulation));
 C(!FusionColdStateValid(0,100,5126,4125,normal.simulation));
 C(!FusionColdStateValid(0,100,5125,4126,normal.simulation));
 C(!FusionColdStateValid(0,100,1501,0,ref.simulation));
 C(!FusionColdStateValid(0,100,0,501,ref.simulation));
 const auto aura=BindFusionColdWorld41(normal,true,true,true);
 C(TrySetFusionColdFreeze(sentinel,3000,out,aura)&&Same(out,sentinel));
 C(TrySetFusionColdSlow(sentinel,out,aura)&&Same(out,sentinel));
 C(TryAddFusionColdLevels({99,100,0,0},1,out,aura)&&Same(out,{0,200,0,0}));
 for(int status:{1,12,13})
  C(TrySetFusionColdFreeze(sentinel,3000,out,BindFusionColdWorld41(BoundVirtual41(0,status),false,true,true))&&Same(out,sentinel));
 for(int status:{3,9,10,16})
  C(TrySetFusionColdFreeze({},3000,out,BindFusionColdWorld41(BoundVirtual41(0,status),false,true,true))&&Same(out,{0,100,1000,0}));
 C(TrySetFusionColdFreeze({},3000,out,BindFusionColdWorld41(BoundVirtual41(250,10),false,true,true))&&Same(out,{0,100,4000,0}));
 C(TrySetFusionColdFreeze({},3000,out,BindFusionColdWorld41(BoundVirtual41(43,0),false,true,true))&&Same(out,{0,100,1532,2063}));
 const auto drown=BindFusionColdWorld41(BoundVirtual41(216,0),false,true,true);
 out=sentinel;C(!TrySetFusionColdSlow({},out,drown,0,4001)&&Same(out,sentinel)); // fromFreeze forwarding is no request-cap bypass.
 C(TrySetFusionColdFreeze({},3000,out,drown)&&Same(out,{0,100,5125,4125}));
 C(TrySetFusionColdFreeze({},500,out,BindFusionColdWorld41(ref,true,true,true))&&Same(out,{0,100,1500,500}));
 C(FusionColdAura222Touches41(0,0,0,2,3.999f,0));
 C(FusionColdAura222Touches41(4,0,0,2,0,0));
 C(!FusionColdAura222Touches41(0,0,0,3,0,0));
 C(!FusionColdAura222Touches41(3,0,0,0,0,0));
 C(!FusionColdAura222Touches41(0,0,0,0,4,0));
 C(!FusionColdAura222Touches41(0,0,0,0,3,3));
 C(!FusionColdAura222Touches41(0,0,0,0,(std::numeric_limits<float>::quiet_NaN)(),0));
 C(!FusionColdAura222Touches41(0,0,0,0,0,(std::numeric_limits<float>::infinity)()));
 for(uint16_t kind:{24,30,253})C(FusionColdOwnFreezeAudio41(kind));
 for(uint16_t kind:{0,25,29,250,255})C(!FusionColdOwnFreezeAudio41(kind));
 std::printf("[Cold41] checks=%d failures=%d\n",result.mChecks,result.mFailures);return result;
}
