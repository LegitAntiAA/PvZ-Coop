// Genuine Bullet_puffPotato (source Bullet7), shared by normal/rage factories.
namespace {
bool PotatoPea7_41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&(d->kind==7||(d->kind==92&&d->sourceFromType41==1170))&&!d->isZombieBullet&&!d->sourceShootByZombie41&&
 NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
bool PotatoPea7Target41(const Projectile*p,Zombie*z)
{
 const auto*d=GetNativeProjectileData(p);const auto*zd=GetNativeSourceZombieData(z);int team=0;
 return z&&zd&&!z->mDead&&z->mBoard==p->mBoard&&GetNativeFusionZombieHealth(z)>0&&
  zd->collisionLayer41==MiasmaSourceLayer41::Zombie&&TryReadNativeZombieTeam41(z,team)&&team==1&&
  ShooterGroup41Land(GetNativeFusionZombieStatus(z))&&
  (d->sourceMovingWay41==5||z->mRow==p->mRow||zd->kind==44||zd->kind==46);
}
bool PotatoPea7Hit41(Projectile*p,Zombie*z)
{
 if(!PotatoPea7_41(p))return false;if(!Host(p)||p->mDead)return true;SourcePuffShooter41Call call(p,z);
 const bool hadTarget=z!=nullptr;const uint8_t way=GetNativeProjectileData(p)->sourceMovingWay41;
 if(z){if(!PotatoPea7Target41(p,z)||!CanApplyNativeSourceProjectileDamage41(p,z,0,call.raw,call.report,false))return true;
  (void)ApplyNativeSourceProjectileDamage41(p,z,0,call.raw,call.report,false);}
 if(!call.Same()||!(p=call.P()))return true;z=call.Z(true);
 if(hadTarget&&!z){Retire(p);return true;}
 // Actual CreateParticle15 PotatoSplat/current victim row is a pure198/199
 // presentation tail deferred independently; no native particle alias.
 FusionSource41ImpactSoundPlan sounds;
 if(hadTarget){if(!SourcePlainPeaSound41(z,way,sounds)){Retire(p);return true;}}
 else {sounds.groups=1;sounds.first[0]=0;sounds.count[0]=3;}
 for(uint8_t i=0;i<sounds.groups;++i)LawnNet::NetPlaySourceSound284(call.app,uint16_t(sounds.first[i]+RandRangeInt(0,sounds.count[i]-1)),.5f,1.f);
 if((p=call.P()))Retire(p);return true;
}
bool MovePotatoPea7_41(Projectile*p)
{
 if(!PotatoPea7_41(p))return false;if(!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 const auto*d=GetNativeProjectileData(p);float age=0;bool expired=false;
 if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,age,expired))return true;
 const double py=GetNativeFusionPixelsY(p->mBoard),sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
 const double sy=2.3-(p->mPosY+20-(p->mBoard->GridToPixelY(0,0)+50))/py,pitch=p->mBoard->StageHasRoof()||GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
 if(expired||sx< -12||sx>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||sy<2.3-pitch/py*(GetNativeFusionRowCount(p->mBoard)-1)-.6||sy>6.5){Retire(p);return true;}
 if(!(p->mBoard->mMainCounter&1)){
  bool land=false;if(!StepNativeSourceFlatBulletRoof41(p,.02f,land))return true;if(land){PotatoPea7Hit41(p,nullptr);return true;}
  p->mVelX=float((d->sourceMovingWay41==5?std::cos(p->mRotation):d->sourceMovingWay41==6?-1.:1.)*d->sourceNormalSpeed41*kFusionBasePixelsX*.01);
  p->mVelY=d->sourceMovingWay41==5?float(-std::sin(p->mRotation)*d->sourceNormalSpeed41*py*.01):0.f;
  if(d->sourceMovingWay41==2){
   // MoveWay_right2 writes signed normalSpeed into both components. The actual
   // left-facing ThreeMine writer negates it, including its vertical response.
   const float target=Shooter33LandY41(p->mBoard,p->mPosX+20,p->mRow)-float(py);
   p->mVelY=((target-(p->mPosY+20))*d->sourceNormalSpeed41)*.01f;}
 }
 p->mShadowY=(d->sourceMovingWay41==0||d->sourceMovingWay41==6)?Shooter33LandY41(p->mBoard,p->mPosX+20,p->mRow)-.2f*float(py):p->mPosY+20+.7f*float(py);
 p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
bool CollidePotatoPea7_41(Projectile*p)
{
 if(!PotatoPea7_41(p))return false;if(!Host(p)||p->mDead)return true;Shooter33ProjectileKey41 key(p);
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return true;
 for(auto uid:order){if(!(p=key.P()))return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);
  if(PotatoPea7Target41(p,z)&&Shooter33Touches41(p,z)){PotatoPea7Hit41(p,z);return true;}}
 return true;
}
Projectile* EmitPotatoPea7_41(Plant*p,int raw,float x,float y,float angle,uint8_t way,bool anonymous,int row=-1,float speed=6.f,const NativePlant41Key*allocatedOwner=nullptr,uint16_t bulletKind=7)
{
 const auto*d=GetNativePlantData(p);if(!p||!d||(d->kind!=1432&&d->kind!=368&&d->kind!=1007&&d->kind!=1170&&d->kind!=1240)||!Host(p)||
  ((!allocatedOwner)&&(p->mDead||!p->mIsOnBoard))||raw<0||
  (d->kind==1170?(way!=1||bulletKind!=92||anonymous||allocatedOwner):bulletKind!=7||
   (d->kind==368?(way!=0&&way!=2&&way!=5&&way!=6):d->kind==1240?(way!=0&&way!=2):(way!=0&&way!=5)))||!std::isfinite(speed)||
  !EnsureNativeProjectileVisuals(p->mBoard,bulletKind))return nullptr;
 if(allocatedOwner){NativePlant41Facts facts;if(d->kind!=1007||allocatedOwner->kind!=1007||
   !TryReadNativePlant41(*allocatedOwner,facts)||allocatedOwner->board!=p->mBoard||
   allocatedOwner->fullUid!=p->mBoard->mPlants.DataArrayGetID(p)||allocatedOwner->instanceToken!=d->instanceToken)return nullptr;}
 if(row<0)row=p->mRow;if(row>=GetNativeFusionRowCount(p->mBoard))return nullptr;
 NativeProjectileData shot;shot.kind=bulletKind;shot.damage=raw;
 if(!PrepareNativeProjectileSource41(shot,anonymous?-1:int(d->kind),way)||
  !(allocatedOwner?MarkNativeSourceCapturedAttackAllocated41(shot,*allocatedOwner):MarkNativeSourceCapturedAttack41(shot,p)))return nullptr;
 shot.sourceNormalSpeed41=speed;
 const auto type=bulletKind==92?PROJECTILE_PUFF:PROJECTILE_PEA;
 const auto motion=way==1?MOTION_PUFF:way==5?MOTION_STAR:way==2?MOTION_THREEPEATER:way==6?MOTION_BACKWARDS:MOTION_STRAIGHT;if(!NativeProjectileMetadataValid(shot,type,motion))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,row,type);if(!q)return nullptr;
 q->mMotionType=motion;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=0;q->mRotation=float(double(angle)*pi/180.);q->mRotationSpeed=0;
 q->mVelX=float((way==5?std::cos(q->mRotation):way==6?-1.:1.)*shot.sourceNormalSpeed41*kFusionBasePixelsX*.01);
 q->mVelY=way==5?float(-std::sin(q->mRotation)*shot.sourceNormalSpeed41*GetNativeFusionPixelsY(p->mBoard)*.01):0.f;
 if(way==2)q->mVelY=((Shooter33LandY41(p->mBoard,x,row)-float(GetNativeFusionPixelsY(p->mBoard))-y)*speed)*.01f;
 q->mShadowY=way==5||way==2?y+.7f*float(GetNativeFusionPixelsY(p->mBoard)):Shooter33LandY41(p->mBoard,x,row)-.2f*float(GetNativeFusionPixelsY(p->mBoard));
 q->mX=int(q->mPosX);q->mY=int(q->mPosY);if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}
 GetNativeContext(p->mBoard)->sourceFlatShootingFloat41[p->mBoard->mProjectiles.DataArrayGetID(q)]=.3f;return q;
}
}
Projectile* EmitNativeSourcePeaMine1007Shot41(const NativePlant41Key&key,int raw,float x,float y,float angle,uint8_t way,bool allocated)
{
 NativePlant41Facts facts;if(key.kind!=1007||!FusionUsesSource41Plant(1007)||!TryReadNativePlant41(key,facts)||
  !NativeSourcePlantDamage41WorldSupported(key.board))return nullptr;
 auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);
 return EmitPotatoPea7_41(p,raw,x,y,angle,way,false,-1,6.f,allocated?&key:nullptr);
}
bool NativeSourcePeaMine1007Shootable41(Plant*p)
{const auto*d=GetNativePlantData(p);return p&&d&&d->kind==1007&&FusionUsesSource41Plant(1007)&&Host(p)&&!p->mDead&&Shooter33BaseShootable41(p);}
