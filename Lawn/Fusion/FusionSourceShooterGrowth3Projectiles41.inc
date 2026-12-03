// Genuine Bullet_puff9, Bullet_magicTrack20, Bullet_cactus37, ultimateCattail180.
namespace {
bool ShooterGrowth3Projectile41(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&!d->isZombieBullet&&!d->sourceShootByZombie41&&!d->fireState&&
  (SourceShooterGrowth3ProjectileOrigin41(d->sourceFromType41,d->kind)&&d->sourceMovingWay41==uint8_t(d->kind==20||d->kind==37?3:0)||NativeSourceProjectilePhysicalMode41(*d)&&(d->kind==9||d->kind==20||d->kind==37||d->kind==180));
}
bool ShooterGrowth3ProjectileRect41(const Projectile*p,Sexy::Rect&r)
{
 if(!ShooterGrowth3Projectile41(p))return false;std::array<MiasmaPoint41,4> v;if(!Shooter33Box41(p,v)){r={0,0,0,0};return true;}
 float loX=v[0].x,hiX=loX,loY=v[0].y,hiY=loY;for(unsigned i=1;i<4;++i){loX=(std::min)(loX,v[i].x);hiX=(std::max)(hiX,v[i].x);loY=(std::min)(loY,v[i].y);hiY=(std::max)(hiY,v[i].y);}
 r={int(std::floor(loX)),int(std::floor(loY)),int(std::ceil(hiX)-std::floor(loX))+1,int(std::ceil(hiY)-std::floor(loY))+1};return true;
}
bool ShooterGrowth3TrackSearch41(Projectile*p,Zombie*z)
{return Shooter33TrackSearch41(z)&&(GetNativeProjectileData(p)->kind!=37||z->mRow==p->mRow);}
Zombie*ShooterGrowth3Nearest41(Projectile*p)
{
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 Zombie*best=nullptr;double distance=0;bool air=false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!ShooterGrowth3TrackSearch41(p,z))continue;
  const bool flying=GetNativeFusionZombieStatus(z)==10;if(air&&!flying)continue;float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))continue;
  const double dx=(x-p->mPosX-20)/kFusionBasePixelsX,dy=(y-p->mPosY-20)/GetNativeFusionPixelsY(p->mBoard),ds=dx*dx+dy*dy;
  if(!best||flying&&!air||ds<distance){best=z;distance=ds;air=flying;}}
 return best;
}
bool ShooterGrowth3ProjectileTarget41(const Projectile*p,Zombie*z)
{
 if(const auto*physical=GetNativeProjectileData(p);physical&&NativeSourceProjectilePhysicalMode41(*physical))return NativeSourceCurrentMovementCanHit41(p,z);
 const auto*d=GetNativeProjectileData(p);const auto*zd=GetNativeSourceZombieData(z);
 if(!z||z->mDead||!d||!zd||p->mBoard!=z->mBoard||z->mMindControlled||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie||GetNativeFusionZombieHealth(z)<=0)return false;
 const int status=GetNativeFusionZombieStatus(z);const bool land=ShooterGroup41Land(status);
 if(d->sourceMovingWay41==3){if(p->mBoard->ZombieTryToGet(p->mTargetZombieID)!=z||(!land&&status!=10))return false;
  return d->kind!=37||z->mRow==p->mRow||zd->kind==44||zd->kind==46;}
 return land&&(z->mRow==p->mRow||zd->kind==44||zd->kind==46);
}
bool ShooterGrowth3Land41(Projectile*p,int row)
{
 if(!ShooterGrowth3Projectile41(p))return false;Shooter33ProjectileKey41 key(p);const auto shot=*GetNativeProjectileData(p);
 if(shot.kind==180){const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;
  if(!CanApplyNativeSourceCherry269ExplosionAt(key.board,x,y,row,5,shot.sourceFromType41,shot.damage))return true;
  (void)ApplyNativeSourceCherry269ExplosionAt(key.board,x,y,row,5,shot.sourceFromType41,shot.damage);
 }else if(shot.kind==20&&key.World())LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if((p=key.P()))p->Die();return true;
}
bool ShooterGrowth3ProjectileHit41(Projectile*p,Zombie*z)
{
 if(!ShooterGrowth3Projectile41(p))return false;if(!Host(p)||p->mDead)return true;
 if(!z)return ShooterGrowth3Land41(p,p->mRow);
 if(!ShooterGrowth3ProjectileTarget41(p,z)||!Shooter33Touches41(p,z))return true;
 Shooter33ProjectileKey41 key(p);Shooter33ZombieKey41 victim(z);const auto shot=*GetNativeProjectileData(p);
 if(shot.kind==180){NativePoisonRecipient41 target;
  if(!CaptureNativePoisonRecipient41(z,target)||!CanSetNativeSourceJalaed41(z)||!CanApplyNativeSourceKnockBackAllocated41(target,2)||
     !CanApplyNativeSourceCherry269ExplosionAt(key.board,p->mPosX+20,p->mPosY+p->mPosZ+20,z->mRow,5,shot.sourceFromType41,shot.damage))return true;
  if(!RememberFusionRollingHit(GetNativeContext(key.board)->rollingHits,key.uid,victim.uid))return true;
  (void)SetNativeSourceJalaedAllocated41(target);if(!key.World()||!(p=key.P())||!(z=ResolveNativePoisonRecipient41(target)))return true;
  const float distance=GetNativeFusionZombieStatus(z)==10?.3f:.2f;
  (void)ApplyNativeSourceKnockBackAllocated41(target,distance,2);if(!(p=key.P())||!(z=ResolveNativePoisonRecipient41(target)))return true;
  return ShooterGrowth3Land41(p,z->mRow);
 }
 if(!CanApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false))return true;
 if(!RememberFusionRollingHit(GetNativeContext(key.board)->rollingHits,key.uid,victim.uid))return true;
 (void)ApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false);if(!key.World())return true;
 if(shot.kind==20)LawnNet::NetPlaySourceSound284(key.app,80,.5f,1.f);else Shooter33ImpactSound41(key,victim);
 if((p=key.P()))p->Die();return true; // Actual9 PS17 and37 PS7 remain pure visual tails.
}
bool MoveShooterGrowth3Projectile41(Projectile*p)
{
 if(!ShooterGrowth3Projectile41(p))return false;if(!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 const auto*d=GetNativeProjectileData(p);float exist=0;bool expired=false;
 if(!SampleNativeProjectileSourceExist41(p,exist)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,exist,expired))return true;
 const double py=GetNativeFusionPixelsY(p->mBoard),sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
 const double sy=2.3-(p->mPosY+p->mPosZ+20-(p->mBoard->GridToPixelY(0,0)+50))/py,pitch=p->mBoard->StageHasRoof()||GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
 if(expired||sx< -12||sx>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||sy<2.3-pitch/py*(GetNativeFusionRowCount(p->mBoard)-1)-.6||sy>6.5){p->Die();return true;}
 if(d->sourceMovingWay41==3){
  if(!Shooter33Track3Velocity41(p,ShooterGrowth3TrackSearch41,ShooterGrowth3Nearest41))return true;
 }else if(!(p->mBoard->mMainCounter&1)){p->mVelX=float(d->sourceNormalSpeed41*kFusionBasePixelsX*.01);p->mVelY=0;}
 p->mShadowY=p->mPosY+20+float(.7*py);p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
bool CollideShooterGrowth3Projectile41(Projectile*p)
{
 if(!ShooterGrowth3Projectile41(p))return false;if(!Host(p)||p->mDead)return true;Shooter33ProjectileKey41 key(p);
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return true;
 for(auto uid:order){p=key.P();if(!p)return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);
  if(ShooterGrowth3ProjectileTarget41(p,z)&&Shooter33Touches41(p,z))ShooterGrowth3ProjectileHit41(p,z);}
 return true;
}
Projectile*CreateShooterGrowth3Projectile41(Plant*p,uint16_t kind,int raw,float x,float y)
{
 const auto*d=GetNativePlantData(p);if(!p||!d||!Host(p)||p->mDead||!p->mIsOnBoard||raw<0||!FusionUsesSource41Plant(d->kind)||
  !SourceShooterGrowth3ProjectileOrigin41(d->kind,kind)||!EnsureNativeProjectileVisuals(p->mBoard,kind))return nullptr;
 NativeProjectileData shot;shot.kind=kind;shot.damage=raw;const uint8_t way=kind==20||kind==37?3:0;
 if(!PrepareNativeProjectileSource41(shot,d->kind,way)||!MarkNativeSourceCapturedAttack41(shot,p))return nullptr;
 const auto type=NativeProjectileMetadataType(shot);const auto motion=way==3?MOTION_HOMING:MOTION_STRAIGHT;
 if(!NativeProjectileMetadataValid(shot,type,motion))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,type);if(!q)return nullptr;
 q->mMotionType=motion;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelX=q->mVelY=q->mVelZ=q->mAccZ=0;q->mShadowY=y;
 q->mRotation=q->mRotationSpeed=0;q->mTargetZombieID=ZOMBIEID_NULL;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}return q;
}
}
bool IsNativeSourceShooterGrowth3Projectile41(const Projectile*p){return ShooterGrowth3Projectile41(p);}
