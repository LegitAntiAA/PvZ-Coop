// Actual source94 own controller/clip/transition data.
static const FusionSourceGraph313Condition lostmachine94_cond0[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,1,0.0f}};
static const FusionSourceGraph313Edge lostmachine94_edges1[]={{2,0.1f,0.0f,0.75f,false,true,true,lostmachine94_cond0,2}};
static const FusionSourceGraph313Condition lostmachine94_cond2[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,2,0.0f}};
static const FusionSourceGraph313Edge lostmachine94_edges3[]={{1,0.1f,0.0f,0.75f,false,true,true,lostmachine94_cond2,2}};
static const FusionSourceGraph313Marker lostmachine94_marks2[]={{0.41666666f,FusionSourceGraph313Event::Bite,0}};
static const FusionSourceGraph313Marker lostmachine94_marks3[]={{0.5f,FusionSourceGraph313Event::Destroy,0}};
static const uint8_t lostmachine94_layer0[]={0,1,2,3};
static const FusionSourceGraph313Condition lostmachine94_cond4[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge lostmachine94_edges5[]={{3,0.25f,0.0f,0.75f,false,true,true,lostmachine94_cond4,1}};
static const FusionSourceGraph313State lostmachine94_states[]={{"idle","anim_walk",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",2.0f,0.6f,true,1,false,lostmachine94_edges1,1,nullptr,0,-1},{"attack","anim_walk",1.0f,1.0f,true,1,false,lostmachine94_edges3,1,lostmachine94_marks2,1,-1},{"die","anim_death",0.5f,1.0f,false,1,false,nullptr,0,lostmachine94_marks3,1,-1}};
static const FusionSourceGraph313Layer lostmachine94_layers[]={{0,lostmachine94_layer0,4,lostmachine94_edges5,1,false}};
static const FusionSourceGraph313 lostmachine94={94,lostmachine94_states,4,lostmachine94_layers,1};
