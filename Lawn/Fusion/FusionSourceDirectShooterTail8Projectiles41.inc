// Actual AllPeater Bullet_pea0; the existing Way2 mover and Bullet0 impact
// remain shared. This leaf only binds its real origin, geometry and factory.
namespace {
bool DirectTail8Pea41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==0&&(d->sourceFromType41==1347||d->sourceFromType41==979)&&
 !d->fireState&&!d->sourceShootByZombie41&&!d->isZombieBullet&&(d->sourceMovingWay41==0||d->sourceMovingWay41==2);}
bool DirectTail8PeaTarget41(const Projectile*p,Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&d&&z->mBoard==p->mBoard&&!z->mMindControlled&&
 d->health>0&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&ShooterGroup41Land(GetNativeFusionZombieStatus(z))&&
 (z->mRow==p->mRow||d->kind==44||d->kind==46);
}
bool DirectTail8PeaRect41(const Projectile*p,Sexy::Rect&r)
{if(!DirectTail8Pea41(p))return false;return GetNativeSource41ProjectileRect(p,r);}
bool MoveDirectTail8Pea41(Projectile*p)
{
 if(!DirectTail8Pea41(p))return false;if(!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 const auto*d=GetNativeProjectileData(p);float age=0;bool expired=false;
 if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,age,expired))return true;
 const double py=GetNativeFusionPixelsY(p->mBoard),sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
 const double sy=2.3-(p->mPosY+p->mPosZ+20-(p->mBoard->GridToPixelY(0,0)+50))/py,pitch=p->mBoard->StageHasRoof()||GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
 if(expired||sx< -12||sx>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||sy<2.3-pitch/py*(GetNativeFusionRowCount(p->mBoard)-1)-.6||sy>6.5){p->Die();return true;}
 if(d->sourceMovingWay41==2){(void)MoveNativeSourceWay2_41(p);return true;}
 const float speed=d->sourceNormalSpeed41;
 if(!(p->mBoard->mMainCounter&1)){p->mVelX=speed*float(kFusionBasePixelsX)*.01f;p->mVelY=0;
  bool land=false;if(!StepNativeSourceFlatBulletRoof41(p,.02f,land))return true;if(land)return SourcePlainPeaHit41(p,nullptr);}
 p->mShadowY=p->mPosY+20+.7f*float(py);p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
bool DirectTail8PeaHit41(Projectile*p,Zombie*z)
{if(!DirectTail8Pea41(p))return false;if(z&&(!DirectTail8PeaTarget41(p,z)||!Shooter33Touches41(p,z)))return true;return SourcePlainPeaHit41(p,z);}
bool CollideDirectTail8Pea41(Projectile*p)
{
 if(!DirectTail8Pea41(p))return false;if(!Host(p)||p->mDead)return true;Shooter33ProjectileKey41 owner(p);
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return true;
 for(auto uid:order){p=owner.P();if(!p)return true;auto*z=owner.board->mZombies.DataArrayTryToGet(uid);
  if(DirectTail8PeaTarget41(p,z)&&Shooter33Touches41(p,z))(void)SourcePlainPeaHit41(p,z);}return true;
}
Projectile*CreateDirectTail8Pea41(Plant*p,float x,float y,int row,uint8_t way,int raw)
{
 Shooter33Owner41 owner(p);if(!owner.World()||!p||p->mDead||(GetNativePlantData(p)->kind!=1347&&GetNativePlantData(p)->kind!=979)||raw<0||
  row<0||row>=GetNativeFusionRowCount(p->mBoard)||(way!=0&&(way!=2||GetNativePlantData(p)->kind!=1347))||!EnsureNativeProjectileVisuals(p->mBoard,0))return nullptr;
 NativeProjectileData shot;shot.kind=0;shot.damage=raw;
 if(!PrepareNativeProjectileSource41(shot,GetNativePlantData(p)->kind,way)||!MarkNativeSourceCapturedAttackAllocated41(shot,owner.key))return nullptr;
 const auto motion=way==2?MOTION_THREEPEATER:MOTION_STRAIGHT;
 if(!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,motion))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,row,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=motion;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mShadowY=y;
 q->mVelX=q->mVelY=q->mVelZ=q->mAccZ=0;q->mRotation=q->mRotationSpeed=0;q->mTargetZombieID=ZOMBIEID_NULL;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 // SetBullet receives no Plant/fromPlant argument; actual report is its caller.
 if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}return q;
}
}
