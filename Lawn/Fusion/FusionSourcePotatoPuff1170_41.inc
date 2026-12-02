namespace {
bool PotatoPuff1170Owned41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1170&&FusionUsesSource41Plant(1170);}
bool PotatoPuff1170Attribute41(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;Plant*result=nullptr;
 const auto placed=TryCreateNativeSourceSetPlant41(key.board,p->mPlantCol,p->mRow,1170,result);
 if(!(p=ResolveNativeAttributePlant41(key)))return true;
 auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
 if(placed==NativeSourceExistingPlacement41Result::Placed&&result){
  if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,0,next))return false;
  d->sourceAttribute41=next;d->batchMode=1;return true;
 }
 if(placed!=NativeSourceExistingPlacement41Result::Rejected)return false;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,RandRangeFloat(.95f,1.05f)*20.f,next))return false;
 d->sourceAttribute41=next;return true;
}
bool PotatoPuff1170Shootable41(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 const float vision=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);float zx=0,zy=0;
  if(!z||z->mDead||!d||d->beforeDying||z->mRow!=p->mRow||
   !FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,d->beforeDying)||
   !GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))continue;
  if(zx<vision&&zx>x&&zx<x+4.5f*float(kFusionBasePixelsX))return true;
 }return false;
}
bool PotatoPuff1170AnimShoot41(Plant*p)
{
 Shooter33Owner41 owner(p);auto parent=GetNativePlantData(p)->sourceAttack41.parent;SourceShooterParent41Plan plan;
 if(!TrySourceShooterParent41(parent,false,false,false,true,plan))return false;
 GetNativePlantData(p)->sourceAttack41.parent=parent;
 if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;
 if(!(p=owner.P()))return true;float x=0,y=0;int raw=0;
 if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y)||!GetNativeSourceAttackDamage41(p,raw))return false;
 if(!EmitPotatoPea7_41(p,raw,x+.1f*float(kFusionBasePixelsX),y,0,1,false,-1,6.f,nullptr,92))return false;
 if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,57,.5f,1.f);return true;
}
bool PotatoPuff1170Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{return event==FusionSourceGraph313Event::PlantAnimShoot41&&PotatoPuff1170AnimShoot41(p);}
}
bool IsNativeSourcePotatoPuff1170_41(const Plant*p){return PotatoPuff1170Owned41(p);}
bool InitializeNativeSourcePotatoPuff1170_41(Plant*p)
{
 if(!PotatoPuff1170Owned41(p)||!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return false;
 const float origin=RandRangeFloat(.9f,1.1f),attribute=RandRangeFloat(.95f,1.05f)*20.f;
 (void)RandRangeFloat(.9f,1.1f);const float countdown=2.f*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,countdown))return false;
 auto*d=GetNativePlantData(p);d->animationSpeed=origin;d->sourceAttribute41={true,attribute,-1,0,false,0};
 d->sourceAttributeCount41=0;d->sourceFurnace41={};d->idleSeconds=0;d->shootSeconds=-1;
 d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=0;d->batchShotCount=0;d->productionTicks=d->pendingProductionTicks=0;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 p->mState=STATE_READY;p->mStateCountdown=p->mDoSpecialCountdown=0;p->mLaunchCounter=p->mShootingCounter=0;
 p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool UpdateNativeSourcePotatoPuff1170_41(Plant*p)
{
 if(!PotatoPuff1170Owned41(p))return false;if(!Host(p)||p->mDead)return true;Shooter33Owner41 owner(p);
 if(!StepNativeSourceAttack41(p,.01f,1,false))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,PotatoPuff1170Attribute41);
 if(!(p=owner.P())||NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 auto*d=GetNativePlantData(p);
 if(!(p->mBoard->mMainCounter&1)){
  auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;
  d->sourceAttack41.parent=parent;if(direct&&!PotatoPuff1170AnimShoot41(p))return true;
  if(!(p=owner.P()))return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;
 }
 d->sourceAttack41.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(d->sourceAttack41.countdown<0){d->sourceAttack41.countdown=2.f*RandRangeFloat(.95f,1.05f);
  if(PotatoPuff1170Shootable41(p))d->sourceAttack41.timeline.shootQueued=true;}
 (void)AdvanceNativeSourcePlantGraph41(owner.key,SourcePotatoPuff1170Graph41::profile,.01f,false,PotatoPuff1170Event41);return true;
}
void NativeSourcePotatoPuff1170Removing41(Plant*p,int reason)
{
 if(!PotatoPuff1170Owned41(p)||reason<0||reason>7||!Host(p))return;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return;
 auto*app=p->mApp;auto*board=p->mBoard;const auto lifetime=GetNativeContextLifetimeSerial41(board);
 (void)ApplyNativeSourcePotatoArea41(board,x,y,p->mRow,300,1170);
 if(app->mBoard==board&&GetNativeContextLifetimeSerial41(board)==lifetime)LawnNet::NetPlaySourceSound284(app,47,.5f,1.f);
}
bool GetNativeSourcePotatoPuff1170Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!PotatoPuff1170Owned41(p)||!SourcePotatoPuff1170AttackValid41(d->sourceAttack41,d->batchShotCount)||!d->sourceAttack41.timeline.ready)return false;
 const auto&profile=SourcePotatoPuff1170Graph41::profile;const auto&t=d->sourceAttack41.timeline;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&state=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=state.nativeTrack;time=(float(loops)*state.duration+seconds)/d->animationSpeed;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
