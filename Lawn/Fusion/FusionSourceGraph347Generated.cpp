// Generated from exact serialized source controllers; edit generator, not tables.
#include "FusionSourceGraph313.h"
#include "FusionCatalog.h"
namespace LawnFusion { namespace {
#include "FusionSourceStorm339Graph41.inc"
#include "FusionSourceLevitation53_41.inc"
#include "FusionSourceSnowRider238_41.inc"
#include "FusionSourceRandom215_41.inc"
#include "FusionSourceRandom110_41.inc"
#include "FusionSourceRandom105_41.inc"
#include "FusionSourceRemaining261_41.inc"
#include "FusionSourceRemaining260_41.inc"
#include "FusionSourceRemaining235_41.inc"
#include "FusionSourceRemaining234_41.inc"
#include "FusionSourceRemaining135_41.inc"
#include "FusionSourceRemaining73_41.inc"
#include "FusionSourceUltimate244.inc"
#include "FusionSourceUltimate228.inc"
#include "FusionSourceUltimate231.inc"
#include "FusionSourceUltimate230.inc"
#include "FusionSourceUltimate229.inc"
#include "FusionSourceFleet255.inc"
#include "FusionSourceFleet247.inc"
#include "FusionSourceFleet246.inc"
#include "FusionSourceFleet243.inc"
#include "FusionSourceFleet226.inc"
#include "FusionSourceDolphin249.inc"
#include "FusionSourceBoatSub237.inc"
#include "FusionSourceBoatSub71.inc"
#include "FusionSourceGarg241.inc"
#include "FusionSourceGarg240.inc"
#include "FusionSourceGarg233.inc"
#include "FusionSourceGarg76.inc"
#include "FusionSourceLostMachine99.inc"
#include "FusionSourceLostMachine94.inc"
#include "FusionSourceLostMachine93.inc"
#include "FusionSourceLostMachine92.inc"
#include "FusionSourceHorse252.inc"
#include "FusionSourceHorse251.inc"
#include "FusionSourceHorse70.inc"
#include "FusionSourceHorse232.inc"
#include "FusionSourceHorse69.inc"
#include "FusionSourcePortalBalloon250.inc"
#include "FusionSourcePortalDoor52.inc"
#include "FusionSourceTrainingDummy54.inc"
#include "FusionSourceBedRock132.inc"
#include "FusionSourceEternal332.inc"
#include "FusionSourceEternal331.inc"
#include "FusionSourceEternal330.inc"
#include "FusionSourceLevitation236.inc"
#include "FusionSourceLevitation245.inc"
#include "FusionSourceSnowShield50.inc"
#include "FusionSourcePatrolDolphin41.inc"
#include "FusionSourceDirectBodySmall41.inc"
#include "FusionSourceHypnoPickaxe75.inc"
#include "FusionSourceBlackJackbox253.inc"
#include "FusionSourceWaterJackbox41.inc"
#include "FusionSourceLostSnow41.inc"
#include "FusionSourceJackboxJump41.inc"
#include "FusionSourcePickaxeUnderground41.inc"
#include "FusionSourceJacksonA41.inc"
#include "FusionSourceSnowBroad41.inc"
#include "FusionSourceEndoflame259.inc"
#include "FusionSourceSnowDrown262.inc"
static const FusionSourceGraph313Condition g202_conditions0[]={{FusionSourceGraph313Param::Throw,1,0.f},{FusionSourceGraph313Param::Speed,3,0.f}};
static const FusionSourceGraph313Edge g202_edges1[]={{5,0.25f,0.f,0.9166667f,false,true,true,g202_conditions0,2}};
static const FusionSourceGraph313Condition g202_conditions2[]={{FusionSourceGraph313Param::Attacking,1,0.f},{FusionSourceGraph313Param::Speed,3,0.f}};
static const FusionSourceGraph313Edge g202_edges3[]={{4,0.25f,0.f,0.925f,false,true,true,g202_conditions2,2}};
static const FusionSourceGraph313Marker g202_markers3[]={{1.5f,FusionSourceGraph313Event::FallSound,0},{2.1666667f,FusionSourceGraph313Event::Destroy,0}};
static const FusionSourceGraph313Condition g202_conditions4[]={{FusionSourceGraph313Param::Attacking,2,0.f},{FusionSourceGraph313Param::Speed,3,0.f}};
static const FusionSourceGraph313Edge g202_edges5[]={{2,0.25f,0.f,0.8888889f,false,true,true,g202_conditions4,2}};
static const FusionSourceGraph313Marker g202_markers4[]={{0.98333335f,FusionSourceGraph313Event::Bite,0},{2.f,FusionSourceGraph313Event::Bite,0}};
static const FusionSourceGraph313Edge g202_edges6[]={{2,0.f,0.037500005f,1.f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker g202_markers5[]={{0.68333334f,FusionSourceGraph313Event::Throw,0},{1.0666667f,FusionSourceGraph313Event::Throw,0},{1.45f,FusionSourceGraph313Event::Throw,0},{1.8333334f,FusionSourceGraph313Event::Throw,0}};
static const FusionSourceGraph313State g202_states[]={{"idle","anim_walk",1.5f,1.f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",3.f,2.5f,true,1,false,g202_edges1,1,nullptr,0,-1},{"walk2","anim_walk",3.3333333f,0.5f,true,1,false,g202_edges3,1,nullptr,0,-1},{"die","anim_death",2.1666667f,1.8f,false,1,false,nullptr,0,g202_markers3,2,-1},{"attack","anim_eat",2.25f,1.f,true,1,false,g202_edges5,1,g202_markers4,2,-1},{"throw","anim_eat",2.25f,1.f,false,1,false,g202_edges6,1,g202_markers5,4,int16_t(FusionSourceGraph313Event::FootballThrowExit)}};
static const uint8_t g202_layerStates0[]={0,1,2,3,4,5};
static const FusionSourceGraph313Condition g202_conditions7[]={{FusionSourceGraph313Param::Die,1,0.f}};
static const FusionSourceGraph313Edge g202_edges8[]={{3,0.25f,0.f,0.75f,false,true,true,g202_conditions7,1}};
static const FusionSourceGraph313Layer g202_layers[]={{0,g202_layerStates0,6,g202_edges8,1,false}};
static const FusionSourceGraph313 g202={202,g202_states,6,g202_layers,1};
static const FusionSourceGraph313Marker g204_markers1[]={{1.0833334f,FusionSourceGraph313Event::FallSound,0},{1.4166666f,FusionSourceGraph313Event::Destroy,0}};
static const FusionSourceGraph313Condition g204_conditions0[]={{FusionSourceGraph313Param::Attacking,2,0.f},{FusionSourceGraph313Param::Speed,3,0.f}};
static const FusionSourceGraph313Edge g204_edges1[]={{3,0.25f,0.f,0.75f,false,true,true,g204_conditions0,2}};
static const FusionSourceGraph313Marker g204_markers2[]={{1.0166667f,FusionSourceGraph313Event::Bite,0},{2.4833333f,FusionSourceGraph313Event::Bite,0}};
static const FusionSourceGraph313Condition g204_conditions2[]={{FusionSourceGraph313Param::Attacking,1,0.f},{FusionSourceGraph313Param::Speed,3,0.f}};
static const FusionSourceGraph313Edge g204_edges3[]={{2,0.20060503f,0.f,0.8240021f,false,true,true,g204_conditions2,2}};
static const FusionSourceGraph313State g204_states[]={{"idle","anim_walk",1.8333334f,1.f,true,1,false,nullptr,0,nullptr,0,-1},{"die","anim_death",1.4166666f,1.2f,false,1,false,nullptr,0,g204_markers1,2,-1},{"attack","anim_eat",2.9166667f,2.f,true,1,false,g204_edges1,1,g204_markers2,2,-1},{"walk","anim_walk",2.f,2.5f,true,1,false,g204_edges3,1,nullptr,0,-1}};
static const uint8_t g204_layerStates0[]={0,1,2,3};
static const FusionSourceGraph313Condition g204_conditions4[]={{FusionSourceGraph313Param::Die,1,0.f}};
static const FusionSourceGraph313Edge g204_edges5[]={{1,0.25f,0.f,0.75f,false,true,true,g204_conditions4,1}};
static const FusionSourceGraph313Layer g204_layers[]={{0,g204_layerStates0,4,g204_edges5,1,false}};
static const FusionSourceGraph313 g204={204,g204_states,4,g204_layers,1};
static const FusionSourceGraph313Marker g205_markers2[]={{1.f,FusionSourceGraph313Event::Crash,2}};
static const FusionSourceGraph313Condition g205_conditions0[]={{FusionSourceGraph313Param::Throw,1,0.f}};
static const FusionSourceGraph313Edge g205_edges1[]={{4,0.f,0.f,1.f,true,true,true,g205_conditions0,1}};
static const FusionSourceGraph313Edge g205_edges2[]={{3,0.f,0.f,1.f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker g205_markers4[]={{0.f,FusionSourceGraph313Event::Bomb,0},{1.1666666f,FusionSourceGraph313Event::ReplaceBomb,0}};
static const FusionSourceGraph313State g205_states[]={{"idle","anim_walk",2.1166666f,1.f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",2.1166666f,1.f,true,1,false,nullptr,0,nullptr,0,-1},{"crash","anim_eat",1.f,1.f,false,0,false,nullptr,0,g205_markers2,1,-1},{"New State","anim_head1",1.f,1.f,false,0,true,g205_edges1,1,nullptr,0,-1},{"throw","anim_head1",1.1666666f,0.5f,false,1,false,g205_edges2,1,g205_markers4,2,-1}};
static const uint8_t g205_layerStates0[]={0,1,2};
static const FusionSourceGraph313Condition g205_conditions3[]={{FusionSourceGraph313Param::Crash,1,0.f}};
static const FusionSourceGraph313Edge g205_edges4[]={{2,0.25f,0.f,0.75f,false,true,true,g205_conditions3,1}};
static const uint8_t g205_layerStates1[]={3,4};
static const FusionSourceGraph313Layer g205_layers[]={{0,g205_layerStates0,3,g205_edges4,1,false},{3,g205_layerStates1,2,nullptr,0,false}};
static const FusionSourceGraph313 g205={205,g205_states,5,g205_layers,2};
static const FusionSourceGraph313Edge g206_edges0[]={{2,0.25f,0.f,0.75f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker g206_markers1[]={{1.f,FusionSourceGraph313Event::Crash,2}};
static const FusionSourceGraph313Edge g206_edges1[]={{2,0.25f,0.f,0.75f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Condition g206_conditions2[]={{FusionSourceGraph313Param::Throw,1,0.f}};
static const FusionSourceGraph313Edge g206_edges3[]={{5,0.f,0.f,1.f,true,true,true,g206_conditions2,1}};
static const FusionSourceGraph313Edge g206_edges4[]={{4,0.f,0.f,1.f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker g206_markers5[]={{0.f,FusionSourceGraph313Event::Bomb,0},{0.9166667f,FusionSourceGraph313Event::ReplaceBomb,0}};
static const FusionSourceGraph313State g206_states[]={{"idle","anim_walk",1.f,1.f,false,1,false,g206_edges0,1,nullptr,0,-1},{"crash","anim_eat",1.f,1.f,false,1,false,nullptr,0,g206_markers1,1,-1},{"walk2","anim_walk",2.f,1.f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",1.f,1.f,false,1,false,g206_edges1,1,nullptr,0,-1},{"New State","anim_head1",1.f,1.f,false,0,true,g206_edges3,1,nullptr,0,-1},{"throw","anim_head1",0.9166667f,0.5f,false,1,false,g206_edges4,1,g206_markers5,2,-1}};
static const uint8_t g206_layerStates0[]={0,1,2,3};
static const FusionSourceGraph313Condition g206_conditions5[]={{FusionSourceGraph313Param::Crash,1,0.f}};
static const FusionSourceGraph313Edge g206_edges6[]={{1,0.25f,0.f,0.75f,false,true,true,g206_conditions5,1}};
static const uint8_t g206_layerStates1[]={4,5};
static const FusionSourceGraph313Layer g206_layers[]={{0,g206_layerStates0,4,g206_edges6,1,false},{4,g206_layerStates1,2,nullptr,0,true}};
static const FusionSourceGraph313 g206={206,g206_states,6,g206_layers,2};
static const FusionSourceGraph313State g210_states[]={{"idle","anim_walk",2.f,1.f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",2.f,1.f,true,1,false,nullptr,0,nullptr,0,-1}};
static const uint8_t g210_layerStates0[]={0,1};
static const FusionSourceGraph313Layer g210_layers[]={{0,g210_layerStates0,2,nullptr,0,false}};
static const FusionSourceGraph313 g210={210,g210_states,2,g210_layers,1};
static const FusionSourceGraph313Condition g218_conditions0[]={{FusionSourceGraph313Param::Speed,3,0.f},{FusionSourceGraph313Param::Attacking,2,0.f}};
static const FusionSourceGraph313Edge g218_edges1[]={{6,0.25f,0.f,0.8636364f,true,true,true,g218_conditions0,2}};
static const FusionSourceGraph313Marker g218_markers1[]={{0.6666667f,FusionSourceGraph313Event::Bite,0},{1.3f,FusionSourceGraph313Event::Bite,0}};
static const FusionSourceGraph313Marker g218_markers2[]={{1.3333334f,FusionSourceGraph313Event::FallSound,0},{1.6666666f,FusionSourceGraph313Event::Destroy,0}};
static const FusionSourceGraph313Edge g218_edges2[]={{6,0.25f,0.f,0.9f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker g218_markers3[]={{1.4166666f,FusionSourceGraph313Event::Throw,0}};
static const FusionSourceGraph313Condition g218_conditions3[]={{FusionSourceGraph313Param::Speed,3,0.f},{FusionSourceGraph313Param::Throw,1,0.f}};
static const FusionSourceGraph313Edge g218_edges4[]={{5,0.25f,0.f,0.9285714f,false,true,true,g218_conditions3,2}};
static const FusionSourceGraph313Edge g218_edges5[]={{3,0.25f,0.f,0.9166667f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Condition g218_conditions6[]={{FusionSourceGraph313Param::Speed,3,0.f},{FusionSourceGraph313Param::Attacking,1,0.f}};
static const FusionSourceGraph313Edge g218_edges7[]={{1,0.25f,0.f,0.9285714f,true,true,true,g218_conditions6,2}};
static const FusionSourceGraph313State g218_states[]={{"idle","anim_walk",2.f,1.f,true,1,false,nullptr,0,nullptr,0,-1},{"eat","anim_eat",1.8333334f,1.5f,true,1,false,g218_edges1,1,g218_markers1,2,-1},{"die","anim_death",1.6666666f,1.f,false,1,false,nullptr,0,g218_markers2,2,-1},{"throw","anim_eat",2.5f,2.f,false,1,false,g218_edges2,1,g218_markers3,1,-1},{"walk","anim_walk",3.1666667f,4.f,true,1,false,g218_edges4,1,nullptr,0,-1},{"Bajian","anim_eat",3.f,2.f,false,1,false,g218_edges5,1,nullptr,0,-1},{"walk2","anim_walk",3.1666667f,4.f,true,1,false,g218_edges7,1,nullptr,0,-1}};
static const uint8_t g218_layerStates0[]={0,1,2,3,4,5,6};
static const FusionSourceGraph313Condition g218_conditions8[]={{FusionSourceGraph313Param::Die,1,0.f}};
static const FusionSourceGraph313Edge g218_edges9[]={{2,0.25f,0.f,0.75f,false,true,true,g218_conditions8,1}};
static const FusionSourceGraph313Layer g218_layers[]={{0,g218_layerStates0,7,g218_edges9,1,false}};
static const FusionSourceGraph313 g218={218,g218_states,7,g218_layers,1};
static const FusionSourceGraph313State g219_states[]={{"idle","anim_walk",2.f,1.f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",2.f,1.f,true,1,false,nullptr,0,nullptr,0,-1}};
static const uint8_t g219_layerStates0[]={0,1};
static const FusionSourceGraph313Layer g219_layers[]={{0,g219_layerStates0,2,nullptr,0,false}};
static const FusionSourceGraph313 g219={219,g219_states,2,g219_layers,1};
static const FusionSourceGraph313Marker g220_markers1[]={{1.0833334f,FusionSourceGraph313Event::FallSound,0},{1.4166666f,FusionSourceGraph313Event::Destroy,0}};
static const FusionSourceGraph313Condition g220_conditions0[]={{FusionSourceGraph313Param::Attacking,2,0.f},{FusionSourceGraph313Param::Speed,3,0.f}};
static const FusionSourceGraph313Edge g220_edges1[]={{3,0.25f,0.f,0.75f,false,true,true,g220_conditions0,2}};
static const FusionSourceGraph313Marker g220_markers2[]={{1.0166667f,FusionSourceGraph313Event::Bite,0},{2.4833333f,FusionSourceGraph313Event::Bite,0}};
static const FusionSourceGraph313Condition g220_conditions2[]={{FusionSourceGraph313Param::Attacking,1,0.f},{FusionSourceGraph313Param::Speed,3,0.f}};
static const FusionSourceGraph313Edge g220_edges3[]={{2,0.20060503f,0.f,0.8240021f,false,true,true,g220_conditions2,2}};
static const FusionSourceGraph313State g220_states[]={{"idle","anim_walk",1.8333334f,1.f,true,1,false,nullptr,0,nullptr,0,-1},{"die","anim_death",1.4166666f,1.2f,false,1,false,nullptr,0,g220_markers1,2,-1},{"attack","anim_eat",2.9166667f,2.f,true,1,false,g220_edges1,1,g220_markers2,2,-1},{"walk","anim_walk",2.f,2.5f,true,1,false,g220_edges3,1,nullptr,0,-1}};
static const uint8_t g220_layerStates0[]={0,1,2,3};
static const FusionSourceGraph313Condition g220_conditions4[]={{FusionSourceGraph313Param::Die,1,0.f}};
static const FusionSourceGraph313Edge g220_edges5[]={{1,0.25f,0.f,0.75f,false,true,true,g220_conditions4,1}};
static const FusionSourceGraph313Layer g220_layers[]={{0,g220_layerStates0,4,g220_edges5,1,false}};
static const FusionSourceGraph313 g220={220,g220_states,4,g220_layers,1};
static const FusionSourceGraph313Condition g221_conditions0[]={{FusionSourceGraph313Param::Fly,1,0.f}};
static const FusionSourceGraph313Edge g221_edges1[]={{2,0.25f,0.f,0.94f,false,true,true,g221_conditions0,1}};
static const FusionSourceGraph313Edge g221_edges2[]={{3,0.f,0.f,1.0000001f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker g221_markers5[]={{0.33333334f,FusionSourceGraph313Event::Shoot,0}};
static const FusionSourceGraph313State g221_states[]={{"idle","anim_walk",2.f,1.f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",4.1666665f,2.f,true,1,false,g221_edges1,1,nullptr,0,-1},{"Qifei","anim_eat",4.1666665f,2.f,false,1,false,g221_edges2,1,nullptr,0,int16_t(FusionSourceGraph313Event::SpiderRaised)},{"flying","anim_eat",4.1666665f,1.f,true,1,false,nullptr,0,nullptr,0,-1},{"New State","anim_head1",0.f,1.f,false,0,true,nullptr,0,nullptr,0,-1},{"shoot","anim_head1",0.5f,0.6f,false,1,false,nullptr,0,g221_markers5,1,-1}};
static const uint8_t g221_layerStates0[]={0,1,2,3};
static const uint8_t g221_layerStates1[]={4,5};
static const FusionSourceGraph313Condition g221_conditions3[]={{FusionSourceGraph313Param::Shoot,1,0.f}};
static const FusionSourceGraph313Edge g221_edges4[]={{5,0.25f,0.f,0.75f,false,true,true,g221_conditions3,1}};
static const FusionSourceGraph313Layer g221_layers[]={{0,g221_layerStates0,4,nullptr,0,false},{4,g221_layerStates1,2,g221_edges4,1,true}};
static const FusionSourceGraph313 g221={221,g221_states,6,g221_layers,2};
static const FusionSourceGraph313Condition g224_conditions0[]={{FusionSourceGraph313Param::Pop,1,0.f}};
static const FusionSourceGraph313Edge g224_edges1[]={{3,0.25f,0.f,0.75f,false,true,true,g224_conditions0,1}};
static const FusionSourceGraph313Edge g224_edges2[]={{4,0.10999942f,0.f,0.96000004f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker g224_markers3[]={{1.025f,FusionSourceGraph313Event::Pop,0}};
static const FusionSourceGraph313Edge g224_edges3[]={{2,0.03245616f,0.f,0.97507167f,true,true,true,nullptr,0}};
static const FusionSourceGraph313State g224_states[]={{"idle","anim_walk",2.f,1.f,true,1,false,nullptr,0,nullptr,0,-1},{"die","anim_death",0.f,1.f,false,1,true,nullptr,0,nullptr,0,-1},{"walk","anim_walk",2.5166667f,2.f,true,1,false,g224_edges1,1,nullptr,0,-1},{"pop","anim_eat",1.5f,0.6f,false,1,false,g224_edges2,1,g224_markers3,1,-1},{"push","anim_eat",0.9166667f,0.6f,false,1,false,g224_edges3,1,nullptr,0,-1}};
static const uint8_t g224_layerStates0[]={0,1,2,3,4};
static const FusionSourceGraph313Condition g224_conditions4[]={{FusionSourceGraph313Param::Die,1,0.f}};
static const FusionSourceGraph313Edge g224_edges5[]={{1,0.25f,0.f,0.75f,false,true,true,g224_conditions4,1}};
static const FusionSourceGraph313Layer g224_layers[]={{0,g224_layerStates0,5,g224_edges5,1,false}};
static const FusionSourceGraph313 g224={224,g224_states,5,g224_layers,1};
}
const FusionSourceGraph313* FindFusionSourceGraph347(uint16_t kind){
 // Actual source controller identity:89/90 share MachineNut40;121 shares
 // Gargantuar36, including state ordering/clip events and .25/.38 root scales.
 if(kind==89||kind==90){const auto*p=FindFusionSourceGraph313(40);if(!p)return nullptr;static const FusionSourceGraph313 a{89,p->states,p->stateCount,p->layers,p->layerCount},b{90,p->states,p->stateCount,p->layers,p->layerCount};return kind==89?&a:&b;}
 if(kind==121){const auto*p=FindFusionSourceGraph313(36);if(!p)return nullptr;static const FusionSourceGraph313 a{121,p->states,p->stateCount,p->layers,p->layerCount};return &a;}
 switch(kind){
case 262:return &snow262;
case 259:return &endo259;
case 56:return &snow56;case 57:return &snow57;case 62:return &snow62;case 83:return &snow83;case 86:return &snow86;
case 307:return &jackson307;case 308:return &jackson308;case 309:return &jackson309;
case 319:return &digpick319;case 320:return &digpick320;
case 324:return &jumpbox324;case 325:return &jumpbox325;case 326:return &jumpbox326;
case 95:return &lostsnow95;case 96:return &lostsnow96;
case 239:return &waterbox239;
case 253:return &blackbox253;
case 75:return &hypick75;
case 67:return &directsmall67;
case 68:return &directsmall68;
case 61:return &patroldolphin61;
case 134:return &patroldolphin134;
case 50:return &snowshield50;
case 245:return &levitation245;
case 236:return &levitation236;
case 330:return &eternal330;
case 331:return &eternal331;
case 332:return &eternal332;
case 132:return &bedrock132;
case 52:return &portal52;
case 250:return &portal250;
case 69:return &horse69;
case 232:return &horse232;
case 70:return &horse70;
case 251:return &horse251;
case 252:return &horse252;
case 92:return &lostmachine92;
case 93:return &lostmachine93;
case 94:return &lostmachine94;
case 99:return &lostmachine99;
case 76:return &garg41_76;
case 233:return &garg41_233;
case 240:return &garg41_240;
case 241:return &garg41_241;
case 71:return &boatsub71;
case 237:return &boatsub237;
case 249:return &dolphin249;
case 226:return &fleet226;
case 243:return &fleet243;
case 246:return &fleet246;
case 247:return &fleet247;
case 255:return &fleet255;
case 229:return &ultimate229;
case 230:return &ultimate230;
case 231:return &ultimate231;
case 228:return &ultimate228;
case 244:return &ultimate244;
case 73:return &remaining73;
case 135:return &remaining135;
case 234:return &remaining234;
case 235:return &remaining235;
case 260:return &remaining260;
case 261:return &remaining261;
case 105:return FusionUsesSource41Zombie(kind)?&random105:nullptr;
case 110:return FusionUsesSource41Zombie(kind)?&random110:nullptr;
case 215:return FusionUsesSource41Zombie(kind)?&random215:nullptr;
case 339:return FusionUsesSource41Zombie(339)?&storm339:nullptr;
case 53:return FusionUsesSource41Zombie(53)?&rider53:nullptr;
case 238:return FusionUsesSource41Zombie(238)?&rider238:nullptr;
case 54:return &dummy54;
case 202:return &g202;
case 204:return &g204;
case 205:return &g205;
case 206:return &g206;
case 210:return &g210;
case 218:return &g218;
case 219:return &g219;
case 220:return &g220;
case 221:return &g221;
case 224:return &g224;
default:return nullptr;}}
}
