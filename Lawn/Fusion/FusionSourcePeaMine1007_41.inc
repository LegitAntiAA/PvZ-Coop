// PeaMine derives directly from PotatoMine/Plant. Its new virtual AnimShoot80
// deliberately bypasses Shooter.OnShoot/event5 and Plant.AnimShoot68.
namespace {
bool PeaMine1007Alive41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1007&&FusionUsesSource41Plant(1007)&&!p->mDead&&!(d->crushFlags366&2);}
bool PeaMine1007InvokeRise41(Plant*p,float delay)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;SourceDelayedAction41 a;
 a.kind=SourceDelayedAction41Kind::PotatoMineRiseOver41;a.remaining=delay;a.initialNativeTick=key.board->mMainCounter;
 a.epoch=key.epoch;a.lifetimeSerial=key.lifetimeSerial;a.ownerFullUid=key.fullUid;a.ownerToken=key.instanceToken;
 a.ownerNetId=p->mNetId;a.capturedReport=1007;
 if(!SourceDelayedAction41Valid(a))return false;GetNativeContext(key.board)->sourceDelayedActions41.push_back(a);return true;
}
bool PeaMine1007Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 auto*d=GetNativePlantData(p);
 switch(event){
 case FusionSourceGraph313Event::PlantStartRise41:
  d->sourcePeaMine1007_41.invincible=true; // Actual inherited Plant.invincible(+0x216), distinct from readiness.
  LawnNet::NetPlaySourceSound284(p->mApp,48,.5f,1.f);
  // The actual rise clip has floatParameter=0, overriding the method's default1.
  return PeaMine1007InvokeRise41(p,0.f);
 case FusionSourceGraph313Event::PlantRiseOver41:d->sourcePeaMine1007_41.isAready=true;p->mState=STATE_POTATO_ARMED;return true;
 case FusionSourceGraph313Event::PlantAnimMeshed41:
  return true; // Genuine source orphan: no AnimMeshed receiver exists in the assembly.
 case FusionSourceGraph313Event::PlantAnimShoot41:{
  NativePlant41Key key;float x=0,y=0;if(!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
  y-=.5f*float(GetNativeFusionPixelsY(key.board));
  if(!EmitNativeSourcePeaMine1007Shot41(key,d->sourceAttack41.damage,x,y,0,0))return false;
  LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return true;}
 default:return false;
 }
}
bool PeaMine1007Attribute41(const NativePlant41Key&key)
{auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;GetNativePlantData(p)->sourceAttack41.timeline.shootQueued=true;return true;}
bool PeaMine1007Initialize41(Plant*p)
{
 auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(1007);if(!def)return false;
 d->sourceAttribute41={true,RandRangeFloat(14.f,16.f),-1.f,0.f,false,0};
 d->sourceAttributeCount41=0;d->sourceFurnace41={};d->sourcePeaMine1007_41={};
 auto&s=d->sourcePeaMine1007_41;s.ready=true;s.flashInterval=2;s.flashTime=2;
 s.secondary.ready=true;s.secondary.phase=SourceAttackPhase41::ShooterEmpty;
 auto&a=d->sourceAttack41;a.countdown=a.interval*RandRangeFloat(.2f,.8f);
 a.timeline.ready=true;a.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchMode=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;d->damageStage=0;
 d->productionTicks=d->pendingProductionTicks=0;d->shootSeconds=-1;d->idleSeconds=0;
 p->mState=STATE_NOTREADY;p->mStateCountdown=p->mDoSpecialCountdown=0;p->mLaunchCounter=p->mShootingCounter=0;
 p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool PeaMine1007Explode41(Plant*p)
{
 NativePlant41Key key;float x=0,y=0;if(!PeaMine1007Alive41(p)||!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 const int raw=std::bit_cast<int32_t>(uint32_t(GetNativePlantData(p)->sourceAttack41.damage)*60u),row=p->mRow;
 if(!CanApplyNativeSourcePotatoArea41(key.board,x,y,row,raw,1007,1.f,0))return false;
 World world(key.board);p->Die(0);if(!world.Same())return true;
 (void)ApplyNativeSourcePotatoArea41(key.board,x,y,row,raw,1007,nullptr,1.f,nullptr,0);
 if(world.Same())LawnNet::NetPlaySourceSound284(key.app,47,.5f,1.f);
 // Parent Explode's ParticleManager8 and camera shake .15 are presentation tails.
 return true;
}
bool PeaMine1007Update41(Plant*p)
{
 if(!PeaMine1007Alive41(p))return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 auto*d=GetNativePlantData(p);if(!d->sourcePeaMine1007_41.ready)return true;
 // Own Update subtracts delta before PotatoMine.Update subtracts the actual
 // shared AttributeClock. Neither is replaced by a duplicate native timer.
 if(d->sourceAttribute41.remaining>0){SourceAttributeClock41 next;
  if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,(std::max)(0.f,d->sourceAttribute41.remaining-.01f),next))return true;
  d->sourceAttribute41=next;
  if(!next.remaining)d->sourceAttack41.timeline.shootQueued=true;
 }
 (void)AdvanceNativeAttributeClock41(p,.01f,PeaMine1007Attribute41);
 if(!(p=ResolveNativeAttributePlant41(key))||!PeaMine1007Alive41(p))return true;d=GetNativePlantData(p);
 if(d->sourcePeaMine1007_41.isAready&&!(key.board->mMainCounter&1)){
  bool hit=false;if(!d->sourceMineExploded41&&SeaMine41Contact(p,hit)&&hit){d->sourceMineExploded41=true;(void)PeaMine1007Explode41(p);return true;}
 }
 const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished;
 float flash=0;if(!SeaMine41NearestInterval(p,flash))return true;
 if(active){
  if(d->sourceAttribute41.remaining<=0)d->sourceAttack41.timeline.shootQueued=true;
  auto&s=d->sourcePeaMine1007_41;s.flashInterval=flash;
  if(s.isAready){s.flashTime+=.01f;if(s.flashTime>s.flashInterval)s.flashTime=0;}
 }
 // Actual PeaMine.SetInterval and PlantShootUpdate run after the active-gated
 // parent PotatoUpdate, even while the Animator is frozen.
 d->sourceAttack41.interval=flash==6.f?1.5f:flash==.2f?.5f:1.5f-std::clamp((6.f-2.f*flash)/5.f,0.f,1.f);
 if(!StepNativeSourceAttack41(p,.01f,1.f,true))return true;
 if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);
 if(d->sourceAttack41.countdown<0){d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);
  if(NativeSourcePeaMine1007Shootable41(p))d->sourceAttack41.timeline.shoot2Queued=true;
 }
 if(!active)return true;
 const SourcePlantGraph41Profile*profiles[]={&SourcePeaMine1007Graph41::mainProfile,&SourcePeaMine1007Graph41::sideProfile};
 const bool second[]={true,false};(void)AdvanceNativeSourcePlantGraphs41(key,profiles,2,.01f,second,PeaMine1007Event41);return true;
}
}
bool ReadNativeSourcePeaMine1007SideInput41(const Plant*p,FusionSourceGraph313Parameters&out)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=1007)return false;if(d->sourceAttack41.timeline.shoot2Queued)out.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);return true;}
bool ConsumeNativeSourcePeaMine1007Inputs41(Plant*p,FusionSourceGraph313TriggerMask mask)
{auto*d=GetNativePlantData(p);if(!d||d->kind!=1007)return false;if(mask&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantRise41))d->sourceAttack41.timeline.shootQueued=false;if(mask&FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot))d->sourceAttack41.timeline.shoot2Queued=false;return true;}
bool ReadNativeSourcePeaMine1007SideState41(const Plant*p,SourceAttackTimeline41&out,uint32_t&events)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=1007)return false;out=d->sourcePeaMine1007_41.secondary;events=d->sourcePeaMine1007_41.secondaryEvents;return true;}
bool WriteNativeSourcePeaMine1007SideState41(Plant*p,const SourceAttackTimeline41&next,uint32_t events)
{auto*d=GetNativePlantData(p);if(!d||d->kind!=1007)return false;d->sourcePeaMine1007_41.secondary=next;d->sourcePeaMine1007_41.secondaryEvents=events;return true;}
void ResumeNativeSourcePeaMine1007Rise41(Board*b,const SourceDelayedAction41&a)
{
 auto*c=GetNativeContext(b);if(!c||a.epoch!=c->epoch||a.lifetimeSerial!=c->lifetimeSerial)return;
 auto*p=b->mPlants.DataArrayTryToGet(a.ownerFullUid);auto*d=GetNativePlantData(p);
 if(!p||!d||!PeaMine1007Alive41(p)||d->instanceToken!=a.ownerToken||p->mNetId!=a.ownerNetId)return;
 d->sourcePeaMine1007_41.isAready=true;p->mState=STATE_POTATO_ARMED;
}
bool CrashedNativeSourcePeaMine1007_41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1007||!FusionUsesSource41Plant(1007)||!d->sourcePeaMine1007_41.isAready)return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient())return true;(void)PeaMine1007Explode41(p);return true;
}
bool NativeSourcePeaMine1007Invincible41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1007&&FusionUsesSource41Plant(1007)&&d->sourcePeaMine1007_41.invincible;}
void NativeSourcePeaMine1007Removing41(Plant*p,int reason)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1007||!FusionUsesSource41Plant(1007)||reason==9||reason==10||reason==13||reason==255||p->mNetGhost||p->mApp->NetIsClient()||!d->sourcePeaMine1007_41.ready)return;
 NativePlant41Key key;float x=0,y=0;if(!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return;
 const int raw=d->sourceAttack41.damage;
 for(int i=0;i<360;i+=10){
  // Source Quaternion(i-90)*up corresponds to native travel angle i.
  if(!EmitNativeSourcePeaMine1007Shot41(key,raw,x,y,float(i),5,true))return;
 }
}
bool GetNativeSourcePeaMine1007Pose41(const Plant*p,SourceAttackTimelinePose41&out,bool secondary)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1007||!FusionUsesSource41Plant(1007))return false;
 const auto&profile=secondary?SourcePeaMine1007Graph41::sideProfile:SourcePeaMine1007Graph41::mainProfile;
 const auto&t=secondary?d->sourcePeaMine1007_41.secondary:d->sourceAttack41.timeline;
 const auto events=secondary?d->sourcePeaMine1007_41.secondaryEvents:d->batchShotCount;
 if(!SourcePlantGraph41TimelineValid(profile,t,events,!secondary))return false;
 FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){
  const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=clip.nullMotion?nullptr:clip.nativeTrack;
  const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));
  time=name&&rate>0?float((double(loops)*clip.duration+seconds)/rate):0;
 };
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}
 return true;
}
