// Actual source252 own controller, exact clip keys and transition data.
static const FusionSourceGraph313Marker horse252_marks2[]={{4.0f,FusionSourceGraph313Event::HorseMountGone41,0},{4.5f,FusionSourceGraph313Event::HorseRevive41,0}};
static const FusionSourceGraph313Marker horse252_marks4[]={{0.25f,FusionSourceGraph313Event::Shoot,0},{0.41666666f,FusionSourceGraph313Event::Shoot,0},{0.5833333f,FusionSourceGraph313Event::Shoot,0},{0.75f,FusionSourceGraph313Event::Shoot,0},{0.9166667f,FusionSourceGraph313Event::Shoot,0},{1.0833334f,FusionSourceGraph313Event::Shoot,0}};
static const FusionSourceGraph313Marker horse252_marks6[]={{0.5833333f,FusionSourceGraph313Event::HorseFlagUp41,0}};
static const uint8_t horse252_layer0[]={0,1,2};
static const FusionSourceGraph313Condition horse252_cond0[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge horse252_edges1[]={{2,0.25f,0.0f,0.75f,false,true,true,horse252_cond0,1}};
static const uint8_t horse252_layer1[]={3,4};
static const FusionSourceGraph313Condition horse252_cond2[]={{FusionSourceGraph313Param::Shoot,1,0.0f}};
static const FusionSourceGraph313Edge horse252_edges3[]={{4,0.25f,0.0f,0.75f,false,true,true,horse252_cond2,1}};
static const uint8_t horse252_layer2[]={5,6};
static const FusionSourceGraph313Condition horse252_cond4[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Throw,1,0.0f}};
static const FusionSourceGraph313Edge horse252_edges5[]={{6,0.25f,0.0f,0.75f,false,true,true,horse252_cond4,2}};
static const FusionSourceGraph313State horse252_states[]={{"idle","anim_walk",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",1.3333334f,0.5f,true,1,false,nullptr,0,nullptr,0,-1},{"hit","anim_walk",4.5f,1.0f,false,0,false,nullptr,0,horse252_marks2,2,-1},{"New State","anim_head1",0.0f,1.0f,false,0,true,nullptr,0,nullptr,0,-1},{"shoot","anim_head1",1.25f,1.0f,false,1,false,nullptr,0,horse252_marks4,6,-1},{"New State","anim_head1",0.0f,1.0f,false,0,true,nullptr,0,nullptr,0,-1},{"flagup","anim_head1",1.45f,1.0f,false,1,false,nullptr,0,horse252_marks6,1,-1}};
static const FusionSourceGraph313Layer horse252_layers[]={{0,horse252_layer0,3,horse252_edges1,1,false},{3,horse252_layer1,2,horse252_edges3,1,true},{5,horse252_layer2,2,horse252_edges5,1,true}};
static const FusionSourceGraph313 horse252={252,horse252_states,7,horse252_layers,3};
