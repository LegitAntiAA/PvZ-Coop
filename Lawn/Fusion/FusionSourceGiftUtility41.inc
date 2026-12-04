namespace GiftUtilityNative41 {
bool Host(Plant*p){return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&p->mIsOnBoard&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
Plant* Allocated(const NativePlant41Key&key){
 if(!key.app||key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial)return nullptr;
 const auto*c=GetNativeContext(key.board);if(!c||c->epoch!=key.epoch||c->adventureTeardown)return nullptr;
 auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);return p&&d&&d->kind==key.kind&&d->instanceToken==key.instanceToken?p:nullptr;
}
bool Puff(Plant*p,float up,float&x,float&y){
 if(!GetNativeSourcePlantNodePoint(p,"",x,y)||!EnsureNativeSourceEffect269(p->mBoard,11))return false;
 return SpawnNativeSourceEffect269(p->mBoard,11,x,y-up*float(GetNativeFusionPixelsY(p->mBoard)),p->mRenderOrder,true);
}
Plant* Certain(Board*b,int col,int row,uint16_t kind){
 if(!b->IsValidGridCell(col,row))return nullptr;std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(b,col,row,cell))return nullptr;
 for(const auto&key:cell)if(key.kind==kind)if(auto*p=ResolveNativeAttributePlant41(key))return p;return nullptr;
}
bool Imitater(Plant*p){
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;World world(key.board);const int col=p->mPlantCol,row=p->mRow;float x=0,y=0;
 if(!Puff(p,.5f,x,y))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;p->Die(2);
 if(!world.Same())return true;uint16_t selected=245;std::vector<NativePlant41Key>cell;
 if(!CaptureNativeSourcePlantGridCellOrder41(key.board,col,row,cell))return false;
 for(const auto&ref:cell){auto*other=ResolveNativeAttributePlant41(ref);const auto*d=GetNativePlantData(other);uint32_t tags=0;
  if(!other||!d||!TryGetNativeSourcePlantTags41(other,tags))continue;
  using namespace Source41Generated;
  if((tags&(Tag41_flyingPlant|Tag41_pumpkinPlant|Tag41_potPlant))||d->kind==12||d->kind==366||d->kind==950||d->kind==1473||d->kind==245)continue;
  if(SourcePeaPultCarry41Kind(d->kind)&&d->sourcePeaPultCarry41.imitatless)continue;
  bool red=false;for(auto id:sourceRedPlants41)if(d->kind==id){red=true;break;}if(!red)selected=d->kind;
 }
 p=Allocated(key);if(!p||!world.Same())return true;
 if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 // Ordinary BoardTag.freeCamera and Travel OnStarUp are absent. No invented
 // placement/camera choice or shared static callback is added for them.
 return CreateNativeDroppedCard269(key.board,selected,0,x,y-.5f*float(GetNativeFusionPixelsY(key.board)))!=nullptr;
}
bool Snow(Plant*p){
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;World world(key.board);const int col=p->mPlantCol,row=p->mRow;float x=0,y=0;
 if(!Puff(p,.3f,x,y))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;p->Die(0);if(!world.Same())return true;
 // Source BoardTag.isSuperRandom is not enabled by ordinary co-op campaign
 // access. Random plant selection UI is independent of that source tag.
 std::vector<uint16_t>pool;const bool water=key.board->IsPoolSquare(col,row);
 for(auto kind:sourceGiftBasicPlants41)if(SourceSnowGiftAllowed41(kind,water))pool.push_back(kind);
 if(pool.empty())return false;const uint16_t selected=pool[RandRangeInt(0,int(pool.size())-1)];
 auto*g=CreateNativeSourceFrozenPlant41(key.board,col,row,selected);const auto*def=FusionFindPlant(selected);if(!g||!def)return false;
 const int32_t raw=std::bit_cast<int32_t>(uint32_t(def->maxHealth)*10u);g->mFusionFrozen41.health=g->mFusionFrozen41.maxHealth=float(std::clamp(raw,2000,10000));return true;
}
bool Mix(const NativePlant41Key&key){
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;World world(key.board);const int col=p->mPlantCol,row=p->mRow;p->Die(2);p=Allocated(key);if(!p||!world.Same())return true;
 float x=0,y=0;if(!Puff(p,.5f,x,y))return false;if(!world.Same())return true;
 std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(key.board,col,row,cell))return false;
 for(const auto&ref:cell){auto*center=ResolveNativeAttributePlant41(ref);if(!center)continue;
  const SourceTitanGiftRecipe41*recipe=nullptr;for(const auto&r:sourceTitanGiftRecipes41)if(r.center==ref.kind){recipe=&r;break;}if(!recipe)continue;
  if(!GetNativeSourcePlantNodePoint(center,"",x,y))return false;
  auto*left=Certain(key.board,center->mPlantCol-1,center->mRow,recipe->left);auto*right=Certain(key.board,center->mPlantCol+1,center->mRow,recipe->right);
  if(!left||!right)continue;NativePlant41Key leftKey,rightKey;if(!TryBindNativePlant41(left,leftKey)||!TryBindNativePlant41(right,rightKey))return false;
  if(!CreateNativeDroppedCard269(key.board,recipe->result,0,x,y-float(GetNativeFusionPixelsY(key.board))))return false;
  if(!world.Same())return true;if((right=ResolveNativeAttributePlant41(rightKey)))right->Die(0);
  if(!world.Same())return true;if((left=ResolveNativeAttributePlant41(leftKey)))left->Die(0);
  if(!world.Same())return true;if((center=ResolveNativeAttributePlant41(ref)))center->Die(0);
  if(world.Same())LawnNet::NetPlaySourceSound284(key.app,125,.5f,1.f);return true;
 }
 p=Allocated(key);if(!p||!world.Same())return true;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 return CreateNativeDroppedCard269(key.board,244,0,x,y-float(GetNativeFusionPixelsY(key.board)))!=nullptr;
}
bool Attribute(const NativePlant41Key&key){
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;if(key.kind==244)return Mix(key);
 if(key.kind!=245)return false;GetNativePlantData(p)->sourceAttack41.timeline.shootQueued=true;return true;
}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t){return event==FusionSourceGraph313Event::PlantGiftOpen41?Snow(p):event==FusionSourceGraph313Event::PlantImitaterExplode41&&Imitater(p);}
}
bool IsNativeSourceGiftUtility41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&SourceGiftUtility41Kind(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool InitializeNativeSourceGiftUtility41(Plant*p){using namespace GiftUtilityNative41;
 if(!IsNativeSourceGiftUtility41(p)||!Host(p)||!EnsureNativeSourceEffect269(p->mBoard,11))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 const float speed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;d=GetNativePlantData(p);d->animationSpeed=speed;
 d->sourceAttribute41=d->kind==233?SourceAttributeClock41{}:SourceAttributeClock41{true,d->kind==244?2.f:1.5f,-1,0,false,0};d->sourceAttributeCount41=0;
 d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=d->kind==233?SourceAttackPhase41::ShooterShoot:SourceAttackPhase41::ShooterEmpty;
 d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceGiftUtility41(Plant*p){using namespace GiftUtilityNative41;
 if(!IsNativeSourceGiftUtility41(p))return false;if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 if(key.kind!=233){(void)AdvanceNativeAttributeClock41(p,.01f,GiftUtilityNative41::Attribute);p=ResolveNativeAttributePlant41(key);if(!p)return true;}
 auto*d=GetNativePlantData(p);d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,SourceGiftUtilityGraph41::Profile(key.kind),.01f,false,Event);return true;
}
bool GetNativeSourceGiftUtilityPose41(const Plant*p,SourceAttackTimelinePose41&out){
 const auto*d=GetNativePlantData(p);if(!IsNativeSourceGiftUtility41(p)||!d->sourceAttack41.timeline.ready||!SourceGiftUtilityAttackValid41(d->kind,d->sourceAttack41,d->batchShotCount))return false;
 const auto&profile=SourceGiftUtilityGraph41::Profile(d->kind);const auto&t=d->sourceAttack41.timeline;FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));clock=rate>0?float((double(loops)*s.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
