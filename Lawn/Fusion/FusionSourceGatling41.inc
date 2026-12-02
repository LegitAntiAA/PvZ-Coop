// Source SuperSnowGatling lineage; included in the existing ShooterBatch TU.
namespace {
bool Shooter33BaseShootable41(Plant*); // Shared actual Plant.Shootable receiver.
bool Gatling41Plant(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceGatling41Kind(d->kind);}
struct Gatling41Owner {
 NativePlant41Key key;uint16_t net=0;bool bound=false;
 explicit Gatling41Owner(Plant*p):net(p?p->mNetId:0),bound(TryBindNativePlant41(p,key)){}
 bool World()const{const auto*c=bound&&key.app&&key.app->mBoard==key.board?GetNativeContext(key.board):nullptr;
  return c&&!c->adventureTeardown&&c->epoch==key.epoch&&c->lifetimeSerial==key.lifetimeSerial;}
 Plant* P(bool alive=true)const{if(!World())return nullptr;auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);
  return p&&d&&d->kind==key.kind&&d->instanceToken==key.instanceToken&&p->mNetId==net&&(!alive||!p->mDead)?p:nullptr;}
};
const char* Gatling41Muzzle(uint16_t kind){return kind==1407?"pumpkin_back/paokou3_mid":kind==985?"GatlingPea_head/Shoot":nullptr;}
bool Gatling41Bindings(Plant*p)
{
 const auto*d=GetNativePlantData(p);float x=0,y=0;
 return d&&Gatling41Plant(p)&&Host(p)&&!p->mDead&&p->mIsOnBoard&&
  NativeSourcePlantDamage41WorldSupported(p->mBoard)&&NativeSourcePlantShootEvent5Bindings41(p->mBoard)&&
  GetNativeSourcePlantNodePoint(p,Gatling41Muzzle(d->kind),x,y)&&GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&
  EnsureNativeProjectileVisuals(p->mBoard,FindSourceGatling41Profile(d->kind)->payload)&&
  (d->kind!=985||(NativePoison41WorldSupported(p->mBoard)&&EnsureNativeSourceEffect269(p->mBoard,18)));
}
bool Gatling41Attribute(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;Gatling41Owner owner(p);float x=0,y=0;int raw=0;
 if(!Gatling41Bindings(p)||!GetNativeSourcePlantNodePoint(p,Gatling41Muzzle(key.kind),x,y)||!GetNativeSourceAttackDamage41(p,raw))return false;
 for(int i=0;i<3;++i){
  const float angle=RandRangeFloat(-15.f,15.f),speed=RandRangeFloat(12.f,14.f),dx=RandRangeFloat(-.1f,.1f),dy=RandRangeFloat(-.1f,.1f);
  if(!(p=owner.P()))return true;
  (void)SourceGatlingRage41Emit(p,FindSourceGatling41Profile(key.kind)->payload,raw,
   x+dx*float(kFusionBasePixelsX),y-dy*float(GetNativeFusionPixelsY(key.board)),speed,angle,16);
 }
 if(!(p=owner.P()))return true;
 LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 if(!(p=owner.P()))return true;auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
 const float value=d->sourceGatlingTimer41==0&&!d->batchBagCount?0.f:.02f;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,value,next))return false;d->sourceAttribute41=next;return true;
}
bool StartSourceGatling41Core(Plant*p,float timer,NativeAttributeCallback41 attribute)
{
 if(!attribute||!std::isfinite(timer)||timer<=0||timer>5)return false;Gatling41Owner owner(p);if(!owner.bound)return false;auto*d=GetNativePlantData(p);
 d->sourceGatlingTimer41=timer;
 if(!SetNativeSourcePlantFlashCountDown41(p,timer)||!attribute(owner.key))return false;
 if(!(p=owner.P()))return true;d=GetNativePlantData(p);
 // The graph observes the real bool write after virtual AttributeEvent. Its
 // canonical value is timer>0; it is consumed only by the next Animator step.
 if(!d->batchBagCount&&NativeSourcePlantRecoveryAllowed41(p)){
  p->mPlantHealth=p->mPlantMaxHealth;NativePlantHealthChanged(p);
 }
 if((p=owner.P()))GetNativePlantData(p)->sourceAttributeCount41=0; // Actual SuperShoot/SuperShoot2 final +292 write.
 return true;
}
bool Gatling41Start(Plant*p,float timer)
{return Gatling41Bindings(p)&&StartSourceGatling41Core(p,timer,Gatling41Attribute);}
Projectile* Gatling41Shoot1(Plant*p)
{
 if(!Gatling41Bindings(p))return nullptr;Gatling41Owner owner(p);auto*d=GetNativePlantData(p);
 // Actual Random.Range is consumed even when keepShooting is true.
 if(RandRangeInt(0,99)<2||d->batchBagCount){(void)Gatling41Start(p,5.f);return nullptr;}
 float x=0,y=0;int raw=0;if(!GetNativeSourcePlantNodePoint(p,Gatling41Muzzle(d->kind),x,y)||!GetNativeSourceAttackDamage41(p,raw))return nullptr;
 auto*q=SourceGatlingRage41Emit(p,FindSourceGatling41Profile(d->kind)->payload,raw,x+.1f*float(kFusionBasePixelsX),y,6.f,0.f,0);
 if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return q;
}
bool Gatling41AnimShoot(Plant*p,Projectile*&returned)
{
 returned=nullptr;if(!Gatling41Bindings(p))return false;Gatling41Owner owner(p);
 if(!DispatchNativeSourcePlantOnShoot41(p))return false;
 if((p=owner.P()))returned=Gatling41Shoot1(p);return true;
}
bool Gatling41Animator(const Gatling41Owner&owner)
{
 float left=.01f;
 for(unsigned n=0;left>0&&n<256;++n){auto*p=owner.P();if(!p)return true;auto*d=GetNativePlantData(p);
  auto next=d->sourceAttack41.timeline;auto events=d->batchShotCount;float used=0;unsigned emissions=0;
  if(!StepSourceGatling41Timeline(d->kind,next,events,d->animationSpeed,d->sourceGatlingTimer41,left,used,emissions)||used<0||used>left)return false;
  d->sourceAttack41.timeline=next;d->batchShotCount=events;left-=used;
  for(unsigned i=0;i<emissions;++i){p=owner.P();if(!p)return true;Projectile*q=nullptr;if(!Gatling41AnimShoot(p,q))return false;}
  if(used==0&&!emissions)return false;
 }return left<=0;
}
bool InitializeGatling41(Plant*p)
{
 if(!Gatling41Bindings(p))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(d->kind);if(!def||!def->hasStats)return false;
 const float speed=RandRangeFloat(.9f,1.1f),countdown=def->attackIntervalSeconds*RandRangeFloat(.2f,.8f);
 SourcePlantAttack41State next;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::Shooter,def->damage,def->attackIntervalSeconds,countdown,next))return false;
 next.timeline.ready=true;next.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 auto candidate=*d;candidate.sourceAttack41=std::move(next);candidate.sourceGatlingTimer41=0;
 candidate.sourceAttribute41={true,0,-1,0,false,0};candidate.sourceAttributeCount41=0;candidate.sourceFurnace41={};
 candidate.animationSpeed=speed;candidate.idleSeconds=0;candidate.shootSeconds=-1;candidate.damageStage=0;
 candidate.batchShotCount=candidate.batchMode=candidate.batchBagCount=candidate.batchRageTicks=0;
 if(!NativePlantSourceAttack41Valid(candidate))return false;*d=std::move(candidate);
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool UpdateGatling41(Plant*p)
{
 if(!Gatling41Plant(p))return false;if(!Host(p)||p->mDead)return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter||!Gatling41Bindings(p))return true;
 Gatling41Owner owner(p);const bool active=!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p)&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;
 if(!StepNativeSourceAttack41(p,.01f,1.f,false))return true;
 if(active&&!(p->mBoard->mMainCounter&1)){
  auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;
  d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!Gatling41AnimShoot(p,q))return true;}
  if(!(p=owner.P()))return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;
 }
 // Source Shooter.Update executes PlantShootUpdate before Plant.Update and
 // SuperSnowGatling.ShootingUpdate. A positive timer freezes the countdown.
 if(active&&d->sourceGatlingTimer41==0){auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
  if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);if(Shooter33BaseShootable41(p))s.timeline.shootQueued=true;}}
 const auto result=AdvanceNativeAttributeClock41(p,.01f,Gatling41Attribute);
 if(result==NativeAttributeStep41Result::Refused||!(p=owner.P()))return true;d=GetNativePlantData(p);
 // Ordinary mode0 has no HoverGardenPlant object. The source inactive
 // continuation therefore does not enter ShootingUpdate in this world.
 if(active&&d->sourceGatlingTimer41>0&&!d->batchBagCount){d->sourceGatlingTimer41-=.01f;if(d->sourceGatlingTimer41<=0)d->sourceGatlingTimer41=0;}
 if(active){d->idleSeconds+=.01f*d->animationSpeed;(void)Gatling41Animator(owner);}return true;
}
}
bool IsNativeSourceGatling41(const Plant*p){return Gatling41Plant(p);}
bool UpdateNativeSourceGatling41(Plant*p){return UpdateGatling41(p);}
bool InitializeNativeSourceGatling41(Plant*p){return InitializeGatling41(p);}
bool NativeSourceGatling41PublicShoot1(Plant*p,Projectile*&returned)
{returned=nullptr;if(!Gatling41Bindings(p))return false;returned=Gatling41Shoot1(p);return true;}
bool NativeSourceGatling41AnimShoot(Plant*p,Projectile*&returned){return Gatling41AnimShoot(p,returned);}
void NativeSourceGatling41HealthChanged(Plant*p)
{if(!p)return;auto*d=GetNativePlantData(p);if(!d||!FusionUsesSource41Plant(d->kind))return;
 if(d->kind==1407&&Gatling41Plant(p))d->damageStage=SourceGatlingPumpkin41Crack(p->mPlantHealth,p->mPlantMaxHealth,d->damageStage);
 else if(d->kind==1423)d->damageStage=uint8_t(SourceShooter33Crack41(p->mPlantHealth,p->mPlantMaxHealth));}
bool GetNativeSourceGatling41Pose(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!Gatling41Plant(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;
 if(!t.ready&&d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound){out={};return true;}
 if(!SourceGatling41TimelineValid(d->kind,t,d->batchShotCount))return false;out={};
 const auto name=[&](SourceAttackPhase41 phase){return phase==SourceAttackPhase41::ShooterShoot?"shoot":phase==kSourceGatlingShooting41?(d->kind==985?"supershoot":"shooting"):"New State";};
 out.state=t.phase==SourceAttackPhase41::ShooterEmpty&&!t.blending?nullptr:name(t.phase);
 out.seconds=t.seconds/d->animationSpeed;
 if(t.blending){out.outgoing=name(t.outgoing);out.outgoingSeconds=t.outgoingSeconds/d->animationSpeed;out.incomingWeight=t.fadeElapsed/t.fadeDuration;}
 return true;
}
