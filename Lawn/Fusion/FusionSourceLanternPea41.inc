// Source LanternPea and its four real derivatives. Coroutine locals are host
// objects; the existing plant DTO owns charge, Animator bool and shared clocks.
struct SourceLanternPea41Host {
 struct Routine {
  unsigned slot=0;uint8_t state=0;bool charge=false,done=false;
  uint64_t cancellation=0;float timer=.1f;
  NativePoisonRecipient41 zombie;NativePlant41Key plant;
 };
 NativePlant41Key owner,targetPlant;uint64_t cancellation=0;
 std::array<NativePoisonRecipient41,4> targets{};
 std::vector<std::shared_ptr<Routine>> routines;
};
namespace {
bool LanternPea41Plant(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&SourceLanternPea41Kind(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool LanternPea41World(const NativePlant41Key&key)
{
 if(!key.app||key.app->mBoard!=key.board||!key.lifetimeSerial||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial)return false;
 const auto*c=GetNativeContext(key.board);return c&&!c->adventureTeardown&&c->epoch==key.epoch;
}
Plant* LanternPea41Allocated(const NativePlant41Key&key)
{NativePlant41Facts facts;return TryReadNativePlant41(key,facts)?key.board->mPlants.DataArrayTryToGet(key.fullUid):nullptr;}
std::shared_ptr<SourceLanternPea41Host> LanternPea41State(Plant*p)
{
 if(!LanternPea41Plant(p)||!Host(p))return {};NativePlant41Key key;if(!TryBindNativePlant41(p,key))return {};
 auto*c=GetNativeContext(key.board);const auto it=c->sourceLanternPea41.find(key.fullUid);if(it==c->sourceLanternPea41.end())return {};
 auto v=it->second;return v&&v->owner.instanceToken==key.instanceToken&&v->owner.kind==key.kind&&v->owner.epoch==key.epoch&&
  v->owner.lifetimeSerial==key.lifetimeSerial?v:nullptr;
}
bool LanternPea41Bindings(Plant*p)
{
 float x=0,y=0;return LanternPea41Plant(p)&&Host(p)&&!p->mDead&&p->mIsOnBoard&&
  NativeSourcePlantDamage41WorldSupported(p->mBoard)&&NativeSourcePlantShootEvent5Bindings41(p->mBoard)&&
  GetNativeSourcePlantNodePoint(p,SourceLanternPea41MuzzlePath(GetNativePlantData(p)->kind),x,y)&&GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&EnsureNativeProjectileVisuals(p->mBoard,0);
}
bool LanternPea41Active(Plant*p)
{return LanternPea41Bindings(p)&&!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p);}
void LanternPea41Target(Plant*p,const std::shared_ptr<SourceLanternPea41Host>&v,const NativePlant41Key&key)
{
 v->targetPlant=key;auto&ref=GetNativePlantData(p)->sourceTargetPlant41;ref={};
 if(auto*q=LanternPea41Allocated(key))ref={q->mNetId,key.instanceToken};
}
bool LanternPea41CheckPlant(Plant*p,Plant*q)
{return q&&q->mPlantCol>p->mPlantCol+1&&q->mRow==p->mRow;}
bool LanternPea41CheckZombie(Plant*p,Zombie*z)
{
 if(!z||!GetNativeSourceZombieData(z)||z->mMindControlled||z->mRow!=p->mRow||
  !ShooterGroup41Land(GetNativeFusionZombieStatus(z))||NativeSourceDeathIgnoresGarlic313(z))return false;
 // Source tests Unity col != null; a disabled collider remains a valid target.
 float unusedX=0,unusedY=0;if(!QueryNativeSourceZombieColliderCenter41(z,unusedX,unusedY))return false;
 float x=0,y=0,zx=0,zy=0;if(!GetNativeSourcePlantNodePoint(p,SourceLanternPea41MuzzlePath(GetNativePlantData(p)->kind),x,y)||!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return false;
 const float right=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
 return zx<right&&zx>x;
}
bool LanternPea41SameZombie(const NativePoisonRecipient41&a,const NativePoisonRecipient41&b)
{return a.localUID&&a.localUID==b.localUID&&a.instanceToken==b.instanceToken&&a.epoch==b.epoch&&a.lifetimeSerial==b.lifetimeSerial;}
NativePoisonRecipient41 LanternPea41Nearest(Plant*p,const SourceLanternPea41Host&v,unsigned slot)
{
 NativePoisonRecipient41 result;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,SourceLanternPea41MuzzlePath(GetNativePlantData(p)->kind),x,y))return result;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return result;double best=std::numeric_limits<double>::infinity();
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!LanternPea41CheckZombie(p,z))continue;
  NativePoisonRecipient41 key;if(!CaptureNativePoisonRecipient41(z,key))continue;bool used=false;
  for(unsigned i=0;i<SourceLanternPea41TargetCount(v.owner.kind);++i)if(i!=slot&&LanternPea41SameZombie(v.targets[i],key)){used=true;break;}
  if(used)continue;float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"",zx,zy))continue;
  // Existing native XY/birth-order projection, not a Unity Z-distance claim.
  const double dx=(zx-x)/kFusionBasePixelsX,dy=(zy-y)/GetNativeFusionPixelsY(p->mBoard),distance=dx*dx+dy*dy;
  if(distance<best){best=distance;result=key;}
 }return result;
}
bool LanternPea41HasAny(const SourceLanternPea41Host&v)
{for(unsigned i=0;i<SourceLanternPea41TargetCount(v.owner.kind);++i)if(ResolveNativePoisonRecipient41(v.targets[i]))return true;return false;}
bool LanternPea41Shootable(Plant*p,const std::shared_ptr<SourceLanternPea41Host>&v)
{
 if(LanternPea41CheckPlant(p,LanternPea41Allocated(v->targetPlant)))return true;
 for(int col=p->mPlantCol+2;col<p->mBoard->GetColumnCount();++col){
  std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,col,p->mRow,cell))return false;
  NativePlant41Key target;for(auto key:cell)if((key.kind==1382||key.kind==984)&&LanternPea41Allocated(key)){target=key;break;}
  LanternPea41Target(p,v,target);if(target.fullUid)return true;
 }
 // Actual Plant.Shootable: own SearchZombie, then SearchBoss, then GoldMagnet.
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order)if(LanternPea41CheckZombie(p,p->mBoard->mZombies.DataArrayTryToGet(uid)))return true;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(z&&d&&(d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;}
 return NativeGoldMagnet269CanTrigger(p);
}
bool LanternPea41AssignAttribute(Plant*p,float seconds)
{
 auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,seconds,next))return false;d->sourceAttribute41=next;return true;
}
void LanternPea41End(const std::shared_ptr<SourceLanternPea41Host>&v)
{
 if(auto*p=LanternPea41Allocated(v->owner)){
  auto*d=GetNativePlantData(p);d->sourceAttack41.timeline.shootQueued=false;
  (void)LanternPea41AssignAttribute(p,(std::min)(d->sourceAttribute41.remaining,.15f));
 }
 v->targets={}; // EndShoot does not StopAllCoroutines or erase their locals.
}
int LanternPea41I32(uint32_t value)
{return value&0x80000000u?int(int64_t(value)-0x100000000LL):int(value);}
int LanternPea41F32I32(float value)
{return std::isfinite(value)&&value>=-2147483648.f&&value<2147483648.f?int(value):(std::numeric_limits<int>::min)();}
int LanternPea41Spend(Plant*p,int raw)
{
 auto*d=GetNativePlantData(p);if(d->sourceAttributeCount41<=1)return raw;
 const uint32_t spent=uint32_t(d->sourceAttributeCount41)/10u+1u;d->sourceAttributeCount41=LanternPea41I32(uint32_t(d->sourceAttributeCount41)-spent);
 // UpdateText is presentation-only; the integer writer is canonical.
 return LanternPea41I32(uint32_t(raw)+spent*uint32_t(raw));
}
bool LanternPea41Action(const std::shared_ptr<SourceLanternPea41Host>&v,const NativePoisonRecipient41&victim,int raw)
{
 auto*p=LanternPea41Allocated(v->owner);auto*z=ResolveNativePoisonRecipient41(victim);if(!p||!z)return true;
 Shooter33Owner41 owner(p);const int originalRaw=raw;
 if(v->owner.kind==984){
  (void)SetNativeSourcePortaled41(z,1.5f);if(!owner.World()||!(p=owner.P(false)))return true;
  std::vector<NativePlant41Key> banks;
  for(int col=p->mPlantCol-1;col<=p->mPlantCol+1;++col)for(int row=p->mRow-1;row<=p->mRow+1;++row){
   if(!p->mBoard->IsValidGridCell(col,row))continue;std::vector<NativePlant41Key> cell;
   if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,col,row,cell))return false;banks.insert(banks.end(),cell.begin(),cell.end());}
  for(auto key:banks){if(!owner.World())return true;auto*q=LanternPea41Allocated(key);if(!q)continue;auto*qd=GetNativePlantData(q);
   const int count=qd->sourceAttributeCount41;if(count<=0||count>10000||key.kind!=949&&key.kind!=982)continue;
   const uint32_t spent=uint32_t(count)/10u+1u;
   if(key.kind==949){
    z=ResolveNativePoisonRecipient41(victim);if(!z)continue;(void)AddNativeColdLevel(z,int(spent),0,true);
    if(!owner.World())return true;if((z=ResolveNativePoisonRecipient41(victim)))(void)ApplyNativeColdSlowFor41(z,100,0,true);
    if(!owner.World())return true;float x=0,y=0;if((z=ResolveNativePoisonRecipient41(victim))&&QueryNativeSourceZombieShadowAllocated41(victim,x,y)){
     y-=.7f*float(GetNativeFusionPixelsY(v->owner.board));const int bomb=LanternPea41F32I32(float(originalRaw)*.5f);
     (void)ApplyNativeSourceCherry269ExplosionAt(v->owner.board,x,y,z->mRow,2,984,bomb,false,nullptr,1.f,1);
    }
    if(!owner.World())return true;LawnNet::NetPlaySourceSound284(v->owner.app,70,.5f,1.f);
    // Source Particle27 is retained as a deferred cosmetic tail, never aliased.
   }else{
    float amplification=0;if(!GetNativeSourceGoldPlantern982Amplification41(q,amplification))return false;
    const int product=LanternPea41I32(spent*uint32_t(originalRaw));
    raw=LanternPea41I32(uint32_t(raw)+uint32_t(LanternPea41F32I32(float(product)*.01f*amplification)));
   }
   if(!owner.World())return true;if((q=LanternPea41Allocated(key))){qd=GetNativePlantData(q);qd->sourceAttributeCount41=LanternPea41I32(uint32_t(qd->sourceAttributeCount41)-spent);}
  }
 }
 if(!owner.World())return true;
 if((z=ResolveNativePoisonRecipient41(victim))&&CanApplyNativeSourceTypedDamage41(z,1,raw,v->owner.kind,false))
  (void)ApplyNativeSourceTypedDamage41(z,1,raw,v->owner.kind,false);
 return true;
}
bool LanternPea41Step(const std::shared_ptr<SourceLanternPea41Host>&v,const std::shared_ptr<SourceLanternPea41Host::Routine>&r)
{
 auto*p=LanternPea41Allocated(v->owner);if(r->done||r->cancellation!=v->cancellation||!p||p->mDead){r->done=true;return true;}
 if(r->charge){
  auto*q=LanternPea41Allocated(r->plant);if(!LanternPea41CheckPlant(p,q)){LanternPea41End(v);r->done=true;return true;}
  r->timer-=.01f;r->timer-=.01f*GetNativeSourceAttackSpeedFactor41(p); // Two real source deltaTime deductions.
  if(r->timer<0){
   auto*d=GetNativePlantData(p);const int base=d->sourceAttack41.damage;float raw=float(base);
   if(d->sourceAttributeCount41>1){const uint32_t spent=uint32_t(d->sourceAttributeCount41)/10u+1u;
    d->sourceAttributeCount41=LanternPea41I32(uint32_t(d->sourceAttributeCount41)-spent);raw+=float(LanternPea41I32(spent*uint32_t(base)));}
   auto*qd=GetNativePlantData(q);const int add=LanternPea41F32I32(float(SourceLanternPea41TargetCount(v->owner.kind))*raw*.1f);
   qd->sourceAttributeCount41=(std::min)(1000,LanternPea41I32(uint32_t(qd->sourceAttributeCount41)+uint32_t(add)));r->timer=.2f;
  }return true;
 }
 if(r->state==0){r->zombie=LanternPea41Nearest(p,*v,r->slot);v->targets[r->slot]=r->zombie;r->state=1;}
 else if(r->state==2){ // Resume after the retarget yield, then HasAnyTarget's independent yield.
  if(LanternPea41HasAny(*v)){r->state=3;return true;}LanternPea41End(v);r->done=true;return true;
 }
 auto*z=ResolveNativePoisonRecipient41(r->zombie);
 if(LanternPea41CheckZombie(p,z)){
  r->timer-=.01f*GetNativeSourceAttackSpeedFactor41(p);
  if(r->timer<0){const int raw=LanternPea41Spend(p,GetNativePlantData(p)->sourceAttack41.damage);
   if(!LanternPea41Action(v,r->zombie,raw))return false;
   if(LanternPea41World(v->owner))LawnNet::NetPlaySourceSound284(v->owner.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
   r->timer=.2f;
  }r->state=1;return true;
 }
 v->targets[r->slot]=LanternPea41Nearest(p,*v,r->slot);
 if(ResolveNativePoisonRecipient41(v->targets[r->slot])){r->zombie=v->targets[r->slot];r->state=2;return true;}
 if(LanternPea41HasAny(*v)){r->state=3;return true;}LanternPea41End(v);r->done=true;return true;
}
bool LanternPea41Start(Plant*p)
{
 auto v=LanternPea41State(p);if(!v)return false;
 if(LanternPea41Allocated(v->targetPlant)){
  auto r=std::make_shared<SourceLanternPea41Host::Routine>();r->charge=true;r->plant=v->targetPlant;r->cancellation=v->cancellation;v->routines.push_back(r);
  return LanternPea41Step(v,r);
 }
 for(unsigned i=0;i<SourceLanternPea41TargetCount(v->owner.kind);++i){
  auto r=std::make_shared<SourceLanternPea41Host::Routine>();r->slot=i;r->cancellation=v->cancellation;v->routines.push_back(r);
  if(!LanternPea41Step(v,r))return false;if(!LanternPea41Allocated(v->owner))return true;
 }return true;
}
bool LanternPea41Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{return event!=FusionSourceGraph313Event::PlantStartShooting41||LanternPea41Start(p);}
bool LanternPea41Attribute(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;int light=0;if(!GetNativeSourcePlantLight31641(p,light)||!LanternPea41AssignAttribute(p,.5f))return false;
 const int add=LanternPea41F32I32(float(light));auto*d=GetNativePlantData(p);
 d->sourceAttributeCount41=(std::min)(1000,LanternPea41I32(uint32_t(d->sourceAttributeCount41)+uint32_t(add)));return true;
}
Projectile* LanternPea41Shoot1(Plant*p)
{
 if(!LanternPea41Bindings(p))return nullptr;Shooter33Owner41 owner(p);float x=0,y=0;int raw=0;
 if(!GetNativeSourcePlantNodePoint(p,SourceLanternPea41MuzzlePath(GetNativePlantData(p)->kind),x,y)||!GetNativeSourceAttackDamage41(p,raw))return nullptr;
 NativeProjectileData shot;shot.kind=0;shot.damage=raw;
 if(!PrepareNativeProjectileSource41(shot,owner.key.kind,0)||!MarkNativeSourceCapturedAttack41(shot,p)||!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,MOTION_STRAIGHT))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=MOTION_STRAIGHT;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mVelZ=q->mAccZ=0;
 q->mVelX=float(6*kFusionBasePixelsX*.01);q->mVelY=0;q->mShadowY=y+float(.7*GetNativeFusionPixelsY(p->mBoard));q->mRotation=q->mRotationSpeed=0;
 q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}
 if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return q;
}
bool LanternPea41AnimShoot(Plant*p,Projectile*&returned)
{
 returned=nullptr;if(!LanternPea41Bindings(p))return false;Shooter33Owner41 owner(p);auto*d=GetNativePlantData(p);auto parent=d->sourceAttack41.parent;
 SourceShooterParent41Plan plan;if(!TrySourceShooterParent41(parent,false,false,false,true,plan))return false;d->sourceAttack41.parent=parent;
 if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;
 if((p=owner.P()))returned=LanternPea41Shoot1(p);return true;
}
bool InitializeLanternPea41(Plant*p)
{
 if(!LanternPea41Bindings(p))return false;auto*d=GetNativePlantData(p);const float interval=d->kind==984?.5f:1.5f;
 const float speed=RandRangeFloat(.9f,1.1f),countdown=interval*RandRangeFloat(.2f,.8f);
 // CreatePlant.SetPlant final write follows Awake/TryBeActive (ISIL777-795).
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,countdown)||!InitializeNativeSourcePlantLight31641(p))return false;
 d=GetNativePlantData(p);d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->sourceAttribute41={true,.5f,-1,0,false,0};d->sourceAttributeCount41=0;d->sourceTargetPlant41={};
 d->animationSpeed=speed;d->idleSeconds=0;d->shootSeconds=-1;d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=0;d->damageStage=0;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;
 auto v=std::make_shared<SourceLanternPea41Host>();if(!TryBindNativePlant41(p,v->owner))return false;
 GetNativeContext(p->mBoard)->sourceLanternPea41[v->owner.fullUid]=v;return true;
}
bool UpdateLanternPea41(Plant*p)
{
 if(!LanternPea41Plant(p))return false;if(!Host(p)||p->mDead)return true;auto v=LanternPea41State(p);if(!v)return true;
 Shooter33Owner41 owner(p);const auto pending=v->routines;
 const bool active=LanternPea41Active(p);if(!StepNativeSourceAttack41(p,.01f,1.f,false))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,LanternPea41Attribute);if(!(p=owner.P()))return true;
 if(active){auto*d=GetNativePlantData(p);
  if(!(p->mBoard->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;
   if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
   if(direct){Projectile*q=nullptr;if(!LanternPea41AnimShoot(p,q))return true;}if(!(p=owner.P()))return true;d=GetNativePlantData(p);
   if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
  auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
  if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);if(!s.timeline.shootQueued)s.timeline.shootQueued=LanternPea41Shootable(p,v);}
  (void)AdvanceNativeSourcePlantGraph41(v->owner,*FindSourceLanternPea41Profile(v->owner.kind),.01f,false,LanternPea41Event);
 }
 // Newly started coroutines already ran their first MoveNext at StartShoot.
 // Resume only those which were waiting at the start of this native frame.
 for(const auto&r:pending){if(!owner.P())break;if(!LanternPea41Step(v,r))return true;}
 std::erase_if(v->routines,[](const auto&r){return r->done;});return true;
}
bool LanternPea41Click(Plant*p)
{
 auto v=LanternPea41State(p);if(!v)return false;LanternPea41End(v);++v->cancellation;v->routines.clear();
 return LanternPea41AssignAttribute(p,(std::min)(GetNativePlantData(p)->sourceAttribute41.remaining,.1f));
}
}
bool IsNativeSourceLanternPea41(const Plant*p){return LanternPea41Plant(p);}
bool CanActivateNativeSourceLanternPea41(const Plant*p)
{return p&&LanternPea41Plant(p)&&GetNativePlantData(p)->kind!=984&&p->mApp&&p->mApp->mBoard==p->mBoard&&
 !p->mDead&&p->mIsOnBoard&&GetNativePlantData(p)->sourceAttack41.timeline.ready;}
bool ClickNativeSourceLanternPea41(Plant*p)
{return CanActivateNativeSourceLanternPea41(p)&&LanternPea41Bindings(p)&&LanternPea41Click(p);}
bool CanAimNativeSourceLanternSplit984_41(const Plant*p)
{return p&&LanternPea41Plant(p)&&GetNativePlantData(p)->kind==984&&p->mApp&&p->mApp->mBoard==p->mBoard&&
 !p->mDead&&p->mIsOnBoard&&GetNativePlantData(p)->sourceAttack41.timeline.ready;}
bool AimNativeSourceLanternSplit984_41(Plant*p,int column,int row)
{
 if(!CanAimNativeSourceLanternSplit984_41(p)||!LanternPea41Bindings(p)||!p->mBoard->IsValidGridCell(column,row))return false;auto v=LanternPea41State(p);if(!v)return false;
 std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,column,row,cell))return false;
 for(auto key:cell)if((key.kind==949||key.kind==982||key.kind==984)&&LanternPea41CheckPlant(p,LanternPea41Allocated(key))){
  LanternPea41Target(p,v,key);if(!LanternPea41Click(p))return false;
 }return true; // Actual foreach has no break: the last eligible cell occupant wins.
}
void NativeSourceLanternPea41Removing(Plant*p)
{
 if(auto v=LanternPea41State(p)){++v->cancellation;v->routines.clear();v->targets={};}
}
bool GetNativeSourceLanternPea41Pose(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!LanternPea41Plant(p))return false;const auto*d=GetNativePlantData(p);const auto&profile=*FindSourceLanternPea41Profile(d->kind);const auto&t=d->sourceAttack41.timeline;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,false))return false;const auto input=SourcePlantGraph41Input(profile,t,d->animationSpeed);
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&time){
  const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=clip.nativeTrack;
  const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));time=rate>0?float((double(loops)*clip.duration+seconds)/rate):0;
 };out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
