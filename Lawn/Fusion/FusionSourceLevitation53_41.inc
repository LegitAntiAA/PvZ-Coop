// Actual source53 levitation controller.
static const FusionSourceGraph313Marker rider53marks2[]={{1.0f,FusionSourceGraph313Event::Destroy,0}};
static const uint8_t rider53layer0[]={0,1,2};
static const FusionSourceGraph313Condition rider53cond0[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge rider53edges1[]={{2,0.25f,0.0f,0.75f,false,true,true,rider53cond0,1}};
static const FusionSourceGraph313State rider53states[]={{"idle","anim_walk",1.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1,-1,true},{"walk","anim_walk",1.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1,-1,true},{"die","anim_death",1.0f,1.2f,false,0,false,nullptr,0,rider53marks2,1,-1,-1,false}};
static const FusionSourceGraph313Layer rider53layers[]={{0,rider53layer0,3,rider53edges1,1,false}};
static const FusionSourceGraph313 rider53={53,rider53states,3,rider53layers,1,true};
