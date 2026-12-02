namespace {
bool ThreeGatling1271Plant41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1271&&FusionUsesSource41Plant(1271);}
constexpr const char* kThreeGatling1271Muzzle41="headPos2/ThreePeater_head2/paokou3_mid";
bool ThreeGatling1271Bindings41(Plant*p)
{float x=0,y=0;return ThreeGatling1271Plant41(p)&&Host(p)&&!p->mDead&&p->mIsOnBoard&&
 NativeSourcePlantDamage41WorldSupported(p->mBoard)&&NativeSourcePlantShootEvent5Bindings41(p->mBoard)&&
 GetNativeSourcePlantNodePoint(p,kThreeGatling1271Muzzle41,x,y)&&GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&EnsureNativeProjectileVisuals(p->mBoard,0);}
bool ThreeGatling1271Shootable41(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 const double vision=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d)continue;
  if((d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;
  float zx=0,zy=0;if(std::abs(z->mRow-p->mRow)<=1&&FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,false)&&
   z->GetShadowCenter(zx,zy)&&zx>x&&zx<vision)return true;
 }return NativeGoldMagnet269CanTrigger(p);
}
bool ThreeGatling1271Attribute41(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;float x=0,y=0;
 if(!ThreeGatling1271Bindings41(p)||!GetNativeSourcePlantNodePoint(p,kThreeGatling1271Muzzle41,x,y))return false;
 for(unsigned i=0;i<3;++i){
  const float angle=RandRangeFloat(-15,15),speed=RandRangeFloat(12,14),dx=RandRangeFloat(-.1f,.1f),dy=RandRangeFloat(-.2f,.2f);
  if(!(p=ResolveNativeAttributePlant41(key)))return true;int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;
  raw=std::bit_cast<int32_t>(uint32_t(raw)*3u);if(raw<0)return false;
  int row=p->mRow;uint8_t way=0;
  if(i==0&&row>0){--row;way=2;}else if(i==2&&row+1<GetNativeFusionRowCount(key.board)){++row;way=2;}
  (void)SourceGatlingRage41Emit(p,0,raw,x+dx*float(kFusionBasePixelsX),y-dy*float(GetNativeFusionPixelsY(key.board)),speed,angle,way,row);
 }
 if(!(p=ResolveNativeAttributePlant41(key)))return true;LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 if(!(p=ResolveNativeAttributePlant41(key)))return true;auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,d->sourceGatlingTimer41==0&&!d->batchBagCount?0.f:.02f,next))return false;d->sourceAttribute41=next;return true;
}
bool ThreeGatling1271Start41(Plant*p)
{
 if(!ThreeGatling1271Bindings41(p))return false;Gatling41Owner owner(p);GetNativePlantData(p)->sourceGatlingTimer41=5;
 if(!SetNativeSourcePlantFlashCountDown41(p,5)||!ThreeGatling1271Attribute41(owner.key))return false;
 if((p=owner.P())&&NativeSourcePlantRecoveryAllowed41(p)){p->mPlantHealth=p->mPlantMaxHealth;NativePlantHealthChanged(p);}return true;
}
Projectile* ThreeGatling1271Extra41(Plant*p)
{
 float x=0,y=0;int raw=0;if(!ThreeGatling1271Bindings41(p)||!GetNativeSourcePlantNodePoint(p,kThreeGatling1271Muzzle41,x,y)||!GetNativeSourceAttackDamage41(p,raw))return nullptr;
 return SourceGatlingRage41Emit(p,0,raw,x+.1f*float(kFusionBasePixelsX),y,6,0,0);
}
Projectile* ThreeGatling1271Shoot1_41(Plant*p)
{
 if(!ThreeGatling1271Bindings41(p))return nullptr;Gatling41Owner owner(p);
 if(RandRangeInt(0,99)<2){(void)ThreeGatling1271Start41(p);return nullptr;} // Actual _p constructor2, no keep OR.
 float x=0,y=0;int raw=0;if(!GetNativeSourcePlantNodePoint(p,kThreeGatling1271Muzzle41,x,y)||!GetNativeSourceAttackDamage41(p,raw))return nullptr;
 x+=.1f*float(kFusionBasePixelsX);auto*first=SourceGatlingRage41Emit(p,0,raw,x,y,6,0,0);if(!first)return nullptr;
 const auto uid=owner.key.board->mProjectiles.DataArrayGetID(first);const auto net=first->mNetId;
 LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 if(!(p=owner.P()))return nullptr;const int row=p->mRow,last=GetNativeFusionRowCount(owner.key.board)-1;
 for(int target:{row+1,row-1})if(target>=0&&target<=last){if(!(p=owner.P()))return nullptr;
  if(!GetNativeSourceAttackDamage41(p,raw))return nullptr;(void)SourceGatlingRage41Emit(p,0,raw,x,y,6,0,2,target);}
 if(row==0||row==last){SourceDelayedAction41 action;action.kind=SourceDelayedAction41Kind::ThreeGatling1271Extra;action.remaining=.2f;
  action.initialNativeTick=owner.key.board->mMainCounter;action.epoch=owner.key.epoch;action.lifetimeSerial=owner.key.lifetimeSerial;
  action.ownerFullUid=owner.key.fullUid;action.ownerToken=owner.key.instanceToken;action.ownerNetId=owner.net;action.capturedReport=1271;
  if(SourceDelayedAction41Valid(action))GetNativeContext(owner.key.board)->sourceDelayedActions41.push_back(action);}
 if(!owner.World())return nullptr;first=owner.key.board->mProjectiles.DataArrayTryToGet(uid);return first&&!first->mDead&&first->mNetId==net?first:nullptr;
}
bool ThreeGatling1271AnimShoot41(Plant*p,Projectile*&returned)
{returned=nullptr;NativePlant41Key key;if(!ThreeGatling1271Bindings41(p)||!TryBindNativePlant41(p,key)||!DispatchNativeSourcePlantOnShoot41(p))return false;
 if((p=ResolveNativeAttributePlant41(key)))returned=ThreeGatling1271Shoot1_41(p);return true;}
bool ThreeGatling1271Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{if(event!=FusionSourceGraph313Event::PlantAnimShoot41)return false;Projectile*q=nullptr;return ThreeGatling1271AnimShoot41(p,q);}
bool InitializeThreeGatling1271_41(Plant*p)
{
 if(!ThreeGatling1271Bindings41(p))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(1271);if(!def||!def->hasStats)return false;
 const float speed=RandRangeFloat(.9f,1.1f),countdown=def->attackIntervalSeconds*RandRangeFloat(.2f,.8f);
 SourcePlantAttack41State s;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::Shooter,def->damage,def->attackIntervalSeconds,countdown,s))return false;
 s.timeline.ready=true;s.timeline.phase=SourceAttackPhase41::ShooterEmpty;auto next=*d;next.sourceAttack41=std::move(s);
 next.animationSpeed=speed;next.idleSeconds=next.shootSeconds=0;next.sourceSideOutgoing1271_41=next.sourceSideFade1271_41=0;
 next.damageStage=0;next.batchMode=next.batchBagCount=next.batchShotCount=next.batchRageTicks=next.sourceAttributeCount41=0;
 next.sourceAttribute41={true,0,-1,0,false,0};next.sourceFurnace41={};next.sourceGatlingTimer41=0;
 if(!NativePlantSourceAttack41Valid(next))return false;*d=std::move(next);p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool UpdateThreeGatling1271_41(Plant*p)
{
 if(!ThreeGatling1271Plant41(p))return false;if(!Host(p)||p->mDead||!ThreeGatling1271Bindings41(p))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter||!StepNativeSourceAttack41(p,.01f,1,false))return true;
 const bool active=!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p)&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;
 if(active&&!(key.board->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!ThreeGatling1271AnimShoot41(p,q))return true;}
  if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 if(active&&d->sourceGatlingTimer41==0){auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
  if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);if(ThreeGatling1271Shootable41(p))s.timeline.shootQueued=true;}}
 const auto result=AdvanceNativeAttributeClock41(p,.01f,ThreeGatling1271Attribute41);if(result==NativeAttributeStep41Result::Refused||!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);
 // Own Update decrements even while inactive and regardless of keepShooting.
 if(d->sourceGatlingTimer41>0){d->sourceGatlingTimer41-=.01f;if(d->sourceGatlingTimer41<=0)d->sourceGatlingTimer41=0;}
 if(active){d->idleSeconds+=.01f*d->animationSpeed;auto mode=d->batchMode;float seconds=d->shootSeconds,out=d->sourceSideOutgoing1271_41,fade=d->sourceSideFade1271_41;
  if(!StepSourceThreeGatling1271Sides41(mode,seconds,out,fade,d->animationSpeed,d->sourceAttack41.timeline.shootQueued,d->sourceGatlingTimer41>0,.01f))return true;
  d->batchMode=mode;d->shootSeconds=seconds;d->sourceSideOutgoing1271_41=out;d->sourceSideFade1271_41=fade;
  (void)AdvanceNativeSourcePlantGraph41(key,SourceThreeGatling1271Middle41(),.01f,false,ThreeGatling1271Event41);}return true;
}
}
bool ReadNativeSourceThreeGatling1271Parameters41(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!d||!ThreeGatling1271Plant41(p))return false;input.shooting=d->sourceGatlingTimer41>0;return true;}
bool IsNativeSourceThreeGatling1271_41(const Plant*p){return ThreeGatling1271Plant41(p);}
bool UpdateNativeSourceThreeGatling1271_41(Plant*p){return UpdateThreeGatling1271_41(p);}
void ResumeNativeSourceThreeGatling1271_41(Board*b,const SourceDelayedAction41&action)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||GetNativeContextLifetimeSerial41(b)!=action.lifetimeSerial||
  !GetNativeContext(b)||GetNativeContext(b)->epoch!=action.epoch)return;
 NativePlant41Key key{b->mApp,b,action.ownerFullUid,action.ownerToken,action.epoch,action.lifetimeSerial,1271};auto*p=ResolveNativeAttributePlant41(key);
 if(p&&p->mNetId==action.ownerNetId)(void)ThreeGatling1271Extra41(p);
}
bool GetNativeSourceThreeGatling1271Pose41(const Plant*p,int layer,SourceAttackTimelinePose41&out)
{
 if(!ThreeGatling1271Plant41(p)||layer<1||layer>3)return false;const auto*d=GetNativePlantData(p);out={};
 if(d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound&&!d->sourceAttack41.timeline.ready){out.state=layer==1?"head1":layer==2?"head2":"head3";return true;}
 const auto t=layer==2?d->sourceAttack41.timeline:SourceThreeGatling1271SideCursor41(d->batchMode,d->shootSeconds,d->sourceSideOutgoing1271_41,d->sourceSideFade1271_41);
 const auto&profile=layer==2?SourceThreeGatling1271Middle41():SourceThreeGatling1271Sides41();
 if(!SourcePlantGraph41TimelineValid(profile,t,layer==2?d->batchShotCount:0,false))return false;
 const auto name=[&](SourceAttackPhase41 phase){return phase==SourceAttackPhase41::ShooterEmpty?(layer==1?"head1":layer==2?"head2":"head3"):phase==SourceAttackPhase41::ShooterShoot?"shoot":"shoot 0";};
 const auto rate=[&](SourceAttackPhase41 phase){return d->animationSpeed*(phase==SourceAttackPhase41::ShooterShoot?1.3f:1.1f);};
 out.state=name(t.phase);out.seconds=t.seconds/rate(t.phase);
 if(t.blending){out.outgoing=name(t.outgoing);out.outgoingSeconds=t.outgoingSeconds/rate(t.outgoing);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
