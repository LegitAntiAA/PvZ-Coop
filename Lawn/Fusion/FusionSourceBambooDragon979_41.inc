namespace {
bool Bamboo979Plant41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==979&&FusionUsesSource41Plant(979);}
bool Bamboo979Bindings41(Plant*p)
{
 if(!Bamboo979Plant41(p)||!Host(p)||p->mDead||!p->mIsOnBoard||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 float x=0,y=0;return GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&GetNativeSourcePlantNodePoint(p,"Shoot",x,y)&&
  EnsureNativeWorldRemainder269Assets(p->mBoard,NativeWorldRemainder269Family::FlyingDragon979_41,0)&&
  EnsureNativeProjectileVisuals(p->mBoard,0)&&LawnNet::NetSourceSound284Ready(p->mApp,42)&&LawnNet::NetSourceSound284Ready(p->mApp,61);
}
bool Bamboo979Search41(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto it=order.rbegin();it!=order.rend();++it){auto*z=p->mBoard->mZombies.DataArrayTryToGet(*it);if(!z||z->mDead||z->mMindControlled||z->mRow!=p->mRow)continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return false;if(zx>x&&zx<x+8.f*float(kFusionBasePixelsX))return true;
 }
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(z&&!z->mDead&&d&&(d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;}
 return NativeGoldMagnet269CanTrigger(p); // Actual inherited Plant.Shootable fallback.
}
bool Bamboo979Fire41(Plant*p)
{
 Shooter33Owner41 owner(p);float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 p->mBoard->mIceMinX[p->mRow]=(std::max)(p->mBoard->mIceMinX[p->mRow],int(std::floor(x+8.f*float(kFusionBasePixelsX))));
 auto*d=GetNativePlantData(p);d->sourceAttributeCount41=SniperLeavesI32_41(uint32_t(d->sourceAttributeCount41)+1u);
 if(d->sourceAttributeCount41>=20)d->sourceAttributeCount41=0;const bool cherry=d->sourceAttributeCount41==0;
 // Ordinary supported world binds TU36/TU37/TU12023 false. Actual private
 // hitCount starts -1 and has no ordinary writer: currentAttack is unchanged.
 const int raw=d->sourceAttack41.damage;LawnNet::NetPlaySourceSound284(p->mApp,61,.5f,1.f);
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 std::vector<NativePoisonRecipient41>victims;
 for(auto it=order.rbegin();it!=order.rend();++it){auto*z=p->mBoard->mZombies.DataArrayTryToGet(*it);if(!z||z->mDead||z->mMindControlled||z->mRow!=p->mRow)continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return false;if(!(zx>x&&zx<x+8.f*float(kFusionBasePixelsX)))continue;
  NativePoisonRecipient41 key;if(!CaptureNativePoisonRecipient41(z,key)||!CanApplyNativeSourceTypedDamage41(z,12,raw,979,false)||
   (cherry&&!CanApplyNativeSourceKnockBackAllocated41(key,2)))return false;victims.push_back(key);
 }
 for(const auto&key:victims){p=owner.P(false);auto*z=ResolveNativePoisonRecipient41(key);if(!p)return true;if(!z)continue;
  if(cherry){float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return false;zy-=.5f*float(GetNativeFusionPixelsY(owner.key.board));
   if(!CanApplyNativeSourceCherry269ExplosionAt(owner.key.board,zx,zy,z->mRow,2,979,raw))return false;
   (void)ApplyNativeSourceCherry269ExplosionAt(owner.key.board,zx,zy,z->mRow,2,979,raw);if(!owner.World())return true;
   if(ResolveNativePoisonRecipient41(key))(void)ApplyNativeSourceKnockBackAllocated41(key,.1f,2);
  }
  if(!owner.World())return true;if((z=ResolveNativePoisonRecipient41(key))){
   (void)ApplyNativeSourceTypedDamage41(z,12,raw,979,false);if(!owner.World())return true;
   if(ResolveNativePoisonRecipient41(key))(void)WarmNativeSourceZombieAllocated41(key);
  }
 }return true;
}
bool Bamboo979Summon41(Plant*p,int32_t ordinal)
{
 Shooter33Owner41 owner(p);if(!owner.World()||p->mDead)return true;auto*d=GetNativePlantData(p);
 const int bound=SniperLeavesI32_41(uint32_t(d->sourceShootingLevel41)+1u);if(ordinal>=bound)return true;
 if(!CreateNativeSourceFlyingDragon979_41(owner.key))return false;
 if(!owner.World()||!owner.P())return true;
 SourceDelayedAction41 a;a.kind=SourceDelayedAction41Kind::BambooDragon979Summon;a.remaining=.2f;a.initialNativeTick=p->mBoard->mMainCounter;
 a.epoch=owner.key.epoch;a.lifetimeSerial=owner.key.lifetimeSerial;a.ownerFullUid=owner.key.fullUid;a.ownerToken=owner.key.instanceToken;a.ownerNetId=owner.net;a.capturedReport=979;
 a.ordinal=SniperLeavesI32_41(uint32_t(ordinal)+1u);if(!SourceDelayedAction41Valid(a))return false;GetNativeContext(owner.key.board)->sourceDelayedActions41.push_back(a);return true;
}
bool Bamboo979BaseShoot41(Plant*p,Projectile*&returned,bool secondary)
{
 returned=nullptr;if(!Bamboo979Bindings41(p))return false;Shooter33Owner41 owner(p);
 if(!secondary){auto parent=GetNativePlantData(p)->sourceAttack41.parent;SourceShooterParent41Plan plan;
  if(!TrySourceShooterParent41(parent,false,false,false,true,plan))return false;GetNativePlantData(p)->sourceAttack41.parent=parent;
  if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;p=owner.P(false);if(!p)return true;}
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 returned=CreateDirectTail8Pea41(p,x,y,p->mRow,0,GetNativePlantData(p)->sourceAttack41.damage);
 if(returned&&owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return returned!=nullptr;
}
bool Bamboo979Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 auto*d=GetNativePlantData(p);if(event==FusionSourceGraph313Event::PlantStartShooting41){
  // Actual FireLine.damaging=false: its independently emitted damage is off.
  // Sprite/native fire loop is retained; ParticleSystem FireLine is cosmetic.
  d->batchMode=25;LawnNet::NetPlaySourceSound284(p->mApp,42,.2f,1.f);return true;
 }
 if(event==FusionSourceGraph313Event::PlantEndShooting41){d->batchMode=0;return Bamboo979Summon41(p,0);}
 return false;
}
bool InitializeBamboo979_41(Plant*p)
{
 if(!Bamboo979Bindings41(p)||!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,4.f*RandRangeFloat(.2f,.8f)))return false;
 auto*d=GetNativePlantData(p);d->animationSpeed=RandRangeFloat(.9f,1.1f);d->idleSeconds=0;d->shootSeconds=-1;d->damageStage=0;
 d->batchMode=d->batchBagCount=d->batchRageTicks=d->batchShotCount=d->sourceAttributeCount41=0;d->sourceAttribute41={};
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool UpdateBamboo979_41(Plant*p)
{
 if(!Bamboo979Plant41(p))return false;if(!Host(p)||p->mDead)return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter)return true;
 if(!StepNativeSourceAttack41(p,.01f,1,false)||!Bamboo979Bindings41(p)||p->mIsAsleep||p->mSquished||NativePlantDisabled363(p))return true;
 Shooter33Owner41 owner(p);
 if(!(p->mBoard->mMainCounter&1)){
  // Actual override invokes Shooter.FixedUpdate before its own fire sweep.
  auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!Bamboo979BaseShoot41(p,q,false))return true;}p=owner.P();if(!p)return true;d=GetNativePlantData(p);
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;
  if(d->batchMode==25&&!Bamboo979Fire41(p))return true;p=owner.P();if(!p)return true;d=GetNativePlantData(p);
 }
 d->sourceAttack41.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(d->sourceAttack41.countdown<0){d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);
  if(Bamboo979Search41(p))d->sourceAttack41.timeline.shootQueued=true;}
 (void)AdvanceNativeSourcePlantGraph41(owner.key,SourceBambooDragon979_41::profile,.01f,false,Bamboo979Event41);
 if((p=owner.P()))GetNativePlantData(p)->idleSeconds+=.01f*GetNativePlantData(p)->animationSpeed;return true;
}
}
bool IsNativeSourceBambooDragon979_41(const Plant*p){return Bamboo979Plant41(p);}
void ResumeNativeSourceBambooDragon979_41(Board*b,const SourceDelayedAction41&a)
{
 const auto*c=GetNativeContext(b);if(!b||!b->mApp||b->mApp->mBoard!=b||!c||c->adventureTeardown||c->epoch!=a.epoch||c->lifetimeSerial!=a.lifetimeSerial||!SourceDelayedAction41Valid(a))return;
 auto*p=b->mPlants.DataArrayTryToGet(a.ownerFullUid);const auto*d=GetNativePlantData(p);
 if(!p||p->mDead||!d||d->kind!=979||d->instanceToken!=a.ownerToken||p->mNetId!=a.ownerNetId)return;(void)Bamboo979Summon41(p,a.ordinal);
}
bool RestoreNativeSourceBambooDragon979Clock41(Plant*p)
{if(!Bamboo979Plant41(p)||!Host(p)||p->mDead)return false;auto&s=GetNativePlantData(p)->sourceAttack41;s.countdown=s.interval;return true;}
bool GetNativeSourceBambooDragon979Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!Bamboo979Plant41(p)||!d->sourceAttack41.timeline.ready)return false;
 const auto&profile=SourceBambooDragon979_41::profile;const auto&t=d->sourceAttack41.timeline;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,false))return false;FusionSourceGraph313Parameters input;
 if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;
  const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));time=name&&rate>0?float((double(loops)*s.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
