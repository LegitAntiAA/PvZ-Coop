#include "../../Lawn/Fusion/FusionSourceGraph313.h"
#include "../../Lawn/Fusion/FusionNative313Snapshot.h"
#include <cmath>
#include <iostream>
#include <limits>
using namespace LawnFusion;
namespace {
int count=0,fail=0;void Check(bool v,const char* why){++count;if(!v){++fail;std::cout<<"FAIL "<<why<<'\n';}}
uint8_t State(const FusionSourceGraph313& g,const char* name){for(uint8_t i=0;i<g.stateCount;++i)if(std::string(g.states[i].name)==name)return i;return 255;}
}
int RunFusionSourceGraph313Tests(int& checks)
{
    count=fail=0;
    const uint16_t kinds[]={35,36,38,39,43,37,40,212,213,25,29,26};
    for(auto k:kinds)
    {
        const auto* g=FindFusionSourceGraph313(k);Check(g&&g->kind==k,"all12 exact source graph indices");
        if(!g)continue;
        for(uint8_t l=0;l<g->layerCount;++l)
        {
            const auto& layer=g->layers[l];FusionSourceGraph313View v;v.state=v.outgoing=layer.defaultState;
            Check(FusionSourceGraph313ViewValid(*g,l,v),"actual source default layer valid");
            for(uint8_t x=0;x<layer.stateCount;++x)
            {
                const uint8_t index=layer.states[x];const auto& s=g->states[index];v.state=v.outgoing=index;
                Check(FusionSourceGraph313OwnsState(*g,l,index)&&FusionSourceGraph313ViewValid(*g,l,v),"every genuine state belongs to correct layer");
                FusionSourceGraph313Cursor p{},q;Check(AdvanceFusionSourceGraph313(s,p,1,.01f,q),"source host clip advance finite");
                Check(FusionSourceGraph313CursorValid(s,q),"actual clock valid afterstep");
                FusionSourceGraph313Cursor saved{7,.123f};q=saved;
                Check(!AdvanceFusionSourceGraph313(s,p,1,-1,q)&&q.loop==saved.loop&&q.seconds==saved.seconds,"invalid dt leaves output unchanged");
                for(uint8_t a=0;a<s.edgeCount;++a)Check(FusionSourceGraph313OwnsState(*g,l,s.edges[a].target),"all ordered source edges stay inside layer");
            }
        }
    }
    Check(FindFusionSourceGraph313(44)&&FindFusionSourceGraph313(46),"both source Boss graphs admitted");
    Check(!FindFusionSourceGraph313(0)&&!FindFusionSourceGraph313(65535),"no unrelated graph admitted");
    const auto* flag=FindFusionSourceGraph313(1);
    Check(flag&&flag->layerCount==2&&flag->layers[1].additive,"source Flag graph preserves its independent additive layer");
    if(flag){const auto& layer=flag->layers[1];const auto& state=flag->states[layer.defaultState];
        Check(layer.stateCount==1&&layer.anyCount==0&&std::string(state.name)=="New State"&&state.loop&&state.speedParameter==1&&
              state.duration==.6666667f&&state.speed==1&&!state.edgeCount&&!state.markerCount,"exact event-free Flag layer contract");}
    const auto& g=*FindFusionSourceGraph313(35);FusionSourceGraph313View v;v.state=v.outgoing=State(g,"walk");
    const FusionSourceGraph313Edge* edge=nullptr;uint32_t consumed=255;FusionSourceGraph313Parameters p;p.attacking=true;p.triggers=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Throw);
    Check(SelectFusionSourceGraph313Edge(g,0,v,{},{},p,false,false,edge,consumed)&&edge&&edge->target==State(g,"attack")&&consumed==0,"ordered attack precedes throw on source walk");
    p.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Die);
    Check(SelectFusionSourceGraph313Edge(g,0,v,{},{},p,false,false,edge,consumed)&&edge&&edge->target==State(g,"die")&&consumed==FusionSourceGraph313Trigger(FusionSourceGraph313Param::Die),"AnyState death precedes all state edges; consumeonlyusedtrigger");
    v.fadeDuration=.25f;v.fadeElapsed=.1f;v.outgoingSeconds=.2f;
    Check(SelectFusionSourceGraph313Edge(g,0,v,{},{},p,false,false,edge,consumed)&&!edge,"source InterruptionSource0 blocks transition duringfade");
    Check(SelectFusionSourceGraph313Edge(g,0,v,{},{},p,true,false,edge,consumed)&&edge&&edge->target==State(g,"die"),"explicit native B-toDeath policy keeps no invented3pose blend");
    v={};v.state=v.outgoing=State(g,"throw");p={};const auto& throwing=g.states[v.state];
    const float exit=throwing.edges[0].exitTime*throwing.duration;
    Check(SelectFusionSourceGraph313Edge(g,0,v,{0,exit-.001f},{0,exit},p,false,false,edge,consumed)&&edge&&edge->target==State(g,"walk"),"real fractional source exit threshold crossing");
    Check(SelectFusionSourceGraph313Edge(g,0,v,{0,exit},{0,exit+.001f},p,false,false,edge,consumed)&&!edge,"nonloop exit not spuriously re-fired aftercrossing");
    p.speed=0;float wait=0;Check(NextFusionSourceGraph313Boundary(g,0,v,{},p,wait)&&std::isinf(wait),"Speed0 freezes state exit andevents");
    v.fadeDuration=.25f;v.fadeElapsed=.1f;v.outgoing=State(g,"walk");Check(NextFusionSourceGraph313Boundary(g,0,v,{},p,wait)&&std::abs(wait-.15f)<1e-6f,"fixedfade continues when source Speedparameter0");
    auto bad=v;bad.fadeElapsed=.5f;Check(!FusionSourceGraph313ViewValid(g,0,bad),"invalid canonicalfade refused");
    auto state=throwing;state.loop=true;FusionSourceGraph313Cursor q;Check(AdvanceFusionSourceGraph313(state,{15,0},1,.01f,q)&&q.loop==15,"source destinationoffset15 preserved not clampedto1");
    const auto& kirov=*FindFusionSourceGraph313(26);v={};v.state=v.outgoing=kirov.layers[1].defaultState;p={};p.triggers=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Throw);
    Check(kirov.states[v.state].nullMotion,"genuine Kirov null motion is explicit");
    Check(SelectFusionSourceGraph313Edge(kirov,1,v,{},{},p,false,false,edge,consumed)&&!edge,"unknown nullmotion timedexit not invented");
    Check(SelectFusionSourceGraph313Edge(kirov,1,v,{},{},p,false,true,edge,consumed)&&!edge,"typed source null policy retains the real one-second clock");
    Check(SelectFusionSourceGraph313Edge(kirov,1,v,{},{0,1},p,false,true,edge,consumed)&&edge&&edge->target==State(kirov,"throw"),"typed source null exit occurs at its actual clock boundary");
    const auto& iron=*FindFusionSourceGraph313(38);v={};v.state=v.outgoing=State(iron,"walk");p={};p.triggers=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Die);
    Check(SelectFusionSourceGraph313Edge(iron,0,v,{},{},p,false,false,edge,consumed)&&edge&&edge->offset==.030835709f&&edge->duration==0,"exact Iron death sourceoffset retained");
    for(auto kind:{uint16_t(25),uint16_t(29)})
    {
        const auto& bg=*FindFusionSourceGraph313(kind);const auto& fall=bg.states[State(bg,"fall")];Check(fall.edges[0].offset==15.000014f,"genuine Balloon fall-toWalk2 offset15 retained");
        FusionSourceGraph313Cursor marker;FusionSourceGraph313Event ev;Check(NextFusionSourceGraph313Marker(fall,{},marker,ev)&&ev==FusionSourceGraph313Event::FallComplete&&marker.seconds==1,"sourceChangeStatus eventbeforelatefall exit");
        Check(!FusionSourceGraph313OwnsState(bg,0,bg.layers[1].defaultState),"body cannot alias independentpropeller/petalsclock");
    }
    for(auto kind:{uint16_t(31),uint16_t(32),uint16_t(33),uint16_t(34),uint16_t(45),uint16_t(203),uint16_t(223)})Check(FindFusionSourceGraph313(kind)!=nullptr,"genuine shared19 sourcecohort tables generated with typedextra params");
    const auto& gold=*FindFusionSourceGraph313(223);Check(gold.layerCount==3&&gold.states[State(gold,"use")].exitEvent==int16_t(FusionSourceGraph313Event::Status6),"actualGold3layers andPaperOnStateExitStatus6 preserved");
    const auto& pogo=*FindFusionSourceGraph313(32);bool jump=false;for(uint8_t i=0;i<pogo.stateCount;++i)if(pogo.states[i].speedParameter==2)
    {p={};p.speed=0;p.jumpSpeed=2;Check(FusionSourceGraph313Rate(pogo.states[i],FusionSourceGraph313Multiplier(pogo.states[i],p))==pogo.states[i].speed*2,"genuine jumpSpeed independentfromSpeed parameter");jump=true;}Check(jump,"Pogo actualjumpSpeedstate compiled");
    Check(FindFusionSourceGraph313(28)!=nullptr,"genuine Miner graph withrise/surprise compiled");
    for(float speed:{0.f,1.1f,1.4f})
    {
        FusionSourceGraph313View fade;fade.state=State(g,"walk");fade.outgoing=State(g,"throw");fade.fadeNormalized=true;fade.fadeDuration=.19166654f*throwing.duration;fade.outgoingSeconds=2.2f;
        FusionSourceGraph313Cursor before{0,2.2f},after;Check(AdvanceFusionSourceGraph313(throwing,before,speed,.01f,after),"normalizedfade usesactualoutgoingclipadvance");
        FusionSourceGraph313View next;Check(AdvanceFusionSourceGraph313Fade(g,fade,before,after,.01f,next),"normalizedfade advancement valid");
        Check(std::abs(next.fadeElapsed-(after.seconds-before.seconds))<1e-7f,"normalizedfade elapsed exactactualsource-clock delta");
        if(speed==0)Check(next.fadeElapsed==0&&after.seconds==before.seconds,"normalizedfade sourceSpeed0 interpretation remainsfrozen");
        fade.fadeNormalized=false;Check(AdvanceFusionSourceGraph313Fade(g,fade,before,after,.01f,next)&&std::abs(next.fadeElapsed-.01f)<1e-7f,"fixedfade usesdt regardless sourceSpeedparameter");
    }
    FusionSourceGraph313View fade;fade.state=State(g,"walk");fade.outgoing=State(g,"throw");fade.fadeNormalized=true;fade.fadeDuration=.5f;fade.outgoingSeconds=2.2f;
    FusionSourceGraph313Cursor a{0,2.2f};float expected=0;int eventCount=0;
    for(int tick=0;tick<10;++tick)
    {
        const float speed=tick<5?1.1f:1.4f;FusionSourceGraph313Cursor b;Check(AdvanceFusionSourceGraph313(throwing,a,speed,.01f,b),"speedchange actualoutgoing clock step");
        FusionSourceGraph313Cursor marker;FusionSourceGraph313Event ev;if(NextFusionSourceGraph313Marker(throwing,a,marker,ev)&&marker.seconds<=b.seconds)++eventCount;
        FusionSourceGraph313View next;Check(AdvanceFusionSourceGraph313Fade(g,fade,a,b,.01f,next),"speedchange normalizedfade update");
        expected+=b.seconds-a.seconds;Check(std::abs(next.fadeElapsed-expected)<1e-6f,"midfade speedchange preserveselapsedsource clock");fade=next;a=b;
    }
    Check(eventCount==1&&fade.fadeElapsed>0&&fade.fadeElapsed<fade.fadeDuration,"outgoing sourceAnimThrow event occurs oncewhileblendactive");
    for(uint16_t k:{uint16_t(32),uint16_t(34)})
    {const auto& pg=*FindFusionSourceGraph313(k);const auto& walk=pg.states[State(pg,"walk")];Check(walk.loop&&walk.edges[0].duration>=0,"normalizedsourceedges haveactualclocked loop source");}
    // Source96 LostSnowMonster: the true tail and color controllers own
    // independent native auxiliary clocks, not a static palette substitute.
    const auto* lost=FindFusionSourceGraph313(96);
    Check(lost&&lost->kind==96&&lost->layerCount==3&&lost->stateCount==7,"LostSnow actual three layers/seven states");
    if(lost&&lost->layerCount==3&&lost->stateCount==7){
        Check(!lost->layers[0].additive&&lost->layers[1].additive&&!lost->layers[2].additive,"LostSnow raw Override/Additive/Override layer order");
        const auto& tail=lost->states[lost->layers[1].defaultState];const auto greenState=State(*lost,"changeColor"),blueState=State(*lost,"New State");
        Check(std::string(tail.name)=="tail"&&tail.loop&&tail.duration==1&&tail.speedParameter==1,"LostSnow tail uses genuine looping Speed clock");
        FusionSourceGraph313Cursor after;Check(AdvanceFusionSourceGraph313(tail,{0,.9f},1,.2f,after)&&after.loop==1&&std::abs(after.seconds-.1f)<1e-6,"LostSnow tail loops at its real one-second key");
        Check(AdvanceFusionSourceGraph313(tail,{0,.9f},0,.2f,after)&&after.loop==0&&after.seconds==.9f,"LostSnow tail Speed0 pauses actual clock");
        Check(blueState!=255&&greenState!=255&&lost->states[blueState].nullMotion&&lost->layers[2].defaultState==blueState,"LostSnow actual unanimated blue default state");
        Check(lost->layers[2].anyCount==0,"LostSnow color transitions are state edges, not AnyState");
        if(blueState!=255&&greenState!=255){
            const auto& color=lost->states[greenState];Check(color.loop&&color.duration==.18333334f&&color.speedParameter==0,"LostSnow green sprite clip independent from Speed");
            Check(lost->states[blueState].edgeCount==1&&color.edgeCount==1&&lost->states[blueState].edges[0].conditionCount==1&&color.edges[0].conditionCount==1,"LostSnow each real color edge has exactly its own trigger");
            const auto green=FusionSourceGraph313Trigger(lost->states[blueState].edges[0].conditions[0].parameter),blue=FusionSourceGraph313Trigger(color.edges[0].conditions[0].parameter);
            Check(green.low==0&&blue.low==0&&green.high&&blue.high&&(green&blue)==0,"LostSnow trigger masks are distinct and lossless above U64");
            FusionSourceGraph313View colorView;colorView.state=colorView.outgoing=blueState;FusionSourceGraph313Parameters colorParams;colorParams.speed=0;
            const FusionSourceGraph313Edge* colorEdge=nullptr;FusionSourceGraph313TriggerMask colorConsumed;
            colorParams.triggers=green|blue;
            Check(SelectFusionSourceGraph313Edge(*lost,2,colorView,{},{},colorParams,false,false,colorEdge,colorConsumed)&&colorEdge&&colorEdge->target==greenState&&colorEdge->duration==0&&colorConsumed==green,"LostSnow Awake/recovery green consumes only the real state-edge trigger even at Speed0");
            colorView.state=colorView.outgoing=greenState;colorEdge=nullptr;
            Check(SelectFusionSourceGraph313Edge(*lost,2,colorView,{},{},colorParams,false,false,colorEdge,colorConsumed)&&colorEdge&&colorEdge->target==blueState&&colorEdge->duration==0&&colorConsumed==blue,"LostSnow breakdown blue returns to actual null state");
            Check(AdvanceFusionSourceGraph313(color,{},FusionSourceGraph313Multiplier(color,colorParams),.1f,after)&&after.seconds==.1f,"LostSnow non-Speed color clock advances during movement freeze");
            colorParams.triggers={};Check(SelectFusionSourceGraph313Edge(*lost,2,colorView,{},{},colorParams,false,false,colorEdge,colorConsumed)&&!colorEdge,"LostSnow no fabricated color transition without real trigger");
        }
    }
    const auto* water=FindFusionSourceGraph313(239);
    Check(water&&water->kind==239&&water->layerCount==2&&water->stateCount==3,"WaterJackbox actual two layers/three states");
    if(water&&water->layerCount==2&&water->stateCount==3){
        const auto& splash=water->states[water->layers[1].defaultState];
        Check(!water->layers[0].additive&&water->layers[1].additive&&std::string(splash.name)=="water"&&splash.loop&&splash.duration==.21666667f&&splash.speedParameter==1,"WaterJackbox exact independent additive water clip");
        FusionSourceGraph313Cursor after;Check(AdvanceFusionSourceGraph313(splash,{0,.2f},1,.02f,after)&&after.loop==1&&std::abs(after.seconds-(.22f-.21666667f))<1e-6,"WaterJackbox splash preserves real terminal key and loop");
        Check(AdvanceFusionSourceGraph313(splash,{0,.2f},0,.02f,after)&&after.loop==0&&after.seconds==.2f,"WaterJackbox Speed0 pauses its actual water clock");
    }
    for(auto kind:{uint16_t(96),uint16_t(239)}){
        NativeSourceGraph313Snapshot snapshot;Check(MakeNative313GraphFixture(kind,snapshot),"source overlay snapshot captures existing layer leases");
        Check(snapshot.layerCount==(kind==96?3:2),"source overlay snapshot requires every genuine auxiliary clock");
        Check(Native313GraphViewValid(kind,snapshot),"source overlay fresh native lease metadata valid");
        auto bad=snapshot;--bad.layerCount;Check(!Native313GraphViewValid(kind,bad),"source overlay refuses old missing-layer snapshot");
        bad=snapshot;bad.auxiliary[0]={};Check(!Native313GraphViewValid(kind,bad),"source overlay refuses absent real first auxiliary lease");
        bad=snapshot;bad.layers[1].state=bad.layers[1].outgoing=0;Check(!Native313GraphViewValid(kind,bad),"source overlay cannot alias body state into auxiliary clock");
        bad=snapshot;
        if(kind==96){bad.auxiliary[1]={};Check(!Native313GraphViewValid(kind,bad),"LostSnow color requires actual second native lease");
            snapshot.layers[2].state=snapshot.layers[2].outgoing=State(*lost,"changeColor");snapshot.auxiliary[1].mAnimTime=.5f;Check(Native313GraphViewValid(kind,snapshot),"LostSnow captured green color and real clock resume together");}
        else{bad.auxiliary[1].mPresent=true;bad.auxiliary[1].mFrameCount=1;Check(!Native313GraphViewValid(kind,bad),"WaterJackbox refuses foreign extra auxiliary lease");}
    }
    // Source75 has a separate child Animator, not another root-controller
    // layer whose Speed follows the zombie's movement/status multipliers.
    const auto* hypno=FindFusionSourceGraph313(75);
    Check(hypno&&hypno->layerCount==2&&hypno->stateCount==7,"Hypno Pickaxe real root and child clocks");
    if(hypno&&hypno->layerCount==2&&hypno->stateCount==7){
        const auto& childLayer=hypno->layers[1];const auto& child=hypno->states[childLayer.defaultState];
        Check(!childLayer.additive&&childLayer.stateCount==1&&childLayer.anyCount==0,"Hypno Pickaxe separate child Base Layer Override0");
        Check(std::string(child.name)=="Zombie_digger_head/Jalapeno_1::idle"&&child.duration==1&&child.speed==1&&child.loop&&child.speedParameter==1&&!child.nullMotion&&!child.edgeCount&&!child.markerCount,"Hypno Pickaxe exact Jalapeno child idle");
        const auto bodyWalk=State(*hypno,"walk");FusionSourceGraph313Parameters parentParams;parentParams.speed=0;FusionSourceGraph313Parameters childDefaults;
        Check(FusionSourceGraph313Multiplier(hypno->states[bodyWalk],parentParams)==0&&FusionSourceGraph313Multiplier(child,childDefaults)==1,"Hypno Pickaxe own child defaultSpeed distinct from frozen root");
        FusionSourceGraph313Cursor next;Check(AdvanceFusionSourceGraph313(child,{0,.9f},FusionSourceGraph313Multiplier(child,childDefaults),.2f,next)&&next.loop==1&&std::abs(next.seconds-.1f)<1e-6,"Hypno Pickaxe actual child loop advances with own parameter");
        FusionSourceGraph313View childView;childView.state=childView.outgoing=childLayer.defaultState;const FusionSourceGraph313Edge* childEdge=nullptr;FusionSourceGraph313TriggerMask childConsumed;
        childDefaults.triggers=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Die)|FusionSourceGraph313Trigger(FusionSourceGraph313Param::Rise);
        Check(SelectFusionSourceGraph313Edge(*hypno,1,childView,{},{},childDefaults,false,false,childEdge,childConsumed)&&!childEdge,"Hypno Pickaxe root triggers never invent a child transition");
        Check(hypno->layers[0].stateCount==6&&hypno->layers[0].anyCount==1,"Hypno Pickaxe genuine parent state edges retained");
    }
    NativeSourceGraph313Snapshot hypnoSnapshot;Check(MakeNative313GraphFixture(75,hypnoSnapshot),"Hypno Pickaxe snapshot uses genuine existing auxiliary lease");
    Check(hypnoSnapshot.layerCount==2&&Native313GraphViewValid(75,hypnoSnapshot),"Hypno Pickaxe two clocks validated together");
    auto badHypno=hypnoSnapshot;badHypno.auxiliary[0]={};Check(!Native313GraphViewValid(75,badHypno),"Hypno Pickaxe missing independent child clock refused");
    badHypno=hypnoSnapshot;badHypno.layers[1].state=badHypno.layers[1].outgoing=0;Check(!Native313GraphViewValid(75,badHypno),"Hypno Pickaxe cannot sample root idle as child idle");
    badHypno=hypnoSnapshot;badHypno.auxiliary[1].mPresent=true;badHypno.auxiliary[1].mFrameCount=1;Check(!Native313GraphViewValid(75,badHypno),"Hypno Pickaxe unrelated third clock remains neutral");
    checks+=count;return fail;
}
