namespace {
bool SourceSuperThree41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==919&&FusionUsesSource41Plant(919);}
bool SourceSuperFirePea41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->kind==87&&d->sourceRevision41&&(d->sourceFromType41==919||d->sourceFromType41==962||d->sourceFromType41==999||d->sourceFromType41==5000);}
bool SourceSuperThree41Shot(Plant*p,bool extra)
{
 if(!SourceSuperThree41(p))return false;float x=0,y=0;int raw=0;
 if(!GetNativeSourcePlantNodePoint(p,"headPos2/Shoot",x,y)||!GetNativeSourceAttackDamage41(p,raw)||!EnsureNativeProjectileVisuals(p->mBoard,87))return true;
 x+=.1f*float(PX);const auto emit=[&](int row,uint8_t physical){
  auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,row,PROJECTILE_FIREBALL);if(!q)return;
  q->mMotionType=physical?MOTION_THREEPEATER:MOTION_STRAIGHT;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mShadowY=y;
  q->mVelX=float(6*PX*.01);q->mVelY=q->mVelZ=q->mAccZ=0;q->mRotation=q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
  NativeProjectileData shot;shot.kind=87;shot.damage=raw;shot.specialType=physical;
  if(!PrepareNativeProjectileSource41(shot,919,physical?2:0)||!MarkNativeSourceCapturedAttack41(shot,p)||!AttachNativeTravelProjectile369(p,q,shot))q->Die();
 };
 emit(p->mRow,0);if(!extra){LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1.f);if(p->mRow+1<Rows(p->mBoard))emit(p->mRow+1,5);if(p->mRow>0)emit(p->mRow-1,4);if(p->mRow==0||p->mRow==Rows(p->mBoard)-1)p->mDoSpecialCountdown=21;}
 return true;
}
bool SourceSuperFirePea41Target(const Projectile*p,Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return d&&z->mBoard==p->mBoard&&!z->mDead&&!z->mMindControlled&&z->mRow==p->mRow&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z));}
bool SourceSuperFirePea41Impact(Projectile*p,Zombie*z)
{
 if(!SourceSuperFirePea41(p))return false;if(!Playing(p)||p->mDead||!SourceSuperFirePea41Target(p,z))return true;
 const auto shot=*GetNativeProjectileData(p);auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);
 const uint32_t uid=b->mProjectiles.DataArrayGetID(p),zuid=b->mZombies.DataArrayGetID(z),token=GetNativeSourceZombieData(z)->instanceToken;const uint16_t id=p->mNetId;
 auto*c=GetNativeContext(b);const auto epoch=c->epoch;
 if(!CanApplyNativeSourceProjectileDamage41(p,z,4,shot.damage,shot.sourceFromType41,false)||!RememberFusionRollingHit(c->rollingHits,uid,zuid))return true;
 const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;const int order=p->mRenderOrder+1;
 (void)ApplyNativeSourceProjectileDamage41(p,z,4,shot.damage,shot.sourceFromType41,false);
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||GetNativeContext(b)->epoch!=epoch)return true;
 z=b->mZombies.DataArrayTryToGet(zuid);const auto*zd=GetNativeSourceZombieData(z);if(z&&zd&&zd->instanceToken==token&&!z->mDead)NativeWarmAfterDamage(z);
 LawnNet::NetPlaySourceSound284(app,uint16_t(RandRangeInt(59,60)),.5f,1.f);
 app->AddTodParticle(x,y,order,PARTICLE_FIREBALL_DEATH);LawnNet::NetBroadcastParticle(app,x,y,order,PARTICLE_FIREBALL_DEATH);
 p=b->mProjectiles.DataArrayTryToGet(uid);if(p&&!p->mDead&&p->mNetId==id&&++p->mNumPierced>=3)Retire(p);return true;
}
}
