// Exact source4.1 FlagZombie controller; only layer1 is runtime-owned.
#include "FusionSourceGraph313.h"
namespace LawnFusion {namespace {
static const FusionSourceGraph313Condition flag1_conditions0[]={{FusionSourceGraph313Param::Speed,3,0.f},{FusionSourceGraph313Param::Attacking,1,0.f}};
static const FusionSourceGraph313Edge flag1_edges1[]={{3,0.25f,0.f,0.86956525f,false,true,true,flag1_conditions0,2}};
static const FusionSourceGraph313Marker flag1_markers2[]={{1.f,FusionSourceGraph313Event::FallSound,0},{1.3333334f,FusionSourceGraph313Event::Destroy,0}};
static const FusionSourceGraph313Condition flag1_conditions2[]={{FusionSourceGraph313Param::Speed,3,0.f},{FusionSourceGraph313Param::Attacking,2,0.f}};
static const FusionSourceGraph313Edge flag1_edges3[]={{1,0.25f,0.f,0.8148148f,false,true,true,flag1_conditions2,2}};
static const FusionSourceGraph313Marker flag1_markers3[]={{0.33333334f,FusionSourceGraph313Event::Bite,0},{1.1f,FusionSourceGraph313Event::Bite,0}};
static const FusionSourceGraph313Condition flag1_conditions4[]={{FusionSourceGraph313Param::Speed,3,0.f},{FusionSourceGraph313Param::Attacking,2,0.f}};
static const FusionSourceGraph313Edge flag1_edges5[]={{5,0.25f,0.f,0.8148148f,false,true,true,flag1_conditions4,2}};
static const FusionSourceGraph313Marker flag1_markers4[]={{0.33333334f,FusionSourceGraph313Event::Bite,0},{1.1f,FusionSourceGraph313Event::Bite,0}};
static const FusionSourceGraph313Condition flag1_conditions6[]={{FusionSourceGraph313Param::Speed,3,0.f},{FusionSourceGraph313Param::Attacking,1,0.f}};
static const FusionSourceGraph313Edge flag1_edges7[]={{4,0.25f,0.f,0.86956525f,false,true,true,flag1_conditions6,2}};
static const uint8_t flag1_layerStates0[]={0,1,2,3,4,5};
static const FusionSourceGraph313Condition flag1_conditions8[]={{FusionSourceGraph313Param::Die,1,0.f}};
static const FusionSourceGraph313Edge flag1_edges9[]={{2,0.25f,0.f,0.75f,false,true,true,flag1_conditions8,1}};
static const uint8_t flag1_layerStates1[]={6};
static const FusionSourceGraph313State flag1_states[]={{"idle","anim_idle",2.f,1.f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk2",1.9166666f,1.f,true,1,false,flag1_edges1,1,nullptr,0,-1},{"die","anim_death",1.3333334f,1.f,false,1,false,nullptr,0,flag1_markers2,2,-1},{"attack","anim_eat",1.35f,1.f,true,1,false,flag1_edges3,1,flag1_markers3,2,-1},{"attack2","anim_eat2",1.35f,1.f,true,1,false,flag1_edges5,1,flag1_markers4,2,-1},{"walk_","anim_walk2",1.9166666f,1.f,true,1,false,flag1_edges7,1,nullptr,0,-1},{"New State","anim_walk",0.6666667f,1.f,true,1,false,nullptr,0,nullptr,0,-1}};
static const FusionSourceGraph313Layer flag1_layers[]={{0,flag1_layerStates0,6,flag1_edges9,1,false},{6,flag1_layerStates1,1,nullptr,0,true}};
static const FusionSourceGraph313 flag1_graph={1,flag1_states,7,flag1_layers,2};
}
const FusionSourceGraph313* FindFusionFlag41Graph(uint16_t kind){return kind==1?&flag1_graph:nullptr;}
}
