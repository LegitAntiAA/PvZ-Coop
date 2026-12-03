// Actual4.1 Bullet_ironPea_curse229. Reuses genuine common straight-bullet
// root collider, reflection/Shieldshroom/Pumpkin and fifty-Hz movement owner.
bool IsNativeSourceCursePea22941(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);return p&&d&&d->kind==229&&d->sourceRevision41&&
  (d->sourceFromType41==-1||NativeSourceProjectilePhysicalMode41(*d))&&!d->sourceParentId41&&!d->sourceParentToken41&&
  NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
}
bool CanCreateNativeSourceCursePea22941(Board*b,int row,int raw,uint8_t way,bool enemy,bool shootByZombie)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||!GetNativeContext(b)||
  row<0||row>=GetNativeFusionRowCount(b)||raw<0||(way!=0&&way!=6)||!b->mProjectiles.mBlock||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return false;
 NativeProjectileData d;d.kind=229;d.damage=raw;d.isZombieBullet=enemy;d.sourceNormalSpeed41=shootByZombie?6.f:12.f;
 if(!PrepareNativeProjectileSource41(d,-1,way))return false;d.sourceShootByZombie41=shootByZombie;
 if(!NativeProjectileMetadataValid(d,PROJECTILE_PEA,way==6?MOTION_BACKWARDS:MOTION_STRAIGHT)||!EnsureNativeProjectileVisuals(b,229))return false;
 for(uint16_t sound:{0,1,2})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;return true;
}
Projectile* CreateNativeSourceCursePea22941(Board*b,int row,float x,float y,int raw,uint8_t way,bool enemy,bool shootByZombie)
{
 if(!std::isfinite(x)||!std::isfinite(y)||!CanCreateNativeSourceCursePea22941(b,row,raw,way,enemy,shootByZombie))return nullptr;
 NativeProjectileData d;d.kind=229;d.damage=raw;d.isZombieBullet=enemy;d.sourceNormalSpeed41=shootByZombie?6.f:12.f;
 if(!PrepareNativeProjectileSource41(d,-1,way))return nullptr;d.sourceShootByZombie41=shootByZombie;
 auto*p=b->mProjectiles.DataArrayAlloc();if(!p)return nullptr;
 p->ProjectileInitialize(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_PEA);
 p->mMotionType=way==6?MOTION_BACKWARDS:MOTION_STRAIGHT;if(!AttachNativeProjectile(b,p,d)){p->Die();return nullptr;}
 p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=p->mVelY=p->mVelZ=p->mAccZ=0;
 p->mVelX=(way==6?-1.f:1.f)*d.sourceNormalSpeed41*float(kFusionBasePixelsX)*.01f;
 p->mProjectileAge=p->mNumPierced=0;p->mRotation=p->mRotationSpeed=0;
 p->mShadowY=y+CursePeaShadow22941*float(GetNativeFusionPixelsY(b));p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 GetNativeContext(b)->sourceFlatShootingFloat41[b->mProjectiles.DataArrayGetID(p)]=.3f;return p;
}
bool ApplyNativeSourceCursePea229Plant41(Projectile*p,Plant*target)
{
 if(!PortalPea114Host(p)||!IsNativeSourceCursePea22941(p)||!target)return false;const ShotKey key(p);const PlantKey victim(target);
 if(!SetNativeSourcePlantCurse41(target,.5f,false))return false;target=victim.Get();if(!target)return true;
 ApplyNativeSourcePlantDamage(target,key.data.damage,0);
 if((target=victim.Get()))target->mEatenFlashCountdown=(std::max)(target->mEatenFlashCountdown,20);
 return true; // Caller owns the actual PM152 deferred + sound0..2 + Die tail.
}
bool ApplyNativeSourceCursePea229Zombie41(Projectile*p,Zombie*z)
{
 if(!PortalPea114Host(p)||!IsNativeSourceCursePea22941(p)||!z)return false;const ShotKey key(p,z);
 if(!CanApplyNativeSourceProjectileDamage41(p,z,0,key.data.damage,key.data.sourceFromType41,false)||!ApplyNativeSourceProjectileDamage41(p,z,0,key.data.damage,key.data.sourceFromType41,false))return false;
 // This leaf inherits Bullet.HitZombie verbatim: PlaySound(target), then Die.
 // Its PM152 and Curse103 are HitPlant/HitLand only.
 ImpactSound(key);if((p=key.P()))p->Die();return true;
}
bool StepNativeSourceCursePea229Land41(Projectile*p,bool&landed)
{
 landed=false;if(!PortalPea114Host(p)||!IsNativeSourceCursePea22941(p))return false;
 auto*c=GetNativeContext(p->mBoard);auto i=c->sourceFlatShootingFloat41.find(p->mBoard->mProjectiles.DataArrayGetID(p));if(i==c->sourceFlatShootingFloat41.end())return false;
 const float x=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/float(kFusionBasePixelsX)-4.8f;
 if(p->mBoard->StageHasRoof()&&x<1.5f){i->second-=.02f*(p->mVelX/(float(kFusionBasePixelsX)*.01f)*.22f);
  if(i->second<0){const ShotKey key(p);landed=true;LawnNet::NetPlaySourceSound284(key.w.app,uint16_t(Sexy::Rand(3)),.5f,1.f);
   // Actual ParticleManager152 is explicitly deferred, never another effect.
   if((p=key.P()))p->Die();}}
 return true;
}
