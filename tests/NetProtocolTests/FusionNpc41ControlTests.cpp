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
// Independent admitted override oracle. RVAs identify the actual4.1
// methods; Base here means dispatch capability, not unconditional application.
// Stateful native guards/side effects remain separate from this selector test.
struct AdmittedControl41 {uint16_t kind;FusionControlOperation41 operation;};
constexpr AdmittedControl41 admittedControls41[]={
 {132,FusionControlOperation41::SetMindControl}, // BedRockSnowZombie6753D0
 {223,FusionControlOperation41::SetFreeze}, // UltimatePaperZombie689190
 {223,FusionControlOperation41::Buttered}, // UltimatePaperZombie6FBCD0
 {233,FusionControlOperation41::SetCold}, // ArmedGargantuar6744D0
 {233,FusionControlOperation41::SetFreeze}, // ArmedGargantuar6746D0
 {233,FusionControlOperation41::Buttered}, // ArmedGargantuar674100
 {233,FusionControlOperation41::AddPoisonLevel}, // ArmedGargantuar673E00
 {233,FusionControlOperation41::SetPoison}, // ArmedGargantuar674710
 {241,FusionControlOperation41::SetCold}, // GoldGargantuar692540
 {241,FusionControlOperation41::SetFreeze}, // GoldGargantuar692580
 {241,FusionControlOperation41::Buttered}, // GoldGargantuar692110
 {241,FusionControlOperation41::AddPoisonLevel}, // GoldGargantuar691500
 {241,FusionControlOperation41::SetPoison}, // GoldGargantuar6925C0
 {250,FusionControlOperation41::SetFreeze}, // BalloonZombie674F80
 {251,FusionControlOperation41::Buttered}, // BlackHorse676990
 {333,FusionControlOperation41::SetCold}, // DrownCatapultZombie684EE0
 {333,FusionControlOperation41::SetFreeze}, // DrownCatapultZombie684F30
 {333,FusionControlOperation41::Buttered}, // DrownCatapultZombie6848A0
 {334,FusionControlOperation41::SetCold}, // DrownCatapultZombie684EE0
 {334,FusionControlOperation41::SetFreeze}, // DrownCatapultZombie684F30
 {334,FusionControlOperation41::Buttered}, // DrownCatapultZombie6848A0
 {335,FusionControlOperation41::SetCold}, // DrownCatapultZombie684EE0
 {335,FusionControlOperation41::SetFreeze}, // DrownCatapultZombie684F30
 {335,FusionControlOperation41::Buttered}, // DrownCatapultZombie6848A0
};
bool AdmittedOverride41(uint16_t kind,FusionControlOperation41 operation)
{
 for(const auto& row:admittedControls41)if(row.kind==kind&&row.operation==operation)return true;
 return false;
}
bool Same(const FusionColdState& a,const FusionColdState& b)
{return a.level==b.level&&a.threshold==b.threshold&&a.chilledTicks==b.chilledTicks&&a.frozenTicks==b.frozenTicks;}
}
FusionNpc41ControlTestResult RunFusionNpc41ControlTests()
{
 checks=failures=0;
 C(sizeof(kFusionZombieControls41)/sizeof(kFusionZombieControls41[0])==239,"exact239 identities");
 C(FusionZombieControlsSorted41(),"sorted unique lookup");
 C(sizeof(admittedControls41)/sizeof(admittedControls41[0])==24,"exact source-backed admitted override pairs");
 for(const auto& override:admittedControls41){
  const auto* row=FindFusionZombieControl41(override.kind);
  C(row&&row->operations[unsigned(override.operation)]==FusionControlVirtual41::Held,"source special virtual remains explicit in raw table");
  C(FusionZombieControlPolicy41(override.kind,override.operation)==FusionControlVirtual41::Base,"admitted virtual receiver resolves independently of old Held marker");
 }
 unsigned resolvedOverrides=0;
 for(const auto& row:kFusionZombieControls41){
  C(FindFusionZombieControl41(row.kind)==&row,"every239 source identity finds exact row");
  for(unsigned op=0;op<8;++op){
   const auto p=FusionZombieControlPolicy41(row.kind,static_cast<FusionControlOperation41>(op));
   const bool admitted=AdmittedOverride41(row.kind,static_cast<FusionControlOperation41>(op));
   if(admitted)++resolvedOverrides;
   C(p==(admitted?FusionControlVirtual41::Base:row.operations[op]),"operation separation with exact admitted overrides");
   if(p==FusionControlVirtual41::Held||p==FusionControlVirtual41::Empty)
    C(!FusionZombieControlAllowed41(p,0,true,false)&&!FusionZombieControlAllowed41(p,999,true,false),"empty/held cannot gain control strength");
  }
 }
 C(resolvedOverrides==24,"only24 operation pairs differ from original virtual table");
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
