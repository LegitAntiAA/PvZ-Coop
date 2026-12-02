// Actual source132 BedRockSnowZombie serialized Snow controller and root motion.
static const FusionSourceGraph313Condition bedrock132_cond0[]={{FusionSourceGraph313Param::Attacking,1,0.0f},{FusionSourceGraph313Param::Speed,3,0.0f}};
static const FusionSourceGraph313Edge bedrock132_edges1[]={{2,0.25f,0.0f,0.9090909f,false,true,true,bedrock132_cond0,2}};
static const FusionSourceGraph313Condition bedrock132_cond2[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,2,0.0f}};
static const FusionSourceGraph313Edge bedrock132_edges3[]={{1,0.25f,0.0f,0.8888889f,false,true,true,bedrock132_cond2,2}};
static const FusionSourceGraph313Marker bedrock132_markers2[]={{0.8333333f,FusionSourceGraph313Event::Bite,0},{1.75f,FusionSourceGraph313Event::Bite,0}};
static const FusionSourceGraph313Marker bedrock132_markers3[]={{1.6666666f,FusionSourceGraph313Event::FallSound,0},{2.1666667f,FusionSourceGraph313Event::Destroy,0}};
static const uint8_t bedrock132_layer0[]={0,1,2,3};
static const FusionSourceGraph313Condition bedrock132_cond4[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge bedrock132_edges5[]={{3,0.25f,0.0f,0.75f,false,true,true,bedrock132_cond4,1}};
static const FusionSourceGraph313State bedrock132_states[]={{"idle","anim_walk",1.25f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",2.75f,0.6f,true,1,false,bedrock132_edges1,1,nullptr,0,-1},{"eat","anim_eat",2.25f,1.5f,true,1,false,bedrock132_edges3,1,bedrock132_markers2,2,-1},{"death","anim_death",2.1666667f,1.0f,false,1,false,nullptr,0,bedrock132_markers3,2,-1}};
static const FusionSourceGraph313Layer bedrock132_layers[]={{0,bedrock132_layer0,4,bedrock132_edges5,1,false}};
static const FusionSourceGraph313 bedrock132={132,bedrock132_states,4,bedrock132_layers,1};
