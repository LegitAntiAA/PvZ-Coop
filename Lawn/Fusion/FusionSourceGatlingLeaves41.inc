namespace {
bool GatlingLeaf41Plant(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceGatlingLeaf41Kind(d->kind);}
constexpr const char* kGatlingFumeMuzzle41="FumeShroom_head/paokou3_mid";
bool GatlingLeaf41Bindings(Plant*p)
{
 float x=0,y=0;return GatlingLeaf41Plant(p)&&Host(p)&&!p->mDead&&p->mIsOnBoard&&
  NativeSourcePlantDamage41WorldSupported(p->mBoard)&&NativeSourcePlantShootEvent5Bindings41(p->mBoard)&&
  GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&GetNativeSourcePlantNodePoint(p,kGatlingFumeMuzzle41,x,y)&&
  EnsureNativeProjectileVisuals(p->mBoard,0);
}
bool GatlingFume41Shoot1(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;bool hit=false;
 for(auto it=order.rbegin();it!=order.rend();++it){p=ResolveNativeAttributePlant41(key);if(!p)return true;
  auto*z=key.board->mZombies.DataArrayTryToGet(*it);const auto*zd=GetNativeSourceZombieData(z);float zx=0,zy=0;
  if(!z||z->mDead||!zd||z->mMindControlled||z->mRow!=p->mRow||!ShooterGroup41Land(GetNativeFusionZombieStatus(z))||
     !GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy)||zx<=x)continue;
  int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;
  if(ApplyNativeSourceTypedDamage41(z,1,raw,1445,false))hit=true;
 }
 if(!(p=ResolveNativeAttributePlant41(key)))return true;
 if(hit)LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if(ResolveNativeAttributePlant41(key))LawnNet::NetPlaySourceSound284(key.app,58,.5f,1.f);return true;
}
Projectile* GatlingFume41Shoot2(Plant*p)
{
 NativePlant41Key key;float x=0,y=0;int raw=0;if(!GatlingLeaf41Bindings(p)||!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,kGatlingFumeMuzzle41,x,y)||!GetNativeSourceAttackDamage41(p,raw))return nullptr;
 auto*q=SourceGatlingRage41Emit(p,0,raw,x,y,6,0,0);
 if(key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial&&GetNativeContext(key.board)->epoch==key.epoch)
  LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return q;
}
bool GatlingLeaf41AnimShoot(Plant*p,Projectile*&returned)
{
 returned=nullptr;NativePlant41Key key;if(!GatlingLeaf41Bindings(p)||!TryBindNativePlant41(p,key)||!DispatchNativeSourcePlantOnShoot41(p))return false;
 return !(p=ResolveNativeAttributePlant41(key))||GatlingFume41Shoot1(p);
}
bool GatlingLeaf41Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 switch(event){
 case FusionSourceGraph313Event::PlantStartShooting41:{
  Projectile*q=nullptr;if(!GatlingLeaf41AnimShoot(p,q))return false;
  if(!(p=ResolveNativeAttributePlant41(key)))return true;
  GetNativePlantData(p)->batchBagCount=1; // Parent status25 write AFTER AnimShoot.
  GetNativePlantData(p)->batchMode=RandRangeInt(0,99)<10?1:0;return true;}
 case FusionSourceGraph313Event::PlantEndShooting41:
  GetNativePlantData(p)->batchBagCount=GetNativePlantData(p)->batchMode=0;return true;
 case FusionSourceGraph313Event::PlantAnimShoot2_41:
  (void)GatlingFume41Shoot2(p);return true; // Actual wrapper bypasses OnShoot/Event5.
 default:return false;
 }
}
bool GatlingFume41Fixed(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*d=GetNativePlantData(p);
 if(!d->batchBagCount)return true;const bool super=d->batchMode!=0;
 if(!ApplySourcePeaFumeAura41(p,super?SourcePeaFume41Growth::PercentFour:SourcePeaFume41Growth::PercentOne))return false;
 if(!super)return true;float x=0,y=0;int raw=0;
 if(!GetNativeSourcePlantNodePoint(p,kGatlingFumeMuzzle41,x,y)||!GetNativeSourceAttackDamage41(p,raw))return false;
 for(unsigned i=0;i<3;++i){const float angle=RandRangeFloat(-15,15),speed=RandRangeFloat(12,14),dx=RandRangeFloat(-.1f,.1f),dy=RandRangeFloat(-.1f,.1f);
  if(!(p=ResolveNativeAttributePlant41(key)))return true;
  (void)SourceGatlingRage41Emit(p,0,raw,x+dx*float(kFusionBasePixelsX),y-dy*float(GetNativeFusionPixelsY(key.board)),speed,angle,16);
 }
 return true;
}
bool InitializeGatlingLeaf41(Plant*p)
{
 if(!GatlingLeaf41Bindings(p))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(d->kind);if(!def||!def->hasStats)return false;
 const float speed=RandRangeFloat(.9f,1.1f),countdown=def->attackIntervalSeconds*RandRangeFloat(.2f,.8f);
 SourcePlantAttack41State state;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::Shooter,def->damage,def->attackIntervalSeconds,countdown,state))return false;
 state.timeline.ready=true;state.timeline.phase=SourceAttackPhase41::ShooterEmpty;auto next=*d;next.sourceAttack41=std::move(state);
 next.animationSpeed=speed;next.idleSeconds=0;next.shootSeconds=-1;next.damageStage=0;
 next.batchMode=next.batchBagCount=next.batchShotCount=next.batchRageTicks=next.sourceAttributeCount41=0;
 if(!NativePlantSourceAttack41Valid(next))return false;*d=std::move(next);
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool UpdateGatlingLeaf41(Plant*p)
{
 if(!GatlingLeaf41Plant(p))return false;if(!Host(p)||p->mDead||!GatlingLeaf41Bindings(p))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter||!StepNativeSourceAttack41(p,.01f,1,false))return true;
 const bool active=!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p)&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;
 if(!active)return true;
 if(!(key.board->mMainCounter&1)){
  auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;
  d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!GatlingLeaf41AnimShoot(p,q))return true;}
  if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true)||!GatlingFume41Fixed(p))return true;
 }
 if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);
 auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);if(Shooter33BaseShootable41(p))s.timeline.shootQueued=true;}
 d->idleSeconds+=.01f*d->animationSpeed;
 (void)AdvanceNativeSourcePlantGraph41(key,*FindSourceGatlingLeaf41Profile(key.kind),.01f,false,GatlingLeaf41Event);return true;
}
}
bool IsNativeSourceGatlingLeaf41(const Plant*p){return GatlingLeaf41Plant(p);}
bool UpdateNativeSourceGatlingLeaf41(Plant*p){return UpdateGatlingLeaf41(p);}
bool GetNativeSourceGatlingLeaf41Pose(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!GatlingLeaf41Plant(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;
 if(!t.ready&&d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound){out={};out.state="idle";return true;}
 const auto&profile=*FindSourceGatlingLeaf41Profile(d->kind);
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,false))return false;out={};
 const auto state=SourcePlantGraph41Index(profile,t.phase);out.state=profile.graph->states[state].nativeTrack;out.seconds=t.seconds/d->animationSpeed;
 if(t.blending){out.outgoing=profile.graph->states[SourcePlantGraph41Index(profile,t.outgoing)].nativeTrack;
  out.outgoingSeconds=t.outgoingSeconds/d->animationSpeed;out.incomingWeight=t.fadeElapsed/t.fadeDuration;}
 return true;
}
