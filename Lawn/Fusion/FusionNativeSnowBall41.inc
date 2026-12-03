// Actual Bullet_snowBall receiver shared by both source prefabs (101/224).
// Included in FusionNativeSpruce41.cpp, with its generation-safe entity keys.
namespace {
bool SnowBall41Host(const Projectile*p)
{return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mDead&&!p->mNetGhost&&!p->mApp->NetIsClient()&&NativeSourceDamage41WorldSupported(p->mBoard);}
bool SnowBall41Target(Projectile*p,Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);const auto*s=GetNativeProjectileData(p);
 return z&&d&&s&&!z->mDead&&GetNativeFusionZombieHealth(z)>0&&z->mMindControlled==s->isZombieBullet&&
  GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z))&&(s->sourceMovingWay41==5||z->mRow==p->mRow);
}
bool SnowBall41Quad(Projectile*p,std::array<MiasmaPoint41,4>&quad)
{
 FusionAnimationBoxCollider303 box;if(!GetNativeSourceProjectileBox41(p,box)||!box.enabled||!box.nodeActive)return false;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
 for(unsigned i=0;i<4;++i)quad[i]={p->mPosX+20+box.corners[i][0]*px,p->mPosY+p->mPosZ+20-box.corners[i][1]*py};
 return true;
}
bool SnowBall41Touches(Projectile*p,Zombie*z)
{
 std::array<MiasmaPoint41,4>shot;std::array<MiasmaPoint41,8>body;uint8_t n=0;bool active=false;
 return SnowBall41Quad(p,shot)&&QueryNativeMiasmaRootCollider41(z,body,n,active)&&active&&
  SourceMine41PolygonsTouch(shot,std::span<const MiasmaPoint41>(body.data(),n));
}
void SnowBall41Sound(const ShotKey&key,bool ice)
{if(key.w.Same())LawnNet::NetPlaySourceSound284(key.w.app,uint16_t(ice?104+Sexy::Rand(2):Sexy::Rand(3)),.5f,1);}
bool SnowBall41PlantHitOnly(uint16_t kind)
{return kind==222||kind==251||kind==255||kind==1179||kind==1459||kind==4000||kind==4001;}
bool SnowBall41CheckPlant(Projectile*p,Plant*target)
{
 const auto*td=GetNativePlantData(target);const auto*shot=GetNativeProjectileData(p);
 if(!td||!shot||target->mDead||!target->mIsOnBoard||td->kind==254||
  (target->mRow!=p->mRow&&shot->sourceMovingWay41!=5)||!NativeSourcePlantColliderEnabled(target))return true;
 if(TryReflectNativeSourceShieldProjectile41(p,target))return true;
 const ShotKey key(p);const PlantKey victim(target);const uint16_t kind=td->kind;
 const bool running=td->animationSpeed!=0&&!NativePlantDisabled363(target);
 if(running&&(kind==923||kind==1131||kind==43||kind==1470||kind==1467)){
  // Bullet.Rebound retains this actual actor; Shieldshroom uses its own
  // CheckPlant branch with half damage to the real shield owner.
  auto*d=GetNativeProjectileData(p);if(!ChangeNativeProjectileSourceMovingWay41(p,0))return false;
  d=GetNativeProjectileData(p);d->specialType=0;d->isZombieBullet=false;d->hitLatched=false;
  p->mMotionType=MOTION_STRAIGHT;p->mVelX=float(.06*kFusionBasePixelsX);p->mVelY=p->mVelZ=p->mAccZ=0;p->mNumPierced=0;
  const bool umbrella=kind==923||kind==1131;const int debit=umbrella?(key.data.kind==101?50:0):key.data.damage/2;
  if(debit||!umbrella)ApplyNativeSourcePlantDamage(target,debit,0);
  target=victim.Get();p=key.P();if(!target||!p)return true;
  if(debit||!umbrella)target->mEatenFlashCountdown=20;
  if(umbrella){if(kind==1131)GetNativePlantData(target)->batchShotCount+=uint32_t(key.data.damage);
   if(GetNativeDefenderPotKind(target)==1133)GetNativeProjectileData(p)->damage=int(uint32_t(key.data.damage)*2u);}
  return true;
 }
 // Source CheckPlant selects the actual retained Pumpkin object first.
 Plant*selected=target;Plant*cover=nullptr;
 while(p->mBoard->IteratePlants(cover)){uint32_t tags=0;
  if(!cover->mDead&&cover->mIsOnBoard&&GetNativePlantData(cover)&&cover->mRow==target->mRow&&cover->mPlantCol==target->mPlantCol&&
   TryGetNativeSourcePlantTags41(cover,tags)&&(tags&Source41Generated::Tag41_pumpkinPlant))selected=cover;}
 return ApplyNativeSourceSnowBall41PlantImpact(p,selected);
}
}
bool IsNativeSourceSnowBall41Projectile(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return p&&d&&d->sourceRevision41&&(d->kind==101||d->kind==224)&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
bool CanCreateNativeSourceSnowBall41(Board*b,int row,int raw,uint8_t way,bool enemy,std::string*error,bool shootByZombie)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||
  row<0||row>=GetNativeFusionRowCount(b)||raw<0||(way!=0&&way!=6&&way!=8)||!b->mProjectiles.mBlock||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return false;
 NativeProjectileData d;d.kind=101;d.damage=raw;d.isZombieBullet=enemy;
 if(!PrepareNativeProjectileSource41(d,-1,way))return false;d.sourceShootByZombie41=shootByZombie;
 return NativeSourceSnowBall41Metadata(d,PROJECTILE_PEA,way==8?MOTION_LOBBED:way==6?MOTION_BACKWARDS:MOTION_STRAIGHT)&&EnsureNativeSnowBall363Resources(b,error);
}
Projectile* CreateNativeSourceSnowBall41(Board*b,int row,float x,float y,int raw,uint8_t way,bool enemy,bool shootByZombie)
{
 if(!std::isfinite(x)||!std::isfinite(y)||!CanCreateNativeSourceSnowBall41(b,row,raw,way,enemy,nullptr,shootByZombie))return nullptr;
 NativeProjectileData d;d.kind=101;d.damage=raw;d.isZombieBullet=enemy;if(!PrepareNativeProjectileSource41(d,-1,way))return nullptr;d.sourceShootByZombie41=shootByZombie;
 auto*p=b->mProjectiles.DataArrayAlloc();if(!p)return nullptr;
 p->ProjectileInitialize(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_PEA);
 p->mMotionType=way==8?MOTION_LOBBED:way==6?MOTION_BACKWARDS:MOTION_STRAIGHT;if(!AttachNativeProjectile(b,p,d)){p->Die();return nullptr;}
 p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=p->mVelY=p->mVelZ=p->mAccZ=0;p->mProjectileAge=p->mNumPierced=0;
 p->mVelX=way==8?0.f:float((way==6?-.06:.06)*kFusionBasePixelsX);if(way==8)p->mAccZ=.000981f*float(GetNativeFusionPixelsY(b));p->mRotation=p->mRotationSpeed=0;
 p->mShadowY=y+float(.7*GetNativeFusionPixelsY(b));p->mX=int(p->mPosX);p->mY=int(p->mPosY);return p;
}
Projectile* CreateNativeSourceSnowBallClass41(Board*b,int row,float x,float y,uint16_t kind,int raw,bool enemy,int report)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||row<0||row>=GetNativeFusionRowCount(b)||
  !std::isfinite(x)||!std::isfinite(y)||raw<0||(kind!=101&&kind!=224)||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return nullptr;
 NativeProjectileData d;d.kind=kind;d.damage=raw;d.isZombieBullet=enemy;if(!PrepareNativeProjectileSource41(d,report,8)||
  !NativeProjectileMetadataValid(d,PROJECTILE_PEA,MOTION_LOBBED)||!EnsureNativeSnowBall363Resources(b)||!EnsureNativeProjectileVisuals(b,kind))return nullptr;
 auto*p=b->mProjectiles.DataArrayAlloc();if(!p)return nullptr;p->ProjectileInitialize(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_PEA);
 p->mMotionType=MOTION_LOBBED;if(!AttachNativeProjectile(b,p,d)){p->Die();return nullptr;}
 p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=p->mVelX=p->mVelY=p->mVelZ=0;p->mAccZ=.0014715f*float(GetNativeFusionPixelsY(b));
 p->mProjectileAge=p->mNumPierced=0;p->mRotation=p->mRotationSpeed=0;p->mShadowY=y+.7f*float(GetNativeFusionPixelsY(b));p->mX=int(p->mPosX);p->mY=int(p->mPosY);return p;
}
bool ApplyNativeSourceSnowBall41Impact(Projectile*p,Zombie*z)
{
 if(!IsNativeSourceSnowBall41Projectile(p))return false;
 if(NativeSourceCabbageFume1369HitBlocked41(p,z))return true;
 NativeSourceThrowHit1369Scope41 throwScope(p,z);
 if(!SnowBall41Host(p)||!z||!SnowBall41Target(p,z))return true;
 const ShotKey key(p,z);if(!CanApplyNativeSourceProjectileDamage41(p,z,3,key.data.damage,key.data.sourceFromType41,false)||!EnsureNativeSnowBall363Resources(key.w.b))return true;
 Fx(key,24);if(!(p=key.P())||!(z=key.Z()))return true;
 ApplyNativeSourceProjectileDamage41(p,z,3,key.data.damage,key.data.sourceFromType41,false);
 if((z=key.Z(true)))AddNativeColdLevel(z,20,1,true);
 if((z=key.Z(true)))ApplyNativeColdSlowFor41(z,1000,1,true);
 SnowBall41Sound(key,true);if((p=key.P()))p->Die();return true;
}
bool ApplyNativeSourceSnowBall41PlantImpact(Projectile*p,Plant*target)
{
 if(!IsNativeSourceSnowBall41Projectile(p))return false;if(!SnowBall41Host(p)||!target||target->mDead||target->mBoard!=p->mBoard)return true;
 const auto*td=GetNativePlantData(target);if(!td)return true;const ShotKey key(p);const PlantKey victim(target);const uint16_t kind=td->kind;
 if(kind==key.data.sourceFromType41||(target->mNetId==key.data.sourceParentId41&&td->instanceToken==key.data.sourceParentToken41)){p->mNumPierced=0;return true;}
 if(!EnsureNativeSnowBall363Resources(key.w.b))return true;
 const bool hitOnly=SnowBall41PlantHitOnly(kind);const int row=target->mRow,column=target->mPlantCol;
 float fxX=0,fxY=0;if(!hitOnly&&!target->GetShadowCenter(fxX,fxY))return true;fxY-=float(.5*GetNativeFusionPixelsY(key.w.b));
 if(hitOnly){Fx(key,24);SnowBall41Sound(key,false);}
 if(kind==1406)TriggerNativeSourceThornsSpruce41(target,p);
 if(!(target=victim.Get())||!(p=key.P()))return true;
 ApplyNativeSourcePlantDamage(target,key.data.damage,0);
 if(!key.w.Same())return true;
 if(hitOnly){if((target=victim.Get()))target->mEatenFlashCountdown=20;}
 else {
  std::vector<PlantKey>recipients;Plant*q=nullptr;
  // Capture AFTER the primary virtual damage, exactly as Get3x3Plants does.
  while(key.w.b->IteratePlants(q)){const auto*d=GetNativePlantData(q);uint32_t tags=0;
   if(!q->mDead&&q->mIsOnBoard&&d&&std::abs(q->mRow-row)<=1&&std::abs(q->mPlantCol-column)<=1&&
    TryGetNativeSourcePlantTags41(q,tags)&&!(tags&1u))recipients.emplace_back(q);}
  for(const auto&ref:recipients){if(!key.w.Same())return true;if((q=ref.Get())){
   DisableNativePlant363(q,500);if((q=ref.Get()))q->mEatenFlashCountdown=20;}}
  Fx(key,24);if(key.P())SpawnNativeSourceEffect269(key.w.b,97,fxX,fxY,Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),true);
  SnowBall41Sound(key,true);
 }
 if((p=key.P()))p->Die();return true;
}
bool UpdateNativeSourceSnowBall41Projectile(Projectile*p)
{
 if(!IsNativeSourceSnowBall41Projectile(p))return false;if(!SnowBall41Host(p)||p->mBoard->mPaused||p->mBoard->mTimeStopCounter||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 const ShotKey key(p);float age=0;bool expired=false;
 if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(key.data.sourceMovingWay41,age,expired))return true;
 if(expired){p->Die();return true;}
 auto*b=key.w.b;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(b));
 const float sx=(p->mPosX+20-b->GetCellCenterX(0,0))/px-4.8f,sy=2.3f-(p->mPosY+p->mPosZ+20-(b->GridToPixelY(0,0)+50))/py;
 const float minY=2.3f-(b->GridToPixelY(0,GetNativeFusionRowCount(b)-1)-b->GridToPixelY(0,0))/py-.6f;
 const float lastX=1.35f*(b->GetColumnCount()-1)-4.8f;
 const bool outside=key.data.sourceMovingWay41==8?(sx< -10||sx>lastX+3.35f):
     (sx< -12||sx>lastX+4.35f||sy<minY-2.f||sy>6.5f);
 if(outside){p->Die();return true;}
 // Real source Rigidbody and trigger callbacks advance at50Hz. The raw
 // velocity remains expressed per native100Hz tick for snapshot carriers.
 if(b->mMainCounter&1)return true;
 if(key.data.sourceMovingWay41==8){
  p->mShadowY=b->StageHasRoof()?GetNativeFusionRoofRowY350(b,p->mPosX+20,p->mRow)+50.f:float(b->GridToPixelY(0,p->mRow)+50);
  if(p->mVelY>0&&p->mPosY+20>p->mShadowY-.5f*py){
   Fx(key,24);SnowBall41Sound(key,false);
   if((p=key.P())&&!GetNativeProjectileData(p)->isZombieBullet)(void)ApplyNativeSourceSnowBall41LandingSplash(p);
   if((p=key.P()))p->Die();
   if((p=key.P(true)))DispatchNativeSourceThrowLandEvent17_41(p);return true;
  }
  p->mVelY+=p->mAccZ*2;
 }
 p->mPosX+=p->mVelX*2;p->mPosY+=p->mVelY*2;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 p->mShadowY=key.data.sourceMovingWay41==8?(b->StageHasRoof()?GetNativeFusionRoofRowY350(b,p->mPosX+20,p->mRow)+50.f:float(b->GridToPixelY(0,p->mRow)+50)):p->mPosY+20+.7f*py;
 if(key.data.isZombieBullet){
  std::array<MiasmaPoint41,4>shot;if(!SnowBall41Quad(p,shot))return true;
  std::vector<PlantKey>plants;Plant*target=nullptr;while(b->IteratePlants(target))if(!target->mDead&&GetNativePlantData(target))plants.emplace_back(target);
  for(const auto&ref:plants){if(!(p=key.P()))return true;if(!GetNativeProjectileData(p)->isZombieBullet)break;target=ref.Get();if(!target)continue;
   const auto*td=GetNativePlantData(target);if(!td||td->kind==254||(target->mRow!=p->mRow&&key.data.sourceMovingWay41!=5)||!NativeSourcePlantColliderEnabled(target))continue;
   if(td->kind==key.data.sourceFromType41||(target->mNetId==key.data.sourceParentId41&&td->instanceToken==key.data.sourceParentToken41)){p->mNumPierced=0;continue;}
   std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(target,boxes))continue;
   bool hit=false;for(const auto&box:boxes){if(!box.enabled||!box.nodeActive)continue;std::array<MiasmaPoint41,4>body;
    for(unsigned i=0;i<4;++i)body[i]={box.corners[i][0],box.corners[i][1]};if(SourceMine41PolygonsTouch(shot,body)){hit=true;break;}}
   if(hit){SnowBall41CheckPlant(p,target);return true;}}
 }
 std::vector<uint32_t>zombies;Zombie*z=nullptr;while(b->IterateZombies(z))if(SnowBall41Target(p,z)&&SnowBall41Touches(p,z))zombies.push_back(b->mZombies.DataArrayGetID(z));
 for(auto uid:zombies){if(!(p=key.P()))return true;z=b->mZombies.DataArrayTryToGet(uid);if(z&&SnowBall41Target(p,z)){ApplyNativeSourceSnowBall41Impact(p,z);return true;}}
 return true;
}
