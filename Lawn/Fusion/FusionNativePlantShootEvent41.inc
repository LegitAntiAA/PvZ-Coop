// Included in LawnFusion by the existing authoritative shooter module.
namespace {
struct PlantShootEventWorld41
{
 LawnApp* app;Board* board;uint64_t serial;uint32_t epoch;
 explicit PlantShootEventWorld41(Board*b):app(b->mApp),board(b),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch){}
 NativeContext* Context()const
 {if(!app||app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial)return nullptr;
  auto*c=GetNativeContext(board);return c&&c->epoch==epoch&&!c->adventureTeardown?c:nullptr;}
 Plant* Allocated(const SourcePlantShootSubscription41& ref)const
 {if(!Context())return nullptr;auto*p=board->mPlants.DataArrayTryToGet(ref.uid);const auto*d=GetNativePlantData(p);
  return p&&p->mApp==app&&p->mBoard==board&&p->mNetId==ref.netId&&d&&d->kind==ref.kind&&d->instanceToken==ref.token?p:nullptr;}
};
bool PlantShootWorld41(Board*b)
{return b&&b->mApp&&b->mApp->mBoard==b&&!b->mApp->NetIsClient()&&GetNativeContext(b)&&
 GetNativeContextLifetimeSerial41(b)&&!GetNativeContext(b)->adventureTeardown&&NativeSourcePlantDamage41WorldSupported(b);}
SourcePlantShootSubscription41 PlantShootRef41(Plant*p)
{const auto*d=GetNativePlantData(p);return {p->mBoard->mPlants.DataArrayGetID(p),d->instanceToken,d->kind,p->mNetId};}
bool FumePotEvent41(Plant* emitter)
{
 const auto*d=GetNativePlantData(emitter);if(!d||!SourcePot41FumeKind(d->kind))return true;
 const auto kind=d->kind;std::vector<NativePlant41Key> recipients;Plant*q=nullptr;
 while(emitter->mBoard->IteratePlants(q)){
  const auto*other=GetNativePlantData(q);if(!other||other->kind!=kind||q->mDead||!q->mIsOnBoard)continue;
  NativePlant41Key ref;if(!TryBindNativePlant41(q,ref))return false;recipients.push_back(ref);
 }
 // Source GiveBuff captures all same-kind recipients now, then subtracts the
 // same +.1 key61 contribution after a Board-cancelled10s wait, even if the Pot dies.
 for(const auto& ref:recipients){auto*p=ResolveNativeAttributePlant41(ref);if(p&&!ModifyTempNativeSourcePlantDamage41(p,61,.1f,10.f,true))return false;}
 return true;
}
bool PlantShootListener41(Plant* listener,Plant* emitter)
{
 const auto*shot=GetNativePlantData(emitter);auto*d=GetNativePlantData(listener);
 if(d&&d->kind==986)return OnNativeSourcePortalSniperShootEvent986_41(listener,emitter);
 if(!shot||!d||listener->mPlantCol!=emitter->mPlantCol||listener->mRow!=emitter->mRow)return true;
 if(d->kind==1493)return FumePotEvent41(emitter);
 if(d->kind==1404&&SourcePot41PeaWhitelist(shot->kind)){
  const PlantShootEventWorld41 world(emitter->mBoard);const auto source=PlantShootRef41(emitter);
  d->sourceAttributeCount41=std::bit_cast<int32_t>(std::bit_cast<uint32_t>(d->sourceAttributeCount41)+1u);
  if(d->sourceAttributeCount41!=30)return true;d->sourceAttributeCount41=0;
  for(int i=0;i<5;++i){
   emitter=world.Allocated(source);if(!emitter)return true;Projectile* bullet=nullptr;
   if(!ShootNativeSourcePotBonus41(emitter,true,bullet))return false;
   if(!bullet||bullet->mDead)continue;
   // Actual serialized constants: lower=-.3, upperX=.5, upperY=.3.
   const float dx=RandRangeFloat(-.3f,.5f),dy=RandRangeFloat(-.3f,.3f);
   bullet->mPosX+=dx*float(kFusionBasePixelsX);bullet->mPosY-=dy*float(GetNativeFusionPixelsY(bullet->mBoard));
   bullet->mX=int(bullet->mPosX);bullet->mY=int(bullet->mPosY+bullet->mPosZ);
  }
  return true;
 }
 if(d->kind==1442&&SourcePot41PeaWhitelist(shot->kind)){
  const PlantShootEventWorld41 world(emitter->mBoard);const auto source=PlantShootRef41(emitter);
  d->sourceAttributeCount41=std::bit_cast<int32_t>(std::bit_cast<uint32_t>(d->sourceAttributeCount41)+1u);
  if(d->sourceAttributeCount41<6)return true;d->sourceAttributeCount41=0;
  for(int direction:{-1,1}){
   emitter=world.Allocated(source);if(!emitter)return true;Projectile* bullet=nullptr;
   if(!ShootNativeSourcePotBonus41(emitter,false,bullet))return false;
   if(bullet&&!bullet->mDead&&!SetNativeSourceThreePotReturned41(bullet,direction))return false;
  }
  return true;
 }
 if((d->kind==1405||d->kind==1473)&&SourcePot41SniperKind(shot->kind)){
  // Actual unchecked I32 increment and ==6, then PublicShoot1's real virtual73.
  d->sourceAttributeCount41=std::bit_cast<int32_t>(std::bit_cast<uint32_t>(d->sourceAttributeCount41)+1u);
  if(d->sourceAttributeCount41==6){d->sourceAttributeCount41=0;return NativeSourceSniper41PublicShoot1(emitter);}
 }
 return true;
}
}
bool GiveNativeSourceFumePotBuff41(Plant*p){return p&&PlantShootWorld41(p->mBoard)&&FumePotEvent41(p);}
bool OnNativeSourcePortalSniperShootEvent986_41(Plant*listener,Plant*emitter){
 const auto*shot=GetNativePlantData(emitter);auto*d=GetNativePlantData(listener);
 if(!d||d->kind!=986||!FusionUsesSource41Plant(986)||!shot||shot->kind==986||!SourcePot41SniperKind(shot->kind))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(listener,key)||listener->mDead)return true;
 d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)+1u);
 if(d->sourceAttributeCount41==8){d->sourceAttributeCount41=0;d->batchMode=25;if(d->shootSeconds<0)(void)BeginNativeShooterShot(listener,*FindSourceSniper41Timing(986));}return true;
}

bool RegisterNativeSourcePlantShootListener41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||!SourcePot41EventListenerKind(d->kind)||!FusionUsesSource41Plant(d->kind))return false;
 if(!PlantShootWorld41(p->mBoard)||p->mDead||p->mNetGhost)return false;
 const auto ref=PlantShootRef41(p);if(!ref.uid||ref.uid!=ref.token||p->mBoard->mPlants.DataArrayTryToGet(ref.uid)!=p)return false;
 auto& listeners=GetNativeContext(p->mBoard)->sourcePlantShootSubscribers41;
 for(const auto& existing:listeners)if(existing.uid==ref.uid&&existing.token==ref.token)return true;
 listeners.push_back(ref);return true;
}
void RemoveNativeSourcePlantShootListener41(Plant*p,int reason)
{
 const auto*d=GetNativePlantData(p);if(!d||!SourcePot41EventListenerKind(d->kind)||!FusionUsesSource41Plant(d->kind)||!PlantShootWorld41(p->mBoard))return;
 const auto ref=PlantShootRef41(p);auto& listeners=GetNativeContext(p->mBoard)->sourcePlantShootSubscribers41;
 if(ref.kind==1442)RemoveNativeSourceThreePot41(p);
 std::erase_if(listeners,[&](const auto& entry){return entry.uid==ref.uid&&entry.token==ref.token;});
 if(reason==7&&(ref.kind==1405||ref.kind==1473)){
  float x=0,y=0;const uint16_t kind=ref.kind==1405?1473:1405;
  if(CanCreateNativeDroppedCard269(p->mBoard,kind,0)&&GetNativeSourcePlantNodePoint(p,"",x,y))
   (void)CreateNativeDroppedCard269(p->mBoard,kind,0,x,y,true);
 }
}
bool NativeSourcePlantShootEvent5Bindings41(Board*b)
{
 if(!PlantShootWorld41(b))return false;Plant*p=nullptr;
 while(b->IteratePlants(p)){
  const auto*d=GetNativePlantData(p);if(p->mDead||!d)continue;
  // Ordinary SnowGatlingPuff908 and UltimateSnowGatlingPuff987 have no
  // Event5 subscription. RogueShooting.SnowGatlingPuff is a separate,
  // mode-scoped component outside this accepted source world profile.
  if((d->kind==986&&!FusionUsesSource41Plant(986))||(d->kind==1150&&!FusionUsesSource41Plant(1150)))return false;
  if((d->kind==1056||d->kind==1178||d->kind==1059)&&!FusionUsesSource41Plant(d->kind))return false;
  if(!SourcePot41EventListenerKind(d->kind))continue;if(!FusionUsesSource41Plant(d->kind))return false;
  const auto ref=PlantShootRef41(p);bool subscribed=false;
  for(const auto& entry:GetNativeContext(b)->sourcePlantShootSubscribers41)
   if(entry.uid==ref.uid&&entry.token==ref.token){subscribed=true;break;}
  if(!subscribed)return false;
  if(d->kind==1404||d->kind==1442){
   Plant*q=nullptr;while(b->IteratePlants(q)){
    const auto*other=GetNativePlantData(q);if(!other||q->mDead||q->mPlantCol!=p->mPlantCol||q->mRow!=p->mRow||!SourcePot41PeaWhitelist(other->kind))continue;
    if(!CanShootNativeSourcePotBonus41(q))return false;
   }
  }
  if(d->kind==1405||d->kind==1473){
   Plant*q=nullptr;while(b->IteratePlants(q)){
    const auto*other=GetNativePlantData(q);if(!other||q->mDead||q->mPlantCol!=p->mPlantCol||q->mRow!=p->mRow||!SourcePot41SniperKind(other->kind))continue;
    if(!FusionUsesSource41Plant(other->kind)||!other->sourceSniper41.ready)return false;
   }
  }
 }
 return true;
}
bool DispatchNativeSourcePlantOnShoot41(Plant*p,bool thrower)
{
 if(!p||!Attack41Current(p,true)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 auto*d=GetNativePlantData(p);if(d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound&&
    !InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
 Attack41Key owner(p);d=owner.Resolve();if(!d)return false;auto next=d->sourceAttack41.parent;bool talent=false,travel=false;
 if(SourceShooterParent41NeedsTalentQuery(next,thrower)){
  if(!Source1425Talent43_41(p,talent))return false;if(!talent&&!Source1425Travel2004_41(p,travel))return false;
 }
 SourceShooterParent41Plan plan;if(!TrySourceShooterParent41(next,thrower,talent,travel,true,plan))return false;
 d=owner.Resolve();if(!d)return true;d->sourceAttack41.parent=next;
 return !plan.event5||DispatchNativeSourcePlantShootEvent5_41(p);
}
bool DispatchNativeSourcePlantShootEvent5_41(Plant*p)
{
 if(!p||!GetNativePlantData(p)||p->mNetGhost||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 const PlantShootEventWorld41 world(p->mBoard);const auto emitter=PlantShootRef41(p);
 // Multicast delegate invocation snapshots registration order. Reentrant
 // AnimShoot gets its own snapshot; unregistering cannot invalidate this vector.
 const auto listeners=world.Context()->sourcePlantShootSubscribers41;
 for(const auto& ref:listeners){
  auto*e=world.Allocated(emitter);if(!e)return true;auto*q=world.Allocated(ref);if(!q)continue;
  if(!PlantShootListener41(q,e))return false;
 }
 return true;
}
bool QueryNativeSourceSniperLilyCollider41(const Plant*p,bool& enabled)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1473||!FusionUsesSource41Plant(1473)||!p->mBoard)return false;
 enabled=true;Plant*q=nullptr;
 while(p->mBoard->IteratePlants(q)){
  const auto*other=GetNativePlantData(q);if(!other||q->mDead||!q->mIsOnBoard||q->mRow!=p->mRow)continue;
  if(q!=p&&q->mPlantCol==p->mPlantCol&&!SourcePot41FlyingType(other->kind)&&!SourcePot41SerializedIsLily(other->kind)){enabled=false;return true;}
  if(q->mPlantCol+1==p->mPlantCol){uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(q,tags))return false;
   if(tags&Source41Generated::Tag41_doubleBoxPlant){enabled=false;return true;}}
 }
 return true;
}
