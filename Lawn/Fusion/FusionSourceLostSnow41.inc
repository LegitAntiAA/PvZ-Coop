// Source Jackson307/308/309 finite controllers.
static const FusionSourceGraph313Condition lostsnow95_cond0[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,1,0.0f}};
static const FusionSourceGraph313Edge lostsnow95_edges1[]={{3,0.1f,0.0f,0.78571427f,false,true,true,lostsnow95_cond0,2}};
static const FusionSourceGraph313Condition lostsnow95_cond2[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,2,0.0f}};
static const FusionSourceGraph313Edge lostsnow95_edges3[]={{2,0.1f,0.0f,0.78571427f,false,true,true,lostsnow95_cond2,2}};
static const FusionSourceGraph313Marker lostsnow95_markers3[]={{0.9166667f,FusionSourceGraph313Event::Bite,0}};
static const uint8_t lostsnow95_layer0[]={0,1,2,3};
static const FusionSourceGraph313State lostsnow95_states[]={{"idle","anim_walk",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"skating","anim_walk",1.0f,1.0f,true,1,false,nullptr,0,nullptr,0,int16_t(FusionSourceGraph313Event::Land)},{"walk","anim_walk",2.0f,1.0f,true,1,false,lostsnow95_edges1,1,nullptr,0,-1},{"attack","anim_eat",1.5f,0.8f,true,1,false,lostsnow95_edges3,1,lostsnow95_markers3,1,-1}};
static const FusionSourceGraph313Layer lostsnow95_layers[]={{0,lostsnow95_layer0,4,nullptr,0,false}};
static const FusionSourceGraph313 lostsnow95={95,lostsnow95_states,4,lostsnow95_layers,1};
static const FusionSourceGraph313Condition lostsnow96_cond0[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,1,0.0f}};
static const FusionSourceGraph313Edge lostsnow96_edges1[]={{3,0.1f,0.0f,0.75f,false,true,true,lostsnow96_cond0,2}};
static const FusionSourceGraph313Condition lostsnow96_cond2[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,2,0.0f}};
static const FusionSourceGraph313Edge lostsnow96_edges3[]={{2,0.1f,0.0f,0.75f,false,true,true,lostsnow96_cond2,2}};
static const FusionSourceGraph313Marker lostsnow96_markers3[]={{0.25f,FusionSourceGraph313Event::Bite,0}};
// Actual LostSnowMonster: base locomotion, additive tail, Override color.
static const FusionSourceGraph313Condition lostsnow96_green[]={{FusionSourceGraph313Param::LostSnowGreen96_41,1,0.0f}};
static const FusionSourceGraph313Condition lostsnow96_blue[]={{FusionSourceGraph313Param::LostSnowBlue96_41,1,0.0f}};
static const FusionSourceGraph313Edge lostsnow96_greenEdges[]={{6,0.0f,0.0f,0.75f,false,true,true,lostsnow96_green,1}};
static const FusionSourceGraph313Edge lostsnow96_blueEdges[]={{5,0.0f,0.0f,1.0f,false,true,true,lostsnow96_blue,1}};
static const uint8_t lostsnow96_layer0[]={0,1,2,3};
static const uint8_t lostsnow96_layer1[]={4};
static const uint8_t lostsnow96_layer2[]={5,6};
static const FusionSourceGraph313State lostsnow96_states[]={
 {"idle","anim_walk",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},
 {"walk2","anim_walk",1.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},
 {"walk","anim_walk",1.0f,1.0f,true,1,false,lostsnow96_edges1,1,nullptr,0,-1},
 {"attack","anim_eat",0.5f,1.0f,true,0,false,lostsnow96_edges3,1,lostsnow96_markers3,1,-1},
 {"tail","anim_head1",1.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},
 {"New State","anim_head1",0.0f,1.0f,false,0,true,lostsnow96_greenEdges,1,nullptr,0,-1},
 {"changeColor","anim_head1",0.18333334f,1.0f,true,0,false,lostsnow96_blueEdges,1,nullptr,0,-1}};
static const FusionSourceGraph313Layer lostsnow96_layers[]={
 {0,lostsnow96_layer0,4,nullptr,0,false},
 {4,lostsnow96_layer1,1,nullptr,0,true},
 {5,lostsnow96_layer2,2,nullptr,0,false}};
static const FusionSourceGraph313 lostsnow96={96,lostsnow96_states,7,lostsnow96_layers,3};
