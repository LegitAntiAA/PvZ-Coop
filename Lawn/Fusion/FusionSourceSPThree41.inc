namespace {
bool SPThree41Plant(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceSPThree41Kind(d->kind);}
struct SPThree41World {
 LawnApp* app=nullptr;Board* board=nullptr;uint32_t epoch=0;uint64_t serial=0;
 explicit SPThree41World(Board*b):app(b?b->mApp:nullptr),board(b),epoch(GetNativeContext(b)?GetNativeContext(b)->epoch:0),serial(GetNativeContextLifetimeSerial41(b)){}
 bool Current()const{return app&&app->mBoard==board&&serial&&GetNativeContextLifetimeSerial41(board)==serial&&GetNativeContext(board)&&
  !GetNativeContext(board)->adventureTeardown&&GetNativeContext(board)->epoch==epoch;}
};
const char* SPThree41Muzzle(uint16_t kind){return kind==999?"New/head2/mouth":"Body/2body/F2";}
Plant* SPThree41Allocated(const NativePlant41Key&key)
{NativePlant41Facts facts;return TryReadNativePlant41(key,facts)?key.board->mPlants.DataArrayTryToGet(key.fullUid):nullptr;}
bool SPThree41Damage(const NativePlant41Key&key,int&raw,uint16_t net=0)
{auto*p=SPThree41Allocated(key);const auto*d=GetNativePlantData(p);if(!d||(net&&p->mNetId!=net)||!NativePlantSourceAttack41Valid(*d))return false;raw=d->sourceAttack41.damage;return true;}
bool SPThree41Bindings(Plant*p)
{float x=0,y=0;return SPThree41Plant(p)&&Host(p)&&!p->mDead&&p->mIsOnBoard&&
 NativeSourcePlantDamage41WorldSupported(p->mBoard)&&NativeSourcePlantShootEvent5Bindings41(p->mBoard)&&
 GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&GetNativeSourcePlantNodePoint(p,SPThree41Muzzle(GetNativePlantData(p)->kind),x,y)&&EnsureNativeProjectileVisuals(p->mBoard,87);}
Projectile* SPThree41Emit(Board*b,int report,int row,float x,float y,int raw,Plant*owner=nullptr)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!SourceSPThree41Kind(uint16_t(report))||
  !FusionUsesSource41Plant(uint16_t(report))||raw<0||row<0||row>=GetNativeFusionRowCount(b)||!EnsureNativeProjectileVisuals(b,87))return nullptr;
 NativeProjectileData shot;shot.kind=87;shot.damage=raw;
 if(!PrepareNativeProjectileSource41(shot,report,2))return nullptr;
 // This real async closure captures current Damage/report before the owner
 // retires. It never needs a live Plant pointer to stamp the captured value.
 shot.sourceCapturedAttack41=true;if(!NativeProjectileMetadataValid(shot,PROJECTILE_FIREBALL,MOTION_THREEPEATER))return nullptr;
 auto*q=b->AddProjectile(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_FIREBALL);if(!q)return nullptr;
 q->mMotionType=MOTION_THREEPEATER;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mShadowY=y+.7f*float(GetNativeFusionPixelsY(b));
 q->mVelX=6.f*float(kFusionBasePixelsX)*.01f;q->mVelY=q->mVelZ=q->mAccZ=0;q->mRotation=q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!(owner?AttachNativeTravelProjectile369(owner,q,shot):AttachNativeProjectile(b,q,shot))){q->Die();return nullptr;}return q;
}
bool SPThree41Shoot(Plant*p)
{
 NativePlant41Key key;if(!SPThree41Bindings(p)||!TryBindNativePlant41(p,key))return false;
 // Ordinary Adventure's serialized shootingLevel is0, and the admitted world
 // has no rogue/shooting-level writer. Each per-row async emits once, then its
 // owner-cancelled50/attributeSpeed delay returns without another emission.
 for(int row=0;row<GetNativeFusionRowCount(key.board);++row){if(!(p=ResolveNativeAttributePlant41(key)))return true;
  float x=0,y=0;int raw=0;if(!GetNativeSourcePlantNodePoint(p,SPThree41Muzzle(key.kind),x,y)||!GetNativeSourceAttackDamage41(p,raw))return false;
  (void)SPThree41Emit(key.board,key.kind,row,x,y,raw,p);
 }
 return true;
}
bool SPThree41AnimShoot(Plant*p,Projectile*&returned)
{returned=nullptr;NativePlant41Key key;if(!SPThree41Bindings(p)||!TryBindNativePlant41(p,key)||!DispatchNativeSourcePlantOnShoot41(p))return false;
 return !(p=ResolveNativeAttributePlant41(key))||SPThree41Shoot(p);}
bool SPThree41Shootable(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 const double vision=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d)continue;
  if((d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;
  float zx=0,zy=0;if(FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,false)&&
   GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy)&&zx>x&&zx<vision)return true;
 }
 return NativeGoldMagnet269CanTrigger(p);
}
bool SPThree41Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 if(event==FusionSourceGraph313Event::PlantAnimShoot41){Projectile*q=nullptr;return SPThree41AnimShoot(p,q);}
 if(event==FusionSourceGraph313Event::PlantShoot2_41)return SPThree41Shoot(p); // Direct Shoot2, no parent/Event5.
 return false;
}
SourceDelayedAction41 SPThree41Action(const NativePlant41Key&key,SourceDelayedAction41Kind kind)
{
 SourceDelayedAction41 action;action.kind=kind;action.epoch=key.epoch;action.lifetimeSerial=key.lifetimeSerial;action.capturedReport=key.kind;
 action.initialNativeTick=key.board->mMainCounter;action.remaining=.167f;return action;
}
bool SPThree41Fire(Board*b,int row,int raw,int report)
{
 // Actual unchecked I32*10. A wrapped negative value is outside Source315's
 // present nonnegative input capability; never saturate or replace this raw.
 const int32_t damage=std::bit_cast<int32_t>(uint32_t(raw)*10u);
 return damage>=0&&CanApplyNativeSourceFireLine363(b,row,false,nullptr,report,damage,false)&&ApplyNativeSourceFireLine363(b,row,false,report,damage,false);
}
bool SPThree41RunWave(Board*b,SourceDelayedAction41&action)
{
 SPThree41World world(b);if(!world.Current()||action.epoch!=world.epoch||action.lifetimeSerial!=world.serial||
  (action.kind!=SourceDelayedAction41Kind::SPThreeIntro&&action.kind!=SourceDelayedAction41Kind::SPThreeDeathVolley)||
  !SourceSPThree41Kind(uint16_t(action.capturedReport))||action.capturedDamage<0||action.index>5)return false;
 const bool intro=action.kind==SourceDelayedAction41Kind::SPThreeIntro;
 NativePlant41Key owner{world.app,b,action.ownerFullUid,action.ownerToken,world.epoch,world.serial,uint16_t(action.capturedReport)};
 for(int row=0;row<GetNativeFusionRowCount(b);++row){if(!world.Current())return true;
  if(intro){int current=0;if(SPThree41Damage(owner,current,action.ownerNetId))action.capturedDamage=current;
   if(!SPThree41Fire(b,row,action.capturedDamage,action.capturedReport))return false;
  }else{
   if((action.capturedReport==999||action.index<4)&&!SPThree41Fire(b,row,action.capturedDamage,action.capturedReport))return false;
   if(!world.Current())return true;
   const float land=b->StageHasRoof()?GetNativeFusionRoofRowY350(b,action.capturedX,row):float(b->GridToPixelY(0,row));
   const float y=land+50.f-.7f*float(GetNativeFusionPixelsY(b));
   (void)SPThree41Emit(b,action.capturedReport,row,action.capturedX,y,action.capturedDamage);
  }
 }
 if(world.Current()&&action.index<5){++action.index;action.remaining=.167f;action.initialNativeTick=b->mMainCounter;
  GetNativeContext(b)->sourceDelayedActions41.push_back(action);}
 return true;
}
bool SPThree41DeathVolley(Plant*p)
{
 NativePlant41Key key;float x=0,y=0;int raw=0;if(!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||!SPThree41Damage(key,raw))return false;
 auto action=SPThree41Action(key,SourceDelayedAction41Kind::SPThreeDeathVolley);action.capturedX=x;action.capturedDamage=raw;
 return SPThree41RunWave(key.board,action);
}
bool SPThree41Start(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 if(key.kind==5000)return SPThree41DeathVolley(p); // Virtual DieEvent0 while still alive.
 GetNativePlantData(p)->sourceAttack41.timeline.shoot2Queued=true;
 auto action=SPThree41Action(key,SourceDelayedAction41Kind::SPThreeIntro);action.ownerFullUid=key.fullUid;action.ownerToken=key.instanceToken;action.ownerNetId=p->mNetId;
 if(!SPThree41Damage(key,action.capturedDamage))return false;return SPThree41RunWave(key.board,action);
}
bool InitializeSPThree41(Plant*p)
{
 if(!SPThree41Bindings(p))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(d->kind);if(!def||!def->hasStats)return false;
 const float speed=RandRangeFloat(.9f,1.1f),countdown=def->attackIntervalSeconds*RandRangeFloat(.2f,.8f);
 SourcePlantAttack41State state;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::Shooter,def->damage,def->attackIntervalSeconds,countdown,state))return false;
 state.timeline.ready=true;state.timeline.phase=SourceAttackPhase41::ShooterEmpty;auto next=*d;next.sourceAttack41=std::move(state);
 next.animationSpeed=speed;next.idleSeconds=0;next.shootSeconds=-1;next.damageStage=0;next.batchMode=next.batchBagCount=next.batchShotCount=next.batchRageTicks=next.sourceAttributeCount41=0;
 if(!NativePlantSourceAttack41Valid(next))return false;*d=std::move(next);p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;
 return SPThree41Start(p);
}
bool UpdateSPThree41(Plant*p)
{
 if(!SPThree41Plant(p))return false;if(!Host(p)||p->mDead||!SPThree41Bindings(p))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter||!StepNativeSourceAttack41(p,.01f,1,false))return true;
 const bool active=!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p)&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;if(!active)return true;
 if(!(key.board->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!SPThree41AnimShoot(p,q))return true;}
  if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);if(SPThree41Shootable(p))s.timeline.shootQueued=true;}
 d->idleSeconds+=.01f*d->animationSpeed; // Independent actual base-layer clip; authored speed lives in the model.
 (void)AdvanceNativeSourcePlantGraph41(key,*FindSourceSPThree41Profile(key.kind),.01f,key.kind==999,SPThree41Event);return true;
}
}
bool IsNativeSourceSPThree41(const Plant*p){return SPThree41Plant(p);}
bool UpdateNativeSourceSPThree41(Plant*p){return UpdateSPThree41(p);}
void ResumeNativeSourceSPThree41(Board*b,const SourceDelayedAction41&action)
{auto copy=action;if(!b||!b->mApp||b->mApp->NetIsClient()||!NativeSourcePlantDamage41WorldSupported(b))return;(void)SPThree41RunWave(b,copy);}
void NativeSourceSPThree41Removing(Plant*p,int reason)
{
 if(!SPThree41Plant(p)||!p->mApp||p->mApp->NetIsClient()||p->mNetGhost||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;int raw=0;if(!SPThree41Damage(key,raw))return;
 // Source Board cancellation retains managed this after Unity destruction.
 // Mirror that last scalar before Native frees/reuses the actual allocation.
 for(auto&action:GetNativeContext(key.board)->sourceDelayedActions41)if(action.kind==SourceDelayedAction41Kind::SPThreeIntro&&
  action.ownerFullUid==key.fullUid&&action.ownerToken==key.instanceToken&&action.ownerNetId==p->mNetId&&action.epoch==key.epoch&&action.lifetimeSerial==key.lifetimeSerial)action.capturedDamage=raw;
 if(reason!=255&&reason!=9&&reason!=10&&reason!=13){if(!SPThree41DeathVolley(p))return;}
 if(key.kind==5000&&reason==7&&(p=SPThree41Allocated(key))){float x=0,y=0;
  if(GetNativeSourcePlantNodePoint(p,SPThree41Muzzle(key.kind),x,y))(void)CreateNativeDroppedCard269(key.board,999,0,x,y);}
}
bool GetNativeSourceSPThree41Pose(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!SPThree41Plant(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;
 if(!t.ready&&d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound){out={};return true;}
 const auto&profile=*FindSourceSPThree41Profile(d->kind);if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,d->kind==999))return false;out={};
 const auto name=[&](SourceAttackPhase41 phase){return profile.graph->states[SourcePlantGraph41Index(profile,phase)].nullMotion?nullptr:profile.graph->states[SourcePlantGraph41Index(profile,phase)].nativeTrack;};
 const auto seconds=[&](SourceAttackPhase41 phase,float value){const auto&state=profile.graph->states[SourcePlantGraph41Index(profile,phase)];return state.speedParameter?value/d->animationSpeed:value;};
 out.state=name(t.phase);out.seconds=seconds(t.phase,t.seconds);
 if(t.blending){out.outgoing=name(t.outgoing);out.outgoingSeconds=seconds(t.outgoing,t.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}
 return true;
}
