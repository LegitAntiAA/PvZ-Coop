// Genuine Bullet_cherry/Bullet_superCherry classes. This entry is the actual
// NPC-authored no-parent300 path, plus mutations made by real CheckPlant.
// Old paper3 uses native MOTION_STRAIGHT and keeps its existing driver.
namespace {
bool NpcCherry41Host(Projectile*p)
{return PortalPea114Host(p)&&GetNativeContext(p->mBoard);}
void Cherry1Cosmetic41(const ShotKey&key)
{
 // Exact PM10 GreenCherrySplat4.1 is cosmetic-deferred. The old source-10
 // prefabSHA differs, so it is deliberately not substituted by numeric ID.
 (void)key;
}
bool NpcCherry1Plant41(Projectile*p,Plant*target)
{
 const ShotKey key(p);const PlantKey victim(target);
 GetNativeProjectileData(p)->hitLatched=true;
 ApplyNativeSourcePlantDamage(target,key.data.damage,15);
 if((target=victim.Get()))target->mEatenFlashCountdown=20;
 Cherry1Cosmetic41(key);if(key.w.Same())LawnNet::NetPlaySourceSound284(key.w.app,uint16_t(Sexy::Rand(3)),.5f,1.f);
 if((p=key.P()))p->Die();return true;
}
bool NpcCherry1Zombie41(Projectile*p,Zombie*z)
{
 const ShotKey key(p,z);
 if(!CanApplyNativeSourceProjectileDamage41(p,z,0,key.data.damage,key.data.sourceFromType41,false))return false;
 if(!key.data.isZombieBullet&&GetNativeSourceZombieData(z)->sourceTimeBomb41.present&&
  int64_t(GetNativeSourceZombieData(z)->sourceTimeBomb41.damage)+key.data.damage/4>(std::numeric_limits<int>::max)())return false;
 GetNativeProjectileData(p)->hitLatched=true;
 if(!ApplyNativeSourceProjectileDamage41(p,z,0,key.data.damage,key.data.sourceFromType41,false))return false;
 // HitZombie charges an attached TimeBomb after virtual damage. Retain the
 // same allocated generation even if the victim has entered its death path.
 if(!key.data.isZombieBullet&&(z=key.Z(true))&&GetNativeSourceZombieData(z)->sourceTimeBomb41.present)
  (void)ChargeNativeSourceTimeBomb41(z,key.data.damage);
 // AdvantureData.GetResult(3,2) is false in the admitted ordinary world.
 Cherry1Cosmetic41(key);ImpactSound(key);if((p=key.P()))p->Die();return true;
}
bool NpcCherryLand41(Projectile*p)
{
 if(GetNativeProjectileData(p)->kind==3)return QueueNativeSuperCherryStart(p,nullptr,false);
 const ShotKey key(p);Cherry1Cosmetic41(key);
 GetNativeProjectileData(p)->hitLatched=true;
 if(key.w.Same())LawnNet::NetPlaySourceSound284(key.w.app,uint16_t(Sexy::Rand(3)),.5f,1.f);
 if((p=key.P()))p->Die();return true;
}
bool NpcCherryCheckPlant41(Projectile*p,Plant*target)
{
 const ShotKey key(p);const PlantKey victim(target);const auto*td=GetNativePlantData(target);if(!td)return false;
 // Bullet.CheckPlant goes directly to virtual HitPlant for way8, before
 // disabled/umbrella/shield/pumpkin handling. That order is observable.
 if(key.data.sourceMovingWay41!=8){
  if(TryReflectNativeSourceShieldProjectile41(p,target))return true;
  const uint16_t kind=td->kind;const bool active=td->animationSpeed!=0&&!NativePlantDisabled363(target);
  const bool umbrella=kind==923||kind==1131,shield=kind==43||kind==1470||kind==1467;
  if(active&&(umbrella||shield)){
   auto next=*GetNativeProjectileData(p);next.sourceMovingWay41=0;next.isZombieBullet=false;next.hitLatched=false;
   const bool super=next.kind==3;const int hit=super?(umbrella?200:500):umbrella?0:next.damage/2;
   if(super)next.damage=1000;
   if(!NativeProjectileMetadataValid(next,PROJECTILE_PEA,MOTION_STRAIGHT))return false;
   if(umbrella&&GetNativeDefenderPotKind(target)==1133){auto doubled=next;doubled.damage=std::bit_cast<int32_t>(uint32_t(next.damage)*2u);if(!NativeProjectileMetadataValid(doubled,PROJECTILE_PEA,MOTION_STRAIGHT))return false;}
   *GetNativeProjectileData(p)=next;p->mMotionType=MOTION_STRAIGHT;p->mVelX=.06f*float(kFusionBasePixelsX);p->mVelY=p->mVelZ=p->mAccZ=0;p->mNumPierced=0;
   if(hit||shield){ApplyNativeSourcePlantDamage(target,hit,0);if((target=victim.Get()))target->mEatenFlashCountdown=20;}
   if(!(p=key.P())||!(target=victim.Get()))return true;
   if(umbrella&&kind==1131)GetNativePlantData(target)->batchShotCount+=uint32_t(GetNativeProjectileData(p)->damage);
   if(umbrella&&GetNativeDefenderPotKind(target)==1133){auto*d=GetNativeProjectileData(p);d->damage=std::bit_cast<int32_t>(uint32_t(d->damage)*2u);}
   return true;
  }
  // Source Plant.Pumpkin is selected after defenses, retaining its identity.
  Plant*selected=target;Plant*q=nullptr;while(p->mBoard->IteratePlants(q)){uint32_t tags=0;
   if(!q->mDead&&q->mIsOnBoard&&GetNativePlantData(q)&&q->mRow==target->mRow&&q->mPlantCol==target->mPlantCol&&
    TryGetNativeSourcePlantTags41(q,tags)&&(tags&Source41Generated::Tag41_pumpkinPlant))selected=q;}
  target=selected;
 }
 return key.data.kind==3?QueueNativeSuperCherryStart(p,target,true):NpcCherry1Plant41(p,target);
}
bool NpcCherryFlatLand41(Projectile*p,bool&hit)
{
 hit=false;auto*c=GetNativeContext(p->mBoard);auto i=c->sourceFlatShootingFloat41.try_emplace(p->mBoard->mProjectiles.DataArrayGetID(p),.3f).first; // Actual Bullet.InitData height for all current own factories.
 const float x=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/float(kFusionBasePixelsX)-4.8f;
 if(p->mBoard->StageHasRoof()&&x<1.5f){i->second-=.02f*(p->mVelX/(float(kFusionBasePixelsX)*.01f)*.22f);
  if(i->second<0){hit=true;return NpcCherryLand41(p);}}
 return true;
}
}
bool CanCreateNativeSourceChomperCherry13541(Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);auto*b=z?z->mBoard:nullptr;
 return z&&d&&d->kind==135&&FusionUsesSource41Zombie(135)&&!z->mDead&&!z->mNetGhost&&b&&b->mApp&&b->mApp->mBoard==b&&
  !b->mApp->NetIsClient()&&NativeSourceDamage41WorldSupported(b)&&b->mProjectiles.mBlock&&b->mProjectiles.mSize<b->mProjectiles.mMaxSize&&
  EnsureNativeProjectileVisuals(b,3)&&PrepareNativeSourceSuperCherry41(b);
}
Projectile* CreateNativeSourceChomperCherry13541(Zombie*z,float x,float y,int raw,uint8_t way)
{
 if(!CanCreateNativeSourceChomperCherry13541(z)||!std::isfinite(x)||!std::isfinite(y)||raw<0||(way!=0&&way!=6))return nullptr;
 auto*b=z->mBoard;const auto*owner=GetNativeSourceZombieData(z);NativeProjectileData d;d.kind=3;d.damage=raw;d.isZombieBullet=!z->mMindControlled;
 if(!PrepareNativeProjectileSource41(d,903,way))return nullptr;
 const auto motion=way==0?MOTION_STRAIGHT:MOTION_BACKWARDS;
 if(!NativeProjectileMetadataValid(d,PROJECTILE_PEA,motion))return nullptr;
 auto*p=b->mProjectiles.DataArrayAlloc();if(!p)return nullptr;
 p->ProjectileInitialize(int(x-20),int(y-20),z->mRenderOrder-1,z->mRow,PROJECTILE_PEA);p->mMotionType=motion;
 if(!AttachNativeProjectile(b,p,d)){p->Die();return nullptr;}
 p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=p->mVelZ=p->mAccZ=0;
 p->mVelX=(way==0?1.f:-1.f)*.06f*kFusionBasePixelsX;p->mVelY=p->mRotation=p->mRotationSpeed=0;
 p->mProjectileAge=p->mNumPierced=0;p->mShadowY=y+.7f*GetNativeFusionPixelsY(b);p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 auto*c=GetNativeContext(b);c->sourceFlatShootingFloat41[b->mProjectiles.DataArrayGetID(p)]=.3f;
 c->sourceChomperCherry135From41[b->mProjectiles.DataArrayGetID(p)]={b->mZombies.DataArrayGetID(z),owner->instanceToken};return p;
}

bool IsNativeSourceNpcCherryClass41(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);const auto*c=p?GetNativeContext(p->mBoard):nullptr;
 const bool chomper=d&&d->kind==3&&d->sourceFromType41==903&&!d->sourceShootByZombie41&&!d->sourceCapturedAttack41&&c&&
  c->sourceChomperCherry135From41.contains(p->mBoard->mProjectiles.DataArrayGetID(const_cast<Projectile*>(p)));
 const bool water=d&&d->kind==3&&NativeSourceWaterPea343Tuple41(*d);
 if(!p||!d||!d->sourceRevision41||(!chomper&&!water&&!(d->kind==1&&NativeCabbageFume1369Copy41(*d))&&(!d->sourceShootByZombie41||d->sourceFromType41!=-1))||
  (d->kind!=1&&d->kind!=3)||d->specialType||d->sourceBulletStatus41||d->sourceParentId41||d->sourceParentToken41)return false;
 const bool ownWay=p->mMotionType==MOTION_BACKWARDS||p->mMotionType==MOTION_LOBBED||p->mMotionType==MOTION_STRAIGHT;
 return ownWay&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
}
bool CanCreateNativeSourceNpcCherry41(Board*b,int row,uint16_t kind,uint8_t way,int raw)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||!GetNativeContext(b)||
  !FusionUsesSource41Zombie(249)||(kind!=1&&kind!=3)||(way!=6&&way!=8)||raw<0||row<0||row>=GetNativeFusionRowCount(b)||
  !b->mProjectiles.mBlock||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return false;
 NativeProjectileData d;d.kind=kind;d.damage=raw;d.isZombieBullet=true;d.sourceNormalSpeed41=6;if(!PrepareNativeProjectileSource41(d,-1,way))return false;d.sourceShootByZombie41=true;
 if(!NativeProjectileMetadataValid(d,PROJECTILE_PEA,way==6?MOTION_BACKWARDS:MOTION_LOBBED)||!EnsureNativeProjectileVisuals(b,kind))return false;
 if(kind==3&&!PrepareNativeSourceSuperCherry41(b))return false;
 for(uint16_t sound:{0,1,2})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;return true;
}
Projectile* CreateNativeSourceNpcCherry41(Board*b,int row,float x,float y,uint16_t kind,uint8_t way,int raw)
{
 if(!std::isfinite(x)||!std::isfinite(y)||!CanCreateNativeSourceNpcCherry41(b,row,kind,way,raw))return nullptr;
 NativeProjectileData d;d.kind=kind;d.damage=raw;d.isZombieBullet=true;d.sourceNormalSpeed41=6;if(!PrepareNativeProjectileSource41(d,-1,way))return nullptr;d.sourceShootByZombie41=true;
 auto*p=b->mProjectiles.DataArrayAlloc();if(!p)return nullptr;
 p->ProjectileInitialize(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_PEA);
 p->mMotionType=way==6?MOTION_BACKWARDS:MOTION_LOBBED;if(!AttachNativeProjectile(b,p,d)){p->Die();return nullptr;}
 p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=p->mVelZ=p->mAccZ=0;p->mVelX=-.06f*float(kFusionBasePixelsX);
 p->mVelY=way==8?.03f*float(GetNativeFusionPixelsY(b)):0;p->mProjectileAge=p->mNumPierced=0;p->mRotation=p->mRotationSpeed=0;
 p->mShadowY=y+.7f*float(GetNativeFusionPixelsY(b));p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 GetNativeContext(b)->sourceFlatShootingFloat41[b->mProjectiles.DataArrayGetID(p)]=.3f;return p;
}
bool UpdateNativeSourceNpcCherryClass41(Projectile*p)
{
 if(!IsNativeSourceNpcCherryClass41(p))return false;
 if(!NpcCherry41Host(p)||p->mBoard->mPaused||p->mBoard->mTimeStopCounter||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 const ShotKey key(p);auto*b=key.w.b;float age=0;bool expired=false;
 if(key.data.hitLatched){p->Die();return true;} // Never retry a consumed callback after retirement/re-entry.
 if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(key.data.sourceMovingWay41,age,expired))return true;
 if(expired){p->Die();return true;}
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(b));
 const float sx=(p->mPosX+20-b->GetCellCenterX(0,0))/px-4.8f,sy=2.3f-(p->mPosY+20-(b->GridToPixelY(0,0)+50))/py;
 const float minY=2.3f-(b->GridToPixelY(0,GetNativeFusionRowCount(b)-1)-b->GridToPixelY(0,0))/py-.6f-2.f;
 const bool throwing=key.data.sourceMovingWay41==8;
 // Board.SetBoundaries: lastColumnX+2.35; BulletPool adds1. The source
 // non-throwing branch adds a further1 and checks Y, while way8 checks onlyX.
 const float maxX=1.35f*(b->GetColumnCount()-1)-4.8f+2.35f+1.f;
 if(throwing?(sx< -10||sx>maxX):(sx< -12||sx>maxX+1.f||sy<minY||sy>6.5f)){p->Die();return true;}
 if(b->mMainCounter&1)return true;
 if(throwing){
  // MoveWay_throw.PositionUpdate runs before the kinematic Rigidbody step.
  const float floor=float(b->GetPosYBasedOnRow(p->mPosX+20,p->mRow)+50);
  if(p->mVelY>0&&p->mPosY+20>floor-.5f*py){NpcCherryLand41(p);return true;}
 }else{bool landed=false;if(!NpcCherryFlatLand41(p,landed)||landed)return true;}
 // BulletPoolManager.CreateBullet explicitly sets isKinematic=true. In the
 // admitted ordinary board no hugeGravity shooting rule writes velocity.
 p->mPosX+=p->mVelX*2;p->mPosY+=p->mVelY*2;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 p->mShadowY=throwing?float(b->GetPosYBasedOnRow(p->mPosX+20,p->mRow)+50):p->mPosY+20+.7f*py;
 std::array<MiasmaPoint41,4>shot;if(!PortalPea114Quad(p,shot))return true;
 if(key.data.isZombieBullet){
  std::vector<PlantKey>plants;Plant*q=nullptr;while(b->IteratePlants(q))if(!q->mDead&&q->mIsOnBoard&&GetNativePlantData(q))plants.emplace_back(q);
  for(const auto&ref:plants){if(!(p=key.P()))return true;if(!GetNativeProjectileData(p)->isZombieBullet)break;q=ref.Get();if(!q||q->mRow!=p->mRow||!NativeSourcePlantColliderEnabled(q)||GetNativePlantData(q)->kind==254)continue;
   std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(q,boxes))continue;
   for(const auto&box:boxes){if(!box.enabled||!box.nodeActive||!box.contactCaptureKnown||!box.contactCaptureLayers)continue;
    std::array<MiasmaPoint41,4>body;for(unsigned i=0;i<4;++i)body[i]={box.corners[i][0],box.corners[i][1]};
    if(SourceMine41PolygonsTouch(shot,body)){NpcCherryCheckPlant41(p,q);return true;}}
  }
 }
 std::vector<uint32_t>zombies;Zombie*z=nullptr;while(b->IterateZombies(z))if(Target(p,z)){
  std::array<MiasmaPoint41,8>body;uint8_t n=0;bool active=false;
  if(QueryNativeMiasmaRootCollider41(z,body,n,active)&&active&&SourceMine41PolygonsTouch(shot,std::span<const MiasmaPoint41>(body.data(),n)))zombies.push_back(b->mZombies.DataArrayGetID(z));}
 for(auto uid:zombies){if(!(p=key.P()))return true;z=b->mZombies.DataArrayTryToGet(uid);if(z&&Target(p,z)){
  if(key.data.kind==3)QueueNativeSuperCherryStart(p,nullptr,false);else NpcCherry1Zombie41(p,z);return true;}}
 return true;
}

bool ApplyNativeSourceNpcCherry1Hit41(Projectile*p,Zombie*z)
{
 if(NativeSourceCabbageFume1369HitBlocked41(p,z))return true;
 NativeSourceThrowHit1369Scope41 cabbageFumeScope41(p,z);

 const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->kind!=1||!d->sourceShootByZombie41&&!NativeSourceProjectilePhysicalMode41(*d)||d->sourceFromType41!=-1&&!NativeSourceProjectilePhysicalMode41(*d)||
  !NpcCherry41Host(p)||!NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType))return false;
 return z?NpcCherry1Zombie41(p,z):NpcCherryLand41(p);
}
