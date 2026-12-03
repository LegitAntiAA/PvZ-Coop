namespace {
Plant* Spring940Allocated41(const NativePlant41Key&key)
{NativePlant41Facts facts;return TryReadNativePlant41(key,facts)?key.board->mPlants.DataArrayTryToGet(key.fullUid):nullptr;}
Zombie* Spring940Target41(Plant*p){return FindNativeSourceSpring940Target41(p);}
bool Spring940Shoot41(Plant*p,bool manual,Projectile**created=nullptr)
{
 if(!manual){auto*shot=EmitNativeSourceThrowerBase940_41(p);if(created)*created=shot;return true;}
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*d=GetNativePlantData(p);float x=0,y=0,tx=0,ty=0,vx=0,vy=0,sx=0,sy=0;
 if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y)||!p->GetShadowCenter(sx,sy))return false;
 int row=p->mRow;
 if(manual){tx=d->sourceSpring940_41.aimX;ty=d->sourceSpring940_41.aimY;row=key.board->PixelToGridYKeepOnBoard(int(tx),int(ty));}
 else {auto*z=Spring940Target41(p);if(!z)return true;row=z->mRow;if(!QueryNativeSourceZombieColliderPosition41(z,tx,ty)||!QueryNativeSourceZombieKinematics41(z,vx,vy))return false;}
 int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;
 const float extra=float(raw/2)*d->sourceMelonFumeTimer41;if(!std::isfinite(extra)||extra<float((std::numeric_limits<int>::min)())||extra>=2147483648.f)return false;
 raw=std::bit_cast<int32_t>(uint32_t(raw)+uint32_t(int32_t(extra)));
 if(manual)raw=std::bit_cast<int32_t>(uint32_t(raw)*2u);if(raw<0)return false;
 FusionLobberLaunch launch;if(!TryMakeFusionLobberVelocityLaunch({x,y},{tx,ty},{vx,vy},1.5,nullptr,launch,GetNativeFusionPixelsY(key.board)))return false;
 const float baseline=sy+float(key.board->GridToPixelY(p->mPlantCol,row)-key.board->GridToPixelY(p->mPlantCol,p->mRow));
 auto*shot=EmitNativeSourceSpringMelon111_41(key.board,row,baseline,launch,raw,940,0,d->sourceShootingLevel41,GetNativeSourceMelonSputter41(p),p,false);
 if(!shot)return false;shot->mRotation=std::atan2(-shot->mVelZ/float(GetNativeFusionPixelsY(key.board)),shot->mVelX/float(kFusionBasePixelsX));const auto shotUid=key.board->mProjectiles.DataArrayGetID(shot);const auto shotNet=shot->mNetId;p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);SourceAttributeClock41 next;
 if(TryAssignSourceAttributeCountdown41(d->sourceAttribute41,1,next))d->sourceAttribute41=next;d->sourceMelonFumeTimer41=0;
 if(!manual)LawnNet::NetPlaySourceSound284(key.app,uint16_t(3+Sexy::Rand(2)),.5f,1.f);
 if(created&&key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial){auto*q=key.board->mProjectiles.DataArrayTryToGet(shotUid);if(q&&!q->mDead&&q->mNetId==shotNet)*created=q;}
 return true;
}
bool Spring940OnShoot41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto next=GetNativePlantData(p)->sourceAttack41.parent;SourceShooterParent41Plan plan;
 if(!TrySourceShooterParent41(next,true,false,false,true,plan)||(plan.event5&&!NativeSourcePlantShootEvent5Bindings41(key.board)))return false;
 GetNativePlantData(p)->sourceAttack41.parent=next;if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;
 p=ResolveNativeAttributePlant41(key);return !p||Spring940Shoot41(p,false);
}
bool Spring940Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 if(event==FusionSourceGraph313Event::PlantDefaultStatus41){GetNativePlantData(p)->batchMode=0;return true;}
 if(event==FusionSourceGraph313Event::PlantAnimShoot41)return Spring940OnShoot41(p);
 return event==FusionSourceGraph313Event::PlantAnimShootByMouse41&&Spring940Shoot41(p,true);
}
bool Spring940Attribute41(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return false;auto*d=GetNativePlantData(p);
 if(!d->batchMode){d->sourceSpring940_41.chargeQueued=true;d->batchMode=17;}
 SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,1,next))return false;d->sourceAttribute41=next;return true;
}
}
bool ReadNativeSourceSpring940Parameters41(const Plant*p,FusionSourceGraph313Parameters&out)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=940)return false;if(d->sourceSpring940_41.chargeQueued)out.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantSpringCharge41);return true;}
bool ConsumeNativeSourceSpring940Parameters41(Plant*p,FusionSourceGraph313TriggerMask mask)
{auto*d=GetNativePlantData(p);if(!d||d->kind!=940)return false;if(mask&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantSpringCharge41))d->sourceSpring940_41.chargeQueued=false;return true;}
bool InitializeNativeSourceSpring940_41(Plant*p)
{
 auto*d=GetNativePlantData(p);if(!d||d->kind!=940)return false;const float origin=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const float initial=6*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,initial))return false;d=GetNativePlantData(p);d->animationSpeed=origin;d->sourceMelonFumeTimer41=0;d->sourceSpring940_41={};
 d->sourceAttribute41={true,1,-1,0,false,0};d->sourceAttributeCount41=0;d->batchMode=d->batchBagCount=d->batchRageTicks=d->batchShotCount=d->damageStage=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 auto&t=d->sourceAttack41.timeline;t={};t.ready=true;t.phase=SourceAttackPhase41::ShooterEmpty;
 p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;
 for(uint16_t sound:{uint16_t(3),uint16_t(4),uint16_t(40),uint16_t(59),uint16_t(60)})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
 float x=0,y=0;return EnsureNativeProjectileVisuals(p->mBoard,111)&&GetNativeSourcePlantNodePoint(p,"Shoot",x,y);
}
bool UpdateNativeSourceSpring940_41(Plant*p)
{
 if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!StepNativeSourceAttack41(p,.01f,1.f,false))return true;
 auto*d=GetNativePlantData(p);if(!(key.board->mMainCounter&1)){auto next=d->sourceAttack41.parent;bool direct=false;
  if(!TryBeginSourceShooterFixed41(next,.02f,true,direct))return true;d->sourceAttack41.parent=next;
  if(direct&&!Spring940OnShoot41(p))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);(void)TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true);}
 auto&s=d->sourceAttack41;s.countdown-=.01f*(1+s.speedAdder);
 if(d->batchMode==17&&d->sourceMelonFumeTimer41>1.5f&&s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);if(Spring940Target41(p))s.timeline.shootQueued=true;}
 d->sourceMelonFumeTimer41=(std::min)(30.f,d->sourceMelonFumeTimer41+.01f*(1+s.speedAdder));
 d->idleSeconds=std::fmod(d->idleSeconds+.01f*d->animationSpeed,.4166667f);
 (void)AdvanceNativeAttributeClock41(p,.01f,Spring940Attribute41);p=ResolveNativeAttributePlant41(key);
 if(p)(void)AdvanceNativeSourcePlantGraph41(key,SourceSpring940Graph41::profile,.01f,false,Spring940Event41);return true;
}
Projectile* PublicShootNativeSourceSpring940_41(Plant*p)
{
 const auto*d=GetNativePlantData(p);NativePlant41Key key;if(!d||d->kind!=940||!FusionUsesSource41Plant(940)||p->mDead||p->mNetGhost||!TryBindNativePlant41(p,key)||key.app->NetIsClient())return nullptr;
 Projectile*created=nullptr;(void)Spring940Shoot41(p,false,&created);return created;
}
bool CanAimNativeSourceSpring940_41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==940&&FusionUsesSource41Plant(940)&&d->sourceAttack41.timeline.ready&&d->batchMode==17;}
bool ShootByMouseNativeSourceSpring940_41(const NativePlant41Key&key,float x,float y)
{
 auto*p=Spring940Allocated41(key);auto*d=GetNativePlantData(p);if(!d||key.kind!=940||!FusionUsesSource41Plant(940)||key.app->NetIsClient()||p->mNetGhost||!NativeSourceDamage41WorldSupported(key.board)||GetNativeContext(key.board)->adventureTeardown||!std::isfinite(x+y)||std::abs(x)>8192||std::abs(y)>8192)return false;
 if(d->batchMode!=17)return true;d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);
 d->sourceAttack41.timeline.shoot2Queued=true;d->sourceSpring940_41.aimX=x;d->sourceSpring940_41.aimY=y;return true;
}
bool AimNativeSourceSpring940_41(Plant*p,float x,float y)
{NativePlant41Key key;return CanAimNativeSourceSpring940_41(p)&&TryBindNativePlant41(p,key)&&ShootByMouseNativeSourceSpring940_41(key,x,y);}
bool GetNativeSourceSpring940Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=940||!d->sourceAttack41.timeline.ready)return false;const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceSpring940Graph41::profile;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&clock){const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=clip.nativeTrack;clock=(float(double(loops)*clip.duration)+seconds)/(clip.speed*(clip.speedParameter?d->animationSpeed:1));};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
