#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
inline bool SourceUltimateMelon914Kind41(uint16_t kind){return kind==914||kind==952;}
inline const char*SourceUltimateMelon914Muzzle41(uint16_t kind){return kind==952?"main/basket/zidan":"Shoot";}
inline bool SourceSuperMelonButterPKind41(uint16_t kind){return kind==71||kind==72||kind==159||kind==216||kind==252;}
inline bool SourceUltimateMelon914Bullet41(uint16_t kind){return kind==72||kind==159||kind==216||kind==252;}
inline bool SourceUltimatePuff952Child41(uint16_t kind){return kind>=160&&kind<=163||kind>=212&&kind<=215;}
inline bool SourceUltimatePuffCold41(uint16_t kind){return kind>=212&&kind<=216;}
inline uint16_t SourceUltimatePuffChildBase41(uint16_t kind){return kind==212?162:kind==213?163:kind==214?161:kind==215?160:kind;}
inline bool SourceUltimateMelon914Payload41(uint16_t kind)
{return SourceUltimateMelon914Bullet41(kind)||SourceUltimatePuff952Child41(kind);}
inline bool SourceUltimateMelon914Origin41(int report,uint16_t kind)
{return (report==914&&(kind==72||kind==252||(kind>=61&&kind<=64)))||
 (report==952&&(kind==159||kind==216||SourceUltimatePuff952Child41(kind)));}
namespace SourceUltimateMelon914Graph41 {
inline constexpr FusionSourceGraph313Condition shoot[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge enter914[]={{1,0,0,.75f,false,true,true,shoot,1}};
inline constexpr FusionSourceGraph313Edge leave914[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker914[]={{.4f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states914[]={
 {"New State",nullptr,0,1,false,0,true,enter914,1,nullptr,0,-1},
 {"shoot","shoot",1.1166667f,1,false,1,false,leave914,1,marker914,1,-1}};
inline constexpr uint8_t indices[]={0,1};
inline constexpr FusionSourceGraph313Layer layer914[]={{0,indices,2,nullptr,0,true}};
inline constexpr FusionSourceGraph313 graph914={914,states914,2,layer914,1};
inline constexpr FusionSourceGraph313Edge enter952[]={{1,.25f,0,.875f,false,true,true,shoot,1}};
inline constexpr FusionSourceGraph313Edge leave952[]={{0,.25f,0,.78571427f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker952[]={{.43333334f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states952[]={
 {"idle","idle",2,1,true,0,false,enter952,1,nullptr,0,-1},
 {"shoot","shoot",.6666667f,1,false,0,false,leave952,1,marker952,1,-1}};
inline constexpr FusionSourceGraph313Layer layer952[]={{0,indices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 graph952={952,states952,2,layer952,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile914={&graph914,phases,true,"idle",1};
inline constexpr SourcePlantGraph41Profile profile952={&graph952,phases,false,"idle",1};
}
inline const SourcePlantGraph41Profile*FindSourceUltimateMelon914Profile41(uint16_t kind)
{using namespace SourceUltimateMelon914Graph41;return kind==914?&profile914:kind==952?&profile952:nullptr;}
inline bool SourceUltimateMelon914AttackValid41(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events)
{
 const auto*p=FindSourceUltimateMelon914Profile41(kind);if(!p||s.policy!=SourcePlantAttack41Policy::Shooter||
  (s.interval!=2.f&&s.interval!=1.5f&&(kind!=952||s.interval!=3.f)))return false;
 return s.timeline.ready?SourcePlantGraph41TimelineValid(*p,s.timeline,events,false):!events;
}
}
