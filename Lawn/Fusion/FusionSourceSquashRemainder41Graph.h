#pragma once
#include "FusionSourceSquashRemainder41Rules.h"
namespace LawnFusion {
namespace UmbrellaSquash1495Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition block[]={{P::PlantBlock41,1,0}},exhaust[]={{P::PlantUmbrellaExhausted1495_41,1,0}},left[]={{P::SquashLookLeft41,1,0}},right[]={{P::SquashLookRight41,1,0}};
inline constexpr FusionSourceGraph313Edge e0[]={{1,.04249978f,0,.97911483f,false,true,true,block,1}},e1[]={{0,.050937593f,0,.9490624f,true,true,true,nullptr,0}},e2[]={{3,.25f,0,.75f,false,true,true,left,1},{4,.25f,0,.75f,false,true,true,right,1}},e3[]={{5,.25f,0,.8333333f,true,true,true,nullptr,0}},e5[]={{6,.25f,0,.875f,true,true,true,nullptr,0}},any[]={{2,0,0,.75f,false,true,false,exhaust,1}};
inline constexpr FusionSourceGraph313Marker m1[]={{.6f,E::UmbrellaSquashBlockImpact1495_41,0},{.84f,E::UmbrellaSquashFinishBlock1495_41,0}},m5[]={{.55f,E::PlantSquashAnimMove41,0}},m6[]={{.33333334f,E::PlantAttackZombie41,0},{1.5f,E::PlantSquashDie41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,e0,1,nullptr,0,-1},{"block","block",.9f,1.2f,false,1,false,e1,1,m1,2,-1},
 {"idleSquash","idleSquash",2,1,true,1,false,e2,2,nullptr,0,-1},{"lookleft","lookleft",1.5f,1.2f,false,1,false,e3,1,nullptr,0,-1},{"lookright","lookright",1.5f,1.2f,false,1,false,e3,1,nullptr,0,-1},
 {"jump","jump",1.1666666f,1,false,1,false,e5,1,m5,1,-1},{"jumppop","jumppop",1.5f,1.8f,false,1,false,nullptr,0,m6,2,-1}};
inline constexpr uint8_t ids[]={0,1,2,3,4,5,6};inline constexpr FusionSourceGraph313Layer layer={0,ids,7,any,1,false};inline constexpr FusionSourceGraph313 graph={1495,states,7,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41(17),SourceAttackPhase41(18),SourceAttackPhase41(19),SourceAttackPhase41(20),SourceAttackPhase41(21),SourceAttackPhase41(22),SourceAttackPhase41(23)};
inline const SourcePlantGraph41Profile profile=[] {SourcePlantGraph41Profile p{&graph,phases,false,"idle",1,false,P::SquashLookRight41,ReadNativeSourceSquashRemainder41Input,ConsumeNativeSourceSquashRemainder41Input};p.primaryParameter=P::SquashLookLeft41;return p;}();
}
namespace FumeSquash1498Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}},smallSquashCondition[]={{P::PlantSmallSquash1498_41,1,0}};
inline constexpr FusionSourceGraph313Edge e0[]={{1,.25f,0,.75f,false,true,true,shoot,1}},e1[]={{0,.25f,0,.75f,true,true,true,nullptr,0}},side0[]={{1,0,0,.75f,false,true,true,smallSquashCondition,1}},side1[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker shot[]={{.35f,E::PlantAnimShoot41,0}},markers[]={{1.3333334f,E::FumeSquashJumpStart1498_41,0},{1.55f,E::FumeSquashJumpEnd1498_41,0},{1.7833333f,E::FumeSquashFallStart1498_41,0},{2.f,E::FumeSquashFallEnd1498_41,0}};
inline constexpr FusionSourceGraph313State states[]={{"idle","idle",2,1,true,1,false,e0,1,nullptr,0,-1},{"shoot","shoot",1,1,false,1,false,e1,1,shot,1,-1}},sideStates[]={{"New State","",0,1,false,0,true,side0,1,nullptr,0,-1},{"smallSquash","smallSquash",3,1,false,1,false,side1,1,markers,4,-1}};
inline constexpr uint8_t ids[]={0,1};inline constexpr FusionSourceGraph313Layer layer={0,ids,2,nullptr,0,false};inline constexpr FusionSourceGraph313 graph={1498,states,2,&layer,1},sideGraph={1498,sideStates,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41(17),SourceAttackPhase41(18)};
inline const SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,false,P::Shoot2,ReadNativeSourceSquashRemainder41Input,ConsumeNativeSourceSquashRemainder41Input};
inline const SourcePlantGraph41Profile sideProfile=[] {SourcePlantGraph41Profile p{&sideGraph,phases,false,"",1,false,P::Shoot2,ReadNativeSourceSquashRemainder41Input,ConsumeNativeSourceSquashRemainder41Input,ReadNativeSourceFumeSquash1498Layer41,WriteNativeSourceFumeSquash1498Layer41};p.primaryParameter=P::PlantSmallSquash1498_41;return p;}();
}
inline const SourcePlantGraph41Profile& SourceUmbrellaSquash1495Profile41(){return UmbrellaSquash1495Graph41::profile;}
inline const SourcePlantGraph41Profile& SourceFumeSquash1498Profile41(){return FumeSquash1498Graph41::profile;}
inline const SourcePlantGraph41Profile& SourceFumeSquash1498LayerProfile41(){return FumeSquash1498Graph41::sideProfile;}
}
