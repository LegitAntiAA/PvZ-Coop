// GoldThreeTorch538170 / async54CD70 / Bullet_silverCoin429A50,4298F0.
namespace GoldTorch932Native41 {
struct ShotKey {
 LawnApp*app=nullptr;Board*board=nullptr;uint64_t lifetime=0;uint32_t epoch=0,uid=0;uint16_t net=0,kind=0;
 explicit ShotKey(Projectile*p){if(!p||!p->mBoard)return;app=p->mApp;board=p->mBoard;const auto*c=GetNativeContext(board);const auto*d=GetNativeProjectileData(p);
  if(c&&d){lifetime=c->lifetimeSerial;epoch=c->epoch;uid=board->mProjectiles.DataArrayGetID(p);net=p->mNetId;kind=d->kind;}}
 bool World()const{if(!app||app->mBoard!=board||app->NetIsClient())return false;const auto*c=GetNativeContext(board);return c&&!c->adventureTeardown&&c->lifetimeSerial==lifetime&&c->epoch==epoch;}
 Projectile*Get(bool alive=true)const{if(!World())return nullptr;auto*p=board->mProjectiles.DataArrayTryToGet(uid);const auto*d=GetNativeProjectileData(p);
  return p&&p->mNetId==net&&d&&d->kind==kind&&(!alive||!p->mDead)?p:nullptr;}
};
Plant*Owner(const NativePlant41Key&key){NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts))return nullptr;return key.board->mPlants.DataArrayTryToGet(key.fullUid);}
bool Host(const GameObject*p){return p&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&NativeSourceDamage41WorldSupported(p->mBoard);}
bool Box(const Projectile*p,std::array<MiasmaPoint41,4>&out){FusionAnimationBoxCollider303 box;if(!GetNativeSourceProjectileBox41(p,box)||!box.enabled||!box.nodeActive)return false;
 for(unsigned i=0;i<4;++i)out[i]={float(p->mPosX+20+box.corners[i][0]*kFusionBasePixelsX),float(p->mPosY+p->mPosZ+20-box.corners[i][1]*GetNativeFusionPixelsY(p->mBoard))};return true;}
bool Touches(Plant*p,Projectile*q){std::array<float,6>m;std::array<MiasmaPoint41,4>shot;
 if(!GetNativeSourcePlantNodeTransform(p,"",m))return false;
 if(!Box(q,shot)){const auto b=q->GetProjectileRect();if(b.mWidth<=0||b.mHeight<=0)return false;shot={MiasmaPoint41{float(b.mX),float(b.mY)},MiasmaPoint41{float(b.mX+b.mWidth),float(b.mY)},MiasmaPoint41{float(b.mX+b.mWidth),float(b.mY+b.mHeight)},MiasmaPoint41{float(b.mX),float(b.mY+b.mHeight)}};} // Existing native collider adapter for non-box incoming classes.
 for(const auto&b:kSourceTorch41Boxes)if(b.kind==932){std::array<MiasmaPoint41,4>v;
  for(unsigned i=0;i<4;++i){const float x=b.x+(i==0||i==3?-.5f:.5f)*b.w,y=b.y+(i<2?-.5f:.5f)*b.h;v[i]={m[0]*x+m[2]*y+m[4],m[1]*x+m[3]*y+m[5]};}
  if(SourceMine41PolygonsTouch(v,shot))return true;}return false;}
void Sound(const ShotKey&key,uint32_t uid,uint32_t token){if(!key.World())return;auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
 FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan sounds;if(d&&d->instanceToken==token&&QueryNativeSource41ArmorFacts(z,facts)&&TryPlanGarlic177ImpactSound41(d->kind,facts,sounds))
  for(uint8_t i=0;i<sounds.groups;++i)LawnNet::NetPlaySourceSound284(key.app,uint16_t(sounds.first[i]+Sexy::Rand(sounds.count[i])),.5f,1.f);}
// PS67/44 source coin splats are explicitly deferred cosmetic requests; no
// identically-numbered legacy particle is substituted. HitLand has no payout.
void Land(Projectile*p){if(!p||p->mDead)return;LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(Sexy::Rand(3)),.5f,1.f);p->Die();}
}
bool IsNativeSourceGoldTorch932_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==932&&FusionUsesSource41Plant(932);}
bool InitializeNativeSourceGoldTorch932_41(Plant*p){using namespace GoldTorch932Native41;
 if(!IsNativeSourceGoldTorch932_41(p)||!Host(p))return false;auto*d=GetNativePlantData(p);
 d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f); // Plant.Awake372, then SetPlant348; interval0 draws no countdown.
 d->idleSeconds=0;d->shootSeconds=-1;d->batchShotCount=d->batchRageTicks=d->batchBagCount=d->batchMode=d->productionTicks=d->pendingProductionTicks=0;
 p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;
 return InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0);
}
Projectile*EmitNativeSourceCoinBullet932_41(Plant*p,uint16_t kind,int row,float offset,int raw,float speed,uint8_t way){using namespace GoldTorch932Native41;
 NativePlant41Key key;if(!IsNativeSourceGoldTorch932_41(p)||!Host(p)||!TryBindNativePlant41(p,key)||row<0||row>=GetNativeFusionRowCount(p->mBoard)||
  (kind!=98&&kind!=99)||(way!=0&&way!=2)||raw<0||!std::isfinite(speed)||!std::isfinite(offset)||p->mBoard->mProjectiles.mSize>=p->mBoard->mProjectiles.mMaxSize||!EnsureNativeProjectileVisuals(p->mBoard,kind))return nullptr;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Pos",x,y))return nullptr;x+=offset*float(kFusionBasePixelsX);
 NativeProjectileData data;data.kind=kind;data.damage=raw;data.lastTorchId=p->mNetId;data.lastTorchToken=key.instanceToken;data.goldAttracted=true;data.sourceNormalSpeed41=speed;
 if(!PrepareNativeProjectileSource41(data,-1,way)||!NativeProjectileMetadataValid(data,PROJECTILE_PEA,way==2?MOTION_THREEPEATER:MOTION_STRAIGHT))return nullptr;
 auto*q=key.board->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,row,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=way==2?MOTION_THREEPEATER:MOTION_STRAIGHT;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);q->mShadowY=y+.7f*float(GetNativeFusionPixelsY(key.board));
 q->mVelX=speed*float(kFusionBasePixelsX)*.01f;q->mVelY=q->mVelZ=q->mAccZ=q->mRotation=q->mRotationSpeed=0;
 if(!AttachNativeProjectile(key.board,q,data)){q->Die();return nullptr;}
 SourceDelayedAction41 task;task.kind=SourceDelayedAction41Kind::GoldThreeTorch932Row41;task.remaining=.5f;task.initialNativeTick=key.board->mMainCounter;task.epoch=key.epoch;task.lifetimeSerial=key.lifetimeSerial;
 task.ownerFullUid=key.fullUid;task.ownerToken=key.instanceToken;task.ownerNetId=p->mNetId;task.capturedReport=932;task.targetFullUid=key.board->mProjectiles.DataArrayGetID(q);task.targetNetId=q->mNetId;task.targetKind=kind;
 if(p->mDead){task.index=1;task.ordinal=p->mRow;}
 if(!SourceDelayedAction41Valid(task)){q->Die();return nullptr;}GetNativeContext(key.board)->sourceDelayedActions41.push_back(task);return q;
}
void ResumeNativeSourceGoldTorch932Row41(Board*b,const SourceDelayedAction41&a){
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient())return;auto*c=GetNativeContext(b);
 if(!c||c->adventureTeardown||c->epoch!=a.epoch||c->lifetimeSerial!=a.lifetimeSerial)return;
 auto*p=b->mPlants.DataArrayTryToGet(a.ownerFullUid);const auto*d=GetNativePlantData(p);auto*q=b->mProjectiles.DataArrayTryToGet(a.targetFullUid);const auto*s=GetNativeProjectileData(q);
 // The await is cancelled by Bullet.Die/Board.Destroy, not Plant.Die/Glove.
 if(!q||q->mDead||q->mNetId!=a.targetNetId||!s||s->kind!=a.targetKind||!s->sourceRevision41||s->lastTorchId!=a.ownerNetId||s->lastTorchToken!=a.ownerToken)return;
 const bool allocated=p&&d&&d->kind==932&&d->instanceToken==a.ownerToken&&p->mNetId==a.ownerNetId;
 if(!allocated&&!a.index)return;const int row=allocated?p->mRow:a.ordinal;if(row<0||row>=GetNativeFusionRowCount(b))return;
 q->mRow=row; // Actual54CD70 writes ONLY theRow; movingWay2 and native age survive.
}
bool UpdateNativeSourceGoldTorch932_41(Plant*p){using namespace GoldTorch932Native41;
 if(!IsNativeSourceGoldTorch932_41(p))return false;if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 if(p->mBoard->mMainCounter&1)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*c=GetNativeContext(key.board);
 const auto prior=c->sourceGoldTorch932Contacts41[key.fullUid];std::vector<uint32_t>touching,entered;Projectile*q=nullptr;
 while(key.board->IterateProjectiles(q)){const auto*s=GetNativeProjectileData(q);if(!q->mDead&&s&&s->sourceRevision41&&Touches(p,q)){
  const uint32_t uid=key.board->mProjectiles.DataArrayGetID(q);touching.push_back(uid);if(std::find(prior.begin(),prior.end(),uid)==prior.end())entered.push_back(uid);}}
 c->sourceGoldTorch932Contacts41[key.fullUid]=std::move(touching);
 for(auto uid:entered){p=Owner(key);if(!p)return true;q=key.board->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeProjectileData(q);
  if(!q||q->mDead||!s||!s->sourceRevision41||s->isZombieBullet||q->mRow!=p->mRow||(s->lastTorchId==p->mNetId&&s->lastTorchToken==key.instanceToken)||s->kind==98||s->kind==99||
   (s->sourceMovingWay41!=0&&s->sourceMovingWay41!=2&&s->sourceMovingWay41!=6&&s->sourceMovingWay41!=16)||!NativeProjectileMetadataValid(*s,q->mProjectileType,q->mMotionType))continue;
  if(key.board->mProjectiles.mSize+3>key.board->mProjectiles.mMaxSize||!EnsureNativeProjectileVisuals(key.board,98)||!EnsureNativeProjectileVisuals(key.board,99))continue;
  ShotKey consumed(q);q->Die();p=Owner(key);q=consumed.Get(false);if(!p||!q)return true;s=GetNativeProjectileData(q);if(!s)return true;
  const int raw=s->damage;const float speed=s->sourceNormalSpeed41;const int row=p->mRow;const int rows=GetNativeFusionRowCount(key.board);
  // Ordinary factor=.5. TravelAdvanced20 money scaling and21 area damage
  // remain their actual explicit feature branches, never a legacy369 alias.
  const auto cvtt=[](float f){return std::isfinite(f)&&double(f)>=-2147483648.&&double(f)<2147483648.?int(f):(std::numeric_limits<int>::min)();};
  const float half=float(raw)*.5f;const int smallDamage=cvtt(half),large=cvtt(half+half);
  (void)EmitNativeSourceCoinBullet932_41(p,98,row?row-1:row,row?0:.5f,smallDamage,speed,row?2:0);
  p=Owner(key);if(!p)return true;
  (void)EmitNativeSourceCoinBullet932_41(p,98,row+1<rows?row+1:row,row+1<rows?0:.5f,smallDamage,speed,row+1<rows?2:0);
  p=Owner(key);if(!p)return true;(void)EmitNativeSourceCoinBullet932_41(p,99,row,0,large,speed,0);
 }
 return true;
}
void RemoveNativeSourceGoldTorch932_41(Plant*p){if(!IsNativeSourceGoldTorch932_41(p)||!p->mBoard)return;auto*c=GetNativeContext(p->mBoard);const auto*d=GetNativePlantData(p);if(!c||!d)return;
 const uint32_t uid=p->mBoard->mPlants.DataArrayGetID(p);c->sourceGoldTorch932Contacts41.erase(uid);
 // Managed async retains the destroyed owner's scalar row. While allocated,
 // Resume still reads the actual current row; after release use this final row.
 for(auto&a:c->sourceDelayedActions41)if(a.kind==SourceDelayedAction41Kind::GoldThreeTorch932Row41&&a.epoch==c->epoch&&a.lifetimeSerial==c->lifetimeSerial&&a.ownerFullUid==uid&&a.ownerToken==d->instanceToken&&a.ownerNetId==p->mNetId){a.index=1;a.ordinal=p->mRow;}
}
bool IsNativeSourceCoin932_41(const Projectile*p){const auto*d=GetNativeProjectileData(p);return d&&NativeSourceGoldCoin932Tuple41(*d)&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
// Shared genuine MoveWay_right2 owns its own row-convergence calculation.
bool MoveNativeSourceWay2_41(Projectile*);
bool MoveNativeSourceCoin932_41(Projectile*p){using namespace GoldTorch932Native41;
 if(!IsNativeSourceCoin932_41(p))return false;if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 auto*d=GetNativeProjectileData(p);float age=0;bool expired=false;if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,age,expired))return true;
 const double sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
 const double sy=2.3-(p->mPosY+p->mPosZ+20-(p->mBoard->GridToPixelY(0,0)+50))/GetNativeFusionPixelsY(p->mBoard);
 const double pitch=p->mBoard->StageHasRoof()||GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
 if(expired||sx< -12||sx>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||sy<2.3-pitch/GetNativeFusionPixelsY(p->mBoard)*(GetNativeFusionRowCount(p->mBoard)-1)-.6||sy>6.5){p->Die();return true;}
 if(d->sourceMovingWay41==2)return MoveNativeSourceWay2_41(p);
 p->mVelX=d->sourceNormalSpeed41*float(kFusionBasePixelsX)*.01f;p->mVelY=0;p->mShadowY=p->mPosY+20+.7f*float(GetNativeFusionPixelsY(p->mBoard));
 if(!(p->mBoard->mMainCounter&1)){bool land=false;if(!StepNativeSourceFlatBulletRoof41(p,.02f,land))return true;if(land){Land(p);return true;}}
 p->mPosX+=p->mVelX;p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
bool NativeSourceCoin932Target41(const Projectile*p,Zombie*z){const auto*d=GetNativeSourceZombieData(z);
 return IsNativeSourceCoin932_41(p)&&z&&!z->mDead&&d&&!d->beforeDying&&d->health>0&&!z->mMindControlled&&z->mBoard==p->mBoard&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&
 GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z))&&(z->mRow==p->mRow||d->kind==44||d->kind==46);}
bool GetNativeSourceCoin932Rect41(const Projectile*p,int&x,int&y,int&w,int&h){std::array<MiasmaPoint41,4>b;if(!IsNativeSourceCoin932_41(p)||!GoldTorch932Native41::Box(p,b))return false;
 float lx=b[0].x,hx=lx,ly=b[0].y,hy=ly;for(unsigned i=1;i<4;++i){lx=(std::min)(lx,b[i].x);hx=(std::max)(hx,b[i].x);ly=(std::min)(ly,b[i].y);hy=(std::max)(hy,b[i].y);}x=int(std::floor(lx));y=int(std::floor(ly));w=int(std::ceil(hx))-x;h=int(std::ceil(hy))-y;return true;}
bool HitNativeSourceCoin932_41(Projectile*p,Zombie*z){using namespace GoldTorch932Native41;
 if(!IsNativeSourceCoin932_41(p))return false;if(!Host(p)||p->mDead||!NativeSourceCoin932Target41(p,z))return true;
 const auto shot=*GetNativeProjectileData(p);if(!CanApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,-1,false)||!NativeSourceCardUI41World(p->mBoard))return true;
 ShotKey key(p);const uint32_t zuid=key.board->mZombies.DataArrayGetID(z),token=GetNativeSourceZombieData(z)->instanceToken;
 if(!RememberFusionRollingHit(GetNativeContext(key.board)->rollingHits,key.uid,zuid))return true;
 // Source creates PS67/44 first (cosmetic deferred), then GetMoney, then typed0.
 (void)CreditNativeSourceMoney41(key.board,shot.kind==98?10.f:30.f);if(!key.World()||!(p=key.Get()))return true;
 z=key.board->mZombies.DataArrayTryToGet(zuid);const auto*zd=GetNativeSourceZombieData(z);if(!zd||zd->instanceToken!=token)return true;
 (void)ApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,-1,false);if(!key.World())return true;Sound(key,zuid,token);if((p=key.Get()))p->Die();return true;
}
bool CollideNativeSourceCoin932_41(Projectile*p){using namespace GoldTorch932Native41;
 if(!IsNativeSourceCoin932_41(p))return false;if(!Host(p)||p->mDead||p->mBoard->mPaused)return true;ShotKey key(p);std::array<MiasmaPoint41,4>b;if(!Box(p,b))return true;
 std::vector<uint32_t>ids;Zombie*z=nullptr;while(key.board->IterateZombies(z))if(NativeSourceCoin932Target41(p,z))ids.push_back(key.board->mZombies.DataArrayGetID(z));
 for(auto uid:ids){if(!(p=key.Get()))return true;z=key.board->mZombies.DataArrayTryToGet(uid);if(!NativeSourceCoin932Target41(p,z))continue;
  std::array<MiasmaPoint41,8>npc{};uint8_t n=0;bool enabled=false;const auto*c=GetNativeContext(key.board);
  if(c&&c->zombieVisuals&&c->zombieVisuals->MiasmaRootCollider41(z,npc,n,enabled,true)&&enabled&&n>=3&&SourceMine41PolygonsTouch({b.data(),b.size()},{npc.data(),n}))return HitNativeSourceCoin932_41(p,z);
 }return true;
}
