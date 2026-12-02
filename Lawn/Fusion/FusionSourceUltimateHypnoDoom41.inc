// UltimateHypnoDoom305 ordinary Adventure AttributeEvent59B150.
// Shooting worlds require the separate actual linked212/mouse controller.
namespace {
bool UltimateHypno305Attribute41(const NativePlant41Key& key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p||key.kind!=305||!NativeSourceDamage41WorldSupported(key.board)||
    NativeWorldRemainder269ShootingBoard(key.board))return false;
 const uint16_t choices[]={212,223,220};
 // Keep all three exact4.1 factory alternatives, including actual paper223.
 for(uint16_t kind:choices)if(!FusionUsesSource41Zombie(kind)||!CanAllocateNativeSourceZombieBatch280(key.board,{&kind,1}))return false;
 if(!EnsureNativeSourceZombieClosure280(key.board,choices)||!LawnNet::NetSourceSound284Ready(key.app,41))return false;
 World world(key.board);p->Die(0);if(!world.Same())return true;
 NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts))return true;
 p=key.board->mPlants.DataArrayTryToGet(key.fullUid);float x=0,y=0;if(!p||!RootPoint(p,x,y))return true;
 const int row=p->mRow;
 // Honest native shake/sound adaptation. Actual conditional CreateParticle115
 // is a deferred cosmetic flash, without an unrelated effect/actor alias.
 world.b->ShakeBoard(3,-4);LawnNet::NetPlaySourceSound284(key.app,41,.5f,1.f);
 const uint16_t kind=choices[RandRangeInt(0,2)];NativeSourceZombieSpawnRequest request;
 request.kind=kind;request.row=row;request.positioned=true;request.shadowX=x;request.friendly=true;request.withEffect=false;
 auto*z=SpawnNativeSourceZombie(world.b,request);if(!world.Same())return true;
 // Exact virtual81, not StartMindControlled, direct armor removal or a
 // replacement NPC. Source223's genuine receiver is a hard dependency.
 if(z&&!z->mDead&&kind==223){
  if(!CanApplyNativeUltimatePaper223Caltrop41(z))return false;
  (void)ApplyNativeUltimatePaper223Caltrop41(z);
 }
 return true;
}
}
