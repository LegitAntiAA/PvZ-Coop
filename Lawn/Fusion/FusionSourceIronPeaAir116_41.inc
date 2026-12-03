// Bullet_ironPea_air : Bullet. The real942 factory owns its four hit filters;
// Gold/Free managers retain this class and the same virtual Bomb callbacks.
namespace IronPeaAir116Native41 {
bool Owned(const Projectile*p){const auto*d=GetNativeProjectileData(p);return p&&d&&d->sourceRevision41&&d->kind==116&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
bool Playing(const Projectile*p){return p&&!p->mDead&&!p->mNetGhost&&p->mApp&&!p->mApp->NetIsClient()&&p->mApp->mBoard==p->mBoard&&!p->mBoard->mPaused&&CanApplyNativeFusionGameplay(p->mBoard)&&NativeSourceDamage41WorldSupported(p->mBoard);}
bool Target(const Projectile*p,Zombie*z,bool search)
{
 if(!z||z->mBoard!=p->mBoard||z->mDead||!GetNativeSourceZombieData(z)||GetNativeFusionZombieHealth(z)<=0||z->mMindControlled)return false;
 const auto*d=GetNativeProjectileData(p);
 if(d->sourceMovingWay41!=3)return !search&&NativeSourceCurrentMovementCanHit41(p,z);
 // Track default [3,4,2,1], then actual942 Add(0)/Remove(3): [4,2,1,0].
 if(GetNativeFusionZombieStatus(z)!=10||z->mRow!=p->mRow)return false;
 return search?Shooter33Alive41(z):p->mBoard->ZombieTryToGet(p->mTargetZombieID)==z;
}
bool Search(Projectile*p,Zombie*z){return Target(p,z,true);}
Zombie*Nearest(Projectile*p)
{
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 Zombie*best=nullptr;double least=0;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!Search(p,z))continue;float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))continue;
  const double dx=(x-p->mPosX-20)/px,dy=(y-p->mPosY-p->mPosZ-20)/py,distance=dx*dx+dy*dy;if(!best||distance<least){best=z;least=distance;}}
 return best;
}
bool Touch(Projectile*p,Zombie*z)
{
 std::array<MiasmaPoint41,4>shot;if(!Shooter33Box41(p,shot))return false;
 std::array<MiasmaPoint41,8>body;uint8_t n=0;bool enabled=false;
 return QueryNativeSourceRawRootCollider41(z,body,n,enabled)&&enabled&&n>=3&&SourceMine41PolygonsTouch(shot,{body.data(),n});
}
bool Bomb(Projectile*p,int row,bool apply=true)
{
 Shooter33ProjectileKey41 key(p);const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20,px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 std::vector<NativePoisonRecipient41>query;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>polygon;uint8_t n=0;bool enabled=false,hit=false;
  if(!QueryNativeSourceRawRootCollider41(z,polygon,n,enabled))return false;if(!enabled||n<3)continue;
  for(uint8_t i=0;i<n;++i)polygon[i]={(polygon[i].x-x)/px,(polygon[i].y-y)/py};
  if(!TryMiasmaCirclePolygon41(0,0,1.5,{polygon.data(),n},hit))return false;if(!hit)continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return false;
  if(!z->mMindControlled&&GetNativeFusionZombieStatus(z)==10&&std::abs(z->mRow-row)<=1&&
    (!CanApplyNativeSourceProjectileDamage41(p,z,10,GetNativeProjectileData(p)->damage,GetNativeProjectileData(p)->sourceFromType41,false)||!CanApplyNativeSourceKnockBackAllocated41(ref,1)))return false;
  query.push_back(ref);
 }
 if(!LawnNet::NetSourceSound284Ready(key.app,40))return false;
 if(!apply)return key.P()!=nullptr;
 LawnNet::NetPlaySourceSound284(key.app,40,.2f,1.f);
 // Actual CreateParticle111 is WhiteBombCloud, pure PS, explicitly deferred.
 // It is distinct from ParticleManager111 SmallMelonSplat; no namespace alias.
 for(const auto&ref:query){p=key.P();if(!p)return true;auto*z=ResolveNativePoisonRecipient41(ref);
  if(!z||z->mMindControlled||GetNativeFusionZombieStatus(z)!=10||std::abs(z->mRow-row)>1)continue;
  const auto shot=*GetNativeProjectileData(p);(void)ApplyNativeSourceProjectileDamage41(p,z,10,shot.damage,shot.sourceFromType41,false);
  if(!key.World())return true;(void)ApplyNativeSourceKnockBackAllocated41(ref,.1f,1);
 }
 return true;
}
}
bool IsNativeSourceIronPeaAir116_41(const Projectile*p){return IronPeaAir116Native41::Owned(p);}
bool CanInvokeNativeSourceIronPeaAir116Land41(const Projectile*p)
{return IronPeaAir116Native41::Owned(p)&&IronPeaAir116Native41::Playing(p)&&IronPeaAir116Native41::Bomb(const_cast<Projectile*>(p),p->mRow,false);}
Projectile* CreateNativeSourceIronPeaAir116_41(Plant*producer,float x,float y,float angle,int raw)
{
 const auto*pd=GetNativePlantData(producer);if(!producer||!pd||pd->kind!=942||!FusionUsesSource41Plant(942)||!Host(producer)||producer->mDead||
  !NativeSourceDamage41WorldSupported(producer->mBoard)||!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(angle)||raw<0||
  !EnsureNativeProjectileVisuals(producer->mBoard,116)||!LawnNet::NetSourceSound284Ready(producer->mApp,40))return nullptr;
 auto*b=producer->mBoard;if(b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return nullptr;
 NativeProjectileData data;data.kind=116;data.damage=raw;data.sourceTrackSpeed41=12.5f;
 if(!PrepareNativeProjectileSource41(data,942,3)||!NativeProjectileMetadataValid(data,PROJECTILE_PEA,MOTION_HOMING))return nullptr;
 auto*q=b->AddProjectile(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,producer->mRow,0),producer->mRow,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=MOTION_HOMING;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=q->mRotationSpeed=0;
 q->mVelX=0;q->mVelY=0;q->mRotation=angle;q->mProjectileAge=q->mNumPierced=0;q->mTargetZombieID=ZOMBIEID_NULL;q->mX=int(q->mPosX);q->mY=int(q->mPosY);q->mShadowY=y+.7f*float(GetNativeFusionPixelsY(b));
 // GetBullet(...,null) is genuine; producer is not attached as Bullet.from.
 if(!AttachNativeProjectile(b,q,data)){q->Die();return nullptr;}return q;
}
bool ApplyNativeSourceIronPeaAir116Impact41(Projectile*p,Zombie*z)
{
 if(!IronPeaAir116Native41::Owned(p))return false;if(!IronPeaAir116Native41::Playing(p))return true;
 const int row=z?z->mRow:p->mRow;Shooter33ProjectileKey41 key(p);
 if(!IronPeaAir116Native41::Bomb(p,row))return true;if((p=key.P()))p->Die();return true;
}
bool CollideNativeSourceIronPeaAir116_41(Projectile*p)
{
 if(!IronPeaAir116Native41::Owned(p))return false;if(!IronPeaAir116Native41::Playing(p))return true;
 Shooter33ProjectileKey41 key(p);std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return true;
 for(auto uid:order){p=key.P();if(!p)return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);
  if(IronPeaAir116Native41::Target(p,z,false)&&IronPeaAir116Native41::Touch(p,z)){(void)ApplyNativeSourceIronPeaAir116Impact41(p,z);return true;}}
 return true;
}
bool MoveNativeSourceIronPeaAir116_41(Projectile*p)
{
 if(!IronPeaAir116Native41::Owned(p))return false;const auto*d=GetNativeProjectileData(p);if(d->sourceMovingWay41!=3)return false;
 if(!IronPeaAir116Native41::Playing(p))return true;float exist=0;bool expired=false;
 if(!SampleNativeProjectileSourceExist41(p,exist)||!LawnFusionGenerated41::TrySourceBaseLifetime41(3,exist,expired))return true;
 const float py=float(GetNativeFusionPixelsY(p->mBoard));const double sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8,sy=2.3-(p->mPosY+p->mPosZ+20-p->mBoard->GridToPixelY(0,0)-50)/py,pitch=p->mBoard->StageHasRoof()||GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
 if(expired||sx< -12||sx>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||sy<2.3-pitch/py*(GetNativeFusionRowCount(p->mBoard)-1)-.6||sy>6.5){p->Die();return true;}
 if(!Shooter33Track3Velocity41(p,IronPeaAir116Native41::Search,IronPeaAir116Native41::Nearest))return true;
 p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);p->mShadowY=p->mPosY+p->mPosZ+20+.7f*py;return true;
}
