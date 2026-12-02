// Included in namespace LawnFusion by FusionNativeDefender.cpp.
// IcePot.Update5416A0 -> Plant.Update -> Active -> Get1x1Plants.
namespace {
void UpdateNativeIcePot41(Plant* p)
{
 auto* data=GetNativePlantData(p);
 if(!data||data->kind!=1287||!FusionUsesSource41Plant(1287)||!Host(p))return;
 NativePlant41Key self;if(!TryBindNativePlant41(p,self))return;
 const int col=p->mPlantCol,row=p->mRow;
 std::vector<NativePlant41Key> receivers;Plant* other=nullptr;
 while(self.board->IteratePlants(other))
 {
  if(other->mDead||other->mPlantCol!=col||other->mRow!=row)continue;
  const auto* d=GetNativePlantData(other);
  if(!d||SourceIcePot41Replacement(d->kind)==0xffff)continue;
  NativePlant41Key ref;if(TryBindNativePlant41(other,ref))receivers.push_back(ref);
 }
 for(const auto& ref:receivers)
 {
  p=ResolveNativeAttributePlant41(self);other=ResolveNativeAttributePlant41(ref);
  if(!p)return;if(!other)continue;
  data=GetNativePlantData(p);
  if(!StepSourceIcePot41(data->sourcePotExtra41,.01f))continue;
  const uint16_t replacement=SourceIcePot41Replacement(ref.kind);
  if(GetNativeSeedForPlant(replacement)==SEED_NONE||
   !EnsureNativePlantVisuals(self.board,replacement))return;
  // Source1422's actual Attribute countdown is read after its Die callback in
  // managed code. Capture before native retirement; no stale pointer reads.
  const auto* oldData=GetNativePlantData(other);
  const float oldCountdown=oldData->sourceAttribute41.remaining;
  NativePlantData child;child.kind=replacement;child.owner=LawnNet::NET_SHARED_OWNER;
  other->Die(2);
  if(!ResolveNativeAttributePlant41(self))return;
  // Actual SetPlant(... target=null,puffV=0,isFreeSet=true,withEffect=true).
  // A replacement is a world factory, not a paid card or an automatic recipe.
  auto* made=self.board->AddPlant(col,row,GetNativeSeedForPlant(replacement),SEED_NONE,&child);
  if(!ResolveNativeAttributePlant41(self))return;
  if(ref.kind==1422&&made)
  {
   NativePlant41Key created;if(TryBindNativePlant41(made,created))
    if((made=ResolveNativeAttributePlant41(created)))
     if(auto* clock=EditNativeAttributeClock41(made))clock->remaining=(std::min)(oldCountdown,.5f);
  }
  return; // Managed Update disposes the enumerator after its first replacement.
 }
}
}

namespace {
std::vector<NativePlant41Key> BloverPotCell41(const NativePlant41Key& owner)
{
 std::vector<NativePlant41Key> result;auto*p=ResolveNativeAttributePlant41(owner);if(!p)return result;
 const int col=p->mPlantCol,row=p->mRow;Plant*q=nullptr;
 while(owner.board->IteratePlants(q))
  if(!q->mDead&&q->mIsOnBoard&&q->mPlantCol==col&&q->mRow==row){NativePlant41Key ref;if(TryBindNativePlant41(q,ref))result.push_back(ref);}
 return result;
}
void RunNativeBloverPot41(const NativePlant41Key& owner)
{
 bool consumed=false;
 // Actual Start first consumes only the first flyingPlant, with DieReason7.
 // Read mutable Source tags, never native layer or a kind/category shortcut.
 for(const auto& ref:BloverPotCell41(owner)){
  auto*q=ResolveNativeAttributePlant41(ref);uint32_t tags=0;
  if(!q||!TryGetNativeSourcePlantTags41(q,tags)||!(tags&Source41Generated::Tag41_flyingPlant))continue;
  q->Die(7);consumed=true;break;
 }
 if(!consumed||!ResolveNativeAttributePlant41(owner))return;
 // Managed Get1x1Plants is called again after Die callbacks. Newly created
 // real occupants are included; the removed full generation cannot receive.
 for(const auto& ref:BloverPotCell41(owner)){
  if(!ResolveNativeAttributePlant41(owner))return;auto*q=ResolveNativeAttributePlant41(ref);if(!q)continue;
  if(!ModifyTempNativeSourcePlantDamage41(q,55,.2f,30.f,false))continue;
  if(!ResolveNativeAttributePlant41(owner))return;q=ResolveNativeAttributePlant41(ref);if(!q)continue;
  // VTable slot27 is Recover(float,DamageType,particle,continuous), not ModifyDamage.
  // Literal300/type0/true/false is this existing shared base Recover contract.
  (void)RecoverNativeSourcePlant41(q,300);
 }
}
}
void UpdateNativeSourceBloverPots41(Board*b)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||b->mPaused||
    b->mApp->mGameScene!=SCENE_PLAYING||!NativeSourcePlantDamage41WorldSupported(b))return;
 std::vector<NativePlant41Key> owners;Plant*p=nullptr;
 while(b->IteratePlants(p)){
  const auto*d=GetNativePlantData(p);if(!d||d->kind!=1437||!FusionUsesSource41Plant(1437)||p->mDead||p->mNetGhost)continue;
  NativePlant41Key ref;if(TryBindNativePlant41(p,ref))owners.push_back(ref);
 }
 for(const auto& owner:owners){
  p=ResolveNativeAttributePlant41(owner);if(!p)continue;
  auto& ticks=GetNativePlantData(p)->sourcePotExtra41.bloverDelayTicks;
  if(ticks&&--ticks)continue;
  // Start runs once immediately, then awaits1000ms with cancellation on owner
  // destruction. Existing authoritative100Hz Board clock owns the continuation.
  ticks=100;RunNativeBloverPot41(owner);
 }
}

namespace {
void UpdateNativeHypnoPot41(Plant*p)
{
 auto*d=GetNativePlantData(p);if(!d||d->kind!=1380||!FusionUsesSource41Plant(1380)||!Host(p)||(p->mBoard->mMainCounter&1))return;
 if(p->mIsAsleep||p->mSquished||p->mOnBungeeState!=PlantOnBungeeState::NOT_ON_BUNGEE)return;
 auto& alternate=d->sourcePotExtra41.hypnoAlternate;
 if(!alternate){alternate=true;return;} // Source bool+278, every second active50Hz Fixed.
 NativePlant41Key self;if(!TryBindNativePlant41(p,self))return;
 // Entity.Awake45C520 assigns axis38=transform.Find("Shadow"); actual
 // HypnoPot has that named node. Root center is not an equivalent anchor.
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return;
 const int row=p->mRow;std::vector<std::pair<uint32_t,uint32_t>> victims;Zombie*z=nullptr;
 while(self.board->IterateZombies(z)){
  const auto*n=GetNativeSourceZombieData(z);
  if(!n||z->mDead||z->mRow!=row||n->beforeDying||n->health<=0||GetNativeFusionZombieStatus(z)==1||n->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8> polygon{};uint8_t count=0;bool active=false,touch=false;
  if(!QueryNativeMiasmaRootCollider41(z,polygon,count,active)||!active)continue;
  for(unsigned i=0;i<count;++i){polygon[i].x=float((polygon[i].x-x)/kFusionBasePixelsX);polygon[i].y=float((polygon[i].y-y)/GetNativeFusionPixelsY(self.board));}
  if(TryMiasmaCirclePolygon41(0,0,1,{polygon.data(),count},touch)&&touch)victims.push_back({self.board->mZombies.DataArrayGetID(z),n->instanceToken});
 }
 for(auto ref:victims){
  if(!ResolveNativeAttributePlant41(self))return;z=self.board->mZombies.DataArrayTryToGet(ref.first);auto*n=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!n||n->instanceToken!=ref.second||n->beforeDying||n->health<=0||GetNativeFusionZombieStatus(z)==1)continue;
  if(!CanRecoverNativeSourceZombie41(z,1.f))continue; // Explicit unknown callback boundary; no fake heal.
  if(!ModifyNativeSourceZombieArmor41(z,3,50.f,false,0))continue;
  if(!ResolveNativeAttributePlant41(self))return;z=self.board->mZombies.DataArrayTryToGet(ref.first);n=GetNativeSourceZombieData(z);
  if(z&&!z->mDead&&n&&n->instanceToken==ref.second)(void)RecoverNativeSourceZombie41(z,1.f);
 }
 if((p=ResolveNativeAttributePlant41(self)))GetNativePlantData(p)->sourcePotExtra41.hypnoAlternate=false;
}
}
