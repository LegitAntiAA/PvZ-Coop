// Actual GoldIceShroom: persistent inherited IceShroom clock and paid SuperSkill.
namespace {
struct GoldIceVictim41 {uint32_t uid,token;uint16_t net;int row;};
Zombie* GoldIceVictimGet41(const World&w,const GoldIceVictim41&v)
{
 if(!w.Same())return nullptr;auto*z=w.b->mZombies.DataArrayTryToGet(v.uid);const auto*d=GetNativeSourceZombieData(z);
 // Managed continuation may addfreeze/assign target after lethal damage.
 return z&&z->mNetId==v.net&&d&&d->instanceToken==v.token?z:nullptr;
}
bool GoldIcePulse41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;World world(key.board);float x=0,y=0;int raw=0;
 if(!RootPoint(p,x,y)||!GetNativeSourceAttackDamage41(p,raw)||!LawnNet::NetSourceSound284Ready(key.app,67)||!EnsureNativeProjectileVisuals(key.board,34))return false;
 y-=.5f*float(GetNativeFusionPixelsY(key.board));const int row=p->mRow,order=p->mRenderOrder;std::vector<GoldIceVictim41> targets;Zombie*z=nullptr;
 while(key.board->IterateZombies(z)){
  const auto*d=GetNativeSourceZombieData(z);if(!d||z->mDead||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||std::abs(z->mRow-row)>2||!ContactMine41LandStatus(GetNativeFusionZombieStatus(z)))continue;
  bool hit=false;if(!CircleHit(z,x,y,3,hit))return false;if(!hit)continue;
  const auto policy=GetNativeColdPolicy(z);
  if(!policy.coldImplemented||!policy.freezeImplemented||!CanApplyNativeSourceTypedDamage41(z,3,raw,key.kind,false))return false;
  auto*cold=GetOrCreateNativeZombieColdData(z);if(!cold)return false;
  targets.push_back({key.board->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId,z->mRow});
 }
 if(targets.size()>size_t(key.board->mProjectiles.mMaxSize-key.board->mProjectiles.mSize))return false;
 // Source PS85 is cosmetic; the existing native ice-spark adaptation does not
 // alias another Fusion actor or impose a source-PS activation prerequisite.
 key.app->AddTodParticle(x,y,order+1,PARTICLE_SNOWPEA_SPLAT);LawnNet::NetBroadcastParticle(key.app,x,y,order+1,PARTICLE_SNOWPEA_SPLAT);
 LawnNet::NetPlaySourceSound284(key.app,67,.5f,1.f);
 for(const auto&v:targets){
  z=GoldIceVictimGet41(world,v);if(!z||z->mDead)continue;
  // Managed code reads currentAttack again for each recipient and again for
  // its bullet setter. Retired-but-allocated casters retain the last operand.
  if(auto*live=ResolveNativeAttributePlant41(key))if(!GetNativeSourceAttackDamage41(live,raw))return true;
  auto*cold=GetOrCreateNativeZombieColdData(z);if(!cold)continue;cold->threshold=(std::max)(100,cold->threshold-100);
  // 0x180002D00 is virtual Invoke(slot14), not DamageType14. The source
  // caller's stack20=3 is IceAll, followed by explicit AddfreezeLevel25.
  (void)ApplyNativeSourceTypedDamage41(z,3,raw,key.kind,false);if(!world.Same())return true;
  z=GoldIceVictimGet41(world,v);if(z)(void)AddNativeColdLevel(z,25,0);if(!world.Same())return true;
  if(auto*live=ResolveNativeAttributePlant41(key))if(!GetNativeSourceAttackDamage41(live,raw))return true;
  // Raw/report/root are callback-scoped operands and survive caster Die. The
  // actual34 factory is shared with the existing TrackUpdate/Hit receiver.
  (void)CreateNativeSourceGoldIce34_41(world.b,v.row,raw/10,x,y,v.uid);
  if(!world.Same())return true;
 }
 return true;
}
bool UpdateGoldIce41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,Attribute);if(!(p=ResolveNativeAttributePlant41(key)))return true;
 auto*d=GetNativePlantData(p);if(!d->batchMode)return true;
 constexpr float events[]={.25f,.41666666f,.5833333f,.75f};
 d->shootSeconds+=.01f;
 while(d->batchShotCount<4&&d->shootSeconds>=events[d->batchShotCount]){
  ++d->batchShotCount;(void)GoldIcePulse41(p);if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);
 }
 if(d->shootSeconds>=1.f){d->batchMode=0;d->batchShotCount=0;d->shootSeconds=-1;}
 return true;
}
}
bool TryActivateNativeSourceGoldIce41(Plant*p)
{
 const auto*d=GetNativePlantData(p);NativePlant41Key key;
 if(!p||!d||d->kind!=1368||!FusionUsesSource41Plant(1368)||p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!NativeSourcePlantFlashSkillReady41(p)||
    p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING||!TryBindNativePlant41(p,key)||!NativeSourceDamage41WorldSupported(key.board)||
    !LawnNet::NetSourceSound284Ready(key.app,66)||!LawnNet::NetSourceSound284Ready(key.app,67)||!EnsureNativeProjectileVisuals(key.board,34))return false;
 // Source SuperSkill: Recover(maximum) -> sound66 -> Animator super -> flash2.
 if(!RecoverNativeSourcePlant41(p,p->mPlantMaxHealth))return false;
 if(!(p=ResolveNativeAttributePlant41(key)))return true;
 LawnNet::NetPlaySourceSound284(key.app,66,.5f,1.f);auto*state=GetNativePlantData(p);
 state->batchMode=1;state->batchShotCount=0;state->shootSeconds=0;(void)SetNativeSourcePlantFlashCountDown41(p,2.f);
 return true;
}
