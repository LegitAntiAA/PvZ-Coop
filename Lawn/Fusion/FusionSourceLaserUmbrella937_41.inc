// Genuine LaserUmbrella / LanternUmbrella over the existing World269 relations.
namespace LaserUmbrella937Native41 {
bool Owned(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==937&&FusionUsesSource41Plant(937);}
bool World(const NativePlant41Key&k){const auto*c=k.app&&k.app->mBoard==k.board?GetNativeContext(k.board):nullptr;return c&&!c->adventureTeardown&&c->epoch==k.epoch&&c->lifetimeSerial==k.lifetimeSerial;}
Plant* Owner(const NativePlant41Key&k){if(!World(k))return nullptr;auto*p=k.board->mPlants.DataArrayTryToGet(k.fullUid);const auto*d=GetNativePlantData(p);return p&&d&&d->kind==937&&d->instanceToken==k.instanceToken?p:nullptr;}
Zombie* ZombieWeak(Board*b,FusionWorld269Reference ref){Zombie*z=nullptr;while(b->IterateZombies(z)){const auto*d=GetNativeSourceZombieData(z);if(z&&!z->mDead&&d&&z->mNetId==ref.id&&d->instanceToken==ref.token)return z;}return nullptr;}
bool Check(Plant*p,Zombie*z)
{
 if(!z||z->mDead||z->mMindControlled||GetNativeFusionZombieHealth(z)<=0)return false;float x=0,y=0;bool enabled=false;
 if(!QueryNativeSourceZombieColCenter41(z,x,y,enabled))return false;int light=0;if(!GetNativeSourcePlantLight31641(p,light))return false;
 const auto*w=GetNativeWorld269PlantState(p);const int status=GetNativeFusionZombieStatus(z);
 return (w&&w->connected||std::abs(z->mRow-p->mRow)<=light)&&status!=12&&status!=21; // No enabled/beforeDying/Land predicate.
}
bool CheckPlant(Plant*p,Plant*other){return other&&!other->mDead&&other->mPlantHealth<other->mPlantMaxHealth&&std::abs(other->mPlantCol-p->mPlantCol)<2&&std::abs(other->mRow-p->mRow)<2;}
std::array<float,2> SourcePoint(Board*b,float x,float y){return {float((x-b->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8),float(2.3-(y-b->GridToPixelY(0,0)-50)/GetNativeFusionPixelsY(b))};}
void PixelPoint(Board*b,const std::array<float,2>&v,float&x,float&y){x=float(b->GetCellCenterX(0,0)+(v[0]+4.8)*kFusionBasePixelsX);y=float(b->GridToPixelY(0,0)+50+(2.3-v[1])*GetNativeFusionPixelsY(b));}
int Wrap(uint32_t bits){return std::bit_cast<int32_t>(bits);}
const SourceLaserBall937GO41* ManagedBall(const Board*b,SourceLaserBall937Key41 key)
{
 const auto*c=b&&b->mApp&&b->mApp->mBoard==b?GetNativeContext(b):nullptr;if(!c||!key.id||!key.token)return nullptr;
 const auto&list=c->sourceLaserBalls937_41.objects;auto it=std::find_if(list.begin(),list.end(),[&](const auto&v){return v.key==key;});return it==list.end()?nullptr:&*it;
}
bool Origin(Plant*p,float&x,float&y,int&row){row=p->mRow;if(GetNativeSourceLaser937BallPoint41(p,x,y,row))return true;return GetNativeSourcePlantNodePoint(p,"fightball",x,y);}
bool CreateBall(Plant*p,Plant*other,SourceLaserBall937Key41&out)
{
 if(!EnsureNativeLaser269Visuals(p->mBoard))return false;PruneNativeSourceLaserBall937Managed41(p->mBoard);auto*c=GetNativeContext(p->mBoard);auto&registry=c->sourceLaserBalls937_41;
 if(!registry.nextToken||registry.nextToken==UINT32_MAX)return false;
 float ax=0,ay=0,bx=0,by=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",ax,ay)||!GetNativeSourcePlantNodePoint(other,"Shadow",bx,by))return false;
 SourceLaserBall937GO41 ball;ball.alive=true;ball.row=uint8_t((std::max)(p->mRow,other->mRow));ball.position=SourcePoint(p->mBoard,(ax+bx)*.5f-.4f*float(kFusionBasePixelsX),(ay+by)*.5f-float(GetNativeFusionPixelsY(p->mBoard)));
 for(unsigned i=0;i<2;++i){auto*member=i?other:p;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(member,"fightball",x,y))return false;ball.legEnd[i]=SourcePoint(p->mBoard,x,y);}
 std::unordered_set<uint32_t>ids;for(const auto&v:registry.objects)ids.insert(v.key.id);uint32_t slot=1;while(ids.contains(slot)){if(slot==UINT32_MAX)return false;++slot;}
 ball.key={slot,registry.nextToken++};out=ball.key;registry.objects.push_back(std::move(ball));return true;
}
void DestroyBall(Board*b,SourceLaserBall937Key41 key)
{
 auto*c=GetNativeContext(b);if(!c)return;for(auto&v:c->sourceLaserBalls937_41.objects)if(v.key==key){v.alive=false;v.row=0;v.position={};v.legEnd={};return;}
}
bool ConnectedOne(Plant*p,Plant*other)
{
 auto*w=EditNativeWorld269PlantState(p);if(!w)return false;w->connected=true;w->connectedPlant=Ref(other);
 auto&own=GetNativePlantData(p)->sourceLaserUmbrella937_41;auto&peer=GetNativePlantData(other)->sourceLaserUmbrella937_41;
 const auto*old=ManagedBall(p->mBoard,peer.ball);
 if(!old||!old->alive){SourceLaserBall937Key41 next;if(!CreateBall(p,other,next))return false;own.ball=peer.ball=next;w=EditNativeWorld269PlantState(p);w->main=true;}
 // With a live peer GO the source does NOT copy peer.ball into own.ball.
 // Replaced still-live old GOs remain Board children, including orphans.
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;own.activeChannels=0;for(auto&e:own.end)e=SourcePoint(p->mBoard,x,y);return true;
}

bool UpdateLight(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;float ox=0,oy=0;int row=0;if(!Origin(p,ox,oy,row))return false;const auto origin=SourcePoint(key.board,ox,oy);
 GetNativePlantData(p)->sourceLaserUmbrella937_41.channelStart=origin;
 uint8_t active=0;
 for(unsigned i=0;i<8;++i){p=Owner(key);if(!p)return true;auto*w=EditNativeWorld269PlantState(p);auto&s=GetNativePlantData(p)->sourceLaserUmbrella937_41;
  float x=0,y=0;bool valid=false;int targetRow=p->mRow;
  if(i<6){auto*z=ZombieWeak(key.board,w->zombies[i]);valid=z&&Check(p,z);bool enabled=false;if(valid){valid=QueryNativeSourceZombieColCenter41(z,x,y,enabled);targetRow=z->mRow;}if(!valid)w->zombies[i]={};}
  else{auto*target=ResolvePlant(key.board,w->plants[i-6]);valid=CheckPlant(p,target);if(valid){valid=GetNativeSourcePlantNodePoint(target,"Shadow",x,y);targetRow=target->mRow;}
   // Actual549320 invalid plant branch clears Channel.targetZombie(+20),
   // not its targetPlant(+28). The weak plant remains until HealUpdate.
  }
  if(valid){const auto target=SourcePoint(key.board,x,y);s.end[i][0]+=(target[0]-s.end[i][0])*.1f;s.end[i][1]+=(target[1]-s.end[i][1])*.1f;active|=uint8_t(1u<<i);s.channelRows[i]=uint8_t((std::max)(p->mRow,targetRow));}
  else s.end[i]=origin;
 }
 p=Owner(key);if(p){auto&s=GetNativePlantData(p)->sourceLaserUmbrella937_41;s.activeChannels=active;s.shooting=active!=0;}return true;
}
bool SearchZombie(Plant*p)
{
 struct Ranked{FusionWorld269Reference ref;bool flying;double distance;};std::vector<Ranked>list;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!Check(p,z))continue;float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return false;
  list.push_back({Ref(z),GetNativeFusionZombieStatus(z)==10,std::hypot((zx-x)/kFusionBasePixelsX,(zy-y)/GetNativeFusionPixelsY(p->mBoard))});}
 std::stable_sort(list.begin(),list.end(),[](const auto&a,const auto&b){return a.flying!=b.flying?a.flying>b.flying:a.distance<b.distance;});
 auto*w=EditNativeWorld269PlantState(p);const unsigned limit=w->connected?6:4;
 for(const auto&r:list){bool found=false;for(auto old:w->zombies)if(old.id==r.ref.id&&old.token==r.ref.token)found=true;if(found)continue;
  unsigned i=0;for(;i<limit;++i)if(!ZombieWeak(p->mBoard,w->zombies[i])){w->zombies[i]=r.ref;break;}if(i==limit)break;}
 return true;
}
bool Attack(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;const auto*w=GetNativeWorld269PlantState(p);const int base=Wrap(uint32_t(GetNativePlantData(p)->sourceAttack41.damage)*(w->connected?2u:1u));bool hit=false;
 for(unsigned i=0;i<6;++i){p=Owner(key);if(!p)return true;auto*z=ZombieWeak(key.board,GetNativeWorld269PlantState(p)->zombies[i]);if(!z)continue;
  NativePoisonRecipient41 victim;if(!CaptureNativePoisonRecipient41(z,victim))return false;const int raw=GetNativeFusionZombieStatus(z)==10?Wrap(uint32_t(base)*3u):base;
  if(!CanApplyNativeSourceTypedDamage41(z,0,raw,937,false))return false;(void)ApplyNativeSourceTypedDamage41(z,0,raw,937,false);hit=true;
  p=Owner(key);if(!p)return true;z=ResolveNativePoisonRecipient41(victim);if(!z||GetNativeFusionZombieHealth(z)<1)EditNativeWorld269PlantState(p)->zombies[i]={};
 }
 if(hit&&World(key))LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1);return true;
}
bool SearchPlant(Plant*p)
{
 std::vector<NativePlant41Key>list;if(!CaptureNativeSource3x3PlantOrder41(p->mBoard,p->mPlantCol,p->mRow,list))return false;auto*w=EditNativeWorld269PlantState(p);
 for(const auto&ref:list){NativePlant41Facts facts;auto*target=TryReadNativePlant41(ref,facts)?ref.board->mPlants.DataArrayTryToGet(ref.fullUid):nullptr;if(!CheckPlant(p,target))continue;
  const auto next=Ref(target);bool found=false;for(auto old:w->plants)if(old.id==next.id&&old.token==next.token)found=true;if(found)continue;
  unsigned i=0;for(;i<2;++i)if(!ResolvePlant(p->mBoard,w->plants[i])){w->plants[i]=next;break;}if(i==2)break;
 }return true;
}
bool Heal(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*d=GetNativePlantData(p);auto&s=d->sourceLaserUmbrella937_41;s.healRemaining-=.01f*GetNativeSourceAttributeSpeedFactor41(p);
 if(s.healRemaining>=0)return true;s.healRemaining=2;const int cost=GetNativeWorld269PlantState(p)->maximumEnergy/10;
 if(d->sourceAttributeCount41<=cost){EditNativeWorld269PlantState(p)->plants={};return true;}
 for(unsigned i=0;i<2;++i){p=Owner(key);if(!p)return true;auto*target=ResolvePlant(key.board,GetNativeWorld269PlantState(p)->plants[i]);if(!target)continue;
  NativePlant41Key recipient;if(!TryBindNativePlant41(target,recipient))return false;int limit=INT32_MAX;(void)TryGetNativeSourceLimitDamage41(target,limit);int light=0;if(!GetNativeSourcePlantLight31641(p,light))return false;
  const int base=(std::min)(limit,int(float(target->mPlantMaxHealth)*.05f)),amount=Wrap(uint32_t(base)*uint32_t((std::max)(1,light)));
  // Actual normal Recover(float) returns without an event for nonpositive
  // value. Its source integer multiplication precedes conversion to float.
  if(amount>0&&!RecoverNativeSourcePlantTyped41(target,amount,0))return false;
  p=Owner(key);if(!p)return true;NativePlant41Facts facts;target=TryReadNativePlant41(recipient,facts)?key.board->mPlants.DataArrayTryToGet(recipient.fullUid):nullptr;
  if(target&&target->mPlantHealth>=target->mPlantMaxHealth)EditNativeWorld269PlantState(p)->plants[i]={};
  if(!UseNativeSourceLaserUmbrella937Energy41(p,GetNativeWorld269PlantState(p)->maximumEnergy/10))return false;
 }
 p=Owner(key);return !p||SearchPlant(p);
}
bool Explode(Plant*p,float x,float y,int row)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;const int raw=Wrap(uint32_t(GetNativePlantData(p)->sourceAttack41.damage)*3u);
 // Actual Particle100=BombCloud_blue is pure PS and retained as cosmetic debt.
 // Legacy native100=LanternCloud is a different prefab and is not emitted.
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;std::vector<NativePoisonRecipient41>list;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.board));
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);if(!z||z->mDead||!zd||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false,hit=false;if(!QueryNativeSourceRawRootCollider41(z,poly,n,enabled))return false;if(!enabled||n<3)continue;
  for(unsigned i=0;i<n;++i)poly[i]={(poly[i].x-x)/px,(poly[i].y-y)/py};if(!TryMiasmaCirclePolygon41(0,0,2,{poly.data(),n},hit))return false;if(!hit)continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return false;list.push_back(ref);}
 for(const auto&ref:list){p=Owner(key);if(!p)return true;auto*z=ResolveNativePoisonRecipient41(ref);if(!z||z->mMindControlled||std::abs(z->mRow-row)>=2)continue;
  if(!CanApplyNativeSourceTypedDamage41(z,10,raw,937,false))return false;(void)ApplyNativeSourceTypedDamage41(z,10,raw,937,false);}
 if(World(key))LawnNet::NetPlaySourceSound284(key.app,40,.5f,1);return true;
}
bool Intercept(Plant*p)
{
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;FusionAnimationBoxCollider303 guard;if(!GetNativeSourcePlantBoxById41(p,61292246286975720LL,guard))return false;if(!guard.enabled||!guard.nodeActive)return true;
 struct Shot{uint32_t uid;uint16_t net,kind;};std::vector<Shot>list;Projectile*q=nullptr;
 while(owner.board->IterateProjectiles(q)){const auto*d=GetNativeProjectileData(q);if(!q||q->mDead||!d||!d->sourceRevision41||!SourceActualBulletClass41(d->kind))continue;
  list.push_back({owner.board->mProjectiles.DataArrayGetID(q),q->mNetId,d->kind});}
 for(const auto&ref:list){p=Owner(owner);if(!p||p->mDead)return true;if(GetNativePlantData(p)->sourceAttributeCount41<1)break;
  q=owner.board->mProjectiles.DataArrayTryToGet(ref.uid);const auto*d=GetNativeProjectileData(q);if(!q||q->mDead||q->mNetId!=ref.net||!d||d->kind!=ref.kind)continue;
  int team=0;if(!TryReadNativeSourceBulletTeam41(q,team))return false;const int maximum=d->sourcePierceMaxHits41?d->sourcePierceMaxHits41:1;
  if(!NativeSourceProjectileColliderRuntimeEnabled41(q)||team==0||std::abs(q->mRow-p->mRow)>1||d->sourceMovingWay41==8||q->mNumPierced>=maximum)continue;
  bool hit=false;if(!QueryNativeSourceProjectileBoxOverlap41(q,guard,hit))return false;
  if(!hit)continue;
  // Actual effect calls virtual HitLand FIRST. No physical-manager, Die,
  // Event17, or class filter substitutes for that virtual dispatch.
  if(!CanInvokeNativeSourceBulletHitLand41(q)||!InvokeNativeSourceBulletHitLand41(q))return false;
  if(!World(owner))return true;q=owner.board->mProjectiles.DataArrayTryToGet(ref.uid);d=GetNativeProjectileData(q);
  if(!q||q->mNetId!=ref.net||!d||d->kind!=ref.kind)return false; // retained mDead is intentional
  q->mNumPierced=d->sourcePierceMaxHits41?d->sourcePierceMaxHits41:1;
  p=Owner(owner);if(!p)return true;if(!UseNativeSourceLaserUmbrella937Energy41(p,d->kind==3?1000:d->damage))return false;
 }return true;
}
bool Noop(const NativePlant41Key&){return true;}
}
bool IsNativeSourceLaserUmbrella937_41(const Plant*p){return LaserUmbrella937Native41::Owned(p);}
bool UseNativeSourceLaserUmbrella937Energy41(Plant*p,int cost)
{
 using namespace LaserUmbrella937Native41;if(!Owned(p)||!Host(p))return false;auto*d=GetNativePlantData(p);auto*w=EditNativeWorld269PlantState(p);if(!w)return false;if(!d->sourceLaserUmbrella937_41.started)return true; // Actual lanternLight Unity-null: no debit before Start.
 const int after=Wrap(uint32_t(d->sourceAttributeCount41)-uint32_t(cost));d->sourceAttributeCount41=after<=0?0:(std::min)(after,w->maximumEnergy);
 if(after<=0)d->sourceLaserUmbrella937_41.recoverRemaining=5;
 // Source PS alpha = saturate(energy/max)*.1. The actual40 particle is a
 // retained cosmetic resource; energy and sheild collider are genuine.
 if(cost>0)(void)SetNativeSourcePlantFlashCountDown41(p,.2f);NativePlantHealthChanged(p);return true;
}
bool ApplyNativeSourceLaser937GetDamage41(Plant*p,int&damage)
{
 if(!IsNativeSourceLaserUmbrella937_41(p))return false;const int energy=GetNativePlantData(p)->sourceAttributeCount41;const int incoming=damage;
 damage=(std::max)(0,LaserUmbrella937Native41::Wrap(uint32_t(incoming)-uint32_t(energy/5)));
 return UseNativeSourceLaserUmbrella937Energy41(p,LaserUmbrella937Native41::Wrap(uint32_t(incoming)*5u));
}
bool InitializeNativeSourceLaserUmbrella937_41(Plant*p)
{
 using namespace LaserUmbrella937Native41;if(!Owned(p)||!Host(p)||p->mDead||!p->mIsOnBoard||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return false;auto*d=GetNativePlantData(p);
 SourcePlantAttack41State attack;const float speed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);
 if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::PlainPlant,300,1,RandRangeFloat(.2f,.8f),attack))return false;
 attack.timeline.ready=true;attack.timeline.phase=SourceAttackPhase41::ShooterEmpty;d->sourceAttack41=std::move(attack);d->sourceLaserUmbrella937_41={};auto&s=d->sourceLaserUmbrella937_41;
 s.ready=s.registered=true;s.recoverRemaining=1;s.secondary.ready=true;s.secondary.phase=SourceAttackPhase41::ShooterEmpty;d->animationSpeed=speed;d->sourceAttributeCount41=2000;
 d->idleSeconds=0;d->shootSeconds=-1;d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=d->productionTicks=d->pendingProductionTicks=0;
 d->sourceAttribute41={};d->sourceAttribute41.ready=true;auto*w=EditNativeWorld269PlantState(p,true);if(!w)return false;*w={};w->maximumEnergy=2000;
 p->mLaunchCounter=p->mStateCountdown=p->mShootingCounter=p->mDoSpecialCountdown=0;p->mState=STATE_READY;
 return InitializeNativeSourcePlantLight31641(p)&&NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool StartNativeSourceLaserUmbrella937_41(Plant*p)
{
 if(!IsNativeSourceLaserUmbrella937_41(p)||!Host(p)||p->mDead)return true;auto&s=GetNativePlantData(p)->sourceLaserUmbrella937_41;if(s.started)return true;
 if(!LawnNet::NetSourceSound284Ready(p->mApp,85)||!LawnNet::NetSourceSound284Ready(p->mApp,106)||!LawnNet::NetSourceSound284Ready(p->mApp,40)||!EnsureNativeLaser269Visuals(p->mBoard))return false;
 s.started=true;for(auto&e:s.end)e={1,1}; // Exact theLight.prefab world-space position1=(1,1,1).
 LawnNet::NetPlaySourceSound284(p->mApp,85,.5f,1);return UseNativeSourceLaserUmbrella937Energy41(p,0);
}
bool UpdateNativeSourceLaserUmbrella937_41(Plant*p)
{
 using namespace LaserUmbrella937Native41;if(!Owned(p))return false;if(!Playing(p)||p->mDead||!p->mIsOnBoard)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!StepNativeSourceAttack41(p,.01f,1,false))return true;
 if(AdvanceNativeAttributeClock41(p,.01f,Noop)!=NativeAttributeStep41Result::Advanced)return true;p=Owner(key);if(!p)return true;
 auto*d=GetNativePlantData(p);auto&s=d->sourceLaserUmbrella937_41;s.recoverRemaining-=.01f*GetNativeSourceAttributeSpeedFactor41(p);
 if(s.recoverRemaining<=0){s.recoverRemaining=1;int light=0;if(!GetNativeSourcePlantLight31641(p,light))return true;
  if(light>0){const int amount=Wrap(uint32_t(-25)*uint32_t(light)*(uint32_t(d->sourceShootingLevel41)+1u)); // ordinary source theLevel0
   if(!UseNativeSourceLaserUmbrella937Energy41(p,amount))return true;p=Owner(key);if(!p)return true;}}
 if(!(key.board->mMainCounter&1)&&!Intercept(p))return true;p=Owner(key);if(!p||p->mDead)return true;d=GetNativePlantData(p);
 if(NativeSourcePlantAnimatorStopped36341(p)){auto*w=EditNativeWorld269PlantState(p);w->plants={};w->zombies={};(void)UpdateLight(p);return true;}
 if(!Heal(p))return true;p=Owner(key);if(!p||p->mDead)return true;auto*w=EditNativeWorld269PlantState(p);
 if(!w->connected||w->main){if(!UpdateLight(p))return true;p=Owner(key);if(!p||p->mDead)return true;d=GetNativePlantData(p);d->sourceAttack41.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
  if(d->sourceAttack41.countdown<0){d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);if(!Attack(p))return true;p=Owner(key);if(!p||p->mDead)return true;if(!SearchZombie(p))return true;}
  p=Owner(key);if(!p||p->mDead)return true;w=EditNativeWorld269PlantState(p);if(w->connected){auto&timer=GetNativePlantData(p)->sourceLaserUmbrella937_41.explodeRemaining;timer-=.01f*GetNativeSourceAttributeSpeedFactor41(p);if(timer<0){timer=6;
   std::vector<FusionWorld269Reference>live;for(auto ref:w->zombies)if(ZombieWeak(key.board,ref))live.push_back(ref);if(live.size()>=6){auto*z=ZombieWeak(key.board,live[size_t(RandRangeInt(0,int(live.size())-1))]);float x=0,y=0;if(z&&GetNativeSourceZombie269NodePoint(z,"Shadow",x,y)&&!Explode(p,x,y,z->mRow))return true;}}}
 }
 p=Owner(key);if(!p||p->mDead)return true;if(!ScanNativeSourceCornUmbrellaParentContact41(p,NativeSourceLaser937BlockEffect41,TriggerNativeSourceLaser937Block41))return true;
 p=Owner(key);if(!p||p->mDead)return true;GetNativePlantData(p)->idleSeconds+=.01f*GetNativePlantData(p)->animationSpeed;
 const SourcePlantGraph41Profile*profiles[]={&SourceLaserUmbrella937Graph41::baseProfile,&SourceLaserUmbrella937Graph41::sideProfile};const bool secondary[]={false,false};
 (void)AdvanceNativeSourcePlantGraphs41(key,profiles,2,.01f,secondary,[](Plant*owner,FusionSourceGraph313Event event,int32_t){auto&pose=GetNativeContext(owner->mBoard)->umbrellaPoses[owner->mBoard->mPlants.DataArrayGetID(owner)];pose.plantGeneration=owner->mBoard->mPlants.DataArrayGetID(owner);
  if(event==FusionSourceGraph313Event::PlantBlockStart41)return ApplyNativeUmbrellaPoseEvent(owner,pose,FusionUmbrellaPoseEvent::BlockStart);
  if(event==FusionSourceGraph313Event::PlantBlockOver41)return ApplyNativeUmbrellaPoseEvent(owner,pose,FusionUmbrellaPoseEvent::BlockOver);
  if(event==FusionSourceGraph313Event::PlantAllBlockOver41)return ApplyNativeUmbrellaPoseEvent(owner,pose,FusionUmbrellaPoseEvent::AllBlockOver);return false;});return true;
}
bool NativeSourceLaser937BlockEffect41(Plant*p,Zombie*z)
{
 NativePlant41Key owner;NativePoisonRecipient41 victim;if(!TryBindNativePlant41(p,owner)||!CaptureNativePoisonRecipient41(z,victim))return false;
 if(!ApplyNativeSourceTypedDamage41(z,4,40,937,false))return false;p=LaserUmbrella937Native41::Owner(owner);return !p||ApplyNativeSourceKnockBackAllocated41(victim,GetNativeDefenderPotKind(p)==1133?3.f:2.f);
}
void TriggerNativeSourceLaser937Block41(Plant*p){if(IsNativeSourceLaserUmbrella937_41(p))GetNativePlantData(p)->sourceAttack41.timeline.shootQueued=true;}
void NativeSourceLaser937BlockBullet41(Plant*p,Projectile*q,bool start){if(!IsNativeSourceLaserUmbrella937_41(p)||!q)return;if(start)TriggerNativeSourceLaser937Block41(p);if(const auto*d=GetNativeProjectileData(q);d&&(d->kind==3||d->kind==233))ApplyNativeSourcePlantDamage(p,100,0);}
void NativeSourceLaser937Removing41(Plant*p){if(IsNativeSourceLaserUmbrella937_41(p))GetNativePlantData(p)->sourceLaserUmbrella937_41.registered=false;}
bool ReadNativeSourceLaser937Side41(const Plant*p,SourceAttackTimeline41&t,uint32_t&e){const auto*d=GetNativePlantData(p);if(!d||!IsNativeSourceLaserUmbrella937_41(p))return false;t=d->sourceLaserUmbrella937_41.secondary;e=d->sourceLaserUmbrella937_41.secondaryEvents;return true;}
bool WriteNativeSourceLaser937Side41(Plant*p,const SourceAttackTimeline41&t,uint32_t e){auto*d=GetNativePlantData(p);if(!d||!IsNativeSourceLaserUmbrella937_41(p))return false;d->sourceLaserUmbrella937_41.secondary=t;d->sourceLaserUmbrella937_41.secondaryEvents=e;return true;}
bool ReadNativeSourceLaser937Parameters41(const Plant*p,FusionSourceGraph313Parameters&input){const auto*d=GetNativePlantData(p);const auto*w=GetNativeWorld269PlantState(p);if(!d||!w||!IsNativeSourceLaserUmbrella937_41(p))return false;input.triggers={};input.shooting=d->sourceLaserUmbrella937_41.shooting;input.plantConnected93741=w->connected;return true;}
bool GetNativeSourceLaser937Pose41(const Plant*p,SourceAttackTimelinePose41&out,bool side)
{
 const auto*d=GetNativePlantData(p);if(!d||!IsNativeSourceLaserUmbrella937_41(p))return false;const auto&profile=side?SourceLaserUmbrella937Graph41::sideProfile:SourceLaserUmbrella937Graph41::baseProfile;
 const auto&t=side?d->sourceLaserUmbrella937_41.secondary:d->sourceAttack41.timeline;const auto events=side?d->sourceLaserUmbrella937_41.secondaryEvents:d->batchShotCount;if(!SourcePlantGraph41TimelineValid(profile,t,events,false))return false;
 FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=clip.nullMotion?nullptr:clip.nativeTrack;const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));time=name&&rate>0?float((double(loops)*clip.duration+seconds)/rate):0;};out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
bool GetNativeSourceLaser937Segment41(const Plant*p,unsigned i,float&x,float&y,float&tx,float&ty,int&row)
{
 if(!IsNativeSourceLaserUmbrella937_41(p)||i>=8)return false;const auto&v=GetNativePlantData(p)->sourceLaserUmbrella937_41;if(!(v.activeChannels&(1u<<i)))return false;
 LaserUmbrella937Native41::PixelPoint(p->mBoard,v.channelStart,x,y);LaserUmbrella937Native41::PixelPoint(p->mBoard,v.end[i],tx,ty);row=v.channelRows[i];return true;
}
bool QueryNativeSourceLaserBall937Pose41(const Board*b,SourceLaserBall937Key41 key,std::array<float,2>&position,std::array<std::array<float,2>,2>&ends,int&row)
{
 const auto*v=LaserUmbrella937Native41::ManagedBall(b,key);if(!v||!v->alive)return false;row=v->row;auto*board=const_cast<Board*>(b);
 LaserUmbrella937Native41::PixelPoint(board,v->position,position[0],position[1]);for(unsigned i=0;i<2;++i)LaserUmbrella937Native41::PixelPoint(board,v->legEnd[i],ends[i][0],ends[i][1]);return true;
}
bool GetNativeSourceLaser937BallPoint41(const Plant*p,float&x,float&y,int&row)
{
 if(!IsNativeSourceLaserUmbrella937_41(p))return false;std::array<float,2>position;std::array<std::array<float,2>,2>ends;
 if(!QueryNativeSourceLaserBall937Pose41(p->mBoard,GetNativePlantData(p)->sourceLaserUmbrella937_41.ball,position,ends,row))return false;x=position[0];y=position[1];return true;
}
std::vector<SourceLaserBall937Key41> CaptureNativeSourceLaserBall937RenderKeys41(const Board*b)
{
 std::vector<SourceLaserBall937Key41>out;const auto*c=b&&b->mApp&&b->mApp->mBoard==b&&IsNativeFusionBoard(b)?GetNativeContext(b):nullptr;if(!c)return out;
 for(const auto&v:c->sourceLaserBalls937_41.objects)if(v.alive)out.push_back(v.key);return out;
}
void PruneNativeSourceLaserBall937Managed41(Board*b)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient())return;auto*c=GetNativeContext(b);if(!c||c->adventureTeardown)return;
 std::vector<SourceLaserBall937Key41>held;Plant*p=nullptr;while(b->IteratePlants(p)){const auto*d=GetNativePlantData(p);if(d&&d->kind==937&&d->sourceLaserUmbrella937_41.ball.id)held.push_back(d->sourceLaserUmbrella937_41.ball);}
 auto&list=c->sourceLaserBalls937_41.objects;list.erase(std::remove_if(list.begin(),list.end(),[&](const auto&v){return !v.alive&&std::find(held.begin(),held.end(),v.key)==held.end();}),list.end());
}
bool ConnectNativeSourceLaser937_41(Plant*p,Plant*other)
{
 if(!IsNativeSourceLaserUmbrella937_41(p)||!IsNativeSourceLaserUmbrella937_41(other)||!Host(p)||!Host(other)||p->mBoard!=other->mBoard)return false;
 NativePlant41Key a,b;if(!TryBindNativePlant41(p,a)||!TryBindNativePlant41(other,b)||!LaserUmbrella937Native41::World(a)||!LaserUmbrella937Native41::World(b))return false;
 // Lawnf.ConnectPlant row/cell traversal invokes BOTH virtual Connecteds.
 // SameLower is not filtered by its current isConnected value.
 return LaserUmbrella937Native41::ConnectedOne(p,other)&&LaserUmbrella937Native41::ConnectedOne(other,p);
}
void DisconnectNativeSourceLaser937_41(Plant*p)
{
 if(!IsNativeSourceLaserUmbrella937_41(p)||!Host(p))return;auto&a=GetNativePlantData(p)->sourceLaserUmbrella937_41;const auto*ball=LaserUmbrella937Native41::ManagedBall(p->mBoard,a.ball);
 if(ball&&ball->alive){LaserUmbrella937Native41::DestroyBall(p->mBoard,a.ball);a.ball={};} // Already-destroyed managed reference stays, matching Unity-null.
 if(auto*w=EditNativeWorld269PlantState(p)){w->connected=false;w->connectedPlant={};w->connectedAttackBonus369=false;}
 // Do not touch the peer. The real Lawnf disconnect traversal visits it later.
}
