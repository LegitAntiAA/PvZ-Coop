// Bullet_shadow_poison210, genuine SmoothTrack12 -> Free5 and fixed radius.5.
namespace {
bool Shadow210Projectile41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==210&&d->sourceFromType41==989&&
 !d->isZombieBullet&&!d->sourceShootByZombie41&&!d->fireState&&(d->sourceMovingWay41==12||d->sourceMovingWay41==5);}
bool ShooterSourceCircleTouches41(Projectile*p,Zombie*z,double radius)
{
 const auto*c=GetNativeContext(p->mBoard);std::array<MiasmaPoint41,8> v{};uint8_t n=0;bool enabled=false;
 if(!c||!c->zombieVisuals||!c->zombieVisuals->MiasmaRootCollider41(z,v,n,enabled,true)||!enabled||n<3)return false;
 const double py=GetNativeFusionPixelsY(p->mBoard);for(unsigned i=0;i<n;++i){v[i].x=float((v[i].x-p->mPosX-20)/kFusionBasePixelsX);v[i].y=float((v[i].y-p->mPosY-20)/py);}
 bool hit=false;return TryMiasmaCirclePolygon41(0,0,radius,{v.data(),n},hit)&&hit;
}
bool SmoothTrack12Search41(Zombie*z)
{return Shooter33Alive41(z)&&!z->mMindControlled&&ShooterGroup41Land(GetNativeFusionZombieStatus(z));}
bool Shadow210Rect41(const Projectile*p,Sexy::Rect&r)
{
 if(!Shadow210Projectile41(p))return false;std::array<MiasmaPoint41,4> v;if(!Shooter33Box41(p,v))return false;
 float loX=v[0].x,hiX=loX,loY=v[0].y,hiY=loY;for(unsigned i=1;i<4;++i){loX=(std::min)(loX,v[i].x);hiX=(std::max)(hiX,v[i].x);loY=(std::min)(loY,v[i].y);hiY=(std::max)(hiY,v[i].y);}
 const int x=int(std::floor(loX)),y=int(std::floor(loY));r=Sexy::Rect(x,y,int(std::ceil(hiX))-x+1,int(std::ceil(hiY))-y+1);return true;
}
Zombie*SmoothTrack12Nearest41(Projectile*p)
{
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 Zombie*best=nullptr;double distance=0;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!SmoothTrack12Search41(z))continue;
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))continue;
  const double dx=(x-p->mPosX-20)/kFusionBasePixelsX,dy=(y-p->mPosY-20)/GetNativeFusionPixelsY(p->mBoard),ds=dx*dx+dy*dy;
  if(!best||ds<distance){best=z;distance=ds;}}
 return best; // SmoothTrack filters Ground+Target+Life; no Flying filter.
}
bool Shadow210FixedDamage41(const Shooter33ProjectileKey41&key)
{
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;unsigned hits=0;
 std::vector<NativePoisonRecipient41> query;auto*p=key.P();if(!p)return true;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);NativePoisonRecipient41 recipient;
  if(z&&!z->mDead&&d&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&ShooterSourceCircleTouches41(p,z,.5)&&CaptureNativePoisonRecipient41(z,recipient))query.push_back(recipient);}
 // OverlapCircleAll captures geometry once. Source team/status filters remain
 // callback-time reads; full generation keys survive earlier lethal targets.
 for(const auto&recipient:query){p=key.P();if(!p)return true;auto*z=ResolveNativePoisonRecipient41(recipient);
  if(!z||z->mMindControlled||!ShooterGroup41Land(GetNativeFusionZombieStatus(z)))continue;
  const auto shot=*GetNativeProjectileData(p);
  (void)ApplyNativeSourceProjectileDamage41(p,z,4,shot.damage,shot.sourceFromType41,false);
  if(!key.World())return true;(void)AddNativePoisonLevelAllocated41(recipient);++hits; // Actual Slot61 AddPoisonLevel, including lethal retained recipient.
 }
 if(hits&&key.World())LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);return true;
}
bool Shadow210Target41(const Projectile*p,Zombie*z)
{
 const auto*d=GetNativeProjectileData(p);const auto*zd=GetNativeSourceZombieData(z);
 if(!d||!z||z->mDead||!zd||z->mBoard!=p->mBoard||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mMindControlled||GetNativeFusionZombieHealth(z)<=0)return false;
 if(d->sourceMovingWay41==12)return p->mBoard->ZombieTryToGet(p->mTargetZombieID)==z&&ShooterGroup41Land(GetNativeFusionZombieStatus(z));
 return ShooterGroup41Land(GetNativeFusionZombieStatus(z)); // Actual Free filter has no row or Alive requirement.
}
bool Shadow210Hit41(Projectile*p,Zombie*z,bool contact=true)
{
 if(!Shadow210Projectile41(p))return false;if(!Host(p)||p->mDead||!Shadow210Target41(p,z)||contact&&!Shooter33Touches41(p,z))return true;
 Shooter33ProjectileKey41 key(p);auto*c=GetNativeContext(key.board);const auto uid=key.board->mZombies.DataArrayGetID(z);
 if(!RememberFusionRollingHit(c->rollingHits,key.uid,uid))return true;
 if(GetNativeProjectileData(p)->sourceMovingWay41==12){
  if(!ChangeNativeProjectileSourceMovingWay41(p,5))return true;p->mMotionType=MOTION_STAR;
 }
 ++p->mNumPierced;if(p->mNumPierced>=GetNativeProjectileData(p)->sourcePierceMaxHits41)p->Die();
 return true; // Actual210 HitZombie only changes MoveWay; fixed circle owns damage.
}
bool MoveSourceSmoothTrack12_41(Projectile*p,bool(*fixed)(const Shooter33ProjectileKey41&),bool(*hit)(Projectile*,Zombie*,bool))
{
 if(!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 Shooter33ProjectileKey41 key(p);auto*d=GetNativeProjectileData(p);float exist=0;bool expired=false;
 if(!SampleNativeProjectileSourceExist41(p,exist)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,exist,expired))return true;
 const double py=GetNativeFusionPixelsY(p->mBoard),sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
 const double sy=2.3-(p->mPosY+20-(p->mBoard->GridToPixelY(0,0)+50))/py,pitch=p->mBoard->StageHasRoof()||GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
 if(expired||sx< -12||sx>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||sy<2.3-pitch/py*(GetNativeFusionRowCount(p->mBoard)-1)-.6||sy>6.5){p->Die();return true;}
 if(!(p->mBoard->mMainCounter&1)){
  if(d->sourceMovingWay41==12){auto*z=p->mBoard->ZombieTryToGet(p->mTargetZombieID);
   if(!SmoothTrack12Search41(z)){z=SmoothTrack12Nearest41(p);p->mTargetZombieID=z?p->mBoard->ZombieGetID(z):ZOMBIEID_NULL;}
   if(z){float x=0,y=0;if(!Shooter33ZombieCenter41(z,x,y))return true;
    const float desired=float(std::atan2(-(y-p->mPosY-20)/py,(x-p->mPosX-20)/kFusionBasePixelsX)*180/pi);
    float degrees=0;if(!SourceSmoothTrack12Aim41(p->mRotation*float(180/pi),desired,p->mRotationSpeed,.02f,degrees))return true;
    p->mRotation=degrees*float(pi/180);
   }
   p->mVelX=float(std::cos(p->mRotation)*d->sourceTrackSpeed41*kFusionBasePixelsX*.01);p->mVelY=float(-std::sin(p->mRotation)*d->sourceTrackSpeed41*py*.01);
   // The genuine source fallback exists only when the actual collider is disabled.
   FusionAnimationBoxCollider303 collider;
   if(z&&GetNativeSourceProjectileBox41(p,collider)&&!collider.enabled){float x=0,y=0;
    if(Shooter33ZombieCenter41(z,x,y)){const double dx=(x-p->mPosX-20)/kFusionBasePixelsX,dy=(y-p->mPosY-20)/py;
     if(dx*dx+dy*dy<1){if(hit)hit(p,z,false);if(!(p=key.P()))return true;d=GetNativeProjectileData(p);
      if(d->sourceTrackSpeed41>3)d->sourceTrackSpeed41-=.02f*3.f;}}}
  }else{
   // FreeUpdate normalizes the root rotation vector, then uses normalSpeed12C.
   p->mVelX=float(std::cos(p->mRotation)*d->sourceNormalSpeed41*kFusionBasePixelsX*.01);
   p->mVelY=float(-std::sin(p->mRotation)*d->sourceNormalSpeed41*py*.01);
  }
  if(fixed&&!fixed(key)||!(p=key.P()))return true;
 }
 p->mShadowY=p->mPosY+20+float(.7*py);p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
bool MoveShadow210_41(Projectile*p)
{return Shadow210Projectile41(p)&&MoveSourceSmoothTrack12_41(p,Shadow210FixedDamage41,Shadow210Hit41);}
bool CollideShadow210_41(Projectile*p)
{
 if(!Shadow210Projectile41(p))return false;if(!Host(p)||p->mDead)return true;Shooter33ProjectileKey41 key(p);
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return true;
 for(auto uid:order){p=key.P();if(!p)return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);
  if(Shadow210Target41(p,z)&&Shooter33Touches41(p,z))Shadow210Hit41(p,z);}
 return true;
}
}
bool IsNativeSourceShadow210_41(const Projectile*p){return Shadow210Projectile41(p);}
Projectile*CreateNativeSourceShadow210_41(Plant*p,float x,float y,float angle,float vx,float vy,float trackSpeed)
{
 const auto*d=GetNativePlantData(p);int raw=0;
 if(!p||!d||d->kind!=989||!FusionUsesSource41Plant(989)||!Host(p)||p->mDead||!p->mIsOnBoard||
    !NativeSourcePlantDamage41WorldSupported(p->mBoard)||!GetNativeSourceAttackDamage41(p,raw)||
    !EnsureNativeProjectileVisuals(p->mBoard,210)||!std::isfinite(angle)||!std::isfinite(vx)||!std::isfinite(vy)||
    (trackSpeed!=5.f&&trackSpeed!=8.f))return nullptr;
 NativeProjectileData shot;shot.kind=210;shot.damage=raw;shot.sourceTrackSpeed41=trackSpeed;
 if(!PrepareNativeProjectileSource41(shot,989,12)||!MarkNativeSourceCapturedAttack41(shot,p))return nullptr;
 shot.sourcePierceMaxHits41=(std::numeric_limits<int>::max)();
 if(!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,MOTION_HOMING))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=MOTION_HOMING;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=0;q->mShadowY=y;
 q->mVelX=float(vx*kFusionBasePixelsX*.01);q->mVelY=float(-vy*GetNativeFusionPixelsY(p->mBoard)*.01);q->mRotation=angle;q->mRotationSpeed=0;
 q->mX=int(q->mPosX);q->mY=int(q->mPosY);if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}return q;
}
