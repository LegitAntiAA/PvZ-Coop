#include "../../Lawn/Fusion/FusionPoisonRules.h"
#include "../../Lawn/Fusion/FusionWorldActors269Rules.h"
#include <cmath>
#include <cstdio>
#include <limits>
#include <initializer_list>
#include "MiasmaPoison41Tests.h"
using namespace LawnFusion;
namespace {int checked=0,failed=0;void Check(bool value,const char* what){++checked;if(!value){++failed;std::printf("FAIL %s\n",what);}}}
MiasmaPoison41TestResult RunMiasmaPoison41Tests()
{
    checked=failed=0;
    FusionPoison41Inputs ordinary;FusionPoison41State p,n;bool set=false,pulse=false;int damage=-1;
    for(int level=0;level<20;++level)for(int ticks:{0,1,250,1000})for(int remaining:{1,37,100})
    {
        FusionPoisonState old{level,ticks,remaining};if(!FusionPoisonStateValid(old))continue;
        Check(TryPromoteFusionPoison41(old,p),"legacy promotion accepts valid existing state");
        Check(p.level==old.level&&p.remaining==float(ticks)/100.f&&p.pulse==(ticks?float(remaining)/100.f:0),"promotion carries level/remaining and active pulse, no clamp/reset");
    }
    Check(TryPromoteFusionPoison41({80,500,37},p)&&p.level==80&&p.remaining==5&&p.pulse==.37f,"legacy80 carried before source operation");
    Check(TrySetFusionPoison41(p,10,ordinary,n,set)&&set&&n.level==30&&n.remaining==15&&n.pulse==.37f,"actual Set then clamp80 to30 extends and preserves pulse");
    p={30,5,.5f};Check(TrySetFusionPoison41(p,10,ordinary,n,set)&&set&&n.level==30&&n.remaining==15&&n.pulse==.5f,"ATCAP30 still extends effect");
    for(int cap:{30,120,10000000})
    {
        auto v=ordinary;v.cap=cap;p={cap,5,.4f};Check(TrySetFusionPoison41(p,10,v,n,set)&&set&&n.level==cap&&n.remaining==15&&n.pulse==.4f,"each source cap extends duration without net increment");
    }
    p={0,0,0};for(int i=0;i<5;++i){Check(TryAddFusionPoison41(p,ordinary,n,set)&&!set&&n.level==i+1&&n.remaining==0&&n.pulse==0,"first5 adds stack with NO timed effect");p=n;}
    Check(TryAddFusionPoison41(p,ordinary,n,set)&&set&&n.level==5&&n.remaining==5&&n.pulse==0,"sixth add creates5s effect with fresh0 pulse");p=n;
    Check(TryStepFusionPoison41(p,.01f,ordinary,n,damage,pulse)&&pulse&&damage==100&&n.level==5&&n.pulse==1,"new effect pulse is immediate, not100ticks later");
    p={5,2,.25f};Check(TryAddFusionPoison41(p,ordinary,n,set)&&set&&n.remaining==7&&n.pulse==.25f&&n.level==5,"level5 adds5s and preserves active pulse");
    p={6,2,.25f};Check(TryAddFusionPoison41(p,ordinary,n,set)&&set&&n.remaining==12&&n.pulse==.25f&&n.level==7,"level6 delegates SetPoison10 on SAME counter");
    auto v=ordinary;v.ultiEmbered=true;p={6,2,.25f};Check(TryAddFusionPoison41(p,v,n,set)&&set&&n.level==8,"ultiEmbered Set adds2 to same counter");
    v=ordinary;v.forceSetOnAdd=true;p={0,0,0};Check(TryAddFusionPoison41(p,v,n,set)&&set&&n.level==1&&n.remaining==10,"Travel13 force branch takes SetPoison");
    v=ordinary;v.effectAccepted=false;p={5,0,0};Check(TryAddFusionPoison41(p,v,n,set)&&!set&&n.level==5&&n.remaining==0,"effect rejection cannot create timed poison");
    p={4,0,0};Check(TryAddFusionPoison41(p,v,n,set)&&!set&&n.level==5&&n.remaining==0,"untimed stack is independent of SetEffect acceptance");
    v=ordinary;v.setAllowed=false;p={6,2,.2f};Check(TryAddFusionPoison41(p,v,n,set)&&!set&&n.level==6&&n.remaining==2&&n.pulse==.2f,"virtual Set suppression preserves state");
    v=ordinary;v.addAllowed=false;p={3,2,.2f};Check(TryAddFusionPoison41(p,v,n,set)&&!set&&n.level==3&&n.remaining==2,"virtual Add suppression preserves state");
    v=ordinary;v.embered=true;p={5,2,0};Check(TryStepFusionPoison41(p,.01f,v,n,damage,pulse)&&pulse&&damage==100&&n.remaining==2&&n.pulse==1,"Ember pauses duration ONLY, not damage pulse");
    v=ordinary;v.damageBoost52=true;p={1,2,0};Check(TryStepFusionPoison41(p,.01f,v,n,damage,pulse)&&pulse&&damage==24,"modifier52 source float factor");
    p={5,.01f,.01f};Check(TryStepFusionPoison41(p,.01f,ordinary,n,damage,pulse)&&pulse&&damage==0&&n.level==0&&n.remaining==0&&n.pulse==0,"expiry OnRemove occurs BEFORE still-due0damage pulse");
    for(float bad:{-1.f,(std::numeric_limits<float>::infinity)(),(std::numeric_limits<float>::quiet_NaN)()})
    {
        n={7,3,.3f};damage=73;pulse=true;Check(!TryStepFusionPoison41({5,1,.5f},bad,ordinary,n,damage,pulse)&&n.level==7&&n.remaining==3&&damage==73&&pulse,"invalid poison delta transactional");
    }
    v=ordinary;v.cap=31;n={7,3,.3f};set=true;Check(!TrySetFusionPoison41({5,1,.5f},10,v,n,set)&&n.level==7&&n.remaining==3&&set,"unknown source cap transaction");
    bool removed=false;p={5,2,.7f};Check(TryWarmFusionPoison41(p,n,removed)&&removed&&n.level==0&&n.remaining==0&&n.pulse==0,"Warm41 removes timed Poison4 entirely");
    p={5,0,0};Check(TryWarmFusionPoison41(p,n,removed)&&!removed&&n.level==5&&n.remaining==0,"Warm41 leaves untimed stacks without Effect4 untouched");
    FusionPoisonState legacy;legacy={5,1,1};FusionPoisonState oldAfter;damage=99;pulse=true;
    Check(TryStepFusionPoison(legacy,oldAfter,damage,pulse)&&!pulse&&damage==0&&oldAfter.level==0,"Reference231 expiry behavior stays unchanged");

    int mirrorTicks=-1,mirrorPulse=-1;
    Check(TryGetFusionPoison41Mirrors({5,0,0},mirrorTicks,mirrorPulse)&&mirrorTicks==0&&mirrorPulse==0,"absent effect zero mirrors; legacy validator must NOT validate41");
    Check(TryGetFusionPoison41Mirrors({5,2.005f,.005f},mirrorTicks,mirrorPulse)&&mirrorTicks==201&&mirrorPulse==1,"canonical mirrors ceil exact float state, no second clock");
    mirrorTicks=71;mirrorPulse=72;Check(!TryGetFusionPoison41Mirrors({5,-1,.5f},mirrorTicks,mirrorPulse)&&mirrorTicks==71&&mirrorPulse==72,"mirror validation transactional");
    p={5,5,0};int pulses=0,total=0;for(int i=0;i<500;++i){Check(TryStepFusionPoison41(p,.01f,ordinary,n,damage,pulse),"actual100Hz poison callback valid");if(pulse){++pulses;total+=damage;}p=n;}
    std::printf("[Poison41 actual500] pulses=%d total=%d level=%d remaining=%.9g pulse=%.9g\n",pulses,total,p.level,p.remaining,p.pulse);
    Check(pulses==5&&total==500&&p.level==0&&p.remaining==0&&p.pulse==0,"actual500 float callbacks:5 pulses, then effect retirement");
    Check(TryStepFusionPoison41(p,.01f,ordinary,n,damage,pulse)&&n.level==0&&n.remaining==0,"retired effect remains inactive on following callback");

    NativeWorld269Miasma41State cloud;cloud.instanceToken=9;NativeWorld269Miasma41State after;
    Check(NativeWorld269Miasma41StateValid(cloud)&&cloud.pulseRemaining==1&&cloud.lifeSeconds==0,"ACTUAL Start copies1; prefab0 is not runtime first pulse");
    Check(TryBeginFusionMiasma41Step(cloud,.01f,true,after,pulse)&&!pulse&&after.pulseRemaining==.99f,"first native step does not pulse immediately");
    cloud.pulseRemaining=.005f;Check(TryBeginFusionMiasma41Step(cloud,.01f,true,after,pulse)&&pulse&&after.pulseRemaining==1,"pulse reset discards overshoot exactly source");
    bool retire=false;cloud.lifeSeconds=5;Check(TryFinishFusionMiasma41Step(cloud,1,true,false,after,retire)&&!retire&&after.lifeSeconds==6,"life equality6 survives");
    cloud.lifeSeconds=6;Check(TryFinishFusionMiasma41Step(cloud,.01f,true,false,after,retire)&&retire&&after.lifeSeconds>6,"strict greater than6 retires");
    cloud.lifeSeconds=5;Check(TryFinishFusionMiasma41Step(cloud,1,true,true,after,retire)&&!retire&&after.lifeSeconds==5,"244 early whole-Update return skips life increment");
    cloud.pulseRemaining=.005f;Check(TryBeginFusionMiasma41Step(cloud,.01f,true,after,pulse)&&pulse&&after.pulseRemaining==1,"244 source case still consumes/reset pulse BEFORE its return");
    Check(TryBeginFusionMiasma41Step(cloud,.5f,false,after,pulse)&&!pulse&&after.pulseRemaining==cloud.pulseRemaining,"GameState pause holds pulse");
    Check(TryFinishFusionMiasma41Step(cloud,.5f,false,false,after,retire)&&!retire&&after.lifeSeconds==cloud.lifeSeconds,"GameState pause holds life");
    for(int status=-2;status<50;++status)
    {
        bool expected=true;
        if(status>=3&&status<=13)expected=status==4||status==5||status==6||status==8||status==11;
        else if(status>=16&&status<=24)expected=status==17||status==18||status==19||status==22;
        else expected=status!=44;
        Check(FusionMiasma41StatusAllowed(status)==expected,"literal InLandStatus case matrix");
    }
    Check(FusionMiasma41PlantWeight(1385)==1&&FusionMiasma41PlantWeight(1386)==2&&FusionMiasma41PlantWeight(1387)==3&&FusionMiasma41PlantWeight(1388)==4&&FusionMiasma41PlantWeight(1328)==3,"all5 genuine row contributor weights");
    Check(FusionMiasma41PlantWeight(177)==0&&FusionMiasma41PlantWeight(0)==0,"payload/ordinary plant is not an invented contributor");
    cloud.instanceToken=0;after.instanceToken=77;pulse=true;Check(!TryBeginFusionMiasma41Step(cloud,.01f,true,after,pulse)&&after.instanceToken==77&&pulse,"invalid Miasma token transactional");
    std::printf("[Miasma/Poison41] checks=%d failures=%d nativeRuntime=NotExecuted\n",checked,failed);return {checked,failed};
}
#ifdef MIASMA41_STANDALONE
int main(){return RunMiasmaPoison41Tests().mFailures;}
#endif
