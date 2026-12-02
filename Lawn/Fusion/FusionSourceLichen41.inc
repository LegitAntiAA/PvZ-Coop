// Included in the existing Reactive41 private callback namespace.
Zombie* LichenTarget41(const NativePlant41Key& key,SourceLichen41Target target,bool allocatedDead=false)
{
 if(!ResolveNativeAttributePlant41(key))return nullptr;
 Zombie*z=nullptr;while(key.board->mZombies.IterateNext(z))if(z->mNetId==target.id){
  const auto*d=GetNativeSourceZombieData(z);return (allocatedDead||!z->mDead)&&d&&d->instanceToken==target.token?z:nullptr;}
 return nullptr;
}
int LichenSignalSunCount41(Plant*p)
{
 Plant*other=nullptr;while(p->mBoard->IteratePlants(other))if(const auto*d=GetNativePlantData(other);!other->mDead&&d&&d->kind==1467&&
   std::abs(other->mPlantCol-p->mPlantCol)<=1&&std::abs(other->mRow-p->mRow)<=1)return 8;
 return 4;
}
bool LichenSignalBreakdown41(const NativePlant41Key&key,SourceLichen41Target target)
{
 auto*p=ResolveNativeAttributePlant41(key);auto*z=LichenTarget41(key,target,true);
 if(!p||!z)return true;const auto*d=GetNativeSourceZombieData(z);
 const unsigned signal=key.kind==1477?1:0;
 // Actual current interface receivers: Green96, Red95. Other signal
 // machine types remain unadmitted until their own native behavior exists.
 if(d->kind!=(signal?95:96))return true;
 if(!SetNativeSourceBreakdown41(z))return false;
 p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*c=GetNativeContext(key.board);if(!c)return false;
 if(c->sourceSignalRewardTicks41[signal]==key.board->mMainCounter)return true;
 c->sourceSignalRewardTicks41[signal]=key.board->mMainCounter;
 if(auto*bank=key.board->mSeedBank){
  // Source FirstOrDefault(CardUI.kind42). Native co-op gives the same real
  // cooldown benefit to the first matching card of each independent owner.
  std::array<bool,256> owners{};
  for(int i=0;i<bank->mNumPackets;++i){auto&packet=bank->mSeedPackets[i];const auto*card=GetNativePacketData(&packet);
   if(!card||card->kind!=(signal?43:42)||owners[card->owner])continue;owners[card->owner]=true;
   if(packet.mRefreshing)packet.mRefreshCounter=(std::max)(packet.mRefreshCounter,int(float(packet.mRefreshTime)*.95f));
  }
 }
 const int col=p->mPlantCol,row=p->mRow;
 for(int i=0;;++i){
  p=ResolveNativeAttributePlant41(key);if(!p)return true;if(i>=LichenSignalSunCount41(p))return true;
  if(key.board->mCoins.mSize>=key.board->mCoins.mMaxSize)return false;
  const float x=float(key.board->GetCellCenterX(col,row)),y=float(key.board->GridToPixelY(col,row)+50);
  auto*coin=key.board->AddCoin(x-20,y-20,COIN_SUN,COIN_MOTION_FROM_PLANT,SEED_NONE,25);
  if(!ResolveNativeAttributePlant41(key))return true;if(!coin||!AttachNativeCoinValue(key.board,coin,25))return false;
  NativeSourceProducerSunBorn41(coin);
 }
}
bool LichenDamage41(Plant*p,float multiplier,int&raw)
{
 if(!GetNativeSourceAttackDamage41(p,raw))return false;
 const float result=float(raw)*multiplier;
 if(!std::isfinite(result)||result<0||double(result)>double((std::numeric_limits<int>::max)()))return false;
 raw=int(result);return true; // Lawnf.Multiply(long,float) B16920 truncates the float product.
}
bool LichenAttribute41(const NativePlant41Key& key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;
 auto*c=EditNativeAttributeClock41(p);if(!c)return false;
 c->remaining=1.f; // Actual direct +1F0 assignment, not the property setter.
 auto*context=GetNativeContext(key.board);float x=0,y=0;
 if(!context||!RootPoint(p,x,y))return false;
 y-=.7f*float(GetNativeFusionPixelsY(key.board));
 std::vector<SourceLichen41Target> targets;Zombie*z=nullptr;
 while(key.board->IterateZombies(z)){
  const auto*d=GetNativeSourceZombieData(z);if(z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8> polygon{};uint8_t count=0;bool enabled=false,hit=false;
  if(!context->zombieVisuals||!context->zombieVisuals->MiasmaRootCollider41(z,polygon,count,enabled,true))return false;
  if(!enabled)continue;
  for(unsigned i=0;i<count;++i){polygon[i].x=(polygon[i].x-x)/float(kFusionBasePixelsX);polygon[i].y=(polygon[i].y-y)/float(GetNativeFusionPixelsY(key.board));}
  if(!TryMiasmaCirclePolygon41(0,0,2.f,{polygon.data(),count},hit))return false;
  if(hit&&std::abs(z->mRow-p->mRow)<=1&&Land(GetNativeFusionZombieStatus(z))){
   if(targets.size()>=1024)return false;targets.push_back({z->mNetId,d->instanceToken});}
 }
 p=ResolveNativeAttributePlant41(key);if(!p)return true;auto&s=GetNativePlantData(p)->sourceLichen41;s.targets=std::move(targets);
 if(!s.targets.empty()){s.shooting=true;s.seconds=0;}
 // SummonWeapon clones are a separate cosmetic presentation. Actual target
 // selection and the later virtual AnimShoot use this same canonical list.
 return true;
}
void LichenShoot41(const NativePlant41Key& key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return;
 const auto targets=GetNativePlantData(p)->sourceLichen41.targets;
 const bool firstStrike=SourceLichen41BladeKind(key.kind)&&!GetNativePlantData(p)->sourceLichen41.bladeDrawn;
 const float firstMultiplier=key.kind==1476?7.5f:2.5f;
 const unsigned signal=key.kind==1477?1:0;
 int raw=0;const float initialMultiplier=firstStrike?firstMultiplier:key.kind==1479&&GetNativePlantData(p)->sourceAttributeCount41>0?2.f:1.f;
 if(!LichenDamage41(p,initialMultiplier,raw))return;
 for(const auto&target:targets)if(auto*z=LichenTarget41(key,target);z&&!z->mMindControlled&&Land(GetNativeFusionZombieStatus(z))){
  if(!CanApplyNativeSourceTypedDamage41(z,4,raw,key.kind,false))return;
  if(key.kind==1479&&GetNativePlantData(p)->sourceAttributeCount41>0&&(!GetNativeColdPolicy(z).coldImplemented||!GetNativeColdPolicy(z).freezeImplemented))return;
  if(firstStrike&&key.kind==1477&&!CanApplyNativeSourceLaunch41(z))return;
  if(firstStrike&&GetNativeSourceZombieData(z)->kind==(signal?95:96)&&GetNativeContext(key.board)->sourceSignalRewardTicks41[signal]!=key.board->mMainCounter&&
     key.board->mCoins.mMaxSize-key.board->mCoins.mSize<LichenSignalSunCount41(p))return;
 }
 for(const auto&target:targets){
  p=ResolveNativeAttributePlant41(key);if(!p)return;auto*z=LichenTarget41(key,target);
  if(!z||z->mMindControlled||!Land(GetNativeFusionZombieStatus(z)))continue;
  const bool charged=key.kind==1479&&GetNativePlantData(p)->sourceAttributeCount41>0;
  if(charged){
   (void)ApplyNativeColdSlowFor41(z,1500,1);if(!ResolveNativeAttributePlant41(key))return;
   z=LichenTarget41(key,target);if(!z)continue;(void)AddNativeColdLevel(z,10);if(!ResolveNativeAttributePlant41(key))return;
  }
  p=ResolveNativeAttributePlant41(key);if(!p)return;
  if((z=LichenTarget41(key,target))&&LichenDamage41(p,firstStrike?firstMultiplier:charged?2.f:1.f,raw)){
   if(!ApplyNativeSourceTypedDamage41(z,4,raw,key.kind,false))return;
   if(firstStrike&&!LichenSignalBreakdown41(key,target))return;
   if(firstStrike&&key.kind==1477&&(z=LichenTarget41(key,target,true)))
    if(!ApplyNativeSourceLaunch41(z))return;
  }
 }
 p=ResolveNativeAttributePlant41(key);if(!p)return;
 auto*d=GetNativePlantData(p);
 if(firstStrike){d->sourceLichen41.drawYieldPending=true;d->sourceLichen41.drawYieldStarted=key.board->mMainCounter;}
 else LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if(key.kind==1479&&d->sourceAttributeCount41>0)d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)-1u);
}
bool InitializeLichen41(Plant*p)
{
 auto*d=GetNativePlantData(p);d->sourceLichen41={};d->sourceLichen41.ready=true;
 d->sourceAttribute41={true,1.f,-1.f,0.f,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};
 d->batchMode=d->batchShotCount=d->batchRageTicks=d->batchBagCount=d->productionTicks=d->pendingProductionTicks=0;
 d->idleSeconds=0;d->shootSeconds=-1;p->mState=STATE_READY;
 p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;
 if(SourceLichen41BladeKind(d->kind)){NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!LichenAttribute41(key))return false;
  if((p=ResolveNativeAttributePlant41(key)))GetNativePlantData(p)->sourceAttribute41.remaining=1.5f;}
 return true;
}
bool UpdateLichen41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!StepNativeSourceAttack41(p,.01f,1.f,false))return true;
 auto&draw=GetNativePlantData(p)->sourceLichen41;
 if(draw.drawYieldPending&&draw.drawYieldStarted!=key.board->mMainCounter){
  draw.bladeDrawn=true;draw.drawYieldPending=false;draw.drawYieldStarted=-1;
  LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 }
 auto*d=GetNativePlantData(p);d->idleSeconds+=.01f*d->animationSpeed;
 if(!NativePlantDisabled363(p))(void)AdvanceNativeAttributeClock41(p,.01f,LichenAttribute41);
 p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
 auto&s=d->sourceLichen41;if(!s.shooting)return true;
 const float before=s.seconds;s.seconds=(std::min)(.5f,s.seconds+.01f*d->animationSpeed);
 const bool due=before<.083333336f&&s.seconds>=.083333336f;
 if(s.seconds>=.5f){s.shooting=false;s.seconds=0;}
 if(due)LichenShoot41(key);return true;
}
