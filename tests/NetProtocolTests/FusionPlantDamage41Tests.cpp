#include "../../Lawn/Fusion/FusionPlantDamage41Rules.h"
#include "../../Lawn/Fusion/FusionPlantTags41.h"
#include "../../Lawn/Fusion/FusionPlantDamage41Initial.h"
#include <cstdio>
#include <vector>
using namespace LawnFusion;
int RunFusionPlantDamage41Tests(int& totalChecks){int checks=0,failed=0;auto check=[&](bool v){++checks;if(!v){++failed;std::printf("FAIL check=%d\n",checks);}};
 SourcePlantDamage41Facts f;f.health=f.maximum=300;int value=-77;std::size_t used=99;
 for(int raw=0;raw<=10000;++raw){check(TrySourcePlantGetDamage41(raw,f,{},value,used));check(value==(raw?raw:1)&&used==0);}
 f.advanced1015=f.isConnected=true;check(TrySourcePlantGetDamage41(151,f,{},value,used)&&value==75);f={};f.health=f.maximum=300;
 f.shield=10;check(TrySourcePlantGetDamage41(100,f,{},value,used)&&value==80);f.shield=0;
 f.timer6=true;check(TrySourcePlantGetDamage41(100,f,{},value,used)&&value==10);f.timer6=false;
 f.potKind=1311;check(TrySourcePlantGetDamage41(100,f,{},value,used)&&value==80);f.potKind=-1;
 f.jigsaw3=true;check(TrySourcePlantGetDamage41(100,f,{},value,used)&&value==85);f.jigsaw3=false;
 f.health=90;f.lowHealthBuff29=true;check(TrySourcePlantGetDamage41(100,f,{},value,used)&&value==100);f.health=89;
 check(TrySourcePlantGetDamage41(100,f,{},value,used)&&value==50);f={};f.health=f.maximum=300;
 f.ultimate2000=true;f.ultimate2000Level=0;float r0[]={.1f};check(TrySourcePlantGetDamage41(100,f,r0,value,used)&&value==100&&used==1);
 f.ultimate2000Level=1;check(TrySourcePlantGetDamage41(100,f,r0,value,used)&&value==1&&used==1);
 float r1[]={.3f};check(TrySourcePlantGetDamage41(100,f,r1,value,used)&&value==100&&used==1);
 f.advanced4006=true;float r2[]={.4f,.1f};check(TrySourcePlantGetDamage41(100,f,r2,value,used)&&value==1&&used==2);
 float r3[]={.4f,.2f};check(TrySourcePlantGetDamage41(100,f,r3,value,used)&&value==100&&used==2);
 value=-77;used=99;check(!TrySourcePlantGetDamage41(100,f,std::span<const float>(r2,1),value,used)&&value==-77&&used==99);
 f={};f.health=100;f.maximum=1000;f.shield=1;f.defence=1.2f;f.timer6=f.lowHealthBuff29=f.aura212=f.jigsaw3=f.timer1=f.doubleDamage=f.debuff1012=f.hasEffect101=true;f.potKind=1311;f.effect101=.25f;f.travelReduction=.1f;
 check(TrySourcePlantGetDamage41(200,f,{},value,used)&&value==6);
 f={};f.health=f.maximum=300;f.hasEffect101=true;f.effect101=-2;check(TrySourcePlantGetDamage41(100,f,{},value,used)&&value==1);
 f={};f.health=f.maximum=300;f.travelReduction=1;check(TrySourcePlantGetDamage41(100,f,{},value,used)&&value==1);
 check(PlantDamageSourceInt32(2147483648.0f)==(std::numeric_limits<int>::min)());
 check(PlantDamageSourceInt32(2147483520.0f)==2147483520);check(PlantDamageSourceInt32(1.99f)==1);
 f={};f.health=f.maximum=300;check(TrySourcePlantGetDamage41(-100,f,{},value,used)&&value==1);

 SourcePlantDamage41State state,next;bool expired=true;
 check(SourcePlantDamage41StateValid(state));
 next.defence=2;auto sentinel=next;
 check(!TryStepSourcePlantTimers41(state,.01f,next,expired)&&next==sentinel&&expired);
 state.ready=true;state.timers={0,.01f,0,.005f,.02f,0,1.f,0};
 check(TryStepSourcePlantTimers41(state,.01f,next,expired)&&expired&&next.timers[3]==0&&next.timers[1]==0&&next.timers[4]==.01f);
 check(TryStepSourcePlantTimers41(next,0,state,expired)&&!expired&&state==next);
 sentinel=next;check(!TryStepSourcePlantTimers41(state,-1,next,expired)&&next==sentinel);
 state.timers[0]=std::numeric_limits<float>::quiet_NaN();check(!SourcePlantDamage41StateValid(state));state.timers[0]=0;
 state.shield=-1;check(!SourcePlantDamage41StateValid(state));state.shield=0;
 state.effect101=1;check(!SourcePlantDamage41StateValid(state));state.hasEffect101=true;check(SourcePlantDamage41StateValid(state));
 check(SourcePlantDamage41Subtract(100,101)==-1);
 check(SourcePlantDamage41Subtract((std::numeric_limits<int>::min)(),1)==(std::numeric_limits<int>::max)());
 using namespace Source41Generated;
 uint32_t tags=0x123u;
 check(!TryGetPlantTags41(246,tags)&&tags==0x123u);
 check(!TryGetPlantTags41(247,tags)&&tags==0x123u);
 check(TryGetPlantTags41(3,tags)&&tags==Tag41_nutPlant);
 check(TryGetPlantTags41(6,tags)&&tags==Tag41_puffPlant);
 check(TryGetPlantTags41(4001,tags)&&tags==(Tag41_icePlant|Tag41_snowPlant));
 tags=Tag41_flyingPlant|Tag41_hardLandPlant|Tag41_snowPlant;
 check(ApplyPlantTags41(3,tags)&&tags==(Tag41_flyingPlant|Tag41_hardLandPlant|Tag41_nutPlant));
 tags=Tag41_firePlant;
 check(ApplyPlantTags41(4001,tags)&&tags==(Tag41_firePlant|Tag41_icePlant|Tag41_snowPlant));
 check(FindPlantDamage41Initial(3)&&FindPlantDamage41Initial(3)->baseGetDamage);
 check(FindPlantDamage41Initial(1261)&&!FindPlantDamage41Initial(1261)->baseGetDamage);
 check(!FindPlantDamage41Initial(246)&&!FindPlantDamage41Initial(247));
 std::printf("PlantDamage41 checks=%d failures=%d\n",checks,failed);totalChecks+=checks;return failed;
}
