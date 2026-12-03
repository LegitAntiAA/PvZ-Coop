// UltimateExplodeCannon:CobCannon:Plant. Its ordinary controller has no automatic
// PlantShootUpdate or UltimateCannon915's independent subshoot timer.
namespace UltimateExplodeCannon953Native41 {
bool Host(const Plant*p){return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mDead&&p->mIsOnBoard&&!p->mNetGhost&&!p->mApp->NetIsClient()&&NativeSourceDamage41WorldSupported(p->mBoard);}
bool Charge(const NativePlant41Key&key){if(auto*p=ResolveNativeAttributePlant41(key))GetNativePlantData(p)->sourceAttack41.timeline.shoot2Queued=true;return true;}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t){
 if(event==FusionSourceGraph313Event::PlantCannonShoop41){LawnNet::NetPlaySourceSound284(p->mApp,108,.5f,1.f);GetNativePlantData(p)->batchMode=2;return true;}
 if(event==FusionSourceGraph313Event::PlantCannonShootSound41){LawnNet::NetPlaySourceSound284(p->mApp,107,.5f,1.f);return true;}
 if(event!=FusionSourceGraph313Event::PlantAnimShoot41)return false;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"CobCannon_cob",x,y))return false;y-=.24f*float(GetNativeFusionPixelsY(p->mBoard));
 NativeProjectileData data;data.kind=166;data.specialType=14;
 if(!GetNativeSourceAttackDamage41(p,data.damage)||!PrepareNativeProjectileSource41(data,953,9)||!MarkNativeSourceCapturedAttack41(data,p))return false;
 // Awake assigns child0 as shoot. Own AnimShoot adds sourceY +.24 and
 // chooses the actual row from cannonTarget, not the shooting transform.
 return SpawnCannon(p->mBoard,p->mBoard->PixelToGridYKeepOnBoard(p->mTargetX,p->mTargetY),x,y,float(p->mTargetX),float(p->mTargetY),166,data.damage,0,0,&data)!=nullptr;
}
}
bool IsNativeSourceUltimateExplodeCannon953_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==953&&FusionUsesSource41Plant(953);}
bool InitializeNativeSourceUltimateExplodeCannon953_41(Plant*p){
 if(!IsNativeSourceUltimateExplodeCannon953_41(p)||!UltimateExplodeCannon953Native41::Host(p))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 if(!EnsureNativeProjectileVisuals(p->mBoard,166)||!EnsureNativeWorldRemainder269Assets(p->mBoard,NativeWorldRemainder269Family::CannonExplodeSplat41,0))return false;
 for(uint16_t sound:{uint16_t(0),uint16_t(1),uint16_t(2),uint16_t(41),uint16_t(107),uint16_t(108)})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
 const float origin=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;d=GetNativePlantData(p);d->animationSpeed=origin;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 SourceAttributeClock41 zero;zero.ready=true;if(!TryAssignSourceAttributeCountdown41(zero,.5f,d->sourceAttribute41))return false;
 d->sourceAttributeCount41=0;d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=0;d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->pendingProductionTicks=0;d->productionTicks=50;
 p->mState=STATE_COBCANNON_ARMING;p->mStateCountdown=50;p->mShootingCounter=p->mLaunchCounter=p->mDoSpecialCountdown=0;p->mTargetX=p->mTargetY=-1;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool NativeSourceUltimateExplodeCannon953AfterMix41(Plant*p,uint16_t old){
 // CheckMix44F2C0 result953 writes firstLoad=(old!=966) BEFORE Start.
 // Native fresh initialization already ran: reproduce only its resulting clock.
 if(!IsNativeSourceUltimateExplodeCannon953_41(p)||!UltimateExplodeCannon953Native41::Host(p))return false;if(old!=966)return true;
 auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,35.f,next))return false;
 d->sourceAttribute41=next;d->batchMode=0;d->sourceAttack41.timeline.shoot2Queued=false;d->productionTicks=p->mStateCountdown=3500;p->mState=STATE_COBCANNON_ARMING;return true;
}
bool CanAimNativeSourceUltimateExplodeCannon953_41(const Plant*p){const auto*d=GetNativePlantData(p);return IsNativeSourceUltimateExplodeCannon953_41(p)&&p->mIsOnBoard&&!p->mDead&&p->mPlantHealth>0&&d->batchMode==2&&CanApplyNativeFusionGameplay(p->mBoard);}
bool AimNativeSourceUltimateExplodeCannon953_41(Plant*p,int x,int y){
 if(!CanAimNativeSourceUltimateExplodeCannon953_41(p)||!UltimateExplodeCannon953Native41::Host(p)||!p->mBoard->IsValidGridCell(p->mBoard->PixelToGridX(x,y),p->mBoard->PixelToGridY(x,y)))return false;
 auto*d=GetNativePlantData(p);SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,35.f,next))return false;
 p->mTargetX=x;p->mTargetY=y;d->sourceAttack41.timeline.shootQueued=true;d->batchMode=0;d->sourceAttribute41=next;d->productionTicks=p->mStateCountdown=3500;p->mState=STATE_COBCANNON_ARMING;return true;
}
bool UpdateNativeSourceUltimateExplodeCannon953_41(Plant*p){
 if(!IsNativeSourceUltimateExplodeCannon953_41(p))return false;if(!UltimateExplodeCannon953Native41::Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,UltimateExplodeCannon953Native41::Charge);if(!(p=ResolveNativeAttributePlant41(key)))return true;
 auto*d=GetNativePlantData(p);d->productionTicks=p->mStateCountdown=d->sourceAttribute41.remaining>0?int(std::ceil(d->sourceAttribute41.remaining*100.f)):0;p->mState=d->batchMode==2?STATE_COBCANNON_READY:STATE_COBCANNON_ARMING;
 (void)AdvanceNativeSourcePlantGraph41(key,UltimateExplodeCannon953Graph41::profile,NativePlantDisabled363(p)?0.f:.01f,true,UltimateExplodeCannon953Native41::Event);if(!(p=ResolveNativeAttributePlant41(key)))return true;
 GetNativePlantData(p)->idleSeconds+=.01f;return true;
}
bool GetNativeSourceUltimateExplodeCannon953Pose41(const Plant*p,SourceAttackTimelinePose41&out){
 const auto*d=GetNativePlantData(p);if(!IsNativeSourceUltimateExplodeCannon953_41(p)||!d->sourceAttack41.timeline.ready||!SourceUltimateExplodeCannon953Attack41Valid(d->sourceAttack41,d->batchShotCount))return false;
 const auto&profile=UltimateExplodeCannon953Graph41::profile;const auto&t=d->sourceAttack41.timeline;FusionSourceGraph313Parameters input;
 if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&st=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=st.nativeTrack;const float rate=FusionSourceGraph313Rate(st,FusionSourceGraph313Multiplier(st,input));time=rate>0?float((double(loops)*st.duration+seconds)/rate):0.f;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}

// Real Bullet_cannon(type166), shared by its owner and the parent-free copied
// SDK. Physics captures the overlap set before any damage/fusion callback.
bool ApplyNativeSourceUltimateExplode166Impact41(Projectile*p){
 const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->kind!=166)return false;
 if(!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 const auto data=*d;auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 const uint32_t uid=b->mProjectiles.DataArrayGetID(p);const uint16_t net=p->mNetId;const int row=p->mRow,raw=data.damage,report=data.sourceFromType41;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(b));
 const bool copied=data.sourceMovingWay41==8;
 const float x=copied?b->GetCellCenterX(0,0)+4.8f*px:p->mCobTargetX;
 const float y=copied?b->GridToPixelY(0,0)+50+2.3f*py:p->mShadowY;
 const float splatX=p->mPosX+20,splatY=p->mPosY+p->mPosZ+20;
 const auto same=[&]{const auto*c=app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial?GetNativeContext(b):nullptr;return c&&c->epoch==epoch&&!c->adventureTeardown;};
 const auto retire=[&]{if(same()){auto*q=b->mProjectiles.DataArrayTryToGet(uid);if(q&&q->mNetId==net&&!q->mDead)q->Die();}};
 std::vector<NativePoisonRecipient41>victims;Zombie*z=nullptr;
 while(b->IterateZombies(z)){
  if(z->mDead)continue;
  std::array<MiasmaPoint41,8>polygon{};uint8_t count=0;bool enabled=false,hit=false;
  if(!QueryNativeSourceRawRootCollider41(z,polygon,count,enabled))return true;if(!enabled)continue;
  for(unsigned i=0;i<count;++i)polygon[i]={(polygon[i].x-x)/px,(polygon[i].y-y)/py};
  if(!TryMiasmaCirclePolygon41(0,0,2,{polygon.data(),count},hit))return true;if(!hit)continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return true;
  if(!z->mMindControlled&&std::abs(z->mRow-row)<=1&&(!CanSetNativeSourceJalaed41(z)||!CanApplyNativeSourceCharred315(z,raw,nullptr,report)))return true;victims.push_back(ref);
 }
 std::vector<NativePlant41Key>order,plants;if(!CaptureNativeSourcePlantListOrder41(b,order))return true;
 for(auto key:order){auto*q=ResolveNativeAttributePlant41(key);if(!q||!NativeSourcePlantColliderEnabled(q))continue;uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(q,tags))return true;if(tags&((1u<<4)|(1u<<14)))continue;
  std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(q,boxes))return true;bool hit=false;
  for(const auto&box:boxes){if(!box.enabled||!box.nodeActive)continue;std::array<MiasmaPoint41,4>poly{};for(unsigned i=0;i<4;++i)poly[i]={(box.corners[i][0]-x)/px,(box.corners[i][1]-y)/py};bool touches=false;
   if(!TryMiasmaCirclePolygon41(0,0,2,poly,touches))return true;if(touches){hit=true;break;}}
  if(!hit)continue;const uint16_t material=FindSourceSetPlantRecipe41(key.kind,2)?2:FindSourceSetPlantRecipe41(key.kind,16)?16:0;
  if(material&&ProbeNativeSourceSetPlant41(b,q->mPlantCol,q->mRow,material)==NativeSourceExistingPlacement41Result::Unavailable)return true;
  plants.push_back(key);
 }
 struct GridRef{uint32_t uid;bool frozen;};std::vector<GridRef>grids;GridItem*g=nullptr;
 while(b->IterateGridItems(g)){
  if(g->mDead||std::abs(g->mGridY-row)>1)continue;bool hit=false;
  if(g->mGridItemType==GRIDITEM_FUSION_FREEZED){if(!NativeSourceFrozenPlant41CircleHit(g,x,y,2,hit))return true;}
  else if(g->mGridItemType==GRIDITEM_LADDER){const float cx=b->GetCellCenterX(g->mGridX,g->mGridY)+.3f*px,cy=b->GridToPixelY(g->mGridX,g->mGridY)+50-.6f*py;
   const float dx=(std::max)(0.f,std::abs((cx-x)/px)-.343f),dy=(std::max)(0.f,std::abs((cy-y)/py)-.7315f);hit=dx*dx+dy*dy<=4;}
  if(hit)grids.push_back({b->mGridItems.DataArrayGetID(g),g->mGridItemType==GRIDITEM_FUSION_FREEZED});
 }
 b->ShakeBoard(3,-4);LawnNet::NetPlaySourceSound284(app,41,.5f,1.f);
 for(auto ref:grids){if(!same())return true;g=b->mGridItems.DataArrayTryToGet(ref.uid);if(g&&!g->mDead){if(ref.frozen)DamageNativeFrozenPlant41(g,raw,false);else g->GridItemDie();}}
 if(!same())return true;(void)SpawnNativeSourceEffect269(b,59,x,y,Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,row,0),true);
 int hits=0;
 for(auto ref:victims){if(!same())return true;auto*z=ResolveNativePoisonRecipient41(ref);if(!z||z->mMindControlled||std::abs(z->mRow-row)>1)continue;
  (void)SetNativeSourceJalaedAllocated41(ref);if(!same())return true;z=ResolveNativePoisonRecipient41(ref);if(z)(void)ApplyNativeSourceCharred315(z,raw,report);++hits;
 }
 const int count=(std::max)(6,hits);
 for(int i=0;i<count;++i){if(!same())return true;(void)CreateNativeSourceCannonExplodeSplat41(b,row,splatX,splatY,raw/2,report);
 }
 for(auto key:plants){if(!same())return true;auto*q=ResolveNativeAttributePlant41(key);if(!q)continue;uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(q,tags)){retire();return true;}if(tags&((1u<<4)|(1u<<14)))continue;
  const uint16_t material=FindSourceSetPlantRecipe41(key.kind,2)?2:FindSourceSetPlantRecipe41(key.kind,16)?16:0;if(!material)continue;
  Plant*born=nullptr;if(TryCreateNativeSourceSetPlant41(b,q->mPlantCol,q->mRow,material,born)==NativeSourceExistingPlacement41Result::Unavailable){retire();return true;}
 }
 retire();return true;
}
