namespace UltimateCattail958Native41 {
bool Playing(Plant*p){return Host(p)&&!p->mBoard->mPaused&&p->mApp->mGameScene==SCENE_PLAYING&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
Projectile* Emit(const NativePlant41Key&key,uint16_t kind,int report,int raw,float x,float y){
 auto*p=ResolveNativeAttributePlant41(key);if(!p||key.board->mProjectiles.mSize>=key.board->mProjectiles.mMaxSize)return nullptr;
 NativeProjectileData shot;shot.kind=kind;shot.damage=raw;shot.specialType=6;if(!PrepareNativeProjectileSource41(shot,report,3))return nullptr;
 // Actual Cattail factory has NULL from; report is written separately after
 // creation for the second primary and for the inherited Shoot2.
 auto*q=key.board->AddProjectile(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,p->mRow,0),p->mRow,PROJECTILE_SPIKE);if(!q)return nullptr;
 q->mMotionType=MOTION_HOMING;if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}
 q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=q->mRotation=q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);q->mTargetZombieID=ZOMBIEID_NULL;q->mVelX=5.f*float(kFusionBasePixelsX)*.01f;q->mVelY=0;return q;
}
bool Pulse(const NativePlant41Key&key){
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);if(d->batchMode!=25)return true;
 SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,.15f,next))return false;d->sourceAttribute41=next;
 std::array<float,6> matrix;float x=0,y=0;if(!GetNativeSourcePlantNodeTransform(p,"GameObject",matrix)||!GetNativeSourcePlantNodePoint(p,"GameObject",x,y))return false;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.board));const double dx=matrix[0]/px,dy=-matrix[1]/py;
 struct Hit{NativePoisonRecipient41 ref;double distance;};std::vector<Hit> hits;std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);if(!z||!zd||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8> shape;uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,shape,n,enabled)||!enabled||n<3)continue;
  for(unsigned i=0;i<n;++i)shape[i]={(shape[i].x-x)/px,-(shape[i].y-y)/py};double distance=0;if(!TrySourceInfiniteRayPolygon41(dx,dy,{shape.data(),n},distance))return false;
  NativePoisonRecipient41 ref;if(std::isfinite(distance)&&CaptureNativePoisonRecipient41(z,ref))hits.push_back({ref,distance});
 }
 std::stable_sort(hits.begin(),hits.end(),[](const auto&a,const auto&b){return a.distance<b.distance;});
 for(const auto&hit:hits){p=ResolveNativeAttributePlant41(key);auto*z=ResolveNativePoisonRecipient41(hit.ref);if(!p)return true;if(!z||z->mMindControlled)continue;
  const int status=GetNativeFusionZombieStatus(z);if(status==12||status==13||status==21||status==23||status==24||status==44)continue;
  (void)SetNativeSourceJalaedAllocated41(hit.ref);p=ResolveNativeAttributePlant41(key);z=ResolveNativePoisonRecipient41(hit.ref);if(!p)return true;if(!z)continue;
  int raw=0;float zx=0,zy=0;if(!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourceZombie269NodePoint(z,"",zx,zy))return false;raw=std::bit_cast<int32_t>(uint32_t(raw)*6u);
  (void)ApplyNativeSourceCherry269ExplosionAt(key.board,zx,zy,z->mRow,5,958,raw);
  if(ResolveNativeAttributePlant41(key))if((z=ResolveNativePoisonRecipient41(hit.ref)))(void)ApplyNativeSourceKnockBackAllocated41(hit.ref,GetNativeFusionZombieStatus(z)==10?.2f:.1f,2);
 }
 return true;
}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t){
 if(event==FusionSourceGraph313Event::PlantAnimShoot41){Projectile*q=nullptr;return InvokeNativeSourceUltimateCattail958_41(p,true,q);}
 if(event==FusionSourceGraph313Event::PlantLaserUp958_41){auto*d=GetNativePlantData(p);d->batchMode=25;SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,.01f,next))return false;d->sourceAttribute41=next;LawnNet::NetPlaySourceSound284(p->mApp,144,.5f,1.f);return true;}
 if(event==FusionSourceGraph313Event::PlantLaserOver958_41){GetNativePlantData(p)->batchMode=0;return true;}return false;
}
}
bool IsNativeSourceUltimateCattail958_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==958&&FusionUsesSource41Plant(958);}
bool ChargeNativeSourceUltimateCattail958_41(Plant*p,int value){
 if(!IsNativeSourceUltimateCattail958_41(p)||!UltimateCattail958Native41::Playing(p))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 if(value>1)(void)RecoverNativeSourcePlant41(p,value);p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);
 if(!d->batchMode){d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)+uint32_t(value));if(d->sourceAttributeCount41>240){d->sourceAttributeCount41=0;d->batchMode=38;d->sourceAttack41.timeline.shoot2Queued=true;}}return true;
}
bool CanInvokeNativeSourceUltimateCattail958_41(const Plant*p){const auto*d=GetNativePlantData(p);return IsNativeSourceUltimateCattail958_41(p)&&d&&d->sourceAttack41.timeline.ready&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
bool InvokeNativeSourceUltimateCattail958_41(Plant*p,bool animShoot,Projectile*&returned){
 returned=nullptr;NativePlant41Key key;if(!CanInvokeNativeSourceUltimateCattail958_41(p)||!TryBindNativePlant41(p,key))return false;if(animShoot&&!DispatchNativeSourcePlantOnShoot41(p))return false;
 p=ResolveNativeAttributePlant41(key);if(!p)return true;if(!ChargeNativeSourceUltimateCattail958_41(p,1))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;
 int raw=0;float x=0,y=0;if(!GetNativeSourceAttackDamage41(p,raw)||key.board->mProjectiles.mMaxSize-key.board->mProjectiles.mSize<2)return false;
 LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 if(!GetNativeSourcePlantNodePoint(p,"LeftWeapon/z_2",x,y)||!UltimateCattail958Native41::Emit(key,180,-1,raw,x,y-.1f*float(GetNativeFusionPixelsY(key.board))))return false;
 p=ResolveNativeAttributePlant41(key);if(!p)return true;if(!GetNativeSourcePlantNodePoint(p,"RightWeapon/z _2",x,y))return false;returned=UltimateCattail958Native41::Emit(key,180,958,raw,x,y-.1f*float(GetNativeFusionPixelsY(key.board)));return returned!=nullptr;
}
bool InvokeNativeSourceUltimateCattail958Shoot2_41(Plant*p,Projectile*&returned){
 returned=nullptr;NativePlant41Key key;int raw=0;float x=0,y=0;if(!CanInvokeNativeSourceUltimateCattail958_41(p)||!TryBindNativePlant41(p,key)||!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,"RightWeapon/z _2",x,y))return false;
 returned=UltimateCattail958Native41::Emit(key,20,958,raw,x,y);if(returned)LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return returned!=nullptr;
}
bool InitializeNativeSourceUltimateCattail958_41(Plant*p){
 if(!IsNativeSourceUltimateCattail958_41(p)||!Host(p)||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard)||!EnsureNativeProjectileVisuals(p->mBoard,180)||!EnsureNativeProjectileVisuals(p->mBoard,20))return false;
 auto*d=GetNativePlantData(p);const float speed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);SourcePlantAttack41State s;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::Shooter,300,.5f,.5f*RandRangeFloat(.2f,.8f),s))return false;
 s.timeline.ready=true;s.timeline.phase=SourceAttackPhase41::ShooterEmpty;d->sourceAttack41=std::move(s);d->animationSpeed=speed;d->sourceAttribute41={true,0,-1,0,false,0};d->sourceAttributeCount41=0;d->batchMode=d->damageStage=d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceUltimateCattail958_41(Plant*p){
 if(!IsNativeSourceUltimateCattail958_41(p))return false;if(!UltimateCattail958Native41::Playing(p))return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!StepNativeSourceAttack41(p,.01f,1,false))return true;
 const bool active=!NativeSourcePlantAnimatorStopped36341(p)&&GetNativeSourceAttackSpeedFactor41(p)>0&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;if(!active)return true;auto*d=GetNativePlantData(p);
 if(!(key.board->mMainCounter&1)){
  (void)AdvanceNativeAttributeClock41(p,.02f,UltimateCattail958Native41::Pulse);p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
  auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;(void)InvokeNativeSourceUltimateCattail958_41(p,true,q);}p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;
 }
 auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);if(FindNativeSourceCattail41Target(p))s.timeline.shootQueued=true;}
 d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,SourceUltimateCattail958Graph41::profile,.01f,true,UltimateCattail958Native41::Event);return true;
}
bool GetNativeSourceUltimateCattail958Pose41(const Plant*p,SourceAttackTimelinePose41&out){
 if(!IsNativeSourceUltimateCattail958_41(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceUltimateCattail958Graph41::profile;if(!SourceUltimateCattail958AttackValid41(d->sourceAttack41,d->batchShotCount)||!t.ready)return false;
 FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));clock=rate>0?float((double(loops)*s.duration+seconds)/rate):0;};out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
