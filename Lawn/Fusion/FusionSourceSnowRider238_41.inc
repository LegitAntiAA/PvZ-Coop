// Actual source238 rider controller.
static const FusionSourceGraph313Edge rider238edges0[]={{3,0.25f,0.0f,0.85f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker rider238marks2[]={{1.0f,FusionSourceGraph313Event::Destroy,0}};
static const FusionSourceGraph313Condition rider238cond1[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Jump,1,0.0f}};
static const FusionSourceGraph313Edge rider238edges2[]={{1,0.25f,0.0f,0.8636364f,false,true,true,rider238cond1,2}};
static const uint8_t rider238layer0[]={0,1,2,3};
static const FusionSourceGraph313Condition rider238cond3[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge rider238edges4[]={{2,0.25f,0.0f,0.75f,false,true,true,rider238cond3,1}};
static const FusionSourceGraph313State rider238states[]={{"idle","anim_walk",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"jump","anim_walk",1.6666666f,1.0f,false,1,false,rider238edges0,1,nullptr,0,-1},{"die","anim_death",1.1666666f,1.0f,true,1,false,nullptr,0,rider238marks2,1,-1},{"walk","anim_walk",1.8333334f,1.0f,true,1,false,rider238edges2,1,nullptr,0,-1}};
static const FusionSourceGraph313Layer rider238layers[]={{0,rider238layer0,4,rider238edges4,1,false}};
static const FusionSourceGraph313 rider238={238,rider238states,4,rider238layers,1};
