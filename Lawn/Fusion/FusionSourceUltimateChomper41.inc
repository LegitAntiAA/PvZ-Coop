// Source UltimateChomper596490/596850 and own Garlic override531F20.
namespace {
struct UltimateChomperOwner41 {
 NativePlant41Key key;uint16_t net=0;bool bound=false;
 explicit UltimateChomperOwner41(Plant*p):net(p?p->mNetId:0),bound(TryBindNativePlant41(p,key)){}
 bool Same()const{const auto*c=bound&&key.app&&key.app->mBoard==key.board?GetNativeContext(key.board):nullptr;return c&&!c->adventureTeardown&&c->epoch==key.epoch&&c->lifetimeSerial==key.lifetimeSerial;}
 Plant*Get()const{if(!Same())return nullptr;auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);return p&&d&&!p->mDead&&p->mNetId==net&&d->kind==key.kind&&d->instanceToken==key.instanceToken?p:nullptr;}
};
struct UltimateChomperVictim41 {uint32_t uid,token;uint16_t net;};
Zombie*UltimateChomperResolve41(const UltimateChomperOwner41&o,const UltimateChomperVictim41&r)
{if(!o.Same())return nullptr;auto*z=o.key.board->mZombies.DataArrayTryToGet(r.uid);const auto*d=GetNativeSourceZombieData(z);return z&&d&&!z->mDead&&d->instanceToken==r.token&&z->mNetId==r.net?z:nullptr;}
bool UltimateChomperTouches41(Plant*p,Zombie*z)
{auto*c=GetNativeContext(p->mBoard);float x=0,y=0;std::array<MiasmaPoint41,8>a;uint8_t n=0;bool active=false,touch=false;
 if(!c||!c->zombieVisuals||!GetNativeSourcePlantNodePoint(p,"",x,y)||!c->zombieVisuals->MiasmaRootCollider41(z,a,n,active,true)||!active)return false;
 const float py=float(GetNativeFusionPixelsY(p->mBoard));return FusionShulkBoxPolygon41(x,y-2*py,x+2*kFusionBasePixelsX,y,{a.data(),n},touch)&&touch;}
void UltimateChomperBite41(Plant*p,Zombie*z)
{
 UltimateChomperOwner41 o(p);const auto*zd=GetNativeSourceZombieData(z);int raw=0;if(!o.bound||!z||!zd||!GetNativeSourceAttackDamage41(p,raw))return;
 const UltimateChomperVictim41 victim={o.key.board->mZombies.DataArrayGetID(z),zd->instanceToken,z->mNetId};
 auto*d=GetNativePlantData(p);auto*c=EditNativeAttributeClock41(p);if(!c)return;
 if(c->remaining==0){
  if(const auto*fact=FindSourceRandomNpc41Fact(zd->kind);fact&&(fact->flags&4)){if(!ApplyNativeSourceTypedDamage41(z,14,1000000,-1,false))return;}
  else if(!RetireNativeSourceZombie313(z,2))return;
  if(!(p=o.Get()))return;d=GetNativePlantData(p);c=EditNativeAttributeClock41(p);
  if(!c||!TryAssignSourceAttributeCountdown41(*c,40,*c))return;
  if(d->sourceAttributeCount41<485)++d->sourceAttributeCount41;
  (void)RecoverNativeSourcePlant41(p,float(std::bit_cast<int32_t>(uint32_t(p->mPlantMaxHealth)*4u)));
  if(!(p=o.Get()))return;d=GetNativePlantData(p);d->sourceUltimateChomper41.undead=true;d->sourceUltimateChomper41.undeadTimer=d->sourceUltimateChomper41.undeadCD=0;
  if(d->sourceStarUp41&&d->kind==903)d->sourceAttack41.timeline.shoot2Queued=true;
 }else{
  // TotalFirstHealth715480 includes the source body's and first armour's maxima.
  const int64_t total=int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth;
  const float percent=(float(d->sourceAttributeCount41)*.2f+3.f)*float(total)*.01f;
  if(!ApplyNativeSourceTypedDamage41(z,1,raw,d->kind,false))return;
  if(!(p=o.Get()))return;(void)RecoverNativeSourcePlant41(p,float(raw));
  if(!(p=o.Get()))return;if((z=UltimateChomperResolve41(o,victim)))(void)ApplyNativeSourceTypedDamage41(z,1,PlantDamageSourceInt32(percent),-1,false);
 }
 if(o.Same())LawnNet::NetPlaySourceSound284(o.key.app,49,.5f,1.f);
}
void UltimateChomperBiteEvent41(Plant*p)
{
 UltimateChomperOwner41 o(p);auto*target=p->mBoard->ZombieTryToGet(p->mTargetZombieID);const auto*td=GetNativeSourceZombieData(target);
 std::vector<UltimateChomperVictim41> victims;
 // Initial target is consumed even if it has moved out of the scan rectangle.
 if(target&&td&&!target->mDead&&!target->mMindControlled)UltimateChomperBite41(p,target);
 if(!(p=o.Get()))return;
 Zombie*z=nullptr;while(p->mBoard->IterateZombies(z)){const auto*d=GetNativeSourceZombieData(z);
  if(z==target||!d||z->mDead||z->mRow!=p->mRow||!SourceChomper41CanAcquire(GetNativeFusionZombieStatus(z),z->mMindControlled,d->beforeDying)||!UltimateChomperTouches41(p,z))continue;
  victims.push_back({p->mBoard->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId});}
 for(const auto&r:victims){if(!(p=o.Get()))return;if((z=UltimateChomperResolve41(o,r)))UltimateChomperBite41(p,z);}
 if((p=o.Get()))p->mTargetZombieID=ZOMBIEID_NULL;if(o.Same())LawnNet::NetPlaySourceSound284(o.key.app,49,.5f,1.f);
}
Projectile*UltimateChomperEmit41(Plant*p,float x,float y,uint16_t kind,uint8_t way,int raw,float vx=6,float vy=0,float angle=0)
{
 if(raw<0||!EnsureNativeProjectileVisuals(p->mBoard,kind)||p->mBoard->mProjectiles.mSize>=p->mBoard->mProjectiles.mMaxSize)return nullptr;
 NativeProjectileData shot;shot.kind=kind;shot.damage=raw;shot.sourceNormalSpeed41=vx;
 const int report=kind==89?-1:GetNativePlantData(p)->kind;
 if(!PrepareNativeProjectileSource41(shot,report,way)||(kind==3&&!MarkNativeSourceCapturedAttack41(shot,p)))return nullptr;
 const auto motion=way==8?MOTION_LOBBED:way==5?MOTION_STAR:MOTION_STRAIGHT;
 if(!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,motion))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=motion;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=0;q->mRotation=angle;q->mRotationSpeed=0;
 q->mVelX=(way==5?std::cos(angle):1.f)*vx*float(kFusionBasePixelsX*.01);q->mVelY=(way==5?-std::sin(angle)*vx:vy)*float(GetNativeFusionPixelsY(p->mBoard)*.01);
 q->mShadowY=y+.7f*float(GetNativeFusionPixelsY(p->mBoard));q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}
 if(kind==3&&way!=8)GetNativeContext(p->mBoard)->sourceFlatShootingFloat41[p->mBoard->mProjectiles.DataArrayGetID(q)]=.3f;return q;
}
bool UltimateChomperWave41(const UltimateChomperOwner41&o,SourceDelayedAction41 action)
{
 auto*p=o.Get();if(!p)return true;const bool super=action.ordinal!=0;
 for(int i=0;i<5;++i){if(!(p=o.Get()))return true;const float spread=super?.3f:.1f;
  const float dx=RandRangeFloat(-spread,spread),dy=RandRangeFloat(-spread,spread);int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;
  raw=std::bit_cast<int32_t>(uint32_t(raw)*3u)/10;
  auto*q=UltimateChomperEmit41(p,action.capturedX+dx*float(kFusionBasePixelsX),action.capturedY-dy*float(GetNativeFusionPixelsY(o.key.board)),3,super?8:5,raw);if(!q)return false;
  // The actual factory precedes these Random.Range calls.
  float angle=0,vx=6,vy=0;if(super){vx=RandRangeFloat(6,10);vy=RandRangeFloat(.2f,.5f)*vx;}
  else {angle=RandRangeFloat(-30,30)*.017453292f;vx=RandRangeFloat(12,14);}
  if(!super)GetNativeProjectileData(q)->sourceNormalSpeed41=vx;q->mRotation=angle;q->mVelX=(super?1.f:std::cos(angle))*vx*float(kFusionBasePixelsX*.01);q->mVelY=(super?vy:-std::sin(angle)*vx)*float(GetNativeFusionPixelsY(o.key.board)*.01);
 }
 if(action.index>=4||!o.Get())return true;++action.index;action.initialNativeTick=o.key.board->mMainCounter;action.remaining=o.key.board->mMainCounter&1?.01f:.02f;
 if(!SourceDelayedAction41Valid(action))return false;GetNativeContext(o.key.board)->sourceDelayedActions41.push_back(action);return true;
}
void UltimateChomperShoot41(Plant*p,bool super)
{
 UltimateChomperOwner41 o(p);const auto*d=GetNativePlantData(p);float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return;
 if(d->kind==921){(void)UltimateChomperEmit41(p,x,y,89,0,300);}
 else if(super||d->sourceStarUp41){
  SourceDelayedAction41 action;action.kind=SourceDelayedAction41Kind::UltimateChomper903Wave41;action.ownerFullUid=o.key.fullUid;action.ownerToken=o.key.instanceToken;action.ownerNetId=o.net;
  action.epoch=o.key.epoch;action.lifetimeSerial=o.key.lifetimeSerial;action.capturedReport=d->kind;action.capturedX=x;action.capturedY=y;action.ordinal=super?1:0;(void)UltimateChomperWave41(o,action);
 }else {int raw=0;if(GetNativeSourceAttackDamage41(p,raw))(void)UltimateChomperEmit41(p,x,y,3,0,std::bit_cast<int32_t>(uint32_t(raw)*3u)/10);}
 if(o.Same())LawnNet::NetPlaySourceSound284(o.key.app,uint16_t(3+Sexy::Rand(2)),.5f,1.f);
}
bool UltimateChomperEvent41(Plant*p,FusionSourceGraph313Event event,int32_t)
{if(event==FusionSourceGraph313Event::PlantChompBite41){UltimateChomperBiteEvent41(p);return true;}
 if(event==FusionSourceGraph313Event::PlantAnimShoot41){UltimateChomperShoot41(p,false);return true;}
 if(event==FusionSourceGraph313Event::PlantAnimSuperShoot41){UltimateChomperShoot41(p,true);return true;}return false;}
}
bool IsNativeSourceUltimateChomper41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&SourceUltimateChomper41Kind(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool InitializeNativeSourceUltimateChomper41(Plant*p)
{
 if(!IsNativeSourceUltimateChomper41(p)||!Host(p)||!NativeShulk41WorldSupported(p->mBoard))return false;auto*d=GetNativePlantData(p);
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y)||!EnsureNativeProjectileVisuals(p->mBoard,d->kind==921?89:3)||(d->kind==921&&!NativePoison41WorldSupported(p->mBoard)))return false;
 for(uint16_t sound:{3,4,40,49})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
 const float origin=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f); // Actual Awake372, then455A00 transient348; no interval0 draw.
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;d=GetNativePlantData(p);d->animationSpeed=origin;d->sourceUltimateChomper41={};
 d->batchMode=d->batchBagCount=d->batchRageTicks=d->batchShotCount=d->damageStage=0;d->shootSeconds=-1;d->idleSeconds=0;d->productionTicks=d->pendingProductionTicks=0;
 d->sourceAttributeCount41=0;d->sourceAttribute41={};d->sourceAttribute41.ready=true;auto&t=d->sourceAttack41.timeline;t={};t.ready=true;t.phase=SourceAttackPhase41::ShooterEmpty;
 const auto*stats=FusionFindPlant(d->kind);p->mPlantHealth=p->mPlantMaxHealth=stats->maxHealth;p->mTargetZombieID=ZOMBIEID_NULL;p->mState=STATE_READY;
 p->mLaunchCounter=p->mStateCountdown=p->mShootingCounter=p->mDoSpecialCountdown=0;return true;
}
void NativeSourceUltimateChomper41HealthChanged(Plant*p)
{
 if(!IsNativeSourceUltimateChomper41(p))return;auto*d=GetNativePlantData(p);p->mPlantHealth=(std::min)(p->mPlantHealth,1000000000);
 const int cap=std::bit_cast<int32_t>(uint32_t(p->mPlantMaxHealth)*4u);p->mPlantHealth=(std::min)(p->mPlantHealth,cap);
 const int two=std::bit_cast<int32_t>(uint32_t(p->mPlantMaxHealth)*2u)/3;
 if(p->mPlantHealth>two)d->damageStage=0;else if(p->mPlantHealth<p->mPlantMaxHealth/3)d->damageStage=2;
}
void NativeSourceUltimateChomper41AfterDamage(Plant*p)
{
 if(!IsNativeSourceUltimateChomper41(p))return;auto&s=GetNativePlantData(p)->sourceUltimateChomper41;
 if(p->mPlantHealth<=0&&s.undead){p->mPlantHealth=1;if(s.undeadTimer==0){s.undeadTimer=5;s.undeadCD=10;}NativePlantHealthChanged(p);}
}
float NativeSourceUltimateChomper41Recovery(const Plant*p,float amount)
{return IsNativeSourceUltimateChomper41(p)&&!GetNativePlantData(p)->sourceUltimateChomper41.eatRecover?amount/100.f:amount;}
bool UpdateNativeSourceUltimateChomper41(Plant*p)
{
 if(!IsNativeSourceUltimateChomper41(p))return false;if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 UltimateChomperOwner41 o(p);if(AdvanceNativeAttributeClock41(p,.01f,[](const NativePlant41Key&){return true;})!=NativeAttributeStep41Result::Advanced)return true;
 if(!(p=o.Get()))return true;auto*d=GetNativePlantData(p);auto&s=d->sourceUltimateChomper41;
 if(s.undeadCD>0){s.undeadCD-=.01f;if(s.undeadCD<=0){s.undeadCD=s.undeadTimer=0;s.undead=true;}}
 if(s.undeadTimer>0){s.undeadTimer-=.01f;if(s.undeadTimer<=0){s.undeadTimer=0;s.undead=false;}}
 s.decayTimer-=.01f;if(s.decayTimer<0){s.decayTimer=1;if(p->mPlantHealth>p->mPlantMaxHealth)p->mPlantHealth=(std::max)(p->mPlantMaxHealth,SourcePlantDamage41Subtract(p->mPlantHealth,PlantDamageSourceInt32(float(p->mPlantMaxHealth)*.1f)));NativeSourceUltimateChomper41HealthChanged(p);}
 if(NativePlantDisabled363(p)||p->mSquished||p->mIsAsleep)return true;
 // Source Chomper.FixedUpdate searches only outside its attacking status22.
 if(!(p->mBoard->mMainCounter&1)&&d->batchMode!=22){if(auto*z=StrongSourceTarget41(p)){p->mTargetZombieID=p->mBoard->ZombieGetID(z);d->batchMode=22;d->sourceAttack41.timeline.shootQueued=true;}}
 d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(o.key,*FindSourceUltimateChomper41Profile(d->kind),.01f,d->kind==903,UltimateChomperEvent41);
 if((p=o.Get())){d=GetNativePlantData(p);if(d->sourceAttack41.timeline.phase==SourceAttackPhase41::ShooterEmpty)d->batchMode=0;}return true;
}
bool GetNativeSourceUltimateChomper41Pose(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!IsNativeSourceUltimateChomper41(p))return false;const auto*d=GetNativePlantData(p);const auto&profile=*FindSourceUltimateChomper41Profile(d->kind);const auto&t=d->sourceAttack41.timeline;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,d->kind==903))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&clock){const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=clip.nativeTrack;clock=float((double(loops)*clip.duration+seconds)/d->animationSpeed);};out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
void ResumeNativeSourceUltimateChomper41(Board*b,const SourceDelayedAction41&a)
{
 if(!b||a.kind!=SourceDelayedAction41Kind::UltimateChomper903Wave41||!SourceDelayedAction41Valid(a))return;auto*p=b->mPlants.DataArrayTryToGet(a.ownerFullUid);const auto*d=GetNativePlantData(p);const auto*c=GetNativeContext(b);
 if(!p||!d||p->mDead||d->kind!=903||d->instanceToken!=a.ownerToken||p->mNetId!=a.ownerNetId||!c||c->epoch!=a.epoch||c->lifetimeSerial!=a.lifetimeSerial)return;
 UltimateChomperOwner41 o(p);(void)UltimateChomperWave41(o,a);
}
