// Bullet_iceSword143: actual Bullet.ThrowTo/FixedUpdate, its own HitPlant
// (damage0, flash, TryBeDisable5), inherited HitLand/HitZombie. No snow splash.
bool IsNativeIceSword14341(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return p&&d&&d->sourceRevision41&&d->kind==143&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
bool CanCreateNativeIceSword14341(Board*b,int row,int damage,bool enemy)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||row<0||row>=GetNativeFusionRowCount(b)||damage<0||!b->mProjectiles.mBlock||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return false;
 NativeProjectileData d;d.kind=143;d.damage=damage;d.isZombieBullet=enemy;if(!PrepareNativeProjectileSource41(d,-1,8)||!NativeProjectileMetadataValid(d,PROJECTILE_PEA,MOTION_LOBBED)||!EnsureNativeProjectileVisuals(b,143))return false;
 for(uint16_t sound:{0,1,2})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;return true;
}
bool ConfigureNativeSourceThrowToPoint22841(Projectile*p,float targetX,float targetY,float seconds)
{
 if(!p||!std::isfinite(targetX)||!std::isfinite(targetY)||!std::isfinite(seconds)||seconds<=0)return false;
 // Exact Lawnf.CalculateProjectileWithSpeed: Physics2D.gravity *1.5,
 // zero target velocity. Values are projected into raw native100Hz carriers.
 const float py=float(GetNativeFusionPixelsY(p->mBoard));const float gravity=14.715f*py;
 p->mVelX=(targetX-(p->mPosX+20))/seconds*.01f;
 p->mVelY=((targetY-(p->mPosY+20))-.5f*gravity*seconds*seconds)/seconds*.01f;
 p->mAccZ=gravity*.0001f;p->mVelZ=p->mPosZ=0;
 return std::isfinite(p->mVelX)&&std::isfinite(p->mVelY);
}
Projectile* CreateNativeIceSword14341(Board*b,int row,float x,float y,float targetX,float targetY,int damage,bool enemy)
{
 if(!std::isfinite(x)||!std::isfinite(y)||!CanCreateNativeIceSword14341(b,row,damage,enemy))return nullptr;
 NativeProjectileData d;d.kind=143;d.damage=damage;d.isZombieBullet=enemy;if(!PrepareNativeProjectileSource41(d,-1,8))return nullptr;
 auto*p=b->mProjectiles.DataArrayAlloc();if(!p)return nullptr;p->ProjectileInitialize(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_PEA);p->mMotionType=MOTION_LOBBED;
 if(!AttachNativeProjectile(b,p,d)){p->Die();return nullptr;}p->mPosX=x-20;p->mPosY=y-20;p->mX=int(p->mPosX);p->mY=int(p->mPosY);p->mProjectileAge=p->mNumPierced=0;p->mRotationSpeed=0;
 if(!ConfigureNativeSourceThrowToPoint22841(p,targetX,targetY,.5f)){p->Die();return nullptr;}
 p->mShadowY=float(b->GetPosYBasedOnRow(x,row)+50);p->mRotation=std::atan2(-p->mVelY/float(GetNativeFusionPixelsY(b)),p->mVelX/float(kFusionBasePixelsX))-1.57079637f;return p;
}
bool UpdateNativeIceSword14341(Projectile*p)
{
 if(!IsNativeIceSword14341(p))return false;if(!PortalPea114Host(p)||p->mBoard->mPaused||p->mBoard->mTimeStopCounter||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 const ShotKey key(p);auto*b=key.w.b;float age=0;bool expired=false;if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(8,age,expired))return true;if(expired){p->Die();return true;}
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(b));const float sx=(p->mPosX+20-b->GetCellCenterX(0,0))/px-4.8f;
 const float maxX=1.35f*(b->GetColumnCount()-1)-4.8f+3.35f;if(sx< -10||sx>maxX){p->Die();return true;}
 if(b->mMainCounter&1)return true;
 // MoveWay_throw.PositionUpdate's floor check precedes the Rigidbody step.
 const float floor=float(b->GetPosYBasedOnRow(p->mPosX+20,p->mRow)+50);
 if(p->mVelY>0&&p->mPosY+20>floor-.5f*py){LawnNet::NetPlaySourceSound284(key.w.app,uint16_t(Sexy::Rand(3)),.5f,1.f);if((p=key.P()))p->Die();return true;}
 p->mVelY+=p->mAccZ*2;p->mPosX+=p->mVelX*2;p->mPosY+=p->mVelY*2;p->mX=int(p->mPosX);p->mY=int(p->mPosY);p->mShadowY=float(b->GetPosYBasedOnRow(p->mPosX+20,p->mRow)+50);
 p->mRotation=std::atan2(-p->mVelY/py,p->mVelX/px)-1.57079637f;
 std::array<MiasmaPoint41,4>shot;if(!PortalPea114Quad(p,shot))return true;
 if(key.data.isZombieBullet){std::vector<NativePlant41Key>plants;if(!CaptureNativeSourcePlantListOrder41(b,plants))return true;
  for(const auto&ref:plants){if(!(p=key.P()))return true;NativePlant41Facts facts;auto*q=TryReadNativePlant41(ref,facts)&&!facts.dead?b->mPlants.DataArrayTryToGet(ref.fullUid):nullptr;if(!q||q->mRow!=p->mRow||!NativeSourcePlantColliderEnabled(q)||ref.kind==254)continue;
   std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(q,boxes))continue;
   for(const auto&box:boxes){if(!box.enabled||!box.nodeActive||!box.contactCaptureKnown||!box.contactCaptureLayers)continue;std::array<MiasmaPoint41,4>body;for(unsigned i=0;i<4;++i)body[i]={box.corners[i][0],box.corners[i][1]};
    if(!SourceMine41PolygonsTouch(shot,body))continue;const PlantKey victim(q);GetNativeProjectileData(p)->hitLatched=true;
    ApplyNativeSourcePlantDamage(q,key.data.damage,0);if((q=victim.Get())){q->mEatenFlashCountdown=(std::max)(q->mEatenFlashCountdown,20);DisableNativePlant363(q,500);}
    if(key.w.Same())LawnNet::NetPlaySourceSound284(key.w.app,uint16_t(Sexy::Rand(3)),.5f,1.f);if((p=key.P()))p->Die();return true;
   }
  }
 }
 std::vector<uint32_t>zombies;Zombie*z=nullptr;while(b->IterateZombies(z))if(Target(p,z)){std::array<MiasmaPoint41,8>body;uint8_t n=0;bool active=false;if(QueryNativeMiasmaRootCollider41(z,body,n,active)&&active&&SourceMine41PolygonsTouch(shot,std::span<const MiasmaPoint41>(body.data(),n)))zombies.push_back(b->mZombies.DataArrayGetID(z));}
 for(auto uid:zombies){if(!(p=key.P()))return true;z=b->mZombies.DataArrayTryToGet(uid);if(z&&Target(p,z)){
  if(NativeSourceCabbageFume1369HitBlocked41(p,z))continue;NativeSourceThrowHit1369Scope41 cabbageFumeScope41(p,z);
  const ShotKey hit(p,z);if(!CanApplyNativeSourceProjectileDamage41(p,z,0,hit.data.damage,hit.data.sourceFromType41,false)||!ApplyNativeSourceProjectileDamage41(p,z,0,hit.data.damage,hit.data.sourceFromType41,false))return true;
  ImpactSound(hit);if((p=hit.P()))p->Die();return true;}}
 return true;
}

bool ApplyNativeIceSword143Impact41(Projectile*p,Zombie*z)
{
 if(!IsNativeIceSword14341(p)||!PortalPea114Host(p))return false;const ShotKey hit(p,z);
 if(z){if(!CanApplyNativeSourceProjectileDamage41(p,z,0,hit.data.damage,hit.data.sourceFromType41,false))return true;
  (void)ApplyNativeSourceProjectileDamage41(p,z,0,hit.data.damage,hit.data.sourceFromType41,false);ImpactSound(hit);}
 else if(hit.w.Same())LawnNet::NetPlaySourceSound284(hit.w.app,uint16_t(Sexy::Rand(3)),.5f,1.f);
 if((p=hit.P()))p->Die();return true;
}
