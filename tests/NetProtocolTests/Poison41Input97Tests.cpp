#include "../../Lawn/Fusion/FusionPoisonRules.h"
#include "Poison41Input97Tests.h"
#include <array>
#include <cstdio>
#include <algorithm>
#include <initializer_list>
using namespace LawnFusion;
namespace {int checks=0,failures=0;void Check(bool value,const char* text){++checks;if(!value){++failures;std::printf("FAIL %s\n",text);}}
bool Has(std::initializer_list<int> ids,int kind){return std::find(ids.begin(),ids.end(),kind)!=ids.end();}}
Poison41Input97TestResult RunPoison41Input97Tests()
{
    FusionPoison41Environment e;e.sourceLevelType=0;e.travelDebuffsKnown=true;
    constexpr int ids[]={0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,55,84,85,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,200,201,202,203,204,205,206,207,208,209,210,211,212,213,214,215,216,217,218,219,220,221,222,223,224};
    static_assert(std::size(ids)==97);int adds=0,sets=0;
    for(int id:ids)
    {
        const bool add=!Has({38,39,40,44,46,210,219,222},id);
        const bool set=!Has({38,39,40,41,42,44,46,210,219,222},id);
        FusionPoison41Inputs out;out.cap=120;
        Check(TryResolveFusionPoison41Inputs(uint16_t(id),e,out),"all97 have source-backed ordinary policy, including valid noops");
        Check(out.addAllowed==add&&out.setAllowed==set,"exact effective virtual Add/Set override matrix");
        Check(out.effectAccepted&&out.cap==30&&!out.forceSetOnAdd&&!out.damageBoost52,"ordinary effect/cap from actual source, not hostile/cold-immunity alias");
        adds+=out.addAllowed;sets+=out.setAllowed;
        for(int bits=0;bits<4;++bits)
        {
            auto env=e;env.ultiEmbered=(bits&1)!=0;env.embered=(bits&2)!=0;
            Check(TryResolveFusionPoison41Inputs(uint16_t(id),env,out)&&out.ultiEmbered==env.ultiEmbered&&out.embered==env.embered,"distinct per-generation flags not merged/Jala/scale");
            FusionPoison41State before{5,1,.25f},after;bool applied=false;
            Check(TryAddFusionPoison41(before,out,after,applied)&&after.level==5&&after.remaining==(add?6.f:1.f)&&after.pulse==.25f&&applied==add,"sixth Add directEffect acceptance independent of SetPoison override");
            Check(TrySetFusionPoison41(before,10,out,after,applied)&&after.level==(set?(env.ultiEmbered?7:6):5)&&after.remaining==(set?11.f:1.f)&&after.pulse==.25f&&applied==set,"actual direct Set uses own virtual policy and bonus");
        }
    }
    Check(adds==89&&sets==87,"ordinary97:88base+203 Add,86base+203 Set");
    for(int id:{41,42})
    {
        FusionPoison41Inputs input;Check(TryResolveFusionPoison41Inputs(uint16_t(id),e,input)&&input.addAllowed&&!input.setAllowed,"Money source Add inherited while direct Set noop");
        FusionPoison41State state{},next;bool effect=false;
        for(int i=0;i<6;++i){Check(TryAddFusionPoison41(state,input,next,effect),"real source first-six Add sequence");state=next;}
        Check(state.level==5&&state.remaining==5&&state.pulse==0,"41/42 sixth Add creates PoisonEffect despite directSet immunity");
        int damage=0;bool pulse=false;Check(TryStepFusionPoison41(state,.01f,input,next,damage,pulse)&&pulse&&damage==100,"41/42 genuine resulting pulse is100");
    }
    for(bool debuff:{false,true})
    {
        auto env=e;env.travelDebuff1=debuff;FusionPoison41Inputs out;
        Check(TryResolveFusionPoison41Inputs(203,env,out)&&out.addAllowed==!debuff&&out.setAllowed==!debuff,"PaperCherry203 only source Debuff1 branch suppresses both virtuals");
        Check(TryResolveFusionPoison41Inputs(0,env,out)&&out.addAllowed&&out.setAllowed,"Paper debuff not applied as universal NPC immunity");
    }
    for(int id:{65534,65535})
    {FusionPoison41Inputs out;out.cap=120;Check(!TryResolveFusionPoison41Inputs(uint16_t(id),e,out)&&out.cap==120,"untyped/unported source ID transactionally closed");}
    for(int which=0;which<5;++which)
    {
        auto env=e;if(which==0)env.sourceLevelType=-1;if(which==1)env.sourceLevelType=10;
        if(which==2)env.travelDebuffsKnown=false;if(which==3)env.travelDebuff5000=true;if(which==4)env.ultimate13Active=true;
        FusionPoison41Inputs out;out.cap=120;out.ultiEmbered=true;
        Check(!TryResolveFusionPoison41Inputs(0,env,out)&&out.cap==120&&out.ultiEmbered,"unknown/Star/mode5000/Ulti13 contexts fail closed, no invented rank/mode");
    }
    // Pure dispatch is now generated for239 source IDs. This is not runtime
    // admission; the Native query still requires an actual attached actor.
    for(int id:{1,50,130,239})
    {FusionPoison41Inputs out;Check(TryResolveFusionPoison41Inputs(uint16_t(id),e,out)&&out.addAllowed&&out.setAllowed,"new generated source table known base/base identity");}
    FusionPoison41Inputs ordinary;FusionPoison41State after;bool effect=false;
    const FusionPoison41State fresh{5,0,0},active{5,3,.37f};
    Check(TryAddFusionPoison41(fresh,ordinary,after,effect)&&FusionPoison41RunsOnStart(fresh,effect),"new sixthAdd runs OnStart, clears Jala");
    Check(TryAddFusionPoison41(active,ordinary,after,effect)&&!FusionPoison41RunsOnStart(active,effect),"active Add extends without rerunning OnStart/Jala clear");
    Check(TrySetFusionPoison41(fresh,10,ordinary,after,effect)&&FusionPoison41RunsOnStart(fresh,effect),"new direct Set runs OnStart");
    Check(TrySetFusionPoison41(active,10,ordinary,after,effect)&&!FusionPoison41RunsOnStart(active,effect),"active direct Set merge preserves Jala field");
    auto denied=ordinary;denied.addAllowed=denied.setAllowed=false;
    Check(TryAddFusionPoison41(fresh,denied,after,effect)&&!effect&&!FusionPoison41RunsOnStart(fresh,effect),"noop Add never clears Jala");
    Check(TrySetFusionPoison41(fresh,10,denied,after,effect)&&!effect&&!FusionPoison41RunsOnStart(fresh,effect),"noop Set never clears Jala");
    FusionPoison41State promoted;Check(TryPromoteFusionPoison41({80,500,37},promoted),"existing legacy effect promoted intact");
    bool jala=true;if(TrySetFusionPoison41(promoted,10,ordinary,after,effect)&&FusionPoison41RunsOnStart(promoted,effect))jala=false;
    Check(jala&&effect&&after.level==30&&after.remaining==15&&after.pulse==.37f,"legacy ongoing merge preserves Jala while actual operation clamps/extends");
    Check(!FusionPoison41RunsOnStart({-1,0,0},true),"invalid state cannot request OnStart side effects");
    std::printf("[Poison41 input97] checks=%d failures=%d ordinary97=1 nativeRuntime=NotExecuted\n",checks,failures);return {checks,failures};
}
#ifdef POISON41_INPUT97_STANDALONE
int main(){return RunPoison41Input97Tests().mFailures;}
#endif
