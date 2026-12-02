// Actual Source75 HypnoJalapenoPickaxe controller.
static const FusionSourceGraph313Condition hypick75_cond0[]={{FusionSourceGraph313Param::Attacking,1,0.0f},{FusionSourceGraph313Param::Speed,3,0.0f}};
static const FusionSourceGraph313Edge hypick75_edges1[]={{2,0.25f,0.0f,0.9166667f,false,true,true,hypick75_cond0,2}};
static const FusionSourceGraph313Marker hypick75_markers1[]={{0.0f,FusionSourceGraph313Event::FallComplete,0}};
static const FusionSourceGraph313Condition hypick75_cond2[]={{FusionSourceGraph313Param::Attacking,2,0.0f},{FusionSourceGraph313Param::Speed,3,0.0f}};
static const FusionSourceGraph313Edge hypick75_edges3[]={{1,0.25f,0.0f,0.90625f,false,true,true,hypick75_cond2,2}};
static const FusionSourceGraph313Marker hypick75_markers2[]={{0.8333333f,FusionSourceGraph313Event::Bite,0},{1.5666667f,FusionSourceGraph313Event::Bite,0}};
static const FusionSourceGraph313Marker hypick75_markers3[]={{3.4166667f,FusionSourceGraph313Event::Destroy,0}};
static const FusionSourceGraph313Edge hypick75_edges4[]={{1,0.25f,0.0f,0.9f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker hypick75_markers4[]={{1.3333334f,FusionSourceGraph313Event::Land,0}};
static const FusionSourceGraph313Condition hypick75_cond5[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Rise,1,0.0f}};
static const FusionSourceGraph313Edge hypick75_edges6[]={{4,0.02f,0.0f,1.0f,false,true,true,hypick75_cond5,2}};
static const uint8_t hypick75_layer0[]={0,1,2,3,4,5};
static const FusionSourceGraph313Condition hypick75_cond7[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge hypick75_edges8[]={{3,0.25f,0.0f,0.75f,false,true,true,hypick75_cond7,1}};
static const FusionSourceGraph313State hypick75_states[]={{"idle","anim_walk",1.4166666f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"walk2","anim_walk2",3.0f,0.5f,true,1,false,hypick75_edges1,1,hypick75_markers1,1,-1},{"attack","anim_eat",2.0f,1.8f,true,1,false,hypick75_edges3,1,hypick75_markers2,2,-1},{"death","anim_death",3.4166667f,2.0f,false,1,false,nullptr,0,hypick75_markers3,1,-1},{"rise","anim_eat",2.5f,1.0f,false,1,false,hypick75_edges4,1,hypick75_markers4,1,int16_t(FusionSourceGraph313Event::FallComplete)},{"walk","anim_walk",1.35f,1.0f,true,1,false,hypick75_edges6,1,nullptr,0,-1}};
static const FusionSourceGraph313Layer hypick75_layers[]={{0,hypick75_layer0,6,hypick75_edges8,1,false}};
static const FusionSourceGraph313 hypick75={75,hypick75_states,6,hypick75_layers,1};
