#include "../../Lawn/Fusion/FusionSource41ArmorFacts.h"
#include <cstdio>
using namespace LawnFusion;
namespace {int checks=0,failures=0;void Check(bool b,const char* n){++checks;if(!b){++failures;std::printf("FAIL %s\n",n);}}}
int RunSource41ArmorFacts97Tests(int& total){
 FusionSource41ArmorFacts f,out;FusionSource41ImpactSoundPlan sound;
 Check(TryGetFusionSource41ArmorBirth(25,f)&&f.firstType==0&&f.firstPresent,"Balloon25 actual type0 with real first object");
 Check(TryPlanGarlic177ImpactSound41(25,f,sound)&&sound.groups==1&&sound.first[0]==0&&sound.count[0]==3,"presence is not a sound armor enum alias");
 Check(TryGetFusionSource41ArmorBirth(2,f)&&f.firstType==1&&f.firstPresent,"actual Cone birth");
 Check(TryPlanGarlic177ImpactSound41(2,f,sound)&&sound.groups==2&&sound.first[0]==0&&sound.first[1]==12&&sound.count[0]==3&&sound.count[1]==2,"source cone plays splat then plastic");
 Check(TryApplyFusionSource41ArmorEvent(2,f,FusionSource41ArmorEvent::FirstRemoved,out)&&out.firstType==0&&!out.firstPresent&&f.firstType==1&&f.firstPresent,"postFall commit preserves pre callback view");
 Check(TryGetFusionSource41ArmorBirth(4,f)&&TryPlanGarlic177ImpactSound41(4,f,sound)&&sound.groups==1&&sound.first[0]==14&&sound.count[0]==2,"bucket exact source shield sound");
 Check(TryGetFusionSource41ArmorBirth(5,f)&&TryPlanGarlic177ImpactSound41(5,f,sound)&&sound.first[0]==0&&sound.count[0]==3,"paper secondarmor overrides body/first cue");
 Check(TryGetFusionSource41ArmorBirth(114,f)&&TryPlanGarlic177ImpactSound41(114,f,sound)&&sound.groups==1&&sound.first[0]==14,"door secondtype precedes bucket firsttype");
 Check(TryApplyFusionSource41ArmorEvent(114,f,FusionSource41ArmorEvent::DoorSecondObjectDestroyed,out)&&out.secondType==1&&!out.secondPresent&&out.firstType==2,"Door callback can lose ref while enum still1");
 Check(TryApplyFusionSource41ArmorEvent(114,out,FusionSource41ArmorEvent::SecondRemoved,f)&&f.secondType==0&&!f.secondPresent&&f.firstType==2,"base caller clears enum only after callback");
 Check(TryGetFusionSource41ArmorBirth(29,f)&&f.firstType==10&&TryApplyFusionSource41ArmorEvent(29,f,FusionSource41ArmorEvent::IronBalloonReplaced,out)&&out.firstType==8&&out.firstPresent,"accepted Iron29 Fall reassigns bucket object/type8");
 out=f;Check(!TryApplyFusionSource41ArmorEvent(119,f,FusionSource41ArmorEvent::IronBalloonReplaced,out)&&out.firstType==10,"Iron2 is not Iron29 replacement");
 Check(TryGetFusionSource41ArmorBirth(33,f)&&TryApplyFusionSource41ArmorEvent(33,f,FusionSource41ArmorEvent::LadderSecondRemoved,out)&&out.secondType==0&&!out.secondPresent,"actual Ladder direct callback clears enum+object");
 f={0,0,true,true};Check(FusionSource41ArmorFactsValid(f),"refs independent from enum at domain level");f.firstType=11;Check(!FusionSource41ArmorFactsValid(f),"first enum11 rejected");f.firstType=0;f.secondType=7;Check(!FusionSource41ArmorFactsValid(f),"second enum7 rejected");
 out={7,6,true,true};Check(!TryGetFusionSource41ArmorBirth(65535,out)&&out.firstType==7&&out.secondType==6,"unknown source birth fails transactional");
 for(const auto& row:kSource41ArmorBirths97){
  Check(FusionSource41ArmorFactsValid(row.facts),"all97 actual serialized defaults valid");
  Check(TryPlanGarlic177ImpactSound41(row.kind,row.facts,sound)&&sound.groups>=1&&sound.groups<=2,"all97 exact impact sound plan");
  Check(TryApplyFusionSource41ArmorEvent(row.kind,row.facts,FusionSource41ArmorEvent::FirstRemoved,out)&&out.firstType==0&&!out.firstPresent&&out.secondType==row.facts.secondType&&out.secondPresent==row.facts.secondPresent,"first mutation preserves second facts");
  Check(TryApplyFusionSource41ArmorEvent(row.kind,row.facts,FusionSource41ArmorEvent::SecondRemoved,out)&&out.secondType==0&&!out.secondPresent&&out.firstType==row.facts.firstType&&out.firstPresent==row.facts.firstPresent,"second mutation preserves first facts");
 }

 // Expected pointer liveness is derived from actual97 source tagged prefab
 // ancestor walks, independently of the implementation's finite kind switch.
 struct LimbExpectation {uint16_t kind;bool firstHead;};
 const LimbExpectation expected[]={
 {0,false},
 {2,true},
 {3,false},
 {4,true},
 {5,false},
 {6,false},
 {7,false},
 {8,false},
 {9,true},
 {10,false},
 {11,false},
 {12,true},
 {13,true},
 {14,false},
 {15,false},
 {16,false},
 {17,false},
 {18,false},
 {19,false},
 {20,false},
 {21,true},
 {22,true},
 {23,true},
 {24,false},
 {25,false},
 {26,false},
 {27,false},
 {28,false},
 {29,true},
 {30,true},
 {31,false},
 {32,false},
 {33,false},
 {34,true},
 {35,false},
 {36,false},
 {37,false},
 {38,false},
 {39,false},
 {40,false},
 {41,false},
 {42,false},
 {43,true},
 {44,false},
 {45,false},
 {46,false},
 {47,false},
 {48,true},
 {49,false},
 {55,true},
 {84,false},
 {85,true},
 {100,false},
 {101,false},
 {102,false},
 {103,true},
 {104,false},
 {105,true},
 {106,true},
 {107,true},
 {108,false},
 {109,true},
 {110,true},
 {111,true},
 {112,false},
 {113,false},
 {114,true},
 {115,false},
 {116,false},
 {117,false},
 {118,true},
 {119,false},
 {200,false},
 {201,false},
 {202,true},
 {203,false},
 {204,true},
 {205,false},
 {206,false},
 {207,false},
 {208,false},
 {209,true},
 {210,false},
 {211,false},
 {212,true},
 {213,false},
 {214,false},
 {215,true},
 {216,false},
 {217,false},
 {218,false},
 {219,false},
 {220,true},
 {221,false},
 {222,false},
 {223,true},
 {224,false},
 };
 for(auto e:expected){
  FusionSource41ArmorFacts before,after;TryGetFusionSource41ArmorBirth(e.kind,before);
  Check(TryApplyFusionSource41ArmorEvent(e.kind,before,FusionSource41ArmorEvent::BodyHeadLossCompleted,after),"accepted real97 source body head event");
  Check(after.firstType==before.firstType&&after.firstPresent==(before.firstPresent&&!e.firstHead),"source head Unity-null changes presence independently from enum");
  Check(after.secondType==(e.kind==33?0:before.secondType)&&after.secondPresent==((e.kind==8||e.kind==114||e.kind==33)?false:before.secondPresent),"source virtual second fall exact current97 field changes");
 }
 TryGetFusionSource41ArmorBirth(25,f);TryApplyFusionSource41ArmorEvent(25,f,FusionSource41ArmorEvent::BodyHeadLossCompleted,out);
 Check(out.firstPresent&&out.firstType==0,"Balloon25 source first object is outside head subtree");
 TryGetFusionSource41ArmorBirth(29,f);TryApplyFusionSource41ArmorEvent(29,f,FusionSource41ArmorEvent::IronBalloonReplaced,out);f=out;
 Check(TryApplyFusionSource41ArmorEvent(29,f,FusionSource41ArmorEvent::BodyHeadLossCompleted,out)&&!out.firstPresent&&out.firstType==8,"Iron29 reassigned bucket is also exact tagged head child");
 std::printf("[source41 armor facts] checks=%d failures=%d defaults=97 runtime=NotExecuted\n",checks,failures);total+=checks;return failures;
}
