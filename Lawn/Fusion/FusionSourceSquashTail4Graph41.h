#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
bool ReadNativeSourceSquashTail4Input41(const Plant*,FusionSourceGraph313Parameters&);
bool ConsumeNativeSourceSquashTail4Input41(Plant*,FusionSourceGraph313TriggerMask);
namespace SquashTail1463Graph41 {
inline constexpr FusionSourceGraph313Condition c0_0[]={{FusionSourceGraph313Param::SquashLookLeft41,1,0.0f}};
inline constexpr FusionSourceGraph313Condition c0_1[]={{FusionSourceGraph313Param::SquashLookRight41,1,0.0f}};
inline constexpr FusionSourceGraph313Edge e0[]={{1,0.25f,0.0f,0.75f,false,true,true,c0_0,1},{2,0.25f,0.0f,0.75f,false,true,true,c0_1,1}};
inline constexpr FusionSourceGraph313Edge e1[]={{3,0.25f,0.0f,0.8333333f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge e2[]={{3,0.25f,0.0f,0.8333333f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge e3[]={{4,0.25f,0.0f,0.875f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker m3[]={{0.55f,FusionSourceGraph313Event::PlantSquashAnimMove41,0},{0.8333333f,FusionSourceGraph313Event::PlantAnimShoot41,0},{0.9166667f,FusionSourceGraph313Event::PlantAnimShoot41,0},{1.0f,FusionSourceGraph313Event::PlantAnimShoot41,0},{1.0833334f,FusionSourceGraph313Event::PlantAnimShoot41,0},{1.1666666f,FusionSourceGraph313Event::PlantAnimShoot41,0},{1.1666667f,FusionSourceGraph313Event::PlantAnimShoot41,0},{1.25f,FusionSourceGraph313Event::PlantAnimShoot41,0},{1.3333334f,FusionSourceGraph313Event::PlantAnimShoot41,0},{1.4166666f,FusionSourceGraph313Event::PlantAnimShoot41,0},{1.4166667f,FusionSourceGraph313Event::PlantAnimShoot41,0},{1.5f,FusionSourceGraph313Event::PlantAnimShoot41,0},{1.5833334f,FusionSourceGraph313Event::PlantAnimShoot41,0},{1.6666666f,FusionSourceGraph313Event::PlantAnimShoot41,0},{1.75f,FusionSourceGraph313Event::PlantAnimShoot41,0},{1.8333334f,FusionSourceGraph313Event::PlantAnimShoot41,0},{1.9166666f,FusionSourceGraph313Event::PlantAnimShoot41,0},{2.0f,FusionSourceGraph313Event::PlantAnimShoot41,0},{2.0833333f,FusionSourceGraph313Event::PlantAnimShoot41,0},{2.1666667f,FusionSourceGraph313Event::PlantAnimShoot41,0},{2.25f,FusionSourceGraph313Event::PlantAnimShoot41,0},{2.3333333f,FusionSourceGraph313Event::PlantAnimShoot41,0},{2.4166667f,FusionSourceGraph313Event::PlantAnimShoot41,0},{2.5f,FusionSourceGraph313Event::PlantAnimShoot41,0},{2.5833333f,FusionSourceGraph313Event::PlantAnimShoot41,0},{2.6666667f,FusionSourceGraph313Event::PlantAnimShoot41,0},{2.75f,FusionSourceGraph313Event::PlantAnimShoot41,0},{2.8333333f,FusionSourceGraph313Event::PlantAnimShoot41,0},{2.9166667f,FusionSourceGraph313Event::PlantAnimShoot41,0},{3.0f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Marker m4[]={{0.33333334f,FusionSourceGraph313Event::PlantAttackZombie41,0},{1.5f,FusionSourceGraph313Event::PlantSquashDie41,0}};
inline constexpr FusionSourceGraph313State states[]={
{"idle","idle",2.0f,1.0f,true,1,false,e0,2,nullptr,0,-1},
{"lookleft","lookleft",1.5f,1.2f,false,1,false,e1,1,nullptr,0,-1},
{"lookright","lookright",1.5f,1.2f,false,1,false,e2,1,nullptr,0,-1},
{"jump","jump",3.1666667f,1.0f,false,1,false,e3,1,m3,30,-1},
{"jumppop","jumppop",1.5f,1.8f,false,1,false,nullptr,0,m4,2,-1},
};
inline constexpr uint8_t indices[]={0,1,2,3,4};
inline constexpr FusionSourceGraph313Layer layer={0,indices,5,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={1463,states,5,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41(17),SourceAttackPhase41(18),SourceAttackPhase41(19),SourceAttackPhase41(20),SourceAttackPhase41(21)};
inline constexpr SourcePlantGraph41Profile profile=[] {SourcePlantGraph41Profile p{&graph,phases,false,"idle",1.f,false,FusionSourceGraph313Param::SquashLookRight41,ReadNativeSourceSquashTail4Input41,ConsumeNativeSourceSquashTail4Input41};p.primaryParameter=FusionSourceGraph313Param::SquashLookLeft41;return p;}();
}
namespace SquashTail1503Graph41 {
inline constexpr FusionSourceGraph313Condition c0_0[]={{FusionSourceGraph313Param::SquashLookLeft41,1,0.0f}};
inline constexpr FusionSourceGraph313Condition c0_1[]={{FusionSourceGraph313Param::SquashLookRight41,1,0.0f}};
inline constexpr FusionSourceGraph313Condition c0_2[]={{FusionSourceGraph313Param::PlantSuper41,1,0.0f}};
inline constexpr FusionSourceGraph313Condition c0_3[]={{FusionSourceGraph313Param::SquashAppear41,1,0.0f}};
inline constexpr FusionSourceGraph313Edge e0[]={{1,0.25f,0.0f,0.75f,false,true,true,c0_0,1},{2,0.25f,0.0f,0.75f,false,true,true,c0_1,1},{5,0.04f,0.0f,0.9f,false,true,true,c0_2,1},{6,0.0f,0.0f,0.9f,false,true,true,c0_3,1}};
inline constexpr FusionSourceGraph313Edge e1[]={{3,0.25f,0.0f,0.8333333f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge e2[]={{3,0.25f,0.0f,0.8333333f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge e3[]={{4,0.25f,0.0f,0.875f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker m3[]={{0.55f,FusionSourceGraph313Event::PlantSquashAnimMove41,0}};
inline constexpr FusionSourceGraph313Marker m4[]={{0.33333334f,FusionSourceGraph313Event::PlantAttackZombie41,0},{1.5f,FusionSourceGraph313Event::PlantSquashDie41,0}};
inline constexpr FusionSourceGraph313Edge e5[]={{0,0.08f,0.0f,1.0f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker m5[]={{0.16f,FusionSourceGraph313Event::PlantAnimSuperShoot41,0},{0.7f,FusionSourceGraph313Event::PlantSquashFinishSuper41,0}};
inline constexpr FusionSourceGraph313Condition c6_0[]={{FusionSourceGraph313Param::SquashLookLeft41,1,0.0f}};
inline constexpr FusionSourceGraph313Condition c6_1[]={{FusionSourceGraph313Param::SquashLookRight41,1,0.0f}};
inline constexpr FusionSourceGraph313Edge e6[]={{1,0.06f,0.0f,0.9f,false,true,true,c6_0,1},{2,0.06f,0.0f,0.9f,false,true,true,c6_1,1}};
inline constexpr FusionSourceGraph313Marker m6[]={{0.58f,FusionSourceGraph313Event::PlantSquashShadowReady41,0}};
inline constexpr FusionSourceGraph313State states[]={
{"idle","idle",2.0f,1.0f,true,1,false,e0,4,nullptr,0,-1},
{"lookleft","lookleft",1.5f,1.2f,false,1,false,e1,1,nullptr,0,-1},
{"lookright","lookright",1.5f,1.2f,false,1,false,e2,1,nullptr,0,-1},
{"jump","jump",1.1666666f,1.0f,false,1,false,e3,1,m3,1,-1},
{"jumppop","jumppop",1.5f,1.8f,false,1,false,nullptr,0,m4,2,-1},
{"super","super",0.75f,1.0f,false,1,false,e5,1,m5,2,-1},
{"appear","appear",0.6f,1.0f,false,1,false,e6,2,m6,1,-1},
};
inline constexpr uint8_t indices[]={0,1,2,3,4,5,6};
inline constexpr FusionSourceGraph313Layer layer={0,indices,7,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={1503,states,7,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41(17),SourceAttackPhase41(18),SourceAttackPhase41(19),SourceAttackPhase41(20),SourceAttackPhase41(21),SourceAttackPhase41(22),SourceAttackPhase41(23)};
inline constexpr SourcePlantGraph41Profile profile=[] {SourcePlantGraph41Profile p{&graph,phases,false,"idle",1.f,false,FusionSourceGraph313Param::SquashLookRight41,ReadNativeSourceSquashTail4Input41,ConsumeNativeSourceSquashTail4Input41};p.primaryParameter=FusionSourceGraph313Param::SquashLookLeft41;return p;}();
}
namespace SquashTail1494Graph41 {
inline constexpr FusionSourceGraph313Condition c0_0[]={{FusionSourceGraph313Param::SquashLookLeft41,1,0.0f}};
inline constexpr FusionSourceGraph313Condition c0_1[]={{FusionSourceGraph313Param::SquashLookRight41,1,0.0f}};
inline constexpr FusionSourceGraph313Edge e0[]={{1,0.25f,0.0f,0.75f,false,true,true,c0_0,1},{2,0.25f,0.0f,0.75f,false,true,true,c0_1,1}};
inline constexpr FusionSourceGraph313Edge e1[]={{3,0.25f,0.0f,0.8333333f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge e2[]={{3,0.25f,0.0f,0.8333333f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge e3[]={{4,0.25f,0.0f,0.875f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker m3[]={{0.55f,FusionSourceGraph313Event::PlantSquashAnimMove41,0}};
inline constexpr FusionSourceGraph313Marker m4[]={{0.33333334f,FusionSourceGraph313Event::PlantAttackZombie41,0},{1.5f,FusionSourceGraph313Event::PlantSquashDie41,0}};
inline constexpr FusionSourceGraph313State states[]={
{"idle","idle",2.0f,1.0f,true,1,false,e0,2,nullptr,0,-1},
{"lookleft","lookleft",1.5f,1.2f,false,1,false,e1,1,nullptr,0,-1},
{"lookright","lookright",1.5f,1.2f,false,1,false,e2,1,nullptr,0,-1},
{"jump","jump",1.1666666f,1.0f,false,1,false,e3,1,m3,1,-1},
{"jumppop","jumppop",1.5f,1.8f,false,1,false,nullptr,0,m4,2,-1},
};
inline constexpr uint8_t indices[]={0,1,2,3,4};
inline constexpr FusionSourceGraph313Layer layer={0,indices,5,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={1494,states,5,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41(17),SourceAttackPhase41(18),SourceAttackPhase41(19),SourceAttackPhase41(20),SourceAttackPhase41(21)};
inline constexpr SourcePlantGraph41Profile profile=[] {SourcePlantGraph41Profile p{&graph,phases,false,"idle",1.f,false,FusionSourceGraph313Param::SquashLookRight41,ReadNativeSourceSquashTail4Input41,ConsumeNativeSourceSquashTail4Input41};p.primaryParameter=FusionSourceGraph313Param::SquashLookLeft41;return p;}();
}
namespace Squalour248Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition left[]={{P::SquashLookLeft41,1,0}},right[]={{P::SquashLookRight41,1,0}};
inline constexpr FusionSourceGraph313Edge e0[]={{1,.02f,0,.75f,false,true,true,left,1},{2,.02f,0,.75f,false,true,true,right,1}},look[]={{3,.25f,0,.8333333f,true,true,true,nullptr,0}},jump[]={{4,.25f,0,.875f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker m3[]={{.55f,E::PlantSquashAnimMove41,0}},m4[]={{.33333334f,E::PlantAttackZombie41,0},{1.5f,E::PlantSquashDie41,0}};
inline constexpr FusionSourceGraph313State states[]={{"idle","idle",2,1,true,1,false,e0,2,nullptr,0,-1},{"lookleft","lookleft",.083333336f,1.2f,false,1,false,look,1,nullptr,0,-1},{"lookright","lookright",.083333336f,1.2f,false,1,false,look,1,nullptr,0,-1},{"jump","jump",1.1666666f,1,false,1,false,jump,1,m3,1,-1},{"jumppop","jumppop",1.5f,1.8f,false,1,false,nullptr,0,m4,2,-1}};
inline constexpr uint8_t ids[]={0,1,2,3,4};inline constexpr FusionSourceGraph313Layer layer={0,ids,5,nullptr,0,false};inline constexpr FusionSourceGraph313 graph={248,states,5,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41(17),SourceAttackPhase41(18),SourceAttackPhase41(19),SourceAttackPhase41(20),SourceAttackPhase41(21)};
inline constexpr SourcePlantGraph41Profile profile=[] {SourcePlantGraph41Profile p{&graph,phases,false,"idle",1,false,P::SquashLookRight41,ReadNativeSourceSquashTail4Input41,ConsumeNativeSourceSquashTail4Input41};p.primaryParameter=P::SquashLookLeft41;return p;}();
}
inline const SourcePlantGraph41Profile& SourceSquashTail4Profile41(uint16_t kind){return kind==248?Squalour248Graph41::profile:kind==1494?SquashTail1494Graph41::profile:kind==1463?SquashTail1463Graph41::profile:SquashTail1503Graph41::profile;}
}
