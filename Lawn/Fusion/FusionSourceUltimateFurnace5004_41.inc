// Source UltimateFurnace598200..599000 and genuine EssenceUpdate coroutine.
namespace UltimateFurnace5004Native41 {
bool Shoot(const NativePlant41Key&key){
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;float x=0,y=0,sx=0,sy=0;
 if(!GetNativeSourcePlantNodePoint(p,"ice2",x,y)||!p->GetShadowCenter(sx,sy))return false;
 FusionLobberLaunch launch;if(!TryMakeFusionLobberVelocityLaunch({x,y},{sx,sy},{0,0},1,nullptr,launch,GetNativeFusionPixelsY(key.board)))return false;
 const uint16_t owner=p->mNetId;const int row=p->mRow;auto*q=EmitNativeSource41LobberChild(key.board,row,sy,launch,137,10,-1);
 if(!BoardCurrent(key))return true;if(!q)return false;auto*d=GetNativeProjectileData(q);d->sourceParentId41=owner;d->sourceParentToken41=key.instanceToken;return true;
}
bool Drop(const NativePlant41Key&key){
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;const int col=p->mPlantCol,row=p->mRow;
 std::vector<std::pair<uint32_t,uint32_t>> frozen;GridItem*g=nullptr;while(key.board->IterateGridItems(g))if(!g->mDead&&g->mGridItemType==GRIDITEM_FUSION_FREEZED)frozen.push_back({g->mFusionFrozen41.birthOrder,key.board->mGridItems.DataArrayGetID(g)});
 std::sort(frozen.begin(),frozen.end()); // Source frozenList reverse insertion order, never DataArray slot order.
 bool first=true;for(size_t n=frozen.size();n-->0;){if(!BoardCurrent(key))return true;g=key.board->mGridItems.DataArrayTryToGet(frozen[n].second);if(!g||g->mDead||std::abs(g->mGridX-col)>1||std::abs(g->mGridY-row)>1)continue;
  const float value=g->mFusionFrozen41.maxHealth*(first?1.f:.25f)+1.f;first=false;
  const int raw=!std::isfinite(value)||double(value)>=2147483648.?INT32_MIN:int(value);(void)DamageNativeFrozenPlant41(g,raw,false);
 }
 if(!BoardCurrent(key))return true;std::vector<NativePlant41Key>list;if(!CaptureNativeSource3x3PlantOrder41(key.board,col,row,list))return false;
 for(const auto&target:list){auto*q=ResolveNativeAttributePlant41(target);uint32_t tags=0;if(!q||!TryGetNativeSourcePlantTags41(q,tags)||(tags&Source41Generated::Tag41_snowPlant)==0)continue;
  for(unsigned n=0;n<10;++n){if(!BoardCurrent(key))return true;q=ResolveNativeAttributePlant41(target);if(!q)break;if(!SuperFurnace1234Native41::Charge(q))return false;}
 }
 // DropEssence calls virtual AnimShoot75 directly. Its controller has only
 // idle; no invented shoot animation or periodic animation marker exists.
 return Shoot(key);
}
bool SetEssence(const NativePlant41Key&key,int value){
 if(value>3&&!Drop(key))return false;auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;
 GetNativePlantData(p)->sourceUltimateFurnace5004_41.essence=(std::min)(value,3);return true;
}
bool Attribute(const NativePlant41Key&key){
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,3,next))return false;d->sourceAttribute41=next;
 // Exact own method does not decrement the stored essence for this pulse.
 return Drop(key);
}
bool Reactive(const NativePlant41Key&key){
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;const int count=GetNativePlantData(p)->sourceUltimateFurnace5004_41.essence;if(count<=0)return true;
 const int col=p->mPlantCol,row=p->mRow;std::vector<NativePlant41Key>list;if(!CaptureNativeSource3x3PlantOrder41(key.board,col,row,list))return false;
 for(const auto&target:list){if(!BoardCurrent(key))return true;auto*q=ResolveNativeAttributePlant41(target);if(!q)continue;const auto*d=GetNativePlantData(q);
  bool due=NativeSourcePlantAnimatorStopped36341(q)||float(q->mPlantHealth)<float(q->mPlantMaxHealth)*.34f;
  if(!due&&d->sourceCurseValue41>0)due=d->sourceCurseValue41/float(q->mPlantHealth)>.66f;
  if(!due){GridItem*g=nullptr;while(key.board->IterateGridItems(g))if(!g->mDead&&g->mGridItemType==GRIDITEM_FUSION_FREEZED&&std::abs(g->mGridX-col)<=1&&std::abs(g->mGridY-row)<=1){due=true;break;}}
  if(due){if(!SetEssence(key,count-1))return false;return Drop(key);}
 }
 return true;
}
}
bool IsNativeSourceUltimateFurnace5004_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==5004&&FusionUsesSource41Plant(5004);}
void NativeSourceUltimateFurnace5004Moved41(Plant*p){
 if(!IsNativeSourceUltimateFurnace5004_41(p)||!SuperFurnace1234Native41::Host(p))return;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
 std::vector<NativePlant41Key>list;for(int col=p->mPlantCol-2;col<=p->mPlantCol+2;++col)for(int row=p->mRow-2;row<=p->mRow+2;++row){if(!key.board->IsValidGridCell(col,row))continue;std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(key.board,col,row,cell))return;list.insert(list.end(),cell.begin(),cell.end());}
 for(const auto&other:list){auto*q=ResolveNativeAttributePlant41(other);if(q&&q!=p&&other.kind==5004){float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return;p->Die(8);if(BoardCurrent(key))(void)CreateNativeDroppedCard269(key.board,5004,0,x,y-.5f*float(GetNativeFusionPixelsY(key.board)),true);return;}}
 // Every real Near call starts one actual coroutine, including OnMove. No
 // uniqueness assumption or arbitrary cap removes overlapping source tasks.
 GetNativePlantData(p)->sourceUltimateFurnace5004_41.waits.push_back({15,uint32_t(key.board->mMainCounter)});
}
void InfluenceNativeSourceUltimateFurnace5004ByIce41(Plant*p){
 if(!IsNativeSourceUltimateFurnace5004_41(p)||!SuperFurnace1234Native41::Host(p))return;NativePlant41Key key;if(TryBindNativePlant41(p,key))(void)UltimateFurnace5004Native41::SetEssence(key,GetNativePlantData(p)->sourceUltimateFurnace5004_41.essence+1);
}
bool UpdateNativeSourceFurnaceEssenceWaits5004_41(Board*b,float delta){
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!std::isfinite(delta)||delta<0||b->mPaused||b->mApp->mGameScene!=SCENE_PLAYING)return false;
 const auto*c=GetNativeContext(b);if(!c)return false;
 bool hasOwner=false;for(const auto&[uid,data]:c->plants)if(data.kind==5004&&FusionUsesSource41Plant(5004)){auto*p=b->mPlants.DataArrayTryToGet(uid);if(p&&!p->mDead){hasOwner=true;break;}}
 if(!hasOwner)return true;
 std::vector<NativePlant41Key>list;if(!CaptureNativeSourcePlantListOrder41(b,list,false))return false;
 for(const auto&key:list)if(key.kind==5004){auto*p=ResolveNativeAttributePlant41(key);if(!p)continue;const size_t count=GetNativePlantData(p)->sourceUltimateFurnace5004_41.waits.size();
  for(size_t n=0;n<count;++n){p=ResolveNativeAttributePlant41(key);if(!p)break;auto&state=GetNativePlantData(p)->sourceUltimateFurnace5004_41;if(n>=state.waits.size())break;auto wait=state.waits[n];
   if(wait.registeredTick==uint32_t(b->mMainCounter))continue;wait.remaining-=delta;
   const bool due=wait.remaining<=0;if(due){wait.remaining=15;wait.registeredTick=uint32_t(b->mMainCounter);}state.waits[n]=wait;
   if(due&&!UltimateFurnace5004Native41::SetEssence(key,state.essence+1))return false;
  }
 }
 return true;
}
bool InitializeNativeSourceUltimateFurnace5004_41(Plant*p){
 if(!IsNativeSourceUltimateFurnace5004_41(p)||!SuperFurnace1234Native41::Host(p))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 if(!EnsureNativePlantVisuals(p->mBoard,5004)||!PrepareNativeGeneratedLobber41(p->mBoard,137))return false;
 const float origin=RandRangeFloat(.9f,1.1f);if(!InitializeNativeFurnace41(p)||!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
 d=GetNativePlantData(p);d->animationSpeed=origin;d->sourceUltimateFurnace5004_41={};d->sourceFurnaceShootTimer1234_41=0;d->sourceFurnaceStartPending1234_41=true;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchMode=d->damageStage=d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool UpdateNativeSourceUltimateFurnace5004_41(Plant*p){
 if(!IsNativeSourceUltimateFurnace5004_41(p))return false;if(!SuperFurnace1234Native41::Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;const bool active=!NativeSourcePlantAnimatorStopped36341(p)&&GetNativeSourceAttackSpeedFactor41(p)>0&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;if(!active)return true;
 if(!(key.board->mMainCounter&1)){(void)UltimateFurnace5004Native41::Reactive(key);p=ResolveNativeAttributePlant41(key);if(!p)return true;}
 (void)AdvanceNativeAttributeClock41(p,.01f,UltimateFurnace5004Native41::Attribute);p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);
 d->sourceFurnaceShootTimer1234_41-=.01f;if(d->sourceFurnaceShootTimer1234_41<0)d->sourceFurnaceShootTimer1234_41=15; // Inherited shoot trigger has no transition in this controller.
 d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,SourceUltimateFurnace5004Graph41::profile,.01f,false,[](Plant*,FusionSourceGraph313Event,int32_t){return false;});return true;
}
bool GetNativeSourceUltimateFurnace5004Pose41(const Plant*p,SourceAttackTimelinePose41&out){
 if(!IsNativeSourceUltimateFurnace5004_41(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;if(!SourceUltimateFurnace5004AttackValid41(d->sourceAttack41,d->batchShotCount)||!t.ready)return false;
 out={};out.state="idle";out.seconds=float((double(t.loops)*2+t.seconds)/d->animationSpeed);return true;
}
