// Source CornFume5D2330/5D26D0/5D28B0. No automatic attack clock.
namespace {
bool CornFume41Land(int s)
{if(s<0||s>48)return false;if(s>=3&&s<=13)return s==4||s==5||s==6||s==8||s==11;if(s>=16&&s<=24)return s==17||s==18||s==19||s==22;return s!=44;}
bool CornFume41Targets(Plant*p,std::vector<NativePoisonRecipient41>&out)
{
 out.clear();float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"FumeShroom_head/Shoot",x,y))return false;
 auto*c=GetNativeContext(p->mBoard);if(!c||!c->zombieVisuals)return false;std::vector<uint32_t> order;
 if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);
  if(!z||z->mMindControlled||std::abs(z->mRow-p->mRow)>1||!CornFume41Land(GetNativeFusionZombieStatus(z)))continue;
  std::array<MiasmaPoint41,8> poly{};uint8_t count=0;bool enabled=false;
  if(!c->zombieVisuals->MiasmaRootCollider41(z,poly,count,enabled,true))return false;if(!enabled)continue;
  for(unsigned i=0;i<count;++i){poly[i].x=(poly[i].x-x)/px;poly[i].y=(poly[i].y-y)/py;}
  bool hit=false;if(!TryMiasmaCirclePolygon41(0,0,3.0,std::span<const MiasmaPoint41>(poly.data(),count),hit))return false;
  NativePoisonRecipient41 ref;if(hit&&CaptureNativePoisonRecipient41(z,ref))out.push_back(ref);
 }return true;
}
bool CornFume41Shoot(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;std::vector<NativePoisonRecipient41> targets;
 if(!CornFume41Targets(p,targets))return false;if(targets.empty())return true;
 for(const auto&ref:targets){p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*z=ResolveNativePoisonRecipient41(ref);if(!z)continue;
  float x=0,y=0,tx=0,ty=0,vx=0,vy=0;int raw=0;
  if(!GetNativeSourcePlantNodePoint(p,"FumeShroom_head/Shoot",x,y)||!QueryNativeSourceZombieColliderPosition41(z,tx,ty)||
     !QueryNativeSourceZombieKinematics41(z,vx,vy)||!GetNativeSourceAttackDamage41(p,raw))return false;
  FusionLobberLaunch launch;if(!TryMakeFusionLobberVelocityLaunch({x,y},{tx,ty},{vx,vy},1.5,nullptr,launch,GetNativeFusionPixelsY(key.board)))return false;
  float shadowX=0,shadowY=0;if(!p->GetShadowCenter(shadowX,shadowY))return false;
  const float baseline=shadowY+float(key.board->GridToPixelY(p->mPlantCol,z->mRow)-key.board->GridToPixelY(p->mPlantCol,p->mRow));
  if(!EmitNativeSource41CapturedLobberChild(key.board,z->mRow,baseline,launch,55,raw,1346,p))return false;
 }
 p=ResolveNativeAttributePlant41(key);if(!p)return true;
 LawnNet::NetPlaySourceSound284(key.app,106,.5f,1.f);
 p=ResolveNativeAttributePlant41(key);if(!p)return true;
 // The source writes both fields directly and allows current HP below zero.
 p->mPlantHealth=SourcePlantDamage41Subtract(p->mPlantHealth,30);
 p->mPlantMaxHealth=(std::max)(SourcePlantDamage41Subtract(p->mPlantMaxHealth,30),1);
 p->mEatenFlashCountdown=25;NativePlantHealthChanged(p);return true;
}
bool CornFume41Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{return event==FusionSourceGraph313Event::PlantAnimShoot41&&CornFume41Shoot(p);}
bool CornFume41Initialize(Plant*p)
{
 if(GetNativePlantData(p)->kind==991)return InitializeNativeSourceMagma991_41(p);
 (void)RandRangeFloat(.9f,1.1f);auto*d=GetNativePlantData(p);float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"FumeShroom_head/Shoot",x,y)||!EnsureNativeProjectileVisuals(p->mBoard,55)||!LawnNet::NetSourceSound284Ready(p->mApp,106))return false;
 d->sourceAttribute41={};d->sourceAttributeCount41=0;d->sourceFurnace41={};d->idleSeconds=0;d->shootSeconds=-1;
 d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=d->batchShotCount=d->productionTicks=d->pendingProductionTicks=0;
 auto&t=d->sourceAttack41.timeline;t={};t.ready=true;t.phase=SourceAttackPhase41::ShooterEmpty;
 p->mState=STATE_READY;p->mStateCountdown=p->mDoSpecialCountdown=p->mLaunchCounter=p->mShootingCounter=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool CornFume41Update(Plant*p)
{if(GetNativePlantData(p)->kind==991)return UpdateNativeSourceMagma991_41(p);NativePlant41Key key;if(TryBindNativePlant41(p,key)&&!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished)
 (void)AdvanceNativeSourcePlantGraph41(key,SourceCornFume41Graph::profile,.01f,false,CornFume41Event);return true;}
}
bool ActivateNativeSourceCornFume41(Plant*p)
{
 if(const auto*d=GetNativePlantData(p);d&&d->kind==991)return ActivateNativeSourceMagma991_41(p);
 const auto*d=GetNativePlantData(p);NativePlant41Key key;
 if(!d||!SourceCornFume41Kind(d->kind)||!FusionUsesSource41Plant(d->kind)||!TryBindNativePlant41(p,key)||p->mDead||p->mNetGhost||
    key.app->NetIsClient()||!NativeSourceDamage41WorldSupported(key.board)||!d->sourceAttack41.timeline.ready)return false;
 std::vector<NativePoisonRecipient41> targets;if(!CornFume41Targets(p,targets)||targets.empty())return false;
 GetNativePlantData(p)->sourceAttack41.timeline.shootQueued=true;return true;
}
bool GetNativeSourceCornFume41Pose(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!d||!SourceCornFume41Kind(d->kind)||!d->sourceAttack41.timeline.ready)return false;
 const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceCornFume41Graph::profile;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&clock){const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=clip.nativeTrack;clock=(float(double(loops)*clip.duration)+seconds)/d->animationSpeed;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
