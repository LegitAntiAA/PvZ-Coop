namespace {bool CattailLour926Attribute41(const NativePlant41Key&key){auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;for(int32_t i=0;i<GetNativePlantData(p)->sourceShootingLevel41;++i){if(!SupplyNativeSourceCattailLour926_41(p,false))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;}GetNativePlantData(p)->sourceAttribute41.remaining=3;return true;}}
// Included in the existing authoritative shooter module. Source41 only.
namespace {
bool Shooter33Plant41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&FindSourceShooter33Profile41(d->kind);}
struct Shooter33Owner41 {
 NativePlant41Key key;uint16_t net=0;bool bound=false;
 explicit Shooter33Owner41(Plant*p):net(p?p->mNetId:0),bound(TryBindNativePlant41(p,key)){}
 bool World()const{const auto*c=GetNativeContext(key.board);return bound&&key.app&&key.app->mBoard==key.board&&c&&
  !c->adventureTeardown&&c->epoch==key.epoch&&c->lifetimeSerial==key.lifetimeSerial;}
 Plant* P(bool alive=true)const{
  if(!World())return nullptr;auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);
  const bool sameKind=d&&(d->kind==key.kind||key.kind==1443&&d->kind==5001);
  return p&&sameKind&&d->instanceToken==key.instanceToken&&p->mNetId==net&&(!alive||!p->mDead)?p:nullptr;
 }
};
const char*Shooter33Muzzle41(uint16_t kind,bool secondary=false)
{
 if(kind==939)return "PeaShooter_Head/Shoot";
 if(kind==1302)return "SeaShroom_body/SeaShroom_mouth";
 if(kind==237)return "upper arm leaf/hand/bullet";
 if(kind==988)return "Shoot";
 if(kind==987)return "PuffShroom_body/outmouth";
 if(kind==989)return secondary?"Splitpea_head/PeaShooter_mouth \xe6\x8b\xb7\xe8\xb4\x9d":"PeaShooter_Head/PeaShooter_mouth";
 return "Shoot";
}
bool Shooter33Bindings41(Plant*p)
{
 const auto*d=GetNativePlantData(p);float x=0,y=0;
 return d&&Shooter33Plant41(p)&&Host(p)&&!p->mDead&&p->mIsOnBoard&&
  NativeSourcePlantDamage41WorldSupported(p->mBoard)&&NativeSourcePlantShootEvent5Bindings41(p->mBoard)&&
  GetNativeSourcePlantNodePoint(p,d->kind==1004?"Shoot":"",x,y)&&
  GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&GetNativeSourcePlantNodePoint(p,Shooter33Muzzle41(d->kind),x,y)&&
  (d->kind!=989||GetNativeSourcePlantNodePoint(p,Shooter33Muzzle41(d->kind,true),x,y))&&
  EnsureNativeProjectileVisuals(p->mBoard,FindSourceShooter33Profile41(d->kind)->payload)&&
  (d->kind!=987||EnsureNativeProjectileVisuals(p->mBoard,208))&&
  (d->kind!=988||(EnsureNativeProjectileVisuals(p->mBoard,209)&&EnsureNativeLobberEffect41(p->mBoard,84)))&&
  (d->kind!=1302||PrepareNativeSourcePuff41Resources(p->mBoard));
}
bool Shooter33Active41(Plant*p)
{return Shooter33Bindings41(p)&&!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p);}
bool Shooter33BaseShootable41(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 const double vision=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d)continue;
  if((d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true; // Actual SearchBoss, independent of MC/row/HP.
  float zx=0,zy=0;if(z->mRow==p->mRow&&FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,false)&&
    z->GetShadowCenter(zx,zy)&&(GetNativePlantData(p)->kind==989||zx>x)&&zx<vision)return true;
 }
 return NativeGoldMagnet269CanTrigger(p);
}
bool Shooter33NutFumeVictim41(Plant*p,NativePlant41Key&victim)
{
 // Get3x3Plants: columns outer, rows inner, each real BoardGrid insertion order.
 for(int col=p->mPlantCol-1;col<=p->mPlantCol+1;++col)for(int row=p->mRow-1;row<=p->mRow+1;++row){
  if(col<0||row<0||col>=p->mBoard->GetColumnCount()||row>=GetNativeFusionRowCount(p->mBoard))continue;
  std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,col,row,cell))return false;
  for(auto key:cell)if(key.kind==1021&&ResolveNativeAttributePlant41(key)){victim=key;return true;}
 }return false;
}
bool PuffSea1302Search41(Plant*);
bool Shooter33Shootable41(Plant*p)
{if(GetNativePlantData(p)->kind==926){if(FindNativeSourceCattail41Target(p))return true;Zombie*z=nullptr;while(p->mBoard->IterateZombies(z)){const auto*d=GetNativeSourceZombieData(z);if(z&&!z->mDead&&d&&(d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;}return NativeGoldMagnet269CanTrigger(p);}if(GetNativePlantData(p)->kind==1302)return PuffSea1302Search41(p);if(!Shooter33BaseShootable41(p))return false;NativePlant41Key victim;return GetNativePlantData(p)->kind!=1312||Shooter33NutFumeVictim41(p,victim);}
bool Shooter33PlantInterval41(const Plant*p,float&interval)
{
 const auto*d=GetNativePlantData(p);if(!d||p->mDead||!FusionUsesSource41Plant(d->kind))return false;
 const auto&s=d->sourceAttack41;
 if(s.policy!=SourcePlantAttack41Policy::Unbound&&s.policy!=SourcePlantAttack41Policy::DamageOnly){interval=s.interval;return std::isfinite(interval);}
 if(d->sourceShooterGroup41.ready){const auto*def=FusionFindPlant(d->kind);interval=def?def->attackIntervalSeconds:0;return def!=nullptr;}
 if(d->sourceDoomShooter41.ready&&(d->kind==907||d->kind==971||d->kind==1194)){interval=d->sourceDoomShooter41.interval;return true;}
 // These own fields have no ordinary writer: the captured DataAsset value is
 // the current base field even for recipients that do not inherit Shooter.
 const auto*def=FusionFindPlant(d->kind);if(!def||!def->hasStats)return false;interval=def->attackIntervalSeconds;return true;
}
bool Shooter33BloverInterval41(Plant*p)
{
 std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,p->mPlantCol,p->mRow,cell))return false;
 float interval=1.5f;
 for(auto key:cell){auto*q=ResolveNativeAttributePlant41(key);float candidate=0;
  if(q&&q!=p&&Shooter33PlantInterval41(q,candidate)&&candidate>0&&candidate<1.5f){interval=candidate;break;}}
 auto&s=GetNativePlantData(p)->sourceAttack41;s.interval=interval;s.shootSpeedWritten=true;
 s.shootSpeed=.5f/(interval<.1f?.2f:interval); // Actual .1 comparison then .2 replacement; do not clamp the base interval.
 return std::isfinite(s.shootSpeed)&&s.shootSpeed>0;
}
#include "FusionSourceCherryUltimate901_41.inc"
Projectile* CreateNativeSourcePeaNut2_41(Plant*p,int raw,float x,float y,int maxHits)
{
 const auto*d=GetNativePlantData(p);if(!Live(p)||!d||!EnsureNativeProjectileVisuals(p->mBoard,2))return nullptr;
 NativeProjectileData shot;shot.kind=2;shot.damage=raw;
 if(!PrepareNativeProjectileSource41(shot,d->kind,10)||!MarkNativeSourceCapturedAttack41(shot,p))return nullptr;
 shot.sourcePierceMaxHits41=maxHits;if(!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,MOTION_STRAIGHT))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=MOTION_STRAIGHT;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mVelZ=0;
 q->mAccZ=float(9.8*GetNativeFusionPixelsY(p->mBoard)*.0001);q->mVelX=float(2.4*kFusionBasePixelsX*.01);q->mVelY=0;
 q->mShadowY=y+float(.7*GetNativeFusionPixelsY(p->mBoard));q->mRotation=q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}return q;
}

#include "FusionSourceDrone939_41.inc"
#include "FusionSourcePuffSea1302_41.inc"
Projectile* Shooter33Shoot1_41(Plant*p)
{
 if(!Shooter33Bindings41(p))return nullptr;Shooter33Owner41 owner(p);auto*d=GetNativePlantData(p);const auto kind=d->kind;
 if(kind==926){float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return nullptr;auto*q=CreateNativeSourceCattailLour926Bullet41(p,x,y,3,false);if(q)LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1);return q;}
 if(kind==939)return nullptr;
 if(kind==1302)return PuffSea1302Shoot41(p);
 if(kind==901)return CherryUltimate901Shoot1_41(p);
 if(kind==1216&&!Shooter33BloverInterval41(p))return nullptr;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,Shooter33Muzzle41(kind),x,y))return nullptr;if(kind==1004)x+=.1f*float(kFusionBasePixelsX);
 int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return nullptr;
 if(kind==989){auto*q=CreateNativeSourceShadow210_41(p,x,y,0,6,0,5);if(q&&owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,3,.5f,1.f);return q;}
 if(kind==237){
  x+=.1f*float(kFusionBasePixelsX);auto*q=CreateNativeSourceColdSplit3_41(p,129,raw,x,y,0,0);
  if(!q)return nullptr;if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,68,.5f,1.f);
  constexpr float angles[]={15,30,-15,-30};for(float degrees:angles){p=owner.P();if(!p)break;
   if(GetNativeSourceAttackDamage41(p,raw)&&GetNativeSourcePlantNodePoint(p,Shooter33Muzzle41(kind),x,y))
    (void)CreateNativeSourceColdSplit3_41(p,129,raw,x+.1f*float(kFusionBasePixelsX),y,degrees*float(pi/180),5);}
  return q;
 }
 if(kind==987){auto*q=CreateNativeSourceColdSplit3_41(p,18,raw,x,y,0,0);
  if(q&&owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return q;}
 NativeProjectileData shot;shot.kind=FindSourceShooter33Profile41(kind)->payload;uint8_t way=0;
 int maxHits=0;
 if(kind==1004||kind==1295){way=10;maxHits=(std::numeric_limits<int>::max)();
  if(kind==1295){const int crack=d->damageStage,multiplier=crack==0?4:crack==1?3:2;
   if(raw>(std::numeric_limits<int>::max)()/multiplier)return nullptr;raw*=multiplier;maxHits=crack==0?3:crack==1?5:7;}}
 if(kind==1312){const int64_t value=int64_t(raw)+d->sourceAttributeCount41;if(value<0||value>(std::numeric_limits<int>::max)())return nullptr;raw=int(value);maxHits=1000000;}
 if(kind==1443||kind==5001){const auto*c=GetNativeContext(p->mBoard);const bool weak=c&&c->sourceMagicSnowUpgrade41;
  const int multiplier=weak?6:1;if(raw>(std::numeric_limits<int>::max)()/multiplier)return nullptr;raw*=multiplier;shot.sourceAttributeCount41=weak?6:4;
  shot.sourceParentId41=p->mNetId;shot.sourceParentToken41=d->instanceToken;}
 if(way==10){auto*q=CreateNativeSourcePeaNut2_41(p,raw,x,y,maxHits);
  if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return q;}
 shot.damage=raw;
 if(!PrepareNativeProjectileSource41(shot,kind,way)||!MarkNativeSourceCapturedAttack41(shot,p))return nullptr;
 if(maxHits)shot.sourcePierceMaxHits41=maxHits;
 if(!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,MOTION_STRAIGHT))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=MOTION_STRAIGHT;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mVelZ=q->mAccZ=0;
 q->mVelX=float(6*kFusionBasePixelsX*.01);q->mVelY=0;q->mShadowY=y+float(.7*GetNativeFusionPixelsY(p->mBoard));q->mRotation=q->mRotationSpeed=0;
 q->mX=int(q->mPosX);q->mY=int(q->mPosY+q->mPosZ);
 if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}
 if(kind==1443||kind==5001)(void)RandRangeFloat(0.f,1.f); // Actual RNG call; ordinary shootingLevel remains source CLR zero.
 if(kind==1312&&owner.P())GetNativePlantData(owner.P())->sourceAttributeCount41=0;
 if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 return q;
}
Projectile*Shooter33Shoot2_41(Plant*p)
{
 if(!Shooter33Bindings41(p))return nullptr;Shooter33Owner41 owner(p);auto*d=GetNativePlantData(p);const auto kind=d->kind;if(kind==926)return nullptr;
 float x=0,y=0;int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return nullptr;
 if(kind==988){
  if(!GetNativeSourcePlantNodePoint(p,Shooter33Muzzle41(kind),x,y))return nullptr;
  // Actual prefab _damage0; inherited Bullet_pierce.InitData does not overwrite it.
  NativeProjectileData shot;shot.kind=209;shot.damage=0;shot.sourceNormalSpeed41=12.f;
  if(!PrepareNativeProjectileSource41(shot,988,0))return nullptr;
  shot.sourcePierceMaxHits41=(std::numeric_limits<int>::max)();
  auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)return nullptr;
  q->mMotionType=MOTION_STRAIGHT;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=0;q->mVelY=0;
  q->mVelX=float(12*kFusionBasePixelsX*.01);q->mShadowY=y;q->mRotation=q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
  if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}
  if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return q;
 }
 if(kind==987){
  if(raw>(std::numeric_limits<int>::max)()/12||!GetNativeSourcePlantNodePoint(p,Shooter33Muzzle41(kind),x,y))return nullptr;
  auto*q=CreateNativeSourceColdSplit3_41(p,208,raw*12,x,y,0,0);
  if(q&&owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return q;
 }
 if(kind==989){
  d->sourceAttributeCount41=-d->sourceAttributeCount41;const int sign=d->sourceAttributeCount41;
  if(!GetNativeSourcePlantNodePoint(p,Shooter33Muzzle41(kind,true),x,y))return nullptr;
  const float angle=float(sign*150)*RandRangeFloat(.9f,1.1f)*float(pi/180),vy=float(sign)*RandRangeFloat(.5f,1.f);
  auto*q=CreateNativeSourceShadow210_41(p,x,y,angle,-3,vy,8);
  if(q&&owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,4,.5f,1.f);return q;
 }
 return nullptr; // Actual inherited Shooter.Shoot2 is a no-op for the other leaves.
}
bool Shooter33AnimShoot41(Plant*p,Projectile*&returned,bool secondary=false)
{
 returned=nullptr;if(!Shooter33Bindings41(p))return false;Shooter33Owner41 owner(p);auto*d=GetNativePlantData(p);auto parent=d->sourceAttack41.parent;
 SourceShooterParent41Plan plan;if(!TrySourceShooterParent41(parent,false,false,false,true,plan))return false;d->sourceAttack41.parent=parent;
 if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;
 if((p=owner.P()))returned=secondary?Shooter33Shoot2_41(p):Shooter33Shoot1_41(p);return true;
}
bool Shooter33Animator41(const Shooter33Owner41&owner)
{
 float left=.01f;
 for(unsigned n=0;left>0&&n<256;++n){auto*p=owner.P();if(!p)return true;auto*d=GetNativePlantData(p);
  auto next=d->sourceAttack41.timeline;auto events=d->batchShotCount;float used=0;unsigned emissions=0;uint32_t kinds=0;
  if(!StepSourceShooter33Timeline41(d->kind,next,events,d->animationSpeed,d->sourceAttack41.shootSpeedWritten?d->sourceAttack41.shootSpeed:1.f,left,used,emissions,&kinds)||used<0||used>left)return false;
  d->sourceAttack41.timeline=next;d->batchShotCount=events;left-=used;
  for(unsigned i=0;i<emissions;++i){p=owner.P();if(!p)return true;Projectile*q=nullptr;if(!Shooter33AnimShoot41(p,q,((kinds>>i)&1)!=0))return false;}
  if(used==0&&emissions==0)return false;
 }return left<=0;
}
bool InitializeShooter33_41(Plant*p)
{
 if(!Shooter33Bindings41(p))return false;auto*d=GetNativePlantData(p);const auto&profile=*FindSourceShooter33Profile41(d->kind);
 const float speed=RandRangeFloat(.9f,1.1f);if(d->kind==926)(void)RandRangeFloat(.9f,1.1f);const float countdown=profile.interval*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,countdown))return false;d=GetNativePlantData(p);
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->animationSpeed=speed;d->idleSeconds=0;d->shootSeconds=-1;d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=0;
 d->sourceAttributeCount41=d->kind==989?1:0;d->damageStage=0;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;
 if(d->kind==926){d->sourceCattailLourCount926_41=0;d->sourceAttribute41={};d->sourceAttribute41.ready=true;return true;}
 if(d->kind==939)return Drone939Init41(p);
 if(d->kind==1302)return PuffSea1302Init41(p);
 if(d->kind==5001)return SetNativeSourceMagicSnowUpgrade1021_41(p->mBoard);
 if(d->kind==1443&&GetNativeContext(p->mBoard)->sourceMagicSnowUpgrade41){
  Shooter33Owner41 owner(p);const int col=p->mPlantCol,row=p->mRow;const auto player=d->owner;
  p->Die(0);if(!owner.World())return true;NativePlantData fresh;fresh.kind=5001;fresh.owner=player;
  (void)owner.key.board->AddPlant(col,row,GetNativeSeedForPlant(5001),SEED_NONE,&fresh);
 }return true;
}
bool UpdateShooter33_41(Plant*p)
{
 if(!Shooter33Plant41(p))return false;if(GetNativePlantData(p)->kind==939)return Drone939Update41(p);
 if(!Host(p)||p->mDead)return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter)return true;
 const bool active=Shooter33Active41(p);if(!StepNativeSourceAttack41(p,.01f,1.f,false)||!active)return true;Shooter33Owner41 owner(p);
 if(!(p->mBoard->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;
  if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!Shooter33AnimShoot41(p,q))return true;}p=owner.P();if(!p)return true;d=GetNativePlantData(p);
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);
  if(Shooter33Shootable41(p)){
   if(d->kind==1312){NativePlant41Key victim;if(!Shooter33NutFumeVictim41(p,victim))return true;auto*q=ResolveNativeAttributePlant41(victim);if(!q)return true;
    q->Die(0);p=owner.P();if(!p)return true;auto*retained=owner.key.board->mPlants.DataArrayTryToGet(victim.fullUid);const auto*qd=GetNativePlantData(retained);
    if(!retained||!qd||qd->instanceToken!=victim.instanceToken)return true;d=GetNativePlantData(p);d->sourceAttributeCount41=retained->mPlantHealth;}
   d->sourceAttack41.timeline.shootQueued=true;
  }
 }
 if(d->kind==926){(void)AdvanceNativeAttributeClock41(p,.01f,CattailLour926Attribute41);p=owner.P();if(!p)return true;d=GetNativePlantData(p);}
 if(d->kind==1302){(void)AdvanceNativeAttributeClock41(p,.01f,PuffSea1302Attribute41);p=owner.P();if(!p)return true;d=GetNativePlantData(p);}
 d->idleSeconds+=.01f*d->animationSpeed;(void)Shooter33Animator41(owner);return true;
}
}
bool IsNativeSourceShooter33Plant41(const Plant*p){return Shooter33Plant41(p);}
bool InvokeNativeSourceShooter33AnimShoot2_41(Plant*p,Projectile*&returned)
{
 if(IsNativeSourceCactus4_41Plant(p))return InvokeNativeSourceCactus4AnimShoot2_41(p,returned);returned=nullptr;return Shooter33Plant41(p)&&Shooter33AnimShoot41(p,returned,true);}
bool SetNativeSourceMagicSnowUpgrade1021_41(Board*b)
{
 if(!b||!b->mApp||b->mApp->NetIsClient()||!NativeSourcePlantDamage41WorldSupported(b))return false;
 auto*c=GetNativeContext(b);if(!c||c->adventureTeardown)return false;const auto lifetime=c->lifetimeSerial;const auto epoch=c->epoch;
 std::vector<NativePlant41Key> listed;if(!CaptureNativeSourcePlantListOrder41(b,listed))return false;
 // Actual OnSelect1021 updates the already existing MagicSnow objects first.
 // The models' weakSign is projected from the same board presence after return.
 for(auto key:listed)if(key.kind==1443){auto*p=ResolveNativeAttributePlant41(key);if(!p)continue;
  auto*d=GetNativePlantData(p);d->kind=5001;if(!RefreshNativeSourcePlantTags41(p))return false;}
 c=GetNativeContext(b);if(b->mApp->mBoard!=b||!c||c->lifetimeSerial!=lifetime||c->epoch!=epoch)return false;
 c->sourceMagicSnowUpgrade41=true;return true; // Actual GetNormalBuff adds presence AFTER OnSelect.
}
bool RestoreNativeSourceShooter33Clock41(Plant*p)
{if(!Shooter33Plant41(p)||!Host(p)||p->mDead)return false;auto&s=GetNativePlantData(p)->sourceAttack41;if(s.policy!=SourcePlantAttack41Policy::Shooter)return false;s.countdown=s.interval;return true;}
void NativeSourceShooter33HealthChanged41(Plant*p)
{
 if(!Shooter33Plant41(p)||!Host(p)||p->mDead)return;auto*d=GetNativePlantData(p);
 if(d->kind==1295||d->kind==1312)d->damageStage=uint8_t(SourceShooter33Crack41(p->mPlantHealth,p->mPlantMaxHealth));
 else if(d->kind==1004){const int lo=p->mPlantMaxHealth/3,hi=int(int64_t(p->mPlantMaxHealth)*2/3);
  if(p->mPlantHealth>lo&&p->mPlantHealth<hi)d->damageStage=1;else if(p->mPlantHealth<lo)d->damageStage=2;else d->damageStage=0;}
}
bool GetNativeSourceShooter33Pose41(const Plant*p,SourceAttackTimelinePose41&out,bool&additive,float&weight)
{
 if(!Shooter33Plant41(p))return false;const auto*d=GetNativePlantData(p);const auto&profile=*FindSourceShooter33Profile41(d->kind);const auto&s=d->sourceAttack41;const auto&t=s.timeline;
 if(!SourceShooter33TimelineValid41(d->kind,t,d->batchShotCount))return false;
 const float parameter=s.shootSpeedWritten?s.shootSpeed:1.f;const auto rate=[&](SourceAttackPhase41 phase){return SourceShooter33Rate41(profile,phase,d->animationSpeed,parameter);};
 additive=profile.additive;weight=profile.layerWeight;out={};
 out.state=t.phase==SourceAttackPhase41::ShooterShoot?"shoot":profile.additive?nullptr:"idle";
 if(out.state)out.seconds=t.seconds/rate(t.phase);
 if(t.blending){out.outgoing=t.outgoing==SourceAttackPhase41::ShooterShoot?"shoot":profile.additive?nullptr:"idle";
  if(out.outgoing)out.outgoingSeconds=t.outgoingSeconds/rate(t.outgoing);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}
 return true;
}

void NativeSourceDrone939DieEvent41(Plant*p,int reason){Drone939Die41(p,reason);}
