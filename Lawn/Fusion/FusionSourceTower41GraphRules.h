#pragma once
#include "FusionSourceTower41Rules.h"
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
class Plant;
namespace LawnFusion {
bool ReadNativeSourceTower41Parameters(const Plant*,FusionSourceGraph313Parameters&);
bool ConsumeNativeSourceTower41Parameters(Plant*,FusionSourceGraph313TriggerMask);
bool ReadNativeSourceTower368Base41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceTower368Base41(Plant*,const SourceAttackTimeline41&,uint32_t);
bool ReadNativeSourceTower368Shoot41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceTower368Shoot41(Plant*,const SourceAttackTimeline41&,uint32_t);
bool ReadNativeSourceTower368Parameters41(const Plant*,FusionSourceGraph313Parameters&);
inline const SourcePlantGraph41Profile* FindSourceTower368ShootProfile41()
{
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition shooting[]={{P::PlantThreeShooting41,1,0}};
 static const FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}};
 static const FusionSourceGraph313Edge emptyEdges[]={{2,.25f,0,.75f,false,true,true,shooting,1}};
 static const FusionSourceGraph313Edge shootEdges[]={{2,.25f,0,.625f,false,true,true,shooting,1}};
 static const FusionSourceGraph313Edge any[]={{1,.25f,0,.75f,false,true,true,shoot,1}};
 static const FusionSourceGraph313Marker markers[]={{.41666666f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313State states[]={
  {"New State","New State",0,1,false,0,true,emptyEdges,1,nullptr,0,-1},
  {"shoot","shoot",.6666667f,1,false,1,false,shootEdges,1,markers,1,-1},
  {"shooting","shooting",.6666667f,1,false,1,false,nullptr,0,nullptr,0,-1}};
 static const uint8_t indices[]={0,1,2};static const FusionSourceGraph313Layer layer={0,indices,3,any,1,true};
 static const FusionSourceGraph313 graph={368,states,3,&layer,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::TowerIdle41,SourceAttackPhase41::TowerShoot41,SourceAttackPhase41::TowerAction2_41};
 static const SourcePlantGraph41Profile profile=[](){SourcePlantGraph41Profile p{&graph,phases,true,"idle",1};
  p.readParameters=ReadNativeSourceTower41Parameters;p.consumeParameters=ConsumeNativeSourceTower41Parameters;
  p.readState=ReadNativeSourceTower368Shoot41;p.writeState=WriteNativeSourceTower368Shoot41;return p;}();return &profile;
}
inline bool SourceTower368ShootTimeline41(float incoming,float outgoing,float fade,uint16_t packed,bool queued,SourceAttackTimeline41&t)
{
 if(packed>31||(packed&3)>2||((packed>>2)&3)>2||!std::isfinite(incoming)||!std::isfinite(outgoing)||!std::isfinite(fade))return false;
 t={};t.ready=true;t.phase=SourceAttackPhase41(unsigned(SourceAttackPhase41::TowerIdle41)+(packed&3));t.seconds=incoming;t.shootQueued=queued;
 if(packed&16){t.blending=true;t.outgoing=SourceAttackPhase41(unsigned(SourceAttackPhase41::TowerIdle41)+((packed>>2)&3));t.outgoingSeconds=outgoing;t.fadeElapsed=fade;t.fadeDuration=.25f;}
 else if((packed&12)||outgoing||fade)return false;
 return true;
}
inline bool SourceTower368ShootValid41(float incoming,float outgoing,float fade,uint16_t packed,uint32_t events,bool queued)
{SourceAttackTimeline41 t;return SourceTower368ShootTimeline41(incoming,outgoing,fade,packed,queued,t)&&
 SourcePlantGraph41TimelineValid(*FindSourceTower368ShootProfile41(),t,events,false);}

inline const SourcePlantGraph41Profile* FindSourceTower41GraphProfile(uint16_t kind)
{
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Marker m350_1[]={{0.6666667f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313Condition a350c0[]={{P::Shoot,1,0.f}};
 static const FusionSourceGraph313Edge a350[]={{1,0.25f,0.f,0.75f,false,true,true,a350c0,1}};
 static const FusionSourceGraph313State s350[]={{"New State","New State",0.f,1.f,false,0,true,nullptr,0,nullptr,0,-1},{"shoot","shoot",1.f,2.f,false,3,false,nullptr,0,m350_1,1,-1}};
 static const uint8_t i350[]={0,1};
 static const FusionSourceGraph313Layer l350={0,i350,2,a350,1,true};
 static const FusionSourceGraph313 g350={350,s350,2,&l350,1};
 static const SourceAttackPhase41 p350[]={SourceAttackPhase41::TowerIdle41,SourceAttackPhase41::TowerShoot41};
 static const SourcePlantGraph41Profile v350=[](){SourcePlantGraph41Profile p{&g350,p350,true,"idle",1.f};p.readParameters=ReadNativeSourceTower41Parameters;p.consumeParameters=ConsumeNativeSourceTower41Parameters;return p;}();
 static const FusionSourceGraph313State s351[]={{"idle","idle",2.f,1.f,true,1,false,nullptr,0,nullptr,0,-1}};
 static const uint8_t i351[]={0};
 static const FusionSourceGraph313Layer l351={0,i351,1,nullptr,0,false};
 static const FusionSourceGraph313 g351={351,s351,1,&l351,1};
 static const SourceAttackPhase41 p351[]={SourceAttackPhase41::TowerIdle41};
 static const SourcePlantGraph41Profile v351=[](){SourcePlantGraph41Profile p{&g351,p351,false,"idle",1.f};p.readParameters=ReadNativeSourceTower41Parameters;p.consumeParameters=ConsumeNativeSourceTower41Parameters;return p;}();
 static const FusionSourceGraph313Marker m352_1[]={{0.6666667f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313Condition a352c0[]={{P::Shoot,1,0.f}};
 static const FusionSourceGraph313Edge a352[]={{1,0.25f,0.f,0.75f,false,true,true,a352c0,1}};
 static const FusionSourceGraph313State s352[]={{"New State","New State",0.f,1.f,false,0,true,nullptr,0,nullptr,0,-1},{"shoot","shoot",1.f,2.f,false,3,false,nullptr,0,m352_1,1,-1}};
 static const uint8_t i352[]={0,1};
 static const FusionSourceGraph313Layer l352={0,i352,2,a352,1,true};
 static const FusionSourceGraph313 g352={352,s352,2,&l352,1};
 static const SourceAttackPhase41 p352[]={SourceAttackPhase41::TowerIdle41,SourceAttackPhase41::TowerShoot41};
 static const SourcePlantGraph41Profile v352=[](){SourcePlantGraph41Profile p{&g352,p352,true,"idle",1.4f};p.readParameters=ReadNativeSourceTower41Parameters;p.consumeParameters=ConsumeNativeSourceTower41Parameters;return p;}();
 static const FusionSourceGraph313Condition e355_0c0[]={{P::Shoot,1,0.f}};
 static const FusionSourceGraph313Edge e355_0[]={{1,0.25f,0.f,0.75f,false,true,true,e355_0c0,1}};
 static const FusionSourceGraph313Edge e355_1[]={{0,0.25f,0.f,0.75f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker m355_1[]={{0.6f,E::PlantAnimShoot41,0},{0.8666667f,E::PlantAnimShoot41,0},{1.1333333f,E::PlantAnimShoot41,0},{1.4f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313State s355[]={{"idle","idle",2.f,1.f,true,1,false,e355_0,1,nullptr,0,-1},{"attack","attack_ice",2.0166667f,1.3f,false,1,false,e355_1,1,m355_1,4,-1}};
 static const uint8_t i355[]={0,1};
 static const FusionSourceGraph313Layer l355={0,i355,2,nullptr,0,false};
 static const FusionSourceGraph313 g355={355,s355,2,&l355,1};
 static const SourceAttackPhase41 p355[]={SourceAttackPhase41::TowerIdle41,SourceAttackPhase41::TowerShoot41};
 static const SourcePlantGraph41Profile v355=[](){SourcePlantGraph41Profile p{&g355,p355,false,"idle",1.f};p.readParameters=ReadNativeSourceTower41Parameters;p.consumeParameters=ConsumeNativeSourceTower41Parameters;return p;}();
 static const FusionSourceGraph313Condition e358_0c0[]={{P::Shoot,1,0.f}};
 static const FusionSourceGraph313Edge e358_0[]={{1,0.25f,0.f,0.75f,false,true,true,e358_0c0,1}};
 static const FusionSourceGraph313Edge e358_1[]={{0,0.25f,0.f,0.75f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker m358_1[]={{0.38333333f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313State s358[]={{"idle","idle",2.f,1.f,true,1,false,e358_0,1,nullptr,0,-1},{"shoot","shoot",0.5f,1.f,false,1,false,e358_1,1,m358_1,1,-1}};
 static const uint8_t i358[]={0,1};
 static const FusionSourceGraph313Layer l358={0,i358,2,nullptr,0,false};
 static const FusionSourceGraph313 g358={358,s358,2,&l358,1};
 static const SourceAttackPhase41 p358[]={SourceAttackPhase41::TowerIdle41,SourceAttackPhase41::TowerShoot41};
 static const SourcePlantGraph41Profile v358=[](){SourcePlantGraph41Profile p{&g358,p358,false,"idle",1.f};p.readParameters=ReadNativeSourceTower41Parameters;p.consumeParameters=ConsumeNativeSourceTower41Parameters;return p;}();
 static const FusionSourceGraph313Condition e359_0c0[]={{P::PlantGrow41,1,0.f}};
 static const FusionSourceGraph313Edge e359_0[]={{1,0.25f,0.f,0.875f,false,true,true,e359_0c0,1}};
 static const FusionSourceGraph313Edge e359_1[]={{2,0.25f,0.f,0.5f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313State s359[]={{"idle","idle",2.f,1.f,true,1,false,e359_0,1,nullptr,0,-1},{"grow","grow",0.5f,1.f,false,1,false,e359_1,1,nullptr,0,-1},{"idle2","idle2",2.f,1.f,true,1,false,nullptr,0,nullptr,0,-1}};
 static const uint8_t i359[]={0,1,2};
 static const FusionSourceGraph313Layer l359={0,i359,3,nullptr,0,false};
 static const FusionSourceGraph313 g359={359,s359,3,&l359,1};
 static const SourceAttackPhase41 p359[]={SourceAttackPhase41::TowerIdle41,SourceAttackPhase41::TowerShoot41,SourceAttackPhase41::TowerAction2_41};
 static const SourcePlantGraph41Profile v359=[](){SourcePlantGraph41Profile p{&g359,p359,false,"idle",1.f};p.readParameters=ReadNativeSourceTower41Parameters;p.consumeParameters=ConsumeNativeSourceTower41Parameters;return p;}();
 static const FusionSourceGraph313Condition e360_0c0[]={{P::Shoot,1,0.f}};
 static const FusionSourceGraph313Edge e360_0[]={{1,0.25f,0.f,0.75f,false,true,true,e360_0c0,1}};
 static const FusionSourceGraph313Edge e360_1[]={{2,0.1813333f,0.f,0.8773655f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker m360_1[]={{0.35f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313Condition e360_2c0[]={{P::PlantBackToIdle41,1,0.f}};
 static const FusionSourceGraph313Edge e360_2[]={{0,0.25f,0.f,0.75f,false,true,true,e360_2c0,1}};
 static const FusionSourceGraph313State s360[]={{"idle","idle",2.f,1.f,true,1,false,e360_0,1,nullptr,0,-1},{"shoot","shoot",1.55f,1.f,false,1,false,e360_1,1,m360_1,1,-1},{"rest","rest",2.0166667f,1.f,true,1,false,e360_2,1,nullptr,0,int16_t(E::PlantDefaultStatus41)}};
 static const uint8_t i360[]={0,1,2};
 static const FusionSourceGraph313Layer l360={0,i360,3,nullptr,0,false};
 static const FusionSourceGraph313 g360={360,s360,3,&l360,1};
 static const SourceAttackPhase41 p360[]={SourceAttackPhase41::TowerIdle41,SourceAttackPhase41::TowerShoot41,SourceAttackPhase41::TowerAction2_41};
 static const SourcePlantGraph41Profile v360=[](){SourcePlantGraph41Profile p{&g360,p360,false,"idle",1.f};p.readParameters=ReadNativeSourceTower41Parameters;p.consumeParameters=ConsumeNativeSourceTower41Parameters;return p;}();
 static const FusionSourceGraph313Marker m362_1[]={{0.75f,E::PlantAnimShoot41,0},{1.0833334f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313Marker m362_2[]={{0.75f,E::PlantAnimShoot2_41,0}};
 static const FusionSourceGraph313Condition a362c0[]={{P::Shoot,1,0.f}};
 static const FusionSourceGraph313Condition a362c1[]={{P::Shoot2,1,0.f}};
 static const FusionSourceGraph313Edge a362[]={{1,0.25f,0.f,0.75f,false,true,true,a362c0,1},{2,0.25f,0.f,0.75f,false,true,true,a362c1,1}};
 static const FusionSourceGraph313State s362[]={{"Nothing","Nothing",0.f,1.f,false,0,true,nullptr,0,nullptr,0,-1},{"shoot","shoot",1.3333334f,2.f,false,1,false,nullptr,0,m362_1,2,-1},{"shoot1","shoot1",1.1666666f,1.f,false,1,false,nullptr,0,m362_2,1,-1}};
 static const uint8_t i362[]={0,1,2};
 static const FusionSourceGraph313Layer l362={0,i362,3,a362,2,true};
 static const FusionSourceGraph313 g362={362,s362,3,&l362,1};
 static const SourceAttackPhase41 p362[]={SourceAttackPhase41::TowerIdle41,SourceAttackPhase41::TowerShoot41,SourceAttackPhase41::TowerAction2_41};
 static const SourcePlantGraph41Profile v362=[](){SourcePlantGraph41Profile p{&g362,p362,true,"idle",1.f};p.readParameters=ReadNativeSourceTower41Parameters;p.consumeParameters=ConsumeNativeSourceTower41Parameters;return p;}();
 static const FusionSourceGraph313Condition e353_0c[]={{P::PlantUnderAttack41,1,0.f}};
 static const FusionSourceGraph313Condition e353_1c[]={{P::PlantNotUnderAttack41,1,0.f}};
 static const FusionSourceGraph313Edge e353_0[]={{1,.25f,0,.75f,true,true,true,e353_0c,1}};
 static const FusionSourceGraph313Edge e353_1[]={{0,.25f,0,.75f,true,true,true,e353_1c,1}};
 static const FusionSourceGraph313State s353[]={{"idle","idle",1,1,true,1,false,e353_0,1,nullptr,0,-1},{"New State","nothing",.33333334f,1,true,0,false,e353_1,1,nullptr,0,-1}};
 static const uint8_t i353[]={0,1};static const FusionSourceGraph313Layer l353={0,i353,2,nullptr,0,false};
 static const FusionSourceGraph313 g353={353,s353,2,&l353,1};
 static const SourceAttackPhase41 p353[]={SourceAttackPhase41::TowerIdle41,SourceAttackPhase41::TowerShoot41};
 static const SourcePlantGraph41Profile v353=[](){SourcePlantGraph41Profile p{&g353,p353,false,"idle",1};p.readParameters=ReadNativeSourceTower41Parameters;p.consumeParameters=ConsumeNativeSourceTower41Parameters;return p;}();
 static const FusionSourceGraph313Condition e367_0c[]={{P::PlantJump41,1,0.f}};
 static const FusionSourceGraph313Edge e367_0[]={{1,.25f,0,.75f,false,true,true,e367_0c,1}};
 static const FusionSourceGraph313Edge e367_1[]={{0,0,0,1,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker m367_1[]={{.5f,E::PlantStartJump41,0},{1.1666666f,E::PlantAnimCrash41,0}};
 static const FusionSourceGraph313State s367[]={{"idle","idle",1,1,true,1,false,e367_0,1,nullptr,0,-1},{"jump","jump",1.6666666f,1,false,1,false,e367_1,1,m367_1,2,int16_t(E::PlantDefaultStatus41)}};
 static const uint8_t i367[]={0,1};static const FusionSourceGraph313Layer l367={0,i367,2,nullptr,0,false};
 static const FusionSourceGraph313 g367={367,s367,2,&l367,1};
 static const SourceAttackPhase41 p367[]={SourceAttackPhase41::TowerIdle41,SourceAttackPhase41::TowerShoot41};
 static const SourcePlantGraph41Profile v367=[](){SourcePlantGraph41Profile p{&g367,p367,false,"idle",1};p.readParameters=ReadNativeSourceTower41Parameters;p.consumeParameters=ConsumeNativeSourceTower41Parameters;return p;}();
 static const FusionSourceGraph313Condition e354_0c[]={{P::PlantRise41,1,0}};
 static const FusionSourceGraph313Edge e354_0[]={{1,.25f,0,.75f,false,true,true,e354_0c,1}};
 static const FusionSourceGraph313Edge e354_1[]={{2,.25f,0,.75f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker m354[]={{0,E::PlantStartRise41,0},{.8333333f,E::PlantRiseOver41,0}};
 // 'mashed' has no source writer in this class or its ancestry. Its exact
 // zero-duration transition/clip remains unreachable; explosion uses DelayDie.
 static const FusionSourceGraph313State s354[]={{"idle","idle",.083333336f,1,false,0,false,e354_0,1,nullptr,0,-1},{"rise","rise",.8333333f,1,false,0,false,e354_1,1,m354,2,-1},{"armed","armed",2,1,true,1,false,nullptr,0,nullptr,0,-1}};
 static const uint8_t i354[]={0,1,2};static const FusionSourceGraph313Layer l354={0,i354,3,nullptr,0,false};
 static const FusionSourceGraph313 g354={354,s354,3,&l354,1};
 static const SourceAttackPhase41 p354[]={SourceAttackPhase41::TowerIdle41,SourceAttackPhase41::TowerShoot41,SourceAttackPhase41::TowerAction2_41};
 static const SourcePlantGraph41Profile v354=[](){SourcePlantGraph41Profile p{&g354,p354,false,"idle",1};p.readParameters=ReadNativeSourceTower41Parameters;p.consumeParameters=ConsumeNativeSourceTower41Parameters;return p;}();
 static const FusionSourceGraph313Condition e356_0c[]={{P::PlantBite41,1,0}};
 static const FusionSourceGraph313Condition e356_1c[]={{P::PlantChompBack41,1,0}};
 static const FusionSourceGraph313Condition e356_2c[]={{P::PlantSwallow41,1,0}};
 static const FusionSourceGraph313Edge e356_0[]={{1,.25f,0,.75f,false,true,true,e356_0c,1}};
 static const FusionSourceGraph313Edge e356_1[]={{0,0,0,1,true,true,true,e356_1c,1}};
 static const FusionSourceGraph313Edge e356_2[]={{3,.25f,0,.75f,true,true,true,e356_2c,1}};
 static const FusionSourceGraph313Edge e356_3[]={{0,0,0,1,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker m356[]={{.65f,E::PlantChompBite41,0},{.85f,E::PlantToChew41,0}};
 static const FusionSourceGraph313State s356[]={{"idle","idle",2,1,true,1,false,e356_0,1,nullptr,0,-1,int16_t(E::PlantDefaultStatus41)},{"bite","bite",1,1,false,1,false,e356_1,1,m356,2,-1},{"chew","chew",1.1666666f,1,true,1,false,e356_2,1,nullptr,0,-1},{"swallow","swallow",2.0833333f,.8f,false,1,false,e356_3,1,nullptr,0,-1}};
 static const uint8_t i356[]={0,1,2,3};static const FusionSourceGraph313Layer l356={0,i356,4,nullptr,0,false};
 static const FusionSourceGraph313 g356={356,s356,4,&l356,1};
 static const SourceAttackPhase41 p356[]={SourceAttackPhase41::TowerIdle41,SourceAttackPhase41::TowerShoot41,SourceAttackPhase41::TowerAction2_41,SourceAttackPhase41::TowerAction3_41};
 static const SourcePlantGraph41Profile v356=[](){SourcePlantGraph41Profile p{&g356,p356,false,"idle",1};p.secondaryParameter=P::PlantSwallow41;p.readParameters=ReadNativeSourceTower41Parameters;p.consumeParameters=ConsumeNativeSourceTower41Parameters;return p;}();
 static const FusionSourceGraph313Condition e357_0c[]={{P::Shoot,1,0}};
 static const FusionSourceGraph313Edge e357_0[]={{1,.17111373f,0,.9003673f,false,true,true,e357_0c,1}};
 static const FusionSourceGraph313Edge e357_1[]={{0,.014887869f,0,.98159295f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker m357[]={{.5f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313State s357[]={{"idle","idle",2,1,true,1,false,e357_0,1,nullptr,0,-1},{"shoot","shoot",1,1,false,0,false,e357_1,1,m357,1,int16_t(E::PlantDefaultStatus41)}};
 static const uint8_t i357[]={0,1};static const FusionSourceGraph313Layer l357={0,i357,2,nullptr,0,false};
 static const FusionSourceGraph313 g357={357,s357,2,&l357,1};
 static const SourceAttackPhase41 p357[]={SourceAttackPhase41::TowerIdle41,SourceAttackPhase41::TowerShoot41};
 static const SourcePlantGraph41Profile v357=[](){SourcePlantGraph41Profile p{&g357,p357,false,"idle",1};p.readParameters=ReadNativeSourceTower41Parameters;p.consumeParameters=ConsumeNativeSourceTower41Parameters;return p;}();
 static const FusionSourceGraph313Condition e365_0c[]={{P::Shoot,1,0}};
 static const FusionSourceGraph313Edge e365_0[]={{1,.25f,0,.75f,false,true,true,e365_0c,1}};
 static const FusionSourceGraph313Edge e365_1[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Marker m365[]={{.33333334f,E::PlantAnimShoot41,0}};
 static const FusionSourceGraph313State s365[]={{"idle","idle",2,1,true,1,false,e365_0,1,nullptr,0,-1},{"shoot","shoot",.6666667f,1,false,3,false,e365_1,1,m365,1,-1}};
 static const uint8_t i365[]={0,1};static const FusionSourceGraph313Layer l365={0,i365,2,nullptr,0,false};
 static const FusionSourceGraph313 g365={365,s365,2,&l365,1};
 static const SourceAttackPhase41 p365[]={SourceAttackPhase41::TowerIdle41,SourceAttackPhase41::TowerShoot41};
 static const SourcePlantGraph41Profile v365=[](){SourcePlantGraph41Profile p{&g365,p365,false,"idle",1};p.readParameters=ReadNativeSourceTower41Parameters;p.consumeParameters=ConsumeNativeSourceTower41Parameters;return p;}();
 static const FusionSourceGraph313Condition e368rise[]={{P::PlantRise41,1,0}};
 static const FusionSourceGraph313Condition e368down[]={{P::PlantDown41,1,0}};
 static const FusionSourceGraph313Edge e368_0[]={{2,.25f,0,.75f,false,true,true,e368rise,1}};
 static const FusionSourceGraph313Edge e368_1[]={{3,.25f,0,.75f,false,true,true,e368down,1}};
 static const FusionSourceGraph313Edge e368_2[]={{1,.25f,0,.8333333f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313Edge e368_3[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
 static const FusionSourceGraph313State s368[]={
  {"idle","idle",2,1,true,1,false,e368_0,1,nullptr,0,-1},
  {"idle2","idle2",2,1,true,1,false,e368_1,1,nullptr,0,-1},
  {"rise","rise",2,1,false,1,false,e368_2,1,nullptr,0,int16_t(E::PlantPotatoRaised41)},
  {"down","down",2,1,false,1,false,e368_3,1,nullptr,0,int16_t(E::PlantPotatoRising41)}};
 static const uint8_t i368[]={0,1,2,3};static const FusionSourceGraph313Layer l368={0,i368,4,nullptr,0,false};
 static const FusionSourceGraph313 g368={368,s368,4,&l368,1};
 static const SourceAttackPhase41 p368[]={SourceAttackPhase41::TowerIdle41,SourceAttackPhase41::TowerShoot41,SourceAttackPhase41::TowerAction2_41,SourceAttackPhase41::TowerAction3_41};
 static const SourcePlantGraph41Profile v368=[](){SourcePlantGraph41Profile p{&g368,p368,false,"idle",1};
  p.readParameters=ReadNativeSourceTower368Parameters41;p.consumeParameters=ConsumeNativeSourceTower41Parameters;
  p.readState=ReadNativeSourceTower368Base41;p.writeState=WriteNativeSourceTower368Base41;return p;}();
 switch(kind){case 368:return &v368;case 350:return &v350;case 351:return &v351;case 352:return &v352;case 353:return &v353;case 365:return &v365;case 354:return &v354;case 356:return &v356;case 357:return &v357;case 367:return &v367;case 355:return &v355;case 358:return &v358;case 359:return &v359;case 360:return &v360;case 362:return &v362;default:return nullptr;}
}
inline bool SourceTower41GraphValid(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events)
{const auto*p=FindSourceTower41GraphProfile(kind);return p&&s.policy==SourcePlantAttack41Policy::DamageOnly&&SourceShooterParent41Fresh(s.parent)&&(!s.timeline.ready?!events:SourcePlantGraph41TimelineValid(*p,s.timeline,kind==368?0:events,kind==362||kind==356));}
}
