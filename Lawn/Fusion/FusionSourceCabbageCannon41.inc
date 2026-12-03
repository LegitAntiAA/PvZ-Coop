// CabbageCannon1342:Thrower and UltimateCabbageCannon966:CabbageCannon.
// Real ordinary Shoot1, independent of the legacy CobCannon manual controller.
namespace {
struct CabbageCannonTarget41 {NativePoisonRecipient41 ref;float x=0,randomKey=0;};
bool CabbageCannonBindings41(Plant*p){
 if(!IsNativeSourceCabbageCannon41(p)||!Host(p)||p->mDead||!Winter957World(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 float x=0,y=0;return PrepareNativeGeneratedLobber41(p->mBoard,GetNativePlantData(p)->kind==966?188:52)&&
   GetNativeSourcePlantNodePoint(p,"Cabbagepult_cabbage _2",x,y)&&LawnNet::NetSourceSound284Ready(p->mApp,145);
}
bool CabbageCannonEligible41(Plant*p,Zombie*z,float px,float vision,bool detection){
 const auto*d=GetNativeSourceZombieData(z);if(!z||!d||z->mDead||z->mMindControlled||d->beforeDying||std::abs(z->mRow-p->mRow)>1||!FusionSource41ThrowerStatusAllowed(GetNativeFusionZombieStatus(z)))return false;
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y)||x<=px||(detection&&x>=vision))return false;
 std::array<MiasmaPoint41,8>polygon{};uint8_t count=0;bool enabled=false;
 return QueryNativeSourceRawRootCollider41(z,polygon,count,enabled)&&enabled;
}
bool CabbageCannonDetect41(Plant*p){
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 const float vision=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 // Inherited CabbageCannon.DetactiveEnermy is used by BOTH actors. The966 own
 // ThrowerSearchZombie status7 exclusion is not added to this different method.
 for(uint32_t uid:order)if(CabbageCannonEligible41(p,p->mBoard->mZombies.DataArrayTryToGet(uid),x,vision,true))return true;return false;
}
bool CabbageCannonShoot1_41(Plant*p){
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*b=p->mBoard;
 float px=0,py=0,mx=0,my=0,sx=0,sy=0;
 if(!GetNativeSourcePlantNodePoint(p,"",px,py)||!GetNativeSourcePlantNodePoint(p,"Cabbagepult_cabbage _2",mx,my)||!p->GetShadowCenter(sx,sy))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(b,order))return false;std::vector<CabbageCannonTarget41>targets;
 for(uint32_t uid:order){auto*z=b->mZombies.DataArrayTryToGet(uid);if(!CabbageCannonEligible41(p,z,px,0,false))continue;
  CabbageCannonTarget41 t;if(!CaptureNativePoisonRecipient41(z,t.ref)||!GetNativeSourceZombie269NodePoint(z,"",t.x,py))return false;targets.push_back(t);}
 const auto*d=GetNativePlantData(p);const uint16_t kind=d->kind==966?188:52;
 if(d->kind==966){
  // Source nested593100 returns Random.Range(0,1), not target.x. LINQ OrderBy
  // evaluates one key for every captured target, even when Take later discards it.
  const int count=GeneratedLobber41Signed(uint32_t(d->sourceAttributeCount41)+10U);
  if(count<=0)targets.clear();else{ // Take(count<=0) never enumerates lazy OrderBy.
   for(auto&t:targets)t.randomKey=RandRangeFloat(0,1);
   std::stable_sort(targets.begin(),targets.end(),[](const auto&a,const auto&b){return a.randomKey<b.randomKey;});
   if(size_t(count)<targets.size())targets.resize(size_t(count));
  }
 }
 NativePlant41Key relay;bool found=false;if(!Thrower8Relay41(p,p->mRow,mx,relay,found))return false;
 NativePlant41Facts relayFacts;if(found&&(!TryReadNativePlant41(relay,relayFacts)||!relayFacts.rootBoardPointAvailable))return false;
 for(const auto&t:targets){
  p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*z=ResolveNativePoisonRecipient41(t.ref);if(!z)continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"",zx,zy))return false;
  const bool redirected=found&&relayFacts.rootBoardX<zx;const int row=redirected?p->mRow:z->mRow;
  const float x=mx+RandRangeFloat(-.3f,.3f)*float(kFusionBasePixelsX),y=my-RandRangeFloat(-.3f,.3f)*float(GetNativeFusionPixelsY(b));
  FusionLobberPoint target{},velocity{};FusionLobberRect rect{};const FusionLobberRect*box=nullptr;
  if(redirected){Plant*recipient=ResolveNativeAttributePlant41(relay);if(!recipient)continue;NativePlant41Facts f;if(!TryReadNativePlant41(relay,f)||!f.rootBoardPointAvailable)return false;target={f.rootBoardX,f.rootBoardY-.75*GetNativeFusionPixelsY(b)};}
  else{float tx=0,ty=0,vx=0,vy=0;if(!Winter957TargetPoint(z,tx,ty)||!QueryNativeSourceZombieKinematics41(z,vx,vy))return false;target={tx,ty};velocity={vx,vy};FusionAnimationBoxCollider303 collider;
   if(GetNativeSourceZombieBox313(z,collider)){rect={collider.aabb[0],collider.aabb[1],collider.aabb[2]-collider.aabb[0],collider.aabb[3]-collider.aabb[1]};box=&rect;}}
  FusionLobberLaunch launch;if(!TryMakeFusionLobberVelocityLaunch({x,y},target,velocity,1.5f,box,launch,GetNativeFusionPixelsY(b)))return false;
  int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;const float baseline=sy+float(b->GridToPixelY(p->mPlantCol,row)-b->GridToPixelY(p->mPlantCol,p->mRow));
  auto*q=EmitLobberChild(b,row,baseline,launch,kind,raw,false,0,true,key.kind,p);if(!q)continue;
  if(redirected)GetNativeContext(b)->lobberPlantTargets[b->mProjectiles.DataArrayGetID(q)]=relay.fullUid;
 }
 p=ResolveNativeAttributePlant41(key);if(p)LawnNet::NetPlaySourceSound284(p->mApp,145,.5f,RandRangeFloat(.9f,1.2f));return true;
}
bool CabbageCannonEvent41(Plant*p,FusionSourceGraph313Event e,int32_t){if(e!=FusionSourceGraph313Event::PlantAnimShoot41)return false;Projectile*q=nullptr;return InvokeNativeSourceCabbageCannon41(p,true,q);}
}
bool IsNativeSourceCabbageCannon41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&SourceCabbageCannon41Kind(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool CanInvokeNativeSourceCabbageCannon41(const Plant*p){return IsNativeSourceCabbageCannon41(p)&&GetNativePlantData(p)->sourceAttack41.timeline.ready&&CabbageCannonBindings41(const_cast<Plant*>(p));}
bool InvokeNativeSourceCabbageCannon41(Plant*p,bool anim,Projectile*&returned){
 returned=nullptr;if(!CanInvokeNativeSourceCabbageCannon41(p))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 if(anim&&!DispatchNativeSourcePlantOnShoot41(p,true))return false;p=ResolveNativeAttributePlant41(key);return !p||CabbageCannonShoot1_41(p);
}
Zombie* SearchNativeSourceCabbageCannon41(Plant*p){
 if(!IsNativeSourceCabbageCannon41(p)||!Host(p)||p->mDead)return nullptr;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return nullptr;
 const float vision=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 for(uint32_t uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(CabbageCannonEligible41(p,z,x,vision,true)&&
   (GetNativePlantData(p)->kind!=966||GetNativeFusionZombieStatus(z)!=7))return z;}
 return nullptr;
}
bool InitializeNativeSourceCabbageCannon41(Plant*p){
 if(!CabbageCannonBindings41(p))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 const float origin=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const float initial=.75f*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,initial))return false;d=GetNativePlantData(p);d->animationSpeed=origin;d->sourceAttributeCount41=0;
 d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=d->damageStage=0;d->idleSeconds=0;d->shootSeconds=-1;
 auto&t=d->sourceAttack41.timeline;t={};t.ready=true;t.phase=SourceAttackPhase41::ShooterEmpty;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mTargetZombieID=ZombieID::ZOMBIEID_NULL;p->mState=STATE_READY;p->SetSleeping(false);p->mWakeUpCounter=0;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceCabbageCannon41(Plant*p){
 if(!IsNativeSourceCabbageCannon41(p))return false;if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 auto*d=GetNativePlantData(p);if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter||!d->sourceAttack41.timeline.ready)return true;
 if(!StepNativeSourceAttack41(p,.01f,1,false))return true;
 const bool active=p->mIsOnBoard&&!p->mIsAsleep&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE&&!NativePlantDisabled363(p);if(!active)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!(p->mBoard->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;
  if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!InvokeNativeSourceCabbageCannon41(p,true,q))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);}
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceAttack41;s.countdown-=.01f*(1.f+s.speedAdder);
 if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);if(CabbageCannonDetect41(p))s.timeline.shootQueued=true;}
 d->idleSeconds=std::fmod(d->idleSeconds+.01f*d->animationSpeed,2.f);
 (void)AdvanceNativeSourcePlantGraph41(key,SourceCabbageCannonGraph41::Profile(key.kind),.01f,false,CabbageCannonEvent41);return true;
}
bool RestoreNativeSourceCabbageCannonClock41(Plant*p){if(!IsNativeSourceCabbageCannon41(p)||!Host(p)||p->mDead||!p->mIsOnBoard)return false;auto&s=GetNativePlantData(p)->sourceAttack41;s.countdown=s.interval;return true;}
bool GetNativeSourceCabbageCannonPose41(const Plant*p,SourceAttackTimelinePose41&out){
 if(!IsNativeSourceCabbageCannon41(p))return false;const auto*d=GetNativePlantData(p);const auto&profile=SourceCabbageCannonGraph41::Profile(d->kind);const auto&t=d->sourceAttack41.timeline;
 if(!t.ready||!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,false))return false;FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&time){const auto&st=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=st.nativeTrack;const float rate=FusionSourceGraph313Rate(st,FusionSourceGraph313Multiplier(st,input));time=rate>0?float((double(loops)*st.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
