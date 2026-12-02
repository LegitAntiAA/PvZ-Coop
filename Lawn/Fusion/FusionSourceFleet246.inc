// Actual source246 own controller/clip/transition data.
static const FusionSourceGraph313Condition fleet246_cond0[]={{FusionSourceGraph313Param::Shooting,1,0.0f}};
static const FusionSourceGraph313Edge fleet246_edges1[]={{3,0.123996615f,0.0f,0.92473817f,false,true,true,fleet246_cond0,1}};
static const FusionSourceGraph313Condition fleet246_cond2[]={{FusionSourceGraph313Param::Shooting,2,0.0f}};
static const FusionSourceGraph313Edge fleet246_edges3[]={{1,0.36867356f,0.0f,0.95696324f,true,true,true,fleet246_cond2,1}};
static const FusionSourceGraph313Marker fleet246_marks2[]={{1.5f,FusionSourceGraph313Event::Shoot,0}};
static const FusionSourceGraph313Condition fleet246_cond4[]={{FusionSourceGraph313Param::Shooting,2,0.0f}};
static const FusionSourceGraph313Edge fleet246_edges5[]={{2,0.0f,0.0f,1.0f,true,true,true,nullptr,0},{1,0.17041889f,0.0f,0.6591622f,false,true,true,fleet246_cond4,1}};
static const FusionSourceGraph313Marker fleet246_marks4[]={{0.6f,FusionSourceGraph313Event::FallSound,0},{0.85f,FusionSourceGraph313Event::Destroy,0}};
static const uint8_t fleet246_layer0[]={0,1,2,3,4};
static const FusionSourceGraph313Condition fleet246_cond6[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge fleet246_edges7[]={{4,0.25f,0.0f,0.75f,false,true,true,fleet246_cond6,1}};
static const FusionSourceGraph313State fleet246_states[]={{"idle","anim_walk",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",2.0f,1.0f,true,1,false,fleet246_edges1,1,nullptr,0,-1},{"shoot","anim_walk",2.5f,1.0f,true,1,false,fleet246_edges3,1,fleet246_marks2,1,-1},{"preshoot","anim_walk",0.5f,1.0f,false,0,false,fleet246_edges5,2,nullptr,0,-1},{"die","anim_death",0.85f,1.0f,false,1,false,nullptr,0,fleet246_marks4,2,-1}};
static const FusionSourceGraph313Layer fleet246_layers[]={{0,fleet246_layer0,5,fleet246_edges7,1,false}};
static const FusionSourceGraph313 fleet246={246,fleet246_states,5,fleet246_layers,1};
