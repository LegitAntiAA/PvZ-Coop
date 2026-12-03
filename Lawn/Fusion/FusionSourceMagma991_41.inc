namespace {
bool Magma991Targets41(Plant*p,std::vector<NativePoisonRecipient41>&out)
{
 out.clear();std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!z||z->mMindControlled||std::abs(z->mRow-p->mRow)>1||!CornFume41Land(GetNativeFusionZombieStatus(z)))continue;
  NativePoisonRecipient41 ref;if(CaptureNativePoisonRecipient41(z,ref))out.push_back(ref);
 }return true;
}
bool Magma991Attribute41(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return false;std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(key.board,plants))return false;
 const int col=p->mPlantCol,row=p->mRow;int32_t heat=GetNativePlantData(p)->sourceAttributeCount41;
 for(const auto&ref:plants){auto*q=ResolveNativeAttributePlant41(ref);uint32_t tags=0;if(!q||std::abs(q->mPlantCol-col)>2||std::abs(q->mRow-row)>2||!TryGetNativeSourcePlantTags41(q,tags)||!(tags&(1u<<18)))continue;
  heat=std::bit_cast<int32_t>(uint32_t(heat)+uint32_t(5-std::abs(q->mPlantCol-col)-std::abs(q->mRow-row)));
 }
 p=ResolveNativeAttributePlant41(key);if(!p)return false;auto*d=GetNativePlantData(p);d->sourceAttributeCount41=(std::min)(heat,300);SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,1,next))return false;d->sourceAttribute41=next;return true;
}
bool Magma991Shoot41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;std::vector<NativePoisonRecipient41> targets;if(!Magma991Targets41(p,targets))return false;
 for(const auto&ref:targets){p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*z=ResolveNativePoisonRecipient41(ref);if(!z)continue;
  float x=0,y=0,tx=0,ty=0,vx=0,vy=0,sx=0,sy=0;int raw=0;
  if(!GetNativeSourcePlantNodePoint(p,"FumeShroom_head/head",x,y)||!p->GetShadowCenter(sx,sy)||!QueryNativeSourceZombieColliderPosition41(z,tx,ty)||!QueryNativeSourceZombieKinematics41(z,vx,vy)||!GetNativeSourceAttackDamage41(p,raw))return false;
  FusionLobberLaunch launch;if(!TryMakeFusionLobberVelocityLaunch({x,y},{tx,ty},{vx,vy},1.5,nullptr,launch,GetNativeFusionPixelsY(key.board)))return false;
  const float baseline=sy+float(key.board->GridToPixelY(p->mPlantCol,z->mRow)-key.board->GridToPixelY(p->mPlantCol,p->mRow));
  if(!EmitNativeSourceMagmaButter221_41(p,z->mRow,baseline,launch,raw))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;
  auto&heat=GetNativePlantData(p)->sourceAttributeCount41;heat=std::bit_cast<int32_t>(uint32_t(heat)-100u);if(heat<0){heat=0;break;}
 }
 p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);d->batchMode=0;
 if(!targets.empty()){LawnNet::NetPlaySourceSound284(key.app,106,.5f,1.f);p->mEatenFlashCountdown=25;}
 RemoveNativeSourceMagma991Tasks41(p);if(targets.empty())return true;
 // Capture both actual managed lists BEFORE the1500ms await.
 SourceDelayedAction41 task;task.kind=SourceDelayedAction41Kind::CornFume991Spring41;task.remaining=1.5f;task.initialNativeTick=key.board->mMainCounter;task.epoch=key.epoch;task.lifetimeSerial=key.lifetimeSerial;
 task.ownerFullUid=key.fullUid;task.ownerToken=key.instanceToken;task.ownerNetId=p->mNetId;task.capturedReport=991;task.cornTargets991=std::move(targets);
 for(int col=(std::max)(0,p->mPlantCol-1);col<=(std::min)(key.board->GetColumnCount()-1,p->mPlantCol+1);++col)
  for(int row=(std::max)(0,p->mRow-1);row<=(std::min)(GetNativeFusionRowCount(key.board)-1,p->mRow+1);++row){
   std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(key.board,col,row,cell))return false;
   for(const auto&ref:cell)if(ref.kind==940)task.cornSprings991.push_back(ref);
  }
 GetNativeContext(key.board)->sourceDelayedActions41.push_back(std::move(task));return true;
}
bool Magma991Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{return event==FusionSourceGraph313Event::PlantAnimShoot41&&Magma991Shoot41(p);}
}
bool InitializeNativeSourceMagma991_41(Plant*p)
{
 (void)RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.2f,.8f);auto*d=GetNativePlantData(p);d->sourceAttribute41={true,1,-1,0,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};d->batchMode=d->batchBagCount=d->batchRageTicks=d->batchShotCount=d->damageStage=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 auto&t=d->sourceAttack41.timeline;t={};t.ready=true;t.phase=SourceAttackPhase41::ShooterEmpty;p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;
 float x=0,y=0;return LawnNet::NetSourceSound284Ready(p->mApp,106)&&EnsureNativeProjectileVisuals(p->mBoard,221)&&GetNativeSourcePlantNodePoint(p,"FumeShroom_head/head",x,y);
}
bool ActivateNativeSourceMagma991_41(Plant*p)
{
 NativePlant41Key key;const auto*d=GetNativePlantData(p);if(!d||d->kind!=991||!TryBindNativePlant41(p,key)||key.app->NetIsClient()||p->mDead||d->batchMode||d->sourceAttributeCount41<=100)return false;
 std::vector<NativePoisonRecipient41> targets;if(!Magma991Targets41(p,targets)||targets.empty())return false;
 auto*data=GetNativePlantData(p);data->sourceAttack41.timeline.shootQueued=true;data->batchMode=25;return true;
}
bool UpdateNativeSourceMagma991_41(Plant*p)
{
 if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 auto*d=GetNativePlantData(p);d->idleSeconds=std::fmod(d->idleSeconds+.01f*d->animationSpeed,1.f);
 (void)AdvanceNativeAttributeClock41(p,.01f,Magma991Attribute41);if(ResolveNativeAttributePlant41(key))(void)AdvanceNativeSourcePlantGraph41(key,SourceCornFume41Graph::profile,.01f,false,Magma991Event41);return true;
}
void RemoveNativeSourceMagma991Tasks41(Plant*p)
{auto*c=p?GetNativeContext(p->mBoard):nullptr;const auto*d=GetNativePlantData(p);if(!c||!d)return;const auto uid=p->mBoard->mPlants.DataArrayGetID(p);std::erase_if(c->sourceDelayedActions41,[&](const auto&a){return a.kind==SourceDelayedAction41Kind::CornFume991Spring41&&a.ownerFullUid==uid&&a.ownerToken==d->instanceToken;});}
void ResumeNativeSourceMagma991_41(Board*b,const SourceDelayedAction41&task)
{
 auto*c=GetNativeContext(b);if(!c||b->mApp->NetIsClient()||c->adventureTeardown||task.epoch!=c->epoch||task.lifetimeSerial!=GetNativeContextLifetimeSerial41(b))return;
 auto*p=b->mPlants.DataArrayTryToGet(task.ownerFullUid);const auto*d=GetNativePlantData(p);if(!p||p->mDead||!d||d->kind!=991||d->instanceToken!=task.ownerToken||p->mNetId!=task.ownerNetId)return;
 Zombie*best=nullptr;int64_t maximum=(std::numeric_limits<int64_t>::min)();
 for(const auto&ref:task.cornTargets991)if(auto*z=ResolveNativePoisonRecipient41(ref)){
  const auto*zd=GetNativeSourceZombieData(z);if(!zd||!std::isfinite(zd->health)||double(zd->health)<-9223372036854775808.0||double(zd->health)>=9223372036854775808.0)continue;
  const int64_t total=std::bit_cast<int64_t>(uint64_t(int64_t(zd->health))+uint64_t(int64_t(z->mHelmHealth))+uint64_t(int64_t(z->mShieldHealth)));if(total>maximum){maximum=total;best=z;}}
 if(!best)return;float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(best,"",x,y))return;y-=.5f*float(GetNativeFusionPixelsY(b));
 for(const auto&ref:task.cornSprings991){if(b->mApp->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=task.lifetimeSerial)return;(void)ShootByMouseNativeSourceSpring940_41(ref,x,y);}
}
