#pragma once
#include "FusionSourceTower41Rules.h"
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
class Plant;
namespace LawnFusion {
bool ReadNativeSourceTower41Parameters(const Plant*,FusionSourceGraph313Parameters&);
bool ConsumeNativeSourceTower41Parameters(Plant*,FusionSourceGraph313TriggerMask);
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
 switch(kind){case 350:return &v350;case 351:return &v351;case 352:return &v352;case 353:return &v353;case 367:return &v367;case 355:return &v355;case 358:return &v358;case 359:return &v359;case 360:return &v360;case 362:return &v362;default:return nullptr;}
}
inline bool SourceTower41GraphValid(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events)
{const auto*p=FindSourceTower41GraphProfile(kind);return p&&s.policy==SourcePlantAttack41Policy::DamageOnly&&SourceShooterParent41Fresh(s.parent)&&(!s.timeline.ready?!events:SourcePlantGraph41TimelineValid(*p,s.timeline,events,kind==362));}
}
