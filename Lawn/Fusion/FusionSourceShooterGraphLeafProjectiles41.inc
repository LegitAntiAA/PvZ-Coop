// Actual smallSun8 and poisonSpark207; their shared base movement is reused.
namespace {
bool GraphLeafSmallSun8_41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==8&&d->sourceFromType41==242&&d->sourceMovingWay41==12&&d->sourceBulletStatus41==3&&!d->isZombieBullet&&!d->sourceShootByZombie41&&!d->fireState;}
bool GraphLeafPoison207_41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==207&&d->sourceFromType41==306&&d->sourceMovingWay41==0&&!d->isZombieBullet&&!d->sourceShootByZombie41&&!d->fireState;}
bool GraphLeafProjectile41(const Projectile*p){return GraphLeafSmallSun8_41(p)||GraphLeafPoison207_41(p);}
bool GraphLeafProjectileRect41(const Projectile*p,Sexy::Rect&r)
{
 if(!GraphLeafProjectile41(p))return false;std::array<MiasmaPoint41,4> v;if(!Shooter33Box41(p,v))return false;
 float loX=v[0].x,hiX=loX,loY=v[0].y,hiY=loY;for(unsigned i=1;i<4;++i){loX=(std::min)(loX,v[i].x);hiX=(std::max)(hiX,v[i].x);loY=(std::min)(loY,v[i].y);hiY=(std::max)(hiY,v[i].y);}
 const int x=int(std::floor(loX)),y=int(std::floor(loY));r=Sexy::Rect(x,y,int(std::ceil(hiX))-x+1,int(std::ceil(hiY))-y+1);return true;
}
bool GraphLeafProjectileTarget41(const Projectile*p,Zombie*z)
{
 const auto*d=GetNativeProjectileData(p);const auto*zd=GetNativeSourceZombieData(z);
 if(!d||!z||z->mDead||!zd||p->mBoard!=z->mBoard||z->mMindControlled||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie||GetNativeFusionZombieHealth(z)<=0||
    !ShooterGroup41Land(GetNativeFusionZombieStatus(z)))return false;
 return d->kind==8?p->mBoard->ZombieTryToGet(p->mTargetZombieID)==z:z->mRow==p->mRow||zd->kind==44||zd->kind==46;
}
bool GraphLeafPoison207Area41(const Shooter33ProjectileKey41&key,int row)
{
 auto*p=key.P();if(!p)return true;std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 std::vector<NativePoisonRecipient41> query;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);NativePoisonRecipient41 recipient;
  if(z&&!z->mDead&&d&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&ShooterSourceCircleTouches41(p,z,1.5)&&CaptureNativePoisonRecipient41(z,recipient))query.push_back(recipient);}
 for(const auto&recipient:query){p=key.P();if(!p)return true;auto*z=ResolveNativePoisonRecipient41(recipient);
  if(!z||z->mMindControlled||!ShooterGroup41Land(GetNativeFusionZombieStatus(z))||std::abs(z->mRow-row)>1)continue;
  const auto shot=*GetNativeProjectileData(p);const int multiplier=(std::max)(GetNativePoisonLevel(z),5);
  const int64_t raw=int64_t(shot.damage)*multiplier;if(raw>(std::numeric_limits<int>::max)())continue;
  (void)ApplyNativeSourceProjectileDamage41(p,z,1,int(raw),shot.sourceFromType41,false);
  if(!key.World())return true;(void)SetNativePoisonAllocated41(recipient,10.f); // Actual Slot60 SetPoison, distinct from210 Slot61 Add.
 }return true;
}
bool GraphLeafSmallSun8Hit41(Projectile*p,Zombie*z,bool contact=true)
{
 if(!GraphLeafSmallSun8_41(p))return false;if(!Host(p)||p->mDead||!GraphLeafProjectileTarget41(p,z)||contact&&!Shooter33Touches41(p,z))return true;
 Shooter33ProjectileKey41 key(p);Shooter33ZombieKey41 victim(z);const auto shot=*GetNativeProjectileData(p);
 if(!CanApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false)||key.board->mCoins.mSize>=key.board->mCoins.mMaxSize)return true;
 if(!RememberFusionRollingHit(GetNativeContext(key.board)->rollingHits,key.uid,victim.uid))return true;
 // BulletStatus3 creates the real LittleSun13 BEFORE damage. Its canonical
 // value5/item13 then enters the existing native producer/collection paths.
 auto*coin=key.board->AddCoin(int(p->mPosX+20),int(p->mPosY+20),COIN_SMALLSUN,COIN_MOTION_FROM_PLANT,SEED_NONE,5);
 if(!coin||!AttachNativeCoinValue(key.board,coin,5))return true;
 auto*c=GetNativeContext(key.board);const auto it=c->coinValues.find(key.board->mCoins.DataArrayGetID(coin));
 if(it==c->coinValues.end())return true;it->second.sourceSunItem41=13;NativeSourceProducerSunBorn41(coin);
 if(!(p=key.P())||!(z=victim.Z(false)))return true;
 (void)ApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false);Shooter33ImpactSound41(key,victim);
 if((p=key.P()))p->Die();return true; // Actual CreateParticle96 deferred; no fire/other-payload alias.
}
bool GraphLeafProjectileHit41(Projectile*p,Zombie*z)
{
 if(GraphLeafSmallSun8_41(p))return GraphLeafSmallSun8Hit41(p,z);
 if(!GraphLeafPoison207_41(p))return false;if(!Host(p)||p->mDead||!GraphLeafProjectileTarget41(p,z)||!Shooter33Touches41(p,z))return true;
 Shooter33ProjectileKey41 key(p);const auto uid=key.board->mZombies.DataArrayGetID(z);const int row=z->mRow;
 if(!RememberFusionRollingHit(GetNativeContext(key.board)->rollingHits,key.uid,uid))return true;
 (void)GraphLeafPoison207Area41(key,row);if(key.World())LawnNet::NetPlaySourceSound284(key.app,70,.5f,1.f);
 if((p=key.P()))if(++p->mNumPierced>=3)p->Die();return true; // Actual ParticleManager143 deferred.
}
bool MoveGraphLeafProjectile41(Projectile*p)
{
 if(GraphLeafSmallSun8_41(p))return MoveSourceSmoothTrack12_41(p,nullptr,GraphLeafSmallSun8Hit41);
 if(!GraphLeafPoison207_41(p))return false;if(!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 auto*d=GetNativeProjectileData(p);float exist=0;bool expired=false;
 if(!SampleNativeProjectileSourceExist41(p,exist)||!LawnFusionGenerated41::TrySourceBaseLifetime41(0,exist,expired))return true;
 const double py=GetNativeFusionPixelsY(p->mBoard),sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
 const double sy=2.3-(p->mPosY+20-(p->mBoard->GridToPixelY(0,0)+50))/py,pitch=p->mBoard->StageHasRoof()||GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
 if(expired||sx< -12||sx>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||sy<2.3-pitch/py*(GetNativeFusionRowCount(p->mBoard)-1)-.6||sy>6.5){p->Die();return true;}
 if(!(p->mBoard->mMainCounter&1)){p->mVelX=d->sourceNormalSpeed41*float(kFusionBasePixelsX)*.01f;p->mVelY=0;}
 p->mShadowY=p->mPosY+20+float(.7*py);p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
bool CollideGraphLeafProjectile41(Projectile*p)
{
 if(!GraphLeafProjectile41(p))return false;if(!Host(p)||p->mDead)return true;Shooter33ProjectileKey41 key(p);
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return true;
 for(auto uid:order){p=key.P();if(!p)return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);
  if(GraphLeafProjectileTarget41(p,z)&&Shooter33Touches41(p,z))GraphLeafProjectileHit41(p,z);}
 return true;
}
Projectile*CreateGraphLeafProjectile41(Plant*p,uint16_t kind,int raw,float x,float y)
{
 const auto*d=GetNativePlantData(p);const uint8_t way=kind==8?12:0;
 if(!p||!d||!Host(p)||p->mDead||!p->mIsOnBoard||!FusionUsesSource41Plant(d->kind)||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||
    raw<0||!EnsureNativeProjectileVisuals(p->mBoard,kind)||!(kind==3&&d->kind==301||kind==8&&d->kind==242||kind==207&&d->kind==306))return nullptr;
 NativeProjectileData shot;shot.kind=kind;shot.damage=raw;shot.sourceNormalSpeed41=kind==8?6.f:12.f;
 if(!PrepareNativeProjectileSource41(shot,d->kind,way)||!MarkNativeSourceCapturedAttack41(shot,p))return nullptr;
 if(kind==8)shot.sourceBulletStatus41=3;if(kind==207)shot.sourcePierceMaxHits41=3;
 const auto motion=kind==8?MOTION_HOMING:MOTION_STRAIGHT;if(!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,motion))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=motion;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=0;q->mShadowY=y;
 q->mVelX=shot.sourceNormalSpeed41*float(kFusionBasePixelsX)*.01f;q->mVelY=0;q->mRotation=q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}return q;
}
}
bool IsNativeSourceSmoothTrack12Projectile41(const Projectile*p){return Shadow210Projectile41(p)||GraphLeafSmallSun8_41(p);}
