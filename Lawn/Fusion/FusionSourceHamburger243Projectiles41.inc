// Actual Hamburger pool and BoardAction.FirePeas replacements. Own root boxes,
// current native age and velocity are authoritative; no substitute bullet classes.
namespace {
bool Hamburger243Projectile41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&((SourceSquashDoomClass41(d->kind)||NativeSourceUltimateFume24Tuple41(*d)||NativeSourceHamburger243ProjectileTuple41(*d))&&(d->kind!=39||d->sourceMovingWay41==0)||NativeSourceProjectilePhysicalMode41(*d)&&SourceHamburger243Payload41(d->kind))&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
bool Hamburger243ProjectileTarget41(const Projectile*p,Zombie*z)
{
 if(const auto*physical=GetNativeProjectileData(p);physical&&NativeSourceProjectilePhysicalMode41(*physical)){if(SourceSquashJumpClass41(physical->kind)&&physical->sourceMovingWay41!=0&&physical->sourceMovingWay41!=2)return false;return NativeSourceCurrentMovementCanHit41(p,z);}
 const auto*d=GetNativeProjectileData(p);const auto*zd=GetNativeSourceZombieData(z);
 return z&&!z->mDead&&zd&&d&&z->mBoard==p->mBoard&&!z->mMindControlled&&
  zd->collisionLayer41==MiasmaSourceLayer41::Zombie&&GetNativeFusionZombieHealth(z)>0&&(d->sourceMovingWay41==0||SourceSquashJumpClass41(d->kind)&&d->sourceMovingWay41==2)&&
  (z->mRow==p->mRow||zd->kind==44||zd->kind==46)&&SourceHamburger243Ground41(GetNativeFusionZombieStatus(z));
}
bool Hamburger243ProjectileRect41(const Projectile*p,Sexy::Rect&r)
{
 if(!Hamburger243Projectile41(p))return false;if(GetNativeProjectileData(p)->sourceMovingWay41==15){r={0,0,0,0};return true;}
 std::array<MiasmaPoint41,4> v;if(!Shooter33Box41(p,v)){r={0,0,0,0};return true;}
 float x=v[0].x,y=v[0].y,right=x,bottom=y;for(unsigned i=1;i<4;++i){x=(std::min)(x,v[i].x);right=(std::max)(right,v[i].x);y=(std::min)(y,v[i].y);bottom=(std::max)(bottom,v[i].y);}
 const int ix=int(std::floor(x)),iy=int(std::floor(y));r={ix,iy,int(std::ceil(right))-ix,int(std::ceil(bottom))-iy};return true;
}
bool Hamburger243Effects41(Board*b,uint16_t kind)
{
 if(!b||!EnsureNativeProjectileVisuals(b,kind))return false;
 if(kind==9)return PrepareNativeSourcePuff41Resources(b);
 if(kind==55)return EnsureNativeGeneratedKernel41Effects(b,kind);
 if(SourceHamburger243MelonPayload41(kind))return EnsureNativeGeneratedLobber41Effects(b,kind);
 // Bullet28 and Cactus37 have no impact particle. Other IDs are genuine4.1
 // source effects; FireZombie uses the existing explicit native fire adapter.
 if(kind==24||kind==28||kind==37||SourceHamburger243FirePayload41(kind))return true;
 return EnsureNativeSourceEffect269(b,kind==0?0:kind==15||kind==21?24:kind==24?28:44);
}
bool Hamburger243JumpLand28_41(Projectile*p)
{
 if(SourceSquashDoomClass41(GetNativeProjectileData(p)->kind))return SquashDoomJumpLand41(p);
 Shooter33ProjectileKey41 owner(p);const auto shot=*GetNativeProjectileData(p);
 std::vector<NativePoisonRecipient41> area;if(!SeaMelee5Circle41(owner.board,p->mPosX+20,p->mPosY+20,.5f,area))return true;
 bool hit=false;
 for(const auto&ref:area){p=owner.P();auto*z=ResolveNativePoisonRecipient41(ref);if(!p)return true;
  if(!z||z->mMindControlled||z->mRow!=p->mRow)continue;const int status=GetNativeFusionZombieStatus(z);if(status==10||status==12)continue;
  // Bullet_squash.AttackZombie: typed14/force=true, no HP/land whitelist.
  if(CanApplyNativeSourceProjectileDamage41(p,z,14,shot.damage,shot.sourceFromType41,true)){
   (void)ApplyNativeSourceProjectileDamage41(p,z,14,shot.damage,shot.sourceFromType41,true);hit=true;}}
 if(owner.World()&&hit)LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 return true; // Actual squash keeps bouncing; collider remains disabled.
}
bool Hamburger243MidBomb41(Projectile*p,int raw,bool apply)
{
 if(!p||raw<0)return false;Shooter33ProjectileKey41 owner(p);const auto shot=*GetNativeProjectileData(p);
 std::vector<NativePoisonRecipient41> area;if(!SeaMelee5Circle41(owner.board,p->mPosX+20,p->mPosY+p->mPosZ+20,1.5f,area))return false;
 const int row=p->mRow;const auto eligible=[&](Zombie*z){if(!z||z->mMindControlled||std::abs(z->mRow-row)>1)return false;
  switch(GetNativeFusionZombieStatus(z)){case 1:case 7:case 10:case 12:case 16:case 20:case 21:case 22:case 23:case 24:case 44:return false;default:return true;}};
 for(const auto&ref:area)if(auto*z=ResolveNativePoisonRecipient41(ref);eligible(z)&&!CanApplyNativeSourceTypedDamage41(z,10,raw,shot.sourceFromType41,false))return false;
 if(apply)for(const auto&ref:area){if(!owner.World())return true;auto*z=ResolveNativePoisonRecipient41(ref);
  if(eligible(z))(void)ApplyNativeSourceTypedDamage41(z,10,raw,shot.sourceFromType41,false);}
 return true; // Actual AoeDamage.Bomb has null maker, no BombCherry/TimeBomb/plant side effects.
}
bool Hamburger243ProjectileHit41(Projectile*p,Zombie*z)
{
 if(!Hamburger243Projectile41(p))return false;if(!Host(p)||p->mDead)return true;
 const auto shot=*GetNativeProjectileData(p);Shooter33ProjectileKey41 owner(p);
 if(z&&(!Hamburger243ProjectileTarget41(p,z)||!Shooter33Touches41(p,z)))return true;
 if(shot.kind==0)return SourcePlainPeaHit41(p,z);
 if(shot.kind==9)return ApplyNativeSourcePuff41Impact(p,z);
 if(shot.kind==55)return ApplyNativeGeneratedKernel41Impact(p,z);
 if(SourceHamburger243MelonPayload41(shot.kind))return ApplyNativeGeneratedLobber41Impact(p,z);
 if(shot.kind==24){
  const int raw=z?shot.damage/2:10;if(!Hamburger243MidBomb41(p,raw,false))return true;
  std::optional<Shooter33ZombieKey41>victim;if(z)victim.emplace(z);
  if(z){
   if(!RememberFusionRollingHit(GetNativeContext(owner.board)->rollingHits,owner.uid,owner.board->mZombies.DataArrayGetID(z)))return true;
   (void)AddNativeColdLevel(z,5);if(!(p=owner.P()))return true;}
  // The actual MidBomb re-queries its area after the primary AddfreezeLevel.
  (void)Hamburger243MidBomb41(p,raw,true);
  if(!(p=owner.P()))return true;z=victim?victim->Z(false):nullptr;
  if(victim&&z){const int amount=int(uint32_t(shot.damage)*(z->mIceTrapCounter>0?4u:1u));
   if(CanApplyNativeSourceProjectileDamage41(p,z,3,amount,shot.sourceFromType41,false))(void)ApplyNativeSourceProjectileDamage41(p,z,3,amount,shot.sourceFromType41,false);}
  if(!(p=owner.P()))return true;const int row=z?z->mRow:p->mRow;
  (void)row; // Exact IceDoomSplat28 is an explicit cosmetic defer; no legacy particle alias.
  if(!owner.World())return true;LawnNet::NetPlaySourceSound284(owner.app,70,.5f,1.f);
  if((p=owner.P())&&(!victim||FusionProjectileHitCount(GetNativeContext(owner.board)->rollingHits,owner.uid)>=size_t(shot.sourcePierceMaxHits41)))p->Die();return true;
 }
 if(SourceSquashJumpClass41(shot.kind)){
  if(!z){LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);if((p=owner.P()))p->Die();return true;}
  Shooter33ZombieKey41 victim(z);
  if(SourceSquashDoomBig41(shot.kind)&&shot.sourceMovingWay41!=15){if(!SquashDoomBigPrefix41(p,z))return true;p=owner.P(false);z=victim.Z(false);if(!p||!z)return true;}
  const auto current=*GetNativeProjectileData(p);
  if(!CanApplyNativeSourceProjectileDamage41(p,z,0,current.damage,current.sourceFromType41,false))return true;
  (void)ApplyNativeSourceProjectileDamage41(p,z,0,current.damage,current.sourceFromType41,false);
  p=owner.P();z=victim.Z(false);if(!p||!z)return true;
  GetNativeProjectileData(p)->sourceMovingWay41=15;p->mMotionType=NativeProjectileMetadataMotion(*GetNativeProjectileData(p));p->mRow=z->mRow;p->mVelX=float(2.5*kFusionBasePixelsX*.01);
  p->mAccZ=float(9.81*GetNativeFusionPixelsY(owner.board)*.0001);
  Shooter33ImpactSound41(owner,victim);return true; // Source hitCount-- cancels BulletHelper's increment.
 }
 if(SourceHamburger243FirePayload41(shot.kind)){
  if(z){if(!ApplyNativeSourceFireZombieDamage41(p,z,true))return true;}
  else {LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(59,60)),.5f,1.f);
   owner.app->AddTodParticle(p->mPosX+20,p->mPosY+p->mPosZ+20,p->mRenderOrder,PARTICLE_FIREBALL_DEATH);
   LawnNet::NetBroadcastParticle(owner.app,p->mPosX+20,p->mPosY+p->mPosZ+20,p->mRenderOrder,PARTICLE_FIREBALL_DEATH);}
  if((p=owner.P()))p->Die();return true;
 }
 const bool cold=shot.kind==15||shot.kind==21;const uint16_t fx=cold?24:44;
 std::optional<Shooter33ZombieKey41>victim;if(z)victim.emplace(z);
 if(z){
  if(cold){(void)AddNativeColdLevel(z,10);z=victim->Z(false);p=owner.P();if(!p||!z)return true;}
  const int amount=int(uint32_t(shot.damage)*(cold&&z->mIceTrapCounter>0?4u:1u));
  const int type=cold?2:0; // Bullet_star.HitDamageType returns Normal outside Left6.
  if(!CanApplyNativeSourceProjectileDamage41(p,z,type,amount,shot.sourceFromType41,false))return true;
  (void)ApplyNativeSourceProjectileDamage41(p,z,type,amount,shot.sourceFromType41,false);
 }
 if(!(p=owner.P()))return true;z=victim?victim->Z(false):nullptr;
 if(shot.kind!=37)(void)SpawnNativeSourceEffect269(owner.board,fx,p->mPosX+20,p->mPosY+p->mPosZ+20,Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,z?z->mRow:p->mRow,1),true);
 if(!owner.World())return true;
 if(victim)Shooter33ImpactSound41(owner,*victim);else LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if((p=owner.P()))p->Die();return true;
}
bool MoveHamburger243Projectile41(Projectile*p)
{
 if(!Hamburger243Projectile41(p))return false;if(!Host(p)||p->mDead)return true;const auto shot=*GetNativeProjectileData(p);
 float age=0;bool expired=false;if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(shot.sourceMovingWay41,age,expired))return true;
 const double sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
 const double maxX=1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85;
 if(expired||sx< -12||sx>maxX){p->Die();return true;}
 if(SourceSquashJumpClass41(shot.kind)&&shot.sourceMovingWay41==2)return MoveNativeSourceWay2_41(p);
 const float py=float(GetNativeFusionPixelsY(p->mBoard));
 if(shot.kind==39)p->mRotationSpeed=std::fmod(p->mRotationSpeed+float(5*30*.01*3.14159265358979323846/180),float(2*3.14159265358979323846));
 if(!(p->mBoard->mMainCounter&1)){
  if(shot.sourceMovingWay41==15){
   if(p->mPosY+20>=p->mShadowY&&p->mVelY>0){p->mPosY=p->mShadowY-20;p->mVelY=-4.f*py*.01f;
    Shooter33ProjectileKey41 key(p);(void)Hamburger243JumpLand28_41(p);if(!(p=key.P()))return true;}
   p->mVelY+=p->mAccZ*2;
  }else {p->mVelX=shot.sourceNormalSpeed41*float(kFusionBasePixelsX)*.01f;p->mVelY=0;
   bool land=false;if(!StepNativeSourceFlatBulletRoof41(p,.02f,land))return true;if(land)return Hamburger243ProjectileHit41(p,nullptr);}
  if(shot.kind==55||SourceHamburger243MelonPayload41(shot.kind))p->mRotation+=GeneratedKernel41RotationStep(p->mBoard->mMainCounter,p->mVelX,shot.sourceMovingWay41);
 }
 p->mShadowY=Shooter33LandY41(p->mBoard,p->mPosX+20,p->mRow)-.2f*py;
 p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
bool CollideHamburger243Projectile41(Projectile*p)
{
 if(!Hamburger243Projectile41(p))return false;if(!Host(p)||p->mDead||GetNativeProjectileData(p)->sourceMovingWay41==15)return true;
 Shooter33ProjectileKey41 owner(p);std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(owner.board,order))return true;
 for(auto uid:order){p=owner.P();if(!p)return true;auto*z=owner.board->mZombies.DataArrayTryToGet(uid);
  if(Hamburger243ProjectileTarget41(p,z)&&Shooter33Touches41(p,z))(void)Hamburger243ProjectileHit41(p,z);}
 return true;
}
Projectile* CreateHamburger243Projectile41(Plant*p,uint16_t kind,int raw,float x,float y,int row=-1,uint8_t way=0)
{
 if(!Live(p)||!((GetNativePlantData(p)->kind==243&&way==0)||(GetNativePlantData(p)->kind==1047&&kind==28&&(way==0||way==2)))||!SourceHamburger243Payload41(kind)||SourceHamburger243FirePayload41(kind)||raw<0||!Hamburger243Effects41(p->mBoard,kind))return nullptr;
 if(row<0)row=p->mRow;if(row>=GetNativeFusionRowCount(p->mBoard))return nullptr;
 NativeProjectileData shot;shot.kind=kind;shot.damage=raw;
 if(!PrepareNativeProjectileSource41(shot,GetNativePlantData(p)->kind,way)||!MarkNativeSourceCapturedAttack41(shot,p))return nullptr;
 shot.sourcePierceMaxHits41=kind==24?3:0;const auto carrier=NativeSourceHamburger243Carrier41(kind);
 const auto motion=NativeProjectileMetadataMotion(shot);if(!NativeProjectileMetadataValid(shot,carrier,motion))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,row,carrier);if(!q)return nullptr;
 q->mMotionType=motion;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=0;q->mRotation=q->mRotationSpeed=0;
 // Squash.InitData's actual fields are overwritten by the first MoveWay0
 // fixed step. Retain them until that step, including their source RNG draw.
 q->mVelX=(kind==28?RandRangeFloat(1.8f,2.f):6.f)*float(kFusionBasePixelsX)*.01f;
 q->mVelY=kind==28?9.81f*float(GetNativeFusionPixelsY(p->mBoard))*.01f:0.f;
 q->mShadowY=Shooter33LandY41(p->mBoard,x,row)-.2f*float(GetNativeFusionPixelsY(p->mBoard));q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}
 GetNativeContext(p->mBoard)->sourceFlatShootingFloat41[p->mBoard->mProjectiles.DataArrayGetID(q)]=.3f;return q;
}
Projectile* FireHamburger243Peas41(Plant*torch,Projectile*old,uint16_t kind,int extra)
{
 if(!Live(torch)||!Hamburger243Projectile41(old)||GetNativeProjectileData(old)->kind!=0||!SourceHamburger243FirePayload41(kind)||extra<0||!Hamburger243Effects41(old->mBoard,kind))return nullptr;
 Shooter33ProjectileKey41 owner(old);const auto prior=*GetNativeProjectileData(old);float age=0;if(!SampleNativeProjectileSourceExist41(old,age))return nullptr;
 const auto*pd=GetNativePlantData(torch);if(!pd||int64_t(prior.damage)+extra>(std::numeric_limits<int>::max)())return nullptr;
 NativeProjectileData shot;shot.kind=kind;shot.damage=prior.damage+extra;shot.sourceNormalSpeed41=prior.sourceNormalSpeed41==0?6.f:prior.sourceNormalSpeed41;
 if(!PrepareNativeProjectileSource41(shot,prior.sourceFromType41,prior.sourceMovingWay41,0,age))return nullptr;
 shot.sourceCapturedAttack41=prior.sourceCapturedAttack41;shot.sourceRogueStatus41=prior.sourceRogueStatus41;shot.sourceBulletStatus41=prior.sourceBulletStatus41;
 shot.sourceShootByZombie41=prior.sourceShootByZombie41;shot.lastTorchId=torch->mNetId;shot.lastTorchToken=pd->instanceToken;
 const auto carrier=NativeSourceHamburger243Carrier41(kind);if(!NativeProjectileMetadataValid(shot,carrier,MOTION_STRAIGHT))return nullptr;
 auto*q=owner.board->AddProjectile(int(old->mPosX),int(old->mPosY+old->mPosZ),old->mRenderOrder,old->mRow,carrier);if(!q)return nullptr;
 q->mMotionType=MOTION_STRAIGHT;q->mPosX=old->mPosX;q->mPosY=old->mPosY+old->mPosZ;q->mPosZ=0;q->mShadowY=old->mShadowY;
 q->mVelX=old->mVelX;q->mVelY=old->mVelY+old->mVelZ;q->mVelZ=0;q->mAccZ=old->mAccZ;q->mRotation=old->mRotation;q->mRotationSpeed=0;
 q->mX=int(q->mPosX);q->mY=int(q->mPosY);if(!AttachNativeProjectile(owner.board,q,shot)){q->Die();return nullptr;}
 // FirePeas copies velocity/acceleration/normalSpeed, but not Bullet.height.
 GetNativeContext(owner.board)->sourceFlatShootingFloat41[owner.board->mProjectiles.DataArrayGetID(q)]=.3f;
 LawnNet::NetPlaySourceSound284(owner.app,61,.5f,1.f);
 // The original pea's virtual OnFire is empty. Source FirePeas then destroys it.
 if((old=owner.P()))old->Die();return q;
}
}
