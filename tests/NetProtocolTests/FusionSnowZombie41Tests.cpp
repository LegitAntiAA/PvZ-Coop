#include "FusionSnowZombie41Tests.h"
#include "../../Lawn/Fusion/FusionZombieRules.h"
#include "../../ConstEnums.h"
#include <cstdio>
#include <limits>
#include <initializer_list>
namespace {
FusionSnowZombie41TestResult result;
void Check(bool ok,int line){++result.mChecks;if(!ok){++result.mFailures;std::printf("[FAIL] Snow41 line=%d\n",line);}}
#define C(x) Check(!!(x),__LINE__)
bool Same(const LawnFusion::FusionSnowArmorStep41&a,const LawnFusion::FusionSnowArmorStep41&b){return a.health==b.health&&a.excess==b.excess&&a.appearance==b.appearance&&a.broken==b.broken&&a.fall==b.fall;}
}
FusionSnowZombie41TestResult RunFusionSnowZombie41Tests(){
 using namespace LawnFusion;result={};
 for(uint16_t kind:{uint16_t(55),uint16_t(84),uint16_t(85)}){
  C(IsFusionSnowZombie41Kind(kind));const auto*p=FindFusionZombieProfile(kind);C(p&&p->maxHealth==270&&p->biteDamage==50&&!p->nativeLocomotion&&!p->waterOnly&&!p->noAttack);
  C(p&&p->firstArmor==(kind==55?370:kind==85?1100:0)&&p->secondArmor==0);
  FusionZombieSpawn spawn;C(TryPrepareFusionZombieSpawn(kind,2,.9f,spawn)&&spawn.kind==kind&&spawn.maxHealth==270&&!spawn.walk2);
  C(TryPrepareFusionZombieSpawn(kind,2,1.8f,spawn)&&spawn.walk2);
  const int cap=kind==55?2:kind==85?5:0;
  for(int code=0;code<256;++code){
   C(FusionSnowZombie41AppearanceValid(kind,uint8_t(code))==(code<=cap));uint8_t stage=99;bool hidden=true;
   const bool valid=TryDecodeFusionSnowZombie41Appearance(kind,uint8_t(code),stage,hidden);C(valid==(code<=cap));
   if(valid){uint8_t encoded=99;C(TryEncodeFusionSnowZombie41Appearance(kind,stage,hidden,encoded)&&encoded==code);}
   else C(stage==99&&hidden);
  }
 }
 C(!IsFusionSnowZombie41Kind(0));uint8_t code=99;C(!TryEncodeFusionSnowZombie41Appearance(55,1,true,code)&&code==99);
 C(!TryEncodeFusionSnowZombie41Appearance(84,1,false,code)&&code==99);C(!TryEncodeFusionSnowZombie41Appearance(85,3,false,code)&&code==99);
 C(!TryEncodeFusionSnowZombie41Appearance(0,0,false,code)&&code==99);
 FusionSnowArmorStep41 step;
 C(TryStepFusionSnowZombie41Armor(55,300,300,99,0,step)&&step.health==201&&step.appearance==0&&step.broken&&!step.fall);
 C(TryStepFusionSnowZombie41Armor(55,300,300,100,0,step)&&step.health==200&&step.appearance==1);
 C(TryStepFusionSnowZombie41Armor(55,300,300,200,0,step)&&step.health==100&&step.appearance==2);
 C(TryStepFusionSnowZombie41Armor(55,370,370,124,0,step)&&step.health==246&&step.appearance==1);
 C(TryStepFusionSnowZombie41Armor(55,246,370,123,1,step)&&step.health==123&&step.appearance==2);
 C(TryStepFusionSnowZombie41Armor(85,1100,1100,400,0,step)&&step.health==700&&step.appearance==1);
 C(TryStepFusionSnowZombie41Armor(85,700,1100,400,1,step)&&step.health==300&&step.appearance==5);
 // Callback on a genuinely raised HP value must not resurrect outterIce.
 C(TryStepFusionSnowZombie41Armor(85,1100,1100,0,5,step)&&step.health==1100&&step.appearance==3);
 C(TryStepFusionSnowZombie41Armor(85,1100,1100,500,3,step)&&step.health==600&&step.appearance==4);
 C(TryStepFusionSnowZombie41Armor(85,600,1100,600,4,step)&&step.health==0&&step.excess==0&&step.appearance==4&&!step.broken&&step.fall);
 C(TryStepFusionSnowZombie41Armor(85,1100,1100,2200,0,step)&&step.excess==1100&&step.appearance==0&&!step.broken&&step.fall);
 C(TryStepFusionSnowZombie41Armor(55,100,370,101,1,step)&&step.excess==1&&step.appearance==1&&!step.broken&&step.fall);
 const FusionSnowArmorStep41 sentinel{37,19,4,true,true};
 for(uint16_t kind:{uint16_t(55),uint16_t(85)})for(int hp:{1,100,123,124,200,246,247,370,1100,1200})
 for(int damage:{0,1,99,100,370,1100,2200})for(int before=0;before<=(kind==55?2:5);++before){
  C(TryStepFusionSnowZombie41Armor(kind,hp,1100,damage,uint8_t(before),step));
  C(FusionSnowZombie41AppearanceValid(kind,step.appearance));
  if(damage>=hp)C(step.fall&&!step.broken&&step.health==0&&step.excess==damage-hp&&step.appearance==before);
  else{C(step.broken&&!step.fall&&step.health==hp-damage&&step.excess==0);if(kind==85&&before>=3)C(step.appearance>=3);}
 }
 for(int hp:{0,-1}){step=sentinel;C(!TryStepFusionSnowZombie41Armor(55,hp,370,1,0,step)&&Same(step,sentinel));}
 step=sentinel;C(!TryStepFusionSnowZombie41Armor(55,370,0,1,0,step)&&Same(step,sentinel));
 C(!TryStepFusionSnowZombie41Armor(55,370,370,-1,0,step)&&Same(step,sentinel));
 C(!TryStepFusionSnowZombie41Armor(84,1,1,1,0,step)&&Same(step,sentinel));
 C(!TryStepFusionSnowZombie41Armor(85,1100,1100,1,6,step)&&Same(step,sentinel));
 C(!TryStepFusionSnowZombie41Armor(55,370,370,1,3,step)&&Same(step,sentinel));
 C(TryStepFusionSnowZombie41Armor(85,(std::numeric_limits<int>::max)(),(std::numeric_limits<int>::max)(),1,5,step)&&step.appearance==3);
 std::printf("[SnowZombie41] checks=%d failures=%d\n",result.mChecks,result.mFailures);return result;
}
