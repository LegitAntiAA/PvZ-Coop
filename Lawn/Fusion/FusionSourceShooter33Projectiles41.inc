// Genuine Bullet2/PeaNut10, Bullet97 and Bullet171 leaves. Never Classic.
namespace {
bool Shooter33Projectile41(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&!d->fireState&&
  (NativeSourceProjectilePhysicalMode41(*d)&&(d->kind==2||d->kind==97||d->kind==171)||
  (d->kind==2&&((d->sourceMovingWay41==10&&(d->sourceFromType41==1004||d->sourceFromType41==1295||d->sourceFromType41==1423))||(d->sourceMovingWay41==16&&d->sourceFromType41==1423)))||
   (d->kind==171&&d->sourceFromType41==1312&&d->sourceMovingWay41==0)||
   (d->kind==97&&(d->sourceMovingWay41==0||d->sourceMovingWay41==3)));
}
struct Shooter33ProjectileKey41 {
 LawnApp*app=nullptr;Board*board=nullptr;uint64_t lifetime=0;uint32_t epoch=0,uid=0;uint16_t net=0,kind=0;
 explicit Shooter33ProjectileKey41(Projectile*p){if(!p||!p->mBoard)return;app=p->mApp;board=p->mBoard;const auto*c=GetNativeContext(board);
  const auto*d=GetNativeProjectileData(p);if(!c||!d)return;lifetime=c->lifetimeSerial;epoch=c->epoch;uid=board->mProjectiles.DataArrayGetID(p);net=p->mNetId;kind=d->kind;}
 bool World()const{const auto*c=GetNativeContext(board);return app&&app->mBoard==board&&c&&!c->adventureTeardown&&c->lifetimeSerial==lifetime&&c->epoch==epoch;}
 Projectile*P(bool alive=true)const{if(!World())return nullptr;auto*p=board->mProjectiles.DataArrayTryToGet(uid);const auto*d=GetNativeProjectileData(p);
  return p&&p->mNetId==net&&d&&d->kind==kind&&(!alive||!p->mDead)?p:nullptr;}
};
struct Shooter33ZombieKey41 {
 Board*board;uint32_t uid,token;uint16_t net;
 explicit Shooter33ZombieKey41(Zombie*z):board(z->mBoard),uid(board->mZombies.DataArrayGetID(z)),token(GetNativeSourceZombieData(z)->instanceToken),net(z->mNetId){}
 Zombie*Z(bool alive=true)const{auto*z=board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  return z&&d&&d->instanceToken==token&&z->mNetId==net&&(!alive||!z->mDead)?z:nullptr;}
};
float Shooter33LandY41(Board*b,float x,int row)
{
 const float py=float(GetNativeFusionPixelsY(b));float y=float(b->GridToPixelY(0,0)+50+row*(b->StageHasRoof()||GetNativeFusionRowCount(b)==6?85:100));
 const float sx=(x-float(b->GetCellCenterX(0,0)))/float(kFusionBasePixelsX)-4.8f;
 if(b->StageHasRoof()&&sx<=1.5f)y-=(sx*.22f-.33f)*py;return y;
}
bool Shooter33Alive41(Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&d&&!d->beforeDying&&GetNativeFusionZombieStatus(z)!=1&&d->health>0;}
bool Shooter33TrackSearch41(Zombie*z)
{return Shooter33Alive41(z)&&!z->mMindControlled&&(ShooterGroup41Land(GetNativeFusionZombieStatus(z))||GetNativeFusionZombieStatus(z)==10);}
bool Shooter33ZombieCenter41(Zombie*z,float&x,float&y)
{
 std::array<MiasmaPoint41,8> v{};uint8_t n=0;bool enabled=false;const auto*c=GetNativeContext(z?z->mBoard:nullptr);
 if(!c||!c->zombieVisuals||!c->zombieVisuals->MiasmaRootCollider41(z,v,n,enabled,true)||!n)return false;
 float loX=v[0].x,hiX=loX,loY=v[0].y,hiY=loY;for(unsigned i=1;i<n;++i){loX=(std::min)(loX,v[i].x);hiX=(std::max)(hiX,v[i].x);loY=(std::min)(loY,v[i].y);hiY=(std::max)(hiY,v[i].y);}
 x=(loX+hiX)*.5f;y=(loY+hiY)*.5f;return true;
}
Zombie*Shooter33TrackNearest41(Projectile*p)
{
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 Zombie*best=nullptr;double distance=0;bool air=false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!Shooter33TrackSearch41(z))continue;
  const bool flying=GetNativeFusionZombieStatus(z)==10;if(air&&!flying)continue;float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))continue;
  const double dx=(x-p->mPosX-20)/kFusionBasePixelsX,dy=(y-p->mPosY-20)/GetNativeFusionPixelsY(p->mBoard),ds=dx*dx+dy*dy;
  if(!best||flying&&!air||ds<distance){best=z;distance=ds;air=flying;}}
 return best;
}
bool Shooter33Target41(const Projectile*p,Zombie*z)
{
 if(const auto*physical=GetNativeProjectileData(p);physical&&NativeSourceProjectilePhysicalMode41(*physical))return NativeSourceCurrentMovementCanHit41(p,z);
 const auto*d=GetNativeProjectileData(p);const auto*zd=GetNativeSourceZombieData(z);
 if(!d||!z||z->mDead||!zd||z->mBoard!=p->mBoard||z->mMindControlled||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie||GetNativeFusionZombieHealth(z)<=0)return false;
 const int status=GetNativeFusionZombieStatus(z);
 if(d->sourceMovingWay41==3)return p->mBoard->ZombieTryToGet(p->mTargetZombieID)==z&&(ShooterGroup41Land(status)||status==10);
 if(d->kind==2&&d->sourceMovingWay41==16)return GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z));
 if(z->mRow!=p->mRow&&zd->kind!=44&&zd->kind!=46)return false; // Actual SameRowOnly permits ZombieBoss subclasses.
 return ShooterGroup41Land(status)||(d->kind==2&&status==7); // PeaNut adds UnderWater, omits LifeOnly.
}
bool Shooter33Box41(const Projectile*p,std::array<MiasmaPoint41,4>&points)
{
 FusionAnimationBoxCollider303 box;if(!GetNativeSourceProjectileBox41(p,box)||!box.enabled||!box.nodeActive)return false;
 for(unsigned i=0;i<4;++i)points[i]={float(p->mPosX+20+box.corners[i][0]*kFusionBasePixelsX),float(p->mPosY+p->mPosZ+20-box.corners[i][1]*GetNativeFusionPixelsY(p->mBoard))};
 return true; // Exact own prefab scale/root rotation already sampled by SourceProjectileBox41.
}
bool Shooter33Touches41(Projectile*p,Zombie*z)
{
 std::array<MiasmaPoint41,4> box;std::array<MiasmaPoint41,8> npc{};uint8_t count=0;bool enabled=false;const auto*c=GetNativeContext(p->mBoard);
 return Shooter33Box41(p,box)&&c&&c->zombieVisuals&&c->zombieVisuals->MiasmaRootCollider41(z,npc,count,enabled,true)&&enabled&&count>=3&&
  SourceMine41PolygonsTouch({box.data(),box.size()},{npc.data(),count});
}
void Shooter33ImpactSound41(const Shooter33ProjectileKey41&key,const Shooter33ZombieKey41&victim)
{
 if(!key.World())return;auto*z=victim.Z(false);FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan sounds;const auto*d=GetNativeSourceZombieData(z);
 if(z&&d&&QueryNativeSource41ArmorFacts(z,facts)&&TryPlanGarlic177ImpactSound41(d->kind,facts,sounds))
  for(uint8_t i=0;i<sounds.groups;++i)LawnNet::NetPlaySourceSound284(key.app,uint16_t(sounds.first[i]+Sexy::Rand(sounds.count[i])),.5f,1.f);
}
Projectile*Shooter33FirePeas97_41(const Shooter33ProjectileKey41&key,const NativeProjectileData&old,float exist)
{
 auto*p=key.P(false);if(!p||old.sourceAttributeCount41<=0||!EnsureNativeProjectileVisuals(key.board,97))return nullptr;
 NativeProjectileData next;next.kind=97;next.damage=old.damage;
 next.sourceNormalSpeed41=old.sourceNormalSpeed41==0?6.f:old.sourceNormalSpeed41;
 // BoardAction.FirePeas does NOT copy trackSpeed or from. A fresh Bullet has
 // trackSpeed5 and the actual97 continuation then multiplies the NEW field3.
 next.sourceTrackSpeed41=15.f;next.sourceAttributeCount41=old.sourceAttributeCount41-1;
 if(!PrepareNativeProjectileSource41(next,old.sourceFromType41,3,0,exist))return nullptr;
 next.sourceCapturedAttack41=old.sourceCapturedAttack41;next.sourceBulletStatus41=old.sourceBulletStatus41;next.sourceShootByZombie41=old.sourceShootByZombie41;
 if(!NativeProjectileMetadataValid(next,PROJECTILE_PEA,MOTION_HOMING))return nullptr;
 auto*q=key.board->AddProjectile(int(p->mPosX),int(p->mPosY+p->mPosZ),p->mRenderOrder,p->mRow,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=MOTION_HOMING;q->mPosX=p->mPosX;q->mPosY=p->mPosY+p->mPosZ;q->mPosZ=0;q->mShadowY=p->mShadowY;
 q->mVelX=p->mVelX;q->mVelY=p->mVelY+ p->mVelZ;q->mVelZ=q->mAccZ=0;q->mRotation=p->mRotation;q->mRotationSpeed=0;
 q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeProjectile(key.board,q,next)){q->Die();return nullptr;}
 std::vector<uint32_t> order,pool;if(GetNativeSourceZombieBirthOrder313(key.board,order))for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);
  if(Shooter33Alive41(z)&&ShooterGroup41Land(GetNativeFusionZombieStatus(z)))pool.push_back(uid);}
 // Actual lambda is Alive && InLandStatus, with no team/row/exclude-last test.
 if(!pool.empty()){auto*z=key.board->mZombies.DataArrayTryToGet(pool[size_t(RandRangeInt(0,int(pool.size())-1))]);q->mTargetZombieID=z?key.board->ZombieGetID(z):ZOMBIEID_NULL;}
 return q;
}
bool Shooter33Impact41(Projectile*p,Zombie*z)
{
 if(!Shooter33Projectile41(p))return false;if(!Host(p)||p->mDead||!Shooter33Target41(p,z)||!Shooter33Touches41(p,z))return true;
 const auto shot=*GetNativeProjectileData(p);Shooter33ProjectileKey41 key(p);Shooter33ZombieKey41 victim(z);
 const int type=shot.kind==171?4:shot.sourceMovingWay41==6?4:0;
 if(!CanApplyNativeSourceProjectileDamage41(p,z,type,shot.damage,shot.sourceFromType41,false))return true;
 if(shot.kind==97&&shot.sourceAttributeCount41>0&&key.board->mProjectiles.mSize>=key.board->mProjectiles.mMaxSize)return true;
 if(!RememberFusionRollingHit(GetNativeContext(key.board)->rollingHits,key.uid,victim.uid))return true;
 if(shot.kind==97){
  AddNativeColdLevel(z,20,0);if(!(p=key.P())||!(z=victim.Z(false)))return true;
  int raw=shot.damage;if(z->mIceTrapCounter>0){if(raw>(std::numeric_limits<int>::max)()/4)return true;raw*=4;}
  (void)ApplyNativeSourceProjectileDamage41(p,z,type,raw,shot.sourceFromType41,false);
  if(!key.World()||!(p=key.P())||!(z=victim.Z(false)))return true;
  FusionSource41ArmorFacts facts;if(QueryNativeSource41ArmorFacts(z,facts)&&(!facts.secondPresent||z->mShieldHealth<=0))(void)ApplyNativeColdSlowFor41(z,100,1);
  Shooter33ImpactSound41(key,victim);if(!(p=key.P()))return true;
  float exist=0;if(!SampleNativeProjectileSourceExist41(p,exist))return true;p->Die();
  if(!key.World())return true;auto old=shot;z=victim.Z(false);auto*zd=GetNativeSourceZombieData(z);
  if(old.sourceAttributeCount41>0){
   if(zd&&zd->sourceRead41>0){--zd->sourceRead41;if(old.sourceAttributeCount41==(std::numeric_limits<int>::max)())return true;++old.sourceAttributeCount41;}
   (void)Shooter33FirePeas97_41(key,old,exist);
  }
  if(key.World()&&shot.sourceBulletStatus41==9)if((z=victim.Z(false)))if(auto*current=GetNativeSourceZombieData(z);current&&current->sourceRead41<(std::numeric_limits<int>::max)())++current->sourceRead41;
  return true; // Pure CreateParticle24 tail deferred; no legacy particle-number alias.
 }
 const int64_t first=int64_t(GetNativeFusionZombieHealth(z))+int64_t(z->mHelmHealth);
 (void)ApplyNativeSourceProjectileDamage41(p,z,type,shot.damage,shot.sourceFromType41,false);if(!key.World())return true;
 Shooter33ImpactSound41(key,victim);p=key.P();if(!p)return true;
 if(shot.kind==171){const int64_t consumed=(std::min)(int64_t((std::numeric_limits<int>::max)()),first);
  const uint32_t bits=uint32_t(shot.damage)-uint32_t(consumed);const int damage=(bits&0x80000000u)?int(int64_t(bits)-0x100000000LL):int(bits);
  GetNativeProjectileData(p)->damage=damage;if(damage<=0){p->Die();return true;}}
 ++p->mNumPierced;const auto*now=GetNativeProjectileData(p);if(now&&p->mNumPierced>=now->sourcePierceMaxHits41)p->Die();
 return true; // Genuine2/171 PS7 is deferred independently of material sound/damage.
}
// Actual Bullet.TrackUpdate, shared by97, magicTrack20 and cactus37. Extra
// hit filters alter the target predicate; they never replace the base mover.
bool Shooter33Track3Velocity41(Projectile*p,bool(*search)(Projectile*,Zombie*)=nullptr,Zombie*(*nearest)(Projectile*)=nullptr)
{
 if(p->mBoard->mMainCounter&1)return true;const auto*d=GetNativeProjectileData(p);const double py=GetNativeFusionPixelsY(p->mBoard);
 auto*z=p->mBoard->ZombieTryToGet(p->mTargetZombieID);
 if(!(search?search(p,z):Shooter33TrackSearch41(z))){z=nearest?nearest(p):Shooter33TrackNearest41(p);p->mTargetZombieID=z?p->mBoard->ZombieGetID(z):ZOMBIEID_NULL;}
 double dx=std::cos(p->mRotation),dy=std::sin(p->mRotation);
 if(z){float x=0,y=0;if(!Shooter33ZombieCenter41(z,x,y))return false;dx=(x-p->mPosX-20)/kFusionBasePixelsX;dy=-(y-p->mPosY-20)/py;
  const double length=std::sqrt(dx*dx+dy*dy);if(length>1.e-5){dx/=length;dy/=length;}else dx=dy=0;
  p->mRotation=float(std::atan2(dy,dx));}
 p->mVelX=float(dx*d->sourceTrackSpeed41*kFusionBasePixelsX*.01);p->mVelY=float(-dy*d->sourceTrackSpeed41*py*.01);return true;
}
bool MoveShooter33Projectile41(Projectile*p)
{
 if(!Shooter33Projectile41(p))return false;if(!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;auto*d=GetNativeProjectileData(p);
 float exist=0;bool expired=false;if(!SampleNativeProjectileSourceExist41(p,exist)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,exist,expired))return true;
 const double sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
 const double pyDomain=GetNativeFusionPixelsY(p->mBoard),pitch=p->mBoard->StageHasRoof()||GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
 const double sy=2.3-(p->mPosY+p->mPosZ+20-(p->mBoard->GridToPixelY(0,0)+50))/pyDomain;
 if(expired||sx< -12||sx>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||sy<2.3-pitch/pyDomain*(GetNativeFusionRowCount(p->mBoard)-1)-.6||sy>6.5){p->Die();return true;}
 const float py=float(GetNativeFusionPixelsY(p->mBoard));
 if(d->kind==2&&d->sourceMovingWay41==16){
  p->mVelX=float(std::cos(p->mRotation)*d->sourceNormalSpeed41*kFusionBasePixelsX*.01);
  p->mVelY=float(-std::sin(p->mRotation)*d->sourceNormalSpeed41*.4f*py*.01);p->mShadowY=p->mPosY+20+.7f*py;
  if(!(p->mBoard->mMainCounter&1)){bool land=false;if(!StepNativeSourceFlatBulletRoof41(p,.02f,land))return true;
   if(land){LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(0,2)),.5f,1.f);p->Die();return true;}}
 }else if(d->kind==2){
  // Native100Hz kinematics adapter for the source RollingUpdate/physics step.
  // mAccZ==0 is the existing physical landing latch, with no second timer.
  p->mShadowY=Shooter33LandY41(p->mBoard,p->mPosX+20,p->mRow)-.1f*py;p->mVelX=2.4f*float(kFusionBasePixelsX)*.01f;
  if(p->mAccZ>0){p->mVelZ+=p->mAccZ;p->mPosZ+=p->mVelZ;
   const float plane=p->mShadowY-.1f*py;if(p->mPosY+p->mPosZ+20>plane){p->mPosY=plane-20;p->mPosZ=p->mVelZ=p->mAccZ=0;}}
 }else if(d->sourceMovingWay41==3){
  if(!Shooter33Track3Velocity41(p))return true;
  p->mShadowY=p->mPosY+20+.7f*py;
 }else{p->mVelX=d->sourceNormalSpeed41*float(kFusionBasePixelsX)*.01f;p->mVelY=0;p->mShadowY=Shooter33LandY41(p->mBoard,p->mPosX+20,p->mRow)-.1f*py;}
 p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY+p->mPosZ);return true;
}
bool CollideShooter33Projectile41(Projectile*p)
{
 if(!Shooter33Projectile41(p))return false;if(!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;Shooter33ProjectileKey41 key(p);
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return true;
 for(auto uid:order){p=key.P();if(!p)return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);
  if(Shooter33Target41(p,z)&&Shooter33Touches41(p,z))Shooter33Impact41(p,z);}
 return true;
}
bool Shooter33ProjectileRect41(const Projectile*p,Sexy::Rect&r)
{
 if(!Shooter33Projectile41(p))return false;std::array<MiasmaPoint41,4> v;if(!Shooter33Box41(p,v)){r={0,0,0,0};return true;}
 float x=v[0].x,y=v[0].y,right=x,bottom=y;for(unsigned i=1;i<4;++i){x=(std::min)(x,v[i].x);y=(std::min)(y,v[i].y);right=(std::max)(right,v[i].x);bottom=(std::max)(bottom,v[i].y);}
 r={int(std::floor(x)),int(std::floor(y)),int(std::ceil(right)-std::floor(x)),int(std::ceil(bottom)-std::floor(y))};return true;
}
}
