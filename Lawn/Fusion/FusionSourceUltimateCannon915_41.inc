// Genuine UltimateCannon:CobCannon:Plant. Main and additive cursors are canonical.
namespace UltimateCannon915Native41 {
bool Host(const Plant*p){return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mDead&&p->mIsOnBoard&&!p->mNetGhost&&!p->mApp->NetIsClient()&&NativeSourceDamage41WorldSupported(p->mBoard);}
bool Charge(const NativePlant41Key&key){if(auto*p=ResolveNativeAttributePlant41(key))GetNativePlantData(p)->sourceAttack41.timeline.shoot2Queued=true;return true;}
bool Search(Plant*p,bool&answer){
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 const float vision=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
 answer=false;Zombie*z=nullptr;while(p->mBoard->IterateZombies(z)){
  const auto*d=GetNativeSourceZombieData(z);if(!d||z->mDead)continue;const int status=GetNativeFusionZombieStatus(z);
  if((d->kind==44||d->kind==46)&&status!=21){answer=true;return true;}
  if(z->mRow!=p->mRow||!Source1425SearchTarget41(status,z->mMindControlled))continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"",zx,zy))return false;if(zx>x&&zx<vision){answer=true;return true;}
 }return true;
}
bool EmitKernel(Plant*p){
 LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 int attack=0;if(!GetNativeSourceAttackDamage41(p,attack))return false;
 NativeProjectileData data;data.kind=85;data.damage=int(float(attack)*.2f);
 if(!PrepareNativeProjectileSource41(data,-1,0)||!MarkNativeSourceCapturedAttack41(data,p)||!EnsureNativeProjectileVisuals(p->mBoard,85))return false;
 auto*b=p->mBoard;if(b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return true;
 auto*q=b->AddProjectile(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,p->mRow,0),p->mRow,PROJECTILE_KERNEL);if(!q)return true;
 q->mMotionType=MOTION_STRAIGHT;if(!AttachNativeProjectile(b,q,data)){q->Die();return false;}
 q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mShadowY=y;q->mVelX=float(data.sourceNormalSpeed41*.01*kFusionLobberPixelsX);q->mVelY=q->mVelZ=q->mAccZ=0;q->mRotation=q->mRotationSpeed=0;return true;
}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t){
 if(event==FusionSourceGraph313Event::PlantCannonShoop41){LawnNet::NetPlaySourceSound284(p->mApp,108,.5f,1.f);GetNativePlantData(p)->batchMode=2;return true;}
 if(event==FusionSourceGraph313Event::PlantCannonShootSound41){LawnNet::NetPlaySourceSound284(p->mApp,107,.5f,1.f);return true;}
 if(event==FusionSourceGraph313Event::PlantCannonAnimSubShoot41)return EmitKernel(p);
 if(event!=FusionSourceGraph313Event::PlantAnimShoot41)return false;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"CobCannon_cob",x,y))return false;y-=.24f*float(GetNativeFusionPixelsY(p->mBoard));
 NativeProjectileData data;data.kind=84;data.specialType=14;
 if(!GetNativeSourceAttackDamage41(p,data.damage)||!PrepareNativeProjectileSource41(data,915,9)||!MarkNativeSourceCapturedAttack41(data,p))return false;
 return SpawnCannon(p->mBoard,p->mBoard->PixelToGridYKeepOnBoard(p->mTargetX,p->mTargetY),x,y,float(p->mTargetX),float(p->mTargetY),84,data.damage,0,0,&data)!=nullptr;
}
}
bool IsNativeSourceUltimateCannon915_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==915&&FusionUsesSource41Plant(915);}
bool ReadNativeSourceCannon915Side41(const Plant*p,SourceAttackTimeline41&t,uint32_t&events){const auto*d=GetNativePlantData(p);if(!d)return false;t=d->sourceCannon915Layer41.timeline;events=d->sourceCannon915Layer41.events;t.shootQueued=d->batchBagCount!=0;return true;}
bool WriteNativeSourceCannon915Side41(Plant*p,const SourceAttackTimeline41&t,uint32_t events){auto*d=GetNativePlantData(p);if(!d)return false;d->sourceCannon915Layer41={t,events};d->sourceCannon915Layer41.timeline.shootQueued=false;d->batchBagCount=t.shootQueued?1:0;return true;}
bool InitializeNativeSourceUltimateCannon915_41(Plant*p){
 if(!IsNativeSourceUltimateCannon915_41(p)||!UltimateCannon915Native41::Host(p))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 for(uint16_t kind:{84,85})if(!EnsureNativeProjectileVisuals(p->mBoard,kind))return false;
 for(uint16_t sound:{0,1,2,3,4,12,13,14,15,41,107,108})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
 const float speed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const float initial=35.f*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::PlainPlant,initial))return false;d=GetNativePlantData(p);d->animationSpeed=speed;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->sourceCannon915Layer41={};d->sourceCannon915Layer41.timeline.ready=true;d->sourceCannon915Layer41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 SourceAttributeClock41 zero;zero.ready=true;if(!TryAssignSourceAttributeCountdown41(zero,1.f,d->sourceAttribute41))return false;
 d->sourceAttributeCount41=0;d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=0;d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->pendingProductionTicks=0;d->productionTicks=100;
 p->mState=STATE_COBCANNON_ARMING;p->mStateCountdown=100;p->mShootingCounter=p->mLaunchCounter=p->mDoSpecialCountdown=0;p->mTargetX=p->mTargetY=-1;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool NativeSourceUltimateCannon915AfterMix41(Plant*p,uint16_t old){
 if(!IsNativeSourceUltimateCannon915_41(p)||!UltimateCannon915Native41::Host(p))return false;if(old!=964)return true;auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,35.f,next))return false;d->sourceAttribute41=next;d->batchMode=0;d->sourceAttack41.timeline.shoot2Queued=false;d->productionTicks=p->mStateCountdown=3500;p->mState=STATE_COBCANNON_ARMING;return true;
}
bool CanAimNativeSourceUltimateCannon915_41(const Plant*p){const auto*d=GetNativePlantData(p);return IsNativeSourceUltimateCannon915_41(p)&&p->mIsOnBoard&&!p->mDead&&p->mPlantHealth>0&&d->batchMode==2&&CanApplyNativeFusionGameplay(p->mBoard);}
bool AimNativeSourceUltimateCannon915_41(Plant*p,int x,int y){
 if(!CanAimNativeSourceUltimateCannon915_41(p)||!UltimateCannon915Native41::Host(p)||!p->mBoard->IsValidGridCell(p->mBoard->PixelToGridX(x,y),p->mBoard->PixelToGridY(x,y)))return false;
 auto*d=GetNativePlantData(p);SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,35.f,next))return false;
 p->mTargetX=x;p->mTargetY=y;d->sourceAttack41.timeline.shootQueued=true;d->batchMode=0;d->sourceAttribute41=next;d->productionTicks=p->mStateCountdown=3500;p->mState=STATE_COBCANNON_ARMING;return true;
}
bool UpdateNativeSourceUltimateCannon915_41(Plant*p){
 if(!IsNativeSourceUltimateCannon915_41(p))return false;if(!UltimateCannon915Native41::Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,UltimateCannon915Native41::Charge);if(!(p=ResolveNativeAttributePlant41(key)))return true;
 // UltimateCannon.Update invokes Plant.UpdateAttackCountDown even when Active=false.
 if(!StepNativeSourceAttack41(p,.01f,1.f,true))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.countdown<=0){d->sourceAttack41.countdown=1.5f*RandRangeFloat(.95f,1.05f);bool target=false;if(!UltimateCannon915Native41::Search(p,target))return true;if(target)d->batchBagCount=1;}
 d->productionTicks=p->mStateCountdown=d->sourceAttribute41.remaining>0?int(std::ceil(d->sourceAttribute41.remaining*100.f)):0;p->mState=d->batchMode==2?STATE_COBCANNON_READY:STATE_COBCANNON_ARMING;
 const float dt=NativePlantDisabled363(p)?0.f:.01f;
 (void)AdvanceNativeSourcePlantGraph41(key,UltimateCannon915Graph41::profile,dt,true,UltimateCannon915Native41::Event);if(!(p=ResolveNativeAttributePlant41(key)))return true;
 // Distinct source parameters: consuming subshoot must never clear pending shoot/charge.
 (void)AdvanceNativeSourcePlantGraph41(key,UltimateCannon915Graph41::sideProfile,dt,false,UltimateCannon915Native41::Event);if(!(p=ResolveNativeAttributePlant41(key)))return true;
 GetNativePlantData(p)->idleSeconds+=.01f;return true;
}
bool GetNativeSourceUltimateCannon915Pose41(const Plant*p,SourceAttackTimelinePose41&out,bool side){
 const auto*d=GetNativePlantData(p);if(!IsNativeSourceUltimateCannon915_41(p)||!d->sourceAttack41.timeline.ready||!SourceUltimateCannon915Attack41Valid(d->sourceAttack41,d->batchShotCount)||!SourceUltimateCannon915Layer41Valid(915,true,d->sourceCannon915Layer41))return false;
 const auto&profile=side?UltimateCannon915Graph41::sideProfile:UltimateCannon915Graph41::profile;const auto&t=side?d->sourceCannon915Layer41.timeline:d->sourceAttack41.timeline;
 FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&st=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=st.nativeTrack;const float rate=FusionSourceGraph313Rate(st,FusionSourceGraph313Multiplier(st,input));time=name&&rate>0?float((double(loops)*st.duration+seconds)/rate):0.f;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}

// Bullet_cannon84: local Charred, then SetDoom(effect2), then source10/11 fusion.
bool ApplyNativeSourceUltimateCannon84Impact41(Projectile*p){
 const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->kind!=84)return false;
 if(!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 const auto data=*d;auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 const auto uid=b->mProjectiles.DataArrayGetID(p);const auto net=p->mNetId;const int row=p->mRow;float x=0,y=0;if(!GetNativeSourceCannonPosWorld41(p,x,y))return true;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(b));
 const auto same=[&]{return app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch;};
 const auto retire=[&]{if(same()){auto*current=b->mProjectiles.DataArrayTryToGet(uid);if(current&&!current->mDead&&current->mNetId==net)current->Die();}};
 // Check currently selected real recipes before the first irreversible callback.
 std::vector<NativePlant41Key>preview;if(!CaptureNativeSourcePlantListOrder41(b,preview))return true;
 for(auto key:preview){auto*q=ResolveNativeAttributePlant41(key);if(!q)continue;uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(q,tags))return true;if(tags&((1u<<4)|(1u<<14)))continue;
  const uint16_t material=FindSourceSetPlantRecipe41(key.kind,10)?10:FindSourceSetPlantRecipe41(key.kind,11)?11:0;
  if(material&&ProbeNativeSourceSetPlant41(b,q->mPlantCol,q->mRow,material)==NativeSourceExistingPlacement41Result::Unavailable)return true;
 }

 std::vector<NativePoisonRecipient41>victims;Zombie*z=nullptr;
 while(b->IterateZombies(z)){
  if(z->mDead||z->mMindControlled||std::abs(z->mRow-row)>1)continue;
  std::array<MiasmaPoint41,8>polygon{};uint8_t count=0;bool enabled=false,hit=false;
  if(!QueryNativeSourceRawRootCollider41(z,polygon,count,enabled))return true;if(!enabled)continue;
  for(unsigned i=0;i<count;++i)polygon[i]={(polygon[i].x-x)/px,(polygon[i].y-y)/py};
  if(!TryMiasmaCirclePolygon41(0,0,2,{polygon.data(),count},hit))return true;if(!hit)continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref)||!CanApplyNativeSourceCharred315(z,data.damage,nullptr,data.sourceFromType41))return true;victims.push_back(ref);
 }
 struct GridRef{uint32_t uid;bool frozen;};std::vector<GridRef>grids;GridItem*g=nullptr;
 while(b->IterateGridItems(g)){
  if(g->mDead||std::abs(g->mGridY-row)>1)continue;bool hit=false;
  if(g->mGridItemType==GRIDITEM_FUSION_FREEZED){const double dx=(g->mPosX-x)/px+.0006259203,dy=(g->mPosY-y)/py-.51460497;const double ex=(std::max)(0.,std::abs(dx)-1.0536288*.5),ey=(std::max)(0.,std::abs(dy)-1.2320547*.5);hit=ex*ex+ey*ey<=4;}
  else if(g->mGridItemType==GRIDITEM_LADDER){const double gx=b->GetCellCenterX(g->mGridX,g->mGridY)+.3*px,gy=b->GridToPixelY(g->mGridX,g->mGridY)+50-.6*py;hit=FusionCannon268AreaTouches(x,y,gx-.343*px,gy-.7315*py,.686*px,1.463*py,py);}
  if(hit)grids.push_back({b->mGridItems.DataArrayGetID(g),g->mGridItemType==GRIDITEM_FUSION_FREEZED});
 }
 // Source Physics-overlap callbacks on frozen plants/ladders precede case84.
 b->ShakeBoard(3,-4);LawnNet::NetPlaySourceSound284(app,41,.5f,1.f);
 for(auto ref:grids){if(!same())return true;g=b->mGridItems.DataArrayTryToGet(ref.uid);if(g&&!g->mDead){if(ref.frozen)DamageNativeFrozenPlant41(g,data.damage,false);else g->GridItemDie();}}
 if(!same())return true;(void)SpawnNativeSourceEffect269(b,59,x,y,Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,row,0),true);
 for(auto ref:victims){if(!same())return true;z=ResolveNativePoisonRecipient41(ref);if(z&&!z->mDead)(void)ApplyNativeSourceCharred315(z,data.damage,data.sourceFromType41);}
 if(!same())return true;if(!ApplyNativeSourceIceDoomNoPit41(b,x,y,row,data.damage,data.sourceFromType41,2)){retire();return true;}if(!same())return true;
 std::vector<NativePlant41Key>plants;if(!CaptureNativeSourcePlantListOrder41(b,plants)){retire();return true;}
 for(auto key:plants){if(!same())return true;auto*q=ResolveNativeAttributePlant41(key);if(!q)continue;uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(q,tags)){retire();return true;}
  if(tags&((1u<<4)|(1u<<14)))continue;
  const uint16_t material=FindSourceSetPlantRecipe41(key.kind,10)?10:FindSourceSetPlantRecipe41(key.kind,11)?11:0;if(!material)continue;
  Plant*born=nullptr;const auto result=TryCreateNativeSourceSetPlant41(b,q->mPlantCol,q->mRow,material,born);
  if(result==NativeSourceExistingPlacement41Result::Unavailable){retire();return true;}
 }
 if(same()){p=b->mProjectiles.DataArrayTryToGet(uid);if(p&&!p->mDead&&p->mNetId==net)p->Die();}return true;
}
