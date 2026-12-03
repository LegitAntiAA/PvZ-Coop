// Source943 UltimateCorn : Cornpult : Thrower : Shooter : Plant.
namespace {
bool UltimateCorn943Bindings41(Plant*p){
 if(!IsNativeSourceUltimateCorn943_41(p)||!Host(p)||p->mDead||!Winter957World(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 float x=0,y=0;return EnsureNativeGeneratedKernel41Effects(p->mBoard,140)&&PrepareNativeGeneratedLobber41(p->mBoard,141)&&
  GetNativeSourcePlantNodePoint(p,"Tground",x,y)&&LawnNet::NetSourceSound284Ready(p->mApp,3)&&LawnNet::NetSourceSound284Ready(p->mApp,4);
}
bool UltimateCorn943Event41(Plant*p,FusionSourceGraph313Event event,int32_t){Projectile*q=nullptr;
 if(event==FusionSourceGraph313Event::PlantAnimShoot41)return InvokeNativeSourceUltimateCorn943_41(p,true,false,q);
 if(event==FusionSourceGraph313Event::PlantAnimShoot2_41)return InvokeNativeSourceUltimateCorn943_41(p,false,true,q);return false;}
}
bool IsNativeSourceUltimateCorn943_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==943&&FusionUsesSource41Plant(943);}
bool CanInvokeNativeSourceUltimateCorn943_41(const Plant*p){return IsNativeSourceUltimateCorn943_41(p)&&GetNativePlantData(p)->sourceAttack41.timeline.ready&&UltimateCorn943Bindings41(const_cast<Plant*>(p));}
bool InvokeNativeSourceUltimateCorn943_41(Plant*p,bool anim,bool alternate,Projectile*&q){
 q=nullptr;if(!CanInvokeNativeSourceUltimateCorn943_41(p))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 // Shooter.AnimShoot calls OnShoot/Event5; inherited AnimShoot2 goes straight
 // to virtual Shoot2 and must not manufacture a second Event5 callback.
 if(anim&&!alternate&&!DispatchNativeSourcePlantOnShoot41(p,true))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;
 q=Thrower41One(p,p->mRow,0,alternate,0,true);return true;
}
bool InitializeNativeSourceUltimateCorn943_41(Plant*p){
 if(!UltimateCorn943Bindings41(p))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(943);if(!def)return false;
 const float origin=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const float initial=def->attackIntervalSeconds*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,initial))return false;d=GetNativePlantData(p);d->animationSpeed=origin;d->sourceAttributeCount41=0;
 d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=d->damageStage=0;d->idleSeconds=0;d->shootSeconds=-1;
 auto&t=d->sourceAttack41.timeline;t={};t.ready=true;t.phase=SourceAttackPhase41::ShooterEmpty;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;p->SetSleeping(false);p->mWakeUpCounter=0;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceUltimateCorn943_41(Plant*p){
 if(!IsNativeSourceUltimateCorn943_41(p))return false;if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 auto*d=GetNativePlantData(p);if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter||!d->sourceAttack41.timeline.ready)return true;
 if(!StepNativeSourceAttack41(p,.01f,1,false))return true;
 const bool active=p->mIsOnBoard&&!p->mIsAsleep&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE&&!NativePlantDisabled363(p);if(!active)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!(p->mBoard->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;
  if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!InvokeNativeSourceUltimateCorn943_41(p,true,false,q))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);}
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceAttack41;s.countdown-=.01f*(1.f+s.speedAdder);
 if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);
  if(Thrower8Enemy41(p,p->mRow,true)){const int denominator=GetNativeDefenderCornDenominator(p,4);
   if(RandRangeInt(0,denominator-1)==0)s.timeline.shoot2Queued=true;else s.timeline.shootQueued=true;}}
 d->idleSeconds+=.01f*d->animationSpeed;if(d->idleSeconds>=4)d->idleSeconds=std::fmod(d->idleSeconds,4.f);
 (void)AdvanceNativeSourcePlantGraph41(key,SourceUltimateCorn943Graph41::profile,.01f,true,UltimateCorn943Event41);return true;
}
bool GetNativeSourceUltimateCorn943Pose41(const Plant*p,SourceAttackTimelinePose41&out){
 if(!IsNativeSourceUltimateCorn943_41(p))return false;const auto*d=GetNativePlantData(p);const auto&profile=SourceUltimateCorn943Graph41::profile;const auto&t=d->sourceAttack41.timeline;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,true))return false;FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&time){const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=clip.nativeTrack;
  const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));time=rate>0?float((double(loops)*clip.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
