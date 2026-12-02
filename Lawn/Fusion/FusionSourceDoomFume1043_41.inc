namespace {
bool DoomFume1043Owned41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1043&&FusionUsesSource41Plant(1043);}
Plant* DoomFume1043Allocated41(const NativePlant41Key&key)
{
 if(key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial)return nullptr;
 const auto*c=GetNativeContext(key.board);if(!c||c->epoch!=key.epoch)return nullptr;
 auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);
 return p&&d&&d->kind==1043&&d->instanceToken==key.instanceToken?p:nullptr;
}
bool DoomFume1043Attack41(Plant*p)
{
 NativePlant41Key key;float x=0,y=0;if(!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 const int row=p->mRow;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 World world(key.board);bool hit=false;
 for(auto i=order.rbegin();i!=order.rend();++i){
  if(!world.Same()||!(p=DoomFume1043Allocated41(key)))return true;
  auto*z=key.board->mZombies.DataArrayTryToGet(*i);const auto*zd=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!zd||z->mRow!=row||!FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,zd->beforeDying))continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return false;if(zx<x)continue;
  const int raw=GetNativePlantData(p)->sourceAttack41.damage;
  if(!CanApplyNativeSourceTypedDamage41(z,14,raw,1043,false))return false;
  (void)ApplyNativeSourceTypedDamage41(z,14,raw,1043,false);hit=true;
 }
 if(hit&&world.Same())LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 return true;
}
bool DoomFume1043Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 if(event==FusionSourceGraph313Event::PlantDefaultStatus41){GetNativePlantData(p)->batchMode=0;return true;}
 if(event!=FusionSourceGraph313Event::PlantAnimShoot41)return false;
 NativePlant41Key key;float x=0,y=0;if(!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 // Genuine source31 is visual only; an unsupported emitter is a declared
 // cosmetic tail and never substitutes another damage-delivery mechanic.
 (void)SpawnNativeSourceEffect269(key.board,31,x,y,p->mRenderOrder,true);
 LawnNet::NetPlaySourceSound284(key.app,58,.5f,1.f);
 return (p=ResolveNativeAttributePlant41(key))?DoomFume1043Attack41(p):true;
}
bool DoomFume1043Attribute41(const NativePlant41Key&key)
{if(auto*p=ResolveNativeAttributePlant41(key))GetNativePlantData(p)->sourceAttack41.timeline.shoot2Queued=true;return true;}
bool InitializeDoomFume1043_41(Plant*p)
{
 (void)RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.2f,.8f); // Factory current348 and unused nonzero interval60 countdown.
 auto*d=GetNativePlantData(p);d->sourceAttribute41={true,0,-1,0,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};
 d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=0;
 d->batchShotCount=0;d->productionTicks=d->pendingProductionTicks=0;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 p->mState=STATE_READY;p->mStateCountdown=p->mDoSpecialCountdown=0;p->mLaunchCounter=p->mShootingCounter=0;
 p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool UpdateDoomFume1043_41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,DoomFume1043Attribute41);
 if(!(p=ResolveNativeAttributePlant41(key))||NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 (void)AdvanceNativeSourcePlantGraph41(key,SourceDoomFume1043Graph41::profile,.01f,false,DoomFume1043Event41);return true;
}
}
bool ActivateNativeSourceDoomFume1043_41(Plant*p)
{
 if(!DoomFume1043Owned41(p))return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||GetNativePlantData(p)->batchMode||
  !GetNativePlantData(p)->sourceAttack41.timeline.ready||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,30.f,next))return true;
 d->sourceAttack41.timeline.shootQueued=true;d->batchMode=15;d->sourceAttribute41=next;return true;
}
bool GetNativeSourceDoomFume1043Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!DoomFume1043Owned41(p)||!d->sourceAttack41.timeline.ready||!SourceDoomFume1043AttackValid41(d->sourceAttack41,d->batchShotCount))return false;
 const auto&profile=SourceDoomFume1043Graph41::profile;const auto&t=d->sourceAttack41.timeline;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&state=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=state.nativeTrack;time=(float(loops)*state.duration+seconds)/d->animationSpeed;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
