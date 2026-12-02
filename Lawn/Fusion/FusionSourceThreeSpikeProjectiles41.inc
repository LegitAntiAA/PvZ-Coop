// Genuine Bullet_threeSpike: literal Shieldless4 damage, independent of Damage.
namespace {
bool ThreeSpikeProjectile41(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==12&&d->sourceFromType41==-1&&
  !d->isZombieBullet&&!d->sourceShootByZombie41&&(d->sourceMovingWay41==0||d->sourceMovingWay41==2);
}
bool ThreeSpikeTarget41(const Projectile*p,Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&d&&z->mBoard==p->mBoard&&!z->mMindControlled&&
  d->collisionLayer41==MiasmaSourceLayer41::Zombie&&GetNativeFusionZombieHealth(z)>0&&
  (z->mRow==p->mRow||d->kind==44||d->kind==46)&&ShooterGroup41Land(GetNativeFusionZombieStatus(z));
}
bool ThreeSpikeRect41(const Projectile*p,Sexy::Rect&r)
{
 if(!ThreeSpikeProjectile41(p))return false;std::array<MiasmaPoint41,4> v;if(!Shooter33Box41(p,v))return false;
 float loX=v[0].x,hiX=loX,loY=v[0].y,hiY=loY;for(unsigned i=1;i<4;++i){loX=(std::min)(loX,v[i].x);hiX=(std::max)(hiX,v[i].x);loY=(std::min)(loY,v[i].y);hiY=(std::max)(hiY,v[i].y);}
 const int x=int(std::floor(loX)),y=int(std::floor(loY));r=Sexy::Rect(x,y,int(std::ceil(hiX))-x+1,int(std::ceil(hiY))-y+1);return true;
}
bool ThreeSpikeImpact41(Projectile*p,Zombie*z)
{
 if(!ThreeSpikeProjectile41(p))return false;if(!Host(p)||p->mDead||!ThreeSpikeTarget41(p,z)||!Shooter33Touches41(p,z))return true;
 Shooter33ProjectileKey41 key(p);Shooter33ZombieKey41 victim(z);
 const auto kind=GetNativeSourceZombieData(z)->kind;
 // Actual CLR inheritance checks, independent of the IsDriverZombie tag.
 constexpr uint16_t vehicleClasses[]={16,18,31,112,201,216,321,322,323,333,334,335};
 bool car=false;for(auto vehicle:vehicleClasses)if(vehicle==kind){car=true;break;}
 if(!CanApplyNativeSourceProjectileDamage41(p,z,4,5,-1,false)||
    !RememberFusionRollingHit(GetNativeContext(key.board)->rollingHits,key.uid,victim.uid))return true;
 (void)ApplyNativeSourceProjectileDamage41(p,z,4,5,-1,false);
 if(!key.World()||!(p=key.P())||!(z=victim.Z(false)))return true;
 if(car){
  // Source reads body maximum AFTER the first virtual hit. Armor maxima are
  // excluded. Ordinary Adventure has no GetResult(30,2) modifier.
  const int raw=int(float(z->mBodyMaxHealth)*.3f);
  (void)ApplyNativeSourceProjectileDamage41(p,z,4,raw,-1,false);
  if((p=key.P()))p->Die();
 }
 Shooter33ImpactSound41(key,victim);if((p=key.P())){
  ++p->mNumPierced;if(p->mNumPierced>=GetNativeProjectileData(p)->sourcePierceMaxHits41)p->Die();
 }return true;
}
bool MoveThreeSpike41(Projectile*p)
{
 if(!ThreeSpikeProjectile41(p))return false;if(!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 const auto*d=GetNativeProjectileData(p);float exist=0;bool expired=false;
 if(!SampleNativeProjectileSourceExist41(p,exist)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,exist,expired))return true;
 const double py=GetNativeFusionPixelsY(p->mBoard),sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
 const double sy=2.3-(p->mPosY+20-(p->mBoard->GridToPixelY(0,0)+50))/py,pitch=p->mBoard->StageHasRoof()||GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
 if(expired||sx< -12||sx>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||sy<2.3-pitch/py*(GetNativeFusionRowCount(p->mBoard)-1)-.6||sy>6.5){p->Die();return true;}
 if(!(p->mBoard->mMainCounter&1)){
  bool land=false;if(!StepNativeSourceFlatBulletRoof41(p,.02f,land))return true;
  if(land){LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(0,2)),.5f,1.f);p->Die();return true;}
  p->mVelX=float(d->sourceNormalSpeed41*kFusionBasePixelsX*.01);p->mVelY=0;
  if(d->sourceMovingWay41==2){float step=0;
   if(!TryGetFusionSource41ThreeStep(Shooter33LandY41(p->mBoard,p->mPosX+20,p->mRow)-float(py),p->mPosY+20,d->sourceNormalSpeed41,step))return true;
   p->mVelY=step;
  }
 }
 p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mShadowY=p->mPosY+20+float(.7*py);p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
bool CollideThreeSpike41(Projectile*p)
{
 if(!ThreeSpikeProjectile41(p))return false;if(!Host(p)||p->mDead)return true;Shooter33ProjectileKey41 key(p);
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return true;
 for(auto uid:order){p=key.P();if(!p)return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);
  if(ThreeSpikeTarget41(p,z)&&Shooter33Touches41(p,z))ThreeSpikeImpact41(p,z);}
 return true;
}
}
Projectile* CreateNativeSourceThreeSpikeShot41(Plant*p,float x,float y,int row,uint8_t way)
{
 const auto*d=GetNativePlantData(p);if(!p||!d||d->kind!=1064||!FusionUsesSource41Plant(1064)||!Host(p)||p->mDead||
  !p->mIsOnBoard||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||(way!=0&&way!=2)||row<0||row>=GetNativeFusionRowCount(p->mBoard)||
  !std::isfinite(x)||!std::isfinite(y)||!EnsureNativeProjectileVisuals(p->mBoard,12))return nullptr;
 NativeProjectileData shot;shot.kind=12;shot.damage=5;shot.specialType=way==2?(row<p->mRow?kFusionThreeUpper:kFusionThreeLower):0;
 if(!PrepareNativeProjectileSource41(shot,-1,way))return nullptr;shot.sourcePierceMaxHits41=(std::numeric_limits<int>::max)();
 const auto motion=way==2?MOTION_THREEPEATER:MOTION_STRAIGHT;if(!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,motion))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,row,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=motion;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=0;q->mShadowY=y;
 q->mVelX=float(shot.sourceNormalSpeed41*kFusionBasePixelsX*.01);q->mVelY=0;q->mRotation=q->mRotationSpeed=0;
 q->mX=int(q->mPosX);q->mY=int(q->mPosY);if(!AttachNativeProjectile(p->mBoard,q,shot)){q->Die();return nullptr;}
 GetNativeContext(p->mBoard)->sourceFlatShootingFloat41[p->mBoard->mProjectiles.DataArrayGetID(q)]=.3f;return q;
}
