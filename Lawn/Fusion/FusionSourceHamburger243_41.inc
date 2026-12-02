namespace {
bool Hamburger243Plant41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==243&&FusionUsesSource41Plant(243);}
bool Hamburger243Bindings41(Plant*p)
{
 if(!Hamburger243Plant41(p)||!Host(p)||p->mDead||!p->mIsOnBoard||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 for(uint16_t kind:{0,9,15,21,24,28,37,39,55,59,60,86,25,26,27})if(!Hamburger243Effects41(p->mBoard,kind))return false;
 for(uint16_t sound:{0,1,2,3,4,12,13,14,15,59,60,61,70,100,104,105})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
 return true;
}
Projectile* Hamburger243Shoot1_41(Plant*p)
{
 if(!Hamburger243Bindings41(p))return nullptr;Shooter33Owner41 owner(p);const auto*d=GetNativePlantData(p);const int stage=d->sourcePlantStage41;
 if(!SourceHamburger243Stage41(stage))return nullptr;
 // The weighted list is literal source insertion order. No capability filtering.
 std::vector<uint16_t>pool={0,0,0,0,39,9};
 if(stage==1)pool.insert(pool.end(),{37,55,28});
 else if(stage==2)pool.insert(pool.end(),{59,86,37,55,28});
 else if(stage==3)pool.insert(pool.end(),{60,15,21,24,59,86,37,55,28});
 const uint16_t kind=pool[size_t(RandRangeInt(0,int(pool.size())-1))];
 int raw=0;float x=0,y=0;if(!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,"Shoot",x,y)||
  int64_t(raw)+SourceHamburger243Bonus41(stage)>(std::numeric_limits<int>::max)())return nullptr;
 auto*q=CreateHamburger243Projectile41(p,kind,raw+SourceHamburger243Bonus41(stage),x+.1f*float(kFusionBasePixelsX),y);if(!q)return nullptr;
 Shooter33ProjectileKey41 original(q);
 if(kind==0){const int torch=RandRangeInt(0,3);if(torch!=3)(void)FireHamburger243Peas41(p,q,uint16_t(25+torch),20+torch*10);}
 if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 // Source ignores FirePeas's new return value and returns its original object,
 // including the retained destroyed original after a successful conversion.
 return original.P(false);
}
bool Hamburger243AnimShoot41(Plant*p,Projectile*&returned)
{
 returned=nullptr;if(!Hamburger243Bindings41(p))return false;Shooter33Owner41 owner(p);
 auto parent=GetNativePlantData(p)->sourceAttack41.parent;SourceShooterParent41Plan plan;
 if(!TrySourceShooterParent41(parent,false,false,false,true,plan))return false;GetNativePlantData(p)->sourceAttack41.parent=parent;
 if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;
 if((p=owner.P()))returned=Hamburger243Shoot1_41(p);return true;
}
bool Hamburger243Shoot2_41(Plant*p,Projectile*&returned)
{returned=nullptr;return GetNativePlantData(p)->sourcePlantStage41<=0||Hamburger243AnimShoot41(p,returned);}
bool Hamburger243Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 const auto*d=GetNativePlantData(p);Projectile*q=nullptr;
 switch(event){
 case FusionSourceGraph313Event::PlantAnimShoot41:return Hamburger243AnimShoot41(p,q);
 case FusionSourceGraph313Event::PlantAnimShoot2_41:return Hamburger243Shoot2_41(p,q);
 case FusionSourceGraph313Event::PlantAnimShoot3_41:return d->sourcePlantStage41<=1||Hamburger243AnimShoot41(p,q);
 case FusionSourceGraph313Event::PlantAnimShoot4_41:return d->sourcePlantStage41<=2||Hamburger243AnimShoot41(p,q);
 default:return false;
 }
}
bool InitializeHamburger243_41(Plant*p)
{
 if(!Hamburger243Bindings41(p))return false;auto*d=GetNativePlantData(p);if(!SourceHamburger243Stage41(d->sourcePlantStage41))return false;
 const float speed=RandRangeFloat(.9f,1.1f),countdown=3.f*RandRangeFloat(.2f,.8f),produce=RandRangeFloat(4.f,7.f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,countdown))return false;d=GetNativePlantData(p);
 d->sourceAttack41.interval=SourceHamburger243Interval41(d->sourcePlantStage41);auto&t=d->sourceAttack41.timeline;
 t.ready=true;t.phase=SourceAttackPhase41::HamburgerIdle4_41;
 d->sourceHamburger243_41.produceRemaining=produce;d->sourceHamburger243_41.producePending=-1;
 d->animationSpeed=speed;d->idleSeconds=0;d->shootSeconds=-1;d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=d->sourceAttributeCount41=0;
 d->sourceAttribute41={};p->mPlantMaxHealth=1000*(d->sourcePlantStage41+1);
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool Hamburger243Produce41(Plant*p)
{
 Shooter33Owner41 owner(p);auto&s=GetNativePlantData(p)->sourceHamburger243_41;
 // Invoke's existing pending delay advances separately from ProducerUpdate.
 if(s.producePending>=0){s.producePending-=.01f;if(s.producePending<=0){s.producePending=-1;
   LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.3f,1.f);
   (void)EmitNativeSourceSun(p,0,false);p=owner.P();if(!p)return true;}}
 auto&next=GetNativePlantData(p)->sourceHamburger243_41;next.produceRemaining-=.01f;
 if(next.produceRemaining<0){next.produceRemaining=25.f+float(RandRangeInt(-2,2));next.producePending=.5f;}
 return true; // Actual SunBright IEnumerator is a deferred material-flash cosmetic.
}
bool UpdateHamburger243_41(Plant*p)
{
 if(!Hamburger243Plant41(p))return false;if(!Host(p)||p->mDead)return true;Shooter33Owner41 owner(p);
 if(GetNativePlantData(p)->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter)return true;
 if(!StepNativeSourceAttack41(p,.01f,1,false)||!Hamburger243Produce41(p))return true;
 p=owner.P();if(!p||!Hamburger243Bindings41(p)||p->mIsAsleep||p->mSquished||NativePlantDisabled363(p))return true;
 auto*d=GetNativePlantData(p);
 if(!(p->mBoard->mMainCounter&1)){
  auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!Hamburger243AnimShoot41(p,q))return true;}p=owner.P();if(!p)return true;d=GetNativePlantData(p);
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;
 }
 d->sourceAttack41.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(d->sourceAttack41.countdown<0){d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);
  if(Shooter33BaseShootable41(p))d->sourceAttack41.timeline.shootQueued=true;}
 (void)AdvanceNativeSourcePlantGraph41(owner.key,hamburger243profile,.01f,false,Hamburger243Event41);return true;
}
}
bool ReadNativeSourceHamburger243Graph41(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=243||!SourceHamburger243Stage41(d->sourcePlantStage41))return false;input.plantStage24341=d->sourcePlantStage41;return true;}
bool IsNativeSourceHamburger243Plant41(const Plant*p){return Hamburger243Plant41(p);}
bool CanFeedNativeSourceHamburger243_41(const Plant*p,uint16_t food)
{const auto*d=GetNativePlantData(p);return Hamburger243Plant41(p)&&p&&!p->mDead&&p->mIsOnBoard&&p->mPlantHealth>0&&d->sourceAttack41.timeline.ready&&SourceHamburger243Food41(d->sourcePlantStage41)==food;}
bool FeedNativeSourceHamburger243_41(Plant*p,uint16_t food)
{
 if(!Host(p)||!CanFeedNativeSourceHamburger243_41(p,food))return false;Shooter33Owner41 owner(p);auto*d=GetNativePlantData(p);
 ++d->sourcePlantStage41;d->sourceAttack41.interval=SourceHamburger243Interval41(d->sourcePlantStage41);
 p->mPlantMaxHealth=1000*(d->sourcePlantStage41+1);
 // Real virtual Recover(newMaximum,Normal,particle=true,continuous=false).
 return RecoverNativeSourcePlant41(p,p->mPlantMaxHealth)||!owner.World();
}
bool GetNativeSourceHamburger243Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!Hamburger243Plant41(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;
 if(!t.ready)return false;if(!SourcePlantGraph41TimelineValid(hamburger243profile,t,d->batchShotCount,false))return false;out={};
 out.state=hamburger243graph.states[SourcePlantGraph41Index(hamburger243profile,t.phase)].nativeTrack;out.seconds=t.seconds/d->animationSpeed;
 if(t.blending){out.outgoing=hamburger243graph.states[SourcePlantGraph41Index(hamburger243profile,t.outgoing)].nativeTrack;
  out.outgoingSeconds=t.outgoingSeconds/d->animationSpeed;out.incomingWeight=t.fadeElapsed/t.fadeDuration;}
 return true;
}
bool RestoreNativeSourceHamburger243Clock41(Plant*p)
{
 if(!Hamburger243Plant41(p)||!Host(p)||p->mDead)return false;auto*d=GetNativePlantData(p);
 // Actual TryBeActive overwrites both attack and production countdowns, no RNG.
 d->sourceHamburger243_41.produceRemaining=25.f;return TrySourceMutableAttackReenabled41(d->sourceAttack41);
}
