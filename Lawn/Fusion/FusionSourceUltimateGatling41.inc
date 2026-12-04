namespace {
bool UltimateGatling41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==927&&FusionUsesSource41Plant(927);}
void UltimateGatling41Energy(Plant*p,int value){
 auto*d=GetNativePlantData(p);if(!d||!UltimateGatling41(p)||!d->sourceUltimateGatling41.ready||!Current(p)||p->mDead||!d->batchMode)return;
 d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)+uint32_t(value));
 if(d->sourceAttributeCount41>150000){d->sourceAttack41.timeline.shoot2Queued=true;d->sourceAttack41.timeline.shootQueued=false;d->batchMode=0;d->sourceAttributeCount41=0;return;}
 d->sourceUltimateGatling41.rate=d->sourceAttributeCount41>100000?2.f:d->sourceAttributeCount41>50000?1.5f:1.f;
}
Zombie* UltimateGatling41Target(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return nullptr;Zombie*z=nullptr;
 const float right=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*PX);
 while(p->mBoard->IterateZombies(z)){const auto*d=GetNativeSourceZombieData(z);float zx=0,zy=0;
  if(d&&!z->mDead&&!d->beforeDying&&d->health>0&&!z->mMindControlled&&z->mRow==p->mRow&&
   FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),false,false)&&
   GetNativeSourceZombie269NodePoint(z,"",zx,zy)&&zx>x&&zx<right)return z;
 }return nullptr;
}
Projectile* UltimateGatling41Emit(const NativePlant41Key&key,uint16_t kind,int raw,float x,float y,float speed){
 auto*p=ResolveNativeAttributePlant41(key);if(!p||key.board->mProjectiles.mSize>=key.board->mProjectiles.mMaxSize)return nullptr;
 auto*q=key.board->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=MOTION_STRAIGHT;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mShadowY=y;
 q->mVelX=speed*float(PX)*.01f;q->mVelY=q->mVelZ=q->mAccZ=q->mRotation=q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 NativeProjectileData shot;shot.kind=kind;shot.damage=raw;shot.sourceNormalSpeed41=speed;
 if(!PrepareNativeProjectileSource41(shot,927,0)||!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}return q;
}
Projectile* UltimateGatling41Shoot(Plant*p){
 NativePlant41Key key;int raw=0;float x=0,y=0;
 if(!TryBindNativePlant41(p,key)||!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,"head/Shoot",x,y)||!EnsureNativeProjectileVisuals(p->mBoard,93))return nullptr;
 const float rate=GetNativePlantData(p)->sourceUltimateGatling41.rate;
 const float charge=(std::clamp)(float(GetNativePlantData(p)->sourceAttributeCount41)/150000.f,0.f,1.f);
 const int damage=PlantDamageSourceInt32(float(raw)+(float(raw)*3.f-float(raw))*charge);const float speed=rate==1.5f?9.f:6.f;
 Projectile*last=nullptr;for(int i=-1;i<=1;++i)if(!(last=UltimateGatling41Emit(key,93,damage,x,y-float(i)*.3f*float(GetNativeFusionPixelsY(key.board)),speed)))return nullptr;
 const auto bulletUid=key.board->mProjectiles.DataArrayGetID(last);
 if(!(p=ResolveNativeAttributePlant41(key)))return nullptr;LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 GetNativePlantData(p)->sourceAttack41.shootSpeedWritten=true;GetNativePlantData(p)->sourceAttack41.shootSpeed=GetNativePlantData(p)->sourceUltimateGatling41.rate;
 const int value=PlantDamageSourceInt32(float(p->mPlantHealth)*.1f),minimum=PlantDamageSourceInt32(float(p->mPlantMaxHealth)*.0625f);
 if(p->mPlantHealth<=minimum)UltimateGatling41Energy(p,value);
 else {p->mPlantHealth=SourcePlantDamage41Subtract(p->mPlantHealth,value);NativePlantHealthChanged(p,value,false,true);
  if((p=ResolveNativeAttributePlant41(key))&&p->mPlantHealth<=minimum){p->mPlantHealth=minimum;NativePlantHealthChanged(p);}}
 if(!ResolveNativeAttributePlant41(key))return nullptr;return key.board->mProjectiles.DataArrayTryToGet(bulletUid);
}
void UltimateGatling41Sector(Plant*p){
 NativePlant41Key key;int raw=0;float x=0,y=0;if(!TryBindNativePlant41(p,key)||!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,"head/Shoot",x,y))return;
 const int damage=std::bit_cast<int32_t>(uint32_t(raw)*36u);std::vector<uint32_t> seen;
 for(int ray=0;ray<15;++ray){
  p=ResolveNativeAttributePlant41(key);if(!p)return;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return;
  const double a=(-15.+double(ray)*2.142857)*pi/180.;const double dx=std::cos(a),dy=std::sin(a);
  struct Hit{NativePoisonRecipient41 ref;double distance;};std::vector<Hit> hits;
  for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
   std::array<MiasmaPoint41,8>shape;uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,shape,n,enabled)||!enabled||n<3)continue;
   for(unsigned i=0;i<n;++i)shape[i]={float((shape[i].x-x)/PX),float(-(shape[i].y-y)/GetNativeFusionPixelsY(key.board))};
   double distance=0;if(!TrySourceInfiniteRayPolygon41(dx,dy,{shape.data(),n},distance)||!std::isfinite(distance)||distance>20)continue;
   NativePoisonRecipient41 ref;if(CaptureNativePoisonRecipient41(z,ref))hits.push_back({ref,distance});
  }
  std::stable_sort(hits.begin(),hits.end(),[](const auto&a,const auto&b){return a.distance<b.distance;});
  for(const auto&hit:hits){if(std::find(seen.begin(),seen.end(),hit.ref.localUID)!=seen.end())continue;seen.push_back(hit.ref.localUID);
   if(!ResolveNativeAttributePlant41(key))return;if(auto*z=ResolveNativePoisonRecipient41(hit.ref))(void)ApplyNativeSourceTypedDamage41(z,1,damage,927,false);}
 }
}
void UltimateGatling41Interval(Plant*p)
{
 NativePlant41Key key;int raw=0;float x=0,y=0;
 if(!TryBindNativePlant41(p,key)||!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,"head/Shoot",x,y))return;
 auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const int row=p->mRow;
 if(!CanApplyNativeSourceFireLine363(b,row,false,nullptr,927,std::bit_cast<int32_t>(uint32_t(raw)*18u),true)||!CanApplyNativeSourceGlobalFreeze41(b,x,y,400))return;
 (void)ApplyNativeSourceFireLine363(b,row,false,927,std::bit_cast<int32_t>(uint32_t(raw)*18u),true);
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return;(void)ApplyNativeSourceGlobalFreeze41(b,x,y,400);
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return;
 std::vector<uint32_t> plants;Plant*q=nullptr;while(b->IteratePlants(q))if(!q->mDead&&q->mRow==row)plants.push_back(b->mPlants.DataArrayGetID(q));
 for(auto uid:plants){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return;q=b->mPlants.DataArrayTryToGet(uid);
  if(!q||q->mDead||!NativeSourcePlantRecoveryAllowed41(q))continue;
  (void)RecoverNativeSourcePlant41(q,1000);
 }
}
bool UltimateGatling41Event(Plant*p,FusionSourceGraph313Event event,int32_t){
 if(event==FusionSourceGraph313Event::PlantGatlingRaised927_41||event==FusionSourceGraph313Event::PlantDefaultStatus41){GetNativePlantData(p)->batchMode=8;return true;}
 if(event==FusionSourceGraph313Event::PlantAnimShoot41){Projectile*q=nullptr;return InvokeNativeSourceUltimateGatling927_41(p,true,false,q);}
 if(event==FusionSourceGraph313Event::PlantGatlingBlast927_41){for(int sound:{61,59,60})LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(sound),.5f,1.f);UltimateGatling41Sector(p);return true;}
 if(event==FusionSourceGraph313Event::PlantGatlingInterval927_41){UltimateGatling41Interval(p);return true;}
 auto*d=GetNativePlantData(p);
 if(event==FusionSourceGraph313Event::PlantGatlingEnd927_41){
  d->sourceUltimateGatling41.gun=false;d->sourceUltimateGatling41.rate=1;
  const auto uid=p->mBoard->mPlants.DataArrayGetID(p),token=d->instanceToken;auto*c=GetNativeContext(p->mBoard);
  std::erase_if(c->sourceDelayedActions41,[&](const auto&a){return a.kind==SourceDelayedAction41Kind::UltimateGatling927_41&&a.ownerFullUid==uid&&a.ownerToken==token;});return true;
 }
 if(event==FusionSourceGraph313Event::PlantGatlingStart927_41){
  NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;d->sourceUltimateGatling41.gun=true;d->sourceUltimateGatling41.rate=2;
  Projectile*q=nullptr;if(!InvokeNativeSourceUltimateGatling927_41(p,false,false,q))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;
  SourceDelayedAction41 a;a.kind=SourceDelayedAction41Kind::UltimateGatling927_41;a.remaining=.075f;a.initialNativeTick=key.board->mMainCounter;a.epoch=key.epoch;a.lifetimeSerial=key.lifetimeSerial;a.ownerFullUid=key.fullUid;a.ownerToken=key.instanceToken;a.ownerNetId=p->mNetId;a.capturedReport=927;
  if(!SourceDelayedAction41Valid(a))return false;GetNativeContext(key.board)->sourceDelayedActions41.push_back(a);return true;
 }return false;
}
void InitializeUltimateGatling41(Plant*p){
 auto*d=GetNativePlantData(p);const float speed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);
 SourcePlantAttack41State attack;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::Shooter,80,.5f,.5f*RandRangeFloat(.2f,.8f),attack))return;
 attack.timeline.ready=true;attack.timeline.phase=SourceAttackPhase41::ShooterEmpty;d->sourceAttack41=attack;
 d->sourceUltimateGatling41={};auto&s=d->sourceUltimateGatling41;s.ready=true;s.raised.ready=true;s.raised.phase=SourceAttackPhase41::ShooterEmpty;
 d->sourceAttributeCount41=0;d->animationSpeed=speed;d->batchMode=d->batchBagCount=d->batchRageTicks=d->batchShotCount=d->damageStage=d->productionTicks=d->pendingProductionTicks=0;d->waterTargetId=d->waterTargetToken=0;
 d->idleSeconds=0;d->shootSeconds=-1;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;p->SetSleeping(false);p->mWakeUpCounter=0;
}
bool UpdateUltimateGatling41(Plant*p){
 if(!UltimateGatling41(p))return false;if(!Playing(p)||p->mDead||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!StartNativeSourceUltimateGatling927_41(p)||!StepNativeSourceAttack41(p,.01f,1,false))return true;
 if(NativeSourcePlantAnimatorStopped36341(p)||GetNativeSourceAttackSpeedFactor41(p)<=0||p->mSquished||p->mOnBungeeState!=PlantOnBungeeState::NOT_ON_BUNGEE)return true;
 auto*d=GetNativePlantData(p);
 if(!(key.board->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;(void)InvokeNativeSourceUltimateGatling927_41(p,true,false,q);}p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(d->batchMode==8){if(d->batchBagCount)s.timeline.shootQueued=true;else if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);s.timeline.shootQueued=UltimateGatling41Target(p)!=nullptr;}}
 d->idleSeconds+=.01f*d->animationSpeed;
 const SourcePlantGraph41Profile*profiles[]={&SourceUltimateGatling927Graph41::baseProfile,&SourceUltimateGatling927Graph41::profile};const bool secondary[]={false,true};
 (void)AdvanceNativeSourcePlantGraphs41(key,profiles,2,.01f,secondary,UltimateGatling41Event);return true;
}
bool UltimateSteel41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&(d->kind==93||d->kind==0)&&d->sourceFromType41==927&&d->sourceMovingWay41==0;}
bool UltimateSteel41Target(const Projectile*p,Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&d&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&!z->mMindControlled&&z->mBoard==p->mBoard&&z->mRow==p->mRow&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z));}
bool UltimateSteel41Impact(Projectile*p,Zombie*z)
{
 if(!UltimateSteel41(p))return false;if(!Playing(p)||p->mDead||!UltimateSteel41Target(p,z))return true;
 auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto uid=b->mProjectiles.DataArrayGetID(p),zuid=b->mZombies.DataArrayGetID(z);const int raw=GetNativeProjectileData(p)->damage;const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;const int order=p->mRenderOrder;
 if(!ApplyNativeSourceProjectileDamage41(p,z,0,raw,927,false))return true;
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return true;
 app->AddTodParticle(x,y,order,PARTICLE_PEA_SPLAT);LawnNet::NetBroadcastParticle(app,x,y,order,PARTICLE_PEA_SPLAT);
 z=b->mZombies.DataArrayTryToGet(zuid);FusionSource41ArmorFacts armor;FusionSource41ImpactSoundPlan sound;
 if(z&&QueryNativeSource41ArmorFacts(z,armor)&&TryPlanGarlic177ImpactSound41(GetNativeFusionZombieKind(z),armor,sound))for(uint8_t i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(app,uint16_t(sound.first[i]+RandRangeInt(0,sound.count[i]-1)),.5f,1.f);
 p=b->mProjectiles.DataArrayTryToGet(uid);if(p&&!p->mDead&&GetNativeProjectileData(p))Retire(p);return true;
}
}
void NativeSourcePlantHealthEvent41(Plant*changed,int value,bool recovery,bool real)
{
 if(!changed||!Current(changed))return;auto*b=changed->mBoard;auto*app=changed->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto uid=b->mPlants.DataArrayGetID(changed);const auto*initial=GetNativePlantData(changed);if(!initial)return;const auto token=initial->instanceToken;
 NativeSourceHugeNut997PlantHealth41(changed,value,recovery,real);
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return;changed=b->mPlants.DataArrayTryToGet(uid);const auto*changedData=GetNativePlantData(changed);if(!changed||!changedData||changedData->instanceToken!=token||!value)return;
 const uint16_t changedKind=changedData->kind;uint32_t tags=0;const bool donorNut=TryGetNativeSourcePlantTags41(changed,tags)&&(tags&(1u<<8));
 std::vector<uint32_t> subscribers;Plant*p=nullptr;
 while(b->IteratePlants(p))if(!p->mDead){const auto*d=GetNativePlantData(p);
    if(recovery&&changedKind!=310&&d&&d->kind==310&&FusionUsesSource41Plant(310))subscribers.push_back(b->mPlants.DataArrayGetID(p));}
 for(auto uid:subscribers){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return;p=b->mPlants.DataArrayTryToGet(uid);if(!p||p->mDead)continue;
    ReceiveNativeSourceMachineRecovery41(p,value,donorNut);}
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return;
 const auto listeners=GetNativeContext(b)->sourceUltimateGatlingHealthSubscribers927_41;for(const auto&ref:listeners){p=ResolveNativeAttributePlant41(ref);if(p)UltimateGatling41Energy(p,value);}
}

bool IsNativeSourceUltimateGatling927_41(const Plant*p){return UltimateGatling41(p);}
bool CanInvokeNativeSourceUltimateGatling927_41(const Plant*p){const auto*d=GetNativePlantData(p);return UltimateGatling41(p)&&d->sourceUltimateGatling41.ready&&d->sourceAttack41.timeline.ready&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
bool InvokeNativeSourceUltimateGatling927_41(Plant*p,bool animShoot,bool secondary,Projectile*&returned){
 returned=nullptr;NativePlant41Key key;if(!CanInvokeNativeSourceUltimateGatling927_41(p)||!TryBindNativePlant41(p,key))return false;
 if(animShoot&&!DispatchNativeSourcePlantOnShoot41(p))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;
 if(secondary){int raw=0;float x=0,y=0;if(!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,"head/Shoot",x,y)||!EnsureNativeProjectileVisuals(key.board,0))return false;
  returned=UltimateGatling41Emit(key,0,raw,x,y,6);if(returned)LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return returned!=nullptr;}
 returned=UltimateGatling41Shoot(p);return returned||!ResolveNativeAttributePlant41(key);
}
bool StartNativeSourceUltimateGatling927_41(Plant*p){
 if(!UltimateGatling41(p)||!Current(p)||p->mDead)return true;auto*d=GetNativePlantData(p);if(!d->sourceUltimateGatling41.ready)return false;if(d->sourceUltimateGatling41.started)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 GetNativeContext(key.board)->sourceUltimateGatlingHealthSubscribers927_41.push_back(key);d->sourceUltimateGatling41.started=true;return true;
}
void RemoveNativeSourceUltimateGatling927_41(Plant*p){
 if(!UltimateGatling41(p)||!Current(p))return;auto*c=GetNativeContext(p->mBoard);if(!c)return;const auto uid=p->mBoard->mPlants.DataArrayGetID(p),token=GetNativePlantData(p)->instanceToken;
 std::erase_if(c->sourceUltimateGatlingHealthSubscribers927_41,[&](const auto&r){return r.fullUid==uid&&r.instanceToken==token;});
 std::erase_if(c->sourceDelayedActions41,[&](const auto&a){return a.kind==SourceDelayedAction41Kind::UltimateGatling927_41&&a.ownerFullUid==uid&&a.ownerToken==token;});
}
void ResumeNativeSourceUltimateGatling927_41(Board*b,const SourceDelayedAction41&action){
 if(!b||!b->mApp||b->mApp->mBoard!=b||!SourceDelayedAction41Valid(action)||action.kind!=SourceDelayedAction41Kind::UltimateGatling927_41)return;
 const NativePlant41Key key{b->mApp,b,action.ownerFullUid,action.ownerToken,action.epoch,action.lifetimeSerial,927};auto*p=ResolveNativeAttributePlant41(key);
 if(!p||p->mNetId!=action.ownerNetId||!GetNativePlantData(p)->sourceUltimateGatling41.gun)return;
 // MoreShoot_d__12: rate2, virtual Shoot1(slot73), await Delay75(Update), repeat.
 GetNativePlantData(p)->sourceUltimateGatling41.rate=2;Projectile*q=nullptr;if(!InvokeNativeSourceUltimateGatling927_41(p,false,false,q))return;
 p=ResolveNativeAttributePlant41(key);if(!p||!GetNativePlantData(p)->sourceUltimateGatling41.gun)return;
 auto next=action;next.remaining=.075f;next.initialNativeTick=b->mMainCounter;GetNativeContext(b)->sourceDelayedActions41.push_back(next);
}
bool ReadNativeSourceUltimateGatlingBase927_41(const Plant*p,SourceAttackTimeline41&t,uint32_t&events){const auto*d=GetNativePlantData(p);if(!UltimateGatling41(p))return false;t=d->sourceUltimateGatling41.raised;events=d->sourceUltimateGatling41.raisedEvents;return true;}
bool WriteNativeSourceUltimateGatlingBase927_41(Plant*p,const SourceAttackTimeline41&t,uint32_t events){auto*d=GetNativePlantData(p);if(!UltimateGatling41(p))return false;d->sourceUltimateGatling41.raised=t;d->sourceUltimateGatling41.raisedEvents=events;return true;}
bool ReadNativeSourceUltimateGatlingParameters927_41(const Plant*p,FusionSourceGraph313Parameters&input){const auto*d=GetNativePlantData(p);if(!UltimateGatling41(p))return false;input.attackSpeed=d->sourceAttack41.shootSpeedWritten?d->sourceAttack41.shootSpeed:1.f;return true;}
bool GetNativeSourceUltimateGatlingPose927_41(const Plant*p,bool base,SourceAttackTimelinePose41&out){
 if(!UltimateGatling41(p))return false;const auto*d=GetNativePlantData(p);const auto&profile=base?SourceUltimateGatling927Graph41::baseProfile:SourceUltimateGatling927Graph41::profile;
 SourceAttackTimeline41 t;uint32_t events=0;if(!ReadNativeSourcePlantGraph41State(p,profile,t,events)||!SourcePlantGraph41TimelineValid(profile,t,events,!base))return false;
 FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));clock=rate>0?float((double(loops)*s.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
