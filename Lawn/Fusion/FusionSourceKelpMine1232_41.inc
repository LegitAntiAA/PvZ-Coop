// KelpMine_land4E1870/4E1BF0/4E1D40/4E1E80. Invoke is owner-bound, not an animation event.
namespace {
bool KelpMine1232Owned41(const Plant*p)
{const auto*d=GetNativePlantData(p);return p&&d&&d->kind==1232&&FusionUsesSource41Plant(1232);}
Zombie* KelpMine1232Target41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||!d->waterTargetId||!d->waterTargetToken)return nullptr;
 auto*z=p->mBoard->mZombies.DataArrayTryToGet(d->waterTargetToken);
 return z&&z->mNetId==d->waterTargetId?z:nullptr; // DataArray UID includes the full allocation generation.
}
bool KelpMine1232Invoke41(Plant*p,uint8_t index,float delay)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;SourceDelayedAction41 a;
 a.kind=SourceDelayedAction41Kind::KelpMineInvoke1232_41;a.remaining=delay;a.index=index;
 a.initialNativeTick=key.board->mMainCounter;a.epoch=key.epoch;a.lifetimeSerial=key.lifetimeSerial;
 a.ownerFullUid=key.fullUid;a.ownerToken=key.instanceToken;a.ownerNetId=p->mNetId;a.capturedReport=1232;
 if(!SourceDelayedAction41Valid(a))return false;GetNativeContext(key.board)->sourceDelayedActions41.push_back(a);return true;
}
bool KelpMine1232Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 auto*d=GetNativePlantData(p);
 if(event==FusionSourceGraph313Event::PlantStartRise41){d->sourceKelpMine1232_41.invincible=true;LawnNet::NetPlaySourceSound284(p->mApp,48,.5f,1.f);return KelpMine1232Invoke41(p,0,0);}
 if(event==FusionSourceGraph313Event::PlantRiseOver41){d->sourceKelpMine1232_41.isAready=true;p->mState=STATE_POTATO_ARMED;return true;}
 return event==FusionSourceGraph313Event::PlantAnimMeshed41; // Actual inherited orphan receiver.
}
bool KelpMine1232Attribute41(const NativePlant41Key&key)
{auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;GetNativePlantData(p)->sourceAttack41.timeline.shootQueued=true;return true;}
bool KelpMine1232Initialize41(Plant*p)
{
 auto*d=GetNativePlantData(p);d->sourceAttribute41={true,RandRangeFloat(14.f,16.f),-1.f,0.f,false,0};
 d->sourceAttributeCount41=0;d->sourceFurnace41={};d->sourceKelpMine1232_41={};d->sourceKelpMine1232_41.ready=true;
 auto&a=d->sourceAttack41;a.countdown=a.interval*RandRangeFloat(.2f,.8f);a.timeline.ready=true;a.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchMode=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;d->damageStage=0;
 d->productionTicks=d->pendingProductionTicks=0;d->waterTargetId=0;d->waterTargetToken=0;
 d->shootSeconds=-1;d->idleSeconds=0;p->mTargetZombieID=ZOMBIEID_NULL;p->mState=STATE_NOTREADY;
 p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool KelpMine1232Explode41(Plant*p)
{
 NativePlant41Key key;float x=0,y=0;if(!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 const int raw=GetNativePlantData(p)->sourceAttack41.damage,row=p->mRow;
 if(!CanApplyNativeSourcePotatoArea41(key.board,x,y,row,raw,1232,1.f,0))return false;
 World world(key.board);p->Die(0);if(!world.Same())return true;
 (void)ApplyNativeSourcePotatoArea41(key.board,x,y,row,raw,1232,nullptr,1.f,nullptr,0);
 if(world.Same())LawnNet::NetPlaySourceSound284(key.app,47,.5f,1.f);return true;
}
bool KelpMine1232Grab41(Plant*p)
{
 NativePlant41Key key;float x=0,y=0;if(!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);auto*zd=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!zd||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie||(FindSourceRandomNpc41Fact(zd->kind)&&bool(FindSourceRandomNpc41Fact(zd->kind)->flags&4))||
   !SourceMine41TriggerTarget(GetNativeFusionZombieStatus(z),z->mRow==p->mRow,z->mMindControlled,zd->beforeDying))continue;
  std::array<MiasmaPoint41,8>points;uint8_t count=0;bool enabled=false;
  if(!QueryNativeSourceRawRootCollider41(z,points,count,enabled))return false;if(!enabled||count<3)continue;
  for(unsigned i=0;i<count;++i){points[i].x=(points[i].x-x)/kFusionBasePixelsX;points[i].y=(points[i].y-y)/GetNativeFusionPixelsY(key.board);}
  bool hit=false;if(!TryMiasmaCirclePolygon41(0,0,1,{points.data(),count},hit))return false;if(!hit)continue;
  float zx=0,zy=0;std::array<float,6>parent;
  if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy)||!GetNativeSourcePlantNodeTransform(p,"",parent)||!CanRetireNativeSourceZombie313(z,2))return false;
  const double determinant=double(parent[0])*parent[3]-double(parent[1])*parent[2];if(!std::isfinite(determinant)||std::abs(determinant)<=1e-12)return false;
  // Source writes Grab.position once. Retain the resulting real parent-local
  // position, so moving/scaling/rotating the owner preserves that child binding.
  const double dx=zx-parent[4],dy=zy-parent[5];
  const float localX=float((parent[3]*dx-parent[2]*dy)/determinant),localY=float((-parent[1]*dx+parent[0]*dy)/determinant);
  if(!std::isfinite(localX)||!std::isfinite(localY))return false;
  if(!KelpMine1232Invoke41(p,1,1.f))return false;
  auto*d=GetNativePlantData(p);d->waterTargetId=z->mNetId;d->waterTargetToken=uid;p->mTargetZombieID=ZombieID(uid);
  zd->originSpeed=0;zd->sourceColliderEnabled41=false;z->mVelX=0;z->mVelZ=0;
  auto&s=d->sourceKelpMine1232_41;s.grabbing=true;s.grabSeconds=0;s.grabX=localX;s.grabY=localY;s.grabRow=uint8_t(z->mRow);
  d->batchMode=20;LawnNet::NetPlaySourceSound284(key.app,48,.5f,1.f);
  // Actual Particle9 at captured shadow is a presentation tail, never another recipient.
  return true;
 }return true;
}
bool KelpMine1232Update41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);if(!d->sourceKelpMine1232_41.ready)return true;
 const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished;
 if(d->waterTargetId){auto*z=KelpMine1232Target41(p);if(!z||z->mDead){d->waterTargetId=0;d->waterTargetToken=0;p->mTargetZombieID=ZOMBIEID_NULL;}}
 // A destroyed source object becomes Unity-null; state20 and the original grab pose persist.
 if(d->waterTargetId){auto*z=KelpMine1232Target41(p);if(!z||z->mDead){d->waterTargetId=0;d->waterTargetToken=0;p->mTargetZombieID=ZOMBIEID_NULL;}}
 // A destroyed source object becomes Unity-null; state20 and the original grab pose persist.
 if(!(key.board->mMainCounter&1)){
  // Real FixedUpdate first: only the Animator gate stops searching; WaterLevel writes always run.
  if(active&&d->sourceKelpMine1232_41.isAready&&!d->batchMode&&!KelpMine1232Target41(p))(void)KelpMine1232Grab41(p);
  if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);
  const float value=GetNativeSourceGridWaterLevel41(key.board,p->mPlantCol,p->mRow)>0?.5f:0.f,delta=value-d->sourceWaterSpeed4_41;
  if(delta){auto next=d->sourceAttack41;next.speedAdder+=delta;next.attributeSpeed+=delta;if(SourcePlantAttack41StateValid(next)){d->sourceAttack41=std::move(next);d->sourceWaterSpeed4_41=value;}}
  if(d->sourceKelpMine1232_41.isAready&&!d->sourceMineExploded41){bool hit=false;if(SeaMine41Contact(p,hit)&&hit){d->sourceMineExploded41=true;(void)KelpMine1232Explode41(p);return true;}}
 }
 (void)AdvanceNativeAttributeClock41(p,.01f,KelpMine1232Attribute41);
 if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);
 if(!active)return true;
 d->sourceKelpMine1232_41.flashPlayed=true; // Actual PotatoMine.OnFlash calls Animator.Play("flash") on EVERY active Update.
 if(d->sourceKelpMine1232_41.grabbing)d->sourceKelpMine1232_41.grabSeconds=(std::min)(1.0166667f,d->sourceKelpMine1232_41.grabSeconds+.01f);
 (void)AdvanceNativeSourcePlantGraph41(key,SourceKelpMine1232Graph41::profile,.01f,false,KelpMine1232Event41);return true;
}
}
bool ConsumeNativeSourceKelpMine1232Inputs41(Plant*p,FusionSourceGraph313TriggerMask mask)
{auto*d=GetNativePlantData(p);if(!KelpMine1232Owned41(p))return false;if(mask&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantRise41))d->sourceAttack41.timeline.shootQueued=false;return true;}
void RemoveNativeSourceKelpMine1232_41(Plant*p)
{
 if(!KelpMine1232Owned41(p)||p->mNetGhost||p->mApp->NetIsClient())return;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;auto*z=KelpMine1232Target41(p);
 if(z){World world(key.board);(void)RetireNativeSourceZombie313(z,2);if(!world.Same())return;}
 // Must54 runs after native mDead=true. Rebind the same allocated generation,
 // retaining its metadata even though the alive-only Attribute resolver refuses it.
 NativePlant41Facts facts;if(TryReadNativePlant41(key,facts)){
  p=key.board->mPlants.DataArrayTryToGet(key.fullUid);auto*d=GetNativePlantData(p);
  if(p&&d&&d->instanceToken==key.instanceToken){d->waterTargetId=0;d->waterTargetToken=0;p->mTargetZombieID=ZOMBIEID_NULL;}
 }
 // Actual own Must54 deliberately does not call parent. Particle104 is cosmetic.
}
void ResumeNativeSourceKelpMine1232_41(Board*b,const SourceDelayedAction41&a)
{
 auto*c=GetNativeContext(b);if(!c||a.epoch!=c->epoch||a.lifetimeSerial!=c->lifetimeSerial)return;
 auto*p=b->mPlants.DataArrayTryToGet(a.ownerFullUid);auto*d=GetNativePlantData(p);
 if(!p||p->mDead||!d||!KelpMine1232Owned41(p)||d->instanceToken!=a.ownerToken||p->mNetId!=a.ownerNetId)return;
 if(!a.index){d->sourceKelpMine1232_41.isAready=true;p->mState=STATE_POTATO_ARMED;return;}
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;World world(b);
 // Actual AnimKill: target.Die2, clear target, THEN terrain-dependent SmallBombPotato, THEN own.Die0.
 RemoveNativeSourceKelpMine1232_41(p);if(!world.Same()||!(p=ResolveNativeAttributePlant41(key)))return;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return;
 const int raw=GetNativeSourceGridWaterLevel41(b,p->mPlantCol,p->mRow)>0?1800:0,row=p->mRow;
 if(!CanApplyNativeSourcePotatoArea41(b,x,y,row,raw,1232,1.f,0))return;
 if(!ApplyNativeSourcePotatoArea41(b,x,y,row,raw,1232,nullptr,1.f,nullptr,0)||!world.Same())return;
 LawnNet::NetPlaySourceSound284(key.app,47,.5f,1.f);
 if((p=ResolveNativeAttributePlant41(key)))p->Die(0);
 // Particle104/8 and camera shake .15 are explicit cosmetic tails.
}
bool CrashedNativeSourceKelpMine1232_41(Plant*p)
{if(!KelpMine1232Owned41(p)||!GetNativePlantData(p)->sourceKelpMine1232_41.isAready)return false;if(!p->mDead&&!p->mNetGhost&&!p->mApp->NetIsClient())(void)KelpMine1232Explode41(p);return true;}
bool NativeSourceKelpMine1232Invincible41(const Plant*p)
{return KelpMine1232Owned41(p)&&GetNativePlantData(p)->sourceKelpMine1232_41.invincible;}
bool GetNativeSourceKelpMine1232Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!KelpMine1232Owned41(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceKelpMine1232Graph41::profile;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,false))return false;
 FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=clip.nativeTrack;const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));time=rate>0?float((double(loops)*clip.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
