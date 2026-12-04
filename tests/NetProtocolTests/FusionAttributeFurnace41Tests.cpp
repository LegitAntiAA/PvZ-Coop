#include "../../Lawn/Fusion/FusionAttributeClock41Rules.h"
#include "../../Lawn/Fusion/FusionFurnace41Rules.h"
#include <cstdio>
#include <cmath>
#include <climits>
#include <limits>
#include <cstring>
#include <initializer_list>
using namespace LawnFusion;
namespace {
bool Equal(const SourceAttributeClock41&a,const SourceAttributeClock41&b){return a.ready==b.ready&&a.remaining==b.remaining&&a.maximum==b.maximum&&a.last==b.last&&a.completionPending==b.completionPending&&a.revision==b.revision;}
}
int RunFusionAttributeFurnace41Tests(int& totalChecks){
 unsigned passed=0,failed=0;auto C=[&](bool b,const char* m){if(b)++passed;else{++failed;std::printf("FAIL %s\n",m);}};
 SourceAttributeClock41 initial;C(SourceAttributeClock41Valid(initial),"exact ctor defaults readyfalse");
 auto s=initial;s.ready=true;SourceAttributeClock41 out;out.ready=true;out.remaining=79;auto sentinel=out;SourceAttributeDispatch41 event{true,42};
 C(!TryBeginSourceAttributeStep41(initial,.01f,out,event)&&Equal(out,sentinel)&&event.due&&event.revision==42,"unready begin transactional");
 C(TryAssignSourceAttributeCountdown41(s,3.f,out)&&out.remaining==3.f&&out.maximum==-1&&out.last==0&&!out.revision&&!out.completionPending,"Furnace Awake property setter");s=out;
 C(TryBeginSourceAttributeStep41(s,.5f,out,event)&&!event.due&&out.remaining==2.5f&&out.last==2.5f,"ordinary elapsed decrements source float");s=out;
 C(TryBeginSourceAttributeStep41(s,3.f,out,event)&&event.due&&out.remaining==0&&!out.completionPending&&out.last==2.5f,"callback prefix exact and overshoot discarded");s=out;
 C(TryAssignSourceAttributeCountdown41(s,3.f,out)&&out.remaining==3.f&&!out.revision,"callback source reset");
 C(TryFinishSourceAttributeStep41(out,event,s)&&s.remaining==3.f&&s.last==3.f,"default max-1 preserves explicit callback interval");
 C(TryAssignSourceAttributeCountdown41(s,0.f,out)&&!out.completionPending,"property zero is not public explicitzero pending");
 C(TryBeginSourceAttributeStep41(out,0.f,s,event)&&!event.due,"property zero no new event");
 C(TrySetSourceAttributeClock41(s,0.f,-1.f,out)&&out.completionPending&&out.revision==1,"public exactzero schedules pending event");
 C(TryBeginSourceAttributeStep41(out,0.f,s,event)&&event.due&&!s.completionPending,"pending dispatch evenzero span");
 C(TrySetSourceAttributeClock41(s,2.f,1.f,out)&&out.maximum==2.f&&out.revision==2,"public maximum max(remaining,arg) and reentrant revision");
 C(TryFinishSourceAttributeStep41(out,event,s)&&s.remaining==2.f&&s.revision==2&&s.last==2.f,"callback revision change survives finish");
 s={true,0,0,0,false,0};C(TryAssignSourceAttributeCountdown41(s,3.f,out)&&out.remaining==.0001f,"source PE epsilon exact not .001");
 C(TrySetSourceAttributeClock41(s,3.f,-1.f,out)&&out.remaining==3.f&&out.maximum==0,"public setter deliberately bypasses property reserve");
 s={true,.25f,2.f,.25f,false,5};C(TryBeginSourceAttributeStep41(s,.5f,out,event)&&event.due,"reserve callback due");out.remaining=.3f;
 C(TryFinishSourceAttributeStep41(out,event,s)&&s.remaining==2.f&&s.last==2.f,"unchanged revision reserves maximum after direct callback write");
 s={true,1.f,-1.f,1.f,false,UINT_MAX};C(TrySetSourceAttributeClock41(s,.5f,-1.f,out)&&out.revision==0,"source revision bits wrap without C++ signed UB");
 for(float dt:{0.f,.001f,.01f,.1f,.2f,.5f,1.f,3.f,10.f})for(float rem:{-1.f,0.f,.0001f,.01f,1.f,3.f})for(float max:{-1.f,0.f,1.f,3.f})for(bool pending:{false,true}){
  s={true,rem,max,rem,pending,23};out=sentinel;event={false,0};C(TryBeginSourceAttributeStep41(s,dt,out,event),"finite source clock matrix");C(event.due==(rem>0?rem-dt<=0.f:pending&&rem<=0.f),"source atmostone dispatch boundary");
  if(event.due){auto callback=out;C(TryAssignSourceAttributeCountdown41(callback,3.f,out),"real callback property setter");C(TryFinishSourceAttributeStep41(out,event,s)&&s.last==s.remaining,"finish commits latest source state");}
 }
 for(float bad:{-1.f,std::numeric_limits<float>::infinity(),std::numeric_limits<float>::quiet_NaN()}){s={true,1,-1,1,false,0};out=sentinel;event={true,42};C(!TryBeginSourceAttributeStep41(s,bad,out,event)&&Equal(out,sentinel)&&event.revision==42,"invalid elapsed transactional");}
 const uint16_t kinds[]={1223,1224,1225,1226,1265,1480,1481,1482,1483};
 const uint16_t inputs[]={36,33,37,38,39,40,41,42,43};const int fuels[]={42,34,17,25,17,34,8,51,51};
 for(unsigned i=0;i<9;++i){SourceFurnace41State f,changed;int32_t attributeCount=0;const auto* p=FindSourceFurnace41Profile(kinds[i]);C(p&&TryInitSourceFurnace41(kinds[i],f,attributeCount)&&attributeCount==60&&f.consumedIngredient==-1&&!f.awardActive,"raw advanced Awake no fake award");
  uint16_t k=0;int32_t count=0;C(TryGetSourceFurnace41Mix(inputs[i],k)&&k==kinds[i]&&TryGetSourceFurnace41MixedFuel(inputs[i],count)&&count==fuels[i],"source dedicated mapping/f32 .34 truncation");
  SourceFurnaceFuelPlan41 plan;C(TryPlanSourceFurnace41Fuel(kinds[i],f,attributeCount,false,0,plan)&&plan.action==SourceFurnaceFuel41::Keep&&plan.fuel==59,"source decrement once per3s callback");
  attributeCount=1;C(TryPlanSourceFurnace41Fuel(kinds[i],f,attributeCount,true,INT_MAX,plan)&&plan.action==SourceFurnaceFuel41::Revert,"raw absent ingredient never refills");
  f.consumedIngredient=inputs[i];C(TryPlanSourceFurnace41Fuel(kinds[i],f,attributeCount,true,p->ingredientSunCost,plan)&&plan.action==SourceFurnaceFuel41::Refill&&plan.fuel==fuels[i]&&plan.sunCost==p->ingredientSunCost,"real sharedSUN debit then exact fuel refills");
  C(TryPlanSourceFurnace41Fuel(kinds[i],f,attributeCount,true,p->ingredientSunCost-1,plan)&&plan.action==SourceFurnaceFuel41::Revert,"insufficient wallet reverts");
  C(TryPlanSourceFurnace41Fuel(kinds[i],f,attributeCount,false,INT_MAX,plan)&&plan.action==SourceFurnaceFuel41::Revert,"no SuperFurnace class no refills");
  C(TryStartSourceFurnace41Award(kinds[i],f,77,changed)&&changed.awardActive&&changed.awardElapsed==0.f,"genuine successful mix starts coroutine canonical clock");f=changed;bool due=true;
  C(TryStepSourceFurnace41Award(kinds[i],f,77,.75f,changed,due)&&!due&&changed.awardElapsed==0.f,"source Delay initialframe skip");
  C(TryStepSourceFurnace41Award(kinds[i],changed,78,.75f,f,due)&&!due&&f.awardElapsed==.75f,"source elapsed ADD independent of attributeclock");
  C(TryStepSourceFurnace41Award(kinds[i],f,79,.75f,changed,due)&&due&&changed.awardElapsed==0.f&&changed.awardInitialNativeTick==79,"one emission then fresh delay no overshoot carry");
  C(TryStepSourceFurnace41Award(kinds[i],changed,79,.75f,f,due)&&!due&&f.awardElapsed==0.f,"newdelay sameframe no duplicate emission");
  for(int dc=-3;dc<=3;++dc)for(int dr=-3;dr<=3;++dr)C(SourceFurnace41HeatCell(kinds[i],dc,dr,false)==(std::abs(dc)<=1&&std::abs(dr)<=1),"advanced source3x3 exact inclusive cells");
 }
 for(int dc=-3;dc<=3;++dc)for(int dr=-3;dr<=3;++dr)C(SourceFurnace41HeatCell(35,dc,dr,false)==(!dc&&!dr),"ordinary base GetResult61false samecell");
 C(SourceFurnace41HeatCell(35,1,1,true)&&!SourceFurnace41HeatCell(35,2,0,true),"actual Snow61 expands only1cell");
 uint16_t special=0;C(TryGetSourceFurnace41Mix(1227,special)&&special==1234,"actual LotusAloes mix keeps SuperFurnace identity");
 const auto* super=FindSourceFurnace41Profile(special);
 C(super&&super->advanced&&super->ingredient==1227&&super->ingredientSunCost==125,"joined1234 retains real parent ingredient profile");
 const auto* ultimate=FindSourceFurnace41Profile(5004);
 C(ultimate&&ultimate->advanced&&ultimate->ingredient==-1&&SourceFurnace41StateValid(5004,{}),"joined5004 has own neutral parent state, not an ordinary ingredient alias");
 for(float hp:{0.f,1.f,4.f,270.f,1000.f,2000.f,300000.f}){int32_t damage=0;C(TrySourceFurnace41HeatDamage(hp,damage)&&damage==int(hp*.25f+1.f),"real frozen maximum quarter+1 not static500");}
 int32_t damage=99;C(!TrySourceFurnace41HeatDamage(-1,damage)&&damage==99,"negative maximum transactional");C(!TrySourceFurnace41HeatDamage(std::numeric_limits<float>::infinity(),damage)&&damage==99,"invalid maximum transactional");
 SourceFurnace41State invalidFurnace,unchanged;unchanged.consumedIngredient=999;
 for(float bad:{-1.f,1.f,std::numeric_limits<float>::infinity(),std::numeric_limits<float>::quiet_NaN()}) {
  invalidFurnace={};invalidFurnace.awardElapsed=bad;bool due=true;
  C(!SourceFurnace41StateValid(1223,invalidFurnace),"invalid award state domain");
  C(!TryStepSourceFurnace41Award(1223,invalidFurnace,11,.01f,unchanged,due)&&unchanged.consumedIngredient==999&&due,"invalid award state transactional");
 }
 SourceFurnace41State wrap,wrapped;C(TryStartSourceFurnace41Award(1223,wrap,UINT_MAX,wrapped),"award native anchor full uint32");
 bool wrappedDue=true;C(TryStepSourceFurnace41Award(1223,wrapped,0,.01f,wrap,wrappedDue)&&!wrappedDue&&wrap.awardElapsed==.01f,"award tick wrap skips only exact initial tick");
 for(int negative:{-1,INT_MIN}){SourceFurnaceFuelPlan41 plan;plan.fuel=777;C(!TryPlanSourceFurnace41Fuel(1223,{},negative,true,999,plan)&&plan.fuel==777,"invalid negative fuel transactional");}
 C(!SourceFurnace41StateValid(0,{}),"no unrelated actor profile");
 invalidFurnace={};invalidFurnace.consumedIngredient=33;C(!SourceFurnace41StateValid(1223,invalidFurnace),"wrong actual consumed ingredient domain");
 invalidFurnace={};invalidFurnace.awardActive=true;C(!SourceFurnace41StateValid(35,invalidFurnace),"raw base cannot own mixed award");
 s={true,1,-1,1,false,0};s.last=std::numeric_limits<float>::quiet_NaN();out=sentinel;event={true,42};C(!TryBeginSourceAttributeStep41(s,.01f,out,event)&&Equal(out,sentinel)&&event.revision==42,"invalid source last transactional");
 std::printf("AttributeClock41 + Furnace41 pure: %u Passed / %u Failed; NativeRuntime NotExecuted\n",passed,failed);totalChecks+=int(passed+failed);return int(failed);
}
