// Own Tower subclasses over genuine shared Plant clocks/geometry/receivers.
bool TowerFiveAssign41(Plant*p,float seconds)
{auto*d=GetNativePlantData(p);SourceAttributeClock41 c;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,seconds,c))return false;d->sourceAttribute41=c;return true;}
void TowerFiveClearZombie41(Plant*p)
{auto*d=GetNativePlantData(p);d->waterTargetId=0;d->waterTargetToken=0;p->mTargetZombieID=ZombieID::ZOMBIEID_NULL;}
void TowerFiveTarget41(Plant*p,Zombie*z)
{auto*d=GetNativePlantData(p);const auto*zd=GetNativeSourceZombieData(z);d->waterTargetId=z->mNetId;d->waterTargetToken=zd->instanceToken;p->mTargetZombieID=p->mBoard->ZombieGetID(z);}
Zombie* TowerFiveZombie41(Plant*p)
{const auto*d=GetNativePlantData(p);if(!d->waterTargetId)return nullptr;auto*z=p->mBoard->mZombies.DataArrayTryToGet(d->waterTargetToken);const auto*zd=GetNativeSourceZombieData(z);return z&&zd&&z->mNetId==d->waterTargetId&&zd->instanceToken==d->waterTargetToken?z:nullptr;}
Plant* TowerFivePlant41(Plant*p,FusionWorld269Reference ref)
{if(!ref.id)return nullptr;auto*q=p->mBoard->mPlants.DataArrayTryToGet(ref.token);const auto*d=GetNativePlantData(q);return q&&d&&!q->mDead&&q->mNetId==ref.id&&d->instanceToken==ref.token?q:nullptr;}
bool TowerFiveBox41(Zombie*z,float x,float y,float width,float height)
{
 std::array<MiasmaPoint41,8> v;uint8_t count=0;bool on=false;
 if(!QueryNativeSourceRawRootCollider41(z,v,count,on)||!on)return false;
 const float hx=width*.5f*float(kFusionBasePixelsX),hy=height*.5f*float(GetNativeFusionPixelsY(z->mBoard));
 const MiasmaPoint41 box[]={{x-hx,y-hy},{x+hx,y-hy},{x+hx,y+hy},{x-hx,y+hy}};
 return SourceMine41PolygonsTouch(box,{v.data(),count});
}
bool TowerMine354Invoke41(Plant*p,SourceDelayedAction41Kind kind,float delay)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;SourceDelayedAction41 a;
 a.kind=kind;a.remaining=delay;a.initialNativeTick=key.board->mMainCounter;a.epoch=key.epoch;a.lifetimeSerial=key.lifetimeSerial;
 a.ownerFullUid=key.fullUid;a.ownerToken=key.instanceToken;a.ownerNetId=p->mNetId;a.capturedReport=354;
 if(!SourceDelayedAction41Valid(a))return false;GetNativeContext(key.board)->sourceDelayedActions41.push_back(a);return true;
}
bool TowerMine354Explode41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;float x=0,y=0;int raw=0;
 if(!NativeSourceSunCoinCanFit41(key.board,2)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||!Tower41Damage(p,raw))return false;
 const float range=GetNativePlantData(p)->sourceTower41.upgradeType==2?1.5f:1.f;
 if(!CanApplyNativeSourcePotatoArea41(key.board,x,y,p->mRow,raw,354,range))return false;
 auto*d=GetNativePlantData(p);if(d->sourceTowerMineExploded41)return true;d->sourceTowerMineExploded41=true;
 if(!TowerMine354Invoke41(p,SourceDelayedAction41Kind::TowerMineDelayDie41,.1f))return false;
 (void)ApplyNativeSourcePotatoArea41(key.board,x,y,p->mRow,raw,354,nullptr,range);
 if(!(p=Tower41Allocated(key)))return true;LawnNet::NetPlaySourceSound284(key.app,47,.5f,1.f);
 // Actual ParticleManager8 and camera shake are presentation tails; no alias.
 for(unsigned i=0;i<2;++i){if(!(p=Tower41Allocated(key)))return true;int value=0;if(!TryGetFusionSourceSunValue(0,value))return false;
  auto*coin=key.board->AddCoin(p->mX,p->mY,COIN_SUN,COIN_MOTION_FROM_PLANT,SEED_NONE,value);
  if(NativeSourceSetCoinSunNull41(key.board))continue;if(!coin||!AttachNativeCoinValue(key.board,coin,value))return false;
  GetNativeContext(key.board)->coinValues[key.board->mCoins.DataArrayGetID(coin)].sourceSunItem41=0;NativeSourceProducerSunBorn41(coin);}
 return true;
}
bool TowerMine354Fixed41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d->sourceTowerMineReady41||d->sourceTowerMineExploded41||(p->mBoard->mMainCounter&1))return true;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);
  if(z&&zd&&SourceMine41TriggerTarget(GetNativeFusionZombieStatus(z),z->mRow==p->mRow,z->mMindControlled,zd->beforeDying)&&TowerNut41Contact(p,z))return TowerMine354Explode41(p);}
 return true;
}
bool TowerChomp356Check41(Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return z&&d&&SourceChomper41CanAcquire(GetNativeFusionZombieStatus(z),z->mMindControlled,d->beforeDying);}
bool TowerChomp356Search41(Plant*p)
{
 auto*d=GetNativePlantData(p);if(d->batchMode||(p->mBoard->mMainCounter&1))return true;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;Zombie*target=nullptr;
 // The first pass is the actual Board.zombieList targetPlant shortcut. Native
 // ordinary target identity uses FindPlantTarget, not the special mTargetPlantID.
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead&&GetNativeSourceZombieData(z)&&z->FindPlantTarget(ATTACKTYPE_CHEW)==p){target=z;break;}}
 if(!target){float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
  x+=(d->sourceTower41.towards==1?1.5f:-1.5f)*float(kFusionBasePixelsX);y-=.5f*float(GetNativeFusionPixelsY(p->mBoard));float best=(std::numeric_limits<float>::max)();
  for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!TowerChomp356Check41(z)||z->mRow!=p->mRow||!TowerFiveBox41(z,x,y,1.5f,1.5f))continue;
   float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return false;if(zx<best){best=zx;target=z;}}
 }
 if(target){TowerFiveTarget41(p,target);d->batchMode=22;d->sourceAttack41.timeline.shootQueued=true;}return true;
}
bool TowerChomp356Back41(Plant*p)
{LawnNet::NetPlaySourceSound284(p->mApp,49,.5f,1.f);TowerFiveClearZombie41(p);return true;}
bool TowerChomp356Bite41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*z=TowerFiveZombie41(p);const auto*zd=GetNativeSourceZombieData(z);
 if(z&&zd){
  if(SourceChomper41Gargantuar(zd->kind))(void)ApplyNativeSourceTypedDamage41(z,4,40,356,false);
  else if(SourceChomper41BiteCanChomp(GetNativeFusionZombieStatus(z),z->mMindControlled,zd->beforeDying)){
   NativePoisonRecipient41 victim;if(!CaptureNativePoisonRecipient41(z,victim)||!CanRetireNativeSourceZombie313(z,2))return false;
   (void)RetireNativeSourceZombie313(z,2);if(!(p=Tower41Allocated(key)))return true;auto*d=GetNativePlantData(p);
   const float swallow=d->sourceTower41.upgradeType==3?15.f:d->sourceTower41.upgradeType?30.f:40.f;
   if(!TowerFiveAssign41(p,swallow))return false;d->sourceTowerChompCanChew41=true;TowerFiveClearZombie41(p);d->batchMode=22;
   float x=0,y=0;int raw=0;if(!QueryNativeSourceZombieShadowAllocated41(victim,x,y)||!Tower41Damage(p,raw))return true;
   y-=.5f*float(GetNativeFusionPixelsY(key.board));(void)ApplyNativeSourceCherry269ExplosionAt(key.board,x,y,p->mRow,0,356,raw);return true;
  }
 }
 if((p=Tower41Allocated(key)))return TowerChomp356Back41(p);return true;
}
bool TowerPrism357Check41(Plant*p,Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return z&&d&&FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,d->beforeDying);}
Zombie* TowerPrism357Nearest41(Plant*p,float radius,int rows,bool rejectBeforeDying)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"body/C1",x,y))return nullptr;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;Zombie*target=nullptr;double best=(std::numeric_limits<double>::max)();
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!TowerPrism357Check41(p,z)||std::abs(z->mRow-p->mRow)>rows||(rejectBeforeDying&&d->beforeDying)||!Tower41Circle(z,x,y,radius))continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))continue;zy-=.8f*float(GetNativeFusionPixelsY(p->mBoard));
  const double dx=(zx-x)/kFusionBasePixelsX,dy=(zy-y)/GetNativeFusionPixelsY(p->mBoard),distance=dx*dx+dy*dy;if(distance<best){best=distance;target=z;}}
 return target;
}
bool TowerPrism357Search41(Plant*p)
{
 auto*d=GetNativePlantData(p);if(d->batchMode)return true;auto*z=TowerPrism357Nearest41(p,4,2,false);if(!z)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;TowerFiveTarget41(p,z);d->sourceTowerPrismStage41=0;d->batchMode=11;d->sourceAttack41.timeline.shootQueued=true;
 std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(key.board,plants))return false;
 for(const auto&ref:plants){auto*q=ResolveNativeAttributePlant41(ref);if(!q||q==p||ref.kind!=357||std::abs(q->mPlantCol-p->mPlantCol)>2||std::abs(q->mRow-p->mRow)>2)continue;
  auto*other=GetNativePlantData(q);if(other->batchMode)continue;other->sourceAttack41.timeline.shootQueued=true;other->batchMode=11;
  if(!TowerFiveAssign41(q,1.4f))return false;other->sourceTargetPlant41={p->mNetId,d->instanceToken};++d->sourceTowerPrismStage41;}
 LawnNet::NetPlaySourceSound284(key.app,127,.4f,1.f);return true;
}
bool TowerPrism357AnimShoot41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*d=GetNativePlantData(p);auto*z=TowerFiveZombie41(p);
 int raw=0;float x=0,y=0;const bool primary=z!=nullptr;
 if(primary){
  const auto*zd=GetNativeSourceZombieData(z);if(!zd)return false;
  NativePoisonRecipient41 victim{key.app,key.board,key.lifetimeSerial,key.epoch,key.board->mZombies.DataArrayGetID(z),zd->instanceToken,z->mNetId,zd->kind};
  if(ResolveNativePoisonRecipient41(victim)!=z||!QueryNativeSourceZombieShadowAllocated41(victim,x,y)||!Tower41Damage(p,raw))return false;
  const float value=float(raw)*(float(d->sourceTowerPrismStage41)*1.5f+1.f);if(!std::isfinite(value)||double(value)>=2147483648.)return false;raw=int(value);
  y-=.8f*float(GetNativeFusionPixelsY(key.board));
  if(!z->mDead&&!CanApplyNativeSourceTypedDamage41(z,4,raw,357,false))return false;
  LawnNet::NetPlaySourceSound284(key.app,128,.5f,1.f);
  (void)ApplyNativeSourceTypedDamage41(z,4,raw,357,false);if(!(p=Tower41Allocated(key)))return true;d=GetNativePlantData(p);
  if(d->sourceTower41.upgradeType!=3){
   const int secondary=d->sourceTower41.upgradeType==2?raw:raw/3;std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;unsigned hits=0;
   for(auto uid:order){if(!(p=Tower41Allocated(key)))return true;auto*other=key.board->mZombies.DataArrayTryToGet(uid);
    if(uid==victim.localUID||!TowerPrism357Check41(p,other)||!Tower41Circle(other,x,y,2))continue;
    (void)ApplyNativeSourceTypedDamage41(other,4,secondary,357,false);if(++hits>=5)break;}
  }
 }else if(!TowerFivePlant41(p,d->sourceTargetPlant41)){
  z=TowerPrism357Nearest41(p,4,1,true);if(z){
   const float value=float(d->sourceAttack41.damage)*(float(d->sourceTowerPrismStage41)*1.5f+1.f);if(!std::isfinite(value)||double(value)>=2147483648.)return false;
   (void)ApplyNativeSourceTypedDamage41(z,0,int(value),357,false);if(Tower41Allocated(key))LawnNet::NetPlaySourceSound284(key.app,128,.5f,1.f);}
 }
 // Actual Prism/LineRenderer creation, width/sorting and lightning tails are
 // pure presentation. A contributing plant's targetPlant path has no damage.
 if((p=Tower41Allocated(key))){TowerFiveClearZombie41(p);GetNativePlantData(p)->sourceTargetPlant41={};}return true;
}
