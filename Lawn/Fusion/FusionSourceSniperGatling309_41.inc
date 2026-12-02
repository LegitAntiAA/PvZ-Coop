// Actual UltimateSniperGatling + Bullet_pea_chomper240. Included after shared
// full-generation projectile keys and source root-collider receivers.
namespace {
bool SniperChomper240_41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==240&&d->sourceFromType41==309&&!d->fireState&&
 !d->isZombieBullet&&!d->sourceShootByZombie41&&(d->sourceMovingWay41==3||d->sourceMovingWay41==16);}
bool SniperChomper240Target41(const Projectile*p,Zombie*z)
{
 const auto*d=GetNativeProjectileData(p);const auto*zd=GetNativeSourceZombieData(z);
 if(!d||!z||z->mDead||!zd||z->mBoard!=p->mBoard||z->mMindControlled||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie||zd->health<=0)return false;
 const auto status=GetNativeFusionZombieStatus(z);
 return d->sourceMovingWay41==3?Shooter33Alive41(z)&&p->mBoard->ZombieTryToGet(p->mTargetZombieID)==z&&(ShooterGroup41Land(status)||status==10):ShooterGroup41Land(status);
}
bool SniperChomper240Hit41(Projectile*p,Zombie*z)
{
 if(!SniperChomper240_41(p))return false;if(!Host(p)||p->mDead)return true;Shooter33ProjectileKey41 key(p);
 if(!z){LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);if((p=key.P()))p->Die();return true;}
 if(!SniperChomper240Target41(p,z)||!Shooter33Touches41(p,z))return true;
 const auto shot=*GetNativeProjectileData(p);Shooter33ZombieKey41 victim(z);
 // Source plays49 before its random/virtual damage branch. PS156 is cosmetic.
 LawnNet::NetPlaySourceSound284(key.app,49,.5f,1.f);if(!(p=key.P())||!(z=victim.Z(false)))return true;
 const bool eaten=!SourceSniper41Boss(GetNativeSourceZombieData(z)->kind)&&RandRangeInt(0,7)==0;
 if(eaten){if(!CanRetireNativeSourceZombie313(z,2))return true;}
 else if(!CanApplyNativeSourceProjectileDamage41(p,z,1,shot.damage,309,false))return true;
 if(!RememberFusionRollingHit(GetNativeContext(key.board)->rollingHits,key.uid,victim.uid))return true;
 if(eaten)(void)RetireNativeSourceZombie313(z,2);else (void)ApplyNativeSourceProjectileDamage41(p,z,1,shot.damage,309,false);
 if((p=key.P()))p->Die();return true;
}
bool MoveSniperChomper240_41(Projectile*p)
{
 if(!SniperChomper240_41(p))return false;if(!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 const auto*d=GetNativeProjectileData(p);float exist=0;bool expired=false;
 if(!SampleNativeProjectileSourceExist41(p,exist)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,exist,expired))return true;
 const double py=GetNativeFusionPixelsY(p->mBoard),sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
 const double sy=2.3-(p->mPosY+p->mPosZ+20-(p->mBoard->GridToPixelY(0,0)+50))/py,pitch=p->mBoard->StageHasRoof()||GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
 if(expired||sx< -12||sx>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||sy<2.3-pitch/py*(GetNativeFusionRowCount(p->mBoard)-1)-.6||sy>6.5){p->Die();return true;}
 if(d->sourceMovingWay41==3){if(!Shooter33Track3Velocity41(p))return true;}
 else{
  p->mVelX=float(std::cos(p->mRotation)*d->sourceNormalSpeed41*kFusionBasePixelsX*.01);
  p->mVelY=float(-std::sin(p->mRotation)*d->sourceNormalSpeed41*.4f*py*.01);
  if(!(p->mBoard->mMainCounter&1)){bool land=false;if(!StepNativeSourceFlatBulletRoof41(p,.02f,land))return true;if(land)return SniperChomper240Hit41(p,nullptr);}
 }
 p->mShadowY=p->mPosY+20+float(.7*py);p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
bool CollideSniperChomper240_41(Projectile*p)
{
 if(!SniperChomper240_41(p))return false;if(!Host(p)||p->mDead)return true;Shooter33ProjectileKey41 key(p);
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return true;
 for(auto uid:order){p=key.P();if(!p)return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);
  if(SniperChomper240Target41(p,z)&&Shooter33Touches41(p,z))SniperChomper240Hit41(p,z);}return true;
}
bool SniperChomper240Rect41(const Projectile*p,Sexy::Rect&r)
{if(!SniperChomper240_41(p))return false;return GetNativeSource41ProjectileRect(p,r);}
Projectile*CreateSniperChomper240_41(Plant*p,const char*muzzle,uint8_t way,bool burst)
{
 Shooter33Owner41 owner(p);float x=0,y=0;int raw=0;
 const auto*d=GetNativePlantData(p);
 if(!owner.World()||!p||p->mDead||!d||d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter||!GetNativeSourcePlantNodePoint(p,muzzle,x,y)||!EnsureNativeProjectileVisuals(p->mBoard,240))return nullptr;
 raw=d->sourceAttack41.damage; // Actual cached backing field, including allocated Glove owner.
 NativeProjectileData next;next.kind=240;next.damage=raw/4;
 if(!PrepareNativeProjectileSource41(next,309,way,0,0)||!MarkNativeSourceCapturedAttackAllocated41(next,owner.key))return nullptr;
 const auto motion=way==3?MOTION_HOMING:MOTION_STRAIGHT;
 if(!NativeProjectileMetadataValid(next,PROJECTILE_PEA,motion))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder,p->mRow,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=motion;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mVelX=q->mVelY=q->mVelZ=q->mAccZ=0;q->mShadowY=y+.7f*float(GetNativeFusionPixelsY(p->mBoard));
 q->mRotation=q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 // Real SetBullet has no Plant/fromPlant argument; only Shoot2 assigns target.
 q->mTargetZombieID=burst?ZOMBIEID_NULL:p->mTargetZombieID;
 if(!AttachNativeTravelProjectile369(p,q,next)){q->Die();return nullptr;}
 if(burst){q->mRotation=RandRangeFloat(-15.f,15.f)*float(pi/180.);GetNativeProjectileData(q)->sourceNormalSpeed41=RandRangeFloat(12.f,14.f);}
 return q;
}
bool Sniper309Queue41(const Shooter33Owner41&owner,SourceDelayedAction41 action,float wait)
{
 if(!owner.World()||!owner.P())return true;action.initialNativeTick=owner.key.board->mMainCounter;action.remaining=wait;
 if(!SourceDelayedAction41Valid(action))return false;GetNativeContext(owner.key.board)->sourceDelayedActions41.push_back(action);return true;
}
bool Sniper309Nut41(const Shooter33Owner41&owner)
{
 auto*p=owner.P();if(!p)return true;const int col=p->mPlantCol,row=p->mRow;
 if(!CanCreateNativeSourceFreeSet41(owner.key.board,255)||!CanCreateNativeSourceBigWallNut255_41(owner.key.board))return false;
 auto*child=TryCreateNativeSourceFreeSet41(owner.key.board,col,row,255);if(!child)return false;Shooter33Owner41 nut(child);
 if(!(p=owner.P())||!(child=nut.P()))return true;
 // The genuine Dictionary reference stays shared after the owner's Destroy.
 if(!ShareNativeSourcePlantDamageDictionary41(p,child)||!ModifyNativeSourcePlantDamage41(child,53,0.f,false))return false;
 child=nut.P();return !child||BindNativeSourceBigNutFixedKnockBack41(child);
 // The actual wallnutSprite replacement is a deferred cosmetic-only tail.
}
bool Sniper309Continuation41(const Shooter33Owner41&owner,SourceDelayedAction41 action)
{
 auto*p=owner.P();if(!p)return true;
 if(action.index<8){
  for(unsigned i=0;i<3;++i){p=owner.P();if(!p)return true;const char*muzzle=RandRangeInt(0,1)?"rightWeapon/paokou3_mid2":"leftWeapon/paokou3_mid";
   if(!CreateSniperChomper240_41(p,muzzle,16,true))return false;}
  ++action.index;return Sniper309Queue41(owner,action,.05f);
 }
 if(!Sniper309Nut41(owner))return false;
 if(action.index==8){++action.index;return Sniper309Queue41(owner,action,.1f);}return true;
}
bool Sniper309SuperShoot41(Plant*p)
{
 Shooter33Owner41 owner(p);if(!owner.bound)return false;SourceDelayedAction41 action;action.kind=SourceDelayedAction41Kind::SniperGatling309Burst;
 action.epoch=owner.key.epoch;action.lifetimeSerial=owner.key.lifetimeSerial;action.ownerFullUid=owner.key.fullUid;
 action.ownerToken=owner.key.instanceToken;action.ownerNetId=owner.net;action.capturedReport=309;
 return Sniper309Continuation41(owner,action);
}
void ResumeSniper309_41(Board*b,const SourceDelayedAction41&action)
{
 const auto*c=GetNativeContext(b);
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!c||c->adventureTeardown||c->epoch!=action.epoch||c->lifetimeSerial!=action.lifetimeSerial||
    action.kind!=SourceDelayedAction41Kind::SniperGatling309Burst||!SourceDelayedAction41Valid(action))return;
 // Cancellation token is OnDestroy. A living allocated glove-held Plant still
 // owns its coroutine; ResolveNativeAttributePlant41 would incorrectly drop it.
 auto*p=b->mPlants.DataArrayTryToGet(action.ownerFullUid);const auto*d=GetNativePlantData(p);
 if(!p||p->mDead||!d||d->kind!=309||!FusionUsesSource41Plant(309)||d->instanceToken!=action.ownerToken||p->mNetId!=action.ownerNetId)return;
 (void)Sniper309Continuation41(Shooter33Owner41(p),action);
}
}
