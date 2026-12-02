// Genuine SuperSeaShroom and AllPeater own methods, shared Shooter parent,
// actual independent Animator cursors and native collider query adaptation.
namespace {
bool DirectTail8Plant41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceDirectShooterTail8Kind41(d->kind);}
const char*DirectTail8Muzzle41(uint16_t kind)
{return kind==1175?"month2back":"ThreePeater_head_mid/ThreePeater_mouth_1";}
bool DirectTail8Bindings41(Plant*p)
{
 if(!DirectTail8Plant41(p)||!Host(p)||p->mDead||!p->mIsOnBoard||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 const auto kind=GetNativePlantData(p)->kind;float x=0,y=0;
 return GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&GetNativeSourcePlantNodePoint(p,DirectTail8Muzzle41(kind),x,y)&&
  EnsureNativeProjectileVisuals(p->mBoard,kind==1175?9:0)&&
  LawnNet::NetSourceSound284Ready(p->mApp,kind==1175?57:3)&&LawnNet::NetSourceSound284Ready(p->mApp,kind==1175?24:4);
}
bool DirectTail8Attribute41(const NativePlant41Key&key)
{auto*p=ResolveNativeAttributePlant41(key);if(!p||key.kind!=1175)return false;GetNativePlantData(p)->batchMode=0;return true;}
bool SuperSea1175GrabUpdate41(Plant*p)
{
 auto*d=GetNativePlantData(p);if(d->batchMode||d->sourceAttribute41.remaining!=0)return true;
 auto*retained=p->mBoard->ZombieTryToGet(p->mTargetZombieID);if(retained&&!retained->mDead)return true;
 p->mTargetZombieID=ZOMBIEID_NULL;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 y-=float(GetNativeFusionPixelsY(p->mBoard));std::vector<NativePoisonRecipient41> area;
 if(!SeaMelee5Circle41(p->mBoard,x,y,3.f,area))return false;
 for(const auto&ref:area){auto*z=ResolveNativePoisonRecipient41(ref);const auto*zd=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!zd||z->mRow!=p->mRow||!FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,zd->beforeDying))continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return false;const int col=p->mBoard->PixelToGridX(int(zx),int(zy));
  if(col<0||col>=p->mBoard->GetColumnCount()||!p->mBoard->IsPoolSquare(col,z->mRow))continue;
  // Both source OrderBy return values are discarded. Keep actual query order,
  // projected by the existing native collider/birth-order receiver.
  p->mTargetZombieID=p->mBoard->ZombieGetID(z);d=GetNativePlantData(p);d->sourceAttack41.timeline.shoot2Queued=true;break;
 }return true;
}
bool SuperSea1175AnimGrab41(Plant*p)
{
 Shooter33Owner41 owner(p);auto*z=p->mBoard->ZombieTryToGet(p->mTargetZombieID);if(!z||z->mDead)return true;
 NativePoisonRecipient41 victim;if(!CaptureNativePoisonRecipient41(z,victim)||!CanApplyNativeSourceKnockBackAllocated41(victim,3))return false;
 (void)ApplyNativeSourceKnockBackAllocated41(victim,1.5f,3);
 p=owner.P(false);z=ResolveNativePoisonRecipient41(victim);if(!p||!z)return true;
 const int raw=SniperLeavesI32_41(uint32_t(GetNativePlantData(p)->sourceAttack41.damage)*5u);
 if(!CanApplyNativeSourceTypedDamage41(z,1,raw,1175,false))return false;
 (void)ApplyNativeSourceTypedDamage41(z,1,raw,1175,false);if(!owner.World())return true;
 z=ResolveNativePoisonRecipient41(victim);if(z){
  if(!SetNativeSourceKelpedAllocated41(victim,5.f,false)||!AddNativeSourceSeaTimerAllocated41(victim,3.f))return false;
 }
 // Water splash at the post-hit axis is cosmetic. Sound and actual status /
 // target stores remain in the same synchronous callback continuation.
 if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,24,.5f,1.f);
 if((p=owner.P(false))){p->mTargetZombieID=ZOMBIEID_NULL;GetNativePlantData(p)->batchMode=15;}
 return true;
}
bool AllPeater1347Extra41(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,DirectTail8Muzzle41(1347),x,y))return false;
 return CreateDirectTail8Pea41(p,x+.1f*float(kFusionBasePixelsX),y,p->mRow,0,GetNativePlantData(p)->sourceAttack41.damage)!=nullptr;
}
bool QueueAllPeater1347Extra41(Plant*p)
{
 Shooter33Owner41 owner(p);if(!owner.World())return false;SourceDelayedAction41 a;
 a.kind=SourceDelayedAction41Kind::AllPeater1347Extra;a.remaining=.2f;a.initialNativeTick=p->mBoard->mMainCounter;
 a.epoch=owner.key.epoch;a.lifetimeSerial=owner.key.lifetimeSerial;a.ownerFullUid=owner.key.fullUid;a.ownerToken=owner.key.instanceToken;
 a.ownerNetId=p->mNetId;a.capturedReport=1347;if(!SourceDelayedAction41Valid(a))return false;
 GetNativeContext(p->mBoard)->sourceDelayedActions41.push_back(a);return true;
}
bool AllPeater1347Shoot41(Plant*p)
{
 Shooter33Owner41 owner(p);LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 auto*d=GetNativePlantData(p);const int mode=d->batchMode,rows=GetNativeFusionRowCount(p->mBoard);float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,DirectTail8Muzzle41(1347),x,y))return false;
 const auto shot=[&](int row,uint8_t way,float sx,float sy,int extra)->bool{
  auto*q=owner.P(false);if(!q)return true;const int raw=SniperLeavesI32_41(uint32_t(GetNativePlantData(q)->sourceAttack41.damage)+uint32_t(extra));
  return CreateDirectTail8Pea41(q,sx,sy,row,way,raw)!=nullptr;
 };
 if(mode==39){const int row=p->mRow;x+=.1f*float(kFusionBasePixelsX);
  if(!shot(row,0,x,y,0))return false;if(!owner.P())return true;
  if(row<rows-1&&!shot(row+1,2,x,y,0))return false;if(!owner.P())return true;
  if(row>0&&!shot(row-1,2,x,y,0))return false;if(row>0&&row<rows-1)return true;
  p=owner.P();return !p||QueueAllPeater1347Extra41(p);
 }
 if(mode==40){const int row=p->mRow;const float py=float(GetNativeFusionPixelsY(p->mBoard));
  if(!shot(row,0,x,y+.3f*py,0))return false;if(!owner.P())return true;
  if(!shot(row,0,x,y,0))return false;if(!owner.P())return true;
  return shot(row,0,x,y-.3f*py,0);
 }
 if(mode==41){const int extra=rows==5?int(float(d->sourceAttack41.damage)*.2f):0;
  for(int row=0;row<rows;++row){if(!shot(row,2,x,y,extra))return false;if(!owner.P())return true;}return true;
 }
 return false;
}
bool DirectTail8Shoot41(Plant*p,Projectile*&returned)
{
 returned=nullptr;const auto*d=GetNativePlantData(p);if(d->kind==1347)return AllPeater1347Shoot41(p);
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,DirectTail8Muzzle41(1175),x,y))return false;
 returned=CreateShooterGrowth3Projectile41(p,9,d->sourceAttack41.damage,x,y);if(!returned)return false;
 LawnNet::NetPlaySourceSound284(p->mApp,57,.5f,1.f);return true;
}
bool DirectTail8AnimShoot41(Plant*p,Projectile*&returned)
{
 returned=nullptr;if(!DirectTail8Bindings41(p))return false;Shooter33Owner41 owner(p);
 auto parent=GetNativePlantData(p)->sourceAttack41.parent;SourceShooterParent41Plan plan;
 if(!TrySourceShooterParent41(parent,false,false,false,true,plan))return false;GetNativePlantData(p)->sourceAttack41.parent=parent;
 if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;p=owner.P();return !p||DirectTail8Shoot41(p,returned);
}
bool DirectTail8Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 switch(event){case FusionSourceGraph313Event::PlantAnimShoot41:{Projectile*q=nullptr;return DirectTail8AnimShoot41(p,q);}
 case FusionSourceGraph313Event::PlantAnimGrab41:return GetNativePlantData(p)->kind==1175&&SuperSea1175AnimGrab41(p);
 case FusionSourceGraph313Event::PlantDefaultStatus41:GetNativePlantData(p)->batchMode=0;return true;
 default:return false;}
}
bool AllPeater1347Search41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(d->batchMode==40)return Shooter33BaseShootable41(p);
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 const float right=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);if(!z||z->mDead||!zd)continue;
  if((zd->kind==44||zd->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;
  float zx=0,zy=0;if(z->mMindControlled||!ShooterGroup41Land(GetNativeFusionZombieStatus(z))||
   !GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy)||zx<=x||zx>=right||d->batchMode==39&&std::abs(z->mRow-p->mRow)>1)continue;return true;
 }return NativeGoldMagnet269CanTrigger(p);
}
bool InitializeDirectTail8_41(Plant*p)
{
 if(!DirectTail8Bindings41(p)||!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,1.5f*RandRangeFloat(.95f,1.05f)))return false;
 auto*d=GetNativePlantData(p);const auto kind=d->kind;d->animationSpeed=RandRangeFloat(.9f,1.1f);d->idleSeconds=0;d->shootSeconds=-1;
 d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;d->batchMode=kind==1175?15:39;d->sourceAttributeCount41=0;d->sourceDirectShooterTail8_41={};
 auto&t=d->sourceAttack41.timeline;t.ready=true;t.phase=SourceAttackPhase41::ShooterEmpty;
 auto&side=d->sourceDirectShooterTail8_41.secondary;side.ready=true;side.phase=SourceAttackPhase41::ShooterEmpty;
 d->sourceAttribute41={};d->sourceAttribute41.ready=kind==1175;
 if(kind==1175){auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;
  if(!c||!TryAssignSourceAttributeCountdown41(*c,3.f,next))return false;*c=next;}
 else if(NativeLastPlants269Balanced(p->mBoard)){d->batchMode=40;d->batchBagCount|=2;}
 p->mTargetZombieID=ZOMBIEID_NULL;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool UpdateDirectTail8_41(Plant*p)
{
 if(!DirectTail8Plant41(p))return false;if(!Host(p)||p->mDead)return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter)return true;
 const bool active=DirectTail8Bindings41(p)&&!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p);
 if(!StepNativeSourceAttack41(p,.01f,1.f,false)||!active)return true;Shooter33Owner41 owner(p);const auto kind=d->kind;
 if(!(p->mBoard->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;
  if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!DirectTail8AnimShoot41(p,q))return true;}p=owner.P();if(!p)return true;d=GetNativePlantData(p);
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;
  if(kind==1175&&!SuperSea1175GrabUpdate41(p))return true;
 }
 if(kind!=1175||d->sourceAttribute41.remaining==0){
  d->sourceAttack41.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
  if(d->sourceAttack41.countdown<0){d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);
   if(kind==1175?Shooter33BaseShootable41(p):AllPeater1347Search41(p)){
    if(kind==1175||d->batchMode==39)d->sourceAttack41.timeline.shootQueued=true;
    else if(d->batchMode==40)d->sourceAttack41.timeline.shoot2Queued=true;else d->batchBagCount|=8;
   }
  }
 }
 if(kind==1175){(void)AdvanceNativeAttributeClock41(p,.01f,DirectTail8Attribute41);p=owner.P();if(!p)return true;d=GetNativePlantData(p);}
 const SourcePlantGraph41Profile*profiles[]={FindSourceDirectShooterTail8Profile41(kind),FindSourceDirectShooterTail8SideProfile41(kind)};
 const bool secondary[]={true,false};(void)AdvanceNativeSourcePlantGraphs41(owner.key,profiles,2,.01f,secondary,DirectTail8Event41);
 if((p=owner.P()))GetNativePlantData(p)->idleSeconds+=.01f*GetNativePlantData(p)->animationSpeed;return true;
}
}
bool ReadNativeSourceTail8MainParameters41(const Plant*p,FusionSourceGraph313Parameters&input)
{
 const auto*d=GetNativePlantData(p);if(!d||!SourceDirectShooterTail8Kind41(d->kind))return false;input.triggers={};
 if(d->kind==1175){if(d->sourceAttack41.timeline.shoot2Queued)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantAttack41);}
 else {const FusionSourceGraph313Param params[]={FusionSourceGraph313Param::PlantIdle1_41,FusionSourceGraph313Param::PlantIdle2_41,FusionSourceGraph313Param::PlantIdle3_41};
  for(unsigned i=0;i<3;++i)if(d->batchBagCount&(1<<i))input.triggers|=FusionSourceGraph313Trigger(params[i]);}
 return true;
}
bool ReadNativeSourceTail8SideParameters41(const Plant*p,FusionSourceGraph313Parameters&input)
{
 const auto*d=GetNativePlantData(p);if(!d||!SourceDirectShooterTail8Kind41(d->kind))return false;input.triggers={};
 if(d->sourceAttack41.timeline.shootQueued)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);
 if(d->kind==1347){if(d->sourceAttack41.timeline.shoot2Queued)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot2);
  if(d->batchBagCount&8)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantShoot3_41);}
 return true;
}
bool ConsumeNativeSourceTail8Parameters41(Plant*p,FusionSourceGraph313TriggerMask consumed)
{
 auto*d=GetNativePlantData(p);if(!d||!SourceDirectShooterTail8Kind41(d->kind))return false;
 if(consumed&FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot))d->sourceAttack41.timeline.shootQueued=false;
 if(consumed&FusionSourceGraph313Trigger(d->kind==1175?FusionSourceGraph313Param::PlantAttack41:FusionSourceGraph313Param::Shoot2))d->sourceAttack41.timeline.shoot2Queued=false;
 if(d->kind==1347){const FusionSourceGraph313Param params[]={FusionSourceGraph313Param::PlantIdle1_41,FusionSourceGraph313Param::PlantIdle2_41,FusionSourceGraph313Param::PlantIdle3_41,FusionSourceGraph313Param::PlantShoot3_41};
  for(unsigned i=0;i<4;++i)if(consumed&FusionSourceGraph313Trigger(params[i]))d->batchBagCount&=uint16_t(~(1<<i));}return true;
}
bool ReadNativeSourceTail8SideState41(const Plant*p,SourceAttackTimeline41&t,uint32_t&events)
{const auto*d=GetNativePlantData(p);if(!d||!SourceDirectShooterTail8Kind41(d->kind))return false;t=d->sourceDirectShooterTail8_41.secondary;events=d->sourceDirectShooterTail8_41.secondaryEvents;return true;}
bool WriteNativeSourceTail8SideState41(Plant*p,const SourceAttackTimeline41&t,uint32_t events)
{auto*d=GetNativePlantData(p);if(!d||!SourceDirectShooterTail8Kind41(d->kind))return false;d->sourceDirectShooterTail8_41.secondary=t;d->sourceDirectShooterTail8_41.secondaryEvents=events;return true;}
bool IsNativeSourceDirectTail8Plant41(const Plant*p){return DirectTail8Plant41(p);}
bool RestoreNativeSourceDirectTail8Clock41(Plant*p)
{if(!DirectTail8Plant41(p)||!Host(p)||p->mDead)return false;auto&s=GetNativePlantData(p)->sourceAttack41;s.countdown=s.interval;return true;}
bool ChangeNativeSourceAllPeater1347Type41(Plant*p)
{
 if(!DirectTail8Plant41(p)||GetNativePlantData(p)->kind!=1347||!DirectTail8Bindings41(p))return false;
 auto*d=GetNativePlantData(p);d->batchMode=d->batchMode==39?40:d->batchMode==40?41:39;d->batchBagCount|=uint16_t(1u<<(d->batchMode-39));return true;
}
void ResumeNativeSourceDirectTail8_41(Board*b,const SourceDelayedAction41&a)
{
 const auto*c=GetNativeContext(b);if(!b||!b->mApp||b->mApp->mBoard!=b||!c||c->adventureTeardown||c->epoch!=a.epoch||c->lifetimeSerial!=a.lifetimeSerial||!SourceDelayedAction41Valid(a))return;
 auto*p=b->mPlants.DataArrayTryToGet(a.ownerFullUid);const auto*d=GetNativePlantData(p);
 if(!p||p->mDead||!d||d->kind!=uint16_t(a.capturedReport)||d->instanceToken!=a.ownerToken||p->mNetId!=a.ownerNetId)return;
 if(a.kind==SourceDelayedAction41Kind::Shield43Intro)NativeSourceShield43IntroOver41(p);
 else if(a.kind==SourceDelayedAction41Kind::AllPeater1347Extra)(void)AllPeater1347Extra41(p);
}
bool GetNativeSourceDirectTail8Pose41(const Plant*p,SourceAttackTimelinePose41&out,bool secondary)
{
 const auto*d=GetNativePlantData(p);if(!DirectTail8Plant41(p))return false;const auto*profile=secondary?FindSourceDirectShooterTail8SideProfile41(d->kind):FindSourceDirectShooterTail8Profile41(d->kind);
 const auto&t=secondary?d->sourceDirectShooterTail8_41.secondary:d->sourceAttack41.timeline;
 const auto events=secondary?d->sourceDirectShooterTail8_41.secondaryEvents:d->batchShotCount;
 if(!t.ready||!SourcePlantGraph41TimelineValid(*profile,t,events,!secondary))return false;
 FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,*profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&clip=profile->graph->states[SourcePlantGraph41Index(*profile,phase)];name=clip.nullMotion?nullptr:clip.nativeTrack;
  const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));time=name&&rate>0?float((double(loops)*clip.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
bool CaptureNativeSourceDirectTail8Target41(Plant*p,NativePlantData&out)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1175)return false;out.waterTargetId=0;out.waterTargetToken=0;
 auto*z=p->mBoard->ZombieTryToGet(p->mTargetZombieID);const auto*zd=GetNativeSourceZombieData(z);if(z&&!z->mDead&&zd){out.waterTargetId=z->mNetId;out.waterTargetToken=zd->instanceToken;}return true;
}
