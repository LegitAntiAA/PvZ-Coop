namespace {
bool NpcDoom41Authority(Board*b)
{return b&&b->mApp&&b->mApp->mBoard==b&&!b->mApp->NetIsClient()&&NativeSourceDamage41WorldSupported(b)&&GetNativeContext(b);}
bool SourceNpcDoom194(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==194&&d->sourceShootByZombie41&&(d->sourceFromType41==-1||NativeSourceProjectilePhysicalMode41(*d))&&d->sourceBulletStatus41==0&&(d->sourceMovingWay41==0||d->sourceMovingWay41==6||NativeSourceProjectilePhysicalMode41(*d));}
bool NpcDoom194HitPlant41(Projectile*p,Plant*target)
{
 if(!SourceNpcDoom194(p)||!GetNativeProjectileData(p)->isZombieBullet)return false;
 if(!Host(p)||p->mDead||GetNativeProjectileData(p)->hitLatched||!target||target->mDead||!GetNativePlantData(target))return true;
 if(TryReflectNativeSourceShieldProjectile41(p,target))return true;
 SourceDoomCall41 key(p,nullptr);auto*c=GetNativeContext(key.b);if(!c)return true;
 NativeDoomNpc41Parent parent;const auto found=c->sourceDoomNpc41Parents.find(key.uid);if(found!=c->sourceDoomNpc41Parents.end())parent=found->second;
 const auto plantUid=key.b->mPlants.DataArrayGetID(target);const auto token=GetNativePlantData(target)->instanceToken;const auto net=target->mNetId;
 if(!plantUid||!token||key.b->mMainCounter>(std::numeric_limits<int>::max)()-400)return true;
 GetNativeProjectileData(p)->hitLatched=true;
 // Source B09220 schedules the same managed closure at0/1/2/3/4 seconds,
 // retaining its original target, raw payload and from_zombie after Bullet.Die.
 for(int i=0;i<5;++i)c->sourceDoomNpc41Pulses.push_back({plantUid,token,parent.uid,parent.token,net,key.b->mMainCounter+i*100,key.raw});
 c->sourceDoomNpc41Parents.erase(key.uid);LawnNet::NetPlaySourceSound284(key.app,70,.5f,1);Particle(p,PARTICLE_DOOM);p->Die();return true;
}
bool NpcDoom194PlantCollision41(Projectile*p)
{
 if(!SourceNpcDoom194(p)||!GetNativeProjectileData(p)->isZombieBullet)return false;
 const double half=2*.124992006,px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(p->mBoard);
 const double x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;
 Plant*target=nullptr;while(p->mBoard->IteratePlants(target)){
  if(target->mDead||!target->mIsOnBoard||target->mRow!=p->mRow||!GetNativePlantData(target)||!NativeSourcePlantColliderEnabled(target))continue;
  const auto r=target->GetPlantRect();if(x+half*px<r.mX||x-half*px>r.mX+r.mWidth||y+half*py<r.mY||y-half*py>r.mY+r.mHeight)continue;
  return NpcDoom194HitPlant41(p,target);
 }return false;
}
}
Projectile* CreateNativeSourceNpcDoom41(Zombie*z,uint16_t kind,int row,float x,float y,int raw)
{
 if(!z||z->mDead||z->mNetGhost||kind!=194||raw<0||row!=z->mRow||!NpcDoom41Authority(z->mBoard)||!GetNativeSourceZombieData(z)||
    !FusionUsesSource41Zombie(GetNativeFusionZombieKind(z))||!std::isfinite(x)||!std::isfinite(y))return nullptr;
 auto*b=z->mBoard;auto*c=GetNativeContext(b);const auto*source=GetNativeSourceZombieData(z);
 if(b->mProjectiles.mSize>=b->mProjectiles.mMaxSize||!EnsureNativeProjectileVisuals(b,kind))return nullptr;
 NativeProjectileData data;data.kind=kind;data.damage=raw;data.isZombieBullet=!z->mMindControlled;
 const bool backwards=z->IsWalkingBackwards();
 if(!PrepareNativeProjectileSource41(data,-1,backwards?0:6))return nullptr;data.sourceShootByZombie41=true;
 if(!NativeProjectileMetadataValid(data,PROJECTILE_PEA,MOTION_STRAIGHT))return nullptr;
 auto*p=b->AddProjectile(int(x-20),int(y-20),z->mRenderOrder-1,row,PROJECTILE_PEA);if(!p)return nullptr;
 p->mMotionType=MOTION_STRAIGHT;p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=p->mVelZ=p->mAccZ=0;p->mShadowY=y;
 p->mVelX=float((backwards?1:-1)*.06*kFusionBasePixelsX);p->mVelY=p->mRotation=p->mRotationSpeed=0;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 if(!AttachNativeProjectile(b,p,data)){p->Die();return nullptr;}
 c->sourceDoomNpc41Parents[b->mProjectiles.DataArrayGetID(p)]={b->mZombies.DataArrayGetID(z),source->instanceToken};return p;
}
void UpdateNativeSourceNpcDoom41(Board*b)
{
 if(!NpcDoom41Authority(b)||b->mPaused||b->mApp->mGameScene!=SCENE_PLAYING)return;auto*c=GetNativeContext(b);if(c->sourceDoomNpc41LastTick==b->mMainCounter)return;c->sourceDoomNpc41LastTick=b->mMainCounter;
 for(auto it=c->sourceDoomNpc41Parents.begin();it!=c->sourceDoomNpc41Parents.end();){auto*p=b->mProjectiles.DataArrayTryToGet(it->first);if(!p||p->mDead||!SourceNpcDoom194(p))it=c->sourceDoomNpc41Parents.erase(it);else ++it;}
 auto*app=b->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto same=[&](){return app->mBoard==b&&serial&&GetNativeContextLifetimeSerial41(b)==serial;};
 // Remove due entries before damage can enqueue recursively or retire the board.
 std::vector<NativeDoomNpc41Pulse> due,remaining;for(const auto&pulse:c->sourceDoomNpc41Pulses)(pulse.deadline<=b->mMainCounter?due:remaining).push_back(pulse);c->sourceDoomNpc41Pulses=std::move(remaining);
 for(const auto&pulse:due){if(!same())return;auto*p=b->mPlants.DataArrayTryToGet(pulse.plantUid);const auto*d=GetNativePlantData(p);
  if(!p||p->mDead||p->mNetId!=pulse.plantId||!d||d->instanceToken!=pulse.plantToken)continue;
  const int before=p->mPlantHealth;ApplyNativeSourcePlantDamage(p,pulse.raw,18);if(!same())return;
  p=b->mPlants.DataArrayTryToGet(pulse.plantUid);if(!p||p->mNetId!=pulse.plantId)continue;
  const int64_t debit=int64_t(before)-p->mPlantHealth;if(debit<=0)continue;
  auto*z=b->mZombies.DataArrayTryToGet(pulse.parentUid);auto*parent=GetNativeSourceZombieData(z);if(!z||z->mDead||!parent||parent->instanceToken!=pulse.parentToken)continue;
  // Actual B13530 changes the canonical body HP/max, not armor or poison.
  // UpdateHealthText virtual80 only presents these same already-written values.
  if(parent->health<float(z->mBodyMaxHealth)){
   z->mBodyMaxHealth=int(float(z->mBodyMaxHealth)*.99f);parent->health=float(int(parent->health*.99f));
   parent->health=float(int((std::min)(float(z->mBodyMaxHealth),parent->health+float(debit))));z->mBodyHealth=NativeSourceZombieLivenessHealth(parent->health);
  }
 }
}
