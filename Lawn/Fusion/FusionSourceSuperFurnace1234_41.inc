// Source SuperFurnace582160..582CC0. Existing Pine/Advanced Furnace owns
// the real ingredient/type/MixAward state; this subclass overrides its Update.
namespace SuperFurnace1234Native41 {
bool Host(const Plant*p){return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mDead&&!p->mNetGhost&&!p->mApp->NetIsClient()&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
bool Charge(Plant*p){
 const auto*d=GetNativePlantData(p);if(!d||!Host(p))return false;
 switch(d->kind){
 case 37:case 1222:case 1403:case 1469:case 1470:case 1479:return ChargeNativeSnowBasic41(p);
 case 1221:return ChargeNativeSourceLotus41(p);
 case 1258:return ChargeNativeBamboo41(p);
 case 980:return ChargeNativeSourceUltimateBamboo980_41(p); // Its actual virtual override must be supplied with980.
 default:break;
 }
 // Plant.Charge4CB7A0: unchecked attributeCount++, virtual UpdateText.
 auto*state=GetNativePlantData(p);state->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(state->sourceAttributeCount41)+1u);return true;
}
bool Attribute(const NativePlant41Key&key){
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,3,next))return false;d->sourceAttribute41=next;
 const int col=p->mPlantCol,row=p->mRow;
 // Source FrozenPlant list is walked backwards and rebound after each damage.
 std::vector<uint32_t> frozen;GridItem*g=nullptr;while(key.board->IterateGridItems(g))if(!g->mDead&&g->mGridItemType==GRIDITEM_FUSION_FREEZED)frozen.push_back(key.board->mGridItems.DataArrayGetID(g));
 for(size_t n=frozen.size();n-->0;){if(!BoardCurrent(key))return false;g=key.board->mGridItems.DataArrayTryToGet(frozen[n]);if(!g||g->mDead||std::abs(g->mGridX-col)>1||std::abs(g->mGridY-row)>1)continue;
  int32_t raw=0;if(!TrySourceFurnace41HeatDamage(g->mFusionFrozen41.maxHealth,raw))return false;(void)DamageNativeFrozenPlant41(g,raw,false);
 }
 if(!BoardCurrent(key))return false;
 std::vector<NativePlant41Key>list;if(!CaptureNativeSource3x3PlantOrder41(key.board,col,row,list))return false;
 for(const auto&target:list){if(!BoardCurrent(key))return false;auto*q=ResolveNativeAttributePlant41(target);uint32_t tags=0;
  if(q&&std::abs(q->mPlantCol-col)<=1&&std::abs(q->mRow-row)<=1&&TryGetNativeSourcePlantTags41(q,tags)&&(tags&Source41Generated::Tag41_snowPlant))if(!Charge(q))return false;
 }
 // Source TravelAdvanced27-only MixUpdate remains outside ordinary Adventure.
 return true;
}
bool Shoot(Plant*p,FusionSourceGraph313Event event,int32_t){
 if(event!=FusionSourceGraph313Event::PlantAnimShoot41)return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 float x=0,y=0,sx=0,sy=0;if(!GetNativeSourcePlantNodePoint(p,"leaf/water2",x,y)||!p->GetShadowCenter(sx,sy))return false;
 FusionLobberLaunch launch;if(!TryMakeFusionLobberVelocityLaunch({x,y},{sx,sy},{0,0},1,nullptr,launch,GetNativeFusionPixelsY(key.board)))return false;
 // Actual world SetBullet has a NULL fromPlant. TargetPlant is assigned after
 // birth, independently of captured attack/report provenance; Damage literal5.
 const uint16_t ownerNet=p->mNetId;const int row=p->mRow;
 auto*q=EmitNativeSource41LobberChild(key.board,row,sy,launch,137,5,-1);if(!q||!BoardCurrent(key))return false;
 auto*data=GetNativeProjectileData(q);data->sourceParentId41=ownerNet;data->sourceParentToken41=key.instanceToken;return true;
}
}
bool IsNativeSourceSuperFurnace1234_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&(d->kind==1234||d->kind==5004)&&FusionUsesSource41Plant(d->kind);}
void NativeSourceSuperFurnace1234Moved41(Plant*p){
 if(IsNativeSourceUltimateFurnace5004_41(p)){NativeSourceUltimateFurnace5004Moved41(p);return;}
 using namespace SuperFurnace1234Native41;if(!IsNativeSourceSuperFurnace1234_41(p)||!Host(p))return;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;std::vector<NativePlant41Key>list;if(!CaptureNativeSourcePlantListOrder41(key.board,list))return;
 bool nearby=false;for(const auto&other:list){auto*q=ResolveNativeAttributePlant41(other);if(q&&q!=p&&(other.kind==1234||other.kind==5004)&&std::abs(q->mPlantCol-p->mPlantCol)<=1&&std::abs(q->mRow-p->mRow)<=1){nearby=true;break;}}
 if(!nearby)return;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return;p->Die(8);
 if(BoardCurrent(key))(void)CreateNativeDroppedCard269(key.board,1234,0,x,y-.5f*float(GetNativeFusionPixelsY(key.board)),true);
}
bool InitializeNativeSourceSuperFurnace1234_41(Plant*p){
 if(IsNativeSourceUltimateFurnace5004_41(p))return InitializeNativeSourceUltimateFurnace5004_41(p);
 using namespace SuperFurnace1234Native41;if(!IsNativeSourceSuperFurnace1234_41(p)||!Host(p))return false;
 if(GetNativePlantData(p)->sourceAttack41.timeline.ready)return true;
 if(!EnsureNativePlantVisuals(p->mBoard,1234)||!PrepareNativeGeneratedLobber41(p->mBoard,137))return false;
 const float origin=RandRangeFloat(.9f,1.1f);if(!InitializeNativeFurnace41(p)||!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
 auto*d=GetNativePlantData(p);d->animationSpeed=origin;d->sourceFurnaceShootTimer1234_41=0;d->sourceFurnaceStartPending1234_41=true;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchMode=d->damageStage=d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;
 return true;
}
bool StartNativeSourceSuperFurnace1234_41(Plant*p){
 using namespace SuperFurnace1234Native41;if(!IsNativeSourceSuperFurnace1234_41(p)||!Host(p))return true;
 auto*d=GetNativePlantData(p);if(!d->sourceFurnaceStartPending1234_41)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 d->sourceFurnaceStartPending1234_41=false;NativeSourceSuperFurnace1234Moved41(p);return ResolveNativeAttributePlant41(key)!=nullptr;
}
bool UpdateNativeSourceSuperFurnace1234_41(Plant*p){
 if(UpdateNativeSourceUltimateFurnace5004_41(p))return true;
 using namespace SuperFurnace1234Native41;if(!IsNativeSourceSuperFurnace1234_41(p))return false;
 if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 // UpdateNativePlant already spent the common DamageOnly modifier delta.
 if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished||p->mOnBungeeState!=PlantOnBungeeState::NOT_ON_BUNGEE)return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,Attribute);p=ResolveNativeAttributePlant41(key);if(!p)return true;
 auto*d=GetNativePlantData(p);d->sourceFurnaceShootTimer1234_41-=.01f;
 if(d->sourceFurnaceShootTimer1234_41<0){d->sourceFurnaceShootTimer1234_41=15;d->sourceAttack41.timeline.shootQueued=true;}
 d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,SourceSuperFurnace1234Graph41::profile,.01f,false,Shoot);return true;
}
bool GetNativeSourceSuperFurnace1234Pose41(const Plant*p,SourceAttackTimelinePose41&out){
 if(IsNativeSourceUltimateFurnace5004_41(p))return GetNativeSourceUltimateFurnace5004Pose41(p,out);
 const auto*d=GetNativePlantData(p);if(!IsNativeSourceSuperFurnace1234_41(p)||!SourceSuperFurnace1234AttackValid41(d->sourceAttack41,d->batchShotCount)||!d->sourceAttack41.timeline.ready)return false;
 const auto&profile=SourceSuperFurnace1234Graph41::profile;const auto&t=d->sourceAttack41.timeline;FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));clock=rate>0?float((double(loops)*s.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
