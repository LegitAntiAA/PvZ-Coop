namespace {
bool Jala312Plant41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==312&&FusionUsesSource41Plant(312);}
bool Jala312Bindings41(Plant*p)
{
 if(!Jala312Plant41(p)||!Host(p)||p->mDead||!p->mIsOnBoard||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 float x=0,y=0;return GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&GetNativeSourcePlantNodePoint(p,"head/SpitMouth/Shoot",x,y)&&
  EnsureNativeProjectileVisuals(p->mBoard,261)&&EnsureNativeProjectileVisuals(p->mBoard,262);
}
bool Jala312Entering41(const Plant*p){return GetNativePlantData(p)->sourceAttack41.timeline.phase==SourceAttackPhase41::ShooterEmpty;}
bool Jala312Shoot41(Plant*p,Projectile*&returned)
{
 returned=nullptr;if(Jala312Entering41(p))return true;Shooter33Owner41 owner(p);auto*d=GetNativePlantData(p);const bool dragon=d->sourceJalaGatling312_41.dragon;
 const int count=SniperLeavesI32_41(uint32_t(d->sourceShootingLevel41)*uint32_t(dragon?4:2)+uint32_t(dragon?5:10));
 const int raw=SniperLeavesI32_41(uint32_t(d->sourceAttack41.damage)*uint32_t(dragon?5:1));
 if(count==1)return false; // Actual0/0 fan angle is nonfinite, outside the finite native physics receiver.
 if(count>0&&size_t(count)>p->mBoard->mProjectiles.mMaxSize-p->mBoard->mProjectiles.mSize)return false;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"head/SpitMouth/Shoot",x,y))return false;
 // Ordinary supported world has no TU12028/12029 activation. Exact FanAngle40.
 for(int i=0;i<count;++i){p=owner.P(false);if(!p)return true;const float fraction=float(i)/float(count-1);
  auto*q=CreateJala312Projectile41(p,dragon?262:261,raw,x,y,-20.f+40.f*fraction);if(!q)return false;if(!returned)returned=q;
 }
 if(returned&&owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,dragon?156:uint16_t(RandRangeInt(3,4)),.5f,1.f);
 p=owner.P(false);if(!p)return true;d=GetNativePlantData(p);
 if(!dragon)d->sourceAttributeCount41=SniperLeavesI32_41(uint32_t(d->sourceAttributeCount41)+1u);
 else {d->sourceAttributeCount41=SniperLeavesI32_41(uint32_t(d->sourceAttributeCount41)-3u);if(d->sourceAttributeCount41<1){d->sourceAttributeCount41=0;d->sourceJalaGatling312_41.dragon=false;}}
 d->sourceJalaGatling312_41.backAlpha=(std::clamp)(float(d->sourceAttributeCount41)/100.f,0.f,1.f);
 return true;
}
bool Jala312AnimShoot41(Plant*p,Projectile*&returned)
{
 returned=nullptr;if(!Jala312Bindings41(p))return false;Shooter33Owner41 owner(p);auto parent=GetNativePlantData(p)->sourceAttack41.parent;SourceShooterParent41Plan plan;
 if(!TrySourceShooterParent41(parent,false,false,false,true,plan))return false;GetNativePlantData(p)->sourceAttack41.parent=parent;
 if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;p=owner.P();return !p||Jala312Shoot41(p,returned);
}
bool Jala312Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{if(event!=FusionSourceGraph313Event::PlantAnimShoot41)return false;Projectile*q=nullptr;return Jala312AnimShoot41(p,q);}
bool InitializeJala312_41(Plant*p)
{
 if(!Jala312Bindings41(p)||!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,.33f*RandRangeFloat(.2f,.8f)))return false;
 auto*d=GetNativePlantData(p);d->animationSpeed=RandRangeFloat(.9f,1.1f);d->idleSeconds=0;d->shootSeconds=-1;d->damageStage=0;
 d->batchMode=d->batchBagCount=d->batchRageTicks=d->batchShotCount=d->sourceAttributeCount41=0;d->sourceAttribute41={};d->sourceJalaGatling312_41={};
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->sourceJalaGatling312_41.secondary.ready=true;d->sourceJalaGatling312_41.secondary.phase=SourceAttackPhase41::ShooterEmpty;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool UpdateJala312_41(Plant*p)
{
 if(!Jala312Plant41(p))return false;if(!Host(p)||p->mDead)return true;auto*d=GetNativePlantData(p);if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter)return true;
 if(!StepNativeSourceAttack41(p,.01f,1,false)||!Jala312Bindings41(p)||p->mIsAsleep||p->mSquished||NativePlantDisabled363(p))return true;Shooter33Owner41 owner(p);
 if(!(p->mBoard->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;
  if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!Jala312AnimShoot41(p,q))return true;}p=owner.P();if(!p)return true;d=GetNativePlantData(p);
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;
 }
 if(!Jala312Entering41(p)){
  // Own UpdateAttackCountDown642280 reads SpeedAdder, halves dragon countdown.
  d->sourceAttack41.countdown-=.01f*(d->sourceAttack41.speedAdder+1.f)*(d->sourceJalaGatling312_41.dragon?.5f:1.f);
  if(d->sourceAttack41.countdown<0){d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);
   if(Shooter33BaseShootable41(p))d->sourceAttack41.timeline.shootQueued=true;}
 }
 const SourcePlantGraph41Profile*layers[]={&SourceJala312_41::profile,&SourceJala312_41::sideProfile};const bool secondary[]={false,false};
 (void)AdvanceNativeSourcePlantGraphs41(owner.key,layers,2,.01f,secondary,Jala312Event41);
 if((p=owner.P()))GetNativePlantData(p)->idleSeconds+=.01f;return true;
}
}
bool ReadNativeSourceJala312SideInput41(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=312)return false;input.triggers=d->sourceAttack41.timeline.shootQueued?FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot):FusionSourceGraph313TriggerMask{};return true;}
bool ReadNativeSourceJala312SideState41(const Plant*p,SourceAttackTimeline41&t,uint32_t&events)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=312)return false;t=d->sourceJalaGatling312_41.secondary;events=d->sourceJalaGatling312_41.secondaryEvents;return true;}
bool WriteNativeSourceJala312SideState41(Plant*p,const SourceAttackTimeline41&t,uint32_t events)
{auto*d=GetNativePlantData(p);if(!d||d->kind!=312)return false;d->sourceJalaGatling312_41.secondary=t;d->sourceJalaGatling312_41.secondaryEvents=events;return true;}
bool TryActivateNativeSourceJalaGatling312_41(Plant*p)
{
 if(!Jala312Bindings41(p)||p->mIsAsleep||p->mSquished||NativePlantDisabled363(p))return false;auto*d=GetNativePlantData(p);if(d->batchMode)return false;
 if(!d->sourceJalaGatling312_41.dragon&&d->sourceAttributeCount41<3)return false;d->sourceJalaGatling312_41.dragon=!d->sourceJalaGatling312_41.dragon;return true;
}
bool IsNativeSourceJalaGatling312_41(const Plant*p){return Jala312Plant41(p);}
bool RestoreNativeSourceJalaGatling312Clock41(Plant*p)
{if(!Jala312Plant41(p)||!Host(p)||p->mDead)return false;auto&s=GetNativePlantData(p)->sourceAttack41;s.countdown=s.interval;return true;}
bool GetNativeSourceJalaGatling312Pose41(const Plant*p,SourceAttackTimelinePose41&out,bool secondary)
{
 const auto*d=GetNativePlantData(p);if(!Jala312Plant41(p)||!d->sourceAttack41.timeline.ready)return false;
 const auto&profile=secondary?SourceJala312_41::sideProfile:SourceJala312_41::profile;
 const auto&t=secondary?d->sourceJalaGatling312_41.secondary:d->sourceAttack41.timeline;const auto events=secondary?d->sourceJalaGatling312_41.secondaryEvents:d->batchShotCount;
 if(!SourcePlantGraph41TimelineValid(profile,t,events,false))return false;FusionSourceGraph313Parameters input;
 if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;
  const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));time=name&&rate>0?float((double(loops)*s.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
