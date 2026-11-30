//259 actual gameplay layers. Cosmetic fire/flower-only layers deferred.
static const FusionSourceGraph313Edge endo259_edges0[]={{4,0.0f,0.0f,1.0f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Condition endo259_cond1[]={{FusionSourceGraph313Param::Fall,1,0.0f}};
static const FusionSourceGraph313Edge endo259_edges2[]={{1,0.02f,0.0f,1.0f,false,true,true,endo259_cond1,1}};
static const FusionSourceGraph313Edge endo259_edges3[]={{2,0.02f,0.0f,1.0f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Condition endo259_cond4[]={{FusionSourceGraph313Param::Rise,1,0.0f}};
static const FusionSourceGraph313Edge endo259_edges5[]={{3,0.02f,0.0f,0.9166667f,false,true,true,endo259_cond4,1}};
static const FusionSourceGraph313Condition endo259_cond6[]={{FusionSourceGraph313Param::Shoot,1,0.0f}};
static const FusionSourceGraph313Edge endo259_edges7[]={{7,0.02f,0.0f,1.0f,false,true,true,endo259_cond6,1}};
static const FusionSourceGraph313Edge endo259_edges8[]={{6,0.0f,0.0f,1.0f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker endo259_markers7[]={{0.25f,FusionSourceGraph313Event::Shoot,0},{0.31666666f,FusionSourceGraph313Event::Shoot2,0},{0.38333333f,FusionSourceGraph313Event::Shoot2,0},{0.45f,FusionSourceGraph313Event::Shoot2,0}};
static const uint8_t endo259_layer0[]={0,1,2,3,4,5};
static const FusionSourceGraph313Condition endo259_cond9[]={{FusionSourceGraph313Param::Die,1,0.0f}};
static const FusionSourceGraph313Edge endo259_edges10[]={{5,0.25f,0.0f,0.75f,false,true,true,endo259_cond9,1}};
static const uint8_t endo259_layer1[]={6,7};
static const FusionSourceGraph313State endo259_states[]={{"idle","anim_walk",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"bud","anim_walk",0.33333334f,0.34f,false,1,false,endo259_edges0,1,nullptr,0,-1},{"bloomed","anim_walk",2.0f,1.3f,true,0,false,endo259_edges2,1,nullptr,0,-1},{"bloom","anim_walk",0.31666666f,0.34f,false,1,false,endo259_edges3,1,nullptr,0,-1},{"buded","anim_walk",3.0f,1.3f,true,0,false,endo259_edges5,1,nullptr,0,-1},{"die","anim_death",1.0f,1.0f,false,0,false,nullptr,0,nullptr,0,-1},{"New State","anim_head1",1.0f,1.0f,false,0,true,endo259_edges7,1,nullptr,0,-1},{"openFire","anim_head1",0.5833333f,0.8f,false,1,false,endo259_edges8,1,endo259_markers7,4,-1}};
static const FusionSourceGraph313Layer endo259_layers[]={{0,endo259_layer0,6,endo259_edges10,1,false},{6,endo259_layer1,2,nullptr,0,true}};
static const FusionSourceGraph313 endo259={259,endo259_states,8,endo259_layers,2};
