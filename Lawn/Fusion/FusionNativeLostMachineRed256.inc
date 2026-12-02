// Actual Bullet_lostMachine_red256 normal0/6 entry emitted by99. Included
// beside the same full-generation projectile keys and straight receiver.
bool IsNativeSourceLostMachineRed256(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return p&&d&&d->kind==256&&d->sourceRevision41&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
bool CanCreateNativeSourceLostMachineRed256(Board*b,int row,int raw,uint8_t way,bool enemy)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||!GetNativeContext(b)||
  row<0||row>=GetNativeFusionRowCount(b)||raw<0||(way!=0&&way!=6)||!b->mProjectiles.mBlock||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return false;
 NativeProjectileData d;d.kind=256;d.damage=raw;d.isZombieBullet=enemy;d.sourceShootByZombie41=true;
 return PrepareNativeProjectileSource41(d,-1,way)&&NativeProjectileMetadataValid(d,PROJECTILE_PEA,way==6?MOTION_BACKWARDS:MOTION_STRAIGHT)&&EnsureNativeProjectileVisuals(b,256)&&EnsureNativeSourceEffect269(b,116);
}
Projectile* CreateNativeSourceLostMachineRed256(Board*b,int row,float x,float y,int raw,uint8_t way,bool enemy)
{
 if(!std::isfinite(x)||!std::isfinite(y)||!CanCreateNativeSourceLostMachineRed256(b,row,raw,way,enemy))return nullptr;
 NativeProjectileData d;d.kind=256;d.damage=raw;d.isZombieBullet=enemy;d.sourceShootByZombie41=true;if(!PrepareNativeProjectileSource41(d,-1,way))return nullptr;
 auto*p=b->mProjectiles.DataArrayAlloc();if(!p)return nullptr;
 p->ProjectileInitialize(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_PEA);
 p->mMotionType=way==6?MOTION_BACKWARDS:MOTION_STRAIGHT;if(!AttachNativeProjectile(b,p,d)){p->Die();return nullptr;}
 p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=p->mVelY=p->mVelZ=p->mAccZ=0;p->mProjectileAge=p->mNumPierced=0;
 p->mVelX=float((way==6?-.06:.06)*kFusionBasePixelsX);p->mRotation=p->mRotationSpeed=0;
 p->mShadowY=y+.5f*float(GetNativeFusionPixelsY(b));p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 // Bullet.InitData316=0.3. Context cleanup is keyed by the actual full raw UID.
 GetNativeContext(b)->sourceFlatShootingFloat41[b->mProjectiles.DataArrayGetID(p)]=.3f;return p;
}
bool ApplyNativeSourceLostMachineRed256Impact(Projectile*p,Zombie*z)
{
 if(!IsNativeSourceLostMachineRed256(p)||!z||!PortalPea114Host(p))return false;
 const ShotKey key(p,z);
 // Actual own prefab zombieLayer.m_Bits=0; Awake only captures child0, and
 // InitData/SetBullet/SetLayer/99 do not write this field. Thus the literal
 // OverlapCircleAll(radius2, mask0) loop has no receivers for THIS factory
 // entry. Do not invent a Zombie mask or synthesize RedSignal recipients.
 // The genuine existing ParticleManager116 LightRedSplat body precedes damage.
 Fx(key,116,z->mRow);
 if(!ApplyNativeSourceProjectileDamage41(p,z,0,key.data.damage,key.data.sourceFromType41,false))return false;
 ImpactSound(key);if((p=key.P()))p->Die();return true;
}
bool ApplyNativeSourceLostMachineRed256Land(Projectile*p)
{
 if(!IsNativeSourceLostMachineRed256(p)||!PortalPea114Host(p))return false;const ShotKey key(p);
 Fx(key,116);
 if(key.w.Same())LawnNet::NetPlaySourceSound284(key.w.app,uint16_t(Sexy::Rand(3)),.5f,1.f);
 if((p=key.P()))p->Die();return true;
}
bool StepNativeSourceLostMachineRed256Land41(Projectile*p,bool&landed)
{
 landed=false;if(!IsNativeSourceLostMachineRed256(p)||!PortalPea114Host(p))return false;
 auto*c=GetNativeContext(p->mBoard);const auto it=c->sourceFlatShootingFloat41.find(p->mBoard->mProjectiles.DataArrayGetID(p));
 if(it==c->sourceFlatShootingFloat41.end())return false;
 const float x=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/float(kFusionBasePixelsX)-4.8f;
 if(p->mBoard->StageHasRoof()&&x<1.5f){
  const float velocity=p->mVelX/(float(kFusionBasePixelsX)*.01f);
  // HitLandUpdate's exact PE0x182A9CF6C=.2199999988079071F, FixedUpdate50Hz.
  it->second-=.02f*(velocity*.22f);
  if(it->second<=0){landed=true;return ApplyNativeSourceLostMachineRed256Land(p);}}
 return true;
}
