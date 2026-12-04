#include "FusionGeneratedLobber41Tests.h"
#include "../../Lawn/Fusion/FusionGeneratedLobber41Rules.h"
#include "../../Lawn/Fusion/FusionSourceDamage315Rules.h"
#include <string>
#include <vector>
#include <cstdio>
#include <limits>
#include <initializer_list>
#include <array>
using namespace LawnFusion;
namespace {
struct MiasmaPoint41 {float x,y;};
int checks=0,failures=0;
void C(bool v,const char* s){++checks;if(!v){++failures;std::printf("FAIL %s\n",s);}}
struct Ops {
 struct Ref {uint32_t uid;uint16_t id;};
 Ref target{17,3};
 bool ready=true,board=true,owner=true,retireOnDamage=false,resetOnDamage=false;
 std::vector<std::string> log;
 bool Ready()const{return ready&&board&&owner;}
 int Base()const{return 100;}int FrozenDamage()const{return 400;}int PoisonDamage(int f)const{return 100+2*f;}
 void Add(std::string s,bool tail=false){if(board&&(owner||tail))log.push_back(std::move(s));}
 void Damage(int t,int d){Add("D"+std::to_string(t)+":"+std::to_string(d));if(retireOnDamage)owner=false;if(resetOnDamage)board=false;}
 void Effect(int n){Add("E"+std::to_string(n),true);}void MaterialSound(){Add("M",true);}
 void Sound(int first,int count){Add("Q"+std::to_string(first)+":"+std::to_string(count),true);}
 void Retire(){Add("R");owner=false;}void Bounce(){Add("B");}void Sun(){Add("S",true);}
 void Splash(int n){Add("A"+std::to_string(n));}void Cold(int n){Add("C"+std::to_string(n));}
 void PoisonAdd(){Add("P");}void PoisonSet(){Add("T");}void Jala(){Add("J");}
 void Butter(float n,bool sprite){Add("U"+std::to_string(int(n))+":"+(sprite?"1":"0"));}
 void ExtendForPoison(){Add("X");}void HalfBounce(){Add("H");}void Money(int k){Add("$"+std::to_string(k));}
 // The facade owns these composite operations; this recorder checks invocation
 // and callback order, while preserving the same owner/Board-lifetime gate.
 void DoomMelon(){Add("DoomMelon");}void PortalMelon(){Add("PortalMelon");}
 void JalaRow(){Add("JalaRow");}void FireCabbageChildren(){Add("FireCabbageChildren");}
 void SmallCabbagePrefix(){Add("SmallCabbagePrefix");}void SuperMelonChildren(){Add("SuperMelonChildren");}
 void DoomCabbage(){Add("DoomCabbage");}
 void Hypno(Ref ref){Add("Hypno"+std::to_string(ref.uid)+":"+std::to_string(ref.id));}
};
void Order(int kind,const char* expected,bool land=false)
{Ops n;C(land?RunGeneratedLobber41Land(uint16_t(kind),n):RunGeneratedLobber41Hit(uint16_t(kind),n),"known source callback");std::string got;for(auto& s:n.log){if(!got.empty())got+=' ';got+=s;}C(got==expected,"primary ordered operation oracle");}
}
FusionGeneratedLobber41TestResult RunFusionGeneratedLobber41Tests()
{
 checks=failures=0;
 Order(56,"D4:100 M E44 H");Order(57,"D4:100 M U4:1 E44 H");Order(70,"E55 D4:100 A5 Q104:2 H");
 Order(74,"D4:100 E67 M R");Order(75,"D4:100 E44 M R");Order(76,"Q98:2 D4:100 R");Order(77,"Q98:2 D4:100 R");
 Order(78,"Q100:1 E67 $38 D4:100 U4:1 R");Order(79,"Q100:1 E44 $39 D4:100 U4:1 R");
 Order(81,"E70 D4:100 A0 Q104:2 R");Order(82,"E71 D4:100 A0 Q104:2 R");
 Order(52,"D4:100 E0 M R");Order(53,"D4:100 M B S E84");
 Order(59,"E55 D1:100 A0 Q104:2 R");Order(60,"E56 D3:400 C50 A4 Q104:2 R");
 Order(61,"Q98:2 D4:140 P R");Order(62,"Q100:1 E57 D4:140 U4:0 T R");
 Order(63,"X Q0:3 E57 D4:140 P B");Order(64,"E58 D1:140 P A2 Q104:2 R");
 Order(66,"E60 D4:100 A0 Q104:2 R");Order(67,"E61 D4:100 U4:1 A1 Q104:2 R");
 Order(86,"E74 D4:100 J A3 Q104:2 R");
 Order(223,""); // Target contact is not the ground-owned Doom blast.
 Order(211,"J D4:100 FireCabbageChildren E116 M R");
 Order(157,"SmallCabbagePrefix D4:100 M E0 B");
 Order(71,"E55 E60 D4:100 A0 Q104:2 SuperMelonChildren R");
 Order(174,"E125 PortalMelon Q104:2 R");Order(219,"Q70:1 D1:100 DoomCabbage R");
 Order(221,"J JalaRow U4:1 Q100:1 E44 R");
 Order(158,"E112 D1:100 Hypno17:3 A6 Q104:2 R");
 Order(52,"E0 Q0:3 R",true);Order(53,"E84 S Q0:3 R",true);Order(61,"Q98:2 R",true);
 Order(62,"Q100:1 E57 R",true);Order(63,"Q0:3 E57 R",true);
 Order(59,"E55 A0 Q104:2 R",true);Order(60,"E56 A4 Q104:2 R",true);
 Order(64,"E58 A2 Q104:2 R",true);Order(66,"E60 A0 Q104:2 R",true);
 Order(67,"E61 A1 Q104:2 R",true);Order(86,"E74 A3 Q104:2 R",true);
 Order(223,"DoomMelon R",true);Order(211,"E116 Q0:3 R",true);
 Order(157,"Q0:3 E0 R",true);Order(71,"E55 E60 A0 Q104:2 R",true);
 Order(174,"E125 PortalMelon Q104:2 R",true);Order(219,"E27 Q70:1 R",true);
 Order(221,"JalaRow Q100:1 E44 R",true);Order(158,"E112 A6 Q104:2 R",true);
 for(const auto& p:generatedLobber41Profiles){
  Ops n;n.ready=false;C(!RunGeneratedLobber41Hit(p.kind,n)&&n.log.empty(),"preflight before all source side effects");
  C(!RunGeneratedLobber41Land(p.kind,n)&&n.log.empty(),"land preflight before effects");
  GeneratedKernel41Rect box{};C(TryGeneratedLobber41Rect(p.kind,500,200,60,60,box)&&box.left<500&&box.right>500&&box.top<200&&box.bottom>200,"all11 exact-source root boxes");
  const std::array<MiasmaPoint41,4> touching={{{500,200},{510,200},{510,210},{500,210}}};
  C(GeneratedKernel41Touches(box,std::span<const MiasmaPoint41>(touching)),"source polygon contact");
  const std::array<MiasmaPoint41,4> outside={{{700,400},{710,400},{710,410},{700,410}}};
  C(!GeneratedKernel41Touches(box,std::span<const MiasmaPoint41>(outside)),"separated source polygon no contact");
 }
 C(FindGeneratedLobber41(61)->hitEffect==65535&&FindGeneratedLobber41(61)->landEffect==65535,"garlicKernel never inventsFX0");
 std::vector<int> sounds;C(PrepareGeneratedLobber41Sounds(52,[&](uint16_t id){sounds.push_back(id);return true;})&&sounds==std::vector<int>({0,1,2,12,13,14,15}),"real shared material and land audio preflight");
 sounds.clear();C(!PrepareGeneratedLobber41Sounds(61,[&](uint16_t id){sounds.push_back(id);return id!=98;})&&sounds==std::vector<int>({98}),"audio failure stops preflight before any callback");
 Ops unknown;C(!RunGeneratedLobber41Hit(54,unknown)&&unknown.log.empty(),"kernel belongs to separate existing family");
 for(int wallet:{-500,-1,0,199,200,399,400,999,1000,1200,(std::numeric_limits<int>::max)()}){
  const auto limit=GeneratedLobber41InitialLimit(53,wallet);C(limit>=2&&limit<=6,"captured Sun penetration bounded2..6");
  C(GeneratedLobber41InitialLimit(63,wallet)==3,"garlic Cabbage starts exactly3");
 }
 C(GeneratedLobber41InitialLimit(53,0)==2&&GeneratedLobber41InitialLimit(53,400)==3&&GeneratedLobber41InitialLimit(53,1000)==6,"source wallet initial capacity exact boundaries");
 bool retire=false;C(TryGeneratedLobber41AfterCallback(2,3,retire)&&retire,"capacity checked with postcallback count3");
 C(TryGeneratedLobber41AfterCallback(2,4,retire)&&!retire,"poison extends current capacity BEFORE postcallback retirement");
 retire=true;C(!TryGeneratedLobber41AfterCallback(-1,3,retire)&&retire,"invalid count transactional");
 for(int prior:{0,1,2,3,4}){
  float x=10,y=20;C(TryGeneratedLobber41NativeBounce(prior,x,y)&&y==(prior<3?-10.f:-20.f)&&x==(prior<3?4.f:10.f),"source descending sign and prior-hit branch");
  x=10;y=-20;C(TryGeneratedLobber41NativeBounce(prior,x,y)&&x==10&&y==-20,"rising native projectile cannot rebound");
 }
 float x=10,y=20;C(!TryGeneratedLobber41NativeBounce(-1,x,y)&&x==10&&y==20,"invalid bounce no mutation");
 int out=0;C(TryGeneratedLobber41Splash(100,50,false,out)&&out==16,"ALL query-buffer overlaps denominator precedes primary/status/faction filters");
 C(TryGeneratedLobber41Splash(100,1,false,out)&&out==33,"splash .33 upper clamp");
 C(TryGeneratedLobber41Splash(100,50,true,out)&&out==67,"captured enhanced .67 no density division");
 out=99;C(!TryGeneratedLobber41Splash(100,0,false,out)&&out==99,"empty physical overlap transactional");
 C(!TryGeneratedLobber41Splash(100,51,false,out)&&out==99,"actual source query array50 bounds");
 for(int n:{1,2,3,4,5,50}){float secs=0;C(TryGeneratedLobber41ButterSeconds(n,secs)&&secs==(std::max)(float(4/n),.5f),"source Butter divides integers before float");}
 C(GeneratedLobber41SplashTarget(0,0,false)&&!GeneratedLobber41SplashTarget(0,0,true),"typed145 is MindControlled; never beforeDying14D");
 C(GeneratedLobber41SplashTarget(1,0,false),"no invented headless/dying-status exclusion");
 C(GeneratedKernel41GroundStatus(22)&&!GeneratedLobber41SplashTarget(22,0,false),"primary and splash source status sets intentionally differ");
 C(GeneratedLobber41RotationStep(53,2,1,8)<0&&GeneratedLobber41RotationStep(53,3,1,8)==0,"Sun -500deg/s on actual global50Hz phase");
 C(GeneratedLobber41RotationStep(52,2,1,8)<0&&GeneratedLobber41RotationStep(52,2,-1,8)>0,"Cabbage actual velocity-dependent child rotation");
 C(SourceTypedDamage315Supported(1)&&SourceTypedDamage315Supported(3)&&SourceTypedDamage315ColdBeforeArmor(3)&&!SourceTypedDamage315ColdBeforeArmor(1),"NormalAll/IceAll shared layer policy");
 for(int t:{0,4,10,12})C(SourceTypedDamage315Supported(t),"previous source damage domains retained");
 C(SourceTypedDamage315Supported(6)&&!SourceTypedDamage315ColdBeforeArmor(6),"source6 independent full damage of allthree layers; no invented Cold");
 C(!SourceTypedDamage315FirstConsumes(6)&&!SourceTypedDamage315SecondConsumes(6),"type6 ignores both armor remainders");
 for(int t:{1,3})C(SourceTypedDamage315FirstConsumes(t)&&!SourceTypedDamage315SecondConsumes(t),"NormalAll/IceAll consume first armor only after independent second");
 C(SourceTypedDamage315FirstConsumes(0)&&SourceTypedDamage315SecondConsumes(0),"legacy normal armor consumption preserved");
 C(SourceTypedDamage315Supported(5)&&SourceTypedDamage315ColdBeforeArmor(5),"source5 cold-before first/body only");
 C(!SourceTypedDamage315SecondDamages(5)&&SourceTypedDamage315FirstConsumes(5),"source5 bypasses second armor and consumes first");
 C(SourceTypedDamage315Supported(2)&&SourceTypedDamage315FirstConsumes(2)&&SourceTypedDamage315SecondConsumes(2),"source typed2 receiver is implemented and consumes both armor remainders");
 for(int t:{-1,255})C(!SourceTypedDamage315Supported(t),"unknown damage primitives remain held");
 Ops retired;retired.retireOnDamage=true;C(RunGeneratedLobber41Hit(52,retired)&&retired.log==std::vector<std::string>({"D4:100","E0","M"}),"immutable cosmetic tail may outlive retired owner");
 Ops reset;reset.resetOnDamage=true;C(RunGeneratedLobber41Hit(52,reset)&&reset.log==std::vector<std::string>({"D4:100"}),"new Board lifetime never receives old operation tail");
 std::printf("LOB11 pure %d Passed / %d Failed; native NotExecuted\n",checks-failures,failures);return {checks,failures};
}
