// Source4.1 own controller; raw clips/conditions/events retained.
static const FusionSourceGraph313Marker remaining260_marks1[]={{1.0833334f,FusionSourceGraph313Event::FallSound,0},{1.4166666f,FusionSourceGraph313Event::Destroy,0}};
static const FusionSourceGraph313Edge remaining260_edges0[]={{3,0.09262943f,0.0f,0.9508621f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker remaining260_marks2[]={{1.1333333f,FusionSourceGraph313Event::FootballCloud26041,0}};
static const FusionSourceGraph313Edge remaining260_edges1[]={{4,0.15897977f,0.0f,0.9478621f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker remaining260_marks3[]={{1.0833334f,FusionSourceGraph313Event::FootballFlag26041,0}};
static const FusionSourceGraph313Condition remaining260_cond2[]={{FusionSourceGraph313Param::Jump,1,0.0f}};
static const FusionSourceGraph313Edge remaining260_edges3[]={{5,0.25f,0.0f,0.875f,false,true,true,remaining260_cond2,1}};
static const FusionSourceGraph313Marker remaining260_marks5[]={{0.48333332f,FusionSourceGraph313Event::FootballJump26041,0}};
static const FusionSourceGraph313Condition remaining260_cond4[]={{FusionSourceGraph313Param::Jump,1,0.0f}};
static const FusionSourceGraph313Edge remaining260_edges5[]={{5,0.0f,0.0f,0.84571844f,false,true,true,remaining260_cond4,1}};
static const FusionSourceGraph313Edge remaining260_edges6[]={{6,0.0f,0.0f,1.0f,true,true,true,nullptr,0}};
static const uint8_t remaining260_layer0[]={0,1,2,3,4,5,6,7};
static const FusionSourceGraph313Condition remaining260_cond7[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge remaining260_edges8[]={{1,0.25f,0.0f,0.75f,false,true,true,remaining260_cond7,1}};
static const FusionSourceGraph313State remaining260_states[]={{"idle","anim_walk",1.8333334f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"die","anim_death",1.4166666f,1.2f,false,1,false,nullptr,0,remaining260_marks1,2,-1},{"enter","anim_walk",2.0f,1.0f,false,0,false,remaining260_edges0,1,remaining260_marks2,1,-1},{"land","anim_walk",1.25f,1.0f,false,0,false,remaining260_edges1,1,remaining260_marks3,1,int16_t(FusionSourceGraph313Event::RemainingDefault6_41)},{"walk","anim_walk",2.0f,1.7f,true,1,false,remaining260_edges3,1,nullptr,0,-1},{"jump","anim_walk",0.5f,1.0f,false,0,false,nullptr,0,remaining260_marks5,1,-1},{"roll","anim_walk",1.0f,0.4f,true,0,false,remaining260_edges5,1,nullptr,0,-1},{"enter2","anim_walk",0.6666667f,1.0f,false,0,false,remaining260_edges6,1,nullptr,0,int16_t(FusionSourceGraph313Event::RemainingDefault6_41)}};
static const FusionSourceGraph313Layer remaining260_layers[]={{0,remaining260_layer0,8,remaining260_edges8,1,false}};
static const FusionSourceGraph313 remaining260={260,remaining260_states,8,remaining260_layers,1};
