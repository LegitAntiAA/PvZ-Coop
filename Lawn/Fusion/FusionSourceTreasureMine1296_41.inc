// TreasureMine is a plain Plant, with an independent cosmetic flash layer.
namespace Treasure1296Native41 {
bool Owned(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==1296&&FusionUsesSource41Plant(1296);}
Plant* Allocated(const NativePlant41Key&key){NativePlant41Facts f;if(!TryReadNativePlant41(key,f))return nullptr;return key.board->mPlants.DataArrayTryToGet(key.fullUid);}
bool DropZombie(Plant*p){NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;World world(key.board);const int row=p->mRow;float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;p->Die(0);if(!world.Same())return true;
 NativeSourceZombieSpawnRequest request;request.kind=105;request.row=row;request.positioned=true;request.shadowX=x;
 auto*z=SpawnNativeSourceZombie(key.board,request);if(z){NativePoisonRecipient41 target;if(!CaptureNativePoisonRecipient41(z,target))return false;
  // Source writes only firstArmorHealth, then calls the real virtual TakeDamage.
  z->mHelmHealth=0;(void)ApplyNativeSourceTypedDamage41(z,0,1,-1,false);if(!world.Same())return true;}
 LawnNet::NetPlaySourceSound284(key.app,47,.5f,1.f);return true;
}
bool DropCard(Plant*p){NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;std::vector<uint16_t>pool;
 if(!CaptureNativeSourceRandomPlantPool41(key.board,pool))return false;
 // Current ordinary profile has BoardTag.enableAllTravelPlant=false.
 pool.erase(std::remove_if(pool.begin(),pool.end(),[](uint16_t k){return SourceIsUltiPlant41(k);}),pool.end());
 if(const auto i=std::find(pool.begin(),pool.end(),uint16_t(918));i!=pool.end())pool.erase(i);
 if(pool.empty())return false;const uint16_t kind=pool[size_t(RandRangeInt(0,int(pool.size())-1))];float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"",x,y)||!CreateNativeDroppedCard269(key.board,kind,0,x,y))return false;
 p=ResolveNativeAttributePlant41(key);if(!p)return true;LawnNet::NetPlaySourceSound284(key.app,125,.5f,1.f);
 auto&rest=GetNativePlantData(p)->sourceTreasureMine1296_41.restPlant;--rest;if(rest<=0)p->Die(0);return true;
}
bool Give(Plant*p){NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;World world(key.board);const bool treasure=NativeSourceTreasureCell1296_41(key.board,p->mPlantCol,p->mRow);
 const int draw=RandRangeInt(0,99);if(!treasure&&draw==0)return DropZombie(p);
 if(draw<(treasure?33:11))return DropCard(p);
 const int col=p->mPlantCol,row=p->mRow;const float x=float(key.board->GetCellCenterX(col,row)),y=float(key.board->GridToPixelY(col,row)+50);
 if(!CreateNativeSourceSunItemAt41(key.board,0,x,y)||!world.Same())return false;
 if(!EmitNativeMoneyItem(key.board,x,y,34)||!world.Same())return false;
 LawnNet::NetPlaySourceSound284(key.app,66,.5f,1.f);return true;
}
bool Event(Plant*p,FusionSourceGraph313Event e,int32_t){return e==FusionSourceGraph313Event::PlantAnimGive41&&Give(p);}
bool Pose(const Plant*p,const SourcePlantGraph41Profile&profile,const SourceAttackTimeline41&t,uint32_t events,SourceAttackTimelinePose41&out){const auto*d=GetNativePlantData(p);
 if(!SourcePlantGraph41TimelineValid(profile,t,events,false))return false;FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&state=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=state.nativeTrack;const float rate=FusionSourceGraph313Rate(state,FusionSourceGraph313Multiplier(state,input));time=rate>0?float((double(loops)*state.duration+seconds)/rate):0;};out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}else out.incomingWeight=1;return true;
}
}
bool InitializeNativeSourceTreasurePoints1296_41(Board*b,std::span<const SourceTreasurePoint1296_41>points){
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||b->GetColumnCount()>10||GetNativeFusionRowCount(b)>6)return false;
 uint64_t bits=0;for(auto p:points){if(!b->IsValidGridCell(p.column,p.row))return false;bits|=uint64_t(1)<<(p.row*10+p.column);}auto*c=GetNativeContext(b);if(!c)return false;c->sourceTreasureCells1296_41=bits;return true;
}
bool NativeSourceTreasureCell1296_41(const Board*b,int col,int row){const auto*c=GetNativeContext(b);return c&&b&&b->IsValidGridCell(col,row)&&col<10&&row<6&&(c->sourceTreasureCells1296_41&(uint64_t(1)<<(row*10+col)));}
bool ReadNativeSourceTreasure1296Flash41(const Plant*p,SourceAttackTimeline41&t,uint32_t&e){if(!Treasure1296Native41::Owned(p))return false;const auto&s=GetNativePlantData(p)->sourceTreasureMine1296_41;t=s.flash;e=s.flashEvents;return true;}
bool WriteNativeSourceTreasure1296Flash41(Plant*p,const SourceAttackTimeline41&t,uint32_t e){if(!Treasure1296Native41::Owned(p))return false;auto&s=GetNativePlantData(p)->sourceTreasureMine1296_41;s.flash=t;s.flashEvents=e;return true;}
bool InitializeNativeSourceTreasureMine1296_41(Plant*p){if(!Treasure1296Native41::Owned(p))return false;auto*d=GetNativePlantData(p);
 (void)RandRangeFloat(.9f,1.1f); // Factory348 draw; interval0 performs no countdown/produce draw.
 d->sourceTreasureMine1296_41={};d->sourceTreasureMine1296_41.timer=30;d->sourceTreasureMine1296_41.flash.ready=true;d->sourceTreasureMine1296_41.flash.phase=SourceAttackPhase41::ShooterEmpty;
 d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->sourceAttributeCount41=30;d->sourceAttribute41={};d->sourceFurnace41={};d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceTreasureMine1296_41(Plant*p){if(!Treasure1296Native41::Owned(p))return false;if(p->mDead||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 if(NativeSourcePlantAnimatorStopped36341(p))return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);
 const bool active=!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE&&GetNativeSourceAttackSpeedFactor41(p)>0;
 if(active){auto&s=d->sourceTreasureMine1296_41;s.timer-=.01f;if(NativeSourceTreasureCell1296_41(key.board,p->mPlantCol,p->mRow))s.timer-=.005f;
  if(s.timer<=0){s.timer=float(d->sourceAttributeCount41);d->sourceAttack41.timeline.shootQueued=true;LawnNet::NetPlaySourceSound284(key.app,48,.5f,1.f);}
  s.flashTimer-=.01f;if(s.flashTimer<=0){s.flashTimer=s.timer/3.f;s.flash.shootQueued=true;}}
 if(!AdvanceNativeSourcePlantGraph41(key,SourceTreasure1296Graph41::main,.01f,false,Treasure1296Native41::Event))return true;
 if((p=ResolveNativeAttributePlant41(key)))(void)AdvanceNativeSourcePlantGraph41(key,SourceTreasure1296Graph41::flashing,.01f,false,Treasure1296Native41::Event);return true;
}
void NativeSourceTreasureMine1296Death41(Plant*p){if(!Treasure1296Native41::Owned(p))return;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;World world(key.board);float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"",x,y))return;const int row=p->mRow,raw=GetNativePlantData(p)->sourceAttack41.damage;
 if(!ApplyNativeSourcePotatoArea41(key.board,x,y,row,raw,1296)||!world.Same())return;LawnNet::NetPlaySourceSound284(key.app,47,.5f,1.f);
 // Exact Particle8 and camera .15 are deferred cosmetics, no native effect alias.
}
bool GetNativeSourceTreasureMine1296Pose41(const Plant*p,SourceAttackTimelinePose41&main,SourceAttackTimelinePose41&flash){if(!Treasure1296Native41::Owned(p))return false;const auto*d=GetNativePlantData(p);return Treasure1296Native41::Pose(p,SourceTreasure1296Graph41::main,d->sourceAttack41.timeline,d->batchShotCount,main)&&Treasure1296Native41::Pose(p,SourceTreasure1296Graph41::flashing,d->sourceTreasureMine1296_41.flash,d->sourceTreasureMine1296_41.flashEvents,flash);}
