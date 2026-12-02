// Actual source233 own controller/clip/transition data.
static const FusionSourceGraph313Condition garg41_233_cond0[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,1,0.0f}};
static const FusionSourceGraph313Condition garg41_233_cond1[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Jump,1,0.0f}};
static const FusionSourceGraph313Edge garg41_233_edges2[]={{3,0.25f,0.0f,0.9302325f,false,true,true,garg41_233_cond0,2},{4,0.25f,0.0f,0.93273544f,false,true,true,garg41_233_cond1,2}};
static const FusionSourceGraph313Marker garg41_233_marks2[]={{0.0f,FusionSourceGraph313Event::DieSound,0},{4.1666665f,FusionSourceGraph313Event::FallSound,0},{5.0f,FusionSourceGraph313Event::Destroy,0}};
static const FusionSourceGraph313Condition garg41_233_cond3[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,2,0.0f}};
static const FusionSourceGraph313Condition garg41_233_cond4[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Jump,1,0.0f}};
static const FusionSourceGraph313Edge garg41_233_edges5[]={{1,0.25f,0.0f,0.9117647f,true,true,true,garg41_233_cond3,2},{4,0.25f,0.0f,0.9117647f,false,true,true,garg41_233_cond4,2}};
static const FusionSourceGraph313Marker garg41_233_marks3[]={{1.8333334f,FusionSourceGraph313Event::Crash,0}};
static const FusionSourceGraph313Edge garg41_233_edges6[]={{1,0.25f,0.0f,0.88f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker garg41_233_marks4[]={{1.1666666f,FusionSourceGraph313Event::GargCrash2_41,0}};
static const uint8_t garg41_233_layer0[]={0,1,2,3,4};
static const FusionSourceGraph313Condition garg41_233_cond7[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge garg41_233_edges8[]={{2,0.25f,0.0f,0.75f,false,true,true,garg41_233_cond7,1}};
static const FusionSourceGraph313State garg41_233_states[]={{"idle","anim_walk",1.75f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",3.7166667f,0.4f,true,1,false,garg41_233_edges2,2,nullptr,0,-1},{"die","anim_death",5.0f,1.2f,false,0,false,nullptr,0,garg41_233_marks2,3,-1},{"attack","anim_walk",2.8333333f,0.9f,true,1,false,garg41_233_edges5,2,garg41_233_marks3,1,-1},{"jumpAttack","anim_walk",2.0833333f,1.0f,false,1,false,garg41_233_edges6,1,garg41_233_marks4,1,-1}};
static const FusionSourceGraph313Layer garg41_233_layers[]={{0,garg41_233_layer0,5,garg41_233_edges8,1,false}};
static const FusionSourceGraph313 garg41_233={233,garg41_233_states,5,garg41_233_layers,1};
