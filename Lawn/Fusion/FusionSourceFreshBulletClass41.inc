// CreateBullet.SetBullet44CA50: set movement, NULL-owner InitData, then313's
// explicit overrides. Never a copy of the incoming mutable class instance.
namespace {
int FreshBulletCtorMax41(Board*b,const SourceFreshBulletCtor41&ctor)
{
 if(ctor.mode==1)return (std::clamp)(b->mSunMoney/200+1,2,6);
 const auto*c=GetNativeContext(b);
 const bool result=c&&SourceStarMissionResult41(c->adventure.profile.sourceStarMissionResults41,51)==2;
 return ctor.maxHits+(result?(ctor.mode==2?2:ctor.mode==3?4:0):0);
}
bool FreshBulletCtorData41(Board*b,uint16_t kind,NativeProjectileData&out)
{
 const auto*ctor=FindSourceFreshBulletCtor41(kind);if(!ctor)return false;
 NativeProjectileData next;next.kind=kind;
 if(SourceUltimateMelon914Bullet41(kind))next.sourceProjectileScale41=.4f;
 if(!PrepareNativeProjectileSource41(next,-1,2,0,0))return false;
 const int maximum=FreshBulletCtorMax41(b,*ctor);next.sourcePierceMaxHits41=maximum==1?0:maximum;
 if(!NativeSourceFreshBulletClass41CtorValid(next,NativeProjectileMetadataType(next),NativeProjectileMetadataMotion(next),nullptr))return false;
 out=next;return true;
}
bool FreshBulletBindings41(const Projectile*incoming,const Plant*torch)
{
 const auto*d=GetNativePlantData(torch);
 if(!incoming||!torch||!d||d->kind!=313||!FusionUsesSource41Plant(313)||torch->mDead||incoming->mBoard!=torch->mBoard||
  !CanAttractNativeSourceBullet41(incoming)||!torch->mApp||torch->mApp->NetIsClient()||torch->mApp->mBoard!=torch->mBoard||
  !FindSourceFreshBulletCtor41(GetNativeProjectileData(incoming)->kind))return false;
 const auto uid=torch->mBoard->mPlants.DataArrayGetID(const_cast<Plant*>(torch));
 return uid&&d->instanceToken==uid&&torch->mBoard->mPlants.DataArrayTryToGet(uid)==torch;
}
}
bool CanCreateNativeSourceFreshBulletClass41(const Projectile*incoming,const Plant*torch,size_t count)
{
 if(!FreshBulletBindings41(incoming,torch))return false;auto*b=incoming->mBoard;
 if(!b->mProjectiles.mBlock||b->mProjectiles.mSize>b->mProjectiles.mMaxSize||count>size_t(b->mProjectiles.mMaxSize-b->mProjectiles.mSize))return false;
 NativeProjectileData ctor;if(!FreshBulletCtorData41(b,GetNativeProjectileData(incoming)->kind,ctor))return false;
 auto projected=ctor;const auto*old=GetNativeProjectileData(incoming);
 projected.damage=old->damage;projected.sourceCapturedAttack41=true;projected.sourceFromType41=old->sourceFromType41;
 projected.sourceParentId41=old->sourceParentId41;projected.sourceParentToken41=old->sourceParentToken41;
 projected.lastTorchId=torch->mNetId;projected.lastTorchToken=GetNativePlantData(torch)->instanceToken;
 NativeStar269ProjectileState star;const NativeStar269ProjectileState*view=nullptr;
 if(FusionStar269ProjectileClass(ctor.kind)){
  // Validation-only real generation witness; the new Star receives its own UID.
  star.instanceToken=b->mProjectiles.DataArrayGetID(const_cast<Projectile*>(incoming));
  if(SourceUltimateStarClass41(ctor.kind)||ctor.kind==249)star.trackSpeed=8;view=&star;
 }
 if(!NativeSourceFreshBulletClass41CtorValid(projected,NativeProjectileMetadataType(projected),NativeProjectileMetadataMotion(projected),view))return false;
 return EnsureNativeProjectileVisuals(b,ctor.kind);
}
Projectile*CreateNativeSourceFreshBulletClass41(Projectile*incoming,Plant*torch,int row,float x,float y,int raw)
{
 if(!CanCreateNativeSourceFreshBulletClass41(incoming,torch,1)||row<0||row>=GetNativeFusionRowCount(incoming->mBoard)||raw<0||!std::isfinite(x)||!std::isfinite(y))return nullptr;
 SourcePhysicalBulletKey41 original(incoming);NativePlant41Key owner;if(!TryBindNativePlant41(torch,owner))return nullptr;
 const auto*ctor=FindSourceFreshBulletCtor41(original.kind);auto*b=original.b;
 NativeProjectileData fresh;if(!FreshBulletCtorData41(b,original.kind,fresh))return nullptr;
 const int maximum=FreshBulletCtorMax41(b,*ctor);
 const auto type=NativeProjectileMetadataType(fresh);const auto motion=NativeProjectileMetadataMotion(fresh);
 auto*p=AllocateNativeSourceBulletCarrier41(b,int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,type);if(!p)return nullptr;
 p->mMotionType=motion;p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=0;p->mShadowY=y;
 p->mVelX=p->mVelY=p->mVelZ=p->mAccZ=0;p->mNumPierced=p->mProjectileAge=0;p->mRotation=p->mRotationSpeed=0;
 p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 if(ctor->flags&4)fresh.effectVariant=uint8_t(RandRangeInt(0,6)); // Actual puffColor0..6.
 if(ctor->flags&2)(void)RandRangeFloat(1.8f,2.f); // Squash.velocity is replaced by RightUpdate before rb assignment.
 const float rotateSpeed=ctor->flags&16?RandRangeFloat(-360.f,360.f):0.f;
 // The genuine Star creation hook owns189's same one draw. Other ultimate
 // InitData variants perform it here; child material activation is cosmetic.
 if((ctor->flags&8)&&fresh.kind!=189)(void)RandRangeInt(0,1);
 // At this Attach every own initializer still observes real NULLfrom/fromType-1.
 if(!AttachNativeProjectile(b,p,fresh)){p->Die();return nullptr;}
 SourcePhysicalBulletKey41 created(p);
 if(!InitializeNativeSource41ProjectileAnimation(p,fresh.kind)){p->Die();return nullptr;}
 if(ctor->flags&16)p->mRotationSpeed=rotateSpeed*float(3.14159265358979323846/180.)*.01f;
 // Init may call out: the original/torch are rebound by full generation and
 // Context lifetime. Actual313 reads these fields AFTER the new Init returns.
 incoming=original.Allocated();NativePlant41Facts ownerFacts;
 if(!incoming||!TryReadNativePlant41(owner,ownerFacts)||!created.P()){if((p=created.P()))p->Die();return nullptr;}
 const auto*old=GetNativeProjectileData(incoming);if(!old){created.P()->Die();return nullptr;}
 float exist=0;if(!SampleNativeProjectileSourceExist41(incoming,exist)){created.P()->Die();return nullptr;}
 fresh=*GetNativeProjectileData(created.P()); // This NEW instance's constructed state, never the incoming state.
 fresh.damage=raw;fresh.sourceCapturedAttack41=true;fresh.sourceFromType41=old->sourceFromType41;
 fresh.sourceParentId41=old->sourceParentId41;fresh.sourceParentToken41=old->sourceParentToken41;
 const auto*ownerInstance=b->mPlants.DataArrayTryToGet(owner.fullUid);if(!ownerInstance){created.P()->Die();return nullptr;}
 fresh.lastTorchId=ownerInstance->mNetId;fresh.lastTorchToken=owner.instanceToken;
 fresh.sourceExistBaseSeconds41=exist;fresh.sourceExistAnchorAge41=fresh.sourceNativeAge41=0;
 p=created.P();if(!p)return nullptr;
 p->mProjectileType=NativeProjectileMetadataType(fresh);p->mMotionType=NativeProjectileMetadataMotion(fresh);
 if(!AttachNativeProjectile(b,p,fresh)){p->Die();return nullptr;}
 const auto uid=b->mProjectiles.DataArrayGetID(p);
 if(const auto*profile=FindGeneratedLobber41(fresh.kind);profile&&profile->pierces&&maximum>1)GetNativeContext(b)->lobberPierceLimits[uid]=maximum;
 // The existing roof map carries actual Bullet.height(+13C), initialized.3.
 // This is separate from shootingfloat(+138)=0 and copied existTime(+134).
 GetNativeContext(b)->sourceFlatShootingFloat41[uid]=.3f;
 return created.P();
}
