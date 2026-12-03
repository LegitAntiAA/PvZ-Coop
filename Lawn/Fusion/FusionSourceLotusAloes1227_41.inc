// Actual LotusAloes54E0C0/54E2C0/54E3E0 and Bullet_iceBlock_recover.B0EC30.
namespace {
bool LotusAloes1227Host41(const Plant*p)
{const auto*d=GetNativePlantData(p);return p&&d&&d->kind==1227&&FusionUsesSource41Plant(1227)&&!p->mDead&&
 !p->mNetGhost&&!p->mApp->NetIsClient()&&NativeSourceDamage41WorldSupported(p->mBoard);}
bool LotusAloes1227Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 if(event!=FusionSourceGraph313Event::PlantAnimShoot41)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 float mx=0,my=0,sx=0,sy=0;
 if(!GetNativeSourcePlantNodePoint(p,SourceLotusAloes1227ShootPath41,mx,my)||!p->GetShadowCenter(sx,sy))return false;
 FusionLobberLaunch launch;
 // SetSpeed(muzzle, Vector2.zero, this.Shadow, 1): actual gravity *1.5.
 if(!TryMakeFusionLobberVelocityLaunch({mx,my},{sx,sy},{0,0},1,nullptr,launch,GetNativeFusionPixelsY(p->mBoard)))return false;
 return EmitNativeSource41CapturedLobberChild(p->mBoard,p->mRow,sy,launch,137,0,1227,p)!=nullptr;
}
bool LotusAloes1227Attribute41(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;
 auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;
 if(!c||!TryAssignSourceAttributeCountdown41(*c,5,next))return false;*c=next;
 auto*d=GetNativePlantData(p);
 // Native adaptation of the ordinary passive cryo charge documented by the source almanac.
 d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)+1u);
 if(d->sourceAttributeCount41>=5){
  d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)+
   uint32_t(GetNativeSourceStarMissionResult41(p->mBoard,65,2)?-3:-5));
  d->sourceAttack41.timeline.shootQueued=true;
 }
 return true;
}
bool InitializeLotusAloes1227_41(Plant*p)
{
 (void)RandRangeFloat(.9f,1.1f); // Factory current348 independent of Awake origin372.
 auto*d=GetNativePlantData(p);d->sourceAttribute41={true,5,-1,0,false,0};d->sourceAttributeCount41=0;
 d->sourceFurnace41={};d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=0;
 d->batchShotCount=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 p->mState=STATE_READY;p->mStateCountdown=p->mDoSpecialCountdown=p->mLaunchCounter=p->mShootingCounter=0;
 p->SetSleeping(false);p->mWakeUpCounter=0;return PrepareNativeGeneratedLobber41(p->mBoard,137);
}
bool UpdateLotusAloes1227_41(Plant*p)
{
 if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 auto*d=GetNativePlantData(p);d->idleSeconds+=.01f;
 (void)AdvanceNativeAttributeClock41(p,.01f,LotusAloes1227Attribute41);
 if((p=ResolveNativeAttributePlant41(key)))
  (void)AdvanceNativeSourcePlantGraph41(key,SourceLotusAloes1227Graph41::profile,.01f,false,LotusAloes1227Event41);
 return true;
}
}
bool ChargeNativeSourceLotusAloes1227_41(Plant*p)
{if(!LotusAloes1227Host41(p))return false;auto*d=GetNativePlantData(p);d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)+1u);return true;}
void InfluenceNativeSourceLotusAloes1227ByIce41(Plant*p)
{if(!LotusAloes1227Host41(p))return;auto*d=GetNativePlantData(p);d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)+14u);DisableNativePlant363(p,100);}
bool GetNativeSourceLotusAloes1227Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1227||!SourceLotusAloes1227AttackValid41(d->sourceAttack41,d->batchShotCount)||!d->sourceAttack41.timeline.ready||d->animationSpeed<=0)return false;
 const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceLotusAloes1227Graph41::profile;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;time=(float(loops)*s.duration+seconds)/d->animationSpeed;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
bool ApplyNativeSourceLotusRecover137Land41(Projectile*shot)
{
 const auto*data=GetNativeProjectileData(shot);
 if(!shot||!data||data->kind!=137||!data->sourceRevision41||data->sourceMovingWay41!=8)return false;
 if(shot->mDead||shot->mNetGhost||shot->mApp->NetIsClient())return true;
 Board*b=shot->mBoard;World world(b);const uint32_t uid=b->mProjectiles.DataArrayGetID(shot);const uint16_t netId=shot->mNetId;
 const auto live=[&]()->Projectile*{if(!world.Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);return p&&!p->mDead&&p->mNetId==netId?p:nullptr;};
 int col=b->PixelToGridX(int(shot->mPosX+20),int(shot->mPosY+20)),row=shot->mRow;
 const int recoverMode=data->damage;
 const uint16_t parentId=data->sourceParentId41;const uint32_t parentToken=data->sourceParentToken41;
 Plant*p=nullptr;while(b->IteratePlants(p)){
  const auto*d=GetNativePlantData(p);if(!p->mDead&&d&&p->mNetId==parentId&&d->instanceToken==parentToken){col=p->mPlantCol;row=p->mRow;break;}
 }
 (void)SpawnNativeSourceEffect269(b,24,shot->mPosX+20,shot->mPosY+shot->mPosZ+20,shot->mRenderOrder,true);
 LawnNet::NetPlaySourceSound284(shot->mApp,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if(!live())return true;
 std::vector<NativePlant41Key> refs;if(!CaptureNativeSource3x3PlantOrder41(b,col,row,refs))return false;
 for(const auto&key:refs){
  if(!live())return true;p=ResolveNativeAttributePlant41(key);if(!p)continue;
  (void)RecoverNativeSourcePlant41(p,recoverMode==10?100:50);
  if(recoverMode==10){if(!live())return true;p=ResolveNativeAttributePlant41(key);uint32_t tags=0;if(p&&TryGetNativeSourcePlantTags41(p,tags)&&(tags&Source41Generated::Tag41_snowPlant))(void)AddNativeSourcePlantShield41(p,100);continue;}
  // Source137 Damage5 is Firnurse recovery only; ordinary0 also grants107.
  if(recoverMode==5)continue;
  if(!live())return true;p=ResolveNativeAttributePlant41(key);if(!p)continue;
  auto*d=GetNativePlantData(p);if(d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound&&!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))continue;
  auto next=GetNativePlantData(p)->sourceAttack41;
  if(TrySetSourceLotusFastShoot107_41(next))GetNativePlantData(p)->sourceAttack41=std::move(next);
  float x=0,y=0;if(p->GetShadowCenter(x,y))(void)SpawnNativeSourceEffect269(b,103,x,y,p->mRenderOrder,true);
 }
 if(recoverMode==10)for(const auto&key:refs){if(!live())return true;p=ResolveNativeAttributePlant41(key);if(p&&NativeSourcePlantAnimatorStopped36341(p)){(void)ForceActivateNativeSourcePlant36341(p);break;}}
 if((shot=live()))shot->Die();return true;
}
