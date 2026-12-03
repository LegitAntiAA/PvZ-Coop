// Bullet_watercan: genuine MoveWay_throw8, distinct from generic lobber payloads.
bool Watercan16441(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==164&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
int TowerWaterColumn41(Board*b,float x)
{const float sx=(x-float(b->GetCellCenterX(0,0)))/float(kFusionBasePixelsX)-4.8f;return PlantDamageSourceInt32((sx+5.599999904632568f)/1.350000023841858f);}
bool TowerWater365Check41(Plant*p,Zombie*z)
{
 if(!z||!GetNativeSourceZombieData(z))return false;float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
 return std::abs(TowerWaterColumn41(p->mBoard,x)-p->mPlantCol)<=2&&std::abs(z->mRow-p->mRow)<=2;
}
bool Watercan164SetSpeed41(Projectile*p,float targetX,float targetY,float vx,float vy,float seconds)
{
 FusionLobberLaunch launch;if(!TryMakeFusionLobberVelocityLaunch({p->mPosX+20,p->mPosY+20},{targetX,targetY},{vx,vy},seconds,nullptr,launch,GetNativeFusionPixelsY(p->mBoard)))return false;
 p->mVelX=float(launch.velocityX);p->mVelY=float(launch.velocityY);p->mAccZ=float(launch.accelerationY);p->mVelZ=p->mPosZ=0;
 // SetSpeed writes276/280/288 only. Bullet164 has no ThrowTo/angle writer.
 return true;
}
bool Watercan164Target41(const Projectile*p,Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);int team=0;if(!z||!d||z->mDead||z->mBoard!=p->mBoard||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||
  !TryReadNativeZombieTeam41(z,team)||team!=1||GetNativeFusionZombieHealth(z)<=0)return false;
 // Actual manager filters {SameRowOnly0,GroundFilter3,UnderWater5}:
 // Ground/UnderWater form OR, and the row filter admits ZombieBoss subclasses.
 return (z->mRow==p->mRow||d->kind==44||d->kind==46)&&(ShooterGroup41Land(GetNativeFusionZombieStatus(z))||GetNativeFusionZombieStatus(z)==7);
}
bool Watercan164SearchCan41(Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);const int col=TowerWaterColumn41(p->mBoard,p->mPosX+20),row=p->mRow;Plant*selected=nullptr;int least=0;
 // Actual GetRangePlants: ascending column, then row, insertion order inside
 // each cell. Stable OrderBy(attributeCount292) preserves that order for ties.
 for(int c=(std::max)(0,col-2);c<=(std::min)(p->mBoard->GetColumnCount()-1,col+2);++c)
 for(int r=(std::max)(0,row-2);r<=(std::min)(GetNativeFusionRowCount(p->mBoard)-1,row+2);++r){
  std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,c,r,cell))return false;
  for(const auto&key:cell){auto*q=ResolveNativeAttributePlant41(key);const auto*pd=GetNativePlantData(q);
   if(!q||!pd||key.kind!=365||(q->mNetId==d->sourceParentId41&&pd->instanceToken==d->sourceParentToken41))continue;
   if(!selected||pd->sourceAttributeCount41<least){selected=q;least=pd->sourceAttributeCount41;}}
 }
 if(!selected)return false;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(selected,"ball",x,y)||!Watercan164SetSpeed41(p,x,y,0,0,1.f))return false;
 auto*edit=GetNativeProjectileData(p);edit->sourceTargetId41=selected->mNetId;edit->sourceTargetToken41=GetNativePlantData(selected)->instanceToken;p->mRow=selected->mRow;return true;
}
bool Watercan164Hit41(Projectile*p,Zombie*z)
{
 if(NativeSourceCabbageFume1369HitBlocked41(p,z))return true;
 NativeSourceThrowHit1369Scope41 cabbageFumeScope41(p,z);

 if(!Watercan16441(p))return false;if(!Host(p)||p->mDead)return true;SourcePuffShooter41Call call(p,z);
 FusionSource41ImpactSoundPlan sounds;
 if(z){if(!Watercan164Target41(p,z)||!CanApplyNativeSourceProjectileDamage41(p,z,4,call.raw,call.report,false)||!SourcePlainPeaSound41(z,8,sounds))return true;}
 else {sounds.groups=1;sounds.first[0]=0;sounds.count[0]=3;}
 // Actual Particle116 precedes virtual Bullet.PlaySound and type4 damage;
 // particle presentation remains deferred, never replaced by another asset.
 for(uint8_t i=0;i<sounds.groups;++i)LawnNet::NetPlaySourceSound284(call.app,uint16_t(sounds.first[i]+RandRangeInt(0,sounds.count[i]-1)),.5f,1.f);
 if(z)(void)ApplyNativeSourceProjectileDamage41(p,z,4,call.raw,call.report,false);
 if(!call.Same()||!(p=call.P()))return true;
 if(!z||!Watercan164SearchCan41(p))Retire(p);return true;
}
bool MoveWatercan16441(Projectile*p)
{
 if(!Watercan16441(p))return false;if(!Host(p)||p->mDead)return true;
 float age=0;bool expired=false;if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(8,age,expired))return true;
 const float py=float(GetNativeFusionPixelsY(p->mBoard)),sx=(p->mPosX+20-float(p->mBoard->GetCellCenterX(0,0)))/float(kFusionBasePixelsX)-4.8f;
 if(expired||sx< -12||sx>1.35f*(p->mBoard->GetColumnCount()-1)-4.8f+3.85f){Retire(p);return true;}
 if(p->mBoard->mMainCounter&1)return true;
 // MoveWay_throw.PositionUpdate tests the old position before acceleration.
 const float floor=Shooter33LandY41(p->mBoard,p->mPosX+20,p->mRow);
 if(p->mPosY+20>floor-.5f*py&&p->mVelY>0){Watercan164Hit41(p,nullptr);return true;}
 p->mVelY+=p->mAccZ*2;p->mPosX+=p->mVelX*2;p->mPosY+=p->mVelY*2;p->mShadowY=floor;
 p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
bool CollideWatercan16441(Projectile*p)
{
 if(!Watercan16441(p))return false;if(!Host(p)||p->mDead||(p->mBoard->mMainCounter&1))return true;Shooter33ProjectileKey41 key(p);
 std::array<MiasmaPoint41,4> box;if(!Shooter33Box41(p,box))return true;
 // Tower_waterCan.OnTriggerEnter consumes only its real Bullet.targetPlant120.
 const auto*d=GetNativeProjectileData(p);
 if(d->sourceTargetId41){auto*target=key.board->mPlants.DataArrayTryToGet(d->sourceTargetToken41);const auto*pd=GetNativePlantData(target);
  if(target&&pd&&!target->mDead&&target->mNetId==d->sourceTargetId41&&pd->kind==365&&pd->instanceToken==d->sourceTargetToken41){
   std::vector<FusionAnimationBoxCollider303> boxes;if(GetNativeSourcePlantRootBoxes41(target,boxes))for(const auto&plant:boxes)if(plant.enabled&&plant.nodeActive){
    std::array<MiasmaPoint41,4> body;for(unsigned i=0;i<4;++i)body[i]={plant.corners[i][0],plant.corners[i][1]};
    if(!SourceMine41PolygonsTouch(box,body))continue;NativePlant41Key owner;if(!TryBindNativePlant41(target,owner))return true;Retire(p);
    if((target=Tower41Allocated(owner))){auto*edit=GetNativePlantData(target);edit->sourceAttack41.timeline.shootQueued=true;
     edit->sourceAttributeCount41=SourcePlantDamage41Subtract(edit->sourceAttributeCount41,-1);
     (void)ResetSourceTower41Timer(edit->sourceTower41,FusionFindPlant(365)->attackIntervalSeconds,RandRangeFloat(.95f,1.05f));}return true;
   }
  }
 }
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return true;std::unordered_set<uint32_t> contacts;const auto*c=GetNativeContext(key.board);
 if(!c||!c->zombieVisuals)return true;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead||!GetNativeSourceZombieData(z))continue;
  std::array<MiasmaPoint41,8> npc;uint8_t count=0;bool active=false;
  if(c->zombieVisuals->MiasmaRootCollider41(z,npc,count,active,true)&&active&&count>=3&&SourceMine41PolygonsTouch(box,{npc.data(),count}))contacts.insert(uid);}
 auto*context=GetNativeContext(key.board);const auto previous=context->rollingHits[key.uid];context->rollingHits[key.uid]=contacts;
 for(auto uid:order)if(contacts.contains(uid)&&!previous.contains(uid)){
  if(!(p=key.P()))return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);if(Watercan164Target41(p,z))Watercan164Hit41(p,z);}
 return true;
}
bool TowerWater365AnimShoot41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"ball",x,y))return false;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;Zombie*target=nullptr;double least=(std::numeric_limits<double>::max)();
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);if(!TowerWater365Check41(p,z))continue;float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))continue;
  const double dx=(zx-x)/kFusionBasePixelsX,dy=(zy-y)/GetNativeFusionPixelsY(key.board),ds=dx*dx+dy*dy;if(ds<least){least=ds;target=z;}}
 if(target){float tx=0,ty=0,vx=0,vy=0;int raw=0;if(!QueryNativeSourceZombieColliderPosition41(target,tx,ty)||!QueryNativeSourceZombieKinematics41(target,vx,vy)||!Tower41Damage(p,raw)||!EnsureNativeProjectileVisuals(key.board,164))return false;
  NativeProjectileData shot;shot.kind=164;shot.damage=raw;if(!PrepareNativeProjectileSource41(shot,-1,8)||!MarkNativeSourceCapturedAttack41(shot,p))return false;
  if(GetNativePlantData(p)->sourceTower41.upgradeType!=3){shot.sourceParentId41=p->mNetId;shot.sourceParentToken41=key.instanceToken;}
  if(!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,MOTION_LOBBED))return false;
  auto*q=key.board->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,target->mRow,PROJECTILE_PEA);if(!q)return false;
  q->mMotionType=MOTION_LOBBED;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=0;q->mRotation=q->mRotationSpeed=0;q->mShadowY=Shooter33LandY41(key.board,x,q->mRow);
  if(!Watercan164SetSpeed41(q,tx,ty,vx,vy,1.5f)||!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return false;}
  LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 }
 if((p=Tower41Allocated(key))){auto*d=GetNativePlantData(p);if(d->sourceAttributeCount41>0){--d->sourceAttributeCount41;d->sourceAttack41.timeline.shootQueued=true;}}return true;
}
