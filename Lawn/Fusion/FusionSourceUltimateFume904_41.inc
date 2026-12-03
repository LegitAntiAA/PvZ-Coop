// Source UltimateFume63DDE0/63ECD0 and inherited IceDoomFume.Shoot1/normal search.
namespace UltimateFume904Native41 {
bool Owned(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==904&&FusionUsesSource41Plant(904);}
bool LandStatus(int s){if(s>=3&&s<=13)return s==4||s==5||s==6||s==8||s==11;if(s>=16&&s<=24)return s==17||s==18||s==19||s==22;return s!=44;}
bool Enemy(Plant*p,Zombie*z,bool acquire=false){if(!z||z->mDead||z->mMindControlled||z->mRow!=p->mRow||!GetNativeSourceZombieData(z)||!(acquire?SourceGloom910AttackLandStatus41(GetNativeFusionZombieStatus(z)):LandStatus(GetNativeFusionZombieStatus(z))))return false;
 float x=0,y=0,zx=0,zy=0;return GetNativeSourcePlantNodePoint(p,"",x,y)&&GetNativeSourceZombie269NodePoint(z,"",zx,zy)&&zx>x;}
bool Shootable(Plant*p){std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(Enemy(p,z,true)||(z&&!z->mDead&&d&&(d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21))return true;}return false;}
Projectile* Emit(const NativePlant41Key&key,uint16_t kind,int raw,float x,float y){
 auto*p=ResolveNativeAttributePlant41(key);if(!p||raw<0||!EnsureNativeProjectileVisuals(key.board,kind)||key.board->mProjectiles.mSize>=key.board->mProjectiles.mMaxSize)return nullptr;
 NativeProjectileData data;data.kind=kind;data.damage=raw;if(!PrepareNativeProjectileSource41(data,904,0))return nullptr;
 const auto type=kind==100?PROJECTILE_SPIKE:PROJECTILE_SNOWPEA;if(kind==100)data.sourcePierceMaxHits41=1000000;else data.sourcePierceMaxHits41=3;
 if(!NativeProjectileMetadataValid(data,type,MOTION_STRAIGHT))return nullptr;
 auto*q=key.board->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,type);if(!q)return nullptr;
 q->mMotionType=MOTION_STRAIGHT;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mVelX=6.f*float(kFusionBasePixelsX)*.01f;q->mVelY=q->mVelZ=q->mAccZ=0;q->mShadowY=y+.7f*float(GetNativeFusionPixelsY(key.board));q->mRotation=q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeProjectile(key.board,q,data)){q->Die();return nullptr;}return q;
}
bool RawCircle(Board*b,Zombie*z,float x,float y,float radius){
 const auto*d=GetNativeSourceZombieData(z);if(!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)return false;std::array<MiasmaPoint41,8>points;uint8_t count=0;bool enabled=false;
 if(!QueryNativeSourceRawRootCollider41(z,points,count,enabled)||!enabled||count<3)return false;for(unsigned n=0;n<count;++n){points[n].x=(points[n].x-x)/float(kFusionBasePixelsX);points[n].y=-(points[n].y-y)/float(GetNativeFusionPixelsY(b));}
 bool hit=false;return TryMiasmaCirclePolygon41(0,0,radius,{points.data(),count},hit)&&hit;
}
bool SmallDoom(const NativePlant41Key&key,const NativePoisonRecipient41&center){
 auto*p=ResolveNativeAttributePlant41(key);auto*z=ResolveNativePoisonRecipient41(center);if(!p||!z)return true;float x=0,y=0;
 if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return false;const int row=z->mRow;const bool originalLand=LandStatus(GetNativeFusionZombieStatus(z));
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 // Exact source quirk: the land predicate reads the ORIGINAL center zombie,
 // while each OverlapCircle recipient only checks row and !MindControlled.
 if(originalLand)for(auto uid:order){if(!ResolveNativeAttributePlant41(key))return true;auto*q=key.board->mZombies.DataArrayTryToGet(uid);if(!q||q->mDead||q->mMindControlled||q->mRow!=row||!RawCircle(key.board,q,x,y,1))continue;
  p=ResolveNativeAttributePlant41(key);int attack=0;if(!p)return true;if(!GetNativeSourceAttackDamage41(p,attack))return false;const int raw=std::bit_cast<int32_t>(uint32_t(attack)*3u);
  if(!CanApplyNativeSourceTypedDamage41(q,10,raw,904,false))return false;(void)ApplyNativeSourceTypedDamage41(q,10,raw,904,false);}
 if(!ResolveNativeAttributePlant41(key))return true;
 // Actual source PS27 may be deferred, never a similarly-numbered old effect.
 return true;
}
bool TryControl(const NativePlant41Key&key,const NativePoisonRecipient41&ref){
 auto*p=ResolveNativeAttributePlant41(key);auto*z=ResolveNativePoisonRecipient41(ref);if(!p||!z)return true;
 float ratio=float(int64_t(GetNativeFusionZombieHealth(z))+int64_t(z->mHelmHealth))/float(int64_t(z->mBodyMaxHealth)+int64_t(z->mHelmMaxHealth));ratio=ratio>.4f?1.f:ratio/.4f;
 const float threshold=(std::max)(std::sqrt(ratio),.75f);if(!(threshold<=RandRangeFloat(0,1)))return true;
 if(NativeSource41ControlAllowed(z,FusionControlOperation41::SetMindControl))z->StartMindControlled();
 if(!ResolveNativeAttributePlant41(key)||!SmallDoom(key,ref))return true;LawnNet::NetPlaySourceSound284(key.app,70,.5f,1.f);
 p=ResolveNativeAttributePlant41(key);z=ResolveNativePoisonRecipient41(ref);if(!p||!z||!z->mMindControlled)return true;float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return false;
 const int col=(std::clamp)(key.board->PixelToGridX(int(x),int(y)),0,key.board->GetColumnCount()-1);if(key.board->IsPoolSquare(col,z->mRow))return true;
 NativeSourceZombieSpawnRequest request;request.kind=227;request.row=z->mRow;request.fromWave=-1;request.positioned=true;request.friendly=true;request.shadowX=x;
 if(!CanSpawnNativeSourceZombie(key.board,request))return false;(void)SpawnNativeSourceZombie(key.board,request);
 if(!ResolveNativeAttributePlant41(key))return true;z=ResolveNativePoisonRecipient41(ref);if(z)(void)RetireNativeSourceZombie313(z,2);return true;
}
bool Attack(Plant*p){
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 for(int32_t n=0;;++n){p=ResolveNativeAttributePlant41(key);if(!p)return true;const auto*d=GetNativePlantData(p);if(n>=d->sourceShootingLevel41)break;int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;
  const float value=float(raw)*.8f;const int damage=!std::isfinite(value)||double(value)>=2147483648.?INT32_MIN:int(value);
  (void)Emit(key,100,damage,x+RandRangeFloat(-.2f,.2f)*float(kFusionBasePixelsX),y-RandRangeFloat(-.2f,.2f)*float(GetNativeFusionPixelsY(key.board)));}
 p=ResolveNativeAttributePlant41(key);if(!p)return true;int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;bool hit=false;
 for(auto i=order.rbegin();i!=order.rend();++i){p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*z=key.board->mZombies.DataArrayTryToGet(*i);if(!Enemy(p,z))continue;NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref)||!CanApplyNativeSourceTypedDamage41(z,3,raw,904,false))return false;
  (void)ApplyNativeSourceTypedDamage41(z,3,raw,904,false);if(!ResolveNativeAttributePlant41(key))return true;(void)AddNativeColdLevelAllocated41(ref,20);
  if(!ResolveNativeAttributePlant41(key))return true;(void)TryControl(key,ref);hit=true;}
 if(hit&&ResolveNativeAttributePlant41(key))LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if(!(p=ResolveNativeAttributePlant41(key)))return true;std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(key.board,p->mPlantCol,p->mRow,cell))return false;
 for(const auto&ref:cell)if(ref.kind==1493&&ResolveNativeAttributePlant41(ref))return GiveNativeSourceFumePotBuff41(p);
 return true;
}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t){return event==FusionSourceGraph313Event::PlantAnimAttack41&&Attack(p);}
}
bool IsNativeSourceUltimateFume904_41(const Plant*p){return UltimateFume904Native41::Owned(p);}
bool CanInvokeNativeSourceUltimateFume904_41(const Plant*p){const auto*d=GetNativePlantData(p);return IsNativeSourceUltimateFume904_41(p)&&d&&d->sourceAttack41.timeline.ready&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
bool InvokeNativeSourceUltimateFume904_41(Plant*p,bool animShoot,Projectile*&returned){
 returned=nullptr;NativePlant41Key key;if(!CanInvokeNativeSourceUltimateFume904_41(p)||!TryBindNativePlant41(p,key))return false;if(animShoot&&!DispatchNativeSourcePlantOnShoot41(p))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;
 int raw=0;float x=0,y=0;if(!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;returned=UltimateFume904Native41::Emit(key,24,raw,x+.1f*float(kFusionBasePixelsX),y);if(returned)LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return returned!=nullptr;
}
bool InitializeNativeSourceUltimateFume904_41(Plant*p){
 if(!IsNativeSourceUltimateFume904_41(p)||!Host(p)||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard)||!EnsureNativePlantVisuals(p->mBoard,904)||!EnsureNativeProjectileVisuals(p->mBoard,24)||!EnsureNativeProjectileVisuals(p->mBoard,100))return false;
 auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;const float speed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);
 SourcePlantAttack41State state;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::Shooter,100,.5f,.5f*RandRangeFloat(.2f,.8f),state))return false;
 state.timeline.ready=true;state.timeline.phase=SourceAttackPhase41::ShooterEmpty;d->sourceAttack41=std::move(state);d->animationSpeed=speed;d->sourceAttribute41={};d->sourceAttributeCount41=0;d->batchMode=d->damageStage=d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceUltimateFume904_41(Plant*p){
 if(!IsNativeSourceUltimateFume904_41(p))return false;if(!Playing(p)||p->mDead)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!StepNativeSourceAttack41(p,.01f,1,false))return true;
 const bool active=!NativeSourcePlantAnimatorStopped36341(p)&&GetNativeSourceAttackSpeedFactor41(p)>0&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;if(!active)return true;auto*d=GetNativePlantData(p);
 if(!(key.board->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;(void)InvokeNativeSourceUltimateFume904_41(p,true,q);}p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);if(s.countdown<0){s.countdown=s.interval;s.timeline.shootQueued=UltimateFume904Native41::Shootable(p);}
 d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,SourceUltimateFume904Graph41::profile,.01f,false,UltimateFume904Native41::Event);return true;
}
bool GetNativeSourceUltimateFume904Pose41(const Plant*p,SourceAttackTimelinePose41&out){
 if(!IsNativeSourceUltimateFume904_41(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceUltimateFume904Graph41::profile;
 if(!SourceUltimateFume904AttackValid41(d->sourceAttack41,d->batchShotCount)||!t.ready)return false;FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));clock=rate>0?float((double(loops)*s.duration+seconds)/rate):0;};out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
