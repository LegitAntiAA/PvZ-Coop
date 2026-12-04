// Source4F2630/4F17A0/4F63A0/642400/633E10; no legacy controller alias.
namespace {
bool KelpCoreBindings41(Plant*p){float x=0,y=0;return IsNativeSourceKelpCore41(p)&&Host(p)&&NativeSourceDamage41WorldSupported(p->mBoard)&&GetNativeSourcePlantNodePoint(p,"Grab/grabs",x,y)&&
 (GetNativePlantData(p)->kind==1050||(EnsureNativeProjectileVisuals(p->mBoard,GetNativePlantData(p)->kind==941?115:32)&&GetNativeSourcePlantNodePoint(p,"Shoot",x,y)))&&
 LawnNet::NetSourceSound284Ready(p->mApp,62)&&LawnNet::NetSourceSound284Ready(p->mApp,24);}
bool KelpUnique41(Plant*p,Zombie*z){const auto*d=GetNativeSourceZombieData(z);if(!d||!z||z->mDead||z->mMindControlled)return false;
 const int s=GetNativeFusionZombieStatus(z);switch(s){case 1:case 3:case 7:case 9:case 10:case 12:case 16:case 20:case 21:case 22:case 23:case 24:case 44:return false;default:break;}
 return GetNativePlantData(p)->kind!=1050||!d->beforeDying;
}
void KelpSquash41(Plant*p){SourceTangleArea41(p,1,600,14,true,false,true);}
void KelpMoving41(Plant*p){
 auto*d=GetNativePlantData(p);auto&s=d->sourceKelpGrab41;if(s.movingElapsed<0)return;
 if(s.movingElapsed<.5f){s.grabY+=.01f*float(GetNativeFusionPixelsY(p->mBoard));s.movingElapsed+=.01f;
  if(auto*z=CapturedTarget(p)){const auto*c=GetNativeContext(p->mBoard);const auto it=c->sourceKelpTransformParents41.find(p->mBoard->mZombies.DataArrayGetID(z));
   if(it!=c->sourceKelpTransformParents41.end()&&it->second.fullUid==p->mBoard->mPlants.DataArrayGetID(p)&&it->second.instanceToken==d->instanceToken&&it->second.epoch==c->epoch&&it->second.lifetimeSerial==GetNativeContextLifetimeSerial41(p->mBoard)){z->mPosY+=.01f*float(GetNativeFusionPixelsY(p->mBoard));z->mY=int(z->mPosY);}}
  return;}
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;const uint16_t kind=d->kind;s.movingElapsed=-1;d->batchMode=0;
 const bool hadTarget=CapturedTarget(p)!=nullptr;KillSourceTangleCapture41(p);const auto*c=key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial?GetNativeContext(key.board):nullptr;
 if(!c||c->epoch!=key.epoch||c->adventureTeardown)return;if(hadTarget)AddNativeSourceStarMissionCount41(key.board,28);p=ResolveNativeAttributePlant41(key);if(!p)return;d=GetNativePlantData(p);
 if(kind!=941){d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)+1u);if(d->sourceAttributeCount41>2){LawnNet::NetPlaySourceSound284(p->mApp,24,.5f,1);p->Die(0);}}
}
bool KelpCoreCapture41(Plant*p){
 auto*d=GetNativePlantData(p);if(d->batchMode||CapturedTarget(p)||NativePlantDisabled363(p)||(d->kind==941&&d->sourceAttribute41.remaining!=0))return true;
 float px=0,py=0;if(!GetNativeSourcePlantNodePoint(p,"",px,py))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(uint32_t uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);if(!KelpUnique41(p,z)||!zd||SourceChomper41Gargantuar(zd->kind)||z->mRow!=p->mRow||NativeWater268ZombieCaptured(z)||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  float axisX=0,axisY=0;if(!GetNativeSourceZombie269NodePoint(z,"",axisX,axisY))continue;const int col=p->mBoard->PixelToGridX(int(axisX),int(axisY));if(!p->mBoard->IsValidGridCell(col,z->mRow)||!p->mBoard->IsPoolSquare(col,z->mRow))continue;
  std::array<MiasmaPoint41,8>points;uint8_t n=0;bool enabled=false,touch=false;if(!QueryNativeSourceRawRootCollider41(z,points,n,enabled)||!enabled)continue;
  for(unsigned i=0;i<n;++i)points[i]={(points[i].x-px)/float(kFusionBasePixelsX),-(points[i].y-py)/float(GetNativeFusionPixelsY(p->mBoard))};
  if(!FusionShulkBoxPolygon41(-1,-1,1,1,{points.data(),n},touch)||!touch||!CanRetireNativeSourceZombie313(z,2))continue;
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y)||!ApplyNativeSourceZombieStatus0_41(z))return false;
  p->mTargetZombieID=p->mBoard->ZombieGetID(z);d=GetNativePlantData(p);d->waterTargetId=z->mNetId;d->waterTargetToken=unsigned(p->mTargetZombieID);d->batchMode=20;
  d->sourceKelpGrab41.grabX=x-.75f*float(kFusionBasePixelsX);d->sourceKelpGrab41.grabY=y-.25f*float(GetNativeFusionPixelsY(p->mBoard));
  d->sourceKelpGrab41.timeline.shootQueued=true;if(d->kind==1050)d->sourceAttack41.timeline.shootQueued=true;
  if(d->kind==941)d->sourceAttribute41.remaining=10; // Actual direct+1F0 assignment, no setter/max/revision.
  z->StopEating();z->mVelX=0;LawnNet::NetPlaySourceSound284(p->mApp,62,.5f,1);LawnNet::NetPlaySourceSound284(p->mApp,24,.5f,1);return true;
 }return true;
}
bool KelpCoreEnemy41(Plant*p){float px=0,py=0;if(!GetNativeSourcePlantNodePoint(p,"",px,py))return false;
 const float right=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);float x=0,y=0;if(KelpUnique41(p,z)&&std::abs(z->mRow-p->mRow)<=1&&GetNativeSourceZombie269NodePoint(z,"",x,y)&&x>px&&x<right)return true;}
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(z&&!z->mDead&&d&&(d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;}return NativeGoldMagnet269CanTrigger(p);
}
bool KelpCoreEvent41(Plant*p,FusionSourceGraph313Event e,int32_t){
 if(e==FusionSourceGraph313Event::PlantKelpAnimSquash41){KelpSquash41(p);return true;}
 if(e==FusionSourceGraph313Event::PlantKelpGrab41){if(auto*z=CapturedTarget(p)){NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;GetNativeContext(p->mBoard)->sourceKelpTransformParents41[p->mBoard->mZombies.DataArrayGetID(z)]=key;}GetNativePlantData(p)->sourceKelpGrab41.movingElapsed=0;KelpMoving41(p);return true;}
 if(e!=FusionSourceGraph313Event::PlantAnimShoot41)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*b=key.board;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;const int row=p->mRow,rows=GetNativeFusionRowCount(b);const uint16_t bullet=key.kind==941?115:32;
 // Source upper/lower first, central last, with the exact edge+0.5 position.
 const auto emit=[&](int r,bool edge){return CreateNativeSourceKelpBullet41(b,r,x+(edge?.5f*float(kFusionBasePixelsX):0),y,bullet,raw,-1,edge?0:2)!=nullptr;};
 if(!emit(row>0?row-1:row,row==0))return false;if(!ResolveNativeAttributePlant41(key))return true;
 if(!emit(row+1<rows?row+1:row,row==rows-1))return false;if(!ResolveNativeAttributePlant41(key))return true;
 if(!CreateNativeSourceKelpBullet41(b,row,x,y,bullet,raw,-1,0))return false;
 if(ResolveNativeAttributePlant41(key))LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1);return true;
}
bool KelpAttributeNop41(const NativePlant41Key&){return true;}
}
bool IsNativeSourceKelpCore41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&SourceKelpCore41Kind(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool ReadNativeSourceKelpGrab41(const Plant*p,SourceAttackTimeline41&t,uint32_t&e){const auto*d=GetNativePlantData(p);if(!d||!SourceKelpCore41Kind(d->kind))return false;t=d->sourceKelpGrab41.timeline;e=d->sourceKelpGrab41.events;return true;}
bool WriteNativeSourceKelpGrab41(Plant*p,const SourceAttackTimeline41&t,uint32_t e){auto*d=GetNativePlantData(p);if(!d||!SourceKelpCore41Kind(d->kind))return false;d->sourceKelpGrab41.timeline=t;d->sourceKelpGrab41.events=e;return true;}
bool InitializeNativeSourceKelpCore41(Plant*p){if(!KelpCoreBindings41(p))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 const float speed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const bool shooter=d->kind!=1050;const float initial=shooter?SourceKelpCore41Interval(d->kind)*RandRangeFloat(.2f,.8f):0;
 if(!InitializeNativeSourceAttack41(p,shooter?SourcePlantAttack41Policy::PlainPlant:SourcePlantAttack41Policy::DamageOnly,initial))return false;d=GetNativePlantData(p);d->animationSpeed=speed;
 d->batchMode=d->batchBagCount=d->batchRageTicks=d->batchShotCount=d->productionTicks=d->pendingProductionTicks=d->damageStage=0;d->sourceAttributeCount41=0;d->sourceAttribute41={};if(d->kind==941)d->sourceAttribute41.ready=true;
 d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;d->sourceKelpGrab41={};d->sourceKelpGrab41.timeline.ready=true;d->sourceKelpGrab41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->idleSeconds=0;d->shootSeconds=-1;d->waterTargetId=0;d->waterTargetToken=0;p->mTargetZombieID=ZOMBIEID_NULL;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;p->SetSleeping(false);
 if(d->kind==941&&!p->mBoard->IsPoolSquare(p->mPlantCol,p->mRow)){float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;p->Die(0);
  const auto*c=key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial?GetNativeContext(key.board):nullptr;if(c&&c->epoch==key.epoch&&!c->adventureTeardown)(void)CreateNativeDroppedCard269(key.board,941,0,x,y-.5f*float(GetNativeFusionPixelsY(key.board)),true);}
 return true;
}
bool UpdateNativeSourceKelpCore41(Plant*p){if(!IsNativeSourceKelpCore41(p))return false;if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!StepNativeSourceAttack41(p,.01f,1,false))return true;
 KelpMoving41(p);p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);
 if(d->kind==941)(void)AdvanceNativeAttributeClock41(p,.01f,KelpAttributeNop41);p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
 const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;if(!active)return true;
 if(!(p->mBoard->mMainCounter&1))(void)KelpCoreCapture41(p);p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
 if(d->kind!=1050){auto&s=d->sourceAttack41;s.countdown-=.01f*(1.f+s.speedAdder);if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);if(KelpCoreEnemy41(p))s.timeline.shootQueued=true;}}
 d->idleSeconds+=.01f*d->animationSpeed;const SourcePlantGraph41Profile*profiles[]={&SourceKelpGraphs41::Main(key.kind),&SourceKelpGraphs41::grabProfile};const bool secondary[]={false,false};
 (void)AdvanceNativeSourcePlantGraphs41(key,profiles,2,.01f,secondary,KelpCoreEvent41);return true;
}
bool RestoreNativeSourceKelpCoreClock41(Plant*p){if(!IsNativeSourceKelpCore41(p))return false;auto&s=GetNativePlantData(p)->sourceAttack41;s.countdown=s.interval;return true;}
bool GetNativeSourceKelpGrabAnchor41(const Plant*p,float&x,float&y){if(!IsNativeSourceKelpCore41(p)||!GetNativePlantData(p)->sourceAttack41.timeline.ready||GetNativePlantData(p)->batchMode!=20)return false;const auto&s=GetNativePlantData(p)->sourceKelpGrab41;x=s.grabX;y=s.grabY;return true;}
bool IsNativeSourceKelpHolding41(const Zombie*z){const auto*c=z?GetNativeContext(z->mBoard):nullptr;if(!c||z->mDead)return false;for(const auto&[uid,d]:c->plants){if(!SourceKelpCore41Kind(d.kind)||!FusionUsesSource41Plant(d.kind)||d.batchMode!=20)continue;auto*p=z->mBoard->mPlants.DataArrayTryToGet(uid);if(p&&!p->mDead&&CapturedTarget(p)==z)return true;}return false;}
bool GetNativeSourceKelpCorePose41(const Plant*p,SourceAttackTimelinePose41&main,SourceAttackTimelinePose41&grab){
 if(!IsNativeSourceKelpCore41(p))return false;const auto*d=GetNativePlantData(p);if(!d->sourceAttack41.timeline.ready)return false;
 const auto sample=[&](const SourcePlantGraph41Profile&profile,const SourceAttackTimeline41&t,SourceAttackTimelinePose41&out){
  FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
  const auto one=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));clock=rate>0?float((double(loops)*s.duration+seconds)/rate):0;};
  out={};one(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){one(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;};
 return sample(SourceKelpGraphs41::Main(d->kind),d->sourceAttack41.timeline,main)&&sample(SourceKelpGraphs41::grabProfile,d->sourceKelpGrab41.timeline,grab);
}
