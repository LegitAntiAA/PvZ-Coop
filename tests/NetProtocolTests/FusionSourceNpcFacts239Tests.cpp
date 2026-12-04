#include "../../Lawn/Fusion/FusionSource41ArmorFacts.h"
#include "../../Lawn/Fusion/FusionSourceZombieRawFacts41.h"
#include "../../Lawn/Fusion/FusionMiasmaCollision41.h"
#include "../../Lawn/Fusion/FusionPoisonRules.h"
#include "../../Lawn/Fusion/FusionSourceGlobalParticles41.h"
#include "NpcFacts239Goldens.inc"
#include <cstdio>
#include <limits>
#include <initializer_list>
using namespace LawnFusion;
namespace {int checks=0,failures=0;void Check(bool value,const char* text){++checks;if(!value){++failures;std::printf("FAIL %s\n",text);}}}
int RunFusionSourceNpcFacts239Tests(int& total)
{
    checks=failures=0;
    // Scoped NPC deaths must round-trip through their own wire/resource IDs
    // while preserving the legacy lookups for source particle11 and54.
    for(const auto source:{11,54})
    {
        const auto resource=uint16_t(source==11?9011:9014);
        const auto wire=source==11?0x600b:0x6036;
        const auto* scoped=FindNativeGlobalParticleResource41(resource);
        Check(!FindNativeGlobalParticleSource41(uint16_t(source)),"legacy death source lookup preserved");
        Check(scoped&&scoped->sourceKind==source&&!scoped->admitBySource&&scoped->wireEffect==wire,
            "explicit NPC death scope has its own resource and reliable wire ID");
        Check(FindNativeGlobalParticleWire41(wire)==scoped,"scoped NPC death resource/wire inverse");
    }
    Check(!FindNativeGlobalParticleResource41(65535)&&!FindNativeGlobalParticleWire41(0x60ff),
        "unbound resource and wire do not alias NPC deaths");
    Check(std::size(kSource41ArmorBirths239)==239&&std::size(kSourceZombieRawDefaults239)==239&&std::size(kMiasmaRootShapes41)==239,"actual exact239 facts/geometry domains");
    uint16_t prior=0;bool first=true;int newPolicies=0,heldPolicies=0;
    for(const auto& raw:kSourceZombieRawDefaults239)
    {
        Check(first||raw.kind>prior,"raw IDs sorted unique");first=false;prior=raw.kind;
        Check(FindSourceZombieRawDefaults41(raw.kind)==&raw,"exact rawlookup");
        Check(raw.poisonLevel==0&&!raw.ultiEmbered&&!raw.isSmall,"all239 observed serialized defaults; no inferredEffectPresence");
        FusionSource41ArmorFacts armor{10,6,true,true};Check(TryGetFusionSource41ArmorBirth(raw.kind,armor)&&FusionSource41ArmorFactsValid(armor),"all239 rawarmor lookup andenumvalid");
        auto removed=armor;Check(TryApplyFusionSource41ArmorEvent(raw.kind,armor,FusionSource41ArmorEvent::FirstRemoved,removed)&&!removed.firstPresent&&!removed.firstType&&removed.secondType==armor.secondType&&removed.secondPresent==armor.secondPresent,"explicit accepted first removal independentsecond");
        auto polygon=FindMiasmaRootShape41(raw.kind);Check(polygon.size()>=3&&polygon.size()<=8,"all239 exactnative polygon representation");
        bool hit=false;Check(TryMiasmaCirclePolygon41(polygon[0].x,polygon[0].y,.001,polygon,hit)&&hit,"all239 exactvertex circlecontact");
        Check(TryMiasmaCirclePolygon41(1e6,1e6,.001,polygon,hit)&&!hit,"all239 distantcircle rejected");
        FusionPoison41Environment env;env.sourceLevelType=0;env.travelDebuffsKnown=true;
        FusionPoison41Inputs input;input.cap=120;
        const auto add=FusionZombieControlPolicy41(raw.kind,FusionControlOperation41::AddPoisonLevel),set=FusionZombieControlPolicy41(raw.kind,FusionControlOperation41::SetPoison);
        const bool poisonKnown=add!=FusionControlVirtual41::Held&&set!=FusionControlVirtual41::Held;
        const bool resolved=TryResolveFusionPoison41Inputs(raw.kind,env,input);
        Check(resolved==poisonKnown,"239 exacteffective poison table joins existingrealCPP");
        if(resolved)Check(input.addAllowed==FusionZombieControlAllowed41(add,0,true,false)&&input.setAllowed==FusionZombieControlAllowed41(set,0,true,false)&&input.effectAccepted&&input.cap==30&&!input.ultiEmbered&&!input.embered,"per-operation poison contract preserved");
        else Check(input.cap==120,"held poison transaction no commit");
        // Admission is an explicit capability, not a consequence of raw birth.
        // For each admitted operation, compare actual outcomes to independent source.
        const bool soundReady=SourceImpactSoundFactsAdmitted41(raw.kind);
        for(uint8_t firstType=0;firstType<=10;++firstType)for(uint8_t secondType=0;secondType<=6;++secondType)
            for(bool firstPresent:{false,true})for(bool secondPresent:{false,true})
            {
                const FusionSource41ArmorFacts current{firstType,secondType,firstPresent,secondPresent};
                FusionSource41ImpactSoundPlan sound;sound.groups=9;sound.first={91,92};sound.count={93,94};
                const auto before=sound;
                const bool accepted=TryPlanGarlic177ImpactSound41(raw.kind,current,sound);
                Check(accepted==soundReady,"sound operation obeys explicit capability, not raw-facts admission");
                const auto expected=accepted?SourceNpc239Golden::Sound(raw.kind,current):before;
                Check(sound.groups==expected.groups&&sound.first==expected.first&&sound.count==expected.count,
                    "source material branch matrix or unsupported transaction preserved");
            }
        auto headAfter=armor;
        const bool headReady=SourceArmorHeadLossFactsAdmitted41(raw.kind);
        const bool headAccepted=TryApplyFusionSource41ArmorEvent(raw.kind,armor,FusionSource41ArmorEvent::BodyHeadLossCompleted,headAfter);
        Check(headAccepted==headReady,"head event obeys explicit callback capability");
        const auto expectedHead=headAccepted?SourceNpc239Golden::HeadLoss(raw.kind,armor):armor;
        Check(headAfter.firstType==expectedHead.firstType&&headAfter.secondType==expectedHead.secondType&&
            headAfter.firstPresent==expectedHead.firstPresent&&headAfter.secondPresent==expectedHead.secondPresent,
            "source tagged head deletion plus effective SecondArmorFall, or no mutation");
        if(!MiasmaLegacyConversionKind41(raw.kind))
        {
            ++newPolicies;
            for(int level:{-1,0,1,100})
            {
                auto after=MiasmaSourceLayer41::Zombie;const auto policy=FusionZombieControlPolicy41(raw.kind,FusionControlOperation41::SetMindControl);
                const bool known=policy==FusionControlVirtual41::Base||policy==FusionControlVirtual41::Empty||policy==FusionControlVirtual41::PositiveLevel;
                const bool changed=TryMiasmaLayerEvent41(raw.kind,MiasmaSourceLayer41::Zombie,MiasmaLayerEvent41::Convert,false,0,false,level,after);
                Check(changed==known,"new conversion requires proven exactvirtualpolicy");
                if(known)Check(after==(FusionZombieControlAllowed41(policy,level)?MiasmaSourceLayer41::Plant:MiasmaSourceLayer41::Zombie),"new layer follows accepted virtual contribution");
                else {++heldPolicies;Check(after==MiasmaSourceLayer41::Zombie,"unknownoverride has no mutation");}
            }
        }
    }
    for(const FusionSource41ArmorFacts invalid:{FusionSource41ArmorFacts{11,0,true,true},FusionSource41ArmorFacts{0,7,true,true}})
    {
        FusionSource41ImpactSoundPlan sound;sound.groups=9;sound.first={91,92};sound.count={93,94};
        Check(!TryPlanGarlic177ImpactSound41(0,invalid,sound)&&sound.groups==9&&sound.first[0]==91&&sound.count[1]==94,
            "invalid armor sound input has no output commit");
    }
    FusionSource41ImpactSoundPlan unknownSound;unknownSound.groups=9;
    Check(!TryPlanGarlic177ImpactSound41(65535,FusionSource41ArmorFacts{},unknownSound)&&unknownSound.groups==9,
        "unknown source sound has no inferred fallback");
    Check(newPolicies==141,"newraw domains separatedfromexisting98callbacks");
    for(const auto& shape:LegacyGeometry239::kMiasmaRootShapes41)
    {
        auto before=LegacyGeometry239::FindMiasmaRootShape41(shape.id);auto after=FindMiasmaRootShape41(shape.id);
        Check(before.size()==after.size(),"existing98 geometry cardinality retained");
        for(std::size_t i=0;i<before.size();++i)Check(before[i].x==after[i].x&&before[i].y==after[i].y,"existing98 exactfloat geometry retained");
        for(auto layer:{MiasmaSourceLayer41::Zombie,MiasmaSourceLayer41::Plant})for(int event=0;event<3;++event)for(bool controlled:{false,true})for(int status:{0,1,44})for(bool buff:{false,true})for(int level:{-1,0,1,100})
        {
            auto a=layer,b=layer;const auto action=MiasmaLayerEvent41(event);
            const bool x=OriginalMiasmaLayerEvent41(shape.id,layer,action,controlled,status,buff,level,a),y=TryMiasmaLayerEvent41(shape.id,layer,action,controlled,status,buff,level,b);
            Check(x==y&&a==b,"published98 conversion matrix unchanged");
        }
    }
    FusionSource41ArmorFacts armor{7,6,true,true};Check(!TryGetFusionSource41ArmorBirth(65535,armor)&&armor.firstType==7&&armor.secondType==6,"unknownsource armor transaction");
    Check(!FindSourceZombieRawDefaults41(65535)&&FindMiasmaRootShape41(65535).empty(),"unknownsource no data/shape fallback");
    Check(TryGetFusionSource41ArmorBirth(25,armor)&&armor.firstType==0&&armor.firstPresent,"actualBalloon type0 nonnull GO notHPinferred");
    auto layer=MiasmaSourceLayer41::Plant;Check(!TryMiasmaLayerEvent41(65535,MiasmaSourceLayer41::Zombie,MiasmaLayerEvent41::Convert,false,0,false,1,layer)&&layer==MiasmaSourceLayer41::Plant,"unknownconversion no commit");
    FusionPoison41Environment env;env.sourceLevelType=0;env.travelDebuffsKnown=true;FusionPoison41Inputs input;input.cap=120;
    env.ultimate13Active=true;Check(!TryResolveFusionPoison41Inputs(0,env,input)&&input.cap==120,"Travel13ranknotguessed");env.ultimate13Active=false;
    env.sourceLevelType=10;Check(!TryResolveFusionPoison41Inputs(0,env,input)&&input.cap==120,"mode52modifier heldoutsideordinary");
    std::printf("[NPC facts239] checks=%d failures=%d rawFacts239=1 runtime=NotExecuted heldPolicyChecks=%d\n",checks,failures,heldPolicies);total+=checks;return failures;
}
#ifdef SOURCE239_TEST_MAIN
int main(){int total=0;return RunFusionSourceNpcFacts239Tests(total)?1:0;}
#endif
