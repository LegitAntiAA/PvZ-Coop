#include "../../Lawn/Fusion/FusionSourceNpc41Birth.h"
#include <cstdio>
#include <limits>
namespace {
using namespace LawnFusion;
int checks=0,failures=0;
void C(bool ok,const char* name){++checks;if(!ok){++failures;std::printf("FAIL %s\n",name);}}
}
int RunMassNpc41CoreTests(int& total){
 checks=failures=0;
 for(int maximum:{1,2,3,270,370,1100,1400,3000,8888}){
  uint8_t stage=0,out=9;const int boundary=maximum/3;
  C(TrySourceNpc41ArmorStage(maximum,maximum,0,out)&&out==0,"fresh full armor");
  if(boundary>0){C(TrySourceNpc41ArmorStage(boundary,maximum,0,out)&&out<2,"strict lower equality");C(TrySourceNpc41ArmorStage(boundary-1,maximum,0,out)&&out==2,"below lower threshold");}
  C(TrySourceNpc41ArmorStage(maximum,maximum,2,out)&&out==2,"healing preserves stage");
  for(int hp=maximum;hp>=0;hp-=(maximum/19+1)){
   C(TrySourceNpc41ArmorStage(hp,maximum,stage,out)&&out>=stage&&out<=2,"monotonic real damage sequence");stage=out;
  }
 }
 uint8_t out=1;
 C(!TrySourceNpc41ArmorStage(-1,370,0,out)&&out==1,"invalid HP transaction");
 C(!TrySourceNpc41ArmorStage(1,0,0,out)&&out==1,"invalid max transaction");
 C(!TrySourceNpc41ArmorStage(1,370,3,out)&&out==1,"invalid stage transaction");
 C(TrySourceNpc41ArmorStage(2000000000,2000000000,0,out)&&out==0,"actual signed32 doubled maximum wrap");
 C(SourceNpc41FlagDropAfterBody(180,270,true,false,0,out)&&out==0,"flag integer threshold equality");
 C(SourceNpc41FlagDropAfterBody(179,270,true,false,0,out)&&out==1,"real nonlethal flag drop");
 C(SourceNpc41FlagDropAfterBody(270,270,true,false,1,out)&&out==1,"flag remains dropped after healing");
 C(SourceNpc41FlagDropAfterBody(0,270,true,true,0,out)&&out==0,"base head loss destroyed flag before derived callback");
 C(SourceNpc41FlagDropAfterBody(179,270,false,false,0,out)&&out==0,"no destroyed flag reference mutation");
 out=1;C(!SourceNpc41FlagDropAfterBody(std::numeric_limits<float>::quiet_NaN(),270,true,false,0,out)&&out==1,"nonfinite flag state transaction");
 for(float draw:{.9f,1.f,1.35f,1.8f}){
  C(SourceNpc41OriginSpeedAfterStart(1,draw)==draw*1.3f,"exact Flag after-base factor");
  C(SourceNpc41OriginSpeedAfterStart(0,draw)==draw&&SourceNpc41OriginSpeedAfterStart(9,draw)==draw,"other source types unchanged");
  for(float factor:{0.f,.5f,1.f}){float rate=-1;C(SourceNpc41FlagAnimationRate(false,draw*1.3f,factor,rate)&&rate==draw*1.3f*factor,"Flag state speed1 uses canonical origin and statuses");}
 }
 float rate=99;C(!SourceNpc41FlagAnimationRate(false,3.f,1,rate)&&rate==99,"origin bound transaction");
 const FusionZombieProfile old{31,1,2,3,4,true,true,true};
 for(const auto& fact:kSourceNpc41BirthFacts){const auto p=ApplySourceNpc41BirthFacts(fact,&old);C(p.kind==fact.kind&&p.maxHealth==fact.body&&p.firstArmor==fact.firstArmor&&p.secondArmor==fact.secondArmor&&p.biteDamage==fact.bite,"actual table source facts");C(p.nativeLocomotion&&p.waterOnly&&p.noAttack,"stats never erase native capability flags");}
 std::printf("MASSNPC41 pure %d Passed / %d Failed; native NotExecuted\n",checks-failures,failures);total+=checks;return failures;
}
