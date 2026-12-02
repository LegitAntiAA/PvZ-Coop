// Actual261/262 classes and MoveWay_free5. Async BulletUpdate only smooths
// rotation to zero at FixedUpdate; elapsed lifetime and normalSpeed are the
// already canonical source fields. Board destruction cancels this updater.
namespace {
bool Jala312Projectile41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->sourceFromType41==312&&(d->kind==261||d->kind==262)&&d->sourceMovingWay41==5&&!d->fireState&&!d->isZombieBullet&&!d->sourceShootByZombie41;}
bool Jala312Target41(const Projectile*p,Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&d&&z->mBoard==p->mBoard&&!z->mMindControlled&&d->health>0&&
 d->collisionLayer41==MiasmaSourceLayer41::Zombie&&ShooterGroup41Land(GetNativeFusionZombieStatus(z));}
bool Jala312Hit41(Projectile*p,Zombie*z)
{
 if(!Jala312Projectile41(p))return false;if(!Host(p)||p->mDead)return true;Shooter33ProjectileKey41 owner(p);
 if(z){if(!Jala312Target41(p,z)||!Shooter33Touches41(p,z))return true;Shooter33ZombieKey41 victim(z);const auto shot=*GetNativeProjectileData(p);
  if(!CanApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,312,false))return true;
  if(!RememberFusionRollingHit(GetNativeContext(owner.board)->rollingHits,owner.uid,victim.uid))return true;
  (void)ApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,312,false);if(!owner.World())return true;
  LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(59,60)),.5f,1.f);
  if((p=owner.P())){++p->mNumPierced;if(shot.kind==261||p->mNumPierced>=shot.sourcePierceMaxHits41)p->Die();}return true;
 }
 LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(59,60)),.5f,1.f);if((p=owner.P()))p->Die();return true;
 // Both HitZombie bodies create the genuine PS33;262 OnDeath's left-edge
 // PS73 is cosmetic. No unrelated legacy effect-number resource is used.
}
bool MoveJala312Projectile41(Projectile*p)
{
 if(!Jala312Projectile41(p))return false;if(!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 const auto*d=GetNativeProjectileData(p);float age=0;bool expired=false;
 if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(5,age,expired))return true;
 const double py=GetNativeFusionPixelsY(p->mBoard),sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
 const double sy=2.3-(p->mPosY+p->mPosZ+20-(p->mBoard->GridToPixelY(0,0)+50))/py,pitch=p->mBoard->StageHasRoof()||GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
 if(expired||sx< -12||sx>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||sy<2.3-pitch/py*(GetNativeFusionRowCount(p->mBoard)-1)-.6||sy>6.5){p->Die();return true;}
 if(!(p->mBoard->mMainCounter&1)){
  // Mathf.LerpAngle(rb.rotation,0,Time.fixedDeltaTime), actual YieldFixed.
  float degrees=p->mRotation*float(180./pi),delta=std::fmod(-degrees,360.f);if(delta<0)delta+=360;if(delta>180)delta-=360;
  degrees+=delta*.02f;p->mRotation=degrees*float(pi/180.);
  p->mVelX=float(std::cos(p->mRotation)*d->sourceNormalSpeed41*kFusionBasePixelsX*.01);
  p->mVelY=float(-std::sin(p->mRotation)*d->sourceNormalSpeed41*py*.01);
 }
 p->mShadowY=p->mPosY+20+.7f*float(py);p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
bool CollideJala312Projectile41(Projectile*p)
{
 if(!Jala312Projectile41(p))return false;if(!Host(p)||p->mDead)return true;Shooter33ProjectileKey41 owner(p);
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return true;
 for(auto uid:order){p=owner.P();if(!p)return true;auto*z=owner.board->mZombies.DataArrayTryToGet(uid);
  if(Jala312Target41(p,z)&&Shooter33Touches41(p,z))(void)Jala312Hit41(p,z);}return true;
}
bool Jala312Rect41(const Projectile*p,Sexy::Rect&r)
{
 if(!Jala312Projectile41(p))return false;std::array<MiasmaPoint41,4>v;if(!Shooter33Box41(p,v)){r={0,0,0,0};return true;}
 float x=v[0].x,y=v[0].y,right=x,bottom=y;for(unsigned i=1;i<4;++i){x=(std::min)(x,v[i].x);y=(std::min)(y,v[i].y);right=(std::max)(right,v[i].x);bottom=(std::max)(bottom,v[i].y);}
 r={int(std::floor(x)),int(std::floor(y)),int(std::ceil(right)-std::floor(x)),int(std::ceil(bottom)-std::floor(y))};return true;
}
Projectile*CreateJala312Projectile41(Plant*p,uint16_t kind,int raw,float x,float y,float angle)
{
 Shooter33Owner41 owner(p);if(!owner.World()||!p||p->mDead||!EnsureNativeProjectileVisuals(p->mBoard,kind))return nullptr;
 NativeProjectileData shot;shot.kind=kind;shot.damage=raw;shot.sourceNormalSpeed41=kind==261?11.f:6.f;
 if(!PrepareNativeProjectileSource41(shot,312,5,0,kind==262?18.9f:0.f))return nullptr;
 shot.sourcePierceMaxHits41=kind==262?99999:0;
 if(!MarkNativeSourceCapturedAttackAllocated41(shot,owner.key))return nullptr;
 // Shoot1 explicitly assigns Bullet.from=plant, independently of capturedraw.
 shot.sourceParentId41=p->mNetId;shot.sourceParentToken41=owner.key.instanceToken;
 if(!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,MOTION_STAR))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=MOTION_STAR;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mShadowY=y;q->mVelZ=q->mAccZ=0;q->mRotation=(angle-angle*.02f)*float(pi/180.); // Async BulletUpdate runs its first LerpAngle immediately.q->mRotationSpeed=0;
 q->mVelX=float(std::cos(q->mRotation)*shot.sourceNormalSpeed41*kFusionBasePixelsX*.01);q->mVelY=float(-std::sin(q->mRotation)*shot.sourceNormalSpeed41*GetNativeFusionPixelsY(p->mBoard)*.01);
 q->mTargetZombieID=ZOMBIEID_NULL;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}return q;
}
}
