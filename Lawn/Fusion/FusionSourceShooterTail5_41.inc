// Shieldshroom43 and HurricaneBlover1420 source own methods. Physics queries
// use actual native root colliders and full-generation continuations.
namespace {
bool ShooterTail5Plant41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceShooterTail5Kind41(d->kind);}
bool ShooterTail5Bindings41(Plant*p)
{
 if(!ShooterTail5Plant41(p)||!Host(p)||p->mDead||!p->mIsOnBoard||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 float x=0,y=0;return GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&LawnNet::NetSourceSound284Ready(p->mApp,SourceShield43Family41(GetNativePlantData(p)->kind)?64:87);
}
bool Shield43Query41(Plant*p,bool shield,std::vector<NativePoisonRecipient41>&out)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 const float py=float(GetNativeFusionPixelsY(p->mBoard)),length=(shield?2.7f:1.35f)*float(kFusionBasePixelsX);
 const std::array<MiasmaPoint41,4> box={MiasmaPoint41{x,y-1.5f*py},MiasmaPoint41{x+length,y-1.5f*py},MiasmaPoint41{x+length,y+1.5f*py},MiasmaPoint41{x,y+1.5f*py}};
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;const auto*c=GetNativeContext(p->mBoard);
 if(!c||!c->zombieVisuals)return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>shape{};uint8_t count=0;bool enabled=false;
  if(!c->zombieVisuals->MiasmaRootCollider41(z,shape,count,enabled,true))return false;
  if(!enabled||count<3||!SourceMine41PolygonsTouch({box.data(),box.size()},{shape.data(),count}))continue;
  NativePoisonRecipient41 key;if(!CaptureNativePoisonRecipient41(z,key))return false;out.push_back(key);
 }return true;
}
bool Shield43Search41(Plant*p)
{
 std::vector<NativePoisonRecipient41>query;if(!Shield43Query41(p,false,query))return false;
 for(const auto&key:query)if(auto*z=ResolveNativePoisonRecipient41(key);z&&!z->mDead&&z->mRow==p->mRow&&ShooterGroup41Land(GetNativeFusionZombieStatus(z)))return true;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(z&&!z->mDead&&d&&(d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;}
 return NativeGoldMagnet269CanTrigger(p); // Actual inherited Plant.Shootable fallback.
}
bool Shield43Strike41(Plant*p,bool shield)
{
 Shooter33Owner41 owner(p);std::vector<NativePoisonRecipient41>query;if(!Shield43Query41(p,shield,query))return false;bool hit=false;
 for(const auto&key:query){p=owner.P(false);auto*z=ResolveNativePoisonRecipient41(key);if(!p)return true;
  if(!z||z->mDead||z->mRow!=p->mRow||!ShooterGroup41Land(GetNativeFusionZombieStatus(z)))continue;
  if(!CanApplyNativeSourceKnockBackAllocated41(key,1))return false;
  (void)ApplyNativeSourceKnockBackAllocated41(key,shield?2.f:.3f,1);p=owner.P(false);z=ResolveNativePoisonRecipient41(key);if(!p||!z)return true;
  const auto*d=GetNativePlantData(p);const int raw=d->sourceAttack41.damage;const uint16_t report=d->kind;
  if(!CanApplyNativeSourceTypedDamage41(z,14,raw,report,false))return false;
  (void)ApplyNativeSourceTypedDamage41(z,14,raw,report,false);if(!owner.World())return true;hit=true;
  if(!shield&&report==1470)LawnNet::NetPlaySourceSound284(owner.key.app,64,.5f,1.f);
  p=owner.P(false);z=ResolveNativePoisonRecipient41(key);if(!p)return true;
  if(z&&report==1470&&GetNativePlantData(p)->sourceAttributeCount41>0){
   if(shield)(void)ApplyNativeColdFreeze(z,400,1);
   else {(void)ApplyNativeColdSlowFor41(z,1500,1);if(!owner.World())return true;
    z=ResolveNativePoisonRecipient41(key);if(z)(void)AddNativeColdLevel(z,10,1,true);}
   if(!owner.World())return true;
  }
  if(shield){p=owner.P(false);z=ResolveNativePoisonRecipient41(key);if(!p)return true;
   if(z&&NativeSourceSignalRecipient41(key.kind,true)&&!HasNativeSourceBreakdown41(z)){
    if(!CanApplyNativeSourceSignalBreakdown41(z,p->mPlantCol,p->mRow,true))return false;
    (void)ApplyNativeSourceSignalBreakdown41(z,p->mPlantCol,p->mRow,true);if(!owner.World())return true;
   }
  }else break; // Actual Shoot1 stops at the first qualifying collider.
 }
 if(hit&&owner.World()&&(shield||owner.key.kind!=1470))LawnNet::NetPlaySourceSound284(owner.key.app,64,.5f,1.f);
 // Both own Shoot1 methods stop after the first qualifying collider. The
 // water override debits once after that hit (or after an empty query).
 if(!shield)if(auto*q=owner.P(false);q&&GetNativePlantData(q)->kind==1470){auto*d=GetNativePlantData(q);d->sourceAttributeCount41=SourceWaterShield1470Energy41(d->sourceAttributeCount41,-1);}
 return true;
}
bool Hurricane1420Blow41(Plant*p)
{
 Shooter33Owner41 owner(p);std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 std::vector<NativePoisonRecipient41>victims;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead||z->mMindControlled||GetNativeFusionZombieStatus(z)!=10)continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref)||!CanAttachNativeSourceBlow41(z))return false;victims.push_back(ref);}
 for(const auto&ref:victims){auto*z=ResolveNativePoisonRecipient41(ref);if(z&&!z->mDead)(void)AttachNativeSourceBlow41(z);if(!owner.World())return true;}
 // Existing native Fog.BlowAway receiver; ordinary source fog lasts30seconds.
 if(owner.World()&&owner.key.board->mBackground==BACKGROUND_4_FOG)owner.key.board->mFogBlownCountDown=3000;return true;
}
bool Hurricane1420Update41(Plant*p)
{
 Shooter33Owner41 owner(p);float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 struct Victim{NativePoisonRecipient41 ref;float x;};std::vector<Victim>targets;std::vector<uint32_t>order;
 if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead||z->mMindControlled||z->mRow!=p->mRow||GetNativeFusionZombieStatus(z)==12)continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return false;
  if(p->mBoard->PixelToGridX(int(zx),int(zy))<p->mPlantCol)continue;NativePoisonRecipient41 ref;
  if(!CaptureNativePoisonRecipient41(z,ref))return false;targets.push_back({ref,zx});
 }
 std::stable_sort(targets.begin(),targets.end(),[](const auto&a,const auto&b){return a.x<b.x;});
 if(targets.size()>3)targets.resize(3);
 for(const auto&target:targets){auto*z=ResolveNativePoisonRecipient41(target.ref);if(!z||z->mDead)continue;
  float force=GetNativeFusionZombieStatus(z)==10?2.f:1.f;
  if(const auto*a=GetNativeZombieActionData(z);a&&a->launch41.active)force*=3.f;
  // Launch's existing native horizontal blocker already zeroes ordinary
  // motion; this separate real virtual KnockBack remains an allowed impulse.
  if(SourceHurricane1420Heavy41(target.ref.kind))force*=.33f;
  if(!CanApplyNativeSourceKnockBackAllocated41(target.ref,1))return false;
  (void)ApplyNativeSourceKnockBackAllocated41(target.ref,.02f*force,1);if(!owner.World())return true;
 }return true;
}
bool Hurricane1420Search41(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 const float right=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d)continue;
  const int status=GetNativeFusionZombieStatus(z);if((d->kind==44||d->kind==46)&&status!=21)return true;
  if(z->mRow!=p->mRow||!(FusionPlantSearchUniqueZombieAllowed(status,z->mMindControlled,d->beforeDying)||status==10))continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return false;if(zx>x&&zx<right)return true;
 }return NativeGoldMagnet269CanTrigger(p);
}
bool ShooterTail5AnimShoot41(Plant*p,Projectile*&returned)
{
 returned=nullptr;if(!ShooterTail5Bindings41(p))return false;Shooter33Owner41 owner(p);
 auto parent=GetNativePlantData(p)->sourceAttack41.parent;SourceShooterParent41Plan plan;
 if(!TrySourceShooterParent41(parent,false,false,false,true,plan))return false;GetNativePlantData(p)->sourceAttack41.parent=parent;
 if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;p=owner.P();if(!p)return true;
 // Source1420 serialized shoot==null: inherited Shooter.Shoot1 aborts before
 // factory creation. Preserve its real OnShoot/Event5 prefix and no projectile
 // at this native receiver boundary; never invent a fallback muzzle/bullet.
 return GetNativePlantData(p)->kind==1420||Shield43Strike41(p,false);
}
bool ShooterTail5Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 auto*d=GetNativePlantData(p);
 switch(event){
 case FusionSourceGraph313Event::PlantAnimShield41:return SourceShield43Family41(d->kind)&&Shield43Strike41(p,true);
 case FusionSourceGraph313Event::PlantAnimShoot41:{Projectile*q=nullptr;return ShooterTail5AnimShoot41(p,q);}
 case FusionSourceGraph313Event::PlantAnimStartBlow41:{
  if(d->kind!=1420)return false;d->batchMode=25;LawnNet::NetPlaySourceSound284(p->mApp,87,.5f,1.f);
  if(d->batchBagCount)return true;d->batchBagCount=1;return Hurricane1420Blow41(p);}
 case FusionSourceGraph313Event::PlantAnimEndBlow41:if(d->kind!=1420)return false;d->batchMode=0;return true;
 default:return false;
 }
}
bool InitializeShooterTail5_41(Plant*p)
{
 if(!ShooterTail5Bindings41(p))return false;const auto kind=GetNativePlantData(p)->kind;const float interval=SourceShield43Family41(kind)?1.5f:3.f;
 float origin=1,initial=0;
 if(SourceShield43Family41(kind)){
  origin=RandRangeFloat(.9f,1.1f); // Actual Plant.Awake originSpeed+372.
  (void)RandRangeFloat(.9f,1.1f); // 455A00 writes transient thePlantSpeed+348;
  // the admitted native first Fixed step copies origin before gameplay.
  if(interval!=0)initial=interval*RandRangeFloat(.2f,.8f);
 }else {initial=interval*RandRangeFloat(.2f,.8f);origin=RandRangeFloat(.9f,1.1f);}
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,initial))return false;
 auto*d=GetNativePlantData(p);d->animationSpeed=origin;d->idleSeconds=0;d->shootSeconds=-1;d->damageStage=0;
 d->batchMode=SourceShield43Family41(kind)?25:0;d->batchBagCount=d->batchRageTicks=d->batchShotCount=d->sourceAttributeCount41=0;d->sourceAttribute41={};
 auto&t=d->sourceAttack41.timeline;t.ready=true;t.phase=SourceShield43Family41(kind)?SourceAttackPhase41::ShooterShoot:SourceAttackPhase41::ShooterEmpty;
 if(SourceShield43Family41(kind)){d->sourceDirectShooterTail8_41.shieldAwarded43=false;Shooter33Owner41 owner(p);SourceDelayedAction41 a;
  a.kind=SourceDelayedAction41Kind::Shield43Intro;a.remaining=1.5f;a.initialNativeTick=p->mBoard->mMainCounter;a.epoch=owner.key.epoch;a.lifetimeSerial=owner.key.lifetimeSerial;
  a.ownerFullUid=owner.key.fullUid;a.ownerToken=owner.key.instanceToken;a.ownerNetId=p->mNetId;a.capturedReport=kind;
  if(!SourceDelayedAction41Valid(a))return false;GetNativeContext(p->mBoard)->sourceDelayedActions41.push_back(a);}
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool UpdateShooterTail5_41(Plant*p)
{
 if(!ShooterTail5Plant41(p))return false;if(!Host(p)||p->mDead)return true;auto*d=GetNativePlantData(p);const auto kind=d->kind;
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter)return true;
 if(!StepNativeSourceAttack41(p,.01f,1,false)||!ShooterTail5Bindings41(p)||p->mIsAsleep||p->mSquished||NativePlantDisabled363(p))return true;
 Shooter33Owner41 owner(p);
 if(!(p->mBoard->mMainCounter&1)){
  if(kind==1420&&d->batchMode==25&&!Hurricane1420Update41(p))return true;p=owner.P();if(!p)return true;d=GetNativePlantData(p);
  auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!ShooterTail5AnimShoot41(p,q))return true;}p=owner.P();if(!p)return true;d=GetNativePlantData(p);
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;
 }
 d->sourceAttack41.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(d->sourceAttack41.countdown<0){d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);
  if(SourceShield43Family41(kind)?Shield43Search41(p):Hurricane1420Search41(p))d->sourceAttack41.timeline.shootQueued=true;}
 (void)AdvanceNativeSourcePlantGraph41(owner.key,*FindSourceShooterTail5Profile41(kind),.01f,false,ShooterTail5Event41);return true;
}
}
bool IsNativeSourceShooterTail5_41(const Plant*p){return ShooterTail5Plant41(p);}
bool NativeSourceShield43Guarding41(const Plant*p)
{const auto*d=GetNativePlantData(p);return p&&!p->mDead&&d&&SourceShield43Family41(d->kind)&&FusionUsesSource41Plant(d->kind)&&d->batchMode==25;}
bool NativeSourceShield43Counter41(Plant*p,Zombie*maker)
{
 if(!NativeSourceShield43Guarding41(p)||!maker)return true;const auto*d=GetNativeSourceZombieData(maker);
 if(!d||p->mBoard!=maker->mBoard||!NativeSourceSignalRecipient41(d->kind,true)||HasNativeSourceBreakdown41(maker))return true;
 return CanApplyNativeSourceSignalBreakdown41(maker,p->mPlantCol,p->mRow,true)&&ApplyNativeSourceSignalBreakdown41(maker,p->mPlantCol,p->mRow,true);
}
void NativeSourceShield43IntroOver41(Plant*p)
{if(const auto*d=GetNativePlantData(p);d&&SourceShield43Family41(d->kind)&&FusionUsesSource41Plant(d->kind))GetNativePlantData(p)->batchMode=0;}
bool RestoreNativeSourceShooterTail5Clock41(Plant*p)
{if(!ShooterTail5Plant41(p)||!Host(p)||p->mDead)return false;auto&s=GetNativePlantData(p)->sourceAttack41;s.countdown=s.interval;return true;}
bool GetNativeSourceShooterTail5Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!ShooterTail5Plant41(p)||!d->sourceAttack41.timeline.ready)return false;
 const auto&profile=*FindSourceShooterTail5Profile41(d->kind);const auto&t=d->sourceAttack41.timeline;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,false))return false;FusionSourceGraph313Parameters input;
 if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;
  const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));time=name&&rate>0?float((double(loops)*s.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}

bool ChargeNativeSourceWaterShield1470_41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1470||!FusionUsesSource41Plant(1470)||!Host(p))return false;
 GetNativePlantData(p)->sourceAttributeCount41=SourceWaterShield1470Energy41(d->sourceAttributeCount41,1);return true;
}
void InfluenceNativeSourceWaterShield1470ByIce41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1470||!FusionUsesSource41Plant(1470)||!Host(p))return;
 GetNativePlantData(p)->sourceAttributeCount41=SourceWaterShield1470Energy41(d->sourceAttributeCount41,15);
}
