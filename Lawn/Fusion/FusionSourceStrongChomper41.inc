bool StrongSource41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1013&&FusionUsesSource41Plant(1013);}
Zombie* StrongSourceTarget41(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return nullptr;Zombie*z=nullptr,*best=nullptr;float least=(std::numeric_limits<float>::max)();
 while(p->mBoard->IterateZombies(z)){
  const auto*d=GetNativeSourceZombieData(z);const int status=GetNativeFusionZombieStatus(z);if(!d||z->mDead||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||!SourceChomper41CanAcquire(status,z->mMindControlled,d->beforeDying)||status==27||z->mRow!=p->mRow)continue;
  std::array<MiasmaPoint41,8>a;uint8_t n=0;bool on=false,touch=false;const float py=float(GetNativeFusionPixelsY(p->mBoard));
  if(!QueryNativeMiasmaRootCollider41(z,a,n,on)||!on||!FusionShulkBoxPolygon41(x,y-2*py,x+2*kFusionBasePixelsX,y,{a.data(),n},touch)||!touch)continue;
  const float first=float(GetNativeFusionZombieHealth(z))+float(z->mHelmHealth);if(first<least){least=first;best=z;}}
 if(best)return best;
 z=nullptr;while(p->mBoard->IterateZombies(z)){const auto*d=GetNativeSourceZombieData(z);if(d&&!z->mDead&&z->mIsEating&&z->FindPlantTarget(ATTACKTYPE_CHEW)==p&&SourceChomper41CanAcquire(GetNativeFusionZombieStatus(z),z->mMindControlled,d->beforeDying,d->sourceCurse13))return z;}return nullptr;
}
void StrongSourceBite41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;auto*z=key.board->ZombieTryToGet(p->mTargetZombieID);const auto*zd=GetNativeSourceZombieData(z);
 if(!z||!zd||z->mDead||z->mMindControlled){p->mTargetZombieID=ZOMBIEID_NULL;LawnNet::NetPlaySourceSound284(p->mApp,49,.5f,1.f);return;}
 int attack=0;if(!GetNativeSourceAttackDamage41(p,attack))return;const bool heavy=zd->sourceFirstArmorPresent41||float(GetNativeFusionZombieHealth(z))>float(attack)*2.5f;
 auto*c=EditNativeAttributeClock41(p);if(!c)return;const bool charged=c->remaining==0;const int damage=heavy?(charged?1000000:attack):PlantDamageSourceInt32(float(attack)*2.5f);
 const int recovery=heavy?(charged?PlantDamageSourceInt32(float(p->mPlantMaxHealth)*4):attack):SourcePlantDamage41Subtract(attack,-attack);
 if(!CanApplyNativeSourceTypedDamage41(z,heavy&&charged?14:1,damage,1013,false))return;
 (void)ApplyNativeSourceTypedDamage41(z,heavy&&charged?14:1,damage,1013,false);if(!(p=ResolveNativeAttributePlant41(key)))return;
 (void)RecoverNativeSourcePlant41(p,recovery);if(!(p=ResolveNativeAttributePlant41(key)))return;
 if(heavy&&charged){c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;if(c&&TryAssignSourceAttributeCountdown41(*c,40,next))*c=next;}
 GetNativePlantData(p)->batchBagCount=heavy?uint16_t(4+Sexy::Rand(2)):6;
 p->mTargetZombieID=ZOMBIEID_NULL;LawnNet::NetPlaySourceSound284(p->mApp,49,.5f,1.f);
}
void StrongSourceShoot41(Plant*p)
{
 auto*d=GetNativePlantData(p);const uint16_t kind=d->batchBagCount;int raw=0;float x=0,y=0;
 if(kind<4||kind>6||!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,"Shoot",x,y)||!EnsureNativeProjectileVisuals(p->mBoard,kind)||p->mBoard->mProjectiles.mSize>=p->mBoard->mProjectiles.mMaxSize)return;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)return;
 NativeProjectileData shot;shot.kind=kind;shot.specialType=1;shot.damage=PlantDamageSourceInt32(float(raw)*.4f);q->mMotionType=MOTION_STRAIGHT;
 if(!PrepareNativeProjectileSource41(shot,1013,10)||!MarkNativeSourceCapturedAttack41(shot,p)||!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return;}
 q->mPosX=x-20;if(!InitializeNativeChomperBlockMotion(p,q,y)){q->Die();return;}
 ++GetNativePlantData(p)->batchShotCount;LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(3+Sexy::Rand(2)),.5f,1.f);
}
bool UpdateStrongSource41(Plant*p)
{
 if(!StrongSource41(p))return false;if(!NativeSourcePlantDamage41WorldSupported(p->mBoard)||NativePlantDisabled363(p))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;const auto advance=AdvanceNativeAttributeClock41(p,.01f,[](const NativePlant41Key&){return true;});if(advance!=NativeAttributeStep41Result::Advanced)return true;
 if(!(p=ResolveNativeAttributePlant41(key)))return true;auto*d=GetNativePlantData(p);p->mLaunchCounter=int(std::ceil(EditNativeAttributeClock41(p)->remaining*100));
 if(!p->mStateCountdown){p->mStateCountdown=101;if(p->mPlantHealth>p->mPlantMaxHealth){p->mPlantHealth=(std::max)(p->mPlantMaxHealth,p->mPlantHealth-PlantDamageSourceInt32(float(p->mPlantMaxHealth)*.05f));NativeChomper268HealthChanged(p);}}
 if(d->batchMode&&!p->mShootingCounter){d->batchMode=0;d->shootSeconds=-1;}
 if(!d->batchMode)if(auto*z=StrongSourceTarget41(p)){p->mTargetZombieID=p->mBoard->ZombieGetID(z);d->batchMode=1;TryGetFusionStrongChomperBiteTicks(d->animationSpeed,p->mShootingCounter);d->shootSeconds=0;}
 return true;
}
