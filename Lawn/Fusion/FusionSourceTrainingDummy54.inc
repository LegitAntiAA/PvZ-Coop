// Actual source54 TrainingDummy serialized TrainingDummy controller and root motion.
static const FusionSourceGraph313Marker dummy54_markers1[]={{1.0f,FusionSourceGraph313Event::FallSound,0},{1.3333334f,FusionSourceGraph313Event::Destroy,0}};
static const uint8_t dummy54_layer0[]={0,1,2};
static const FusionSourceGraph313Condition dummy54_cond0[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge dummy54_edges1[]={{1,0.25f,0.0f,0.75f,false,true,true,dummy54_cond0,1}};
static const uint8_t dummy54_layer1[]={3};
static const FusionSourceGraph313State dummy54_states[]={{"idle","anim_walk",2.0f,0.7f,true,1,false,nullptr,0,nullptr,0,-1},{"die","anim_death",1.3333334f,1.0f,false,1,false,nullptr,0,dummy54_markers1,2,-1},{"walk","anim_walk",2.0f,0.7f,true,1,false,nullptr,0,nullptr,0,-1},{"New State","anim_head1",0.0f,1.0f,false,0,true,nullptr,0,nullptr,0,-1}};
static const FusionSourceGraph313Layer dummy54_layers[]={{0,dummy54_layer0,3,dummy54_edges1,1,false},{3,dummy54_layer1,1,nullptr,0,false}};
static const FusionSourceGraph313 dummy54={54,dummy54_states,4,dummy54_layers,2};
