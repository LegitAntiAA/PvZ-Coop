// Actual UltimatePaperZombie4.1. Included in the existing Heavy313B namespace.
bool Paper223Contacts41(Zombie*);
namespace {
struct Paper223World41 {
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch;
 explicit Paper223World41(Board*board):b(board),app(board->mApp),serial(GetNativeContextLifetimeSerial41(board)),epoch(GetNativeContext(board)->epoch){}
 bool Same()const{return app->mBoard==b&&serial&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch;}
};
struct Paper223Ref41 {
 uint32_t uid=0,token=0;uint16_t net=0,kind=0;
 explicit Paper223Ref41(Zombie*z):uid(z->mBoard->mZombies.DataArrayGetID(z)),token(GetNativeSourceZombieData(z)->instanceToken),net(z->mNetId),kind(Kind(z)){}
 Zombie* Get(const Paper223World41&w)const{if(!w.Same())return nullptr;auto*z=w.b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  return z&&!z->mDead&&z->mNetId==net&&d&&d->instanceToken==token&&d->kind==kind?z:nullptr;}
};
bool Paper223Source41(const Zombie*z){return z&&Kind(z)==223&&FusionUsesSource41Zombie(223)&&IsNativeSourceWorld313(z->mBoard);}
int Paper223Crack41(int value,int maximum)
{const volatile float full=float(maximum),twice=full+full;return float(value)>twice/3.f?0:float(value)>full/3.f?1:2;}
bool Paper223CanTurn41(Zombie*z)
{
 if(!z||z->mDead)return false;const auto*d=GetNativeSourceZombieData(z);if(!d||d->kind==203||d->kind==242||
  FusionSourceZombieIsGargantuar313(d->kind)||FusionSourceZombieIsAir313(d->kind)||FusionSourceZombieIsDriver313(d->kind))return false;
 float x=0,y=0;if(!NativeSourcePoint313(z,"Shadow",x,y))return false;
 const int col=int((x+5.6f)/1.35f);return !z->mBoard->IsPoolSquare(col,z->mRow);
}
struct Paper223Victim41 {
 Paper223Ref41 ref;int row;float x,y;bool allowed;
 explicit Paper223Victim41(Zombie*z):ref(z),row(z->mRow),x(0),y(0),allowed(Paper223CanTurn41(z))
 {allowed=allowed&&NativeSourcePoint313(z,"",x,y);}
};
bool Paper223Candidates41(Zombie*z,std::vector<Paper223Ref41>&out)
{
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(z->mBoard,order))return false;std::vector<Paper223Ref41>next;
 for(auto uid:order){auto*q=z->mBoard->mZombies.DataArrayTryToGet(uid);if(q&&!q->mDead&&!q->mMindControlled&&Paper223CanTurn41(q))next.emplace_back(q);}
 out.swap(next);return true; // Actual Lawnf.GetAllZombies(false), then CanTurn.
}
bool Paper223CanFall41(Zombie*z)
{
 if(!Playing(z)||!Paper223Source41(z))return false;auto*s=GetNativeHeavyZombie313B(z);if(!s)return false;if(s->paperTurned41)return true;
 const uint16_t kinds[]={203};if(!EnsureNativeSourceZombieClosure280(z->mBoard,kinds))return false;
 std::vector<Paper223Ref41>candidates;if(!Paper223Candidates41(z,candidates))return false;
 const int count=int((std::min)(size_t(30),candidates.size()));std::vector<uint16_t>children(size_t(count),203);FusionSourceDeathBudget319 peak;
 if(!GetNativeSourceZombieBirthBudget319(z->mBoard,children,peak))return false;
 // Preflight every possible random recipient before consuming the shuffle.
 for(const auto&ref:candidates){auto*q=z->mBoard->mZombies.DataArrayTryToGet(ref.uid);if(!CanRetireNativeSourceZombie313(q,2))return false;}
 return CanAllocateNativeSourceBudget319(z->mBoard,peak);
}
bool Paper223TurnSnapshot41(Zombie*owner,const Paper223Victim41&target)
{
 if(!Paper223Source41(owner)||!Playing(owner)||!target.allowed)return false;Paper223World41 world(owner->mBoard);
 if(auto*old=target.ref.Get(world);old&&!CanRetireNativeSourceZombie313(old,2))return false;
 NativeSourceZombieSpawnRequest request;request.kind=203;request.row=target.row;request.friendly=owner->mMindControlled;request.withEffect=false;
 auto*child=SpawnNativeSourceZombie(world.b,request);if(!child)return false;float x=0,y=0;
 if(!NativeSourcePoint313(child,"",x,y)||!SetNativeSourceAxis313(child,target.x,y))return false;
 // Default ordinary Board.SetHealthInTravel is inactive. No legacy x5 scale.
 child->mShieldHealth=0;if(!ApplyNativeSourceTypedDamage41(child,0,1,-1,false))return false;
 if(!world.Same())return true;if(auto*old=target.ref.Get(world);old&&!RetireNativeSourceZombie313(old,2))return false;
 return true;
}
bool Paper223Turn41(Zombie*owner,Zombie*old){return Paper223TurnSnapshot41(owner,Paper223Victim41(old));}
bool Paper223Revive41(Zombie*z)
{
 Paper223World41 world(z->mBoard);Paper223Ref41 owner(z);auto*s=EditNativeHeavyZombie313B(z);auto*d=GetNativeSourceZombieData(z);if(!s||!d)return false;
 if(!s->paperRevived41){
  const uint16_t kinds[]={223};FusionSourceDeathBudget319 peak;
  if(!EnsureNativeSourceZombieClosure280(world.b,kinds)||!GetNativeSourceZombieBirthBudget319(world.b,kinds,peak)||!CanAllocateNativeSourceBudget319(world.b,peak))return false;
  float rootX=0,rootY=0;if(!NativeSourcePoint313(z,"",rootX,rootY))return false;
  const int maximum=z->mBodyMaxHealth,first=z->mHelmMaxHealth,second=z->mShieldMaxHealth,papers=s->paperCount41;
  s->paperRevived41=true;NativeSourceZombieSpawnRequest request;request.kind=223;request.row=z->mRow;request.friendly=false;request.withEffect=false;
  auto*child=SpawnNativeSourceZombie(world.b,request);if(!child)return false;float x=0,y=0;if(!NativeSourcePoint313(child,"",x,y)||!SetNativeSourceAxis313(child,rootX,y))return false;
  auto*next=EditNativeHeavyZombie313B(child);auto*cd=GetNativeSourceZombieData(child);if(!next||!cd)return false;
  cd->health=float(maximum);child->mBodyHealth=NativeSourceZombieLivenessHealth(cd->health);child->mBodyMaxHealth=maximum;
  child->mHelmHealth=child->mHelmMaxHealth=first;child->mShieldHealth=child->mShieldMaxHealth=second;
  next->paperCount41=papers;next->paperCountRestored41=true;next->paperRevived41=true;
 }
 z=owner.Get(world);return !z||RetireNativeSourceZombie313(z,2);
}
Plant* Paper223Target41(Zombie*z)
{
 float x=0,y=0;if(!NativeSourcePoint313(z,"Shadow",x,y))return nullptr;Plant*result=nullptr;float far=-(std::numeric_limits<float>::max)();Plant*p=nullptr;
 while(z->mBoard->IteratePlants(p)){
  const auto*d=GetNativePlantData(p);if(!d||p->mDead||!p->mIsOnBoard||p->mRow!=z->mRow||!NativeSourcePlantListed41(p))continue;
  bool flying=false,pumpkin=false,pot=false,lily=false,spike=false,nut=false;int level=0;
  if(!GetNativeRemaining269PlantTags(p,flying,pumpkin,pot,lily)||!GetNativeSpecialZombie269PlantTraits(p,spike,nut,level))return nullptr;
  if(flying||spike||d->kind==219||d->kind==976||d->kind==1095||d->kind==3500||d->kind==3501||d->kind==3502)continue;
  float px=0,py=0,bx=0,by=0;if(!p->GetShadowCenter(px,py)||!NativeBoardPointToSource313(z->mBoard,p->mRow,py,px,py,bx,by))return nullptr;
  const float distance=std::abs(bx-x);if(bx<=x&&distance>far){far=distance;result=p;}
 }
 return result;
}
}
bool Paper223Fall41(Zombie*z)
{
 if(!Paper223CanFall41(z))return false;Paper223World41 world(z->mBoard);Paper223Ref41 owner(z);
 auto*s=EditNativeHeavyZombie313B(z);auto*g=EditNativeSourceGraph313(z);if(!s||!g)return false;
 // Source activates its own LosePaper child, sets the genuine trigger/status,
 // then performs conversions. It does not manufacture an armor-fall actor.
 g->parameters.triggers|=FusionSourceGraph313Trigger(Param::LosePaper);s->gold.status=5;
 LawnNet::NetPlaySourceSound284(z->mApp,44,.5f);if(s->paperTurned41)return true;s->paperTurned41=true;
 std::vector<Paper223Ref41>candidates;if(!Paper223Candidates41(z,candidates))return false;
 for(size_t n=candidates.size();n>1;--n){const int index=RandRangeInt(0,int(n)-1);if(index<0||index>=int(n))return false;std::swap(candidates[n-1],candidates[size_t(index)]);}
 if(candidates.size()>30)candidates.erase(candidates.begin()+30,candidates.end());
 for(const auto&ref:candidates){z=owner.Get(world);if(!z)return true;auto*q=ref.Get(world);if(q&&!Paper223Turn41(z,q))return false;}
 z=owner.Get(world);if(!z)return true;s=EditNativeHeavyZombie313B(z);s->paperRest41=30;
 if(s->paperCount41>0&&!z->mMindControlled){--s->paperCount41;s->paperAwait41=true;
  const auto*d=GetNativeSourceZombieData(z);if(d->health<float(z->mBodyMaxHealth/2)){s->paperAwait41=false;return Paper223Revive41(z);}}
 return true;
}
bool Paper223Armor41(Zombie*z,bool first,int damage,int&overflow)
{
 if(!Playing(z)||damage<0)return false;auto*s=EditNativeHeavyZombie313B(z);if(!s)return false;
 if(first&&s->gold.status!=6){overflow=0;return true;}
 int&hp=first?z->mHelmHealth:z->mShieldHealth;const int old=hp;
 if(damage<old){hp-=damage;auto&stage=first?s->gold.firstStage:s->gold.secondStage;stage=uint8_t(Paper223Crack41(hp,first?z->mHelmMaxHealth:z->mShieldMaxHealth));overflow=0;return true;}
 if(!first&&!Paper223CanFall41(z))return false;
 Paper223World41 world(z->mBoard);Paper223Ref41 owner(z);overflow=damage-old;
 if(!first&&!Paper223Fall41(z))return false;z=owner.Get(world);if(!z)return true;
 if(first){z->mHelmHealth=0;z->mHelmType=HELMTYPE_NONE;CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::FirstRemoved);}
 else {z->mShieldHealth=0;z->mShieldType=SHIELDTYPE_NONE;z->mHasObject=false;CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::SecondRemoved);}
 return true;
}
bool Paper223CanCaltrop41(Zombie*z)
{const auto*s=GetNativeHeavyZombie313B(z);return Playing(z)&&Paper223Source41(z)&&s&&s->initialized&&!s->failed&&(s->gold.status!=4||Paper223CanFall41(z));}
bool Paper223Caltrop41(Zombie*z)
{
 if(!Paper223CanCaltrop41(z))return false;auto*s=EditNativeHeavyZombie313B(z);auto*g=EditNativeSourceGraph313(z);if(!s||!g)return false;
 g->parameters.triggers|=FusionSourceGraph313Trigger(Param::Stop);if(s->gold.status!=4)return true;z->mShieldHealth=1;int overflow=0;return Paper223Armor41(z,false,2,overflow);
}
bool Paper223Contacts41(Zombie*z)
{
 if(z->mBoard->mMainCounter&1)return true;Paper223World41 world(z->mBoard);Paper223Ref41 owner(z);std::array<MiasmaPoint41,8>self;uint8_t count=0;bool enabled=false;
 if(!QueryNativeMiasmaRootCollider41(z,self,count,enabled))return false;if(!enabled)return true;const std::span<const MiasmaPoint41>root{self.data(),count};
 struct Hit{uint32_t uid,token;uint16_t net,kind;bool npc;};std::vector<Hit>hits;Plant*p=nullptr;
 while(!z->mMindControlled&&world.b->IteratePlants(p)){
  const auto*d=GetNativePlantData(p);if(!d||p->mDead||!p->mIsOnBoard||!NativeSourcePlantListed41(p))continue;
  std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
  for(const auto&box:boxes){if(!box.enabled||!box.nodeActive)continue;std::array<MiasmaPoint41,4>poly;
   for(unsigned i=0;i<4;++i)poly[i]={box.corners[i][0],box.corners[i][1]};
   if(SourceMine41PolygonsTouch(root,poly))hits.push_back({world.b->mPlants.DataArrayGetID(p),d->instanceToken,p->mNetId,d->kind,false});}}
 Zombie*q=nullptr;while(world.b->IterateZombies(q)){
  const auto*d=GetNativeSourceZombieData(q);if(q==z||q->mDead||!d)continue;std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool active=false;
  if(!QueryNativeMiasmaRootCollider41(q,poly,n,active))return false;if(active&&SourceMine41PolygonsTouch(root,{poly.data(),n}))hits.push_back({world.b->mZombies.DataArrayGetID(q),d->instanceToken,q->mNetId,d->kind,true});}
 for(const auto&ref:hits){z=owner.Get(world);if(!z)return true;const auto*d=GetNativeSourceZombieData(z);const int level=d->sourceLevel41;
  if(ref.npc){q=world.b->mZombies.DataArrayTryToGet(ref.uid);const auto*qd=GetNativeSourceZombieData(q);
   if(!q||q->mDead||!qd||qd->instanceToken!=ref.token||qd->kind!=ref.kind||q->mNetId!=ref.net||q->mRow!=z->mRow||q->mMindControlled==z->mMindControlled)continue;
   const int status=GetNativeFusionZombieStatus(q);if(status==10||status==12)continue;
   if(!ApplyNativeSourceTypedDamage41(q,4,level*20,268,false))return false;continue;}
  p=world.b->mPlants.DataArrayTryToGet(ref.uid);auto*pd=GetNativePlantData(p);if(!p||p->mDead||!pd||pd->instanceToken!=ref.token||pd->kind!=ref.kind||p->mNetId!=ref.net||p->mRow!=z->mRow||z->mMindControlled)continue;
  bool spike=false,nut=false;int defense=0;if(!GetNativeSpecialZombie269PlantTraits(p,spike,nut,defense))return false;if(spike)continue;
  const uint16_t uncrashable[]={39,234,308,309,310,903,913,921,925,945,951,960,980,997,1151,1258,1259,1264,1266,1402,5002};
  const bool hard=std::find(std::begin(uncrashable),std::end(uncrashable),pd->kind)!=std::end(uncrashable)||(pd->sourceDamage41.jigsawMask&(1u<<7))||NativeSource41PotBlocksCrush(p);
  bool protectedByPumpkin=false;Plant*cover=nullptr;while(world.b->IteratePlants(cover))if(!cover->mDead&&cover->mPlantCol==p->mPlantCol&&cover->mRow==p->mRow&&GetNativePlantData(cover)&&GetNativePlantData(cover)->kind==1464){protectedByPumpkin=true;break;}
  if(hard||pd->kind==931||pd->kind==1048||(nut&&defense>=3)){
   if(pd->kind==931||pd->kind==1048){if(!Paper223Caltrop41(z))return false;LawnNet::NetPlaySourceSound284(world.app,77,.5f);}
   z=owner.Get(world);if(!z)return true;p=world.b->mPlants.DataArrayTryToGet(ref.uid);pd=GetNativePlantData(p);if(!p||p->mDead||!pd||pd->instanceToken!=ref.token)continue;
   p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,20);
   if(hard||pd->kind==931||!protectedByPumpkin)ApplyNativeSourcePlantDamage(p,std::bit_cast<int32_t>(uint32_t(level)*500U),20);
   z=owner.Get(world);if(!z)return true;z->mPosX+=float(kFusionBasePixelsX)*(NativeSourceFacingRight41(z)?-1.f:1.f);z->mX=int(z->mPosX);
   LawnNet::NetPlaySourceSound284(world.app,uint16_t(RandRangeInt(72,73)),.5f);
  }else if(!protectedByPumpkin){(void)RandRangeInt(8,9);if(!ApplyNativeSourcePlantCrashed366(p,z))return false;}
 }
 return true;
}
bool Paper223Update41(Zombie*z,NativeHeavyZombie313BState&s)
{
 if(!Playing(z))return true;if(!s.paperStarted41){s.paperStarted41=true;if(!s.paperCountRestored41)s.paperCount41=1;}
 if(s.paperAwait41&&GetNativeSourceZombieData(z)->health<float(z->mBodyMaxHealth/2)){s.paperAwait41=false;return Paper223Revive41(z);}
 if(s.paperAttribute41>0){s.paperAttribute41=(std::max)(0.f,s.paperAttribute41-.01f);if(s.paperAttribute41==0){
  FusionSourceGraph313Parameters current;if(!GetNativeHeavyZombie313BParameters(z,s,GetNativeHeavyZombie313BHooks(),current))return false;
  const float speed=(std::clamp)(current.speed,0.f,1.f);s.paperAttribute41=.1f/(speed*.8f+.2f);
  if(s.gold.status==6){s.gold.attributeCount=std::bit_cast<int32_t>(uint32_t(s.gold.attributeCount)+1U);auto*graph=EditNativeSourceGraph313(z);
   graph->parameters.triggers|=FusionSourceGraph313Trigger(Param::Shoot);if(s.gold.attributeCount>=4&&Paper223Target41(z)){s.gold.attributeCount=0;graph->parameters.triggers|=FusionSourceGraph313Trigger(Param::Shoot2);}}}}
 return Paper223Contacts41(z);
}
bool Paper223Shot41(Zombie*z,bool aimed)
{
 const auto*d=GetNativeSourceZombieData(z);const auto*s=GetNativeHeavyZombie313B(z);if(!d||!s)return false;
 if(aimed){if(z->mMindControlled)return true;auto*p=Paper223Target41(z);if(!p)return true;float x=0,y=0,tx=0,ty=0;
  if(!Node(z,"gun/Shoot2",x,y)||!p->GetShadowCenter(tx,ty))return false;float vx=0,vy=0,gravity=0;
  const float py=float(GetNativeFusionPixelsY(z->mBoard));gravity=14.715f*py*.0001f;
  // Actual nullable flightTime2; target Shadow+.75, solver starts at rawShoot2,
  // whereas SetBullet's actual birth is rawShoot2+1.
  vx=(tx-x)/200.f;vy=(ty-.75f*py-y)/200.f-gravity*100.f;
  auto*shot=SpawnNativeSourcePlanarProjectile(z->mBoard,3,z->mRow,60,x,y-float(GetNativeFusionPixelsY(z->mBoard)),vx,vy,gravity,true,true);
  if(!shot)return false;shot->mShadowY=ty;GetNativeProjectileData(shot)->sourceShootByZombie41=true;LawnNet::NetPlaySourceSound284(z->mApp,uint16_t(RandRangeInt(0,2)),.5f);return true;}
 if(s->gold.status==1||d->beforeDying||GetNativeZombieGarlicData(z)&&GetNativeZombieGarlicData(z)->phase==GarlicActionPhase::Moving)return true;
 float x=0,y=0;if(!Node(z,"Head/paokou3_mid",x,y))return false;
 return CreateNativeSourceNpcCherry41(z,z->mRow,x,y-.1f*float(GetNativeFusionPixelsY(z->mBoard)),300,0)!=nullptr;
}
bool Paper223BeforeDeath41(Zombie*z)
{
 auto*s=EditNativeHeavyZombie313B(z);if(!s)return false;s->paperStarted41=false;s->paperAwait41=false;s->gold.status=1;
 if(!s->gold.pointsCommitted){const auto*d=GetNativeSourceZombieData(z);const float amount=float(int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth+z->mShieldMaxHealth)/12000.f;
  if(!d||!CreditReady(z->mBoard,amount))return false;s->gold.pointsCommitted=true;if(!Credit(z->mBoard,amount))return false;}
 if(!s->gold.deathVisualCommitted){float x=0,y=0;if(!Node(z,"Shadow",x,y))return false;s->gold.deathVisualCommitted=true;
  if(!EmitNativeMoneyItem(z->mBoard,x,y-.6f*float(GetNativeFusionPixelsY(z->mBoard)),34))return false;LawnNet::NetPlaySourceSound284(z->mApp,43,.5f);}
 z->mDroppedLoot=true;return true; // Source DieEvent removes its Event2 listener; no legacy boss rewards.
}
void Paper223DeathObserver41(Zombie*dead)
{
 if(!dead||!IsNativeSourceWorld313(dead->mBoard))return;Paper223World41 world(dead->mBoard);Paper223Victim41 victim(dead);std::vector<uint32_t>order;
 if(!GetNativeSourceZombieBirthOrder313(world.b,order))return;std::vector<Paper223Ref41>listeners;
 for(auto uid:order){auto*z=world.b->mZombies.DataArrayTryToGet(uid);const auto*s=GetNativeHeavyZombie313B(z);if(z&&!z->mDead&&Paper223Source41(z)&&s&&s->paperStarted41)listeners.emplace_back(z);}
 for(auto ref:listeners){if(!world.Same())return;auto*z=ref.Get(world);if(!z)continue;auto*s=EditNativeHeavyZombie313B(z);
  if(s->paperRest41>0&&victim.allowed){if(!Paper223TurnSnapshot41(z,victim)){Failed(world.b,"Source223 Event2 conversion refused");return;}
   if((z=ref.Get(world)))--EditNativeHeavyZombie313B(z)->paperRest41;}}
}
