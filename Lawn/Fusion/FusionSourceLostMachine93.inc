// Actual source93 own controller/clip/transition data.
static const FusionSourceGraph313Condition lostmachine93_cond0[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,1,0.0f}};
static const FusionSourceGraph313Edge lostmachine93_edges1[]={{2,0.1f,0.0f,0.75f,false,true,true,lostmachine93_cond0,2}};
static const FusionSourceGraph313Condition lostmachine93_cond2[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,2,0.0f}};
static const FusionSourceGraph313Edge lostmachine93_edges3[]={{1,0.1f,0.0f,0.75f,false,true,true,lostmachine93_cond2,2}};
static const FusionSourceGraph313Marker lostmachine93_marks2[]={{0.41666666f,FusionSourceGraph313Event::Bite,0},{1.4166666f,FusionSourceGraph313Event::Bite,0}};
static const FusionSourceGraph313Marker lostmachine93_marks3[]={{0.5f,FusionSourceGraph313Event::Destroy,0}};
static const uint8_t lostmachine93_layer0[]={0,1,2,3};
static const FusionSourceGraph313Condition lostmachine93_cond4[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge lostmachine93_edges5[]={{3,0.25f,0.0f,0.75f,false,true,true,lostmachine93_cond4,1}};
static const FusionSourceGraph313State lostmachine93_states[]={{"idle","anim_walk",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",2.0f,0.6f,true,1,false,lostmachine93_edges1,1,nullptr,0,-1},{"attack","anim_walk",2.0f,1.0f,true,1,false,lostmachine93_edges3,1,lostmachine93_marks2,2,-1},{"die","anim_death",0.5f,1.0f,false,1,false,nullptr,0,lostmachine93_marks3,1,-1}};
static const FusionSourceGraph313Layer lostmachine93_layers[]={{0,lostmachine93_layer0,4,lostmachine93_edges5,1,false}};
static const FusionSourceGraph313 lostmachine93={93,lostmachine93_states,4,lostmachine93_layers,1};
