// Actual source70 own controller, exact clip keys and transition data.
static const FusionSourceGraph313Marker horse70_marks2[]={{0.0f,FusionSourceGraph313Event::Destroy,0}};
static const FusionSourceGraph313Marker horse70_marks3[]={{4.0f,FusionSourceGraph313Event::HorseMountGone41,0},{4.5f,FusionSourceGraph313Event::HorseRevive41,0}};
static const FusionSourceGraph313Marker horse70_marks5[]={{0.25f,FusionSourceGraph313Event::Shoot,0},{0.41666666f,FusionSourceGraph313Event::Shoot,0},{0.5833333f,FusionSourceGraph313Event::Shoot,0},{0.75f,FusionSourceGraph313Event::Shoot,0}};
static const FusionSourceGraph313Marker horse70_marks7[]={{0.5833333f,FusionSourceGraph313Event::HorseFlagUp41,0}};
static const uint8_t horse70_layer0[]={0,1,2,3};
static const FusionSourceGraph313Condition horse70_cond0[]={{FusionSourceGraph313Param::Die,1,0.0f},{FusionSourceGraph313Param::Wait,2,0.0f}};
static const FusionSourceGraph313Condition horse70_cond1[]={{FusionSourceGraph313Param::Die,1,0.0f},{FusionSourceGraph313Param::Wait,1,0.0f}};
static const FusionSourceGraph313Edge horse70_edges2[]={{2,0.25f,0.0f,0.75f,false,true,true,horse70_cond0,2},{3,0.25f,0.0f,0.75f,false,true,true,horse70_cond1,2}};
static const uint8_t horse70_layer1[]={4,5};
static const FusionSourceGraph313Condition horse70_cond3[]={{FusionSourceGraph313Param::Shoot,1,0.0f}};
static const FusionSourceGraph313Edge horse70_edges4[]={{5,0.25f,0.0f,0.75f,false,true,true,horse70_cond3,1}};
static const uint8_t horse70_layer2[]={6,7};
static const FusionSourceGraph313Condition horse70_cond5[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Throw,1,0.0f}};
static const FusionSourceGraph313Edge horse70_edges6[]={{7,0.25f,0.0f,0.75f,false,true,true,horse70_cond5,2}};
static const FusionSourceGraph313State horse70_states[]={{"idle","anim_walk",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",1.3333334f,0.5f,true,1,false,nullptr,0,nullptr,0,-1},{"die","anim_death",1.3333334f,1.0f,false,1,false,nullptr,0,horse70_marks2,1,-1},{"hit","anim_walk",4.5f,1.0f,false,0,false,nullptr,0,horse70_marks3,2,-1},{"New State","anim_head1",0.0f,1.0f,false,0,true,nullptr,0,nullptr,0,-1},{"shoot","anim_head1",1.0f,1.0f,false,1,false,nullptr,0,horse70_marks5,4,-1},{"New State","anim_head1",0.0f,1.0f,false,0,true,nullptr,0,nullptr,0,-1},{"flagup","anim_head1",1.45f,1.0f,false,1,false,nullptr,0,horse70_marks7,1,-1}};
static const FusionSourceGraph313Layer horse70_layers[]={{0,horse70_layer0,4,horse70_edges2,2,false},{4,horse70_layer1,2,horse70_edges4,1,true},{6,horse70_layer2,2,horse70_edges6,1,true}};
static const FusionSourceGraph313 horse70={70,horse70_states,8,horse70_layers,3};
