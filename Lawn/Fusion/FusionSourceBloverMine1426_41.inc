namespace {
bool BloverMine1426NoAttribute41(const NativePlant41Key&){return true;}
bool InitializeBloverMine1426_41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*d=GetNativePlantData(p);
 (void)RandRangeFloat(.9f,1.1f); // Factory current348. This Plant has no attack/production interval.
 d->sourceAttribute41={true,0,-1,0,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};
 d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=0;d->batchShotCount=d->productionTicks=d->pendingProductionTicks=0;
 p->mState=STATE_READY;p->mStateCountdown=p->mDoSpecialCountdown=p->mLaunchCounter=p->mShootingCounter=0;p->SetSleeping(false);p->mWakeUpCounter=0;
 auto&listeners=GetNativeContext(key.board)->sourcePlantDeathSubscribers41;
 for(const auto&ref:listeners)if(ref.uid==key.fullUid&&ref.token==key.instanceToken)return true;
 listeners.push_back({key.fullUid,key.instanceToken,1426,p->mNetId});return true;
}
bool UpdateBloverMine1426_41(Plant*p)
{
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,BloverMine1426NoAttribute41);
 if(!(p=ResolveNativeAttributePlant41(owner))||NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 auto*d=GetNativePlantData(p);d->idleSeconds=std::fmod(d->idleSeconds+.01f*d->animationSpeed,2.f);return true;
}
bool SourcePotatoMineArmedForDeath19_41(const Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||!FusionUsesSource41Plant(d->kind)||!SourceContactMine41FuturePotato(d->kind))return false;
 if(d->kind==1007)return d->sourcePeaMine1007_41.isAready;
 if(d->kind==1364)return d->sourcePotathisom41.isAready;
 return p->mState==STATE_POTATO_ARMED;
}
}
void RemoveNativeSourceBloverMine1426_41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1426||!FusionUsesSource41Plant(1426)||!p->mBoard)return;
 auto*c=GetNativeContext(p->mBoard);if(!c)return;const auto uid=p->mBoard->mPlants.DataArrayGetID(p),token=d->instanceToken;
 std::erase_if(c->sourcePlantDeathSubscribers41,[&](const auto&ref){return ref.uid==uid&&ref.token==token;});
}
void DispatchNativeSourcePlantDeath19_41(Plant*sender)
{
 if(!sender||!sender->mDead||sender->mNetGhost||!sender->mApp||sender->mApp->NetIsClient()||!SourcePotatoMineArmedForDeath19_41(sender)||!NativeSourceDamage41WorldSupported(sender->mBoard))return;
 NativePlant41Key original;if(!TryBindNativePlant41(sender,original))return;World world(original.board);
 const int col=sender->mPlantCol,row=sender->mRow;const auto listeners=GetNativeContext(original.board)->sourcePlantDeathSubscribers41;
 for(const auto&ref:listeners){
  if(!world.Same())return;auto*p=original.board->mPlants.DataArrayTryToGet(ref.uid);auto*d=GetNativePlantData(p);
  if(!p||p->mDead||!d||d->kind!=ref.kind||d->kind!=1426||!FusionUsesSource41Plant(1426)||d->instanceToken!=ref.token||p->mNetId!=ref.netId||p->mPlantCol!=col||p->mRow!=row||d->sourceAttribute41.remaining!=0)continue;
  NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))continue;Plant*made=nullptr;
  const auto result=TryCreateNativeSourceSetPlant41(original.board,col,row,original.kind,made);
  if(!world.Same())return;if(result==NativeSourceExistingPlacement41Result::Unavailable)continue;
  if(!(p=ResolveNativeAttributePlant41(owner)))continue;d=GetNativePlantData(p);SourceAttributeClock41 next;
  // Source resets10 even for a proven factory null; Unavailable is distinct.
  if(TryAssignSourceAttributeCountdown41(d->sourceAttribute41,10,next))d->sourceAttribute41=next;
 }
}
