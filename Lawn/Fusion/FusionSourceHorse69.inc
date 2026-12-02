// Actual source69 own controller, exact clip keys and transition data.
static const FusionSourceGraph313Edge horse69_edges0[]={{3,0.25f,0.0f,0.8846154f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker horse69_marks1[]={{0.85f,FusionSourceGraph313Event::FallSound,0},{1.1666666f,FusionSourceGraph313Event::Destroy,0}};
static const FusionSourceGraph313Condition horse69_cond1[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Stop,1,0.0f}};
static const FusionSourceGraph313Edge horse69_edges2[]={{4,0.05f,0.0f,0.9252928f,false,true,true,horse69_cond1,2}};
static const FusionSourceGraph313Edge horse69_edges3[]={{5,0.25f,0.0f,0.8846154f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Edge horse69_edges4[]={{2,0.25f,0.0f,0.875f,true,true,true,nullptr,0}};
static const uint8_t horse69_layer0[]={0,1,2,3,4,5};
static const FusionSourceGraph313Condition horse69_cond5[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge horse69_edges6[]={{1,0.25f,0.0f,0.75f,false,true,true,horse69_cond5,1}};
static const FusionSourceGraph313State horse69_states[]={{"idle","anim_walk",2.1666667f,1.0f,false,1,false,horse69_edges0,1,nullptr,0,-1},{"die","anim_death",1.1666666f,1.0f,false,1,false,nullptr,0,horse69_marks1,2,-1},{"walk","anim_walk",1.0666667f,0.7f,true,1,false,horse69_edges2,1,nullptr,0,-1},{"idle 1","anim_walk",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"wait","anim_walk",1.3333334f,1.0f,false,1,false,horse69_edges3,1,nullptr,0,-1},{"wating","anim_walk",3.0f,1.0f,false,1,false,horse69_edges4,1,nullptr,0,int16_t(FusionSourceGraph313Event::FallComplete)}};
static const FusionSourceGraph313Layer horse69_layers[]={{0,horse69_layer0,6,horse69_edges6,1,false}};
static const FusionSourceGraph313 horse69={69,horse69_states,6,horse69_layers,1};
