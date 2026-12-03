namespace HolyStar311Native41 {
using SourceStarRemainderNative41::Owner;
using SourceStarRemainderNative41::World;
bool OwnedProjectile(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==249;}
bool Gather(const NativePlant41Key&key,float radius,float&x,float&y,std::vector<NativePoisonRecipient41>&targets)
{
 auto*p=Owner(key,false);if(!p||!GetNativeSourcePlantNodePoint(p,"StarWeapon",x,y))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false,hit=false;if(!QueryNativeSourceRawRootCollider41(z,poly,n,enabled)||!enabled||n<3)continue;
  for(unsigned i=0;i<n;++i)poly[i]={(poly[i].x-x)/float(kFusionBasePixelsX),(poly[i].y-y)/float(GetNativeFusionPixelsY(key.board))};
  if(!TryMiasmaCirclePolygon41(0,0,radius,{poly.data(),n},hit))return false;NativePoisonRecipient41 target;if(hit&&CaptureNativePoisonRecipient41(z,target))targets.push_back(target);
 }return true;
}
void QueueAward(const NativePlant41Key&key,float x,float y)
{
 auto*p=Owner(key,false);if(!p)return;SourceDelayedAction41 action;action.kind=SourceDelayedAction41Kind::HolyStar311Award41;action.initialNativeTick=key.board->mMainCounter;action.epoch=key.epoch;action.lifetimeSerial=key.lifetimeSerial;
 action.ownerFullUid=key.fullUid;action.ownerToken=key.instanceToken;action.ownerNetId=p->mNetId;action.capturedX=x;action.capturedY=y;action.capturedReport=311;
 if(SourceDelayedAction41Valid(action))GetNativeContext(key.board)->sourceDelayedActions41.push_back(action);
}
bool Fixed(const NativePlant41Key&key)
{
 auto*p=Owner(key);if(!p||GetNativePlantData(p)->batchMode!=25)return true;
 float x=0,y=0;std::vector<NativePoisonRecipient41>targets;if(!Gather(key,1,x,y,targets))return false;bool hit=false;
 for(const auto&ref:targets){p=Owner(key,false);if(!p)return true;auto*z=ResolveNativePoisonRecipient41(ref);if(!z||!StarGround41(GetNativeFusionZombieStatus(z)))continue;
  const int raw=SourceHolyStar311Scale41(GetNativePlantData(p)->sourceAttack41.damage);
  (void)ApplyNativeSourceTypedDamage41(z,1,raw,311,false);if(!World(key))return true;
  (void)ApplyNativeSourceKnockBackAllocated41(ref,.02f,1);if(!World(key))return true;hit=true;
 }
 if(hit){QueueAward(key,x,y);if((p=Owner(key,false)))++GetNativePlantData(p)->batchBagCount;}return true;
}
bool Attribute(const NativePlant41Key&key)
{
 auto*p=Owner(key);if(!p)return false;auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,6,next))return false;d->sourceAttribute41=next;
 d->sourceAttack41.timeline.shoot2Queued=true;d->batchMode=25;d->batchBagCount=0;return true;
}
bool Explode(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"StarWeapon",x,y))return false;
 // Actual ParticleManager131 is a separately retained cosmetic tail; no
 // similarly-numbered legacy effect is substituted.
 LawnNet::NetPlaySourceSound284(key.app,40,.5f,1.f);p=Owner(key,false);if(!p)return true;auto*d=GetNativePlantData(p);d->batchMode=0;
 const int raw=std::bit_cast<int32_t>(uint32_t(SourceHolyStar311Scale41(d->sourceAttack41.damage))*uint32_t(d->batchBagCount));
 std::vector<NativePoisonRecipient41>targets;if(!Gather(key,2,x,y,targets))return false;
 for(const auto&ref:targets){if(!Owner(key,false))return true;auto*z=ResolveNativePoisonRecipient41(ref);if(z&&StarGround41(GetNativeFusionZombieStatus(z)))(void)ApplyNativeSourceTypedDamage41(z,1,raw,311,false);}
 return true;
}
bool Shoot1(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 for(unsigned i=0;i<5;++i){p=Owner(key,false);if(!p)return true;char path[]="Shoot1";path[5]=char('1'+i);std::array<float,6>pose;if(!GetNativeSourcePlantNodeTransform(p,path,pose))return false;
  const int raw=GetNativePlantData(p)->sourceAttack41.damage;const float angle=i==2?3.14159265358979323846f:std::atan2(-pose[1],pose[0]);
  (void)SourceStarRemainderNative41::Emit(key,249,raw,pose[4],pose[5],angle,i==2?6:5,false);}
 if(World(key))LawnNet::NetPlaySourceSound284(key.app,uint16_t(3+Sexy::Rand(2)),.5f,1.f);return true;
}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{if(event==FusionSourceGraph313Event::PlantAnimShoot41)return ShootNativeSourceHolyStar311_41(p,true);if(event==FusionSourceGraph313Event::PlantHolyExplode311_41)return Explode(p);return true;}
}
bool IsNativeSourceHolyStar311_41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==311&&FusionUsesSource41Plant(311);}
bool CanInvokeNativeSourceHolyStar311_41(const Plant*p)
{const auto*d=GetNativePlantData(p);return IsNativeSourceHolyStar311_41(p)&&NativeSourceStar41WorldSupported(p->mBoard)&&d->sourceAttack41.timeline.ready&&SourceHolyStar311AttackValid41(d->sourceAttack41,d->batchShotCount)&&SourceHolyStar311LayerValid41(311,true,d->sourceHolyStar311Skill41);}
bool ShootNativeSourceHolyStar311_41(Plant*p,bool animShoot)
{NativePlant41Key key;if(!CanInvokeNativeSourceHolyStar311_41(p)||!TryBindNativePlant41(p,key))return false;if(animShoot&&!DispatchNativeSourcePlantOnShoot41(p))return false;p=HolyStar311Native41::Owner(key,false);return !p||HolyStar311Native41::Shoot1(p);}
bool InitializeNativeSourceHolyStar311_41(Plant*p)
{
 if(!IsNativeSourceHolyStar311_41(p)||!Host(p)||!NativeSourceStar41WorldSupported(p->mBoard))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 const float speed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const float countdown=RandRangeFloat(.2f,.8f)+2.f; // Start641220 changes attack1E8, not attribute1F0.
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,countdown))return false;d=GetNativePlantData(p);d->sourceAttack41.interval=1;d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->sourceHolyStar311Skill41={};d->sourceHolyStar311Skill41.timeline.ready=true;d->sourceHolyStar311Skill41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 SourceAttributeClock41 clock=d->sourceAttribute41;clock.ready=true;if(!TryAssignSourceAttributeCountdown41(clock,3,clock))return false;d->sourceAttribute41=clock;
 d->animationSpeed=speed;d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->damageStage=d->sourceAttributeCount41=0;d->productionTicks=d->pendingProductionTicks=0;d->waterTargetId=d->waterTargetToken=0;
 p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool ReadNativeSourceHolyStar311Skill41(const Plant*p,SourceAttackTimeline41&t,uint32_t&events)
{const auto*d=GetNativePlantData(p);if(!IsNativeSourceHolyStar311_41(p))return false;t=d->sourceHolyStar311Skill41.timeline;events=d->sourceHolyStar311Skill41.events;return true;}
bool WriteNativeSourceHolyStar311Skill41(Plant*p,const SourceAttackTimeline41&t,uint32_t events)
{auto*d=GetNativePlantData(p);if(!IsNativeSourceHolyStar311_41(p))return false;d->sourceHolyStar311Skill41={t,events};return true;}
bool ReadNativeSourceHolyStar311Parameters41(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!IsNativeSourceHolyStar311_41(p))return false;if(d->sourceAttack41.timeline.shoot2Queued)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantHolySkill311_41);return true;}
bool UpdateNativeSourceHolyStar311_41(Plant*p)
{
 using namespace HolyStar311Native41;if(!IsNativeSourceHolyStar311_41(p))return false;if(!Playing(p)||p->mDead||!p->mIsOnBoard||!CanInvokeNativeSourceHolyStar311_41(p))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!StepNativeSourceAttack41(p,.01f,1,false))return true;
 if(!SourceStarRemainderNative41::Active(p))return true;auto*d=GetNativePlantData(p);
 if(!(key.board->mMainCounter&1)){if(!Fixed(key))return true;p=Owner(key);if(!p)return true;d=GetNativePlantData(p);auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct&&!ShootNativeSourceHolyStar311_41(p,true))return true;p=Owner(key);if(!p)return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);s.timeline.shootQueued=true;} // Own Shootable always true.
 (void)AdvanceNativeAttributeClock41(p,.01f,Attribute);p=Owner(key);if(!p)return true;GetNativePlantData(p)->idleSeconds+=.01f;
 const SourcePlantGraph41Profile*profiles[]={&SourceHolyStar311Profile41(),&SourceHolyStar311Profile41(true)};const bool second[]={true,false};(void)AdvanceNativeSourcePlantGraphs41(key,profiles,2,.01f,second,Event);return true;
}
bool GetNativeSourceHolyStar311Pose41(const Plant*p,bool skill,SourceAttackTimelinePose41&out)
{
 if(!CanInvokeNativeSourceHolyStar311_41(p))return false;const auto*d=GetNativePlantData(p);const auto&layer=d->sourceHolyStar311Skill41;const auto&t=skill?layer.timeline:d->sourceAttack41.timeline;const auto&profile=SourceHolyStar311Profile41(skill);out={};
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&time){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=s.nullMotion?nullptr:s.nativeTrack;const float rate=FusionSourceGraph313Rate(s,d->animationSpeed);time=rate>0?float((double(loops)*s.duration+seconds)/rate):0;};
 sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
void ResumeNativeSourceHolyStar311Award41(Board*b,const SourceDelayedAction41&action)
{
 if(!b||!b->mApp||b->mApp->NetIsClient())return;NativePlant41Key key;key.board=b;key.app=b->mApp;key.fullUid=action.ownerFullUid;key.instanceToken=action.ownerToken;key.epoch=action.epoch;key.lifetimeSerial=action.lifetimeSerial;key.kind=311;
 for(unsigned i=0;i<5;++i){auto*p=HolyStar311Native41::Owner(key);if(!p||p->mNetId!=action.ownerNetId)return;const int raw=GetNativePlantData(p)->sourceAttack41.damage;
  (void)SourceStarRemainderNative41::Emit(key,249,raw,action.capturedX,action.capturedY,float(i*72)*.017453292f,5,false);}
}
bool TrackNativeSourceHolyStar249_41(Projectile*p)
{
 if(!HolyStar311Native41::OwnedProjectile(p))return false;auto*s=EditNativeStar269ProjectileState(p);if(!s)return true;
 auto&lists=GetNativeContext(p->mBoard)->sourceStarTargetProjectiles41;auto found=lists.find(p->mBoard->mProjectiles.DataArrayGetID(p));
 if(found!=lists.end())for(size_t i=found->second.size();i>0;){--i;float x=0,y=0;bool col=false,enabled=false;if(!QueryNativeSourceAirProjectileCenter41(found->second[i],x,y,col,enabled)){found->second.erase(found->second.begin()+i);continue;}if(!col)return true;
  const float dx=(x-p->mPosX-20)/float(kFusionBasePixelsX),dy=-(y-p->mPosY-p->mPosZ-20)/float(GetNativeFusionPixelsY(p->mBoard)),length=std::hypot(dx,dy);p->mVelX=length?dx/length*s->trackSpeed*float(kFusionBasePixelsX)*.01f:0;p->mVelY=length?-dy/length*s->trackSpeed*float(GetNativeFusionPixelsY(p->mBoard))*.01f:0;p->mRotation=std::atan2(dy,dx);return true;
 }
 UltimateStar41Native::Track(p);if(p->mTargetZombieID==ZOMBIEID_NULL){p->mVelX=-s->trackSpeed*.25f*float(kFusionBasePixelsX)*.01f;p->mVelY=0;}return true;
}
bool HitNativeSourceHolyStar249_41(Projectile*p,Zombie*z)
{
 if(!HolyStar311Native41::OwnedProjectile(p))return false;if(!Playing(p)||p->mDead)return true;SourceStarCall41 call(p,z);const bool fire=UltimateStar41Native::Torch(p);
 if(z){const int raw=GetNativeFusionZombieStatus(z)==10?std::bit_cast<int32_t>(uint32_t(call.raw)*10u):call.raw;(void)ApplyNativeSourceProjectileDamage41(p,z,0,raw,call.report,false);if(!call.Same())return true;}
 if(!z&&fire){LawnNet::NetPlaySourceSound284(call.app,uint16_t(59+Sexy::Rand(2)),.5f,1.f);if(!call.Same())return true;
  (void)SpawnNativeSourceEffect269(call.board,33,call.x,call.y,call.order,true);}
 else{(void)SpawnNativeSourceEffect269(call.board,44,call.x,call.y,call.order,true);if(!call.Same())return true;
  FusionSource41ImpactSoundPlan sounds;if(call.SoundPlan(sounds))for(uint8_t i=0;i<sounds.groups;++i)LawnNet::NetPlaySourceSound284(call.app,uint16_t(sounds.first[i]+Sexy::Rand(sounds.count[i])),.5f,1.f);}
 if((p=call.P()))p->Die();return true;
}
