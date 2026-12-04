// Actual SquashBlover1374: FixedUpdate radius.6, AnimSquash radius.7/type11.
// Its shoot state ignores Speed; idle uses Speed. DefaultStatus runs on exit.
namespace {
struct Drone1374Target {uint32_t uid=0,token=0;uint16_t net=0;};
bool Drone1374TargetAllowed(Plant*p,Zombie*z)
{
 if(!p||!z)return false;
 const auto*d=GetNativeSourceZombieData(z);const int status=GetNativeFusionZombieStatus(z);
 return z&&d&&!z->mDead&&z->mRow==p->mRow&&!z->mMindControlled&&!d->beforeDying&&status!=1&&
  d->collisionLayer41==MiasmaSourceLayer41::Zombie&&SourceSquash41SearchStatus(status);
}
Zombie* Drone1374Resolve(const NativePlant41Key&key,const Drone1374Target&r)
{
 if(!ResolveNativeAttributePlant41(key))return nullptr;auto*z=key.board->mZombies.DataArrayTryToGet(r.uid);const auto*d=GetNativeSourceZombieData(z);
 return z&&d&&z->mNetId==r.net&&d->instanceToken==r.token?z:nullptr;
}
bool Drone1374Gather(Plant*p,float radius,std::vector<Drone1374Target>&targets)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!Drone1374TargetAllowed(p,z))continue;
  bool hit=false;if(!CircleHit(z,x,y,radius,hit))return false;
  if(hit)targets.push_back({uid,GetNativeSourceZombieData(z)->instanceToken,z->mNetId});
 }return true;
}
bool Drone1374Impact(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;int raw=0;
 if(!GetNativeSourceAttackDamage41(p,raw))return false;
 std::vector<Drone1374Target> targets;if(!Drone1374Gather(p,.7f,targets))return false;
 for(const auto&r:targets)if(auto*z=Drone1374Resolve(key,r);z&&!CanApplyNativeSourceTypedDamage41(z,11,raw,1374,false))return false;
 for(const auto&r:targets){p=ResolveNativeAttributePlant41(key);if(!p)return true;
  if(auto*z=Drone1374Resolve(key,r);Drone1374TargetAllowed(p,z)){
   // Like the real callback, read currentAttack again for each recipient.
   if(!GetNativeSourceAttackDamage41(p,raw)||!ApplyNativeSourceTypedDamage41(z,11,raw,1374,false))return false;
  }
 }
 p=ResolveNativeAttributePlant41(key);if(!p)return true;
 const bool water=key.board->IsPoolSquare(p->mPlantCol,p->mRow);
 LawnNet::NetPlaySourceSound284(key.app,water?75:74,.5f,1.f);
 if(!water)key.board->ShakeBoard(3,3); // Source .05, existing native shake projection.
 // Source WaterSplat is cosmetic; no unrelated particle substitutes its burst.
 return true;
}
void Drone1374ClearFade(SourceAttackTimeline41&t)
{t.blending=false;t.outgoing=SourceAttackPhase41::Idle;t.outgoingLoops=0;t.outgoingSeconds=t.fadeElapsed=t.fadeDuration=0;}
void Drone1374Enter(SourceAttackTimeline41&t,SourceAttackPhase41 phase)
{
 t.blending=true;t.outgoing=t.phase;t.outgoingLoops=t.loops;t.outgoingSeconds=t.seconds;t.fadeElapsed=0;t.fadeDuration=.25f;
 t.phase=phase;t.loops=0;t.seconds=0;t.shotConsumed=false;t.shootQueued=false;
}
void Drone1374AdvanceCursor(SourceAttackPhase41 phase,float&seconds,uint32_t&loops,float dt,float speed)
{
 if(phase==SourceAttackPhase41::DroneIdle){seconds+=dt*speed;while(seconds>=1){seconds-=1;++loops;}}
 else seconds+=dt;
}
bool Drone1374Advance(const NativePlant41Key&key,float remaining)
{
 for(unsigned guard=0;guard<32;++guard){
  auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);auto&t=d->sourceAttack41.timeline;
  if(!SourceSquashDrone41TimelineValid(d->sourceAttack41.policy,t))return false;
  if(!t.blending){
   if(t.phase==SourceAttackPhase41::DroneIdle&&t.shootQueued)Drone1374Enter(t,SourceAttackPhase41::DroneShoot);
   else if(t.phase==SourceAttackPhase41::DroneShoot&&t.seconds>=1.875f)Drone1374Enter(t,SourceAttackPhase41::DroneIdle);
  }
  d->batchMode=SourceSquashDrone41Status(t);
  if(remaining<=0)return true;
  float take=remaining;enum Boundary{None,Shot,Exit,Fade};Boundary edge=None;
  const auto limit=[&](float at,Boundary kind){if(at>=0&&at<=take){take=at;edge=kind;}};
  if(t.phase==SourceAttackPhase41::DroneShoot){if(!t.shotConsumed)limit(1.f-t.seconds,Shot);else if(!t.blending)limit(1.875f-t.seconds,Exit);}
  if(t.blending)limit(.25f-t.fadeElapsed,Fade);
  Drone1374AdvanceCursor(t.phase,t.seconds,t.loops,take,d->animationSpeed);
  if(t.blending){Drone1374AdvanceCursor(t.outgoing,t.outgoingSeconds,t.outgoingLoops,take,d->animationSpeed);t.fadeElapsed+=take;}
  remaining=(std::max)(0.f,remaining-take);
  if(edge==Shot){t.seconds=1.f;t.shotConsumed=true;if(!Drone1374Impact(key))return false;}
  else if(edge==Exit)t.seconds=1.875f;
  else if(edge==Fade){
   const bool defaultStatus=t.outgoing==SourceAttackPhase41::DroneShoot;Drone1374ClearFade(t);
   if(defaultStatus)d->batchMode=0; // Actual DefaultStatus.OnStateExit.
  }
 }
 return false;
}
}
bool IsNativeSourceSquashDrone41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1374&&FusionUsesSource41Plant(1374);}
bool InitializeNativeSourceSquashDrone41(Plant*p)
{
 if(!IsNativeSourceSquashDrone41(p))return false;if(p->mNetGhost||p->mApp->NetIsClient())return true;
 if(GetNativePlantData(p)->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound&&!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0.f)){p->Die(255);return true;}
 auto*d=GetNativePlantData(p);d->animationSpeed=RandRangeFloat(.9f,1.1f);
 auto&t=d->sourceAttack41.timeline;t={};t.ready=true;t.phase=SourceAttackPhase41::DroneIdle;
 d->batchMode=0;p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;
 p->mState=STATE_NOTREADY;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool UpdateNativeSourceSquashDrone41(Plant*p)
{
 if(!IsNativeSourceSquashDrone41(p))return false;
 if(p->mDead||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||p->mApp->mBoard!=p->mBoard||p->mBoard->mPaused||
    p->mApp->mGameScene!=SCENE_PLAYING||NativePlantDisabled363(p)||p->mIsAsleep||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);
 if(!(p->mBoard->mMainCounter&1)&&!d->batchMode){std::vector<Drone1374Target> targets;
  if(!Drone1374Gather(p,.6f,targets))return true;
  if(!targets.empty()){d->sourceAttack41.timeline.shootQueued=true;d->batchMode=25;}
 }
 (void)Drone1374Advance(key,.01f);return true;
}
