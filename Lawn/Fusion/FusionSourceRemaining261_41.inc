// Source4.1 own controller; raw clips/conditions/events retained.
static const FusionSourceGraph313Condition remaining261_cond0[]={{FusionSourceGraph313Param::JacksonPoint363,1,0.0f}};
static const FusionSourceGraph313Edge remaining261_edges1[]={{3,0.101216495f,0.0f,0.8785402f,true,true,true,remaining261_cond0,1}};
static const FusionSourceGraph313Marker remaining261_marks2[]={{0.8333333f,FusionSourceGraph313Event::JacksonTurn363,0}};
static const FusionSourceGraph313Edge remaining261_edges2[]={{2,0.05470395f,0.0f,0.9682137f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker remaining261_marks3[]={{0.6666667f,FusionSourceGraph313Event::JacksonSummon363,0}};
static const uint8_t remaining261_layer0[]={0,1};
static const uint8_t remaining261_layer1[]={2,3};
static const FusionSourceGraph313State remaining261_states[]={{"idle","anim_walk",1.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",1.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"QuickJacksonZombie::idle","anim_head1",0.8333333f,1.0f,true,1,false,remaining261_edges1,1,remaining261_marks2,1,-1},{"QuickJacksonZombie::point","anim_head1",2.3333333f,1.0f,false,1,false,remaining261_edges2,1,remaining261_marks3,1,-1}};
static const FusionSourceGraph313Layer remaining261_layers[]={{0,remaining261_layer0,2,nullptr,0,false},{2,remaining261_layer1,2,nullptr,0,false}};
static const FusionSourceGraph313 remaining261={261,remaining261_states,4,remaining261_layers,2};
