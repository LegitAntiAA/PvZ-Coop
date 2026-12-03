// Own PuffChomper:Plant. Script translation, never an aliased Chomper/runner body.
namespace PuffChomper1459Native41 {
bool Host(Plant*p){return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&p->mIsOnBoard&&NativeSourceDamage41WorldSupported(p->mBoard);}
Plant*Resolve(const NativePlant41Key&key){NativePlant41Facts f;if(!TryReadNativePlant41(key,f)||f.dead)return nullptr;return key.board->mPlants.DataArrayTryToGet(key.fullUid);}
bool Box(Plant*p,Zombie*z,float length){const auto*zd=GetNativeSourceZombieData(z);if(!zd||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie)return false;float x=0,y=0;std::array<MiasmaPoint41,8>shape;uint8_t n=0;bool enabled=false,hit=false;
 if(!GetNativeSourcePlantNodePoint(p,"",x,y)||!QueryNativeSourceRawRootCollider41(z,shape,n,enabled)||!enabled)return false;
 const float py=float(GetNativeFusionPixelsY(p->mBoard));y-=.5f*py;
 return FusionShulkBoxPolygon41(x,y-py,x+length*float(kFusionBasePixelsX),y+py,{shape.data(),n},hit)&&hit;}
void Position(Plant*p){float x=0,y=0;if(!p->GetShadowCenter(x,y))return;const auto&s=GetNativePlantData(p)->sourcePuffChomper1459_41;p->mX+=int(s.worldX-x);p->mY+=int(s.worldY-y);}
bool End(Plant*p){
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;GetNativePlantData(p)->batchMode=0;
 // get_BoxType reads actual stored Plant.column/row. Own OnUpdate never MoveBox.
 if(p->mBoard->GetGridSquareTypeAt(p->mPlantCol,p->mRow)==GRIDSQUARE_POOL){float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;p->Die(0);
  if(key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial||!GetNativeContext(key.board)||GetNativeContext(key.board)->epoch!=key.epoch)return true;
  if(auto*retained=key.board->mPlants.DataArrayTryToGet(key.fullUid)){const auto*d=GetNativePlantData(retained);if(d&&d->instanceToken==key.instanceToken&&d->kind==1459)(void)GetNativeSourcePlantNodePoint(retained,"",x,y);}
  (void)SpawnNativeSourceEffect269(key.board,32,x,y,11*10000,true);LawnNet::NetPlaySourceSound284(key.app,75,.5f,1.f);return true;}
 LawnNet::NetPlaySourceSound284(p->mApp,49,.5f,1.f);
 std::vector<NativePoisonRecipient41>victims;Zombie*z=nullptr;while(key.board->IterateZombies(z)){
  if(z->mDead||!GetNativeSourceZombieData(z)||!Box(p,z,1))continue;NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return false;victims.push_back(ref);}
 int row=p->mRow,raw=GetNativePlantData(p)->sourceAttack41.damage;
 for(const auto&ref:victims){if(key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial||!GetNativeContext(key.board)||GetNativeContext(key.board)->epoch!=key.epoch)return true;
  if(auto*owner=key.board->mPlants.DataArrayTryToGet(key.fullUid);owner){const auto*d=GetNativePlantData(owner);if(d&&d->instanceToken==key.instanceToken&&d->kind==1459){row=owner->mRow;raw=d->sourceAttack41.damage;}}
  z=ResolveNativePoisonRecipient41(ref);const auto*zd=GetNativeSourceZombieData(z);if(!z||!zd||z->mRow!=row||!SourceBamboo41LandStatus(GetNativeFusionZombieStatus(z)))continue;
  const int64_t current=int64_t(GetNativeFusionZombieHealth(z))+z->mHelmHealth,total=int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth;
  const bool imp=zd->kind==37||zd->kind==235;
  if((current<total/3||imp)&&!SourceChomper41Gargantuar(zd->kind))(void)RetireNativeSourceZombie313(z,2);
  else (void)ApplyNativeSourceTypedDamage41(z,4,raw,1459,false);
 }
 return true;
}
bool Event(Plant*p,FusionSourceGraph313Event e,int32_t){if(e==FusionSourceGraph313Event::PlantPuffJumpStart1459_41){GetNativePlantData(p)->batchMode=25;return true;}if(e==FusionSourceGraph313Event::PlantPuffJumpEnd1459_41)return End(p);return false;}
bool Fixed(Plant*p,const NativePlant41Key&key){if(NativeSourcePuffChomper1459Started41(p))return true;Zombie*z=nullptr;while(key.board->IterateZombies(z)){
 if(z->mDead||!GetNativeSourceZombieData(z)||z->mRow!=p->mRow||!SourceBamboo41LandStatus(GetNativeFusionZombieStatus(z))||!Box(p,z,1.5f))continue;
 if(!PlayNativeSourcePlantGraph41(key,PuffChomper1459Graph41::profile,SourceAttackPhase41::ShooterShoot,Event))return false;
 if((p=Resolve(key)))RemoveNativeSourcePlantListOrder41(p);return true;}return true;}
}
bool IsNativeSourcePuffChomper1459_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==1459&&FusionUsesSource41Plant(1459);}
bool NativeSourcePuffChomper1459Started41(const Plant*p){const auto*d=GetNativePlantData(p);return IsNativeSourcePuffChomper1459_41(p)&&d->sourceAttack41.timeline.ready&&d->sourceAttack41.timeline.phase==SourceAttackPhase41::ShooterShoot;}
bool NativeSourcePuffChomper1459Ground41(const Plant*p,float&x,float&y){const auto*d=GetNativePlantData(p);if(!IsNativeSourcePuffChomper1459_41(p)||!d->sourceAttack41.timeline.ready)return false;x=d->sourcePuffChomper1459_41.worldX;y=d->sourcePuffChomper1459_41.worldY;return true;}
void AdoptNativeSourcePuffChomper1459Position41(Plant*p){if(IsNativeSourcePuffChomper1459_41(p)&&GetNativePlantData(p)->sourceAttack41.timeline.ready)PuffChomper1459Native41::Position(p);}
void NativeSourcePuffChomper1459Moved41(Plant*p){if(!IsNativeSourcePuffChomper1459_41(p))return;float x=0,y=0;if(p->GetShadowCenter(x,y))GetNativePlantData(p)->sourcePuffChomper1459_41={x,y};if(NativeSourcePuffChomper1459Started41(p))RemoveNativeSourcePlantListOrder41(p);}
bool InitializeNativeSourcePuffChomper1459_41(Plant*p){
 if(!IsNativeSourcePuffChomper1459_41(p)||!PuffChomper1459Native41::Host(p))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 for(uint16_t sound:{49,75})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
 d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f); // Factory has interval0: no countdown/producer RNG.
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0.f))return false;
 float x=0,y=0;if(!p->GetShadowCenter(x,y))return false;d=GetNativePlantData(p);d->sourcePuffChomper1459_41={x,y};
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;d->sourceAttribute41={};d->sourceAttributeCount41=0;
 d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->waterTargetId=d->waterTargetToken=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->SetSleeping(false);p->mWakeUpCounter=0;p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->mTargetZombieID=ZOMBIEID_NULL;return NativePlantSourceAttack41Valid(*d);
}
bool UpdateNativeSourcePuffChomper1459_41(Plant*p){
 using namespace PuffChomper1459Native41;if(!IsNativeSourcePuffChomper1459_41(p))return false;if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;const bool disabled=NativePlantDisabled363(p);
 if(!disabled&&!p->mIsAsleep&&!(key.board->mMainCounter&1)){if(!Fixed(p,key)||!(p=Resolve(key)))return true;}
 // Actual OnUpdate is called even when Animator.speed==0. Movement depends only on status25.
 if(GetNativePlantData(p)->batchMode==25){float oldX=0,rootY=0;if(!GetNativeSourcePlantNodePoint(p,"",oldX,rootY))return true;
  auto&s=GetNativePlantData(p)->sourcePuffChomper1459_41;const float dx=.01f*float(kFusionBasePixelsX);s.worldX+=dx;
  s.worldY+=key.board->GetPosYBasedOnRow(oldX+dx,p->mRow)-key.board->GetPosYBasedOnRow(oldX,p->mRow);Position(p);
  float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return true;
  // Mouse.GetLandX(col)=1.35*col-4.8; Lawnf.GetColumnFromX(x)=int((x+5.6)/1.35).
  const float sourceX=(x-float(key.board->GetCellCenterX(0,p->mRow)))/float(kFusionBasePixelsX)-4.8f;
  if(int((sourceX+5.6f)/1.35f)>key.board->GetColumnCount()){p->Die(0);return true;}
 }
 if(!(p=Resolve(key)))return true;(void)AdvanceNativeSourcePlantGraph41(key,PuffChomper1459Graph41::profile,disabled?0.f:.01f,false,Event);return true;
}
bool GetNativeSourcePuffChomper1459Pose41(const Plant*p,SourceAttackTimelinePose41&out){const auto*d=GetNativePlantData(p);if(!IsNativeSourcePuffChomper1459_41(p)||!d->sourceAttack41.timeline.ready||!SourcePuffChomper1459AttackValid41(d->sourceAttack41,d->batchShotCount,d->batchMode))return false;
 const auto&t=d->sourceAttack41.timeline;const auto&state=PuffChomper1459Graph41::states[SourcePlantGraph41Index(PuffChomper1459Graph41::profile,t.phase)];out={};out.state=state.nativeTrack;out.seconds=float((double(t.loops)*state.duration+t.seconds)/d->animationSpeed);return true;}
