// Actual Bullet_portalPea114 and Bullet_ironPea11 leaves share real straight physics/reflection.
// Included beside the shared source projectile
// generation keys, typed damage and source model collider backend.
namespace {
bool PortalPea114Host(Projectile*p)
{return p&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mDead&&!p->mNetGhost&&!p->mApp->NetIsClient()&&NativeSourceDamage41WorldSupported(p->mBoard);}
bool PortalPea114Quad(Projectile*p,std::array<MiasmaPoint41,4>&quad)
{
 FusionAnimationBoxCollider303 box;if(!GetNativeSourceProjectileBox41(p,box)||!box.enabled||!box.nodeActive)return false;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
 for(unsigned i=0;i<4;++i)quad[i]={p->mPosX+20+box.corners[i][0]*px,p->mPosY+p->mPosZ+20-box.corners[i][1]*py};
 return true;
}
void NpcStraightPeaImpact41(const ShotKey&key)
{
 // CreateParticle109 is retained as an explicit cosmetic dependency. Until
 // that actual resource is admitted, no different particle is substituted.
 if(key.data.kind==256){Fx(key,116);return;} // Actual ParticleManager116 LightRedSplat.
 if(key.data.kind==229)return; // Actual PM152 deferred, no old-number substitution.
 if(key.data.kind==11)return; // Actual ParticleManager18 explicitly cosmetic-deferred; no unrelated splat.
 if(key.P()&&NativeSourceEffectParticle269(109)>=0&&EnsureNativeSourceEffect269(key.w.b,109))Fx(key,109);
}
bool PortalPea114Plant(Projectile*p,Plant*target)
{
 const auto*d=GetNativePlantData(target);if(!d||!NativeSourcePlantColliderEnabled(target)||target->mRow!=p->mRow||d->kind==254)return true;
 if(TryReflectNativeSourceShieldProjectile41(p,target))return true;
 const ShotKey key(p);const PlantKey victim(target);const auto kind=d->kind;
 const bool running=d->animationSpeed!=0&&!NativePlantDisabled363(target);
 const bool umbrella=kind==923||kind==1131,shield=kind==43||kind==1470||kind==1467;
 if(running&&(umbrella||shield)){
  if(!ChangeNativeProjectileSourceMovingWay41(p,0))return false;
  auto*pd=GetNativeProjectileData(p);pd->specialType=0;pd->isZombieBullet=false;pd->hitLatched=false;
  p->mMotionType=MOTION_STRAIGHT;p->mVelX=pd->sourceNormalSpeed41*float(kFusionBasePixelsX)*.01f;p->mVelY=p->mVelZ=p->mAccZ=0;p->mNumPierced=0;
  // Bullet.Rebound has no114 damage debit. Shieldshroom's separate branch
  // invokes the actual half-damage hit and FlashOnce on the shield owner.
  if(shield){ApplyNativeSourcePlantDamage(target,key.data.damage/2,0);if((target=victim.Get()))target->mEatenFlashCountdown=20;}
  else{if(kind==1131)GetNativePlantData(target)->batchShotCount+=uint32_t(key.data.damage);
   if(GetNativeDefenderPotKind(target)==1133)GetNativeProjectileData(p)->damage=std::bit_cast<int32_t>(uint32_t(key.data.damage)*2u);}
  return true;
 }
 Plant*selected=target;Plant*q=nullptr;
 while(key.w.b->IteratePlants(q)){uint32_t tags=0;if(!q->mDead&&q->mIsOnBoard&&GetNativePlantData(q)&&q->mRow==target->mRow&&q->mPlantCol==target->mPlantCol&&
  TryGetNativeSourcePlantTags41(q,tags)&&(tags&Source41Generated::Tag41_pumpkinPlant))selected=q;}
 const PlantKey chosen(selected);if(key.data.kind==229){if(!ApplyNativeSourceCursePea229Plant41(p,selected))return false;}else ApplyNativeSourcePlantDamage(selected,key.data.damage,0);
 if((selected=chosen.Get()))selected->mEatenFlashCountdown=20;
 NpcStraightPeaImpact41(key);if(key.w.Same())LawnNet::NetPlaySourceSound284(key.w.app,uint16_t(Sexy::Rand(3)),.5f,1);
 if((p=key.P()))p->Die();return true;
}
bool HorseIron11Zombie(Projectile*p,Zombie*z)
{
 const ShotKey key(p,z);const int64_t raw=int64_t(key.data.damage)+int64_t(z->mShieldHealth);
 if(raw<0||raw>(std::numeric_limits<int>::max)())return false;
 NativePoisonRecipient41 retained;if(!CaptureNativePoisonRecipient41(z,retained))return false;
 if(!ApplyNativeSourceProjectileDamage41(p,z,0,int(raw),key.data.sourceFromType41,false))return false;
 if(key.w.Same())(void)ApplyNativeSourceKnockBackAllocated41(retained,.2f,1); // Actual virtual reason1 tail also follows lethal damage.
 NpcStraightPeaImpact41(key);ImpactSound(key);if((p=key.P()))p->Die();return true;
}
bool PortalPea114Zombie(Projectile*p,Zombie*z)
{
 const ShotKey key(p,z);
 if(!CanSetNativeSourcePortaled41(z,1.5f)||!CanApplyNativeSourceProjectileDamage41(p,z,0,0,key.data.sourceFromType41,false))return false;
 if(!SetNativeSourcePortaled41(z,1.5f))return false;
 // Actual HitZombie4255F0 uses literal raw0 after virtual SLOT56. The
 // authored Damage20 is used by HitPlant, not substituted into this call.
 if((p=key.P())&&(z=key.Z()))ApplyNativeSourceProjectileDamage41(p,z,0,0,key.data.sourceFromType41,false);
 NpcStraightPeaImpact41(key);ImpactSound(key);if((p=key.P()))p->Die();return true;
}
}
bool IsNativeSourcePortalPea114(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return p&&d&&d->kind==114&&d->sourceRevision41&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
bool CanCreateNativeSourcePortalPea114(Board*b,int row,int raw,uint8_t way,bool enemy,int report)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||row<0||row>=GetNativeFusionRowCount(b)||
  raw<0||(way!=0&&way!=6)||!b->mProjectiles.mBlock||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return false;
 NativeProjectileData d;d.kind=114;d.damage=raw;d.isZombieBullet=enemy;
 return PrepareNativeProjectileSource41(d,report,way)&&NativeProjectileMetadataValid(d,PROJECTILE_PEA,way==6?MOTION_BACKWARDS:MOTION_STRAIGHT)&&EnsureNativeProjectileVisuals(b,114);
}
Projectile* CreateNativeSourcePortalPea114(Board*b,int row,float x,float y,int raw,uint8_t way,bool enemy,int report,const Plant* actualEmitter)
{
 if(!std::isfinite(x)||!std::isfinite(y)||!CanCreateNativeSourcePortalPea114(b,row,raw,way,enemy,report))return nullptr;
 NativeProjectileData d;d.kind=114;d.damage=raw;d.isZombieBullet=enemy;if(!PrepareNativeProjectileSource41(d,report,way))return nullptr;
 if(actualEmitter&&(enemy||actualEmitter->mBoard!=b||!MarkNativeSourceCapturedAttack41(d,actualEmitter)))return nullptr;
 auto*p=b->mProjectiles.DataArrayAlloc();if(!p)return nullptr;
 p->ProjectileInitialize(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_PEA);
 p->mMotionType=way==6?MOTION_BACKWARDS:MOTION_STRAIGHT;if(!AttachNativeProjectile(b,p,d)){p->Die();return nullptr;}
 p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=p->mVelY=p->mVelZ=p->mAccZ=0;p->mProjectileAge=p->mNumPierced=0;
 p->mVelX=float((way==6?-.06:.06)*kFusionBasePixelsX);p->mRotation=p->mRotationSpeed=0;
 p->mShadowY=y+.515f*float(GetNativeFusionPixelsY(b));p->mX=int(p->mPosX);p->mY=int(p->mPosY);return p;
}
bool IsNativeSourceHorseIron11(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return p&&d&&d->kind==11&&d->sourceRevision41&&(d->sourceFromType41==-1||NativeSourceProjectilePhysicalMode41(*d))&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
bool CanCreateNativeSourceHorseIron11(Board*b,int row,int raw,uint8_t way,bool enemy)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||row<0||row>=GetNativeFusionRowCount(b)||
  raw<0||(way!=0&&way!=6)||!b->mProjectiles.mBlock||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return false;
 NativeProjectileData d;d.kind=11;d.damage=raw;d.isZombieBullet=enemy;
 return PrepareNativeProjectileSource41(d,-1,way)&&NativeProjectileMetadataValid(d,PROJECTILE_PEA,way==6?MOTION_BACKWARDS:MOTION_STRAIGHT)&&EnsureNativeProjectileVisuals(b,11);
}
Projectile* CreateNativeSourceHorseIron11(Board*b,int row,float x,float y,int raw,uint8_t way,bool enemy)
{
 if(!std::isfinite(x)||!std::isfinite(y)||!CanCreateNativeSourceHorseIron11(b,row,raw,way,enemy))return nullptr;
 NativeProjectileData d;d.kind=11;d.damage=raw;d.isZombieBullet=enemy;if(!PrepareNativeProjectileSource41(d,-1,way))return nullptr;
 auto*p=b->mProjectiles.DataArrayAlloc();if(!p)return nullptr;
 p->ProjectileInitialize(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_PEA);
 p->mMotionType=way==6?MOTION_BACKWARDS:MOTION_STRAIGHT;if(!AttachNativeProjectile(b,p,d)){p->Die();return nullptr;}
 p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=p->mVelY=p->mVelZ=p->mAccZ=0;p->mProjectileAge=p->mNumPierced=0;
 p->mVelX=float((way==6?-.06:.06)*kFusionBasePixelsX);p->mRotation=p->mRotationSpeed=0;
 // Actual own11 prefab Shadow.localY=-1.7, root.scale=.4.
 p->mShadowY=y+.68f*float(GetNativeFusionPixelsY(b));p->mX=int(p->mPosX);p->mY=int(p->mPosY);return p;
}

bool UpdateNativeSourceNpcStraightPea41(Projectile*p)
{
 if(!IsNativeSourcePortalPea114(p)&&!IsNativeSourceHorseIron11(p)&&!IsNativeSourceLostMachineRed256(p)&&!IsNativeSourceCursePea22941(p))return false;if(!PortalPea114Host(p)||p->mBoard->mPaused||p->mBoard->mTimeStopCounter||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 const ShotKey key(p);float age=0;bool expired=false;
 if(key.data.kind==256)p->mRotation=std::atan2(p->mVelY/float(GetNativeFusionPixelsY(p->mBoard)),-p->mVelX/float(kFusionBasePixelsX)); // Actual child0 rotation from NEGATED source velocity.
 if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(key.data.sourceMovingWay41,age,expired))return true;
 if(expired){p->Die();return true;}
 auto*b=key.w.b;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(b));
 const float sx=(p->mPosX+20-b->GetCellCenterX(0,0))/px-4.8f,sy=2.3f-(p->mPosY+p->mPosZ+20-(b->GridToPixelY(0,0)+50))/py;
 const float minY=2.3f-(b->GridToPixelY(0,GetNativeFusionRowCount(b)-1)-b->GridToPixelY(0,0))/py-.6f;
 if(sx< -12||sx>1.35f*(b->GetColumnCount()-1)-4.8f+2.85f||sy<minY||sy>6.5f){p->Die();return true;}
 if(b->mMainCounter&1)return true; // Actual Rigidbody/trigger physics50Hz.
 if(key.data.kind==229){bool landed=false;if(!StepNativeSourceCursePea229Land41(p,landed)||landed)return true;}
 if(key.data.kind==256){bool landed=false;if(!StepNativeSourceLostMachineRed256Land41(p,landed)||landed)return true;}
 p->mPosX+=p->mVelX*2;p->mPosY+=p->mVelY*2;p->mX=int(p->mPosX);p->mY=int(p->mPosY);p->mShadowY=p->mPosY+20+(key.data.kind==229?.68f:key.data.kind==11?.68f:key.data.kind==256?.5f:.515f)*py;
 std::array<MiasmaPoint41,4>shot;if(!PortalPea114Quad(p,shot))return true;
 if(key.data.isZombieBullet){
  std::vector<PlantKey>plants;Plant*target=nullptr;while(b->IteratePlants(target))if(!target->mDead&&GetNativePlantData(target))plants.emplace_back(target);
  for(const auto&ref:plants){if(!(p=key.P()))return true;if(!GetNativeProjectileData(p)->isZombieBullet)break;target=ref.Get();if(!target)continue;
   if(target->mRow!=p->mRow||!NativeSourcePlantColliderEnabled(target)||GetNativePlantData(target)->kind==254)continue;
   std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(target,boxes))continue;
   bool hit=false;for(const auto&box:boxes){if(!box.enabled||!box.nodeActive)continue;std::array<MiasmaPoint41,4>body;
    for(unsigned i=0;i<4;++i)body[i]={box.corners[i][0],box.corners[i][1]};if(SourceMine41PolygonsTouch(shot,body)){hit=true;break;}}
   if(hit){PortalPea114Plant(p,target);return true;}}
 }
 std::vector<uint32_t>zombies;Zombie*z=nullptr;while(b->IterateZombies(z))if(Target(p,z)){
  std::array<MiasmaPoint41,8>body;uint8_t n=0;bool active=false;
  if(QueryNativeMiasmaRootCollider41(z,body,n,active)&&active&&SourceMine41PolygonsTouch(shot,std::span<const MiasmaPoint41>(body.data(),n)))zombies.push_back(b->mZombies.DataArrayGetID(z));}
 for(auto uid:zombies){if(!(p=key.P()))return true;z=b->mZombies.DataArrayTryToGet(uid);if(z&&Target(p,z)){if(key.data.kind==229)ApplyNativeSourceCursePea229Zombie41(p,z);else if(key.data.kind==256)ApplyNativeSourceLostMachineRed256Impact(p,z);else if(key.data.kind==11)HorseIron11Zombie(p,z);else PortalPea114Zombie(p,z);return true;}}
 return true;
}

bool ApplyNativeSourceIronPea11Hit41(Projectile*p,Zombie*z)
{
 const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->kind!=11||!PortalPea114Host(p)||
  !NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType))return false;
 return z&&HorseIron11Zombie(p,z);
}

bool ApplyNativeSourcePortalPea114Hit41(Projectile*p,Zombie*z)
{if(!IsNativeSourcePortalPea114(p)||!PortalPea114Host(p))return false;if(z)return PortalPea114Zombie(p,z);const ShotKey key(p);NpcStraightPeaImpact41(key);if(key.w.Same())LawnNet::NetPlaySourceSound284(key.w.app,uint16_t(Sexy::Rand(3)),.5f,1.f);if((p=key.P()))p->Die();return true;}
