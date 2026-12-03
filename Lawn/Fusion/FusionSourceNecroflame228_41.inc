namespace {
constexpr uint16_t kNecroflame228Pool41[]={100,101,102,104,103,106,111,126,109,120,117,116,115,130,131};
bool Necroflame228Summon41(Plant*p) {
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=228||!FusionUsesSource41Plant(228))return false;
 auto*b=p->mBoard;World world(b);const auto kind=kNecroflame228Pool41[Sexy::Rand(int(std::size(kNecroflame228Pool41)))];
 float x=0,y=0;if(!RootPoint(p,x,y))return false;
 NativeSourceZombieSpawnRequest request;request.kind=kind;request.row=p->mRow;request.positioned=true;request.shadowX=x;
 if(!SpawnNativeSourceZombie(b,request))return false;if(!world.Same())return true;
 float sx=0,sy=0;if(GetNativeSourcePlantNodePoint(p,"Shoot",sx,sy))SpawnNativeNpc41Effect(b,11,sx,sy,p->mRenderOrder,true);
 if(world.Same())if(auto*current=GetNativePlantData(p)){SourceAttributeClock41 next;if(TryAssignSourceAttributeCountdown41(current->sourceAttribute41,15,next))current->sourceAttribute41=next;}
 return true;
}
bool Necroflame228Attribute41(const NativePlant41Key&key) {auto*p=ResolveNativeAttributePlant41(key);return !p||Necroflame228Summon41(p);}
bool Necroflame228NoMarker41(Plant*,FusionSourceGraph313Event,int32_t){return true;}
bool InitializeNecroflame228_41(Plant*p) {
 auto*d=GetNativePlantData(p);d->sourceAttribute41={true,10.f,-1.f,0.f,false,0};d->sourceAttributeCount41=0;
 d->batchMode=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterShoot;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;p->mState=STATE_NOTREADY;
 LawnNet::NetPlaySourceSound284(p->mApp,48,.5f,1.f);return true;
}
bool UpdateNecroflame228_41(Plant*p) {
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 AdvanceNativeAttributeClock41(p,.01f,Necroflame228Attribute41);if(!(p=ResolveNativeAttributePlant41(key)))return true;
 if(!NativePlantDisabled363(p))AdvanceNativeSourcePlantGraph41(key,SourceNecroflame228Profile41(),.01f,false,Necroflame228NoMarker41);
 if(!(p=ResolveNativeAttributePlant41(key))||(key.board->mMainCounter&1))return true;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return true;
 struct BulletRef {uint32_t uid;uint16_t id;};std::vector<BulletRef> hits;Projectile*q=nullptr;
 NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts))return true;
 const auto*context=GetNativeContext(key.board);if(!context||!context->visuals)return true;
 while(key.board->IterateProjectiles(q)){
  const auto*pd=GetNativeProjectileData(q);if(q->mDead||!pd||int(pd->isZombieBullet)!=facts.team)continue;
  bool hit=false;if(context->visuals->SourceProjectileCircle41(q,x,y,.7f,hit)&&hit)hits.push_back({key.board->mProjectiles.DataArrayGetID(q),q->mNetId});
 }
 World world(key.board);
 for(auto ref:hits){if(!world.Same()||!(p=ResolveNativeAttributePlant41(key)))return true;q=key.board->mProjectiles.DataArrayTryToGet(ref.uid);if(!q||q->mDead||q->mNetId!=ref.id)continue;
  const auto*pd=GetNativeProjectileData(q);if(!pd||!TryReadNativePlant41(key,facts)||int(pd->isZombieBullet)!=facts.team)continue;
  LawnNet::NetPlaySourceSound284(key.app,uint16_t(59+Sexy::Rand(2)),.5f,1.f);
  const int raw=p->mPlantMaxHealth/10;
  // Actual Event14 invocation precedes the own TakeDamage override, including
  // after HP crosses zero. The override updates text; it does not call Die.
  NativeSourcePlantHealthEvent41(p,raw,false,false);if(!world.Same()||!(p=ResolveNativeAttributePlant41(key)))return true;
  ApplyNativeSourcePlantDamage(p,raw,0);if(!world.Same())return true;
  if((p=ResolveNativeAttributePlant41(key)))p->mEatenFlashCountdown=20; // FlashOnce +204=.2, separate from FlashCountDown +208.
  q=key.board->mProjectiles.DataArrayTryToGet(ref.uid);if(!q||q->mDead||q->mNetId!=ref.id)continue;
  SpawnNativeNpc41Effect(key.board,33,q->mPosX+20,q->mPosY+q->mPosZ+20,q->mRenderOrder,true);
  if(!world.Same())return true;q=key.board->mProjectiles.DataArrayTryToGet(ref.uid);if(q&&!q->mDead&&q->mNetId==ref.id)q->Die();
 }
 return true;
}
void Necroflame228Death41(Plant*p) {
 World world(p->mBoard);const auto*d=GetNativePlantData(p);if(!d)return;const bool fertilized=d->batchMode==25;
 if(!fertilized)Necroflame228Summon41(p);if(!world.Same()||p->mPlantHealth>0)return;
 // Ordinary source world has Board.disableRewards=false; other worlds remain gated.
 float x=0,y=0;if(RootPoint(p,x,y))CreateNativeSourceFertilize41(world.b,x,y-.5f*float(GetNativeFusionPixelsY(world.b)),true);
}
}
