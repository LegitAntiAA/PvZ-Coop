namespace {
bool SourceFlat8_10_50_41(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&(d->sourceFromType41==-1||NativeSourceProjectilePhysicalMode41(*d))&&
  (d->kind==8||d->kind==9||d->kind==10||d->kind==50)&&(d->sourceMovingWay41==0||d->sourceMovingWay41==6||NativeSourceProjectilePhysicalMode41(*d))&&
  !d->isZombieBullet&&!d->sourceShootByZombie41&&!d->fireState&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
}
bool SourceFlat8_10_50Target41(const Projectile*p,Zombie*z)
{
 if(const auto*physical=GetNativeProjectileData(p);physical&&NativeSourceProjectilePhysicalMode41(*physical))return NativeSourceCurrentMovementCanHit41(p,z);
 const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&d&&!z->mMindControlled&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&
  ShooterGroup41Land(GetNativeFusionZombieStatus(z))&&(z->mRow==p->mRow||d->kind==44||d->kind==46);
}
bool SourceFlat8_10_50Hit41(Projectile*p,Zombie*z)
{
 if(!SourceFlat8_10_50_41(p))return false;if(!Host(p)||p->mDead)return true;
 if(z&&(!SourceFlat8_10_50Target41(p,z)||!Shooter33Touches41(p,z)))return true;
 const auto shot=*GetNativeProjectileData(p);Shooter33ProjectileKey41 owner(p);
 if(shot.kind==8)return SourceSmallSun8Impact41(p,z);
 if(shot.kind==50){
  if(z){if(!ApplyNativeSourceFireZombieDamage41(p,z,true))return true;}
  else LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
  if((p=owner.P()))p->Die();return true; // Actual shared FireZombie33/HitLand2 particle presentation debt.
 }
 // Bullet_puffPea is a distinct class: Left6 uses Shieldless4, all other
 // admitted flat ways Normal0. Never replace this dispatch by Bullet_pea0.
 const int type=shot.kind==10&&shot.sourceMovingWay41==6?4:0;const uint16_t fx=shot.kind==9?17:0;std::optional<Shooter33ZombieKey41> victim;if(z)victim.emplace(z);
 if(!EnsureNativeSourceEffect269(owner.board,fx))return true;
 if(z){if(!CanApplyNativeSourceProjectileDamage41(p,z,type,shot.damage,shot.sourceFromType41,false))return true;
  (void)ApplyNativeSourceProjectileDamage41(p,z,type,shot.damage,shot.sourceFromType41,false);}
 if(!(p=owner.P()))return true;
 (void)SpawnNativeSourceEffect269(owner.board,fx,p->mPosX+20,p->mPosY+p->mPosZ+20,p->mRenderOrder,true);
 if(!owner.World())return true;
 if(victim)Shooter33ImpactSound41(owner,*victim);else LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if((p=owner.P()))p->Die();return true;
}
bool MoveSourceFlat8_10_50_41(Projectile*p)
{
 if(!SourceFlat8_10_50_41(p))return false;if(!Host(p)||p->mDead)return true;const auto*d=GetNativeProjectileData(p);
 float age=0;bool expired=false;if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,age,expired))return true;
 const double sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
 const double maxX=1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85;if(expired||sx< -12||sx>maxX){p->Die();return true;}
 p->mVelX=(d->sourceMovingWay41==6?-1.f:1.f)*d->sourceNormalSpeed41*float(kFusionBasePixelsX)*.01f;p->mVelY=0;
 if(!(p->mBoard->mMainCounter&1)){bool land=false;if(!StepNativeSourceFlatBulletRoof41(p,.02f,land))return true;
  if(land){SourceFlat8_10_50Hit41(p,nullptr);return true;}}
 const float py=float(GetNativeFusionPixelsY(p->mBoard));p->mShadowY=Shooter33LandY41(p->mBoard,p->mPosX+20,p->mRow)-(d->kind==10?.1f:.2f)*py;
 p->mPosX+=p->mVelX;p->mX=int(p->mPosX);p->mY=int(p->mPosY+p->mPosZ);return true;
}
bool CollideSourceFlat8_10_50_41(Projectile*p)
{
 if(!SourceFlat8_10_50_41(p))return false;if(!Host(p)||p->mDead)return true;Shooter33ProjectileKey41 owner(p);
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return true;
 for(auto uid:order){p=owner.P();if(!p)return true;auto*z=owner.board->mZombies.DataArrayTryToGet(uid);
  if(SourceFlat8_10_50Target41(p,z)&&Shooter33Touches41(p,z)){SourceFlat8_10_50Hit41(p,z);return true;}}
 return true;
}
bool SourceFlat8_10_50Rect41(const Projectile*p,Sexy::Rect&r)
{
 if(!SourceFlat8_10_50_41(p))return false;std::array<MiasmaPoint41,4> points;if(!Shooter33Box41(p,points)){r={0,0,0,0};return true;}
 float x=points[0].x,y=points[0].y,right=x,bottom=y;for(unsigned i=1;i<4;++i){x=(std::min)(x,points[i].x);right=(std::max)(right,points[i].x);y=(std::min)(y,points[i].y);bottom=(std::max)(bottom,points[i].y);}
 const int ix=int(std::floor(x)),iy=int(std::floor(y));r={ix,iy,int(std::ceil(right))-ix,int(std::ceil(bottom))-iy};return true;
}
Projectile* CreateSourceFlat8_10_50_41(Plant*p,uint16_t kind,int raw,float x,float y,uint8_t way,uint8_t status)
{
 if(!Live(p)||(kind!=8&&kind!=9&&kind!=10&&kind!=50)||(way!=0&&way!=6)||raw<0||!EnsureNativeProjectileVisuals(p->mBoard,kind))return nullptr;
 NativeProjectileData shot;shot.kind=kind;shot.damage=raw;
 if(!PrepareNativeProjectileSource41(shot,-1,way)||!MarkNativeSourceCapturedAttack41(shot,p))return nullptr;shot.sourceBulletStatus41=status;const auto engine=kind==50?PROJECTILE_FIREBALL:kind==9?PROJECTILE_PUFF:PROJECTILE_PEA;
 const auto motion=way==6?MOTION_BACKWARDS:MOTION_STRAIGHT;if(!NativeProjectileMetadataValid(shot,engine,motion))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,engine);if(!q)return nullptr;
 q->mMotionType=motion;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=0;q->mRotation=q->mRotationSpeed=0;
 q->mVelX=(way==6?-1.f:1.f)*6.f*float(kFusionBasePixelsX)*.01f;q->mVelY=0;q->mShadowY=y+.7f*float(GetNativeFusionPixelsY(p->mBoard));
 q->mX=int(q->mPosX);q->mY=int(q->mPosY);if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}
 GetNativeContext(p->mBoard)->sourceFlatShootingFloat41[p->mBoard->mProjectiles.DataArrayGetID(q)]=.3f;return q;
}
}
