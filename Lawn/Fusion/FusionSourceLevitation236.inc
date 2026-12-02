// Actual SuperLevatation236 serialized controller and actual .75 AnimShoot marker.
static const FusionSourceGraph313Marker levitation236_markers2[]={{1.0f,FusionSourceGraph313Event::Destroy,0}};
static const FusionSourceGraph313Marker levitation236_markers4[]={{0.75f,FusionSourceGraph313Event::Shoot,0}};
static const uint8_t levitation236_layer0[]={0,1,2};
static const FusionSourceGraph313Condition levitation236_cond0[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge levitation236_edges1[]={{2,0.25f,0.0f,0.75f,false,true,true,levitation236_cond0,1}};
static const uint8_t levitation236_layer1[]={3,4};
static const FusionSourceGraph313Condition levitation236_cond2[]={{FusionSourceGraph313Param::Shoot,1,0.0f}};
static const FusionSourceGraph313Edge levitation236_edges3[]={{4,0.0f,0.0f,0.99156857f,false,true,true,levitation236_cond2,1}};
static const FusionSourceGraph313State levitation236_states[]={{"idle","anim_walk",1.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"walk","anim_walk",1.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"die","anim_death",1.0f,1.2f,false,0,false,nullptr,0,levitation236_markers2,1,-1},{"New State","anim_walk",1.0f,1.0f,false,0,true,nullptr,0,nullptr,0,-1},{"shoot","anim_walk",0.8333333f,1.0f,false,0,false,nullptr,0,levitation236_markers4,1,-1}};
static const FusionSourceGraph313Layer levitation236_layers[]={{0,levitation236_layer0,3,levitation236_edges1,1,false},{3,levitation236_layer1,2,levitation236_edges3,1,true}};
static const FusionSourceGraph313 levitation236={236,levitation236_states,5,levitation236_layers,2};
