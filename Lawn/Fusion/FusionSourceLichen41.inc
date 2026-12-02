// Included in the existing Reactive41 private callback namespace.
Zombie* LichenTarget41(const NativePlant41Key& key,SourceLichen41Target target)
{
 if(!ResolveNativeAttributePlant41(key))return nullptr;
 Zombie*z=nullptr;while(key.board->mZombies.IterateNext(z))if(z->mNetId==target.id){
  const auto*d=GetNativeSourceZombieData(z);return !z->mDead&&d&&d->instanceToken==target.token?z:nullptr;}
 return nullptr;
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
 const bool charged=key.kind==1479&&GetNativePlantData(p)->sourceAttributeCount41>0;
 int raw=0;if(!GetNativeSourceAttackDamage41(p,raw)||charged&&raw>(std::numeric_limits<int>::max)()/2)return;
 if(charged)raw+=raw;
 for(const auto&target:targets)if(auto*z=LichenTarget41(key,target);z&&!z->mMindControlled&&Land(GetNativeFusionZombieStatus(z))){
  if(!CanApplyNativeSourceTypedDamage41(z,4,raw,key.kind,false))return;
  if(charged&&(!GetNativeColdPolicy(z).coldImplemented||!GetNativeColdPolicy(z).freezeImplemented))return;
 }
 for(const auto&target:targets){
  p=ResolveNativeAttributePlant41(key);if(!p)return;auto*z=LichenTarget41(key,target);
  if(!z||z->mMindControlled||!Land(GetNativeFusionZombieStatus(z)))continue;
  if(charged){
   (void)ApplyNativeColdSlowFor41(z,1500,1);if(!ResolveNativeAttributePlant41(key))return;
   z=LichenTarget41(key,target);if(!z)continue;(void)AddNativeColdLevel(z,10);if(!ResolveNativeAttributePlant41(key))return;
  }
  if((z=LichenTarget41(key,target)))(void)ApplyNativeSourceTypedDamage41(z,4,raw,key.kind,false);
 }
 p=ResolveNativeAttributePlant41(key);if(!p)return;
 LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if(charged)GetNativePlantData(p)->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(GetNativePlantData(p)->sourceAttributeCount41)-1u);
}
bool InitializeLichen41(Plant*p)
{
 auto*d=GetNativePlantData(p);d->sourceLichen41={};d->sourceLichen41.ready=true;
 d->sourceAttribute41={true,1.f,-1.f,0.f,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};
 d->batchMode=d->batchShotCount=d->batchRageTicks=d->batchBagCount=d->productionTicks=d->pendingProductionTicks=0;
 d->idleSeconds=0;d->shootSeconds=-1;p->mState=STATE_READY;
 p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;return true;
}
bool UpdateLichen41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!StepNativeSourceAttack41(p,.01f,1.f,false))return true;
 auto*d=GetNativePlantData(p);d->idleSeconds+=.01f*d->animationSpeed;
 if(!NativePlantDisabled363(p))(void)AdvanceNativeAttributeClock41(p,.01f,LichenAttribute41);
 p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
 auto&s=d->sourceLichen41;if(!s.shooting)return true;
 const float before=s.seconds;s.seconds=(std::min)(.5f,s.seconds+.01f*d->animationSpeed);
 const bool due=before<.083333336f&&s.seconds>=.083333336f;
 if(s.seconds>=.5f){s.shooting=false;s.seconds=0;}
 if(due)LichenShoot41(key);return true;
}
