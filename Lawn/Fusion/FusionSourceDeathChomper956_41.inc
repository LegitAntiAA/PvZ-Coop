namespace DeathChomper956Native41 {
bool Host(Plant*p){return p&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
bool Assign(Plant*p,float seconds){SourceAttributeClock41 next;auto*d=GetNativePlantData(p);if(!d||!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,seconds,next))return false;d->sourceAttribute41=next;return true;}
bool Attribute(const NativePlant41Key&key){auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);d->batchMode=0;d->sourceAttack41.timeline.shoot2Queued=true;return true;}
bool Bite(Plant*p){
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;const int col=p->mPlantCol,row=p->mRow;LawnNet::NetPlaySourceSound284(owner.app,49,.5f,1.f);
 std::vector<NativePlant41Key>cell;if(col+1<owner.board->GetColumnCount()&&!CaptureNativeSourcePlantGridCellOrder41(owner.board,col+1,row,cell))return false;
 std::vector<NativePlant41Key>victims;
 for(const auto&key:cell){auto*q=ResolveNativeAttributePlant41(key);if(!q)continue;uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(q,tags))return false;
  if((tags&((1u<<0)|(1u<<14)|(1u<<15)))||SourcePot41SerializedIsLily(key.kind)||key.kind==956||key.kind==254)continue;victims.push_back(key);}
 for(const auto&key:victims){if(!ResolveNativeAttributePlant41(owner))return true;auto*q=ResolveNativeAttributePlant41(key);if(!q)continue;q->Die(0);
  if(!DeathMine983Allocated41(owner))return true;const bool randomDrop=RandRangeInt(0,1)==0;q=DeathMine983Allocated41(key);if(!q)continue;
  if(!randomDrop&&GetNativePlantData(q)->sourceCurseValue41<=0)continue;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(q,"Shadow",x,y))return false;
  if(!CreateNativeDroppedCard269(owner.board,key.kind,0,x,y-.5f*float(GetNativeFusionPixelsY(owner.board)),true))return false;}
 p=ResolveNativeAttributePlant41(owner);if(!p)return true;if(!Assign(p,30))return false;
 if(col+1<owner.board->GetColumnCount()){
  int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;const float x=float(owner.board->GetCellCenterX(col+1,row)-.3*kFusionBasePixelsX);
  const float y=float(owner.board->GetPosYBasedOnRow(x,row)+50-.2*GetNativeFusionPixelsY(owner.board));
  if(!ApplyNativeSourceDoom41(owner.board,x,y,col+1,row,false,false,raw,956))return false;}
 p=ResolveNativeAttributePlant41(owner);if(!p)return true;int raw=0;if(!GetNativeSourceAttackDamage41(p,raw)||!ApplyNativeSourceFireLine363(owner.board,row,false,956,raw,false))return false;
 p=ResolveNativeAttributePlant41(owner);if(!p)return true;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 return DeathMine983SpawnDoll41(owner,x,y,row); // Actual shared DeathMine.SetVo4DF280, not a second summon mechanic.
}
bool Event(Plant*p,FusionSourceGraph313Event e,int32_t){return e==FusionSourceGraph313Event::PlantAnimBite956_41&&Bite(p);}
}
bool IsNativeSourceDeathChomper956_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==956&&FusionUsesSource41Plant(956);}
bool InitializeNativeSourceDeathChomper956_41(Plant*p){
 if(!IsNativeSourceDeathChomper956_41(p)||!DeathChomper956Native41::Host(p))return false;auto*d=GetNativePlantData(p);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;d=GetNativePlantData(p);d->sourceDeathChomperStartPending956_41=true;d->sourceAttribute41={true,0,-1,0,false,0};
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);
 d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=d->batchBagCount=d->batchRageTicks=d->batchShotCount=d->damageStage=d->productionTicks=d->pendingProductionTicks=0;d->waterTargetId=d->waterTargetToken=0;
 p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool StartNativeSourceDeathChomper956_41(Plant*p){
 if(!IsNativeSourceDeathChomper956_41(p)||!DeathChomper956Native41::Host(p)||p->mDead)return true;auto*d=GetNativePlantData(p);if(!d->sourceDeathChomperStartPending956_41)return true;
 d->sourceDeathChomperStartPending956_41=false;d->batchMode=22;if(!DeathChomper956Native41::Assign(p,15))return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;return PlayNativeSourcePlantGraph41(key,SourceDeathChomper956Graph41::profile,SourceAttackPhase41::GatlingShooting,DeathChomper956Native41::Event);
}
bool ActivateNativeSourceDeathChomper956_41(Plant*p){
 if(!IsNativeSourceDeathChomper956_41(p)||!DeathChomper956Native41::Host(p)||p->mDead||!p->mIsOnBoard||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return false;
 auto*d=GetNativePlantData(p);if(d->sourceDeathChomperStartPending956_41||d->batchMode)return false;d->batchMode=22;d->sourceAttack41.timeline.shootQueued=true;return DeathChomper956Native41::Assign(p,1);
}
bool UpdateNativeSourceDeathChomper956_41(Plant*p){
 if(!IsNativeSourceDeathChomper956_41(p))return false;if(!DeathChomper956Native41::Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(NativeSourcePlantAnimatorStopped36341(p)||GetNativeSourceAttackSpeedFactor41(p)<=0||p->mSquished||p->mOnBungeeState!=PlantOnBungeeState::NOT_ON_BUNGEE)return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,DeathChomper956Native41::Attribute);p=ResolveNativeAttributePlant41(key);if(!p)return true;
 GetNativePlantData(p)->idleSeconds+=.01f*GetNativePlantData(p)->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,SourceDeathChomper956Graph41::profile,.01f,true,DeathChomper956Native41::Event);return true;
}
bool GetNativeSourceDeathChomperPose956_41(const Plant*p,SourceAttackTimelinePose41&out){
 if(!IsNativeSourceDeathChomper956_41(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceDeathChomper956Graph41::profile;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,true))return false;FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));clock=rate>0?float((double(loops)*s.duration+seconds)/rate):0;};out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
