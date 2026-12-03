namespace Apple223Native41 {
bool Host(Plant*p){return IsNativeSourceApple223_41(p)&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
bool NoEvent(Plant*,FusionSourceGraph313Event,int32_t){return false;}
}
bool IsNativeSourceApple223_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==223&&FusionUsesSource41Plant(223);}
bool InitializeNativeSourceApple223_41(Plant*p){
 if(!Apple223Native41::Host(p)||!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0.f))return false;
 auto*d=GetNativePlantData(p);d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);
 d->sourceAttributeCount41=0;d->sourceAttribute41={true,0,-1,0,false,0};d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->shootSeconds=-1;d->idleSeconds=0;
 p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceApple223_41(Plant*p){
 if(!IsNativeSourceApple223_41(p))return false;if(!Apple223Native41::Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 auto*d=GetNativePlantData(p);const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished;
 // Apple.FixedUpdate49E0B0 first calls Plant.FixedUpdate, then checks the
 // genuine Active property and attributeCountdown==0. Increment is once per
 // physics tick, independent of animation/attribute speed multipliers.
 if(!(p->mBoard->mMainCounter&1)&&active){
  NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
  (void)AdvanceNativeAttributeClock41(p,.02f,[](const NativePlant41Key&){return true;});
  p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
  if(d->sourceAttribute41.remaining==0&&d->sourceAttributeCount41<4000)++d->sourceAttributeCount41;
 }
 if(active){NativePlant41Key key;if(TryBindNativePlant41(p,key)){d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,SourceApple223Graph41(),.01f,false,Apple223Native41::NoEvent);}}
 return true;
}
bool InsteadNativeSourceApple223_41(Plant*p,int raw){
 if(!Apple223Native41::Host(p))return false;auto*d=GetNativePlantData(p);if(d->sourceAttributeCount41<1)return false;
 d->sourceAttributeCount41=SourcePlantDamage41Subtract(d->sourceAttributeCount41,raw);
 // 4D7C90 is set_AttributeCountdown, not virtual TryBeDisable4D44A0.
 // Only regeneration pauses; the source Animator stays active.
 auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;
 if(c&&TryAssignSourceAttributeCountdown41(*c,1.f,next))*c=next;
 if(d->sourceAttributeCount41<1){d->sourceAttributeCount41=0;if(c&&TryAssignSourceAttributeCountdown41(*c,5.f,next))*c=next;}
 return true;
}
bool GetNativeSourceApple223Pose41(const Plant*p,SourceAttackTimelinePose41&out){
 const auto*d=GetNativePlantData(p);if(!IsNativeSourceApple223_41(p)||!d->sourceAttack41.timeline.ready)return false;
 const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceApple223Graph41();FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto&s=profile.graph->states[0];const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));out={};out.state="idle";out.seconds=rate>0?float((double(t.loops)*s.duration+t.seconds)/rate):0;return true;
}
