// Actual source71 own controller/clip/transition data.
static const FusionSourceGraph313Condition boatsub71_cond0[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Pop,1,0.0f}};
static const FusionSourceGraph313Edge boatsub71_edges1[]={{2,0.051412463f,0.0f,0.9555085f,false,true,true,boatsub71_cond0,2}};
static const FusionSourceGraph313Marker boatsub71_marks2[]={{0.53333336f,FusionSourceGraph313Event::Pop,0},{1.0f,FusionSourceGraph313Event::BoatPopOver41,0}};
static const uint8_t boatsub71_layer0[]={0,1,2};
static const uint8_t boatsub71_layer1[]={3};
static const FusionSourceGraph313State boatsub71_states[]={{"idle","anim_walk",2.0166667f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",2.0f,0.8333333f,true,1,false,boatsub71_edges1,1,nullptr,0,-1},{"pop","anim_walk",1.0166667f,1.0f,false,1,false,nullptr,0,boatsub71_marks2,2,-1},{"water","anim_head1",0.21666667f,1.0f,true,1,false,nullptr,0,nullptr,0,-1}};
static const FusionSourceGraph313Layer boatsub71_layers[]={{0,boatsub71_layer0,3,nullptr,0,false},{3,boatsub71_layer1,1,nullptr,0,true}};
static const FusionSourceGraph313 boatsub71={71,boatsub71_states,4,boatsub71_layers,2};
