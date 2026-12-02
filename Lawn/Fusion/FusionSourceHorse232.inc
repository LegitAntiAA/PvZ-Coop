// Actual source232 own controller, exact clip keys and transition data.
static const FusionSourceGraph313Marker horse232_marks1[]={{0.0f,FusionSourceGraph313Event::Destroy,0}};
static const uint8_t horse232_layer0[]={0,1,2};
static const FusionSourceGraph313Condition horse232_cond0[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge horse232_edges1[]={{1,0.25f,0.0f,0.75f,false,true,true,horse232_cond0,1}};
static const FusionSourceGraph313State horse232_states[]={{"idle","anim_walk",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"die","anim_death",1.3333334f,1.0f,false,0,false,nullptr,0,horse232_marks1,1,-1},{"walk","anim_walk",0.6666667f,0.9f,true,1,false,nullptr,0,nullptr,0,-1}};
static const FusionSourceGraph313Layer horse232_layers[]={{0,horse232_layer0,3,horse232_edges1,1,false}};
static const FusionSourceGraph313 horse232={232,horse232_states,3,horse232_layers,1};
