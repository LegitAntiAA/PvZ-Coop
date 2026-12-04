// BlackHoleTorch511A90,511E20,5120B0; OnMove5119A0 awaits one PlayerLoop yield.
namespace BlackHoleTorch313Native41 {
using ShotKey=GoldTorch932Native41::ShotKey;
bool Host(Board*b){return b&&b->mApp&&b->mApp->mBoard==b&&!b->mApp->NetIsClient()&&GetNativeContext(b)&&!GetNativeContext(b)->adventureTeardown&&NativeSourceDamage41WorldSupported(b);}
bool Touches(Plant*p,Projectile*q){bool hit=false;return QueryNativeSourceProjectilePlantOverlap41(q,p,hit)&&hit;}
Plant* LiveLastTorch(Projectile*q){const auto*d=GetNativeProjectileData(q);if(!d||!d->lastTorchId||!d->lastTorchToken)return nullptr;
 auto*p=q->mBoard->mPlants.DataArrayTryToGet(d->lastTorchToken);const auto*t=GetNativePlantData(p);return p&&!p->mDead&&p->mNetId==d->lastTorchId&&t&&t->instanceToken==d->lastTorchToken?p:nullptr;}
bool Check(Plant*p,Projectile*q){const auto*d=GetNativeProjectileData(q);const auto*t=GetNativePlantData(p);if(!q||q->mDead||q->mNetGhost||!d||!t||!d->sourceRevision41||d->isZombieBullet||!NativeProjectileMetadataValid(*d,q->mProjectileType,q->mMotionType))return false;
 auto*last=LiveLastTorch(q);if(last==p||(last&&GetNativePlantData(last)->kind==313))return false;
 const int way=d->sourceMovingWay41;return way==3||way==5||way==12||way==16||q->mRow==p->mRow;
}
bool RowLimit(Plant*p){
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!Host(key.board))return false;std::vector<NativePlant41Key>list;if(!CaptureNativeSourcePlantListOrder41(key.board,list,true))return false;
 bool sameRow=false,differentColumn=false;for(const auto&ref:list){auto*q=ResolveNativeAttributePlant41(ref);if(!q||q==p||ref.kind!=313)continue;sameRow|=q->mRow==p->mRow;differentColumn|=q->mPlantCol!=p->mPlantCol;}
 if(!sameRow&&!differentColumn)return true;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Pos",x,y)||!CanCreateNativeDroppedCard269(key.board,313,0))return false;
 p->Die(0);if(key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial)return false;const auto*c=GetNativeContext(key.board);if(!c||c->epoch!=key.epoch)return false;
 (void)CreateNativeDroppedCard269(key.board,313,0,x,y);return false;
 // Source InGameText hints are presentation-only. Never destroy the other plant.
}
bool Enter(Plant*p,Projectile*q){
 if(!Check(p,q))return false;NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;ShotKey shot(q);
 auto&s=GetNativePlantData(p)->sourceBlackHoleTorch313_41;const int frame=p->mApp->mUpdateCount;
 if(s.lastFrame==frame){s.count=std::bit_cast<int32_t>(uint32_t(s.count)+1u);if(s.count>1)return true;}else s.count=0;s.lastFrame=frame;
 // Board+150 is rowNum (columnNum is+154), as pinned in dump.cs.
 const int rows=GetNativeFusionRowCount(owner.board);float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Pos",x,y)||!CanCreateNativeSourceFreshBulletClass41(q,p,std::size_t(rows)))return false;
 const int raw=GetNativeProjectileData(q)->damage; // BoardTag.isIZ ordinary=false; no divide or invented talent bonus.
 for(int row=0;row<rows;++row){p=ResolveNativeAttributePlant41(owner);q=shot.Get();if(!p||!q)return true;
  if(!GetNativeSourcePlantNodePoint(p,"Pos",x,y)||!CreateNativeSourceFreshBulletClass41(q,p,row,x,y,raw))return true;}
 if((q=shot.Get()))q->Die();return true;
}
}
bool IsNativeSourceBlackHoleTorch313_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==313&&FusionUsesSource41Plant(313);}
bool InitializeNativeSourceBlackHoleTorch313_41(Plant*p){
 if(!IsNativeSourceBlackHoleTorch313_41(p)||!BlackHoleTorch313Native41::Host(p->mBoard))return false;auto*d=GetNativePlantData(p);
 d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
 d=GetNativePlantData(p);d->sourceBlackHoleTorch313_41={true,0,0};d->sourceAttribute41={};d->sourceAttributeCount41=0;d->idleSeconds=0;d->shootSeconds=-1;d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;
 p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool StartNativeSourceBlackHoleTorch313_41(Plant*p){
 if(!IsNativeSourceBlackHoleTorch313_41(p)||!BlackHoleTorch313Native41::Host(p->mBoard)||p->mDead)return true;auto&s=GetNativePlantData(p)->sourceBlackHoleTorch313_41;if(!s.startPending)return true;
 if(p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return false;s.startPending=false;return BlackHoleTorch313Native41::RowLimit(p);
}
bool UpdateNativeSourceBlackHoleTorch313_41(Plant*p){
 using namespace BlackHoleTorch313Native41;if(!IsNativeSourceBlackHoleTorch313_41(p))return false;if(!Host(p->mBoard)||p->mDead||p->mNetGhost||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 auto*d=GetNativePlantData(p);if(!NativeSourcePlantAnimatorStopped36341(p))d->idleSeconds+=.01f;if(p->mBoard->mMainCounter&1)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!NativeSourcePlantColliderEnabled(p))return true;auto*c=GetNativeContext(key.board);const auto prior=c->sourceBlackHoleTorch313Contacts41[key.fullUid];std::vector<uint32_t>touching,entered;
 Projectile*q=nullptr;while(key.board->IterateProjectiles(q)){const auto*s=GetNativeProjectileData(q);if(q->mDead||!s||!s->sourceRevision41||!Touches(p,q))continue;const auto uid=key.board->mProjectiles.DataArrayGetID(q);touching.push_back(uid);if(std::find(prior.begin(),prior.end(),uid)==prior.end())entered.push_back(uid);}
 c->sourceBlackHoleTorch313Contacts41[key.fullUid]=std::move(touching);
 for(auto uid:entered){p=ResolveNativeAttributePlant41(key);if(!p)return true;q=key.board->mProjectiles.DataArrayTryToGet(uid);if(q&&!q->mDead)(void)Enter(p,q);}return true;
}
void NativeSourceBlackHoleTorch313Moved41(Plant*p){
 if(!IsNativeSourceBlackHoleTorch313_41(p)||!BlackHoleTorch313Native41::Host(p->mBoard)||p->mDead)return;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
 SourceDelayedAction41 task;task.kind=SourceDelayedAction41Kind::BlackHoleTorch313Move41;task.initialNativeTick=p->mApp->mUpdateCount;task.epoch=key.epoch;task.lifetimeSerial=key.lifetimeSerial;task.ownerFullUid=key.fullUid;task.ownerToken=key.instanceToken;task.ownerNetId=p->mNetId;task.capturedReport=313;
 if(SourceDelayedAction41Valid(task))GetNativeContext(key.board)->sourceDelayedActions41.push_back(task);
}
void RemoveNativeSourceBlackHoleTorch313_41(Plant*p){if(!IsNativeSourceBlackHoleTorch313_41(p)||!BlackHoleTorch313Native41::Host(p->mBoard))return;auto*c=GetNativeContext(p->mBoard);const auto*d=GetNativePlantData(p);const auto uid=p->mBoard->mPlants.DataArrayGetID(p);c->sourceBlackHoleTorch313Contacts41.erase(uid);
 std::erase_if(c->sourceDelayedActions41,[&](const auto&a){return a.kind==SourceDelayedAction41Kind::BlackHoleTorch313Move41&&a.ownerFullUid==uid&&a.ownerToken==d->instanceToken&&a.ownerNetId==p->mNetId;});}
void AdvanceNativeSourceBlackHoleTorch313Yields41(Board*b){
 if(!BlackHoleTorch313Native41::Host(b))return;auto*app=b->mApp;const uint64_t serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 for(std::size_t i=GetNativeContext(b)->sourceDelayedActions41.size();i>0;){--i;if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return;auto*c=GetNativeContext(b);if(!c||c->epoch!=epoch)return;if(i>=c->sourceDelayedActions41.size())return;const auto task=c->sourceDelayedActions41[i];
  if(task.kind!=SourceDelayedAction41Kind::BlackHoleTorch313Move41||task.initialNativeTick==app->mUpdateCount)continue;c->sourceDelayedActions41.erase(c->sourceDelayedActions41.begin()+i);
  if(!SourceDelayedAction41Valid(task)||task.epoch!=epoch||task.lifetimeSerial!=serial)continue;auto*p=b->mPlants.DataArrayTryToGet(task.ownerFullUid);const auto*d=GetNativePlantData(p);
  if(p&&!p->mDead&&p->mNetId==task.ownerNetId&&d&&d->kind==313&&d->instanceToken==task.ownerToken)(void)BlackHoleTorch313Native41::RowLimit(p);
 }
}
