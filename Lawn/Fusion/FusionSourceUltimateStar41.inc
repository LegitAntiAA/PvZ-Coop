bool QueryNativeSourceStarHitFilters41(const Projectile*p,std::span<const uint8_t>&out){
 const auto*d=GetNativeProjectileData(p);const auto*s=GetNativeStar269ProjectileState(p);const auto*c=GetNativeContext(p?p->mBoard:nullptr);
 if(!p||!d||!d->sourceRevision41||!s||!c||c->adventureTeardown||!p->mApp||p->mApp->mBoard!=p->mBoard||!NativeSourceDamage41WorldSupported(p->mBoard)||
  s->instanceToken!=p->mBoard->mProjectiles.DataArrayGetID(const_cast<Projectile*>(p))||!NativeSourceStarHitFilterLists41Valid(*s,true))return false;
 out=s->sourceHitFilters41;return true;
}
bool CanNativeSourceStarHitZombie41(const Projectile*p,Zombie*z,bool targetSearch){
 const auto*d=GetNativeProjectileData(p);const auto*s=GetNativeSourceZombieData(z);std::span<const uint8_t>filters;
 if(!p||!d||!z||!s||z->mBoard!=p->mBoard||z->mDead||z->mMindControlled!=d->isZombieBullet||!QueryNativeSourceStarHitFilters41(p,filters))return false;
 const int status=GetNativeFusionZombieStatus(z);
 // IsValidTarget435750 always calls virtual Alive17; CanHit435440 does not.
 // All239 actual Alive slots resolve to7150A0 (beforeDying/status1/bodyHP).
 if(targetSearch&&(s->beforeDying||status==1||GetNativeFusionZombieHealth(z)<=0))return false;
 bool terrain=false;for(uint8_t filter:filters){
  if(filter==0&&z->mRow!=p->mRow&&(targetSearch||(s->kind!=44&&s->kind!=46)))return false;
  if(filter==2&&!targetSearch&&p->mBoard->ZombieTryToGet(p->mTargetZombieID)!=z)return false;
  if(filter==3)terrain|=StarGround41(status);else if(filter==4)terrain|=status==10;else if(filter==5)terrain|=status==7;else if(filter==6)terrain|=status==12;
 }return terrain;
}
namespace UltimateStar41Native {
struct Key {
 LawnApp*app;Board*board;uint64_t lifetime;uint32_t epoch,uid;uint16_t net,kind;
 explicit Key(Projectile*p):app(p->mApp),board(p->mBoard),lifetime(GetNativeContextLifetimeSerial41(board)),epoch(GetNativeContext(board)->epoch),uid(board->mProjectiles.DataArrayGetID(p)),net(p->mNetId),kind(GetNativeProjectileData(p)->kind){}
 bool World()const{const auto*c=app&&app->mBoard==board&&GetNativeContextLifetimeSerial41(board)==lifetime?GetNativeContext(board):nullptr;return c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile*P()const{if(!World())return nullptr;auto*p=board->mProjectiles.DataArrayTryToGet(uid);const auto*d=GetNativeProjectileData(p);return p&&!p->mDead&&p->mNetId==net&&d&&d->sourceRevision41&&d->kind==kind?p:nullptr;}
};
bool Kind(const Projectile*p){const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&(SourceUltimateTorchStar41(d->kind)||SourceUltimateStarClass41(d->kind)||d->kind==249);}
bool Torch(const Projectile*p){const auto*d=GetNativeProjectileData(p);if(!d||!d->lastTorchId||!d->lastTorchToken)return false;Plant*q=nullptr;while(p->mBoard->IteratePlants(q)){const auto*s=GetNativePlantData(q);if(!q->mDead&&q->mNetId==d->lastTorchId&&s&&s->instanceToken==d->lastTorchToken)return true;}return false;}
bool CanSearch(Projectile*p,Zombie*z){return CanNativeSourceStarHitZombie41(p,z,true);}

Zombie*Select(Projectile*p,bool highest){
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 auto*best=static_cast<Zombie*>(nullptr);auto*air=static_cast<Zombie*>(nullptr);double distance=(std::numeric_limits<double>::max)(),airDistance=distance;float health=-(std::numeric_limits<float>::max)();
 float ox=0,oy=0;const auto origin=Source(p->mBoard,p->mPosX+20,p->mPosY+p->mPosZ+20);
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!CanSearch(p,z))continue;const auto*d=GetNativeSourceZombieData(z);
  if(highest){const float total=float(int64_t(d->health)+int64_t(z->mHelmHealth)+int64_t(z->mShieldHealth));if(health<total){health=total;best=z;}continue;}
  if(!GetNativeSourceZombie269NodePoint(z,"",ox,oy))continue;const auto point=Source(p->mBoard,ox,oy);const double dx=point.x-origin.x,dy=point.y-origin.y,square=dx*dx+dy*dy;
  if(GetNativeFusionZombieStatus(z)==10){if(square<airDistance){airDistance=square;air=z;}}
  else if(square<distance){distance=square;best=z;}
 }return air?air:best;
}
void Track(Projectile*p){
 auto*s=EditNativeStar269ProjectileState(p);if(!s)return;const auto*d=GetNativeProjectileData(p);
 const auto velocity=[&](float x,float y){const float dx=(x-p->mPosX-20)/float(kFusionBasePixelsX),dy=-(y-p->mPosY-p->mPosZ-20)/float(GetNativeFusionPixelsY(p->mBoard)),length=std::hypot(dx,dy);p->mVelX=length?dx/length*s->trackSpeed*float(kFusionBasePixelsX)*.01f:0;p->mVelY=length?-dy/length*s->trackSpeed*float(GetNativeFusionPixelsY(p->mBoard))*.01f:0;p->mRotation=std::atan2(dy,dx);};
 if(SourceUltimateStarClass41(d->kind)){
  auto&lists=GetNativeContext(p->mBoard)->sourceStarTargetProjectiles41;auto found=lists.find(p->mBoard->mProjectiles.DataArrayGetID(p));
  if(found!=lists.end())for(size_t i=found->second.size();i>0;){--i;float x=0,y=0;bool col=false,enabled=false;
   if(!QueryNativeSourceAirProjectileCenter41(found->second[i],x,y,col,enabled)||!col){found->second.erase(found->second.begin()+i);continue;}
   velocity(x,y);return; // Actual438C90 does not filter HP/team/enabled.
  }
 }
 auto*z=p->mBoard->ZombieTryToGet(p->mTargetZombieID);if(!z||!CanSearch(p,z))z=Select(p,SourceUltimateLunarStar41(d->kind));p->mTargetZombieID=z?p->mBoard->ZombieGetID(z):ZOMBIEID_NULL;s->targetZombieId=z?z->mNetId:0;s->targetZombieToken=z?p->mBoard->mZombies.DataArrayGetID(z):0;
 if(!z){const bool ultimate=SourceUltimateStarClass41(d->kind);p->mVelX=(ultimate?-s->trackSpeed*.25f:std::cos(p->mRotation)*s->trackSpeed)*float(kFusionBasePixelsX)*.01f;p->mVelY=ultimate?0:-std::sin(p->mRotation)*s->trackSpeed*float(GetNativeFusionPixelsY(p->mBoard))*.01f;return;}
 float x=0,y=0;bool enabled=false;if(!QueryNativeSourceZombieColCenter41(z,x,y,enabled))return;
 const float dx=(x-p->mPosX-20)/float(kFusionBasePixelsX),dy=-(y-p->mPosY-p->mPosZ-20)/float(GetNativeFusionPixelsY(p->mBoard)),length=std::hypot(dx,dy);
 p->mVelX=length?dx/length*s->trackSpeed*float(kFusionBasePixelsX)*.01f:0;p->mVelY=length?-dy/length*s->trackSpeed*float(GetNativeFusionPixelsY(p->mBoard))*.01f:0;p->mRotation=std::atan2(dy,dx);
}
bool Pulse(Projectile*p){
 auto*d=GetNativeProjectileData(p);if(!SourceUltimateLunarStar41(d->kind))return true;float now=0;if(!GetNativeSourceAbsoluteTime41(p->mBoard,now))return false;
 if(!(now-d->sourceLunarStarDamageTimer41>1.f))return true;d->sourceLunarStarDamageTimer41=now;Key key(p);auto*z=Select(p,true);NativePoisonRecipient41 target;if(!z||!CaptureNativePoisonRecipient41(z,target))return true;
 const int raw=d->damage,report=d->sourceFromType41,row=z->mRow;(void)ApplyNativeSourceProjectileDamage41(p,z,0,raw,report,false);if(!key.World())return false;
 float x=0,y=0;if(QueryNativeSourceZombieShadowAllocated41(target,x,y))(void)SpawnNativeSourceEffect269(key.board,24,x,y,Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,row,0),true);
 LawnNet::NetPlaySourceSound284(key.app,uint16_t(Sexy::Rand(3)),.5f,1.f);return key.P()!=nullptr;
}
void SpiralPosition(Projectile*p){auto&v=GetNativeProjectileData(p)->sourceLunarStarMotion41;v.angle+=360.f*.02f;v.radius+=2.f*.02f;
 const float angle=v.angle*.017453292f;auto point=Source(p->mBoard,v.centerX,v.centerY);point.x+=v.radius*std::cos(angle);point.y+=v.radius*std::sin(angle);Position(p,point);p->mRotation=(v.angle+90.f)*.017453292f;}
bool Finish(Projectile*p,Zombie*z,uint16_t effect,bool fire){Key key(p);const int row=z?z->mRow:p->mRow;SourceStarCall41 call(p,z);
 (void)SpawnNativeSourceEffect269(key.board,effect,p->mPosX+20,p->mPosY+p->mPosZ+20,Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,row,0),true);if(!key.World())return true;
 if(fire)LawnNet::NetPlaySourceSound284(key.app,uint16_t(59+Sexy::Rand(2)),.5f,1.f);else{FusionSource41ImpactSoundPlan sounds;if(call.SoundPlan(sounds))for(uint8_t i=0;i<sounds.groups;++i)LawnNet::NetPlaySourceSound284(key.app,uint16_t(sounds.first[i]+Sexy::Rand(sounds.count[i])),.5f,1.f);}
 if((p=key.P()))p->Die();return true;}
}
bool SetNativeSourceStarAirTargets41(Projectile*p,const std::vector<NativeSourceAirProjectile41Key>&targets){
 using namespace UltimateStar41Native;if(!Kind(p)||!Host(p)||!CanAttractNativeSourceBullet41(p))return false;Key owner(p);
 for(const auto&key:targets)if(key.board!=owner.board||key.app!=owner.app||key.epoch!=owner.epoch||key.lifetimeSerial!=owner.lifetime)return false;
 GetNativeContext(owner.board)->sourceStarTargetProjectiles41[owner.uid]=targets;return true;
}
bool TrackNativeSourceUltimateStar41(Projectile*p){if(!UltimateStar41Native::Kind(p))return false;UltimateStar41Native::Track(p);return true;}
bool CollideNativeSourceUltimateStar41(Projectile*p){
 using namespace UltimateStar41Native;if(!Kind(p))return false;if(!Playing(p)||p->mDead||!NativeStar269ProjectileColliderEnabled(p))return true;
 Key owner(p);FusionAnimationBoxCollider303 collider;if(!GetNativeSourceProjectileBox41(p,collider)||!collider.enabled||!collider.nodeActive)return true;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(owner.board)),x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;std::array<MiasmaPoint41,4>box;for(unsigned i=0;i<4;++i)box[i]={x+collider.corners[i][0]*px,y-collider.corners[i][1]*py};
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(owner.board,order))return true;
 for(auto uid:order){auto*z=owner.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!CanNativeSourceStarHitZombie41(p,z)||GetNativeFusionZombieHealth(z)<=0||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,poly,n,enabled)||!enabled||n<3)continue;
  if(SourceMine41PolygonsTouch(box,{poly.data(),n})){p->DoImpact(z);return true;}
 }return CollideNativeSourceStarAirTargets41(p);
}
bool StepNativeSourceUltimateStar41(Projectile*p){
 using namespace UltimateStar41Native;if(!Kind(p)||!Playing(p)||p->mDead)return false;auto*s=EditNativeStar269ProjectileState(p);auto*d=GetNativeProjectileData(p);if(!s)return false;
 if(s->sourceClassTick41==p->mBoard->mMainCounter)return true;s->sourceClassTick41=p->mBoard->mMainCounter;
 p->mRotationSpeed=std::fmod(p->mRotationSpeed+s->trackSpeed*30.f*.01f*.017453292f,6.283185307f);
 float age=0;if(!SampleNativeProjectileSourceExist41(p,age))return false;
 if((SourceUltimateStarClass41(d->kind)||d->kind==249)&&!SourceUltimateLunarStar41(d->kind)&&d->sourceMovingWay41!=11&&d->sourceMovingWay41!=3&&age>.3f&&!ResolveNativeSourceProjectileBlackHole41(p)){
  if(d->kind!=249)s->backwardShot41=d->sourceMovingWay41==6||s->backwardShot41;if(!ChangeNativeProjectileSourceMovingWay41(p,3))return false;GetNativeProjectileData(p)->specialType=6;p->mMotionType=MOTION_HOMING;
 }
 d=GetNativeProjectileData(p);if(d->kind==250||d->kind==255)s->sourceHitFilters41.push_back(0);
 if(SourceUltimateLunarStar41(d->kind)){
  auto&motion=d->sourceLunarStarMotion41;
  if(!motion.phase&&d->sourceMovingWay41==5&&!ResolveNativeSourceProjectileBlackHole41(p)){motion.phase=1;motion.centerX=p->mPosX+20;motion.centerY=p->mPosY+p->mPosZ+20;motion.angle=std::fmod(p->mRotation*57.29578f+360.f,360.f);motion.radius=0;SpiralPosition(p);s->sourceLunarMoveTick41=p->mBoard->mMainCounter;}
  else if(motion.phase==1&&d->sourceMovingWay41!=5)motion.phase=2;
  if(!Pulse(p))return false;
 }
 return true;
}
bool MoveNativeSourceLunarStar41(Projectile*p){using namespace UltimateStar41Native;const auto*d=GetNativeProjectileData(p);if(!Kind(p)||!SourceUltimateLunarStar41(d->kind)||d->sourceLunarStarMotion41.phase!=1||d->sourceMovingWay41!=5)return false;
 auto*s=EditNativeStar269ProjectileState(p);if(!s)return true;
 // Source CTS remains non-null after exit. Black-hole state is intentionally
 // absent here: it gates the initial start, not the running448970 loop.
 if(!(p->mBoard->mMainCounter&1)&&s->sourceLunarMoveTick41!=p->mBoard->mMainCounter){SpiralPosition(p);s->sourceLunarMoveTick41=p->mBoard->mMainCounter;}return true;}
bool HitNativeSourceUltimateTorchProjectile41(Projectile*p,Zombie*z){
 using namespace UltimateStar41Native;if(!Kind(p))return false;if(!Playing(p)||p->mDead)return true;Key key(p);const auto shot=*GetNativeProjectileData(p);const auto*s=GetNativeStar269ProjectileState(p);const int hitType=shot.sourceMovingWay41==6||(s&&s->backwardShot41)?4:0;
 const bool explicitFire=shot.kind==144||shot.kind==254||shot.kind==255,fire=explicitFire||Torch(p);
 if(!z)return Finish(p,nullptr,fire?33:shot.kind==250?44:SourceUltimateLunarStar41(shot.kind)?24:50,fire);
 NativePoisonRecipient41 target;if(!CaptureNativePoisonRecipient41(z,target))return true;
 if(shot.kind!=144&&(target.kind==26||(target.kind>=327&&target.kind<=329))){(void)ApplyNativeSourceAirCrash41(z,1.f);if(!(p=key.P())||!(z=ResolveNativePoisonRecipient41(target)))return true;}
 if(fire){if(shot.kind==144)p->mRow=z->mRow;(void)ApplyNativeSourceFireZombieDamage41(p,z,true,hitType);if((p=key.P()))p->Die();return true;}
 const int type=shot.kind==250||shot.kind==251?0:hitType;(void)ApplyNativeSourceProjectileDamage41(p,z,type,shot.damage,shot.sourceFromType41,false);if(!(p=key.P()))return true;
 z=ResolveNativePoisonRecipient41(target);return Finish(p,z,shot.kind==250?44:SourceUltimateLunarStar41(shot.kind)?24:50,false);
}
bool ConvertNativeSourceUltimateTorchStar41(Plant*torch,Projectile*old,uint16_t kind,int raw){
 using namespace UltimateStar41Native;NativePlant41Key owner;const auto*td=GetNativePlantData(torch);const auto*source=GetNativeProjectileData(old);const auto*state=GetNativeStar269ProjectileState(old);
 if(!td||td->kind!=948||!source||!source->sourceRevision41||!state||!SourceUltimateTorchStar41(kind)||kind!=SourceUltimateStarTorch948Star41(source->kind)||!TryBindNativePlant41(torch,owner)||!CanAttractNativeSourceBullet41(old)||raw<0)return false;
 auto*b=owner.board;if(b->mProjectiles.mSize>=b->mProjectiles.mMaxSize||!EnsureNativeProjectileVisuals(b,kind))return false;
 float exist=0;if(!SampleNativeProjectileSourceExist41(old,exist))return false;const auto inherited=*state;const int report=source->sourceFromType41;const float angle=old->mRotation;
 NativeProjectileData data;data.kind=kind;data.damage=raw;data.specialType=6;if(!PrepareNativeProjectileSource41(data,report,3,0,exist))return false;data.sourceCapturedAttack41=true;data.lastTorchId=torch->mNetId;data.lastTorchToken=td->instanceToken;
 if(!NativeProjectileMetadataValid(data,PROJECTILE_STAR,MOTION_HOMING))return false;
 auto*q=b->AddProjectile(int(old->mPosX),int(old->mPosY+old->mPosZ),old->mRenderOrder,old->mRow,PROJECTILE_PEA);if(!q)return false;
 q->mProjectileType=PROJECTILE_STAR;q->mMotionType=MOTION_HOMING;q->mPosX=old->mPosX;q->mPosY=old->mPosY+old->mPosZ;q->mPosZ=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);q->mShadowY=q->mPosY+20+.7f*float(GetNativeFusionPixelsY(b));q->mVelX=old->mVelX;q->mVelY=old->mVelY+old->mVelZ;q->mVelZ=q->mAccZ=0;
 if(!AttachNativeProjectile(b,q,data)||!InitializeNativeSource41ProjectileAnimation(q,kind)){q->Die();return false;}
 auto*next=EditNativeStar269ProjectileState(q);if(!next){q->Die();return false;}next->trackSpeed=inherited.trackSpeed;next->accelerated=inherited.accelerated;next->backwardShot41=inherited.backwardShot41||source->sourceMovingWay41==6;q->mRotation=angle;
 LawnNet::NetPlaySourceSound284(owner.app,61,.5f,1.f);old->Die();return true;
}
