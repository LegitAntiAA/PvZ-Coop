// UltimateIceShroom2_995: real DamageInfo listener, direct typed damage.
namespace {
struct UltimateIce2Victim41 {uint32_t uid=0,token=0;uint16_t id=0;};
Zombie* UltimateIce2VictimGet41(const World& world,UltimateIce2Victim41 ref,bool retired=false)
{
 if(!world.Same())return nullptr;auto*z=world.b->mZombies.DataArrayTryToGet(ref.uid);const auto*d=GetNativeSourceZombieData(z);
 return z&&(retired||!z->mDead)&&z->mNetId==ref.id&&d&&d->instanceToken==ref.token?z:nullptr;
}
Plant* UltimateIce2Allocated41(const NativePlant41Key& key)
{
 NativePlant41Facts facts;return TryReadNativePlant41(key,facts)?key.board->mPlants.DataArrayTryToGet(key.fullUid):nullptr;
}
bool UltimateIce2Attribute41(const NativePlant41Key& key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return false;
 std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(key.board,plants))return false;
 float sum=0;int count=0;
 for(auto other:plants){auto*q=ResolveNativeAttributePlant41(other);const auto*d=GetNativePlantData(q);if(!q||!d)continue;
  if(other.kind==992)sum+=float(d->sourceAttributeCount41);if(other.kind==995)++count;
 }
 // Source uses the actual listed denominator, not a capped almanac count.
 if(!count)return false;
 float value=sum/float(count);if(HasNativeTravelAdvanced369(key.board,38))value+=100.f;value*=.01f;
 p=ResolveNativeAttributePlant41(key);return p&&SetNativeSourceUltimateIce2Modifier52_41(p,value);
}
bool InitializeUltimateIce2_41(Plant*p)
{
 auto*d=GetNativePlantData(p);d->sourceAttribute41={true,0,-1.f,0,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};
 d->productionTicks=d->pendingProductionTicks=d->batchMode=d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;
 d->idleSeconds=0;d->shootSeconds=-1;p->mShootingCounter=p->mLaunchCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;
 p->mState=STATE_NOTREADY;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool UpdateUltimateIce2_41(Plant*p)
{(void)AdvanceNativeAttributeClock41(p,.01f,UltimateIce2Attribute41);return true;}
void UltimateIce2React41(const NativePlant41Key& key,UltimateIce2Victim41 target)
{
 auto*p=ResolveNativeAttributePlant41(key);auto*d=GetNativePlantData(p);
 if(!p||!d||d->sourceAttribute41.remaining!=0.f)return;
 World world(key.board);auto*z=UltimateIce2VictimGet41(world,target,true);float x=0,y=0;
 if(!z||!GetNativeSourceZombie269NodePoint(z,"",x,y))return;
 y-=.7f*float(GetNativeFusionPixelsY(key.board));const int order=p->mRenderOrder;std::vector<UltimateIce2Victim41> hits;
 Zombie*q=nullptr;while(key.board->IterateZombies(q)){
  const auto*source=GetNativeSourceZombieData(q);
  if(q->mDead||!source||source->collisionLayer41!=MiasmaSourceLayer41::Zombie||!ContactMine41LandStatus(GetNativeFusionZombieStatus(q)))continue;
  bool hit=false;if(!CircleHit(q,x,y,1.5f,hit))return;if(!hit)continue;
  if(!CanApplyNativeSourceTypedDamage41(q,5,d->sourceAttack41.damage,995,false))return;
  hits.push_back({key.board->mZombies.DataArrayGetID(q),source->instanceToken,q->mNetId});
 }
 if(!LawnNet::NetSourceSound284Ready(key.app,70))return;
 (void)SpawnNativeSourceEffect269(key.board,28,x,y,order,true);
 LawnNet::NetPlaySourceSound284(key.app,70,.5f,1.f);
 // FromTo builds/fades a LineRenderer only; no projectile/controller alias.
 for(auto ref:hits){
  if(!world.Same())return;p=UltimateIce2Allocated41(key);if(!p)return;
  const int raw=GetNativePlantData(p)->sourceAttack41.damage;
  if((q=UltimateIce2VictimGet41(world,ref)))(void)ApplyNativeSourceTypedDamage41(q,5,raw,995,false);
 }
 if(!world.Same())return;p=UltimateIce2Allocated41(key);if(!p)return;
 // Raw source59E06F writes this field AFTER the entire loop. report995
 // exclusion, rather than a made-up early cooldown, prevents the usual chain.
 GetNativePlantData(p)->sourceAttribute41.remaining=HasNativeTravelAdvanced369(key.board,39)?.05f:.1f;
}
}
void NativeSourceUltimateIce2Damage41(Zombie*z,int report,int64_t resolvedDamage)
{
 const auto*source=GetNativeSourceZombieData(z);
 if(!z||!source||z->mNetGhost||
    !z->mApp||z->mApp->mBoard!=z->mBoard||z->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(z->mBoard))return;
 World world(z->mBoard);UltimateIce2Victim41 target{world.b->mZombies.DataArrayGetID(z),source->instanceToken,z->mNetId};
 // EventManager subscription survives RemoveFromList/disable. Its actual
 // destruction callback removes the same allocation from this birth order.
 std::vector<NativePlant41Key> listeners;if(!CaptureNativeSourcePlantListOrder41(world.b,listeners,false))return;
 for(auto key:listeners){
  if(!world.Same())return;
  auto*current=UltimateIce2VictimGet41(world,target,true);if(!current)return;
  if(key.kind==997){if(auto*p=ResolveNativeAttributePlant41(key))NativeSourceHugeNut997ZombieDamage41(p,current,report);continue;}
  if(current->mMindControlled)continue;
  if(key.kind==995&&FusionUsesSource41Plant(995)&&report!=995&&SourceZombieDamageEvent41IceReport(report))UltimateIce2React41(key,target);
  else if(key.kind==1435&&FusionUsesSource41Plant(1435))if(auto*p=ResolveNativeAttributePlant41(key))
   if(auto*q=UltimateIce2VictimGet41(world,target,true))NativeSourceThreePumpkinDamage41(p,q,report,resolvedDamage);
 }
}
