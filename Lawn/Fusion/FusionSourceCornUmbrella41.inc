// Actual CornUmbrella and SmallUmbrella callbacks over shared Plant/Graph41.
struct SourceCornUmbrellaHost41 {
 NativePlant41Key key;
 bool locked=false,lightRegistered=false,retired=false;
 uint64_t doomFlights=0;
 int retainedRow=0;
 std::vector<NativePoisonRecipient41> lightTargets;
};
namespace SourceCornUmbrellaNative41 {
Plant* Allocated(const NativePlant41Key&key)
{NativePlant41Facts facts;return TryReadNativePlant41(key,facts)?key.board->mPlants.DataArrayTryToGet(key.fullUid):nullptr;}
std::shared_ptr<SourceCornUmbrellaHost41> State(const Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return {};
 auto*c=GetNativeContext(key.board);const auto it=c->sourceCornUmbrella41.find(key.fullUid);
 if(it==c->sourceCornUmbrella41.end()||!it->second)return {};
 const auto&k=it->second->key;return k.instanceToken==key.instanceToken&&k.epoch==key.epoch&&k.lifetimeSerial==key.lifetimeSerial?it->second:nullptr;
}
bool Damage(const NativePlant41Key&key,int&raw)
{auto*p=Allocated(key);const auto*d=GetNativePlantData(p);if(!d||!NativePlantSourceAttack41Valid(*d))return false;raw=d->sourceAttack41.damage;return true;}
bool Playing(const Plant*p)
{return p&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mNetGhost&&!p->mApp->NetIsClient()&&!p->mBoard->mPaused&&p->mApp->mGameScene==SCENE_PLAYING&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
bool Active(const Plant*p)
{return p&&!p->mDead&&p->mIsOnBoard&&p->mPlantHealth>0&&!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p)&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;}
bool Land(const Zombie*z)
{return GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z));}
bool Shadow(const Plant*p,float&x,float&y)
{return GetNativeSourcePlantNodePoint(p,"Shadow",x,y);}
bool Shadow(Zombie*z,float&x,float&y)
{return GetNativeSourceZombie269NodePoint(z,"Shadow",x,y);}
bool Layer(Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return d&&d->collisionLayer41==MiasmaSourceLayer41::Zombie;}
bool CircleAt(Plant*p,Zombie*z,float radius,bool raised)
{
 float x=0,y=0;std::array<MiasmaPoint41,8> polygon{};uint8_t n=0;bool enabled=false;
 if(!Shadow(p,x,y)||!QueryNativeSourceRawRootCollider41(z,polygon,n,enabled)||!enabled||n<3)return false;
 const float py=float(GetNativeFusionPixelsY(p->mBoard));if(raised)y-=.5f*py;
 for(unsigned i=0;i<n;++i){polygon[i].x=(polygon[i].x-x)/kFusionBasePixelsX;polygon[i].y=(polygon[i].y-y)/py;}
 bool hit=false;return TryMiasmaCirclePolygon41(0,0,radius,{polygon.data(),n},hit)&&hit;
}
bool RootTouches(Plant*p,Zombie*z)
{
 std::array<MiasmaPoint41,8> polygon{};uint8_t n=0;bool enabled=false;std::array<float,6> matrix{};
 if(!QueryNativeSourceRawRootCollider41(z,polygon,n,enabled)||!enabled||n<3||!GetNativeSourcePlantNodeTransform(p,"",matrix))return false;
 const auto touch=[&](float x,float y,float w,float h){std::array<MiasmaPoint41,4> box{{{x-w*.5f,y-h*.5f},{x+w*.5f,y-h*.5f},{x+w*.5f,y+h*.5f},{x-w*.5f,y+h*.5f}}};
  for(auto&v:box){const float a=v.x,b=v.y;v.x=matrix[0]*a+matrix[2]*b+matrix[4];v.y=matrix[1]*a+matrix[3]*b+matrix[5];}return SourceUmbrella41PolygonsTouch(box,{polygon.data(),n});};
 if(GetNativePlantData(p)->kind==1301){for(const auto&b:kSourceSmallUmbrella1301Boxes41)if(touch(b.x,b.y,b.width,b.height))return true;}
 else for(const auto&b:kSourceUmbrella41RootBoxes)if(b.kind==GetNativePlantData(p)->kind&&touch(b.x,b.y,b.width,b.height))return true;
 return false;
}
bool FumeEligible(Plant*p,Zombie*z)
{
 float x=0,y=0,own=0,unused=0;return z&&!z->mDead&&z->mRow==p->mRow&&Land(z)&&Shadow(p,own,unused)&&Shadow(z,x,y)&&x>=own&&x<=own+7*kFusionBasePixelsX;
}
std::vector<NativePoisonRecipient41> Targets(Plant*p,bool fume=false,bool smallRadius=false)
{
 // Capture the source query result first. Every semantic predicate is read
 // again at its actual foreach iteration after earlier synchronous callbacks.
 std::vector<NativePoisonRecipient41> result;std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return result;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!z||!GetNativeSourceZombieData(z))continue;
  if(fume){if(z->mRow!=p->mRow)continue;}
  else if(!Layer(z)||!CircleAt(p,z,smallRadius?1.f:2.f,!smallRadius))continue;
  NativePoisonRecipient41 key;if(CaptureNativePoisonRecipient41(z,key))result.push_back(key);
 }return result;
}
void Trigger(Plant*p,bool block)
{
 auto& t=GetNativePlantData(p)->sourceAttack41.timeline;const auto kind=GetNativePlantData(p)->kind;
 if(kind==1453){if(block)t.shoot2Queued=true;else t.shootQueued=true;}
 else {if(block)t.shootQueued=true;else t.shoot2Queued=true;}
}
void Queue(Plant*p,SourceDelayedAction41Kind kind,int milliseconds)
{
 const auto h=State(p);if(!h)return;SourceDelayedAction41 a;a.kind=kind;a.remaining=float(milliseconds)*.001f;a.ordinal=milliseconds;a.initialNativeTick=p->mBoard->mMainCounter;
 a.epoch=h->key.epoch;a.lifetimeSerial=h->key.lifetimeSerial;a.ownerFullUid=h->key.fullUid;a.ownerToken=h->key.instanceToken;a.ownerNetId=p->mNetId;a.capturedReport=h->key.kind;
 GetNativeContext(p->mBoard)->sourceDelayedActions41.push_back(a);
}
bool FumeScan(Plant*p)
{
 const auto targets=Targets(p,true);for(const auto&key:targets)if(auto*z=ResolveNativePoisonRecipient41(key);FumeEligible(p,z))Trigger(p,false);
 const float factor=GetNativeSourceAttributeSpeedFactor41(p);
 // UniTask.Delay captures the integer milliseconds once per iteration.
 if(std::isfinite(factor)&&factor>0){const float ms=1500.f/factor;if(ms>=1&&ms<2147483648.f)Queue(p,SourceDelayedAction41Kind::UmbrellaFumeScan41,int(ms));}
 return true;
}
bool FumeHit(Plant*p)
{
 const auto h=State(p);if(!h)return false;const auto targets=Targets(p,true);bool hit=false;
 for(const auto&key:targets){p=Allocated(h->key);if(!p)return true;auto*z=ResolveNativePoisonRecipient41(key);if(!FumeEligible(p,z))continue;
  int raw=0;if(!Damage(h->key,raw))return false;raw=int(uint32_t(raw)+uint32_t(GetNativePlantData(p)->sourceAttributeCount41));
  if(!ApplyNativeSourceTypedDamage41(z,14,raw,1453,true))return false;hit=true;
 }if((p=Allocated(h->key)))GetNativePlantData(p)->sourceAttributeCount41=0;
 if(hit&&h->key.app->mBoard==h->key.board)LawnNet::NetPlaySourceSound284(h->key.app,uint16_t(Sexy::Rand(3)),.5f,1.f);return true;
}
bool SmallBlock(Plant*p)
{
 const auto h=State(p);if(!h)return false;const auto targets=Targets(p,false,true);bool die=false;
 LawnNet::NetPlaySourceSound284(p->mApp,106,.5f,1.f);
 for(const auto&key:targets){p=Allocated(h->key);if(!p)return true;auto*z=ResolveNativePoisonRecipient41(key);const auto*zd=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!zd||z->mMindControlled||zd->beforeDying||z->mRow!=p->mRow||FusionSourceZombieIsDriver313(zd->kind)||!Land(z))continue;
  const bool pot=GetNativeDefenderPotKind(p)==1133;if(!ApplyNativeSourceKnockBackAllocated41(key,pot?3.f:2.f))return false;
  if(auto*z=ResolveNativePoisonRecipient41(key)){const auto*a=GetNativeZombieActionData(z);if(!a||!a->jalaedOnDeath)die=true;}}
 if((p=Allocated(h->key))){if(die)p->Die(0);else ApplyNativeSourcePlantDamage(p,50,0);}
 if((p=Allocated(h->key)))GetNativePlantData(p)->batchMode=0;return true;
}
bool BlockZombies(Plant*p)
{
 const auto h=State(p);if(!h)return false;const auto targets=Targets(p);int count=0;
 for(const auto&key:targets){p=Allocated(h->key);if(!p)return true;auto*z=ResolveNativePoisonRecipient41(key);
  if(!z||z->mDead||z->mRow!=p->mRow||!FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,false)||FusionSourceZombieIsDriver313(key.kind))continue;
  bool pot=GetNativeDefenderPotKind(p)==1133;
  if(h->key.kind==1207){
   if(!ApplyNativeSourceKnockBackAllocated41(key,pot?3.f:2.f))return false;z=ResolveNativePoisonRecipient41(key);p=Allocated(h->key);if(!z||!p)continue;
   float x=0,y=0;int raw=0;if(NativeSourceDeathIgnoresGarlic313(z)||!QueryNativeSourceZombieColliderCenter41(z,x,y)||!Damage(h->key,raw)||
      !ApplyNativeSourceCherry269ExplosionAt(h->key.board,x,y,z->mRow,2,1207,raw))return false;
  }else if(h->key.kind==1455){
   if(!ApplyNativeSourceKnockBackAllocated41(key,pot?3.f:2.f)||!SetNativeSourceEmberedAllocated41(key,false))return false;
  }else{
   int raw=40;if(h->key.kind==1453&&!Damage(h->key,raw))return false;
   if(!ApplyNativeSourceTypedDamage41(z,4,raw,h->key.kind,false))return false;
   p=Allocated(h->key);if(!p)return true;pot=GetNativeDefenderPotKind(p)==1133;
   if(!ApplyNativeSourceKnockBackAllocated41(key,pot?3.f:2.f))return false;
   if(h->key.kind==1453&&(p=Allocated(h->key))){if(!Damage(h->key,raw))return false;auto&bank=GetNativePlantData(p)->sourceAttributeCount41;bank=int(uint32_t(bank)+uint32_t(raw));}
  }
  ++count;z=ResolveNativePoisonRecipient41(key);
  // CornUmbrella's own loop calls the virtual Pogo tail after BlockEffect.
  if(z&&(key.kind==32||key.kind==34||key.kind==209))(void)NativeHeavyZombie313BActorLoseObject(z,0);
 }
 if(h->key.kind==1453)h->locked=true;
 if(count&&(p=Allocated(h->key))){const int raw=count==1?100:count<5?150:250;ApplyNativeSourcePlantDamage(p,h->key.kind==1453?raw*10:raw,0);}
 if(h->key.kind==1453)h->locked=false;
 return true;
}
std::vector<NativePoisonRecipient41> IceTargets(Plant*p)
{
 struct Ranked {NativePoisonRecipient41 key;double distance;};std::vector<Ranked> ranked;
 float ox=0,oy=0;if(!Shadow(p,ox,oy))return {};std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return {};
 const double vision=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX,py=GetNativeFusionPixelsY(p->mBoard);
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);float x=0,y=0;
  if(!z||!d||z->mDead||z->mMindControlled||d->beforeDying||std::abs(z->mRow-p->mRow)>1||GetNativeFusionZombieStatus(z)==1||
     !(Land(z)||GetNativeFusionZombieStatus(z)==10)||!Shadow(z,x,y)||x>=vision)continue;
  NativePoisonRecipient41 key;if(!CaptureNativePoisonRecipient41(z,key))continue;const double dx=(x-ox)/kFusionBasePixelsX,dy=(y-oy)/py;ranked.push_back({key,dx*dx+dy*dy});
 }
 std::stable_sort(ranked.begin(),ranked.end(),[](const Ranked&a,const Ranked&b){return a.distance<b.distance;});
 std::vector<NativePoisonRecipient41> out;const size_t maximum=GetNativePlantData(p)->batchMode==25?1:6;
 for(size_t i=0;i<ranked.size()&&i<maximum;++i)out.push_back(ranked[i].key);return out;
}
bool UpdateIce(Plant*p)
{
 const auto h=State(p);if(!h)return false;auto*d=GetNativePlantData(p);
 // Plant.PlantShootUpdate resets first, then invokes its real Shootable.
 if(d->sourceAttack41.countdown<0){d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.9f,1.1f);
  bool shootable=!IceTargets(p).empty();if(!shootable){Zombie*z=nullptr;while(p->mBoard->IterateZombies(z)){const auto*s=GetNativeSourceZombieData(z);if(z&&!z->mDead&&s&&(s->kind==44||s->kind==46)&&GetNativeFusionZombieStatus(z)!=21){shootable=true;break;}}
   if(!shootable)shootable=NativeGoldMagnet269CanTrigger(p);}
  if(shootable)Trigger(p,false);
 }
 // LightUpdate replaces the dictionary with only the currently selected keys.
 // Its float values affect only closed Travel22; ordinary AnimShoot reads keys.
 h->lightTargets=IceTargets(p);return true;
}
bool ShootIce(Plant*p)
{
 const auto h=State(p);if(!h)return false;const auto targets=IceTargets(p);const bool hot=GetNativePlantData(p)->batchMode==25;
 if(!targets.empty()){
  int raw=0,light=0;if(!Damage(h->key,raw)||!GetNativeSourcePlantLight31641(p,light))return false;
  raw=int(uint32_t(raw)+uint32_t(20)*uint32_t((std::min)(light,10)));if(hot)raw=int(uint32_t(raw)*6u);
  for(const auto&key:targets){p=Allocated(h->key);if(!p)return true;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"leaves/head/fightball_1",x,y))return false;
   x+=RandRangeFloat(-.1f,.1f)*float(kFusionBasePixelsX);y-=RandRangeFloat(-.1f,.1f)*float(GetNativeFusionPixelsY(h->key.board));
   auto*q=CreateNativeSourceTrack41(p,hot?198:34,p->mRow,raw,x,y,0,3);if(!q)return false;
   if(auto*z=ResolveNativePoisonRecipient41(key))q->mTargetZombieID=h->key.board->ZombieGetID(z);
   GetNativeProjectileData(q)->sourceTrackSpeed41=RandRangeFloat(9.f,10.f);
  }LawnNet::NetPlaySourceSound284(h->key.app,68,.5f,1.f);
 }
 p=Allocated(h->key);if(!p)return true;auto*d=GetNativePlantData(p);
 if(d->batchMode){d->sourceAttributeCount41-=2;if(d->sourceAttributeCount41<=0)d->batchMode=0;}
 else if(++d->sourceAttributeCount41>=40)d->batchMode=25;
 // All ordinary status combinations call SetCold5 on the previous LightUpdate keys.
 const auto cached=h->lightTargets;for(const auto&key:cached)if(ResolveNativePoisonRecipient41(key))if(!ApplyNativeColdSlowAllocated41(key,500,0))return false;
 return true;
}
float LandY(Board*b,float x,int row)
{
 const float py=float(GetNativeFusionPixelsY(b));float y=float(b->GridToPixelY(0,0)+50+row*(b->StageHasRoof()||GetNativeFusionRowCount(b)==6?85:100));
 const float sx=(x-float(b->GetCellCenterX(0,0)))/float(kFusionBasePixelsX)-4.8f;if(b->StageHasRoof()&&sx<=1.5f)y-=(sx*.22f-.33f)*py;return y;
}
Projectile* SpawnDoom(Board*b,int row,float x,float y,int raw,int report)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||raw<0||row<0||row>=GetNativeFusionRowCount(b)||
    b->mProjectiles.mSize>=b->mProjectiles.mMaxSize||!EnsureNativeProjectileVisuals(b,152))return nullptr;
 NativeProjectileData shot;shot.kind=152;shot.damage=raw;if(!PrepareNativeProjectileSource41(shot,report,8)||!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,MOTION_LOBBED))return nullptr;
 auto*q=b->AddProjectile(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,3),row,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=MOTION_LOBBED;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=0;q->mVelX=q->mVelY=0;q->mRotation=q->mRotationSpeed=0;q->mShadowY=LandY(b,x,row);
 if(!AttachNativeProjectile(b,q,shot)){q->Die();return nullptr;}return q;
}
bool Throw(Projectile*p,float targetX,float targetY,float vx,float vy,float seconds)
{
 FusionLobberLaunch launch;if(!TryMakeFusionLobberVelocityLaunch({p->mPosX+20,p->mPosY+20},{targetX,targetY},{vx,vy},seconds,nullptr,launch,GetNativeFusionPixelsY(p->mBoard)))return false;
 p->mVelX=float(launch.velocityX);p->mVelY=float(launch.velocityY);p->mAccZ=float(launch.accelerationY);return true;
}
bool ShootDoom(Plant*p)
{
 const auto h=State(p);if(!h)return false;float x=0,y=0;int raw=0;if(!GetNativeSourcePlantNodePoint(p,"leaves/mushroom",x,y)||!Damage(h->key,raw))return false;
 auto*q=SpawnDoom(h->key.board,p->mRow,x,y,raw,1455);if(!q)return false;
 const float tx=float(h->key.board->GetCellCenterX(h->key.board->GetColumnCount()-1,q->mRow));
 if(!Throw(q,tx,LandY(h->key.board,tx,q->mRow),0,0,1.5f)){q->Die();return false;}
 SourceDelayedAction41 a;a.kind=SourceDelayedAction41Kind::UmbrellaDoomFlight41;a.remaining=.01f;a.initialNativeTick=h->key.board->mMainCounter;
 a.epoch=h->key.epoch;a.lifetimeSerial=h->key.lifetimeSerial;a.ownerFullUid=h->key.fullUid;a.ownerToken=h->key.instanceToken;a.ownerNetId=p->mNetId;a.capturedReport=1455;
 a.targetFullUid=h->key.board->mProjectiles.DataArrayGetID(q);a.targetNetId=q->mNetId;a.targetKind=152;
 GetNativeContext(h->key.board)->sourceDelayedActions41.push_back(a);++h->doomFlights;return true;
}
bool DoomTarget(const Projectile*p,Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);int team=0;if(!z||z->mDead||!d||!Layer(z)||!TryReadNativeZombieTeam41(z,team)||team!=1||GetNativeFusionZombieHealth(z)<=0)return false;
 return (z->mRow==p->mRow||d->kind==44||d->kind==46)&&(Land(z)||GetNativeFusionZombieStatus(z)==7);
}
bool DoomTouch(Projectile*p,Zombie*z)
{
 std::array<MiasmaPoint41,8> polygon{};uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,polygon,n,enabled)||!enabled||n<3)return false;
 // Actual root Box4x4 at uniform.2; Bullet.Update does not rotate this root.
 const float x=p->mPosX+20,y=p->mPosY+20,w=.4f*float(kFusionBasePixelsX),h=.4f*float(GetNativeFusionPixelsY(p->mBoard));
 std::array<MiasmaPoint41,4> box{{{x-w,y-h},{x+w,y-h},{x+w,y+h},{x-w,y+h}}};return SourceUmbrella41PolygonsTouch(box,{polygon.data(),n});
}
void FinishDoom(const std::shared_ptr<SourceCornUmbrellaHost41>&h)
{if(h->doomFlights)--h->doomFlights;const auto&k=h->key;if(h->retired&&!h->doomFlights&&k.app->mBoard==k.board&&GetNativeContextLifetimeSerial41(k.board)==k.lifetimeSerial)GetNativeContext(k.board)->sourceCornUmbrella41.erase(k.fullUid);}
void ResumeDoom(Board*b,const SourceDelayedAction41&old)
{
 auto*c=GetNativeContext(b);auto it=c->sourceCornUmbrella41.find(old.ownerFullUid);if(it==c->sourceCornUmbrella41.end()||!it->second)return;
 const auto h=it->second;const auto&key=h->key;if(key.instanceToken!=old.ownerToken||key.epoch!=old.epoch||key.lifetimeSerial!=old.lifetimeSerial)return;
 auto*q=b->mProjectiles.DataArrayTryToGet(old.targetFullUid);const auto*d=GetNativeProjectileData(q);if(!q||q->mDead||q->mNetId!=old.targetNetId||!d||!d->sourceRevision41||d->kind!=152){FinishDoom(h);return;}
 if(q->mVelY<0){auto a=old;a.remaining=.01f;a.initialNativeTick=b->mMainCounter;c->sourceDelayedActions41.push_back(a);return;}
 // Source polls velocity.y, splits at the apex, and Die precedes field reads.
 q->Die();const float x=q->mPosX+20,y=q->mPosY+20;const int row=q->mRow,raw=GetNativeProjectileData(q)->damage,report=GetNativeProjectileData(q)->sourceFromType41;
 if(auto*p=Allocated(key))h->retainedRow=p->mRow;FinishDoom(h);
 std::vector<NativePoisonRecipient41> targets;std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(b,order))return;
 for(auto uid:order){auto*z=b->mZombies.DataArrayTryToGet(uid);const auto*a=GetNativeZombieActionData(z);
  if(!z||z->mDead||z->mRow!=h->retainedRow||!SourceSquash41SearchStatus(GetNativeFusionZombieStatus(z))||!a||!a->sourceEmberActive41)continue;
  NativePoisonRecipient41 target;if(CaptureNativePoisonRecipient41(z,target))targets.push_back(target);}
 for(const auto&target:targets){if(key.app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=key.lifetimeSerial)return;auto*z=ResolveNativePoisonRecipient41(target);if(!z)continue;
  float tx=0,ty=0,vx=0,vy=0;if(target.kind==44||target.kind==46){tx=float(b->GetCellCenterX(b->GetColumnCount()-1,row));ty=LandY(b,tx,row);}
  else if(!QueryNativeSourceZombieColliderPosition41(z,tx,ty)||!QueryNativeSourceZombieKinematics41(z,vx,vy))continue;
  auto*child=SpawnDoom(b,row,x,y,raw,report);if(!child)return;
  const double distance=std::hypot((tx-x)/kFusionBasePixelsX,(ty-y)/GetNativeFusionPixelsY(b));
  if(!Throw(child,tx,ty,vx,vy,(target.kind==44||target.kind==46)?.5f:distance<1.5?.1f:.5f)){child->Die();return;}
 }
}
bool Attribute(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;
 if(key.kind==1301){Plant*child=nullptr;const auto result=TryCreateNativeSourceSetPlant41(key.board,p->mPlantCol,p->mRow,1301,child);
  if(result==NativeSourceExistingPlacement41Result::Unavailable)return false;
  if((p=ResolveNativeAttributePlant41(key))){auto&c=GetNativePlantData(p)->sourceAttribute41;SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(c,30.f,next))return false;c=next;}}
 return true;
}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 const auto h=State(p);if(!h)return false;
 if(event==FusionSourceGraph313Event::PlantSmallAnimBlock41)return SmallBlock(p);
 if(event==FusionSourceGraph313Event::PlantAnimShoot41){
  if(h->key.kind==1453){LawnNet::NetPlaySourceSound284(p->mApp,58,.5f,1.f);Queue(p,SourceDelayedAction41Kind::UmbrellaFumeHit41,100);return true;}
  return ShootIce(p);
 }
 auto&pose=GetNativeContext(p->mBoard)->umbrellaPoses[h->key.fullUid];pose.plantGeneration=h->key.fullUid;
 if(event==FusionSourceGraph313Event::PlantBlockStart41){ApplyNativeUmbrellaPoseEvent(p,pose,FusionUmbrellaPoseEvent::BlockStart);if(h->key.kind==1455)return ShootDoom(p);}
 else if(event==FusionSourceGraph313Event::PlantBlockOver41)ApplyNativeUmbrellaPoseEvent(p,pose,FusionUmbrellaPoseEvent::BlockOver);
 else if(event==FusionSourceGraph313Event::PlantAllBlockOver41)ApplyNativeUmbrellaPoseEvent(p,pose,FusionUmbrellaPoseEvent::AllBlockOver);
 return true;
}
}
bool ScanNativeSourceCornUmbrellaParentContact41(Plant*p,bool(*effect)(Plant*,Zombie*),void(*trigger)(Plant*))
{
 using namespace SourceCornUmbrellaNative41;NativePlant41Key owner;
 if(!effect||!trigger||!TryBindNativePlant41(p,owner))return false;
 if(p->mBoard->mMainCounter&1)return true; // Actual OnTriggerStay2D physics50Hz.
 if(NativeSourcePlantAnimatorStopped36341(p)||GetNativePlantData(p)->sourceAttribute41.remaining>0)return true;
 std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(owner.board,order))return false;bool touched=false;
 for(auto uid:order){auto*z=owner.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!d||d->beforeDying||z->mRow!=p->mRow||!FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,false)||FusionSourceZombieIsDriver313(d->kind))continue;
  std::array<MiasmaPoint41,8>poly{};uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,poly,n,enabled))return false;if(!enabled||n<3)continue;
  for(const auto&b:boxes){if(!b.enabled||!b.nodeActive)continue;std::array<MiasmaPoint41,4>box;for(unsigned i=0;i<4;++i)box[i]={b.corners[i][0],b.corners[i][1]};if(SourceUmbrella41PolygonsTouch(box,{poly.data(),n})){touched=true;break;}}
  if(touched)break;
 }
 if(!touched)return true;trigger(p);SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(GetNativePlantData(p)->sourceAttribute41,1.f,next))return false;GetNativePlantData(p)->sourceAttribute41=next;
 LawnNet::NetPlaySourceSound284(p->mApp,106,.5f,1.f);(void)SetNativeSourcePlantFlashCountDown41(p,.2f);
 const auto targets=Targets(p);int count=0;
 for(const auto&key:targets){p=Allocated(owner);if(!p)return true;auto*z=ResolveNativePoisonRecipient41(key);
  if(!z||z->mDead||z->mRow!=p->mRow||!FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,false)||FusionSourceZombieIsDriver313(key.kind))continue;
  if(!effect(p,z))return false;++count;p=Allocated(owner);if(!p)return true;z=ResolveNativePoisonRecipient41(key);
  if(z&&(key.kind==32||key.kind==34||key.kind==209))(void)NativeHeavyZombie313BActorLoseObject(z,0);
 }
 if(count&&(p=Allocated(owner)))ApplyNativeSourcePlantDamage(p,count==1?100:count<5?150:250,0);return true;
}
bool IsNativeSourceCornUmbrella41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceCornUmbrella41Kind(d->kind);}
bool ReadNativeSourceCornUmbrellaSide41(const Plant*p,SourceAttackTimeline41&t,uint32_t&events)
{const auto*d=GetNativePlantData(p);if(!d)return false;t=d->sourceCornUmbrellaLayer41.timeline;events=d->sourceCornUmbrellaLayer41.events;t.shootQueued=d->sourceAttack41.timeline.shootQueued;t.shoot2Queued=d->sourceAttack41.timeline.shoot2Queued;return true;}
bool WriteNativeSourceCornUmbrellaSide41(Plant*p,const SourceAttackTimeline41&t,uint32_t events)
{auto*d=GetNativePlantData(p);if(!d)return false;d->sourceCornUmbrellaLayer41={t,events};d->sourceCornUmbrellaLayer41.timeline.shootQueued=d->sourceCornUmbrellaLayer41.timeline.shoot2Queued=false;return true;}
bool InitializeNativeSourceCornUmbrella41(Plant*p)
{
 using namespace SourceCornUmbrellaNative41;if(!IsNativeSourceCornUmbrella41(p)||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mNetGhost||p->mApp->NetIsClient()||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(key.kind);if(!def||!def->hasStats)return false;
 const float speed=RandRangeFloat(.9f,1.1f),countdown=def->attackIntervalSeconds*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,key.kind==975?SourcePlantAttack41Policy::PlainPlant:SourcePlantAttack41Policy::DamageOnly,countdown))return false;
 d=GetNativePlantData(p);d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->sourceCornUmbrellaLayer41={};if(SourceCornUmbrella41SecondLayerKind(key.kind)){d->sourceCornUmbrellaLayer41.timeline.ready=true;d->sourceCornUmbrellaLayer41.timeline.phase=SourceAttackPhase41::ShooterEmpty;}
 d->batchMode=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->damageStage=0;d->sourceAttributeCount41=0;d->shootSeconds=-1;d->idleSeconds=0;d->animationSpeed=speed;
 d->sourceAttribute41={};d->sourceAttribute41.ready=true;d->sourceAttribute41.remaining=key.kind==1301?30.f:0.f;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);
 auto h=std::make_shared<SourceCornUmbrellaHost41>();h->key=key;h->retainedRow=p->mRow;h->lightRegistered=key.kind==975;GetNativeContext(key.board)->sourceCornUmbrella41[key.fullUid]=h;
 if(key.kind==975){if(!InitializeNativeSourcePlantLight31641(p))return false;LawnNet::NetPlaySourceSound284(p->mApp,85,.5f,1.f);}
 if(key.kind==1453)return FumeScan(p);return true;
}
bool UpdateNativeSourceCornUmbrella41(Plant*p)
{
 using namespace SourceCornUmbrellaNative41;if(!IsNativeSourceCornUmbrella41(p))return false;if(!Playing(p)||p->mDead)return true;const auto h=State(p);if(!h)return true;
 h->retainedRow=p->mRow;if(AdvanceNativeAttributeClock41(p,.01f,Attribute)!=NativeAttributeStep41Result::Advanced)return true;
 if(!(p=ResolveNativeAttributePlant41(h->key)))return true;auto*d=GetNativePlantData(p);const bool active=Active(p);
 if(h->key.kind==975){(void)StepNativeSourceAttack41(p,.01f,1.f,active);if(!(p=ResolveNativeAttributePlant41(h->key)))return true;d=GetNativePlantData(p);if(active&&!UpdateIce(p))return true;}
 if(d->animationSpeed>0&&!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished){
  std::vector<uint32_t> order;if(GetNativeSourceZombieBirthOrder313(h->key.board,order))for(auto uid:order){auto*z=h->key.board->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);
   if(!z||!zd||!Layer(z)||zd->beforeDying||z->mRow!=p->mRow)continue;const int status=GetNativeFusionZombieStatus(z);
   const bool smallUmbrella=h->key.kind==1301;if(smallUmbrella?(d->batchMode!=0||z->mMindControlled||!Land(z)||status==22):
     (d->sourceAttribute41.remaining>0||!FusionPlantSearchUniqueZombieAllowed(status,z->mMindControlled,false)||FusionSourceZombieIsDriver313(zd->kind)))continue;
   if(!RootTouches(p,z))continue;Trigger(p,true);
   if(smallUmbrella)d->batchMode=25;else {SourceAttributeClock41 next;if(TryAssignSourceAttributeCountdown41(d->sourceAttribute41,1.f,next))d->sourceAttribute41=next;
    LawnNet::NetPlaySourceSound284(p->mApp,106,.5f,1.f);if(!BlockZombies(p))return true;}
   break;
  }
 }
 if(!(p=ResolveNativeAttributePlant41(h->key)))return true;d=GetNativePlantData(p);d->idleSeconds+=.01f;
 if(!NativePlantDisabled363(p)&&d->animationSpeed>0){
  const SourcePlantGraph41Profile*profiles[]={FindSourceCornUmbrella41Profile(h->key.kind),FindSourceCornUmbrella41Profile(h->key.kind,true)};
  const bool second[]={SourceCornUmbrella41SecondLayerKind(h->key.kind),SourceCornUmbrella41SecondLayerKind(h->key.kind)};
  if(profiles[1])(void)AdvanceNativeSourcePlantGraphs41(h->key,profiles,2,.01f,second,Event);
  else (void)AdvanceNativeSourcePlantGraph41(h->key,*profiles[0],.01f,false,Event);
 }return true;
}
void PrefixNativeSourceUmbrellaFumeDamage41(Plant*p,int&raw)
{
 if(!IsNativeSourceCornUmbrella41(p)||GetNativePlantData(p)->kind!=1453)return;const auto h=SourceCornUmbrellaNative41::State(p);if(!h)return;
 if(!h->locked){auto&bank=GetNativePlantData(p)->sourceAttributeCount41;bank=int(uint32_t(bank)+uint32_t((std::min)(raw/2,p->mPlantMaxHealth)));}
 raw=(std::max)(1,int(float(raw)*.1f));
}
void NativeSourceCornUmbrellaRemoving41(Plant*p)
{if(const auto h=SourceCornUmbrellaNative41::State(p)){h->lightRegistered=false;h->retainedRow=p->mRow;h->retired=true;if(h->key.kind!=1455||!h->doomFlights)GetNativeContext(h->key.board)->sourceCornUmbrella41.erase(h->key.fullUid);}}
bool NativeSourceCornUmbrellaGridMoved41(Plant*p,int originalColumn,int originalRow)
{
 const auto h=SourceCornUmbrellaNative41::State(p);if(!h||h->key.kind!=975||!h->lightRegistered||
  !p->mBoard->IsValidGridCell(originalColumn,originalRow)||!p->mBoard->IsValidGridCell(p->mPlantCol,p->mRow))return false;
 // AdjustLightLevel has no callbacks. The current-cell projector commits the
 // same old square -1/new square +1; cached316 is written only by Update.
 return true;
}
int GetNativeSourceIceUmbrellaLight41(const Plant*p)
{
 if(!p||!p->mBoard)return 0;int result=0;Plant*other=nullptr;while(p->mBoard->IteratePlants(other)){
  const auto*d=GetNativePlantData(other);if(!d||d->kind!=975||other->mDead||!other->mIsOnBoard||!FusionUsesSource41Plant(975))continue;
  const auto h=SourceCornUmbrellaNative41::State(other);const bool registered=(other->mNetGhost||other->mApp->NetIsClient())?d->sourceAttack41.timeline.ready:h&&h->lightRegistered;
  if(registered&&std::abs(p->mPlantCol-other->mPlantCol)<=1&&std::abs(p->mRow-other->mRow)<=1)++result;
 }return result;
}
void TriggerNativeSourceCornUmbrellaBlock41(Plant*p)
{if(IsNativeSourceCornUmbrella41(p)&&GetNativePlantData(p)->kind!=1301)SourceCornUmbrellaNative41::Trigger(p,true);}
void NativeSourceCornUmbrellaBlock41(Plant*p,Projectile*bullet,bool start)
{
 if(!IsNativeSourceCornUmbrella41(p)||GetNativePlantData(p)->kind==1301)return;const auto h=SourceCornUmbrellaNative41::State(p);if(!h)return;
 const auto*shot=GetNativeProjectileData(bullet);if(!shot)return;const int damage=shot->damage,bulletKind=shot->kind;const auto kind=h->key.kind;
 if(kind==1207)bullet->mShadowY=bullet->mPosY+20; // Own Block uses floatingY as landY before DelayBlock.
 if(start)SourceCornUmbrellaNative41::Trigger(p,true);
 if(kind!=1207&&(bulletKind==3||bulletKind==233))ApplyNativeSourcePlantDamage(p,100,0);
 if(kind==1453&&(p=SourceCornUmbrellaNative41::Allocated(h->key))){auto&bank=GetNativePlantData(p)->sourceAttributeCount41;bank=int(uint32_t(bank)+uint32_t(damage));}
}
bool GetNativeSourceCornUmbrellaPose41(const Plant*p,SourceAttackTimelinePose41&out,bool secondary)
{
 const auto*d=GetNativePlantData(p);if(!IsNativeSourceCornUmbrella41(p))return false;const auto*profile=FindSourceCornUmbrella41Profile(d->kind,secondary);if(!profile)return false;
 const auto&t=secondary?d->sourceCornUmbrellaLayer41.timeline:d->sourceAttack41.timeline;const auto marks=secondary?d->sourceCornUmbrellaLayer41.events:d->batchShotCount;
 if(!t.ready||!SourcePlantGraph41TimelineValid(*profile,t,marks,SourceCornUmbrella41SecondLayerKind(d->kind)))return false;
 FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,*profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&clip=profile->graph->states[SourcePlantGraph41Index(*profile,phase)];name=clip.nullMotion?nullptr:clip.nativeTrack;
  const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));time=name&&rate>0?float((double(loops)*clip.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
void ResumeNativeSourceCornUmbrella41(Board*b,const SourceDelayedAction41&a)
{
 if(!b||a.lifetimeSerial!=GetNativeContextLifetimeSerial41(b)||!GetNativeContext(b)||a.epoch!=GetNativeContext(b)->epoch)return;
 auto*p=b->mPlants.DataArrayTryToGet(a.ownerFullUid);const auto*d=GetNativePlantData(p);
 if(a.kind==SourceDelayedAction41Kind::UmbrellaDoomFlight41){SourceCornUmbrellaNative41::ResumeDoom(b,a);return;}
 if(!p||p->mDead||p->mNetId!=a.ownerNetId||!d||d->instanceToken!=a.ownerToken||d->kind!=1453)return;
 if(a.kind==SourceDelayedAction41Kind::UmbrellaFumeScan41)(void)SourceCornUmbrellaNative41::FumeScan(p);
 else (void)SourceCornUmbrellaNative41::FumeHit(p);
}
Projectile* EmitNativeSourceDoomThrow152_41(Board*b,int row,const FusionLobberLaunch&launch,int raw,int report,const Plant*emitter)
{
 if(!std::isfinite(launch.spawn.x+launch.spawn.y+launch.velocityX+launch.velocityY+launch.accelerationY))return nullptr;
 if(report==-1&&emitter&&(!GetNativePlantData(emitter)||GetNativePlantData(emitter)->kind!=1303))return nullptr;
 // Same genuine152 allocation as UmbrellaDoom; each source caller owns its SetSpeed.
 NativeProjectileData shot;shot.kind=152;shot.damage=raw;
 if(!PrepareNativeProjectileSource41(shot,report,8))return nullptr;if(report==-1&&!emitter)shot.sourceCapturedAttack41=true;
 if((emitter&&!MarkNativeSourceCapturedAttack41(shot,emitter))||!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,MOTION_LOBBED))return nullptr;
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||raw<0||row<0||row>=GetNativeFusionRowCount(b)||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize||!EnsureNativeProjectileVisuals(b,152))return nullptr;
 auto*q=b->AddProjectile(int(launch.spawn.x-20),int(launch.spawn.y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,3),row,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=MOTION_LOBBED;q->mPosX=float(launch.spawn.x-20);q->mPosY=float(launch.spawn.y-20);q->mPosZ=q->mVelZ=0;q->mVelX=float(launch.velocityX);q->mVelY=float(launch.velocityY);q->mAccZ=float(launch.accelerationY);q->mRotation=q->mRotationSpeed=0;q->mShadowY=SourceCornUmbrellaNative41::LandY(b,float(launch.spawn.x),row);
 if(!AttachNativeProjectile(b,q,shot)){q->Die();return nullptr;}return q;
}
bool ApplyNativeSourceUmbrellaDoom152Impact41(Projectile*p)
{
 using namespace SourceCornUmbrellaNative41;const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->kind!=152)return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||d->hitLatched||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 auto*b=p->mBoard;auto*app=p->mApp;const auto lifetime=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 const auto uid=b->mProjectiles.DataArrayGetID(p);const auto net=p->mNetId;
 const float x=p->mPosX+20,y=p->mPosY+20;GetNativeProjectileData(p)->hitLatched=true;
 if(d->sourceBulletStatus41==6){const bool applied=ApplyNativeSourceIceDoomNoPit41(b,x,y,p->mRow,d->damage,d->sourceFromType41);
  if(app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==lifetime&&GetNativeContext(b)->epoch==epoch)if(auto*q=b->mProjectiles.DataArrayTryToGet(uid);q&&q->mNetId==net){if(applied)q->Die();else GetNativeProjectileData(q)->hitLatched=false;}return true;}
 // Source PS27 at scale2 is pure presentation and explicitly deferred.
 LawnNet::NetPlaySourceSound284(app,70,.5f,1.f);std::vector<NativePoisonRecipient41> targets;std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(b,order))return true;
 for(auto zid:order){auto*z=b->mZombies.DataArrayTryToGet(zid);if(!z||!Layer(z))continue;
  std::array<MiasmaPoint41,8> polygon{};uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,polygon,n,enabled)||!enabled||n<3)continue;
  for(unsigned i=0;i<n;++i){polygon[i].x=(polygon[i].x-x)/kFusionBasePixelsX;polygon[i].y=(polygon[i].y-y)/GetNativeFusionPixelsY(b);}bool hit=false;
  NativePoisonRecipient41 key;if(TryMiasmaCirclePolygon41(0,0,2,{polygon.data(),n},hit)&&hit&&CaptureNativePoisonRecipient41(z,key))targets.push_back(key);
 }
 for(const auto&key:targets){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=lifetime||GetNativeContext(b)->epoch!=epoch)return true;
  auto*q=b->mProjectiles.DataArrayTryToGet(uid);const auto*shot=GetNativeProjectileData(q);if(!q||q->mNetId!=net||!shot)return true;
  if(auto*z=ResolveNativePoisonRecipient41(key);z&&!z->mMindControlled)(void)ApplyNativeSourceProjectileDamage41(q,z,1,shot->damage,shot->sourceFromType41,false);}
 if(app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==lifetime&&GetNativeContext(b)->epoch==epoch)if(auto*q=b->mProjectiles.DataArrayTryToGet(uid);q&&q->mNetId==net)q->Die();return true;
}
bool UpdateNativeSourceUmbrellaDoom15241(Projectile*p)
{
 using namespace SourceCornUmbrellaNative41;const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->kind!=152)return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!CanApplyNativeFusionGameplay(p->mBoard))return true;
 float age=0;bool expired=false;if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(8,age,expired))return true;
 const float sx=(p->mPosX+20-float(p->mBoard->GetCellCenterX(0,0)))/float(kFusionBasePixelsX)-4.8f;
 if(expired||sx< -12||sx>1.35f*(p->mBoard->GetColumnCount()-1)-4.8f+3.85f){p->Die();return true;}
 p->mRotationSpeed=std::fmod(p->mRotationSpeed-d->sourceTrackSpeed41*30.f*.01f*.017453292f,6.28318530718f);
 if(p->mBoard->mMainCounter&1)return true;const float floor=LandY(p->mBoard,p->mPosX+20,p->mRow),py=float(GetNativeFusionPixelsY(p->mBoard));
 if(p->mPosY+20>floor-.5f*py&&p->mVelY>0)return ApplyNativeSourceUmbrellaDoom152Impact41(p);
 p->mVelY+=p->mAccZ*2;p->mPosX+=p->mVelX*2;p->mPosY+=p->mVelY*2;p->mShadowY=floor;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 std::vector<uint32_t> order;if(GetNativeSourceZombieBirthOrder313(p->mBoard,order))for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(DoomTarget(p,z)&&DoomTouch(p,z)){if(NativeSourceCabbageFume1369HitBlocked41(p,z))continue;NativeSourceThrowHit1369Scope41 cabbageFumeScope41(p,z);return ApplyNativeSourceUmbrellaDoom152Impact41(p);}}return true;
}
