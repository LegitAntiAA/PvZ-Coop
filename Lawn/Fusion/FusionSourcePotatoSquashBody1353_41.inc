namespace {
bool PotatoSquashBody1353NoEvent41(Plant*,FusionSourceGraph313Event,int32_t){return false;}
bool PotatoSquashBody1353Attribute41(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;
 GetNativePlantData(p)->sourceAttack41.timeline.shootQueued=true;
 SourceDelayedAction41 a;a.kind=SourceDelayedAction41Kind::PotatoMineRiseOver41;a.remaining=.5f;a.initialNativeTick=key.board->mMainCounter;
 a.epoch=key.epoch;a.lifetimeSerial=key.lifetimeSerial;a.ownerFullUid=key.fullUid;a.ownerToken=key.instanceToken;a.ownerNetId=p->mNetId;a.capturedReport=1353;
 if(!SourceDelayedAction41Valid(a))return false;GetNativeContext(key.board)->sourceDelayedActions41.push_back(a);
 LawnNet::NetPlaySourceSound284(key.app,48,.5f,1.f);
 // Actual Particle9 at Shadow is a presentation tail, independent of Rise.
 return true;
}
bool InitializePotatoSquashBody1353_41(Plant*p)
{
 auto*d=GetNativePlantData(p);(void)RandRangeFloat(.9f,1.1f); // Factory currentPlantSpeed348, interval0 skips attack RNG.
 d->sourceAttribute41={true,0,-1,0,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};
 d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=0;d->batchShotCount=d->productionTicks=d->pendingProductionTicks=0;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 p->mState=STATE_READY;p->mStateCountdown=p->mDoSpecialCountdown=p->mLaunchCounter=p->mShootingCounter=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool PotatoSquashBody1353Fixed41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(d->batchMode)return true;
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;
 std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(owner.board,p->mPlantCol,p->mRow,cell))return false;
 // Actual Any(p.plantType==1354); do not infer this from PotatoPlants tags.
 for(const auto&key:cell)if(ResolveNativeAttributePlant41(key)&&key.kind==1354)return true;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(owner.board,order))return false;
 for(auto uid:order){auto*z=owner.board->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);bool hit=false;
  if(!z||z->mDead||!zd||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mRow!=p->mRow||!SourceSquash41IceStatus(GetNativeFusionZombieStatus(z)))continue;
  if(!PotatoCircleHit41(z,x,y,2,hit))return false;if(!hit)continue;
  GetNativePlantData(p)->batchMode=29;Plant*made=nullptr;
  const auto result=TryCreateNativeSourceSetPlant41(owner.board,p->mPlantCol,p->mRow,1354,made,true);
  if(!(p=ResolveNativeAttributePlant41(owner)))return true;
  if(result==NativeSourceExistingPlacement41Result::Unavailable)return false;
  auto*current=GetNativePlantData(p);SourceAttributeClock41 next;
  if(!TryAssignSourceAttributeCountdown41(current->sourceAttribute41,15,next))return false;
  current->sourceAttribute41=next;current->sourceAttack41.timeline.shoot2Queued=true;return true;
 }return true;
}
bool UpdatePotatoSquashBody1353_41(Plant*p)
{
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,PotatoSquashBody1353Attribute41);
 if(!(p=ResolveNativeAttributePlant41(owner))||NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 if(!(owner.board->mMainCounter&1)){if(!PotatoSquashBody1353Fixed41(p))return true;if(!(p=ResolveNativeAttributePlant41(owner)))return true;}
 auto*d=GetNativePlantData(p);d->idleSeconds=std::fmod(d->idleSeconds+.01f*d->animationSpeed,2.0166667f);
 (void)AdvanceNativeSourcePlantGraph41(owner,SourcePotatoSquashBody1353Graph41::profile,.01f,true,PotatoSquashBody1353NoEvent41);return true;
}
}
void ResumeNativeSourcePotatoSquashBody1353_41(Board*b,const SourceDelayedAction41&a)
{
 const auto*c=GetNativeContext(b);if(a.capturedReport!=1353||!c||c->epoch!=a.epoch||c->lifetimeSerial!=a.lifetimeSerial)return;
 auto*p=b->mPlants.DataArrayTryToGet(a.ownerFullUid);auto*d=GetNativePlantData(p);
 if(!p||p->mDead||!d||d->kind!=1353||!FusionUsesSource41Plant(1353)||d->instanceToken!=a.ownerToken||p->mNetId!=a.ownerNetId)return;
 d->batchMode=0;
}
bool GetNativeSourcePotatoSquashBody1353Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1353||!FusionUsesSource41Plant(1353)||!d->sourceAttack41.timeline.ready||!SourcePotatoSquashBody1353AttackValid41(d->sourceAttack41,d->batchShotCount))return false;
 const auto&profile=SourcePotatoSquashBody1353Graph41::profile;const auto&t=d->sourceAttack41.timeline;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&state=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=state.nativeTrack;time=(float(loops)*state.duration+seconds)/d->animationSpeed;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
