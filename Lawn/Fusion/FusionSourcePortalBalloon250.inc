// Actual source250 PortalBalloonZombie shared Balloon controller; own exact states and root curves.
static const FusionSourceGraph313Condition portal250_cond0[]={{FusionSourceGraph313Param::Fall,1,0.0f}};
static const FusionSourceGraph313Edge portal250_edges1[]={{2,0.0f,0.038394954f,0.9888516f,false,true,true,portal250_cond0,1}};
static const FusionSourceGraph313Edge portal250_edges2[]={{3,0.0f,15.000014f,0.99590135f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker portal250_marks2[]={{1.0f,FusionSourceGraph313Event::FallComplete,0}};
static const FusionSourceGraph313Condition portal250_cond3[]={{FusionSourceGraph313Param::Attacking,1,0.0f},{FusionSourceGraph313Param::Speed,3,0.0f}};
static const FusionSourceGraph313Edge portal250_edges4[]={{4,0.25f,0.0f,0.75f,false,true,true,portal250_cond3,2}};
static const FusionSourceGraph313Condition portal250_cond5[]={{FusionSourceGraph313Param::Attacking,2,0.0f},{FusionSourceGraph313Param::Speed,3,0.0f}};
static const FusionSourceGraph313Edge portal250_edges6[]={{3,0.25f,0.0f,0.75f,false,true,true,portal250_cond5,2}};
static const FusionSourceGraph313Marker portal250_marks4[]={{0.48333332f,FusionSourceGraph313Event::Bite,0},{1.15f,FusionSourceGraph313Event::Bite,0}};
static const FusionSourceGraph313Marker portal250_marks5[]={{1.0f,FusionSourceGraph313Event::Destroy,0}};
static const uint8_t portal250_layer0[]={0,1,2,3,4,5};
static const FusionSourceGraph313Condition portal250_cond7[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge portal250_edges8[]={{5,0.25f,0.0f,0.75f,false,true,true,portal250_cond7,1}};
static const uint8_t portal250_layer1[]={6};
static const FusionSourceGraph313State portal250_states[]={{"idle","anim_walk",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",2.0f,0.5f,true,1,false,portal250_edges1,1,nullptr,0,-1},{"fall","anim_walk",1.0166667f,0.8f,false,1,false,portal250_edges2,1,portal250_marks2,1,-1},{"walk2","anim_walk",2.0166667f,0.4f,true,1,false,portal250_edges4,1,nullptr,0,-1},{"attack","anim_eat",1.35f,1.0f,true,1,false,portal250_edges6,1,portal250_marks4,2,-1},{"die","anim_death",1.0f,1.0f,false,1,false,nullptr,0,portal250_marks5,1,-1},{"petals","anim_head1",1.0f,0.5f,true,1,false,nullptr,0,nullptr,0,-1}};
static const FusionSourceGraph313Layer portal250_layers[]={{0,portal250_layer0,6,portal250_edges8,1,false},{6,portal250_layer1,1,nullptr,0,true}};
static const FusionSourceGraph313 portal250={250,portal250_states,7,portal250_layers,2};
