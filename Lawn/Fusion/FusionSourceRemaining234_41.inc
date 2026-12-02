// Source4.1 own controller; raw clips/conditions/events retained.
static const FusionSourceGraph313Marker remaining234_marks2[]={{0.25f,FusionSourceGraph313Event::Pop,0},{1.0f,FusionSourceGraph313Event::Destroy,0}};
static const FusionSourceGraph313Marker remaining234_marks4[]={{0.25f,FusionSourceGraph313Event::Pop,0},{1.0f,FusionSourceGraph313Event::Destroy,0}};
static const uint8_t remaining234_layer0[]={0,1,2,3,4};
static const FusionSourceGraph313Condition remaining234_cond0[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge remaining234_edges1[]={{2,0.25f,0.0f,0.75f,false,true,true,remaining234_cond0,1}};
static const uint8_t remaining234_layer1[]={5};
static const FusionSourceGraph313State remaining234_states[]={{"idle","anim_walk",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"pop","anim_walk",1.0f,1.0f,false,1,false,nullptr,0,remaining234_marks2,2,-1},{"landwalk","anim_walk",0.33333334f,0.3f,true,1,false,nullptr,0,nullptr,0,-1},{"landdie","anim_walk",1.0f,1.0f,false,0,false,nullptr,0,remaining234_marks4,2,-1},{"water","anim_head1",0.21666667f,1.0f,true,1,false,nullptr,0,nullptr,0,-1}};
static const FusionSourceGraph313Layer remaining234_layers[]={{0,remaining234_layer0,5,remaining234_edges1,1,false},{5,remaining234_layer1,1,nullptr,0,true}};
static const FusionSourceGraph313 remaining234={234,remaining234_states,6,remaining234_layers,2};
