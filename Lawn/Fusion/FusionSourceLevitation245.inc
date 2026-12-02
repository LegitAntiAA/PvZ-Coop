// Actual MachineLevatation245 serialized SuperLevatation controller. Shoot is untriggered by this class.
static const FusionSourceGraph313Marker levitation245_markers2[]={{1.0f,FusionSourceGraph313Event::Destroy,0}};
static const FusionSourceGraph313Marker levitation245_markers4[]={{0.75f,FusionSourceGraph313Event::Shoot,0}};
static const uint8_t levitation245_layer0[]={0,1,2};
static const FusionSourceGraph313Condition levitation245_cond0[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge levitation245_edges1[]={{2,0.25f,0.0f,0.75f,false,true,true,levitation245_cond0,1}};
static const uint8_t levitation245_layer1[]={3,4};
static const FusionSourceGraph313Condition levitation245_cond2[]={{FusionSourceGraph313Param::Shoot,1,0.0f}};
static const FusionSourceGraph313Edge levitation245_edges3[]={{4,0.0f,0.0f,0.99156857f,false,true,true,levitation245_cond2,1}};
static const FusionSourceGraph313State levitation245_states[]={{"idle","anim_walk",1.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",1.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"die","anim_death",1.0f,1.2f,false,0,false,nullptr,0,levitation245_markers2,1,-1},{"New State","anim_walk",1.0f,1.0f,false,0,true,nullptr,0,nullptr,0,-1},{"shoot","anim_walk",0.8333333f,1.0f,false,0,false,nullptr,0,levitation245_markers4,1,-1}};
static const FusionSourceGraph313Layer levitation245_layers[]={{0,levitation245_layer0,3,levitation245_edges1,1,false},{3,levitation245_layer1,2,levitation245_edges3,1,true}};
static const FusionSourceGraph313 levitation245={245,levitation245_states,5,levitation245_layers,2};
