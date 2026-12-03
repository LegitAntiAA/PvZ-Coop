// Exact CabbageFume5BE720 + base Bullet.OnThrowHitAEAE70.
namespace LawnFusion {
namespace {
struct Cabbage1369ScopeKey41 {Board*b;uint64_t serial;uint32_t uid;};
thread_local std::vector<Cabbage1369ScopeKey41> cabbage1369Scopes41;
bool Cabbage1369World41(Board*b,LawnApp*app,uint64_t serial,uint32_t epoch){const auto*c=app&&app->mBoard==b?GetNativeContext(b):nullptr;return c&&!c->adventureTeardown&&c->epoch==epoch&&GetNativeContextLifetimeSerial41(b)==serial;}
Plant*Cabbage1369Reference41(Board*b,FusionWorld269Reference ref){auto*c=GetNativeContext(b);if(!c||!ref.id)return nullptr;for(const auto&[uid,d]:c->plants)if(d.instanceToken==ref.token){auto*p=b->mPlants.DataArrayTryToGet(uid);if(p&&p->mNetId==ref.id)return p;}return nullptr;}
bool Cabbage1369AnimShoot41(Plant*p,FusionSourceGraph313Event event,int32_t){
 auto*d=GetNativePlantData(p);if(!d||d->kind!=1369)return false;
 if(event==FusionSourceGraph313Event::PlantDefaultStatus41){d->batchMode=0;return true;}
 if(event!=FusionSourceGraph313Event::PlantAnimShoot41)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"FumeShroom_head/Shoot",x,y))return false;
 struct Ref{uint32_t uid;uint16_t net;};std::vector<Ref> targets;
 for(const auto&[uid,shot]:GetNativeContext(key.board)->projectiles){
  if(shot.kind==187&&shot.sourceRevision41&&shot.sourceMovingWay41==8&&shot.sourceBulletStatus41==0)continue;
  if(shot.sourceTargetPlant41.id!=p->mNetId||shot.sourceTargetPlant41.token!=key.instanceToken)continue;
  auto*q=key.board->mProjectiles.DataArrayTryToGet(uid);if(!q||q->mDead)continue;
  FusionAnimationBoxCollider303 box;if(!GetNativeSourceProjectileBox41(q,box))return false;if(!box.enabled||!box.nodeActive)continue;
  std::array<MiasmaPoint41,4> poly;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.board));
  for(unsigned i=0;i<4;++i)poly[i]={(q->mPosX+20+box.corners[i][0]*px-x)/px,(q->mPosY+q->mPosZ+20-box.corners[i][1]*py-y)/py};
  bool hit=false;if(!TryMiasmaCirclePolygon41(0,0,.5,poly,hit))return false;if(hit)targets.push_back({uid,q->mNetId});
 }
 for(auto ref:targets){if(!Cabbage1369World41(key.board,key.app,key.lifetimeSerial,key.epoch))return true;auto*q=key.board->mProjectiles.DataArrayTryToGet(ref.uid);auto*s=GetNativeProjectileData(q);
  if(!q||q->mDead||q->mNetId!=ref.net||!s||s->sourceTargetPlant41.id!=p->mNetId||s->sourceTargetPlant41.token!=key.instanceToken)continue;
  s->sourceTargetPlant41={};q->mNumPierced=0;q->mVelX=-q->mVelX;if(IsNativeLobberProjectile(q))q->mVelZ=-q->mVelZ;else q->mVelY=-q->mVelY;
  s->sourceFromType41=1369;GetNativeContext(key.board)->lobberPlantTargets.erase(ref.uid);
 }
 return true;
}
}
NativeSourceThrowHit1369Scope41::NativeSourceThrowHit1369Scope41(Projectile*p,Zombie*z){
 const auto*d=GetNativeProjectileData(p);if(!p||!z||!d||!FusionUsesSource41Plant(1369)||!d->sourceRevision41||d->sourceMovingWay41!=8||d->isZombieBullet||p->mDead||p->mNetGhost||p->mApp->NetIsClient())return;
 b=p->mBoard;app=p->mApp;serial=GetNativeContextLifetimeSerial41(b);const auto*c=GetNativeContext(b);if(!c||c->adventureTeardown)return;epoch=c->epoch;uid=b->mProjectiles.DataArrayGetID(p);net=p->mNetId;kind=d->kind;raw=d->damage;row=p->mRow;
 for(auto active:cabbage1369Scopes41)if(active.b==b&&active.serial==serial&&active.uid==uid)return;
 maxHits=d->sourcePierceMaxHits41>0?d->sourcePierceMaxHits41:1;if(const auto i=c->lobberPierceLimits.find(uid);i!=c->lobberPierceLimits.end())maxHits=i->second;
 cabbage1369Scopes41.push_back({b,serial,uid});outer=true;
}
NativeSourceThrowHit1369Scope41::~NativeSourceThrowHit1369Scope41(){
 if(!outer)return;std::erase_if(cabbage1369Scopes41,[&](auto k){return k.b==b&&k.serial==serial&&k.uid==uid;});
 if(!Cabbage1369World41(b,app,serial,epoch))return;auto*p=b->mProjectiles.DataArrayTryToGet(uid);if(!p||p->mNetId!=net||!p->mDead)return;
 const auto*liveData=GetNativeProjectileData(p);if(!liveData||!liveData->sourceRevision41||liveData->sourceMovingWay41!=8||liveData->isZombieBullet)return;raw=liveData->damage;kind=liveData->kind;row=p->mRow;if(liveData->sourcePierceMaxHits41>0)maxHits=liveData->sourcePierceMaxHits41;
 const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;
 std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(b,plants))return;
 Plant*receiver=nullptr;NativePlant41Key owner;
 for(const auto&key:plants){if(key.kind!=1369||!FusionUsesSource41Plant(1369))continue;auto*q=ResolveNativeAttributePlant41(key);const auto*d=GetNativePlantData(q);if(q&&q->mRow==row&&d&&d->batchMode==0&&(!receiver||q->mPlantCol<receiver->mPlantCol)){receiver=q;owner=key;}}
 if(!receiver||receiver->mPlantCol>=b->PixelToGridXKeepOnBoard(int(x),int(y)))return;
 const auto receiverNet=receiver->mNetId;
 // Shared SDK dispatches the same actual class, including its true InitData.
 auto*child=CreateNativeSourceSetBulletChild41(b,row,x,y,kind,raw);if(!child||!Cabbage1369World41(b,app,serial,epoch))return;
 const auto childUid=b->mProjectiles.DataArrayGetID(child);const auto childNet=child->mNetId;
 auto*d=GetNativeProjectileData(child);if(!d)return;child->mNumPierced=maxHits;d->sourceTargetPlant41={receiverNet,owner.instanceToken};
 receiver=ResolveNativeAttributePlant41(owner);if(!receiver)return;auto*rd=GetNativePlantData(receiver);rd->sourceAttack41.timeline.shootQueued=true;rd->batchMode=25;
 float tx=0,ty=0;if(!GetNativeSourcePlantNodePoint(receiver,"FumeShroom_head/Shoot",tx,ty)||!Cabbage1369World41(b,app,serial,epoch))return;
 FusionLobberLaunch launch;if(!TryMakeFusionLobberVelocityLaunch({x,y},{tx,ty},{},.5f,nullptr,launch,GetNativeFusionPixelsY(b)))return;
 child=b->mProjectiles.DataArrayTryToGet(childUid);if(!child||child->mDead||child->mNetId!=childNet)return;
 child->mVelX=float(launch.velocityX);child->mAccZ=float(launch.accelerationY);
 if(IsNativeLobberProjectile(child))child->mVelZ=float(launch.velocityY);else child->mVelY=float(launch.velocityY);
}
bool NativeSourceCabbageFume1369HitBlocked41(const Projectile*p,const Zombie*z){const auto*d=GetNativeProjectileData(p);return z&&d&&d->sourceRevision41&&d->sourceMovingWay41==8&&p->mNumPierced>0&&(d->sourceTargetPlant41.id||d->sourceFromType41==1369);}
void CaptureNativeSourceCabbageFume1369Target41(Board*b,NativeProjectileData&data){auto*p=Cabbage1369Reference41(b,data.sourceTargetPlant41);if(!p||p->mDead||!p->mIsOnBoard||!NativeSourcePlantListed41(p))data.sourceTargetPlant41={};}
bool InitializeNativeSourceCabbageFume1369_41(Plant*p){auto*d=GetNativePlantData(p);if(!d||d->kind!=1369)return false;(void)RandRangeFloat(.9f,1.1f);
 d->sourceAttribute41={};d->sourceAttributeCount41=0;d->sourceFurnace41={};d->batchMode=0;d->batchShotCount=0;d->idleSeconds=0;d->shootSeconds=-1;
 d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 p->mState=STATE_READY;p->mStateCountdown=p->mDoSpecialCountdown=p->mLaunchCounter=p->mShootingCounter=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;}
bool UpdateNativeSourceCabbageFume1369_41(Plant*p){if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;NativePlant41Key key;if(TryBindNativePlant41(p,key))(void)AdvanceNativeSourcePlantGraph41(key,SourceCabbageFume1369Graph41::profile,.01f,false,Cabbage1369AnimShoot41);return true;}
bool GetNativeSourceCabbageFume1369Pose41(const Plant*p,SourceAttackTimelinePose41&out){const auto*d=GetNativePlantData(p);if(!d||d->kind!=1369||!d->sourceAttack41.timeline.ready)return false;const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceCabbageFume1369Graph41::profile;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&clock){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=s.nativeTrack;clock=(float(loops)*s.duration+seconds)/(s.speedParameter?d->animationSpeed:1.f);};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;}
}
