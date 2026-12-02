namespace {
bool NutGatling1423Plant41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1423&&FusionUsesSource41Plant(1423);}
bool NutGatling1423Bindings41(Plant*p)
{
 float x=0,y=0;return NutGatling1423Plant41(p)&&Live(p)&&NativeSourcePlantDamage41WorldSupported(p->mBoard)&&
  NativeSourcePlantShootEvent5Bindings41(p->mBoard)&&GetNativeSourcePlantNodePoint(p,"paokou3_mid",x,y)&&
  EnsureNativeProjectileVisuals(p->mBoard,2)&&CanCreateNativeRollingActor269(p->mBoard,255);
}
bool NutGatling1423Start41(Plant*p)
{
 Gatling41Owner owner(p);if(!owner.bound)return false;auto*d=GetNativePlantData(p);
 d->sourceGatlingTimer41=5.f;if(!SetNativeSourcePlantFlashCountDown41(p,5.f))return false;
 d->batchMode=1; // Actual SetTrigger(superShoot), retained until New State consumes it.
 if(!RecoverNativeSourcePlant41(p,p->mPlantMaxHealth))return false;
 if(!(p=owner.P()))return true;return AddNativeSourcePlantShield41(p,float(p->mPlantMaxHealth/4));
}
Projectile* NutGatling1423Shoot1_41(Plant*p)
{
 if(!NutGatling1423Bindings41(p))return nullptr;Gatling41Owner owner(p);
 if(RandRangeInt(0,99)<2){(void)NutGatling1423Start41(p);return nullptr;}
 float x=0,y=0;int raw=0;if(!GetNativeSourcePlantNodePoint(p,"paokou3_mid",x,y)||!GetNativeSourceAttackDamage41(p,raw))return nullptr;
 auto*q=CreateNativeSourcePeaNut2_41(p,raw,x+.1f*float(kFusionBasePixelsX),y,(std::numeric_limits<int>::max)());
 if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return q;
}
bool NutGatling1423Shoot2_41(Plant*p)
{
 if(!NutGatling1423Bindings41(p))return false;Gatling41Owner owner(p);
 auto*child=SpawnNativeRollingActor269(p->mBoard,255,p->mPlantCol,p->mRow);if(!child)return false;
 if(!(p=owner.P()))return true;
 // Actual assignment +552 copies the Dictionary reference, followed by this
 // child's own ModifyDamage(53,0,false). Parent cached attackDamage is untouched.
 return ShareNativeSourcePlantDamageDictionary41(p,child)&&ModifyNativeSourcePlantDamage41(child,53,0.f,false);
}
bool NutGatling1423Anim41(Plant*p,Projectile*&returned,bool secondary=false)
{
 returned=nullptr;if(!NutGatling1423Bindings41(p))return false;Gatling41Owner owner(p);
 if(secondary){
  // Shooter.AnimShoot2 calls virtual Shoot2 directly; no OnShoot/Event5 prefix.
  return NutGatling1423Shoot2_41(p);
 }
 if(!DispatchNativeSourcePlantOnShoot41(p))return false;if((p=owner.P()))returned=NutGatling1423Shoot1_41(p);return true;
}
bool NutGatling1423Event41(Plant*p,FusionSourceGraph313Event e,int32_t)
{Projectile*q=nullptr;return e==FusionSourceGraph313Event::PlantAnimShoot41?NutGatling1423Anim41(p,q):
 e==FusionSourceGraph313Event::PlantAnimShoot2_41?NutGatling1423Anim41(p,q,true):false;}
bool NutGatling1423Attribute41(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;Gatling41Owner owner(p);float x=0,y=0;int raw=0;
 if(!GetNativeSourcePlantNodePoint(p,"paokou3_mid",x,y)||!GetNativeSourceAttackDamage41(p,raw))return false;
 // Inherited SuperSnowGatling.AttributeEvent. The ordinary own chance branch
 // does not call it, but a real existing public SuperShoot may arm this clock.
 for(int i=0;i<3;++i){const float a=RandRangeFloat(-15,15),speed=RandRangeFloat(12,14),dx=RandRangeFloat(-.1f,.1f),dy=RandRangeFloat(-.1f,.1f);
  if(!(p=owner.P()))return true;
  (void)SourceGatlingRage41Emit(p,2,raw,x+dx*float(kFusionBasePixelsX),y-dy*float(GetNativeFusionPixelsY(key.board)),speed,a,16);}
 if(!(p=owner.P()))return true;LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 if(!(p=owner.P()))return true;auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,d->sourceGatlingTimer41==0&&!d->batchBagCount?0.f:.02f,next))return false;
 d->sourceAttribute41=next;return true;
}
bool InitializeNutGatling1423_41(Plant*p)
{
 if(!NutGatling1423Bindings41(p))return false;auto*d=GetNativePlantData(p);SourcePlantAttack41State s;
 const float speed=RandRangeFloat(.9f,1.1f),countdown=1.5f*RandRangeFloat(.2f,.8f);
 if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::Shooter,30,1.5f,countdown,s))return false;
 s.timeline.ready=true;s.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 auto next=*d;next.sourceAttack41=std::move(s);next.sourceGatlingTimer41=0;next.sourceAttribute41={true,0,-1,0,false,0};next.sourceAttributeCount41=0;
 next.animationSpeed=speed;next.idleSeconds=0;next.shootSeconds=-1;next.damageStage=0;
 next.batchMode=next.batchShotCount=next.batchBagCount=next.batchRageTicks=0;
 if(!NativePlantSourceAttack41Valid(next))return false;*d=std::move(next);
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool UpdateNutGatling1423_41(Plant*p)
{
 if(!NutGatling1423Plant41(p))return false;if(!Host(p)||p->mDead)return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter||!NutGatling1423Bindings41(p))return true;
 Gatling41Owner owner(p);const bool active=!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p)&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;
 if(!StepNativeSourceAttack41(p,.01f,1.f,false))return true;
 if(active&&!(p->mBoard->mMainCounter&1)){
  auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!NutGatling1423Anim41(p,q))return true;}
  if(!(p=owner.P()))return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;
 }
 if(active&&d->sourceGatlingTimer41==0){auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
  if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);if(Shooter33BaseShootable41(p))s.timeline.shootQueued=true;}}
 if(AdvanceNativeAttributeClock41(p,.01f,NutGatling1423Attribute41)==NativeAttributeStep41Result::Refused||!(p=owner.P()))return true;d=GetNativePlantData(p);
 if(active&&d->sourceGatlingTimer41>0&&!d->batchBagCount){d->sourceGatlingTimer41-=.01f;if(d->sourceGatlingTimer41<=0)d->sourceGatlingTimer41=0;}
 if(active){d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(owner.key,SourceNutGatling1423Profile41(),.01f,false,NutGatling1423Event41);}return true;
}
}
bool ReadNativeSourceNutGatling1423Parameters41(const Plant*p,FusionSourceGraph313Parameters&params)
{const auto*d=GetNativePlantData(p);if(!NutGatling1423Plant41(p))return false;if(d->batchMode)params.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot2);return true;}
bool ConsumeNativeSourceNutGatling1423Parameters41(Plant*p,FusionSourceGraph313TriggerMask consumed)
{if(!NutGatling1423Plant41(p))return false;if(consumed&FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot2))GetNativePlantData(p)->batchMode=0;return true;}
bool IsNativeSourceNutGatling1423_41(const Plant*p){return NutGatling1423Plant41(p);}
bool GetNativeSourceNutGatling1423Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!NutGatling1423Plant41(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;out={};
 if(!t.ready&&d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound)return true;
 if(!SourcePlantGraph41TimelineValid(SourceNutGatling1423Profile41(),t,d->batchShotCount,false))return false;
 if(t.phase!=SourceAttackPhase41::ShooterEmpty){out.state=t.phase==SourceAttackPhase41::ShooterShoot?"shoot":"superShoot";out.seconds=t.seconds/d->animationSpeed;}return true;
}
