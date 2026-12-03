#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
namespace SourceBigChomper951Graph41 {
inline constexpr FusionSourceGraph313Condition bite[]={{FusionSourceGraph313Param::PlantBite41,1,0}},back[]={{FusionSourceGraph313Param::PlantChompBack41,1,0}},swallow[]={{FusionSourceGraph313Param::PlantSwallow41,1,0}};
inline constexpr FusionSourceGraph313Edge idleEdges[]={{1,.25f,0,.75f,false,true,true,bite,1}},biteEdges[]={{0,0,0,1,true,true,true,back,1}},chewEdges[]={{3,.25f,0,.75f,true,true,true,swallow,1}},swallowEdges[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker biteEvents[]={{.8333333f,FusionSourceGraph313Event::PlantChompBite41,0},{1.1666666f,FusionSourceGraph313Event::PlantToChew41,0}},swallowEvents[]={{1.5166667f,FusionSourceGraph313Event::PlantChomperSwallow951_41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,idleEdges,1,nullptr,0,-1},
 {"bite","bite",1.3333334f,1,false,1,false,biteEdges,1,biteEvents,2,-1},
 {"chew","chew",1.3333334f,1,true,1,false,chewEdges,1,nullptr,0,-1},
 {"swallow","swallow_ulti",2,.8f,false,1,false,swallowEdges,1,swallowEvents,1,-1}};
inline constexpr uint8_t indices[]={0,1,2,3};
inline constexpr FusionSourceGraph313Layer layer={0,indices,4,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={951,states,4,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting,SourceAttackPhase41::GatlingShoot2};
inline bool ExternalFade(SourceAttackPhase41 from,SourceAttackPhase41 to,float seconds)
{return from==phases[1]&&to==phases[2]&&seconds==.5f*states[1].duration;}
inline const SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,false,FusionSourceGraph313Param::PlantSwallow41,nullptr,nullptr,nullptr,nullptr,nullptr,ExternalFade,FusionSourceGraph313Param::PlantBite41};
}
inline bool SourceBigChomper951AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&(!s.timeline.ready?!events:SourcePlantGraph41TimelineValid(SourceBigChomper951Graph41::profile,s.timeline,events,true));}
inline bool SourceBigChomper951Driver41(uint16_t kind)
{constexpr uint16_t ids[]={14,16,18,31,112,200,201,216,222,223,237,310,311,312,313,314,321,322,323,333,334,335};for(auto id:ids)if(id==kind)return true;return false;}
}
