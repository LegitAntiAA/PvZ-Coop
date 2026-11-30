namespace {
bool SourceCherryFumeTargets41(Plant*p,Projectile*q)
{
 const auto*d=GetNativeProjectileData(q);if(!q||q->mDead||q->mBoard!=p->mBoard||!d||!d->sourceRevision41||(d->kind!=1&&d->kind!=105)||d->sourceMovingWay41||d->sourceBulletStatus41||d->effectVariant>1||q->mRow!=p->mRow)return false;
 NativePlant41Key key;NativePlant41Facts facts;if(!TryBindNativePlant41(p,key)||!TryReadNativePlant41(key,facts)||int(d->isZombieBullet)!=facts.team)return false;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 const auto r=q->GetProjectileRect();const double right=x+7*kFusionBasePixelsX,half=GetNativeFusionPixelsY(p->mBoard);
 return r.mX<=right&&r.mX+r.mWidth>=x&&r.mY<=y+half&&r.mY+r.mHeight>=y-half;
}
void TurnCherryFumeShots41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;std::vector<uint32_t> shots;Projectile*q=nullptr;
 while(p->mBoard->IterateProjectiles(q))if(SourceCherryFumeTargets41(p,q)){shots.push_back(p->mBoard->mProjectiles.DataArrayGetID(q));if(shots.size()==4)break;}
 for(auto uid:shots){if(!(p=ResolveNativeAttributePlant41(key)))return;q=key.board->mProjectiles.DataArrayTryToGet(uid);const auto*d=GetNativeProjectileData(q);
  if(q&&!q->mDead&&d)ConvertNativeSourceCherry41(p,q,d->kind==1?d->damage:0,true);
 }
}
}
bool TryLaunchNativeCherryFume41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1428||!FusionUsesSource41Plant(1428))return false;
 if(!HostPlant(p)||p->mDead||p->mIsAsleep)return true;
 if(!FindNativeBaseShooterTarget(p,p->mRow)){Projectile*q=nullptr;bool found=false;while(p->mBoard->IterateProjectiles(q))if(SourceCherryFumeTargets41(p,q)){found=true;break;}if(!found)return true;}
 BeginNativeBaseShot(p);return true;
}
Projectile* ConvertNativeSourceCherry41(Plant*p,Projectile*old,int extraDamage,bool sound)
{
 const auto*pd=GetNativePlantData(p);const auto*before=GetNativeProjectileData(old);
 if(!pd||pd->kind!=1428||!FusionUsesSource41Plant(1428)||!HostPlant(p)||!old||!before||!SourceCherryFumeTargets41(p,old)||extraDamage<0||int64_t(before->damage)+extraDamage>(std::numeric_limits<int>::max)())return nullptr;
 auto*b=p->mBoard;if(b->mProjectiles.mSize>=b->mProjectiles.mMaxSize||!EnsureNativeProjectileVisuals(b,3))return nullptr;
 float age=0;if(!SampleNativeProjectileSourceExist41(old,age))return nullptr;NativeProjectileData data;data.kind=3;data.damage=before->damage+extraDamage;
 data.isZombieBullet=before->isZombieBullet;data.sourceShootByZombie41=before->sourceShootByZombie41;data.lastTorchId=p->mNetId;data.lastTorchToken=pd->instanceToken;data.effectVariant=before->effectVariant;
 if(!PrepareNativeProjectileSource41(data,before->sourceFromType41,0,0,age))return nullptr;data.sourceCapturedAttack41=before->sourceCapturedAttack41;
 if(!NativeProjectileMetadataValid(data,PROJECTILE_PEA,MOTION_STRAIGHT))return nullptr;
 const float x=old->mPosX+20,y=old->mPosY+old->mPosZ+20;auto*q=b->AddProjectile(int(x-20),int(y-20),old->mRenderOrder,old->mRow,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=MOTION_STRAIGHT;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mShadowY=old->mShadowY;
 q->mVelX=old->mVelX;q->mVelY=old->mVelY;q->mVelZ=old->mVelZ;q->mAccZ=old->mAccZ;q->mRotation=old->mRotation;q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeProjectile(b,q,data)){q->Die();return nullptr;}
 if(sound)LawnNet::NetPlaySourceSound284(p->mApp,61,.5f,1);old->Die();return q;
}
