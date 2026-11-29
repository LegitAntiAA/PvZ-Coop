#include "FusionNpc41ControlTests.h"
#include "../../Lawn/Fusion/FusionColdRules.h"
#include "../../Lawn/Fusion/FusionPoisonRules.h"
#include "../../Lawn/Fusion/FusionGarlicRules.h"
#include "../../Lawn/Fusion/FusionZombieControl41.h"
#include <cstdio>
#include <limits>
#include <initializer_list>
#include <cstdlib>
using namespace LawnFusion;
namespace {
int checks=0,failures=0;
void C(bool v,const char* s){++checks;if(!v){++failures;std::printf("FAIL %s\n",s);}}
bool Same(const FusionColdState& a,const FusionColdState& b)
{return a.level==b.level&&a.threshold==b.threshold&&a.chilledTicks==b.chilledTicks&&a.frozenTicks==b.frozenTicks;}
}
FusionNpc41ControlTestResult RunFusionNpc41ControlTests()
{
 checks=failures=0;
 C(sizeof(kFusionZombieControls41)/sizeof(kFusionZombieControls41[0])==239,"exact239 identities");
 C(FusionZombieControlsSorted41(),"sorted unique lookup");
 for(const auto& row:kFusionZombieControls41){
  C(FindFusionZombieControl41(row.kind)==&row,"every239 source identity finds exact row");
  for(unsigned op=0;op<8;++op){
   const auto p=FusionZombieControlPolicy41(row.kind,static_cast<FusionControlOperation41>(op));
   C(p==row.operations[op],"operation separation");
   if(p==FusionControlVirtual41::Held||p==FusionControlVirtual41::Empty)
    C(!FusionZombieControlAllowed41(p,0,true,false)&&!FusionZombieControlAllowed41(p,999,true,false),"empty/held cannot gain control strength");
  }
 }
 C(FindFusionZombieControl41(0xffff)==nullptr,"unknown ID not base");
 C(FusionZombieControlPolicy41(0,static_cast<FusionControlOperation41>(255))==FusionControlVirtual41::Held,"invalid op held");
 for(int kind:{0,1,2,4,9,41,42}){
  C(FusionZombieBaseButterTarget41(kind,0,false),"ordinary base butter body permits current candidates");
  C(!FusionZombieBaseButterTarget41(kind,0,true),"source beforeDying suppresses even inherited Buttered");
  for(int status:{3,9,10,12,13,14,19,20,22,23,24,44})C(!FusionZombieBaseButterTarget41(kind,status,false),"base butter actual status rejection");
  for(int status:{0,1,2,4,5,6,7,8,11,15,16,17,18,21,25,43,45})C(FusionZombieBaseButterTarget41(kind,status,false),"butter independent from generic Cold/Freeze rejection set");
 }
 for(int kind:{14,16,18,44,46,200,201,222,237,310,311,312,313,314})
  C(!FusionZombieBaseButterTarget41(kind,0,false),"base Buttered actual type exclusions separate from override map");
 for(int kind:{41,42}){
  const auto policy=GetFusionColdPolicy41(kind);FusionColdState s{},out{};
  C(TrySetFusionColdSlow(s,out,policy)&&out.chilledTicks==1000,"Money base Cold despite MC/Poison suppression");
  C(TrySetFusionColdFreeze(s,400,out,policy)&&out.frozenTicks==400&&out.chilledTicks==1400,"Money base Freeze/nested Cold");
  C(TryAddFusionColdLevels({99,100,0,0},1,out,policy)&&out.level==0&&out.threshold==200&&out.frozenTicks==400,"Money AddfreezeLevel actual threshold");
  C(FusionZombieControlAllowed41(FusionZombieControlPolicy41(kind,FusionControlOperation41::Buttered)),"Money base Butter independent");
  C(!FusionZombieControlAllowed41(FusionZombieControlPolicy41(kind,FusionControlOperation41::SetMindControl),100),"Money MC empty even positive");
  FusionPoison41Environment e;e.sourceLevelType=0;e.travelDebuffsKnown=true;FusionPoison41Inputs i;
  C(TryResolveFusionPoison41Inputs(kind,e,i)&&i.addAllowed&&!i.setAllowed,"Money Add/Set Poison distinct");
  FusionPoison41State p{},n{};bool effect=false;
  for(int j=0;j<5;++j){C(TryAddFusionPoison41(p,i,n,effect)&&n.level==j+1&&!effect,"Money five actual untimed stack increments");p=n;}
  C(TryAddFusionPoison41(p,i,n,effect)&&n.level==5&&n.remaining==5.f&&effect,"Money sixth Add direct SetEffect does not call empty SetPoison");
  p=n;C(TrySetFusionPoison41(p,10,i,n,effect)&&n.level==p.level&&n.remaining==p.remaining&&!effect,"Money explicit Set is no-op");
  FusionGarlicNpcPolicy41 g;
  C(TryGetFusionGarlicNpcPolicy41(kind,g)&&g.eat66==FusionGarlicVirtual41::Empty&&g.garliced67==FusionGarlicVirtual41::Empty,"Money Garlic remains empty");
 }
 for(int kind:{55,84,85}){
  const auto p=GetFusionColdPolicy41(kind);FusionColdState s{},n{};
  C(TrySetFusionColdSlow(s,n,p,0)&&Same(s,n),"Snow Cold0 suppresses");
  C(TrySetFusionColdFreeze(s,400,n,p,0)&&Same(s,n),"Snow Freeze0 suppresses");
  C(TrySetFusionColdFreeze(s,400,n,p,1)&&n.frozenTicks==400&&n.chilledTicks==0,"Snow positive Freeze but nested Cold0 suppresses");
 }
 for(const auto& row:kFusionZombieControls41){
  auto p=GetFusionColdPolicy41(row.kind);FusionColdState s{},n{19,200,2,3};const auto sentinel=n;
  if(!p.coldImplemented)C(!TrySetFusionColdSlow(s,n,p)&&Same(n,sentinel),"unknown Cold transaction");
  n=sentinel;if(!p.freezeImplemented)C(!TrySetFusionColdFreeze(s,400,n,p)&&Same(n,sentinel),"unknown Freeze transaction");
  if(p.freezeImplemented&&p.freezeNoop){n=sentinel;C(TryAddFusionColdLevels({99,100,0,0},1,n,p)&&n.threshold==200&&n.level==0&&n.frozenTicks==0,"empty Freeze still advances nonvirtual accumulation");}
 }
 FusionPoison41Environment e;e.sourceLevelType=0;e.travelDebuffsKnown=true;FusionPoison41Inputs i;
 C(TryResolveFusionPoison41Inputs(203,e,i)&&i.addAllowed&&i.setAllowed,"Paper203 ordinary conditional");
 e.travelDebuff1=true;C(TryResolveFusionPoison41Inputs(203,e,i)&&!i.addAllowed&&!i.setAllowed,"Paper203 genuine debuff suppression");
 e.travelDebuff1=false;e.sourceLevelType=10;i.cap=199;C(!TryResolveFusionPoison41Inputs(41,e,i)&&i.cap==199,"nondefault world no fabricated default");
 e.sourceLevelType=0;e.travelDebuff5000=true;C(!TryResolveFusionPoison41Inputs(0,e,i),"unbound mode5000 held");
 e.travelDebuff5000=false;e.ultimate13Active=true;C(!TryResolveFusionPoison41Inputs(0,e,i),"unknown Travel rank held");
 std::printf("NPC41 controls: %d Passed / %d Failed; native NotExecuted\n",checks-failures,failures);
 return {checks,failures};
}
