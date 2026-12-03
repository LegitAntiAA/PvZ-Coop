// SolarCabbage:Thrower, LunarCabbage:SolarCabbage, RedLunarCabbage:LunarCabbage.
// Ordinary world excludes RogueShooting and TravelUltimate22/23/Advanced3001/3.
namespace {
bool SolarLunarBindings41(Plant*p){
 if(!IsNativeSourceSolarLunar41(p)||!Host(p)||p->mDead||!Winter957World(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 const auto*d=GetNativePlantData(p);float x=0,y=0;const uint16_t bullet=d->kind==934?75:d->kind==955?169:170;
 return PrepareNativeGeneratedLobber41(p->mBoard,bullet)&&GetNativeSourcePlantNodePoint(p,d->kind==934?"Shoot":"Cabbagepult_cabbage",x,y)&&
  CanCreateNativeSourceSolarLunar41(p->mBoard,d->kind!=934)&&LawnNet::NetSourceSound284Ready(p->mApp,3)&&LawnNet::NetSourceSound284Ready(p->mApp,4)&&
  LawnNet::NetSourceSound284Ready(p->mApp,66)&&LawnNet::NetSourceSound284Ready(p->mApp,95);
}
bool SolarLunarAttribute41(const NativePlant41Key&){return true;} // Solar61E030 is Rogue-only; Lunar3ED8E0 is literal RET.
bool SolarLunarEvent41(Plant*p,FusionSourceGraph313Event e,int32_t){
 if(e==FusionSourceGraph313Event::PlantAnimShoot41){Projectile*q=nullptr;return InvokeNativeSourceSolarLunar41(p,true,q);}
 auto*d=GetNativePlantData(p);
 if(e==FusionSourceGraph313Event::PlantSolarSuperStart41){d->batchBagCount=14;return true;}
 if(e==FusionSourceGraph313Event::PlantSolarSuperEnd41){d->batchBagCount=0;return true;}
 return false;
}
}
bool IsNativeSourceSolarLunar41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&SourceSolarLunar41Kind(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool RefreshNativeSourceSolarLunarPot41(Plant*p){
 if(!IsNativeSourceSolarLunar41(p)||!Host(p)||p->mDead)return false;
 // Actual CabbagePotEffect8A7CE0(2,1.5) on OnCreate/OnMove. It changes the
 // interval only; the already sampled factory countdown is retained.
 GetNativePlantData(p)->sourceAttack41.interval=GetNativeDefenderPotKind(p)==1112?1.5f:2.f;return true;
}
bool InvokeNativeSourceSolarLunar41(Plant*p,bool animation,Projectile*&returned){
 returned=nullptr;if(!IsNativeSourceSolarLunar41(p)||!SolarLunarBindings41(p)||!GetNativePlantData(p)->sourceAttack41.timeline.ready)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 if(animation&&!DispatchNativeSourcePlantOnShoot41(p,true))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;
 returned=Thrower41One(p,p->mRow,0,false,0,true);return returned!=nullptr;
}
bool InitializeNativeSourceSolarLunar41(Plant*p){
 if(!SolarLunarBindings41(p))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 const float origin=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const float initial=2.f*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,initial))return false;d=GetNativePlantData(p);d->animationSpeed=origin;
 d->sourceAttributeCount41=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=d->damageStage=0;
 d->batchMode=d->kind==934?0:10; // Exact Lunar ctor60D030; private298 is NOT serialized in either prefab.
 d->idleSeconds=0;d->shootSeconds=-1;d->sourceAttribute41={};
 SourceAttributeClock41 clock;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,10,clock))return false;d->sourceAttribute41=clock;
 auto&t=d->sourceAttack41.timeline;t={};t.ready=true;t.phase=SourceAttackPhase41::ShooterEmpty;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mTargetZombieID=ZombieID::ZOMBIEID_NULL;p->mState=STATE_READY;p->SetSleeping(false);p->mWakeUpCounter=0;
 if(d->kind!=934&&!InitializeNativeSourcePlantLight31641(p))return false;
 return RefreshNativeSourceSolarLunarPot41(p)&&NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceSolarLunar41(Plant*p){
 if(!IsNativeSourceSolarLunar41(p))return false;if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 auto*d=GetNativePlantData(p);if(!d->sourceAttack41.timeline.ready||d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter||!StepNativeSourceAttack41(p,.01f,1,false))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(AdvanceNativeAttributeClock41(p,.01f,SolarLunarAttribute41)==NativeAttributeStep41Result::Refused)return true;
 p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
 // Lunar.OnUpdate ordinary branch sees ctor's10 and returns, preserving it.
 const bool active=p->mIsOnBoard&&!p->mIsAsleep&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE&&!NativePlantDisabled363(p);if(!active)return true;
 if(!(p->mBoard->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;
  if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!InvokeNativeSourceSolarLunar41(p,true,q))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);}
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceAttack41;s.countdown-=.01f*(1.f+s.speedAdder);
 if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);if(Thrower8Enemy41(p,p->mRow,false))s.timeline.shootQueued=true;}
 d->idleSeconds=std::fmod(d->idleSeconds+.01f*d->animationSpeed,d->kind==934?4.f:2.f);
 (void)AdvanceNativeSourcePlantGraph41(key,SourceSolarLunarGraph41::Profile(key.kind),.01f,true,SolarLunarEvent41);return true;
}
bool RestoreNativeSourceSolarLunarClock41(Plant*p){if(!IsNativeSourceSolarLunar41(p)||!Host(p)||p->mDead||!p->mIsOnBoard)return false;auto&s=GetNativePlantData(p)->sourceAttack41;s.countdown=s.interval;return true;}
bool GetNativeSourceSolarLunarPose41(const Plant*p,SourceAttackTimelinePose41&out){
 if(!IsNativeSourceSolarLunar41(p))return false;const auto*d=GetNativePlantData(p);const auto&profile=SourceSolarLunarGraph41::Profile(d->kind);const auto&t=d->sourceAttack41.timeline;
 if(!t.ready||!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,true))return false;FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&time){const auto&st=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=st.nativeTrack;const float rate=FusionSourceGraph313Rate(st,FusionSourceGraph313Multiplier(st,input));time=rate>0?float((double(loops)*st.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
bool CanActivateNativeSourceSolarLunarSkill41(const Plant*p){
 return IsNativeSourceSolarLunar41(p)&&GetNativePlantData(p)->sourceAttack41.timeline.ready&&NativeSourcePlantFlashSkillReady41(p)&&
  SolarLunarBindings41(const_cast<Plant*>(p));
}
bool ActivateNativeSourceSolarLunarSkill41(Plant*p){
 if(!CanActivateNativeSourceSolarLunarSkill41(p))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 // Source calls virtual Recover(maxHealth,false,true,false) before sound66,
 // FlashCountDown2 and its real world/super branch. Coin quote stays shared.
 if(!RecoverNativeSourcePlant41(p,p->mPlantMaxHealth))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;
 LawnNet::NetPlaySourceSound284(p->mApp,66,.5f,1);if(!SetNativeSourcePlantFlashCountDown41(p,2))return false;
 auto*d=GetNativePlantData(p);
 if(d->kind==934){if(NativeSourceSolarLunarPresent41(p->mBoard,false)){d->sourceAttack41.timeline.shoot2Queued=true;return RefreshNativeSourceSolar41(p->mBoard);}
  auto*c=GetNativeContext(p->mBoard);c->sourceSolarCountDown41=(std::min)(c->sourceSolarCountDown41,.5f);return true;}
 d->sourceAttack41.timeline.shoot2Queued=true;
 const bool existing=NativeSourceSolarLunarPresent41(p->mBoard,true);if(!existing&&!CreateNativeSourceSolarLunar41(p->mBoard,true))return false;
 if(existing&&!RefreshNativeSourceLunar41(p->mBoard,true))return false;
 if(!existing)LawnNet::NetPlaySourceSound284(p->mApp,95,.5f,1);return true;
}
