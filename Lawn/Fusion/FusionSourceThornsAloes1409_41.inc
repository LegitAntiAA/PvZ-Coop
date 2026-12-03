// Actual ThornsAloes588930/5889E0 and inherited Thrower/Shooter callbacks.
namespace {
bool ThornsAloes1409Bindings41(Plant*p){float x=0,y=0;return IsNativeSourceThornsAloes1409_41(p)&&Host(p)&&!p->mDead&&Winter957World(p->mBoard)&&
 NativeSourcePlantShootEvent5Bindings41(p->mBoard)&&GetNativeSourcePlantNodePoint(p,"Shoot",x,y)&&
 EnsureNativeProjectileVisuals(p->mBoard,101)&&EnsureNativeProjectileVisuals(p->mBoard,224)&&
 LawnNet::NetSourceSound284Ready(p->mApp,3)&&LawnNet::NetSourceSound284Ready(p->mApp,4);}
bool ThornsAloes1409Shoot41(Plant*p,Projectile*&returned){
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*b=key.board;
 float mx=0,my=0,sx=0,sy=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",mx,my)||!p->GetShadowCenter(sx,sy))return false;
 // Random is drawn before DetactiveEnermy and that virtual is called only on0.
 const bool white=RandRangeInt(0,3)!=0||!Thrower8Enemy41(p,p->mRow,false);
 int raw=0;if(!white&&!GetNativeSourceAttackDamage41(p,raw))return false;
 auto*q=CreateNativeSourceSnowBallClass41(b,p->mRow,mx,my,white?101:224,white?0:raw,white,white?-1:1409);
 if(!q)return false;const uint32_t uid=b->mProjectiles.DataArrayGetID(q);const uint16_t net=q->mNetId;
 const auto live=[&]()->Projectile*{if(key.app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=key.lifetimeSerial)return nullptr;const auto*c=GetNativeContext(b);
  if(!c||c->epoch!=key.epoch||c->adventureTeardown)return nullptr;auto*t=b->mProjectiles.DataArrayTryToGet(uid);return t&&!t->mDead&&t->mNetId==net?t:nullptr;};
 if(white){
  auto*d=GetNativePlantData(p);if(d->sourceAttributeCount41>=3){d->sourceAttributeCount41-=3;
   // LINQ: row.Where(column>self).GroupBy(column).OrderBy(Key).Take(3)
   // .SelectMany(group.Take(1)); retain source PlantList order inside a group.
   std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(b,plants))return false;
   std::map<int,NativePlant41Key> first;
   for(const auto&ref:plants){auto*t=ResolveNativeAttributePlant41(ref);if(t&&t->mRow==p->mRow&&t->mPlantCol>p->mPlantCol)first.try_emplace(t->mPlantCol,ref);}
   unsigned count=0;for(const auto&[column,ref]:first){if(count++==3)break;p=ResolveNativeAttributePlant41(key);auto*t=ResolveNativeAttributePlant41(ref);if(!p||!live())return true;if(!t)continue;
    float tx=0,ty=0;if(!t->GetShadowCenter(tx,ty))return false;FusionLobberLaunch launch;
    if(!TryMakeFusionLobberVelocityLaunch({mx,my},{tx,ty},{},1.5f,nullptr,launch,GetNativeFusionPixelsY(b)))return false;
    auto*child=CreateNativeSourceSnowBallClass41(b,p->mRow,mx,my,101,0,true,-1);if(!child)continue;
    auto*cd=GetNativeProjectileData(child);cd->sourceTargetPlant41={t->mNetId,ref.instanceToken};
    child->mVelX=float(launch.velocityX);child->mVelY=float(launch.velocityY);child->mAccZ=float(launch.accelerationY);
   }
  }
  q=live();if(!q)return true;const float py=float(GetNativeFusionPixelsY(b));q->mVelX=0;q->mVelY=-.08f*py;q->mAccZ=.0015f*py;
 }else{
  Zombie*z=Thrower8Enemy41(p,p->mRow);NativePlant41Key relay;bool redirected=false;if(!Thrower8Relay41(p,p->mRow,mx,relay,redirected))return false;
  FusionLobberLaunch launch;
  if(redirected){auto*t=ResolveNativeAttributePlant41(relay);float tx=0,ty=0;if(!t||!GetNativeSourcePlantNodePoint(t,"",tx,ty)||
    !TryMakeFusionLobberVelocityLaunch({mx,my},{tx,ty-.75f*GetNativeFusionPixelsY(b)},{},1.5f,nullptr,launch,GetNativeFusionPixelsY(b)))return false;
  }else if(z){if(!MakeNativeSourceLobberThrowTo41(b,mx,my,z,1.5f,launch))return false;}
  else{const float tx=float(b->GetCellCenterX(b->GetColumnCount()-1,p->mRow));if(!TryMakeFusionLobberVelocityLaunch({mx,my},{tx,sy},{},1.5f,nullptr,launch,GetNativeFusionPixelsY(b)))return false;}
  q=live();if(!q)return true;q->mVelX=float(launch.velocityX);q->mVelY=float(launch.velocityY);q->mAccZ=float(launch.accelerationY);
  if(redirected){auto*t=ResolveNativeAttributePlant41(relay);if(t)GetNativeProjectileData(q)->sourceTargetPlant41={t->mNetId,relay.instanceToken};}
 }
 p=ResolveNativeAttributePlant41(key);q=live();if(!p||!q)return true;p->mTargetZombieID=ZombieID::ZOMBIEID_NULL;
 LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1);returned=q;return true;
}
bool ThornsAloes1409Event41(Plant*p,FusionSourceGraph313Event e,int32_t){if(e!=FusionSourceGraph313Event::PlantAnimShoot41)return false;Projectile*q=nullptr;return InvokeNativeSourceThornsAloes1409_41(p,true,q);}
}
bool IsNativeSourceThornsAloes1409_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==1409&&FusionUsesSource41Plant(1409);}
bool InvokeNativeSourceThornsAloes1409_41(Plant*p,bool animation,Projectile*&returned){returned=nullptr;if(!ThornsAloes1409Bindings41(p)||!GetNativePlantData(p)->sourceAttack41.timeline.ready)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;if(animation&&!DispatchNativeSourcePlantOnShoot41(p,true))return false;p=ResolveNativeAttributePlant41(key);return !p||ThornsAloes1409Shoot41(p,returned);}
bool InitializeNativeSourceThornsAloes1409_41(Plant*p){if(!ThornsAloes1409Bindings41(p))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 const float origin=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const float initial=1.5f*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,initial))return false;d=GetNativePlantData(p);d->animationSpeed=origin;d->sourceAttributeCount41=0;d->sourceAttribute41={};
 d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=d->damageStage=0;d->idleSeconds=0;d->shootSeconds=-1;
 d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mTargetZombieID=ZombieID::ZOMBIEID_NULL;p->mState=STATE_READY;p->SetSleeping(false);p->mWakeUpCounter=0;return true;}
bool UpdateNativeSourceThornsAloes1409_41(Plant*p){if(!IsNativeSourceThornsAloes1409_41(p))return false;if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 auto*d=GetNativePlantData(p);if(!d->sourceAttack41.timeline.ready||!StepNativeSourceAttack41(p,.01f,1,false))return true;
 if(!p->mIsOnBoard||p->mIsAsleep||p->mSquished||p->mOnBungeeState!=PlantOnBungeeState::NOT_ON_BUNGEE||NativePlantDisabled363(p))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!(p->mBoard->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!InvokeNativeSourceThornsAloes1409_41(p,true,q))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);}
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceAttack41;s.countdown-=.01f*(1.f+s.speedAdder);if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);s.timeline.shootQueued=true;}
 (void)AdvanceNativeSourcePlantGraph41(key,SourceThornsAloes1409Graph41::profile,.01f,false,ThornsAloes1409Event41);return true;}
bool ChargeNativeSourceThornsAloes1409_41(Plant*p){if(!IsNativeSourceThornsAloes1409_41(p)||!Host(p)||p->mDead)return false;auto&count=GetNativePlantData(p)->sourceAttributeCount41;count=std::bit_cast<int32_t>(uint32_t(count)+1u);return true;}
void InfluenceNativeSourceThornsAloes1409ByIce41(Plant*p){if(!IsNativeSourceThornsAloes1409_41(p)||!Host(p)||p->mDead)return;auto&count=GetNativePlantData(p)->sourceAttributeCount41;count=std::bit_cast<int32_t>(uint32_t(count)+14u);(void)DisableNativePlant363(p,100);}
bool RestoreNativeSourceThornsAloes1409Clock41(Plant*p){if(!IsNativeSourceThornsAloes1409_41(p)||!Host(p)||p->mDead)return false;auto&s=GetNativePlantData(p)->sourceAttack41;s.countdown=s.interval;return true;}
bool GetNativeSourceThornsAloes1409Pose41(const Plant*p,SourceAttackTimelinePose41&out){const auto*d=GetNativePlantData(p);if(!IsNativeSourceThornsAloes1409_41(p)||!d->sourceAttack41.timeline.ready||!SourceThornsAloes1409AttackValid41(d->sourceAttack41,d->batchShotCount))return false;
 const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceThornsAloes1409Graph41::profile;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;clock=(float(loops)*s.duration+seconds)/d->animationSpeed;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;}
