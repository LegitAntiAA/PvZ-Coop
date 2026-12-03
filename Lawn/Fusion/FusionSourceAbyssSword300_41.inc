namespace AbyssSword300Native41 {
bool World(const NativePlant41Key&key)
{const auto*c=key.app&&key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial?GetNativeContext(key.board):nullptr;return c&&c->epoch==key.epoch&&!c->adventureTeardown;}
Plant*Owner(const NativePlant41Key&key,bool live=true)
{if(!World(key))return nullptr;auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);return p&&d&&d->kind==300&&d->instanceToken==key.instanceToken&&(!live||!p->mDead)?p:nullptr;}
bool Contacts(const NativePlant41Key&key)
{
 if(key.board->mMainCounter&1)return true;auto*p=Owner(key);if(!p)return true;auto*c=GetNativeContext(key.board);
 auto&history=c->sourceAbyssSwordContacts300_41[key.fullUid];std::vector<uint32_t> previous;
 if(history.epoch==key.epoch&&int64_t(history.tick)+2==int64_t(key.board->mMainCounter))previous=history.zombies;
 std::vector<uint32_t>current,order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 FusionAnimationBoxCollider303 sword;if(!GetNativeSourcePlantBoxById41(p,61026196548002408LL,sword))return false;
 std::array<MiasmaPoint41,4>box;for(unsigned i=0;i<4;++i)box[i]={sword.corners[i][0],sword.corners[i][1]};
 if(sword.enabled&&sword.nodeActive)for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>polygon;uint8_t count=0;bool enabled=false;if(QueryNativeSourceRawRootCollider41(z,polygon,count,enabled)&&enabled&&count>=3&&SourceMine41PolygonsTouch(box,{polygon.data(),count}))current.push_back(uid);
 }
 // Store contact state before any damage/sound callback can remove the plant.
 history={key.epoch,key.board->mMainCounter,current};
 for(auto uid:current){p=Owner(key);if(!p)return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);
  if(!z||z->mDead||GetNativePlantData(p)->batchMode!=21||z->mMindControlled||std::abs(z->mRow-p->mRow)>1||!SourceAbyssSword300Ground41(GetNativeFusionZombieStatus(z)))continue;
  if(std::find(previous.begin(),previous.end(),uid)==previous.end())LawnNet::NetPlaySourceSound284(key.app,133,.5f,RandRangeFloat(1.3f,1.8f));
  else (void)ApplyNativeSourceTypedDamage41(z,1,GetNativePlantData(p)->sourceAttack41.damage,300,false);
 }
 return true;
}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t value)
{
 if(event==FusionSourceGraph313Event::PlantAbyssSetStatus300_41){GetNativePlantData(p)->batchMode=uint8_t(value);return true;}
 if(event!=FusionSourceGraph313Event::PlantAbyssSetSwords300_41)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 // SetSwords re-reads the real attribute count at every fresh creation.
 for(int i=0;;++i){p=Owner(key,false);if(!p)return true;const int limit=std::bit_cast<int32_t>(uint32_t(GetNativePlantData(p)->sourceAttributeCount41)+1u);
  if(i>=limit)return true;(void)CreateNativeSourceBigSword300_41(key);}
}
}
bool IsNativeSourceAbyssSword300_41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==300&&FusionUsesSource41Plant(300);}
bool CanInvokeNativeSourceAbyssSword300_41(const Plant*p)
{const auto*d=GetNativePlantData(p);return IsNativeSourceAbyssSword300_41(p)&&d->sourceAttack41.timeline.ready&&SourceAbyssSword300AttackValid41(d->sourceAttack41,d->batchShotCount)&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
bool InvokeNativeSourceAbyssSword300_41(Plant*p,bool animShoot,Projectile*&returned)
{
 returned=nullptr;if(!CanInvokeNativeSourceAbyssSword300_41(p))return false;
 // The actual Shoot1's entire body is TravelAdvanced12021-only. Ordinary
 // protected AnimShoot still executes its inherited OnShoot/Event5 prefix.
 return !animShoot||DispatchNativeSourcePlantOnShoot41(p);
}
bool InitializeNativeSourceAbyssSword300_41(Plant*p)
{
 using namespace AbyssSword300Native41;if(!IsNativeSourceAbyssSword300_41(p)||!Host(p)||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;NativePlant41Key key;
 if(!TryBindNativePlant41(p,key)||!EnsureNativePlantVisuals(key.board,300)||!CanCreateNativeSourceBigSword300_41(key))return false;
 const float origin=RandRangeFloat(.9f,1.1f); // Actual Plant.Awake precedes the singleton callback.
 auto*c=GetNativeContext(key.board);const auto prior=c->sourceAbyssSwordInstance300_41;
 auto*old=prior.token?key.board->mPlants.DataArrayTryToGet(prior.token):nullptr;const auto*od=GetNativePlantData(old);
 // GameAPP.theGameStatus is InGame0, not adventure wave/level/mode0.
 // All accepted native ordinary worlds keep TravelAdvanced5002 false.
 if(old&&old!=p&&!old->mDead&&old->mNetId==prior.id&&od&&od->instanceToken==prior.token&&od->kind==300)old->Die(0);
 if(!(p=Owner(key,false)))return true;
 c=GetNativeContext(key.board);c->sourceAbyssSwordInstance300_41={p->mNetId,key.instanceToken};
 (void)RandRangeFloat(.9f,1.1f);const float countdown=6.f*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,countdown))return false;d=GetNativePlantData(p);
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->animationSpeed=origin;d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=d->damageStage=d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;
 d->sourceAttributeCount41=0;d->waterTargetId=d->waterTargetToken=0;
 p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;
 return NativePlantSourceAttack41Valid(*d);
}
bool UpdateNativeSourceAbyssSword300_41(Plant*p)
{
 using namespace AbyssSword300Native41;if(!IsNativeSourceAbyssSword300_41(p))return false;
 if(!Playing(p)||p->mDead||!p->mIsOnBoard||!CanInvokeNativeSourceAbyssSword300_41(p))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!StepNativeSourceAttack41(p,.01f,1,false))return true;
 if(!Contacts(key)||(p=Owner(key))==nullptr)return true;
 if(NativeSourcePlantAnimatorStopped36341(p)||GetNativeSourceAttackSpeedFactor41(p)<=0||p->mSquished||p->mOnBungeeState!=PlantOnBungeeState::NOT_ON_BUNGEE)return true;
 // Own OnFixedUpdate calls Plant's no-op, then returns unless rogueShooting.
 // It never invokes Shooter.FixedUpdate or the optional direct-shot timer.
 auto*d=GetNativePlantData(p);auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);if(HasNativeSourceSwordStarfruitTarget41(p))s.timeline.shootQueued=true;}
 d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,SourceAbyss300Graph41::profile,.01f,false,Event);return true;
}
bool GetNativeSourceAbyssSword300Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!CanInvokeNativeSourceAbyssSword300_41(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceAbyss300Graph41::profile;out={};
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nullMotion?nullptr:s.nativeTrack;const float rate=FusionSourceGraph313Rate(s,d->animationSpeed);clock=rate>0?float((double(loops)*s.duration+seconds)/rate):0;};
 sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
