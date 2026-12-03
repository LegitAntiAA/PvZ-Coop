// Included inside the shared Shooter33 namespace after its real owner/bindings.
float Shooter33LandY41(Board*,float,int);
bool Shooter33Touches41(Projectile*,Zombie*);
bool SourceFriendlyCherry3Impact41(Projectile*,Zombie*);
Projectile* EmitNativeSourceFlatCherry3_41(Plant*p,int raw,float x,float y,float angle,float speed,uint8_t way,uint8_t rogue=0)
{
 const auto*pd=GetNativePlantData(p);const bool tower=pd&&pd->kind==352&&FusionUsesSource41Plant(352);
 if((tower?!Live(p):!Shooter33Bindings41(p))||raw<0||!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(angle)||!std::isfinite(speed)||
  (tower?(way!=0&&way!=6||rogue!=0&&rogue!=3):(way!=0&&way!=5&&way!=16||rogue!=0)))return nullptr;
 const auto*d=GetNativePlantData(p);if(!tower&&FindSourceShooter33Profile41(d->kind)->payload!=3)return nullptr;
 NativeProjectileData shot;shot.kind=3;shot.damage=raw;shot.sourceNormalSpeed41=speed;shot.specialType=way==16?15:0;
 if(!PrepareNativeProjectileSource41(shot,tower?-1:d->kind,way)||!MarkNativeSourceCapturedAttack41(shot,p))return nullptr;
 shot.sourceRogueStatus41=rogue;const auto motion=way==6?MOTION_BACKWARDS:way==0?MOTION_STRAIGHT:MOTION_STAR;if(!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,motion))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)return nullptr;
 if(way==16){angle=RandRangeFloat(-15,15)*float(pi/180.);
  if(!GetNativeSourceAttackDamage41(p,shot.damage)){q->Die();return nullptr;}
  speed=RandRangeFloat(12,14);shot.sourceNormalSpeed41=speed;}
 q->mMotionType=motion;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=0;q->mRotation=angle;q->mRotationSpeed=0;
 q->mVelX=float((way==6?-1.:way==0?1.:std::cos(angle))*speed*kFusionBasePixelsX*.01);
 q->mVelY=way==0||way==6?0.f:float(-std::sin(angle)*(way==16?.4:1)*speed*GetNativeFusionPixelsY(p->mBoard)*.01);
 q->mShadowY=way==0||way==6?Shooter33LandY41(p->mBoard,x,p->mRow)-.2f*float(GetNativeFusionPixelsY(p->mBoard)):y+.7f*float(GetNativeFusionPixelsY(p->mBoard));
 q->mX=int(q->mPosX);q->mY=int(q->mPosY);if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}
 GetNativeContext(p->mBoard)->sourceFlatShootingFloat41[p->mBoard->mProjectiles.DataArrayGetID(q)]=.3f;return q;
}
bool FlatSourceCherry3_41(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);const auto*c=p?GetNativeContext(p->mBoard):nullptr;
 return d&&c&&d->sourceRevision41&&d->kind==3&&!d->isZombieBullet&&!d->sourceShootByZombie41&&
  c->sourceFlatShootingFloat41.contains(p->mBoard->mProjectiles.DataArrayGetID(const_cast<Projectile*>(p)))&&
  (d->sourceMovingWay41==0||d->sourceMovingWay41==6||d->sourceMovingWay41==2||d->sourceMovingWay41==5||d->sourceMovingWay41==16)&&
  NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
}
bool FlatSourceCherry3Target41(const Projectile*p,Zombie*z)
{
 if(const auto*d=GetNativeProjectileData(p);d&&NativeSourceProjectilePhysicalMode41(*d))return NativeSourceCurrentMovementCanHit41(p,z);
 const auto*d=GetNativeProjectileData(p);const auto*zd=GetNativeSourceZombieData(z);int team=0;
 return z&&zd&&!z->mDead&&z->mBoard==p->mBoard&&GetNativeFusionZombieHealth(z)>0&&
  zd->collisionLayer41==MiasmaSourceLayer41::Zombie&&TryReadNativeZombieTeam41(z,team)&&team==1&&
  ShooterGroup41Land(GetNativeFusionZombieStatus(z))&&
  (d->sourceMovingWay41==5||d->sourceMovingWay41==16||z->mRow==p->mRow||zd->kind==44||zd->kind==46);
}
bool MoveFlatSourceCherry3_41(Projectile*p)
{
 if(!FlatSourceCherry3_41(p))return false;if(!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 const auto*d=GetNativeProjectileData(p);float age=0;bool expired=false;
 if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,age,expired))return true;
 const double py=GetNativeFusionPixelsY(p->mBoard),sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
 const double sy=2.3-(p->mPosY+20-(p->mBoard->GridToPixelY(0,0)+50))/py,pitch=p->mBoard->StageHasRoof()||GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
 if(expired||sx< -12||sx>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||sy<2.3-pitch/py*(GetNativeFusionRowCount(p->mBoard)-1)-.6||sy>6.5){Retire(p);return true;}
 if(!(p->mBoard->mMainCounter&1)){
  bool land=false;if(!StepNativeSourceFlatBulletRoof41(p,.02f,land))return true;if(land){SourceFriendlyCherry3Impact41(p,nullptr);return true;}
  const bool free=d->sourceMovingWay41==5||d->sourceMovingWay41==16;
  p->mVelX=float((free?std::cos(p->mRotation):d->sourceMovingWay41==6?-1.:1.)*d->sourceNormalSpeed41*kFusionBasePixelsX*.01);
  p->mVelY=free?float(-std::sin(p->mRotation)*(d->sourceMovingWay41==16?.4:1)*d->sourceNormalSpeed41*py*.01):0.f;
  if(d->sourceMovingWay41==2){float step=0;if(!TryGetFusionSource41ThreeStep(Shooter33LandY41(p->mBoard,p->mPosX+20,p->mRow)-float(py),p->mPosY+20,d->sourceNormalSpeed41,step))return true;p->mVelY=step;}
 }
 p->mShadowY=d->sourceMovingWay41==0||d->sourceMovingWay41==6?Shooter33LandY41(p->mBoard,p->mPosX+20,p->mRow)-.2f*float(py):p->mPosY+20+.7f*float(py);
 p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
bool CollideFlatSourceCherry3_41(Projectile*p)
{
 if(!FlatSourceCherry3_41(p))return false;if(!Host(p)||p->mDead)return true;SourcePuffShooter41Call key(p,nullptr);
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.b,order))return true;
 for(auto uid:order){if(!(p=key.P()))return true;auto*z=key.b->mZombies.DataArrayTryToGet(uid);
  if(FlatSourceCherry3Target41(p,z)&&Shooter33Touches41(p,z)){SourceFriendlyCherry3Impact41(p,z);return true;}}
 return true;
}
bool CherryUltimate901Wave41(const Shooter33Owner41&owner,SourceDelayedAction41 action)
{
 auto*p=owner.P();if(!p)return true;
 for(unsigned i=0;i<5;++i){
  if(!(p=owner.P()))return true;
  // Source consumes x/y jitter, creates the Bullet, then draws rotation;
  // current Attack/row are read again for each real factory call.
  const float dx=RandRangeFloat(-.1f,.1f),dy=RandRangeFloat(-.1f,.1f);
  int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;
  if(!EmitNativeSourceFlatCherry3_41(p,raw,action.capturedX+dx*float(kFusionBasePixelsX),action.capturedY-dy*float(GetNativeFusionPixelsY(owner.key.board)),0,6,16))return false;
 }
 if(action.index>=4||!owner.P())return true;
 ++action.index;action.initialNativeTick=owner.key.board->mMainCounter;
 // WaitForFixedUpdate resumes at the next actual shared .02 fixed phase.
 action.remaining=owner.key.board->mMainCounter&1?.01f:.02f;
 if(!SourceDelayedAction41Valid(action))return false;GetNativeContext(owner.key.board)->sourceDelayedActions41.push_back(action);return true;
}
Projectile* CherryUltimate901ParentShot41(Plant*p,float sourceYOffset=0,uint8_t way=0)
{
 Shooter33Owner41 owner(p);float x=0,y=0;int raw=0;
 if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y)||!GetNativeSourceAttackDamage41(p,raw))return nullptr;
 auto*q=EmitNativeSourceFlatCherry3_41(p,raw,x,y-sourceYOffset*float(GetNativeFusionPixelsY(p->mBoard)),0,6,way);
 if(q&&owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return q;
}
Projectile* CherryUltimate901Shoot1_41(Plant*p)
{
 if(!p||GetNativePlantData(p)->kind!=901||!Shooter33Bindings41(p))return nullptr;Shooter33Owner41 owner(p);const auto*d=GetNativePlantData(p);
 if(d->sourceStarUp41&&!d->sourceAttack41.parent.fastShoot){
  SourceDelayedAction41 action;action.kind=SourceDelayedAction41Kind::CherryGatling901Burst;action.epoch=owner.key.epoch;action.lifetimeSerial=owner.key.lifetimeSerial;
  action.ownerFullUid=owner.key.fullUid;action.ownerToken=owner.key.instanceToken;action.ownerNetId=owner.net;action.capturedReport=901;
  if(GetNativeSourcePlantNodePoint(p,"Shoot",action.capturedX,action.capturedY))(void)CherryUltimate901Wave41(owner,action);
  if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return nullptr;
 }
 auto*first=CherryUltimate901ParentShot41(p);if(!first)return nullptr;
 const auto uid=owner.key.board->mProjectiles.DataArrayGetID(first);const auto net=first->mNetId;
 const int count=GetNativePlantData(p)->sourceAttributeCount41;
 if(count>0){
  if(count!=1){first->mPosY+=.25f*float(GetNativeFusionPixelsY(owner.key.board));first->mY=int(first->mPosY);}
  for(int64_t i=1;i<=count;++i){if(!(p=owner.P()))break;
   const float offset=i&1?float((i+1)/2)*.5f:float(i/2)*-.5f;
   if(!CherryUltimate901ParentShot41(p,offset-(count==1?0.f:.25f),5))break;
  }
 }
 if(!owner.World())return nullptr;first=owner.key.board->mProjectiles.DataArrayTryToGet(uid);
 return first&&!first->mDead&&first->mNetId==net?first:nullptr;
}
void ResumeCherryUltimate901_41(Board*b,const SourceDelayedAction41&action)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!SourceDelayedAction41Valid(action)||
  action.kind!=SourceDelayedAction41Kind::CherryGatling901Burst||GetNativeContextLifetimeSerial41(b)!=action.lifetimeSerial||
  !GetNativeContext(b)||GetNativeContext(b)->epoch!=action.epoch)return;
 NativePlant41Key key{b->mApp,b,action.ownerFullUid,action.ownerToken,action.epoch,action.lifetimeSerial,901};auto*p=ResolveNativeAttributePlant41(key);
 if(!p||p->mNetId!=action.ownerNetId||!Shooter33Bindings41(p))return;Shooter33Owner41 owner(p);(void)CherryUltimate901Wave41(owner,action);
}
