// Genuine Bullet_passionFruit130/131, and the actual Puff9 factory for1302.
namespace {
bool SeaMelee5Circle41(Board*b,float x,float y,float radius,std::vector<NativePoisonRecipient41>&out)
{
 const auto*c=GetNativeContext(b);if(!c||!c->zombieVisuals)return false;std::vector<uint32_t> order;
 if(!GetNativeSourceZombieBirthOrder313(b,order))return false;const float py=float(GetNativeFusionPixelsY(b));
 for(auto uid:order){auto*z=b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8> shape{};uint8_t count=0;bool enabled=false;
  if(!c->zombieVisuals->MiasmaRootCollider41(z,shape,count,enabled,true))return false;if(!enabled||count<3)continue;
  for(uint8_t i=0;i<count;++i){shape[i].x=(shape[i].x-x)/kFusionBasePixelsX;shape[i].y=(shape[i].y-y)/py;}
  bool hit=false;if(!TryMiasmaCirclePolygon41(0,0,radius,{shape.data(),count},hit))return false;
  if(hit){NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return false;out.push_back(ref);}
 }return true;
}
bool SeaMelee5Projectile41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&!d->sourceShootByZombie41&&!d->isZombieBullet&&!d->fireState&&
 (d->sourceFromType41==235&&(d->kind==130||d->kind==131)&&d->sourceMovingWay41==0);}
bool SeaMelee5ProjectileRect41(const Projectile*p,Sexy::Rect&r)
{
 if(!SeaMelee5Projectile41(p))return false;std::array<MiasmaPoint41,4> v;if(!Shooter33Box41(p,v)){r={0,0,0,0};return true;}
 float x=v[0].x,y=v[0].y,right=x,bottom=y;for(unsigned i=1;i<4;++i){x=(std::min)(x,v[i].x);right=(std::max)(right,v[i].x);y=(std::min)(y,v[i].y);bottom=(std::max)(bottom,v[i].y);}
 r={int(std::floor(x)),int(std::floor(y)),int(std::ceil(right)-std::floor(x))+1,int(std::ceil(bottom)-std::floor(y))+1};return true;
}
bool SeaMelee5ProjectileTarget41(const Projectile*p,Zombie*z)
{
 const auto*d=GetNativeProjectileData(p);const auto*zd=GetNativeSourceZombieData(z);
 if(!z||z->mDead||!zd||!d||z->mBoard!=p->mBoard||z->mMindControlled||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie||GetNativeFusionZombieHealth(z)<=0)return false;
 return d->sourceMovingWay41!=15&&ShooterGroup41Land(GetNativeFusionZombieStatus(z))&&(p->mRow==z->mRow||zd->kind==44||zd->kind==46);
}
bool SeaMelee5ProjectileHit41(Projectile*p,Zombie*z)
{
 if(!SeaMelee5Projectile41(p))return false;if(!Host(p)||p->mDead)return true;
 Shooter33ProjectileKey41 key(p);const auto shot=*GetNativeProjectileData(p);
 if(!z){LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);if((p=key.P()))p->Die();return true;}
 if(!SeaMelee5ProjectileTarget41(p,z)||!Shooter33Touches41(p,z))return true;
 NativePoisonRecipient41 victim;if(!CaptureNativePoisonRecipient41(z,victim))return true;
 std::vector<NativePoisonRecipient41> area;int victimRow=z->mRow;
 if(shot.sourceBulletStatus41==5){const auto*c=GetNativeContext(key.board);std::array<MiasmaPoint41,8> v{};uint8_t n=0;bool enabled=false;
  if(!c||!c->zombieVisuals||!c->zombieVisuals->MiasmaRootCollider41(z,v,n,enabled,true)||n<3)return true;
  float x=v[0].x,y=v[0].y,r=x,b=y;for(unsigned i=1;i<n;++i){x=(std::min)(x,v[i].x);r=(std::max)(r,v[i].x);y=(std::min)(y,v[i].y);b=(std::max)(b,v[i].y);}
  if(!SeaMelee5Circle41(key.board,(x+r)*.5f,(y+b)*.5f,1.5f,area))return true;
 }
 LawnNet::NetPlaySourceSound284(key.app,40,.2f,1.f); // PS102 is a deferred pure visual.
 const auto rawFor=[&](Zombie*q,bool super){const float term=float(q->mHelmHealth)*(super?.2f:-.2f);
  const int value=std::isfinite(term)&&double(term)>=-2147483648.&&double(term)<2147483648.?int(term):(std::numeric_limits<int>::min)();
  const uint32_t bits=super?uint32_t(shot.damage)+uint32_t(value):uint32_t(shot.damage)-uint32_t(value);
  return bits&0x80000000u?int(int64_t(bits)-0x100000000LL):int(bits);};
 if(shot.sourceBulletStatus41!=5){const int raw=rawFor(z,false);if(CanApplyNativeSourceProjectileDamage41(p,z,1,raw,235,false))(void)ApplyNativeSourceProjectileDamage41(p,z,1,raw,235,false);}
 else for(const auto&candidate:area){auto*q=ResolveNativePoisonRecipient41(candidate);z=ResolveNativePoisonRecipient41(victim);p=key.P(false);
  if(!p||!z||!q||q->mMindControlled||std::abs(q->mRow-victimRow)>1)continue;
  const int status=GetNativeFusionZombieStatus(q);if(status==3||status==7||status==9||status==10||status==12||status==16||(status>=20&&status<=22))continue;
  const int raw=rawFor(z,true);if(!CanApplyNativeSourceTypedDamage41(z,1,raw,235,false))continue;
  // Exact source quirk: each qualifying collider hits ORIGINAL victim.
  (void)ApplyNativeSourceTypedDamage41(z,1,raw,235,false);if(!key.World())return true;
  if((z=ResolveNativePoisonRecipient41(victim)))(void)ApplyNativeSource41ZombieBeSmallAllocated41(victim,.7f);
 }
 if((p=key.P()))p->Die();return true;
}
bool MoveSeaMelee5Projectile41(Projectile*p)
{
 if(!SeaMelee5Projectile41(p))return false;if(!Host(p)||p->mDead)return true;const auto shot=*GetNativeProjectileData(p);
 float age=0;bool expired=false;if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(shot.sourceMovingWay41,age,expired))return true;
 if(expired){p->Die();return true;}
 if(!(p->mBoard->mMainCounter&1)){p->mVelX=float(shot.sourceNormalSpeed41*kFusionBasePixelsX*.01);p->mVelY=0;}
 p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;if(shot.sourceMovingWay41!=15)p->mShadowY=p->mPosY+20+float(.7*GetNativeFusionPixelsY(p->mBoard));
 p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
bool CollideSeaMelee5Projectile41(Projectile*p)
{
 if(!SeaMelee5Projectile41(p))return false;if(!Host(p)||p->mDead||GetNativeProjectileData(p)->sourceMovingWay41==15)return true;
 Shooter33ProjectileKey41 owner(p);std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(owner.board,order))return true;
 for(auto uid:order){p=owner.P();if(!p)return true;auto*z=owner.board->mZombies.DataArrayTryToGet(uid);
  if(SeaMelee5ProjectileTarget41(p,z)&&Shooter33Touches41(p,z))SeaMelee5ProjectileHit41(p,z);}
 return true;
}
Projectile*CreateSeaMelee5Projectile41(Plant*p,uint16_t kind,int raw,float x,float y)
{
 const auto*d=GetNativePlantData(p);if(!d||!Host(p)||p->mDead||raw<0||!(d->kind==235&&(kind==130||kind==131)||d->kind==1302&&kind==9)||!EnsureNativeProjectileVisuals(p->mBoard,kind))return nullptr;
 NativeProjectileData shot;shot.kind=kind;shot.damage=raw;const uint8_t way=kind==9?1:0;
 if(!PrepareNativeProjectileSource41(shot,d->kind,way)||!MarkNativeSourceCapturedAttack41(shot,p))return nullptr;
 if(kind==131)shot.sourceBulletStatus41=5;
 const auto type=kind==9?PROJECTILE_PUFF:PROJECTILE_PEA;const auto motion=kind==9?MOTION_PUFF:MOTION_STRAIGHT;
 if(!NativeProjectileMetadataValid(shot,type,motion))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,type);if(!q)return nullptr;
 q->mMotionType=motion;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelY=q->mVelZ=q->mAccZ=0;q->mVelX=float(6*kFusionBasePixelsX*.01);
 q->mShadowY=y+float(.7*GetNativeFusionPixelsY(p->mBoard));q->mRotation=q->mRotationSpeed=0;q->mTargetZombieID=ZOMBIEID_NULL;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}return q;
}
}
