// UltimateJalaPuff990: actual protected Plant links and shield transform.
namespace {
Plant* JalaPuffRef41(Board*b,FusionWorld269Reference ref,bool retired=false)
{
 if(!b||!ref.id||!ref.token)return nullptr;Plant*p=nullptr;
 while(b->mPlants.IterateNext(p))if(p->mNetId==ref.id){
  const auto*d=GetNativePlantData(p);return d&&d->instanceToken==ref.token&&FusionUsesSource41Plant(d->kind)&&(retired||!p->mDead)?p:nullptr;
 }
 return nullptr;
}
Plant* JalaPuffAllocated41(const NativePlant41Key& key)
{NativePlant41Facts facts;return TryReadNativePlant41(key,facts)?key.board->mPlants.DataArrayTryToGet(key.fullUid):nullptr;}
bool JalaPuffUpdateShield41(Plant*p)
{
 auto*d=GetNativePlantData(p);if(!d)return false;auto*target=JalaPuffRef41(p->mBoard,d->sourceTargetPlant41);
 float x=0,y=0;if(!RootPoint(target?target:p,x,y))return false;
 d->sourceJalaPuffShield41={x,y-(target?.4f:.2f)*float(GetNativeFusionPixelsY(p->mBoard)),uint8_t(target?target->mRow:p->mRow),target!=nullptr};return true;
}
bool JalaPuffAttribute41(const NativePlant41Key& key)
{
 auto*p=ResolveNativeAttributePlant41(key);const auto*d=GetNativePlantData(p);if(!p||!d)return false;World world(key.board);
 const auto shield=d->sourceJalaPuffShield41;const int raw=d->sourceAttack41.damage/6,heal=raw/10;std::vector<Ref> hits;
 Zombie*z=nullptr;while(key.board->IterateZombies(z)){
  const auto*source=GetNativeSourceZombieData(z);
  if(z->mDead||!source||source->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mRow!=shield.row||!ContactMine41LandStatus(GetNativeFusionZombieStatus(z)))continue;
  bool hit=false;if(!CircleHit(z,shield.x,shield.y,shield.bound?1.f:.7f,hit))return false;if(!hit)continue;
  if(!CanApplyNativeSourceTypedDamage41(z,3,raw,990,true))return false;
  hits.push_back({key.board->mZombies.DataArrayGetID(z),z->mNetId});
 }
 if(!hits.empty())for(uint16_t sound:{0,1,2})if(!LawnNet::NetSourceSound284Ready(key.app,sound))return false;
 bool attacked=false;
 for(auto ref:hits){
  if(!world.Same())return true;z=world.Resolve(ref);if(!z)continue;
  (void)ApplyNativeSourceTypedDamage41(z,3,raw,990,true);if(!world.Same())return true;
  p=JalaPuffAllocated41(key);if(!p)return true;d=GetNativePlantData(p);
  // Source reloads its targetPlant after each typed damage callback.
  if(auto*target=JalaPuffRef41(key.board,d->sourceTargetPlant41))(void)RecoverNativeSourcePlant41(target,heal);
  attacked=true;
 }
 if(!world.Same())return true;
 if(attacked)LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 p=JalaPuffAllocated41(key);if(!p)return true;d=GetNativePlantData(p);d->sourceAttribute41.remaining=.5f;return true;
}
bool InitializeJalaPuff41(Plant*p)
{
 auto*d=GetNativePlantData(p);d->sourceAttributeCount41=0;d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=0;
 d->sourceAttribute41={true,.5f,-1.f,0,false,0};d->sourceFurnace41={};d->productionTicks=d->pendingProductionTicks=0;
 d->sourceTargetPlant41={};d->idleSeconds=0;d->shootSeconds=-1;
 p->mShootingCounter=p->mLaunchCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;p->mState=STATE_NOTREADY;p->SetSleeping(false);p->mWakeUpCounter=0;
 if(!JalaPuffUpdateShield41(p))return false;
 std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(p->mBoard,plants))return false;
 int count=0;for(auto key:plants)if(key.kind==990)++count;if(count<=GetNativeFusionRowCount(p->mBoard)+2)return true;
 float x=0,y=0;if(!RootPoint(p,x,y)||!CanCreateNativeDroppedCard269(p->mBoard,990,0))return false;World world(p->mBoard);
 (void)CreateNativeDroppedCard269(p->mBoard,990,0,x,y-.5f*float(GetNativeFusionPixelsY(p->mBoard)),true);
 if(world.Same())p->Die(8);return true;
}
bool UpdateJalaPuff41(Plant*p)
{
 auto*d=GetNativePlantData(p);
 // Source OnMove awaits one PlayerLoop yield. Its continuation is independent
 // of the Animator, while the ordinary OnFixedUpdate is an active50Hz call.
 if(d->batchMode){d->batchMode=0;(void)JalaPuffUpdateShield41(p);}
 if(NativePlantDisabled363(p))return true;
 if(!(p->mBoard->mMainCounter&1))(void)JalaPuffUpdateShield41(p);
 (void)AdvanceNativeAttributeClock41(p,.01f,JalaPuffAttribute41);return true;
}
void JalaPuffFireFreeze41(const NativePlant41Key& owner,const NativePlant41Key& target)
{
 World world(owner.board);auto*p=JalaPuffAllocated41(owner);auto*q=JalaPuffAllocated41(target);if(!p||!q)return;
 const int raw=GetNativePlantData(p)->sourceAttack41.damage,row=q->mRow;
 (void)ApplyNativeSourceJala41(world.b,row,raw,990,nullptr,true);if(!world.Same())return;
 q=JalaPuffAllocated41(target);float x=0,y=0;if(q&&RootPoint(q,x,y))(void)ApplyNativeSourceGlobalFreeze41(world.b,x,y,400);
}
void JalaPuffDeath41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;JalaPuffFireFreeze41(key,key);
}
}
bool IsNativeSourceJalaPuff41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==990&&FusionUsesSource41Plant(990);}
bool CanSelectNativeSourceJalaPuff41(const Plant*p)
{return p&&!p->mDead&&p->mIsOnBoard&&IsNativeSourceJalaPuff41(p);}
bool CommitNativeSourceJalaPuffTarget41(Plant*p,int x,int y)
{
 if(!CanSelectNativeSourceJalaPuff41(p)||p->mNetGhost||p->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(p->mBoard))return false;
 auto*b=p->mBoard;const int col=b->PixelToGridX(x,y),row=b->PixelToGridY(x,y);if(!b->IsValidGridCell(col,row))return false;
 std::vector<NativePlant41Key> candidates;if(!CaptureNativeSourcePlantGridCellOrder41(b,col,row,candidates))return false;
 for(auto key:candidates){
  auto*target=ResolveNativeAttributePlant41(key);const auto*other=GetNativePlantData(target);if(!target||!other)continue;
  uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(target,tags))return false;
  if((tags&((1u<<0)|(1u<<14)|(1u<<4)))||SourcePot41SerializedIsLily(other->kind)||other->kind==990||JalaPuffRef41(b,other->sourceJalapuff41))continue;
  if(!other->sourceDamage41.ready)return false;
  auto*d=GetNativePlantData(p);const FusionWorld269Reference next{target->mNetId,other->instanceToken};
  if(auto*previous=JalaPuffRef41(b,d->sourceTargetPlant41))GetNativePlantData(previous)->sourceJalapuff41={};
  d->sourceTargetPlant41=next;GetNativePlantData(target)->sourceJalapuff41={p->mNetId,d->instanceToken};
  return JalaPuffUpdateShield41(p);
 }
 return true; // Actual valid target click with no eligible recipient leaves links unchanged.
}
bool TryNativeSourceJalaPuffRescue41(Plant*victim)
{
 if(!victim||victim->mDead||victim->mPlantHealth>0||victim->mNetGhost||!victim->mApp||victim->mApp->NetIsClient()||victim->mApp->mBoard!=victim->mBoard)return false;
 const auto*state=GetNativePlantData(victim);if(!state||!FusionUsesSource41Plant(state->kind))return false;
 World world(victim->mBoard);auto*p=JalaPuffRef41(world.b,state->sourceJalapuff41);if(!IsNativeSourceJalaPuff41(p))return false;
 auto*d=GetNativePlantData(p);
 if(d->sourceAttributeCount41==0){
  // Actual PlantUpdate4D0370 calls DontSet before clearing this backlink,
  // then falls through to the separate ordinary977 protector search.
  d->sourceTargetPlant41={};(void)JalaPuffUpdateShield41(p);GetNativePlantData(victim)->sourceJalapuff41={};return false;
 }
 float freezeX=0,freezeY=0;if(!RootPoint(victim,freezeX,freezeY))return false;
 NativePlant41Key owner,target;if(!TryBindNativePlant41(p,owner)||!TryBindNativePlant41(victim,target)||victim->mPlantMaxHealth<=0||
    !CanApplyNativeSourceJala41(world.b,victim->mRow,d->sourceAttack41.damage,990,nullptr,true)||!CanApplyNativeSourceGlobalFreeze41(world.b,freezeX,freezeY,400))return false;
 const bool curtain=HasNativeTravelAdvanced369(world.b,47);
 victim->mPlantHealth=1;NativePlantHealthChanged(victim);
 if(!world.Same())return true;victim=JalaPuffAllocated41(target);if(!victim)return true;
 victim->mPlantHealth=(std::max)(victim->mPlantHealth,1);(void)RecoverNativeSourcePlant41(victim,victim->mPlantMaxHealth);
 if(!world.Same())return true;victim=JalaPuffAllocated41(target);if(victim&&curtain)(void)GrantNativeSourceIronCurtain41(victim,1.f);
 if(!world.Same())return true;p=JalaPuffAllocated41(owner);if(!p)return true;
 GetNativePlantData(p)->sourceAttributeCount41=SourcePlantDamage41Subtract(GetNativePlantData(p)->sourceAttributeCount41,1);
 JalaPuffFireFreeze41(owner,target);return true;
}
void CaptureNativeSourceJalaPuffReferences41(const Plant*p,NativePlantData&captured)
{
 if(!p||!FusionUsesSource41Plant(captured.kind))return;
 const auto project=[&](FusionWorld269Reference& ref){auto*q=JalaPuffRef41(p->mBoard,ref);
  // Snapshot DTO only: CaptureNativeFrame omits allocated off-board actors.
  // Keep the host Unity reference until its real source writer changes it.
  if(!q||!q->mIsOnBoard)ref={};
 };
 project(captured.sourceTargetPlant41);project(captured.sourceJalapuff41);project(captured.sourceFollowPlant41);
}
