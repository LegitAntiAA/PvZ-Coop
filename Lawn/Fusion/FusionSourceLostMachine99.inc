// Actual source99 own controller/clip/transition data.
static const FusionSourceGraph313Condition lostmachine99_cond0[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,1,0.0f}};
static const FusionSourceGraph313Edge lostmachine99_edges1[]={{2,0.1f,0.0f,0.75f,false,true,true,lostmachine99_cond0,2}};
static const FusionSourceGraph313Condition lostmachine99_cond2[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,2,0.0f}};
static const FusionSourceGraph313Edge lostmachine99_edges3[]={{1,0.1f,0.0f,0.75f,false,true,true,lostmachine99_cond2,2}};
static const FusionSourceGraph313Marker lostmachine99_marks2[]={{0.6666667f,FusionSourceGraph313Event::Bite,0}};
static const FusionSourceGraph313Marker lostmachine99_marks3[]={{0.5f,FusionSourceGraph313Event::Destroy,0}};
static const FusionSourceGraph313Condition lostmachine99_cond4[]={{FusionSourceGraph313Param::Shoot,1,0.0f}};
static const FusionSourceGraph313Edge lostmachine99_edges5[]={{5,0.02f,0.0f,0.75f,false,true,true,lostmachine99_cond4,1}};
static const FusionSourceGraph313Edge lostmachine99_edges6[]={{4,0.0f,0.0f,1.0f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker lostmachine99_marks5[]={{0.25f,FusionSourceGraph313Event::Shoot,0}};
static const uint8_t lostmachine99_layer0[]={0,1,2,3};
static const FusionSourceGraph313Condition lostmachine99_cond7[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge lostmachine99_edges8[]={{3,0.25f,0.0f,0.75f,false,true,true,lostmachine99_cond7,1}};
static const uint8_t lostmachine99_layer1[]={4,5};
static const FusionSourceGraph313State lostmachine99_states[]={{"idle","anim_walk",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",2.0f,0.6f,true,1,false,lostmachine99_edges1,1,nullptr,0,-1},{"attack","anim_walk",1.0f,1.0f,true,1,false,lostmachine99_edges3,1,lostmachine99_marks2,1,-1},{"die","anim_death",0.5f,1.0f,false,1,false,nullptr,0,lostmachine99_marks3,1,-1},{"New State","anim_head1",0.0f,1.0f,false,0,true,lostmachine99_edges5,1,nullptr,0,-1},{"shoot","anim_head1",0.41666666f,1.0f,false,1,false,lostmachine99_edges6,1,lostmachine99_marks5,1,-1}};
static const FusionSourceGraph313Layer lostmachine99_layers[]={{0,lostmachine99_layer0,4,lostmachine99_edges8,1,false},{4,lostmachine99_layer1,2,nullptr,0,true}};
static const FusionSourceGraph313 lostmachine99={99,lostmachine99_states,6,lostmachine99_layers,2};
