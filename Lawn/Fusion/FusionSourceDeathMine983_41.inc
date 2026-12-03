namespace {
bool DeathMine983Alive41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==983&&FusionUsesSource41Plant(983)&&!p->mDead&&!(d->crushFlags366&2);}
Plant* DeathMine983Allocated41(const NativePlant41Key&key)
{
 if(!key.app||key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial)return nullptr;
 const auto*c=GetNativeContext(key.board);if(!c||c->epoch!=key.epoch)return nullptr;
 auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);
 return p&&d&&d->kind==key.kind&&d->instanceToken==key.instanceToken?p:nullptr;
}
bool DeathMine983Attribute41(const NativePlant41Key&key)
{auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;GetNativePlantData(p)->sourceAttack41.timeline.shootQueued=true;return true;}
bool DeathMine983Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 auto*d=GetNativePlantData(p);
 if(event==FusionSourceGraph313Event::PlantRiseOver41){d->sourcePotathisom41.isAready=true;p->mState=STATE_POTATO_ARMED;return true;}
 if(event!=FusionSourceGraph313Event::PlantStartRise41)return false;
 d->sourcePotathisom41.invincible=true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 SourceDelayedAction41 a;a.kind=SourceDelayedAction41Kind::PotatoMineRiseOver41;a.remaining=0;a.initialNativeTick=key.board->mMainCounter;
 a.epoch=key.epoch;a.lifetimeSerial=key.lifetimeSerial;a.ownerFullUid=key.fullUid;a.ownerToken=key.instanceToken;a.ownerNetId=p->mNetId;a.capturedReport=983;
 if(!SourceDelayedAction41Valid(a))return false;GetNativeContext(key.board)->sourceDelayedActions41.push_back(a);
 LawnNet::NetPlaySourceSound284(key.app,48,.5f,1.f);return true;
}
bool DeathMine983Initialize41(Plant*p)
{
 auto*d=GetNativePlantData(p);d->sourceAttribute41={true,RandRangeFloat(14,16),-1,0,false,0};
 (void)RandRangeFloat(.9f,1.1f);SourceAttributeClock41 clock;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,30,clock))return false;d->sourceAttribute41=clock;
 d->sourceAttributeCount41=0;d->sourceFurnace41={};d->sourcePotathisom41={};auto&s=d->sourcePotathisom41;
 s.ready=true;s.flashInterval=s.flashTime=2;s.flash.ready=true;s.flash.phase=SourceAttackPhase41::ShooterEmpty;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterShoot; // Start.Play("in").
 d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=0;d->batchShotCount=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_NOTREADY;p->mStateCountdown=p->mDoSpecialCountdown=p->mLaunchCounter=p->mShootingCounter=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool DeathMine983SpawnDoll41(const NativePlant41Key&owner,float x,float y,int row)
{
 if(!DeathMine983Allocated41(owner))return true;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(owner.board,order))return false;
 uint16_t chosenKind=0xffff;uint32_t chosenUid=0,chosenToken=0;int64_t largest=INT64_MIN,total=0;
 for(auto uid:order){auto*z=owner.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);bool hit=false;
  if(!z||z->mDead||!d||d->kind==247||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mRow!=row)continue;
  if(!PotatoCircleHit41(z,x,y,1,hit))return false;if(!hit)continue;
  const int64_t current=int64_t(d->health)+z->mHelmHealth+z->mShieldHealth;
  if(chosenKind!=0xffff&&current<=largest)continue;
  largest=current;chosenKind=d->kind;chosenUid=uid;chosenToken=d->instanceToken;total=int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth+z->mShieldMaxHealth;
 }
 if(chosenKind==0xffff)return true;if(total<=0||total>INT_MAX)return false;
 float spawnX=0,spawnY=0;auto*source=DeathMine983Allocated41(owner);if(!source||!GetNativeSourcePlantNodePoint(source,"Shadow",spawnX,spawnY))return false;
 NativeSourceZombieSpawnRequest request;request.kind=247;request.row=row;request.positionedShadowX=true;request.shadowX=spawnX;
 if(!CanSpawnNativeSourceZombie(owner.board,request))return false;auto*z=SpawnNativeSourceZombie(owner.board,request);
 if(!DeathMine983Allocated41(owner)||!z)return true;
 auto*target=owner.board->mZombies.DataArrayTryToGet(chosenUid);const auto*td=GetNativeSourceZombieData(target);
 if(!target||!td||td->instanceToken!=chosenToken)return true;
 chosenKind=td->kind;total=int64_t(target->mBodyMaxHealth)+target->mHelmMaxHealth+target->mShieldMaxHealth;if(total<=0||total>INT_MAX)return false;
 auto*d=GetNativeSourceZombieData(z);
 if(!d||d->kind!=247||!SetNativeVoodooType24741(z,chosenKind))return false;
 d->health=float(total);z->mBodyHealth=z->mBodyMaxHealth=int(total);d->sourceVoodooRate24741=SourceZombieLeaderCategory41(chosenKind)?.5f:1.f;
 // Ordinary mode does not enable Travel29's optional doubling.
 return true;
}
bool DeathMine983Killing41(Plant*p)
{
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;World world(owner.board);
 const int col=p->mPlantCol,row=p->mRow,raw=GetNativePlantData(p)->sourceAttack41.damage;
 const float dx=float(owner.board->GetCellCenterX(col,row)-.3*kFusionBasePixelsX);
 const float dy=float(owner.board->GetPosYBasedOnRow(dx,row)+50-.2*GetNativeFusionPixelsY(owner.board));
 if(!CanApplyNativeSourceDoom41(owner.board,dx,dy,col,row,false,false,raw,983)||!CanApplyNativeSourceJala41(owner.board,row,raw,983))return false;
 (void)ApplyNativeSourceDoom41(owner.board,dx,dy,col,row,false,false,raw,983);if(!world.Same())return true;
 (void)ApplyNativeSourceJala41(owner.board,row,raw,983);if(!world.Same())return true;
 std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantListOrder41(owner.board,cell,false))return false;
 std::vector<NativePlant41Key>clear;
 for(const auto&key:cell){auto*q=ResolveNativeAttributePlant41(key);if(!q||std::abs(q->mPlantCol-col)>1||std::abs(q->mRow-row)>1)continue;uint32_t tags=0;
  if(!TryGetNativeSourcePlantTags41(q,tags))return false;
  if(key.kind==254||key.kind==956||key.kind==983||SourcePot41SerializedIsLily(key.kind)||(tags&((1u<<0)|(1u<<14)|(1u<<15))))continue;
  clear.push_back(key);
 }
 for(const auto&key:clear){if(!world.Same())return true;auto*q=ResolveNativeAttributePlant41(key);if(!q)continue;q->Die(0);
  if(!world.Same())return true;const bool randomDrop=RandRangeInt(0,1)==0;q=DeathMine983Allocated41(key);if(!q)continue;
  if(!randomDrop&&GetNativePlantData(q)->sourceCurseValue41<=0)continue; // Actual HasEffect103; Travel28 is off.
  float x=0,y=0;if(!GetNativeSourcePlantNodePoint(q,"Shadow",x,y))return false;
  if(!CreateNativeDroppedCard269(owner.board,key.kind,0,x,y-.5f*float(GetNativeFusionPixelsY(owner.board)),true))return false;
 }
 if(!world.Same()||!(p=DeathMine983Allocated41(owner)))return true;float x=0,y=0;
 return GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&DeathMine983SpawnDoll41(owner,x,y,row);
}
bool DeathMine983Explode41(Plant*p)
{
 NativePlant41Key owner;if(!DeathMine983Alive41(p)||!TryBindNativePlant41(p,owner))return false;
 auto*app=owner.app;p->Die(0);
 if(app->mBoard==owner.board&&GetNativeContextLifetimeSerial41(owner.board)==owner.lifetimeSerial)LawnNet::NetPlaySourceSound284(app,47,.5f,1.f);
 // Actual Particle141/quake.15 are independent presentation tails.
 return true;
}
bool DeathMine983Update41(Plant*p)
{
 if(!DeathMine983Alive41(p))return true;NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,DeathMine983Attribute41);
 if(!(p=ResolveNativeAttributePlant41(owner)))return true;auto*d=GetNativePlantData(p);
 if(d->sourcePotathisom41.isAready&&!d->sourceMineExploded41&&!(owner.board->mMainCounter&1)){
  bool touch=false;if(SeaMine41Contact(p,touch)&&touch){d->sourceMineExploded41=true;(void)DeathMine983Explode41(p);return true;}}
 if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 d->idleSeconds+=.01f*d->animationSpeed;float interval=0;if(!SeaMine41NearestInterval(p,interval))return true;
 d->sourcePotathisom41.flashInterval=interval;
 if(d->sourcePotathisom41.isAready){auto&s=d->sourcePotathisom41;s.flashTime+=.01f;
  if(s.flashTime>s.flashInterval){s.flashTime=0;(void)PlayNativeSourcePlantGraph41(owner,SourceDeathMine983Graph41::flashProfile,SourceAttackPhase41::ShooterShoot,DeathMine983Event41);}}
 const SourcePlantGraph41Profile*profiles[]={&SourceDeathMine983Graph41::mainProfile,&SourceDeathMine983Graph41::flashProfile};
 (void)AdvanceNativeSourcePlantGraphs41(owner,profiles,2,.01f,nullptr,DeathMine983Event41);return true;
}
}
void ResumeNativeSourceDeathMine983Rise41(Board*b,const SourceDelayedAction41&a)
{
 const auto*c=GetNativeContext(b);if(a.capturedReport!=983||!c||c->epoch!=a.epoch||c->lifetimeSerial!=a.lifetimeSerial)return;
 auto*p=b->mPlants.DataArrayTryToGet(a.ownerFullUid);auto*d=GetNativePlantData(p);
 if(!DeathMine983Alive41(p)||!d||d->instanceToken!=a.ownerToken||p->mNetId!=a.ownerNetId)return;d->sourcePotathisom41.isAready=true;p->mState=STATE_POTATO_ARMED;
}
bool CrashedNativeSourceDeathMine983_41(Plant*p)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=983||!FusionUsesSource41Plant(983)||!d->sourcePotathisom41.isAready)return false;if(!p->mDead&&!p->mNetGhost&&!p->mApp->NetIsClient())(void)DeathMine983Explode41(p);return true;}
void NativeSourceDeathMine983Removing41(Plant*p,int reason)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=983||!FusionUsesSource41Plant(983)||reason<0||reason==9||reason==10||reason==13||reason==255||p->mNetGhost||p->mApp->NetIsClient()||!d->sourcePotathisom41.isAready)return;(void)DeathMine983Killing41(p);}
bool GetNativeSourceDeathMine983Pose41(const Plant*p,SourceAttackTimelinePose41&out,bool flash)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=983||!FusionUsesSource41Plant(983))return false;
 const auto&profile=flash?SourceDeathMine983Graph41::flashProfile:SourceDeathMine983Graph41::mainProfile;
 const auto&t=flash?d->sourcePotathisom41.flash:d->sourceAttack41.timeline;const auto events=flash?d->sourcePotathisom41.flashEvents:d->batchShotCount;
 if(!SourcePlantGraph41TimelineValid(profile,t,events,false))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&state=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=state.nativeTrack;time=(float(loops)*state.duration+seconds)/d->animationSpeed;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
