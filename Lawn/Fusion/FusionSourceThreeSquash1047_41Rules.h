#include "FusionSourceKelpRemainder41Rules.h"
#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionSourceThreeMine1240_41Rules.h"
namespace LawnFusion {namespace SourceThreeSquash1047Graph41 {
// All three additive heads have identical durations, parameters and edges.
// Only the central layer carries AnimShoot; the side poses derive its cursor.
inline constexpr FusionSourceGraph313Condition shoot[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge enter[]={{1,.25f,0,.75f,false,true,true,shoot,1}},leave[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker[]={{.5f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states[]={{"head2","head2",2,1.1f,true,1,false,enter,1,nullptr,0,-1},{"shoot","shoot2",1,1.1f,false,1,false,leave,1,marker,1,-1}};
inline constexpr uint8_t indices[]={0,1};inline constexpr FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,true};
inline constexpr FusionSourceGraph313 graph={1047,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,true,"idle",1.3f};
}
namespace SourceFlyingThree962Graph41 {
inline constexpr FusionSourceGraph313Condition shoot[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge any[]={{1,.25f,0,.75f,false,true,true,shoot,1}};
inline constexpr FusionSourceGraph313Marker marker[]={{.25f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states[]={{"New State",nullptr,0,1,false,0,true,nullptr,0,nullptr,0,-1},{"shoot","shoot",.41666666f,1,false,1,false,nullptr,0,marker,1,-1}};
inline constexpr uint8_t indices[]={0,1};inline constexpr FusionSourceGraph313Layer layer={0,indices,2,any,1,true};
inline constexpr FusionSourceGraph313 graph={962,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,true,"idle",1};
}
inline bool SourceThreePeaterLeaf41Kind(uint16_t kind){return kind==1047||kind==962||kind==5003||kind==1240;}
inline const SourcePlantGraph41Profile& SourceThreePeaterLeafGraph41(uint16_t kind){return kind==1240?SourceThreeMine1240Graphs41::shooting:kind==5003?SourceKelpGraphs41::presentProfile:kind==962?SourceFlyingThree962Graph41::profile:SourceThreeSquash1047Graph41::profile;}
inline bool SourceThreePeaterLeafAttackValid41(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events)
{return kind==1240?SourceThreeMine1240Attack41Valid(s,events):SourceThreePeaterLeaf41Kind(kind)&&s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==(kind==5003?5.f:3.f)&&!s.selfSpeedPresent&&!s.selfSpeed&&!s.shootSpeedWritten&&!s.shootSpeed&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceThreePeaterLeafGraph41(kind),s.timeline,events,false):!events);}
}
