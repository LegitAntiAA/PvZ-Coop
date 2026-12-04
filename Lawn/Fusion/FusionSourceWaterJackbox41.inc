// Actual WaterJackboxJumpZombie controller: independent additive water loop.
static const uint8_t waterbox239_layer0[]={0,1};
static const uint8_t waterbox239_layer1[]={2};
static const FusionSourceGraph313State waterbox239_states[]={
 {"idle","anim_walk",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},
 {"walk","anim_walk",1.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},
 {"water","anim_head1",0.21666667f,1.0f,true,1,false,nullptr,0,nullptr,0,-1}};
static const FusionSourceGraph313Layer waterbox239_layers[]={
 {0,waterbox239_layer0,2,nullptr,0,false},{2,waterbox239_layer1,1,nullptr,0,true}};
static const FusionSourceGraph313 waterbox239={239,waterbox239_states,3,waterbox239_layers,2};
