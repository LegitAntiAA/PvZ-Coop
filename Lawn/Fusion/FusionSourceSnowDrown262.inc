// Actual SnowFootballDrown262 controller graph.
static const FusionSourceGraph313Condition snow262_cond0[]={{FusionSourceGraph313Param::Throw,1,0.0f},{FusionSourceGraph313Param::Speed,3,0.0f}};
static const FusionSourceGraph313Edge snow262_edges1[]={{3,0.25f,0.0f,0.9166667f,false,true,true,snow262_cond0,2}};
static const FusionSourceGraph313Marker snow262_markers2[]={{1.5f,FusionSourceGraph313Event::FallSound,0},{2.1666667f,FusionSourceGraph313Event::Destroy,0}};
static const FusionSourceGraph313Edge snow262_edges2[]={{5,0.25f,0.0f,0.85f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker snow262_markers3[]={{0.6666667f,FusionSourceGraph313Event::Throw,0},{0.8833333f,FusionSourceGraph313Event::Throw,0},{1.1f,FusionSourceGraph313Event::Throw,0}};
static const FusionSourceGraph313Condition snow262_cond3[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,2,0.0f}};
static const FusionSourceGraph313Edge snow262_edges4[]={{5,0.25f,0.0f,0.5f,false,true,true,snow262_cond3,2}};
static const FusionSourceGraph313Marker snow262_markers4[]={{0.21666667f,FusionSourceGraph313Event::Bite,0}};
static const FusionSourceGraph313Condition snow262_cond5[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,1,0.0f}};
static const FusionSourceGraph313Edge snow262_edges6[]={{4,0.25f,0.0f,0.9166667f,false,true,true,snow262_cond5,2}};
static const uint8_t snow262_layer0[]={0,1,2,3,4,5};
static const FusionSourceGraph313Condition snow262_cond7[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge snow262_edges8[]={{2,0.25f,0.0f,0.75f,false,true,true,snow262_cond7,1}};
static const FusionSourceGraph313State snow262_states[]={{"idle","anim_walk",1.5f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",3.0f,2.5f,true,1,false,snow262_edges1,1,nullptr,0,-1},{"die","anim_death",2.1666667f,1.8f,false,1,false,nullptr,0,snow262_markers2,2,-1},{"throw","anim_eat",1.5f,1.0f,false,1,false,snow262_edges2,1,snow262_markers3,3,-1},{"attack","anim_eat",0.5f,1.0f,true,1,false,snow262_edges4,1,snow262_markers4,1,-1},{"run2","anim_walk",3.0f,2.5f,true,1,false,snow262_edges6,1,nullptr,0,-1}};
static const FusionSourceGraph313Layer snow262_layers[]={{0,snow262_layer0,6,snow262_edges8,1,false}};
static const FusionSourceGraph313 snow262={262,snow262_states,6,snow262_layers,1};
