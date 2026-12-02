// Actual source251 own controller, exact clip keys and transition data.
static const FusionSourceGraph313Marker horse251_marks2[]={{4.0f,FusionSourceGraph313Event::HorseMountGone41,0},{4.5f,FusionSourceGraph313Event::HorseRevive41,0}};
static const FusionSourceGraph313Condition horse251_cond0[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Crash,1,0.0f}};
static const FusionSourceGraph313Edge horse251_edges1[]={{4,0.0f,0.0f,0.625f,false,true,true,horse251_cond0,2}};
static const FusionSourceGraph313Edge horse251_edges2[]={{1,0.25f,0.0f,0.875f,true,true,true,nullptr,0}};
static const uint8_t horse251_layer0[]={0,1,2,3,4};
static const FusionSourceGraph313Condition horse251_cond3[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge horse251_edges4[]={{2,0.25f,0.0f,0.75f,false,true,true,horse251_cond3,1}};
static const FusionSourceGraph313State horse251_states[]={{"idle","anim_walk",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",1.3333334f,0.5f,true,1,false,nullptr,0,nullptr,0,-1},{"hit","anim_walk",4.5f,1.0f,false,1,false,nullptr,0,horse251_marks2,2,-1},{"run","anim_walk",1.0f,1.0f,true,1,false,horse251_edges1,1,nullptr,0,-1},{"hit2","anim_walk",2.0f,1.0f,false,1,false,horse251_edges2,1,nullptr,0,-1}};
static const FusionSourceGraph313Layer horse251_layers[]={{0,horse251_layer0,5,horse251_edges4,1,false}};
static const FusionSourceGraph313 horse251={251,horse251_states,5,horse251_layers,1};
