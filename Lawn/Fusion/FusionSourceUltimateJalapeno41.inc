// UltimateJalapeno977: actual source energy/death observer and fatal recovery.
namespace {
struct UltimateJalaCall41 {
 World world;NativePlant41Key owner;int raw=0;float x=0,y=0;bool curtain=false;
 std::vector<NativePlant41Key> plants;
};
Plant* UltimateJalaAllocated41(const NativePlant41Key&key)
{
 NativePlant41Facts facts;return TryReadNativePlant41(key,facts)?key.board->mPlants.DataArrayTryToGet(key.fullUid):nullptr;
}
bool UltimateJalaPrepare41(Plant*p,UltimateJalaCall41&call,bool heal)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=977||!d->sourceDamage41.ready||d->sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly||
    !TryBindNativePlant41(p,call.owner)||!call.world.Same()||!NativeSourceDamage41WorldSupported(call.world.b)||!RootPoint(p,call.x,call.y))return false;
 call.raw=d->sourceAttack41.damage;call.curtain=HasNativeTravelAdvanced369(call.world.b,47);
 if(!CanApplyNativeSourceGlobalFreeze41(call.world.b,call.x,call.y,400))return false;
 for(int row=0;row<GetNativeFusionRowCount(call.world.b);++row)if(!CanApplyNativeSourceJala41(call.world.b,row,call.raw,977,nullptr,true))return false;
 if(heal){
  if(!CaptureNativeSourcePlantListOrder41(call.world.b,call.plants))return false;
  for(auto key:call.plants){auto*q=ResolveNativeAttributePlant41(key);const auto*other=GetNativePlantData(q);
   if(!q||!other||!other->sourceDamage41.ready||q->mPlantMaxHealth<=0)return false;
  }
 }
 return true;
}
void UltimateJalaFinish41(UltimateJalaCall41&call)
{
 // Source reads this.currentAttack for each row after prior callbacks.
 for(int row=0;row<GetNativeFusionRowCount(call.world.b);++row){
  if(!call.world.Same())return;auto*p=UltimateJalaAllocated41(call.owner);if(!p)return;
  call.raw=GetNativePlantData(p)->sourceAttack41.damage;
  (void)ApplyNativeSourceJala41(call.world.b,row,call.raw,977,nullptr,true);
 }
 if(!call.world.Same())return;
 if(auto*p=UltimateJalaAllocated41(call.owner))(void)RootPoint(p,call.x,call.y);
 (void)ApplyNativeSourceGlobalFreeze41(call.world.b,call.x,call.y,400);
}
bool InitializeUltimateJalapeno41(Plant*p)
{
 auto*d=GetNativePlantData(p);d->sourceAttributeCount41=1;d->batchShotCount=0;d->sourceAttribute41={};d->sourceFurnace41={};
 d->productionTicks=d->pendingProductionTicks=d->batchMode=d->batchBagCount=d->batchRageTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mShootingCounter=p->mLaunchCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;p->mState=STATE_NOTREADY;p->SetSleeping(false);p->mWakeUpCounter=0;
 std::vector<NativePlant41Key> listed;if(!CaptureNativeSourcePlantListOrder41(p->mBoard,listed))return false;
 int count=0;for(auto key:listed)if(key.kind==977)++count;
 if(count<=GetNativeFusionRowCount(p->mBoard)+2)return true;
 float x=0,y=0;if(!RootPoint(p,x,y)||!CanCreateNativeDroppedCard269(p->mBoard,977,0))return false;World world(p->mBoard);
 (void)CreateNativeDroppedCard269(p->mBoard,977,0,x,y-.5f*float(GetNativeFusionPixelsY(p->mBoard)),true);
 if(world.Same())p->Die(8);return true; // Actual cap refund, without OnDeath effects.
}
void UltimateJalapenoDeath41(Plant*p)
{
 UltimateJalaCall41 call{World(p->mBoard)};
 if(UltimateJalaPrepare41(p,call,false))UltimateJalaFinish41(call);
}
}
void NativeSourceUltimateJalapenoZombieDeath41(Zombie*z)
{
 const auto*source=GetNativeSourceZombieData(z);
 if(!z||!source||!z->mApp||z->mApp->mBoard!=z->mBoard||z->mApp->NetIsClient()||z->mNetGhost)return;
 World world(z->mBoard);const auto targetUid=world.b->mZombies.DataArrayGetID(z);const auto targetToken=source->instanceToken;const int kind=source->kind;const bool advanced=HasNativeTravelAdvanced369(world.b,46);
 const int cap=advanced?10:3;
 // Raw TEST bl,al/JE: the ISIL Compare rendering here is incorrect.
 const bool leaderBonus=advanced&&NativeSourceIsLeaderZombie41(kind)&&kind!=243;
 std::vector<NativePlant41Key> owners;if(!CaptureNativeSourcePlantListOrder41(world.b,owners,false))return;
 for(auto key:owners){
  if(!world.Same())return;
  if(key.kind==1413&&FusionUsesSource41Plant(1413)){
   auto*p=ResolveNativeAttributePlant41(key);if(!p)continue;
   auto*q=world.b->mZombies.DataArrayTryToGet(targetUid);const auto*now=GetNativeSourceZombieData(q);
   if(q&&now&&now->instanceToken==targetToken)NativeSourceJalaPumpkinDeath41(p,q);continue;
  }
  if((key.kind!=977&&key.kind!=990)||z->mMindControlled)continue;
  if(!world.Same())return;auto*p=ResolveNativeAttributePlant41(key);auto*d=GetNativePlantData(p);
  if(!p||!d||d->sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly)continue;
  if(leaderBonus)d->sourceAttributeCount41=(std::min)(cap,d->sourceAttributeCount41+1);
  // count+270 is a per-plant integer, not a Board kill counter or clock.
  if(++d->batchShotCount>=500){d->batchShotCount-=500;d->sourceAttributeCount41=(std::min)(cap,d->sourceAttributeCount41+1);}
 }
}
bool TryNativeSourceUltimateJalapenoRescue41(Plant*victim)
{
 if(!victim||victim->mDead||victim->mPlantHealth>0||victim->mNetGhost||!victim->mApp||victim->mApp->NetIsClient()||victim->mApp->mBoard!=victim->mBoard)return false;
 NativePlant41Key target;if(!TryBindNativePlant41(victim,target))return false;World world(target.board);
 std::vector<NativePlant41Key> owners;if(!CaptureNativeSourcePlantListOrder41(world.b,owners))return false;
 for(auto key:owners)if(key.kind==977){
  auto*p=ResolveNativeAttributePlant41(key);const auto*d=GetNativePlantData(p);if(!p||!d||d->sourceAttributeCount41<=0)continue;
  UltimateJalaCall41 call{World(world.b)};if(!UltimateJalaPrepare41(p,call,true))return false;
  // Real Plant.PlantUpdate first sets the dying recipient to1, then invokes
  // virtual RecoverAll. It never rewrites every explicit Plant.Die(reason0).
  victim=ResolveNativeAttributePlant41(target);if(!victim)return true;victim->mPlantHealth=1;NativePlantHealthChanged(victim);
  for(auto recipient:call.plants){
   if(!world.Same())return true;auto*q=ResolveNativeAttributePlant41(recipient);if(!q)continue;
   q->mPlantHealth=(std::max)(q->mPlantHealth,1);(void)RecoverNativeSourcePlant41(q,q->mPlantMaxHealth/2);
   if(!world.Same())return true;q=ResolveNativeAttributePlant41(recipient);if(q&&call.curtain)(void)GrantNativeSourceIronCurtain41(q,1.f);
  }
  if(!world.Same())return true;p=UltimateJalaAllocated41(call.owner);if(!p)return true;
  auto*state=GetNativePlantData(p);state->sourceAttributeCount41=SourcePlantDamage41Subtract(state->sourceAttributeCount41,1);
  UltimateJalaFinish41(call);return true;
 }
 return false;
}
