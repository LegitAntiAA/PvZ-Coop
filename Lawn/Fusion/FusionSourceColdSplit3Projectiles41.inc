// Actual Bullet_icePeach129, Bullet_iceSpark18 and smallIceSpark_sp208 leaves.
namespace {
bool ColdSplit3Projectile41(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&!d->isZombieBullet&&!d->sourceShootByZombie41&&!d->fireState&&
  (NativeSourceProjectilePhysicalMode41(*d)&&(d->kind==129||d->kind==18||d->kind==208)||
   (d->kind==129&&d->sourceFromType41==237&&(d->sourceMovingWay41==0||d->sourceMovingWay41==5))||
   ((d->kind==18||d->kind==208)&&d->sourceFromType41==987&&d->sourceMovingWay41==0));
}
bool ColdSplit3Rect41(const Projectile*p,Sexy::Rect&r)
{
 if(!ColdSplit3Projectile41(p))return false;std::array<MiasmaPoint41,4> v;if(!Shooter33Box41(p,v))return false;
 float loX=v[0].x,hiX=loX,loY=v[0].y,hiY=loY;for(unsigned i=1;i<4;++i){loX=(std::min)(loX,v[i].x);hiX=(std::max)(hiX,v[i].x);loY=(std::min)(loY,v[i].y);hiY=(std::max)(hiY,v[i].y);}
 const int x=int(std::floor(loX)),y=int(std::floor(loY));r=Sexy::Rect(x,y,int(std::ceil(hiX))-x+1,int(std::ceil(hiY))-y+1);return true;
}
bool ColdSplit3Target41(const Projectile*p,Zombie*z)
{
 if(const auto*physical=GetNativeProjectileData(p);physical&&NativeSourceProjectilePhysicalMode41(*physical))return NativeSourceCurrentMovementCanHit41(p,z);
 const auto*d=GetNativeProjectileData(p);const auto*zd=GetNativeSourceZombieData(z);
 if(!d||!z||z->mDead||!zd||p->mBoard!=z->mBoard||z->mMindControlled||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie||GetNativeFusionZombieHealth(z)<=0||
    !ShooterGroup41Land(GetNativeFusionZombieStatus(z)))return false;
 return d->sourceMovingWay41==5||z->mRow==p->mRow||zd->kind==44||zd->kind==46;
}
bool ColdSplit3Impact41(Projectile*p,Zombie*z)
{
 if(!ColdSplit3Projectile41(p))return false;if(!Host(p)||p->mDead||!ColdSplit3Target41(p,z)||!Shooter33Touches41(p,z))return true;
 Shooter33ProjectileKey41 key(p);Shooter33ZombieKey41 victim(z);const auto shot=*GetNativeProjectileData(p);
 const int type=shot.kind==208?5:3;
 if(!CanApplyNativeSourceProjectileDamage41(p,z,type,shot.damage,shot.sourceFromType41,false)||
    !RememberFusionRollingHit(GetNativeContext(key.board)->rollingHits,key.uid,victim.uid))return true;
 int raw=shot.damage;bool damage=true;
 if(shot.kind==208){
  if(z->mIceTrapCounter>0){if(raw>(std::numeric_limits<int>::max)()/4)return true;raw*=4;(void)UnfreezeNativeSource41(z);}
  else if(z->mChilledCounter>0)(void)ApplyNativeColdFreeze(z,400,0);
  else damage=false; // Actual208 has no damage branch without Freeze or Cold.
 }else{
  AddNativeColdLevel(z,5,0);if(!key.World()||!(p=key.P())||!(z=victim.Z(false)))return true;
  if(shot.kind==18)(void)ApplyNativeColdSlowFor41(z,100,0);
  if(!key.World()||!(p=key.P())||!(z=victim.Z(false)))return true;
  if(z->mIceTrapCounter>0||shot.kind==18&&z->mChilledCounter<=0){if(raw>(std::numeric_limits<int>::max)()/4)return true;raw*=4;}
 }
 if(!key.World()||!(p=key.P())||!(z=victim.Z(false)))return true;
 if(damage)(void)ApplyNativeSourceProjectileDamage41(p,z,type,raw,shot.sourceFromType41,false);
 Shooter33ImpactSound41(key,victim);if(!(p=key.P()))return true;
 ++p->mNumPierced;if(p->mNumPierced>=shot.sourcePierceMaxHits41)p->Die();return true;
 // Genuine ParticleManager24 is a deferred cosmetic; no legacy numeric alias.
}
bool MoveColdSplit3_41(Projectile*p)
{
 if(!ColdSplit3Projectile41(p))return false;if(!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 auto*d=GetNativeProjectileData(p);float exist=0;bool expired=false;
 if(!SampleNativeProjectileSourceExist41(p,exist)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,exist,expired))return true;
 const double py=GetNativeFusionPixelsY(p->mBoard),sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
 const double sy=2.3-(p->mPosY+20-(p->mBoard->GridToPixelY(0,0)+50))/py,pitch=p->mBoard->StageHasRoof()||GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
 if(expired||sx< -12||sx>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||sy<2.3-pitch/py*(GetNativeFusionRowCount(p->mBoard)-1)-.6||sy>6.5){p->Die();return true;}
 if(!(p->mBoard->mMainCounter&1)){
  const float angle=d->sourceMovingWay41==5?p->mRotation:0.f;
  p->mVelX=float(std::cos(angle)*d->sourceNormalSpeed41*kFusionBasePixelsX*.01);p->mVelY=float(-std::sin(angle)*d->sourceNormalSpeed41*py*.01);
 }
 p->mShadowY=p->mPosY+20+float(.7*py);p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
bool CollideColdSplit3_41(Projectile*p)
{
 if(!ColdSplit3Projectile41(p))return false;if(!Host(p)||p->mDead)return true;Shooter33ProjectileKey41 key(p);
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return true;
 for(auto uid:order){p=key.P();if(!p)return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);
  if(ColdSplit3Target41(p,z)&&Shooter33Touches41(p,z))ColdSplit3Impact41(p,z);}
 return true;
}
}
Projectile*CreateNativeSourceColdSplit3_41(Plant*p,uint16_t kind,int raw,float x,float y,float angle,uint8_t way)
{
 const auto*d=GetNativePlantData(p);
 if(!p||!d||!Host(p)||p->mDead||!p->mIsOnBoard||!FusionUsesSource41Plant(d->kind)||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||
    raw<0||!std::isfinite(angle)||!EnsureNativeProjectileVisuals(p->mBoard,kind)||
    !(d->kind==237&&kind==129&&(way==0||way==5)||d->kind==987&&(kind==18||kind==208)&&way==0))return nullptr;
 NativeProjectileData shot;shot.kind=kind;shot.damage=raw;shot.sourceNormalSpeed41=kind==208?12.f:6.f;
 if(!PrepareNativeProjectileSource41(shot,d->kind,way)||!MarkNativeSourceCapturedAttack41(shot,p))return nullptr;
 shot.sourcePierceMaxHits41=kind==208?(std::numeric_limits<int>::max)():3;
 const auto motion=way==5?MOTION_STAR:MOTION_STRAIGHT;if(!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,motion))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=motion;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=0;q->mShadowY=y;
 q->mVelX=float(std::cos(angle)*shot.sourceNormalSpeed41*kFusionBasePixelsX*.01);q->mVelY=float(-std::sin(angle)*shot.sourceNormalSpeed41*GetNativeFusionPixelsY(p->mBoard)*.01);
 q->mRotation=angle;q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}return q;
}
