#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion { namespace SourceDoomFume1043Graph41 {
inline constexpr FusionSourceGraph313Condition c0_0[]={{FusionSourceGraph313Param::Shoot,1,0.0f}};
inline constexpr FusionSourceGraph313Edge e0[]={{1,0.25f,0.0f,0.75f,false,true,true,c0_0,1}};
inline constexpr FusionSourceGraph313Edge e1[]={{2,0.1813333f,0.0f,0.8773655f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Condition c2_0[]={{FusionSourceGraph313Param::PlantBackToIdle41,1,0.0f}};
inline constexpr FusionSourceGraph313Edge e2[]={{0,0.25f,0.0f,0.75f,false,true,true,c2_0,1}};
inline constexpr FusionSourceGraph313Marker markers[]={{.35f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states[]={{"idle","idle",2.0f,1.0f,true,1,false,e0,1,nullptr,0,-1},
{"shoot","shoot",1.55f,1.0f,false,1,false,e1,1,markers,1,-1},
{"rest","rest",2.0166667f,1.0f,true,1,false,e2,1,nullptr,0,int16_t(FusionSourceGraph313Event::PlantDefaultStatus41)}};
inline constexpr uint8_t indices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer layers[]={{0,indices,3,nullptr,0,false}};
inline constexpr FusionSourceGraph313 graph={1043,states,3,layers,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,false,FusionSourceGraph313Param::PlantBackToIdle41};
}
inline bool SourceDoomFume1043AttackValid41(const SourcePlantAttack41State&s,uint32_t events){return s.policy==SourcePlantAttack41Policy::DamageOnly&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceDoomFume1043Graph41::profile,s.timeline,events,false):events==0);}
}
