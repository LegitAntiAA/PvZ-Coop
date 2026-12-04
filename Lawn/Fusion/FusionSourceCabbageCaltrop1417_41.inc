// Own CabbageCaltrop: Caltrop parent strikes share the real Source helper above.
namespace CabbageCaltrop1417Native41 {
bool World(const NativePlant41Key&key){const auto*c=key.app&&key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial?GetNativeContext(key.board):nullptr;return c&&c->epoch==key.epoch&&!c->adventureTeardown;}
Plant*Owner(const NativePlant41Key&key,bool live=true){if(!World(key))return nullptr;auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);return p&&d&&(!live||!p->mDead)&&d->kind==1417&&d->instanceToken==key.instanceToken?p:nullptr;}
bool Host(Plant*p){return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&p->mIsOnBoard&&NativeSourceDamage41WorldSupported(p->mBoard);}
void Land(Plant*p,Projectile*q){
 auto*d=GetNativePlantData(p);const auto*shot=GetNativeProjectileData(q);NativePlant41Key key;
 if(!d||d->kind!=1417||!FusionUsesSource41Plant(1417)||!shot||!shot->sourceRevision41||!SourceCabbageCaltrop1417Class41(shot->kind)||d->batchMode||q->mRow!=p->mRow||shot->sourceFromType41==1417||!TryBindNativePlant41(p,key)||key.app->NetIsClient()||!World(key))return;
 // The Event17 dispatcher retains both actual allocated generations, including mDead tails.
 d->sourceAttack41.timeline.shoot2Queued=true;d->sourceCabbageCaltrop1417_41={int32_t(shot->kind),shot->damage};
}
Zombie*Nearest(Plant*p){
 float ox=0,oy=0;if(!GetNativeSourcePlantNodePoint(p,"",ox,oy))return nullptr;Zombie*best=nullptr;float closest=(std::numeric_limits<float>::max)();
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead||!GetNativeSourceZombieData(z)||z->mRow!=p->mRow||z->mMindControlled||!SourceBamboo41LandStatus(GetNativeFusionZombieStatus(z)))continue;
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return nullptr;const float dx=(x-ox)/float(kFusionBasePixelsX),dy=(y-oy)/float(GetNativeFusionPixelsY(p->mBoard)),distance=dx*dx+dy*dy;
  if(distance<closest){closest=distance;best=z;}}
 return best;
}
bool Supply(Plant*p){
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;const auto copied=GetNativePlantData(p)->sourceCabbageCaltrop1417_41;
 if(!SourceCabbageCaltrop1417Class41(copied.kind)||copied.damage<0)return false;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false; // Actual B0 Transform4336590748365959.
 auto*z=Nearest(p);NativePoisonRecipient41 target;const bool hasTarget=z&&CaptureNativePoisonRecipient41(z,target);
 auto*q=CreateNativeSourceSetBulletChild41(key.board,p->mRow,x,y,uint16_t(copied.kind),copied.damage);if(!q||!World(key))return false;
 const uint32_t uid=key.board->mProjectiles.DataArrayGetID(q);const auto net=q->mNetId;auto*shot=GetNativeProjectileData(q);if(!shot)return false;
 int currentDamage=copied.damage,currentRow=q->mRow;if(auto*current=Owner(key,false)){currentDamage=GetNativePlantData(current)->sourceCabbageCaltrop1417_41.damage;currentRow=current->mRow;}
 auto next=*shot;next.damage=currentDamage;next.sourceFromType41=1417; // SetDamage reads after factory InitData, then real own report. from=null stays no parent.
 if(!NativeProjectileMetadataValid(next,q->mProjectileType,q->mMotionType)){q->Die();return false;}*shot=std::move(next);
 FusionLobberLaunch launch;bool planned=false;
 z=hasTarget?ResolveNativePoisonRecipient41(target):nullptr;
 if(z&&!z->mDead)planned=MakeNativeSourceLobberThrowTo41(key.board,x,y,z,1.5f,launch);
 else {
  const int column=key.board->GetColumnCount()-1;
  const float targetX=float(key.board->GetCellCenterX(column,currentRow));
  // Source fallback is the last column's current row ground. GridToPixelY
  // already delegates to the actual native source roof-row receiver on roofs.
  const float targetY=float(key.board->GridToPixelY(column,currentRow)+50);
  planned=TryMakeFusionLobberVelocityLaunch({x,y},{targetX,targetY},{},1.5f,nullptr,launch,GetNativeFusionPixelsY(key.board));
 }
 if(!planned||!World(key))return false;q=key.board->mProjectiles.DataArrayTryToGet(uid);shot=GetNativeProjectileData(q);if(!q||q->mDead||q->mNetId!=net||!shot||shot->kind!=copied.kind)return true;
 q->mVelX=float(launch.velocityX);q->mAccZ=float(launch.accelerationY);if(IsNativeLobberProjectile(q))q->mVelZ=float(launch.velocityY);else q->mVelY=float(launch.velocityY);
 LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f); // Unity Random.Range(3,5) upper bound is exclusive.
 return true;
}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t){if(event==FusionSourceGraph313Event::PlantAnimAttack41)return SourceCaltropStrike41(p);if(event==FusionSourceGraph313Event::PlantAnimSupply41)return Supply(p);if(event==FusionSourceGraph313Event::PlantDefaultStatus41){GetNativePlantData(p)->batchMode=0;return true;}return false;}
}
bool IsNativeSourceCabbageCaltrop1417_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==1417&&FusionUsesSource41Plant(1417);}
bool InitializeNativeSourceCabbageCaltrop1417_41(Plant*p){
 using namespace CabbageCaltrop1417Native41;if(!IsNativeSourceCabbageCaltrop1417_41(p)||!Host(p))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 for(uint16_t sound:{0,1,2,3,4,77})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
 d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const float initial=RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::PlainPlant,initial))return false;d=GetNativePlantData(p);d->sourceCabbageCaltrop1417_41={};
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;d->sourceAttribute41={};d->sourceAttributeCount41=0;
 d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->waterTargetId=d->waterTargetToken=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return NativePlantSourceAttack41Valid(*d);
}
bool StartNativeSourceCabbageCaltrop1417_41(Plant*p){return !IsNativeSourceCabbageCaltrop1417_41(p)||RegisterNativeSourceThrowLandEvent17_41(p,CabbageCaltrop1417Native41::Land);}
void RemoveNativeSourceCabbageCaltrop1417_41(Plant*p){if(IsNativeSourceCabbageCaltrop1417_41(p))UnregisterNativeSourceThrowLandEvent17_41(p,CabbageCaltrop1417Native41::Land);}
bool UpdateNativeSourceCabbageCaltrop1417_41(Plant*p){
 using namespace CabbageCaltrop1417Native41;if(!IsNativeSourceCabbageCaltrop1417_41(p))return false;if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep;const bool positive=GetNativePlantData(p)->sourceAttack41.countdown>0;
 if(!StepNativeSourceAttack41(p,.01f,active?GetNativePlantData(p)->animationSpeed:0.f,positive)||!(p=Owner(key)))return true;
 auto*d=GetNativePlantData(p);if(positive&&d->sourceAttack41.countdown<=0){if(SourceCaltropReady41(p))d->sourceAttack41.timeline.shootQueued=true;d->sourceAttack41.countdown=d->sourceAttack41.interval+RandRangeFloat(-.1f,.1f);}
 (void)AdvanceNativeSourcePlantGraph41(key,CabbageCaltrop1417Graph41::profile,active?.01f:0.f,true,Event);return true;
}
bool GetNativeSourceCabbageCaltrop1417Pose41(const Plant*p,SourceAttackTimelinePose41&out){const auto*d=GetNativePlantData(p);if(!IsNativeSourceCabbageCaltrop1417_41(p)||!d->sourceAttack41.timeline.ready||!SourceCabbageCaltrop1417AttackValid41(d->sourceAttack41,d->batchShotCount,d->sourceCabbageCaltrop1417_41))return false;
 const auto&t=d->sourceAttack41.timeline;const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const auto&s=CabbageCaltrop1417Graph41::states[SourcePlantGraph41Index(CabbageCaltrop1417Graph41::profile,phase)];name=s.nativeTrack;clock=float((double(loops)*s.duration+seconds)/d->animationSpeed);};out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;}
