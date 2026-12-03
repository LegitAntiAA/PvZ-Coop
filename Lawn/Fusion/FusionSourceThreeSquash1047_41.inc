namespace ThreePeaterLeafNative41 {
bool World(Plant*p){return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&p->mIsOnBoard&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
bool Enemy(Plant*p){float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 const float right=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||z->mMindControlled||std::abs(z->mRow-p->mRow)>1)continue;
  switch(GetNativeFusionZombieStatus(z)){case 1:case 3:case 7:case 9:case 10:case 12:case 16:case 20:case 21:case 22:case 23:case 24:case 44:continue;default:break;}
  float zx=0,zy=0;if(GetNativeSourceZombie269NodePoint(z,"",zx,zy)&&zx>x&&zx<right)return true;
 }
 // Inherited Plant.Shootable checks SearchBoss and SearchGoldMagnet after
 // the ThreePeater's own ordinary target search, independently of target row.
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(z&&!z->mDead&&d&&(d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;}
 return NativeGoldMagnet269CanTrigger(p);
}
const char* ShootNode(Plant*p){return GetNativePlantData(p)->kind==1240?"monthwhite":GetNativePlantData(p)->kind==5003?"ThreePeater_head_1":GetNativePlantData(p)->kind==962?"Body/ThreePeater_mouth_1":"headPos2/Shoot";}
bool Muzzle(Plant*p,float&x,float&y){if(!GetNativeSourcePlantNodePoint(p,ShootNode(p),x,y))return false;x+=.1f*float(kFusionBasePixelsX);return true;}
Projectile* Emit(Plant*p,int row,uint8_t way,float x,float y){int raw=0;if(!World(p)||!GetNativeSourceAttackDamage41(p,raw))return nullptr;
 if(GetNativePlantData(p)->kind==1240)return EmitNativeSourceThreeMine1240Bullet41(p,raw,row,way,x,y);
 if(GetNativePlantData(p)->kind==5003)return CreateNativeSourceKelpBullet41(p->mBoard,row,x,y,115,raw,5003,way,p);
 if(GetNativePlantData(p)->kind==1047)return CreateHamburger243Projectile41(p,28,raw,x,y,row,way);
 if(!EnsureNativeProjectileVisuals(p->mBoard,87))return nullptr;
 NativeProjectileData shot;shot.kind=87;shot.damage=raw;
 if(!PrepareNativeProjectileSource41(shot,962,way)||!MarkNativeSourceCapturedAttack41(shot,p))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,row,PROJECTILE_FIREBALL);if(!q)return nullptr;
 q->mMotionType=way==2?MOTION_THREEPEATER:MOTION_STRAIGHT;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mShadowY=y;
 q->mVelX=float(6*kFusionBasePixelsX*.01);q->mVelY=q->mVelZ=q->mAccZ=0;q->mRotation=q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}return q;
}
bool Shoot(Plant*p,Projectile*&returned){NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;if(key.kind==5003&&!NativeSourcePresentKelp5003BeforeShoot41(p))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;float x=0,y=0;if(!World(p)||!Muzzle(p,x,y))return false;
 const int row=p->mRow,rows=GetNativeFusionRowCount(p->mBoard);returned=Emit(p,row,GetNativePlantData(p)->kind==962?2:0,x,y);if(!returned)return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;
 LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 if(row+1<rows){p=ResolveNativeAttributePlant41(key);if(!p)return true;(void)Emit(p,row+1,2,x,y);}
 if(row>0){p=ResolveNativeAttributePlant41(key);if(!p)return true;(void)Emit(p,row-1,2,x,y);}
 // The central-row branch returns before Invoke. Only either edge gets it.
 if(row==0||row==rows-1){p=ResolveNativeAttributePlant41(key);if(!p)return true;SourceDelayedAction41 task;
  task.kind=SourceDelayedAction41Kind::ThreeSquash1047Extra41;task.remaining=.2f;task.initialNativeTick=key.board->mMainCounter;task.epoch=key.epoch;task.lifetimeSerial=key.lifetimeSerial;
  task.ownerFullUid=key.fullUid;task.ownerToken=key.instanceToken;task.ownerNetId=p->mNetId;task.capturedReport=key.kind;
  if(!SourceDelayedAction41Valid(task))return false;GetNativeContext(key.board)->sourceDelayedActions41.push_back(task);
 }return true;
}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t){if(event!=FusionSourceGraph313Event::PlantAnimShoot41)return false;Projectile*q=nullptr;return InvokeNativeSourceThreePeaterLeaf41(p,true,q);}
}
bool IsNativeSourceThreePeaterLeaf41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&SourceThreePeaterLeaf41Kind(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool InvokeNativeSourceThreePeaterLeaf41(Plant*p,bool anim,Projectile*&returned){returned=nullptr;
 if(!IsNativeSourceThreePeaterLeaf41(p)||!ThreePeaterLeafNative41::World(p))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 if(anim&&!DispatchNativeSourcePlantOnShoot41(p,true))return false;p=ResolveNativeAttributePlant41(key);return !p||ThreePeaterLeafNative41::Shoot(p,returned);
}
bool InitializeNativeSourceThreePeaterLeaf41(Plant*p){
 if(GetNativePlantData(p)&&GetNativePlantData(p)->kind==1240)return GetNativePlantData(p)->sourceAttack41.timeline.ready||InitializeNativeSourceThreeMine1240_41(p);
 if(!IsNativeSourceThreePeaterLeaf41(p)||!ThreePeaterLeafNative41::World(p)||!(GetNativePlantData(p)->kind==1047?Hamburger243Effects41(p->mBoard,28):EnsureNativeProjectileVisuals(p->mBoard,GetNativePlantData(p)->kind==5003?115:87)))return false;
 auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;const float speed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,(GetNativePlantData(p)->kind==5003?5.f:3.f)*RandRangeFloat(.2f,.8f)))return false;
 d=GetNativePlantData(p);d->animationSpeed=speed;d->idleSeconds=0;d->shootSeconds=-1;d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=d->productionTicks=d->pendingProductionTicks=0;
 auto&t=d->sourceAttack41.timeline;t={};t.ready=true;t.phase=SourceAttackPhase41::ShooterEmpty;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;p->SetSleeping(false);p->mWakeUpCounter=0;return NativePlantSourceAttack41Valid(*d)&&(d->kind!=5003||NativeSourcePresentKelp5003Start41(p));
}
bool UpdateNativeSourceThreePeaterLeaf41(Plant*p){using namespace ThreePeaterLeafNative41;
 if(GetNativePlantData(p)&&GetNativePlantData(p)->kind==1240)return UpdateNativeSourceThreeMine1240_41(p);
 if(!IsNativeSourceThreePeaterLeaf41(p))return false;if(!World(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 if(!StepNativeSourceAttack41(p,.01f,1.f,false))return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);
 const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;
 if(active){if(!(p->mBoard->mMainCounter&1)){if(d->kind==5003){NativeSourcePresentKelp5003Fixed41(p);p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);}auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
   if(direct){Projectile*q=nullptr;(void)InvokeNativeSourceThreePeaterLeaf41(p,true,q);p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);}
   if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
  d->sourceAttack41.countdown-=.01f*(1.f+d->sourceAttack41.speedAdder);if(d->sourceAttack41.countdown<0){d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);if(Enemy(p))d->sourceAttack41.timeline.shootQueued=true;}
 }
 if(!NativePlantDisabled363(p)){d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,SourceThreePeaterLeafGraph41(key.kind),.01f,false,Event);}return true;
}
void ResumeNativeSourceThreePeaterLeafExtra41(Board*b,const SourceDelayedAction41&a){
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||GetNativeContextLifetimeSerial41(b)!=a.lifetimeSerial)return;const auto*c=GetNativeContext(b);
 if(!c||c->epoch!=a.epoch||c->adventureTeardown)return;auto*p=b->mPlants.DataArrayTryToGet(a.ownerFullUid);const auto*d=GetNativePlantData(p);
 if(!p||p->mDead||p->mNetId!=a.ownerNetId||!d||!SourceThreePeaterLeaf41Kind(d->kind)||d->kind!=a.capturedReport||d->instanceToken!=a.ownerToken)return;
 float x=0,y=0;if(ThreePeaterLeafNative41::Muzzle(p,x,y))(void)ThreePeaterLeafNative41::Emit(p,p->mRow,0,x,y);
}
bool GetNativeSourceThreePeaterLeafPose41(const Plant*p,SourceAttackTimelinePose41&out){const auto*d=GetNativePlantData(p);
 if(!IsNativeSourceThreePeaterLeaf41(p)||!SourceThreePeaterLeafAttackValid41(d->kind,d->sourceAttack41,d->batchShotCount))return false;const auto&t=d->sourceAttack41.timeline;FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,SourceThreePeaterLeafGraph41(d->kind),t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&st=SourceThreePeaterLeafGraph41(d->kind).graph->states[SourcePlantGraph41Index(SourceThreePeaterLeafGraph41(d->kind),phase)];name=st.nativeTrack;const float rate=FusionSourceGraph313Rate(st,FusionSourceGraph313Multiplier(st,input));time=rate>0?float((double(loops)*st.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}

void NativeSourceFlyingThree962Removing41(Plant*p,int reason){const auto*d=GetNativePlantData(p);
 if(!d||d->kind!=962||!FusionUsesSource41Plant(962)||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mNetGhost||p->mApp->NetIsClient())return;
 auto*b=p->mBoard;auto*app=p->mApp;const auto lifetime=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 const auto same=[&]{const auto*c=app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==lifetime?GetNativeContext(b):nullptr;return c&&c->epoch==epoch&&!c->adventureTeardown;};
 if(reason==7){float x=0,y=0;if(GetNativeSourcePlantNodePoint(p,ThreePeaterLeafNative41::ShootNode(p),x,y))(void)CreateNativeDroppedCard269(b,919,0,x,y);return;}
 if(!FusionDeathReasonHasEffects(reason))return;const int row=p->mRow,rows=GetNativeFusionRowCount(b);
 for(int r=row-1;r<=row+1;++r)if(r>=0&&r<rows){if(!same())return;(void)ApplyNativeSourceFireLine363(b,r,false,962,1800,false);}
}
