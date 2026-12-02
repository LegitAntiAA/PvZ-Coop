// Source4.1 own controller; raw clips/conditions/events retained.
static const FusionSourceGraph313Marker remaining135_marks1[]={{1.0f,FusionSourceGraph313Event::FallSound,0},{1.3333334f,FusionSourceGraph313Event::Destroy,0}};
static const FusionSourceGraph313Condition remaining135_cond0[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,2,0.0f}};
static const FusionSourceGraph313Edge remaining135_edges1[]={{3,0.25f,0.0f,0.8148148f,false,true,true,remaining135_cond0,2}};
static const FusionSourceGraph313Marker remaining135_marks2[]={{0.33333334f,FusionSourceGraph313Event::Bite,0},{1.1f,FusionSourceGraph313Event::Bite,0}};
static const FusionSourceGraph313Condition remaining135_cond2[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,1,0.0f}};
static const FusionSourceGraph313Edge remaining135_edges3[]={{2,0.25f,0.0f,0.86956525f,false,true,true,remaining135_cond2,2}};
static const FusionSourceGraph313Condition remaining135_cond4[]={{FusionSourceGraph313Param::ChomperBite13541,1,0.0f}};
static const FusionSourceGraph313Edge remaining135_edges5[]={{5,0.25f,0.0f,0.75f,false,true,true,remaining135_cond4,1}};
static const FusionSourceGraph313Edge remaining135_edges6[]={{4,0.0f,0.0f,1.0f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker remaining135_marks5[]={{1.05f,FusionSourceGraph313Event::ChomperBite13541,0},{1.65f,FusionSourceGraph313Event::Shoot,0}};
static const uint8_t remaining135_layer0[]={0,1,2,3};
static const FusionSourceGraph313Condition remaining135_cond7[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge remaining135_edges8[]={{1,0.25f,0.0f,0.75f,false,true,true,remaining135_cond7,1}};
static const uint8_t remaining135_layer1[]={4,5};
static const FusionSourceGraph313State remaining135_states[]={{"idle","anim_walk",2.0f,0.7f,true,1,false,nullptr,0,nullptr,0,-1},{"die","anim_death",1.3333334f,1.0f,false,1,false,nullptr,0,remaining135_marks1,2,-1},{"attack","anim_walk",1.35f,1.0f,true,1,false,remaining135_edges1,1,remaining135_marks2,2,-1},{"walk","anim_walk",1.9166666f,0.4f,true,1,false,remaining135_edges3,1,nullptr,0,-1},{"Zombie_head/UltimateChomper::idle","anim_head1",2.0f,1.0f,true,1,false,remaining135_edges5,1,nullptr,0,-1},{"Zombie_head/UltimateChomper::bite","anim_head1",2.0f,1.0f,false,1,false,remaining135_edges6,1,remaining135_marks5,2,-1}};
static const FusionSourceGraph313Layer remaining135_layers[]={{0,remaining135_layer0,4,remaining135_edges8,1,false},{4,remaining135_layer1,2,nullptr,0,false}};
static const FusionSourceGraph313 remaining135={135,remaining135_states,6,remaining135_layers,2};
