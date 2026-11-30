namespace {
bool SeedEffectAttribute41(const NativePlant41Key&key){
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);World world(key.board);
 if(key.kind==238){d->sourceSeedEffectPhase41=1;d->shootSeconds=0;LawnNet::NetPlaySourceSound284(key.app,85,.5f,1);return true;}
 if(key.kind==241){
  SourceAttributeClock41 next;if(TryAssignSourceAttributeCountdown41(d->sourceAttribute41,1,next))d->sourceAttribute41=next;
  Plant*target=nullptr;while(key.board->IteratePlants(target)){const auto*td=GetNativePlantData(target);if(target->mDead||!td||td->kind!=1034||target->mPlantCol!=p->mPlantCol||target->mRow!=p->mRow)continue;
   if(GetNativeSeedForPlant(1443)==SEED_NONE||key.board->mPlants.mSize>=key.board->mPlants.mMaxSize)return true;
   const int col=p->mPlantCol,row=p->mRow;target->Die(2);if(!world.Same())return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;p->Die(2);if(!world.Same())return true;
   NativePlantData fresh;fresh.kind=1443;fresh.owner=LawnNet::NET_SHARED_OWNER;key.board->AddPlant(col,row,GetNativeSeedForPlant(1443),SEED_NONE,&fresh);return true;
  }return true;
 }
 // HypnoGarlic directly invokes virtual Garliced(false), not EatGarlic or MC.
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return true;std::vector<Ref> refs;Zombie*z=nullptr;
 while(key.board->IterateZombies(z)){
  const auto*n=GetNativeSourceZombieData(z);if(z->mDead||!n||n->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mRow!=p->mRow||!ContactMine41LandStatus(GetNativeFusionZombieStatus(z)))continue;
  bool hit=false;if(CircleHit(z,x,y,1,hit)&&hit)refs.push_back({key.board->mZombies.DataArrayGetID(z),z->mNetId});
 }
 for(auto ref:refs){if(!world.Same())return true;if((z=world.Resolve(ref)))BeginNativeSourceGarliced41(z,false);}
 if((p=ResolveNativeAttributePlant41(key))){d=GetNativePlantData(p);SourceAttributeClock41 next;if(TryAssignSourceAttributeCountdown41(d->sourceAttribute41,.5f,next))d->sourceAttribute41=next;}return true;
}
bool InitializeSeedEffect41(Plant*p){
 auto*d=GetNativePlantData(p);d->sourceAttribute41={true,d->kind==238?2.f:d->kind==241?1.f:.5f,-1,0,false,0};d->sourceSeedEffectPhase41=0;d->sourceAttributeCount41=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;p->mState=STATE_NOTREADY;return true;
}
bool UpdateSeedEffect41(Plant*p){
 auto*d=GetNativePlantData(p);
 if(d->kind==238&&d->sourceSeedEffectPhase41){
  d->shootSeconds+=.01f*d->animationSpeed;if(d->shootSeconds<1.f)return true;
  NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;World world(key.board);const int col=p->mPlantCol,row=p->mRow;
  std::vector<NativePlant41Key> recipients;Plant*q=nullptr;while(key.board->IteratePlants(q))if(!q->mDead&&std::abs(q->mPlantCol-col)<=1&&std::abs(q->mRow-row)<=1){NativePlant41Key r;if(TryBindNativePlant41(q,r))recipients.push_back(r);}
  for(auto ref:recipients){if(!world.Same())return true;if((q=ResolveNativeAttributePlant41(ref)))GrantNativeSourceIronCurtain41(q,6);}
  if((p=ResolveNativeAttributePlant41(key))){float x=0,y=0;if(GetNativeSourcePlantNodePoint(p,"",x,y))SpawnNativeSourceEffect269(key.board,11,x,y-float(.5*GetNativeFusionPixelsY(key.board)),p->mRenderOrder,true);p=ResolveNativeAttributePlant41(key);if(p)p->Die(0);}return true;
 }
 AdvanceNativeAttributeClock41(p,.01f,SeedEffectAttribute41);return true;
}
}
