namespace {
bool SourceGatlingRage41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&(d->kind==1165||d->kind==1168||d->kind==1292||d->kind==1331)&&FusionUsesSource41Plant(d->kind);}
uint16_t SourceGatlingRage41Payload(const Plant*p)
{
 const auto*d=GetNativePlantData(p);
 if(d->kind==1292)return 153; // SuperHypnoGatling.GetBulletType5DE020.
 if(d->kind==1331)return p->mStateCountdown>0?179:178; // float shootTime280>0.
 return d->kind==1168?0:NativeRemaining269SnowGatlingPayload(p);
}
Projectile* SourceGatlingRage41Emit(Plant*p,uint16_t payload,int raw,float x,float y,float speed,float angle,uint8_t way,int row=-1)
{
 if(!Live(p)||!EnsureNativeProjectileVisuals(p->mBoard,payload))return nullptr;
 const auto*d=GetNativePlantData(p);if(row<0)row=p->mRow;if(row>=GetNativeFusionRowCount(p->mBoard))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,row,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=way==16?MOTION_STAR:way==2?MOTION_THREEPEATER:MOTION_STRAIGHT;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mShadowY=y;
 const double radians=double(angle)*3.14159265358979323846/180.;
 q->mVelX=float(speed*(way==16?std::cos(radians):1.)*kFusionBasePixelsX*.01);q->mVelY=way==16?float(-speed*std::sin(radians)*.4*GetNativeFusionPixelsY(p->mBoard)*.01):0.f;
 if(way==16||way==2)q->mShadowY=y+.7f*float(GetNativeFusionPixelsY(p->mBoard));
 q->mVelZ=q->mAccZ=0;q->mRotation=float(radians);q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 NativeProjectileData shot;shot.kind=payload;shot.damage=raw;shot.sourceNormalSpeed41=speed;shot.specialType=way==16?15:0;if(payload==2)shot.sourcePierceMaxHits41=(std::numeric_limits<int>::max)();
 if(!PrepareNativeProjectileSource41(shot,d->kind,way)||!MarkNativeSourceCapturedAttack41(shot,p)||!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}
 if(payload==2&&way==16)GetNativeContext(p->mBoard)->sourceFlatShootingFloat41[p->mBoard->mProjectiles.DataArrayGetID(q)]=.3f;return q;
}
bool SourceGatlingRage41Volley(Plant*p)
{
 NativePlant41Key key;float x=0,y=0;int raw=0;
 if(!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"GatlingPea_head/Shoot",x,y)||!GetNativeSourceAttackDamage41(p,raw))return false;
 const uint16_t payload=SourceGatlingRage41Payload(p);
 for(int i=0;i<3;++i){
  const float angle=RandRangeFloat(-15,15),speed=RandRangeFloat(12,14),dx=RandRangeFloat(-.1f,.1f),dy=RandRangeFloat(-.1f,.1f);
  if(!(p=ResolveNativeAttributePlant41(key)))return true;
  (void)SourceGatlingRage41Emit(p,payload,raw,x+dx*float(kFusionBasePixelsX),y-dy*float(GetNativeFusionPixelsY(key.board)),speed,angle,16);
 }
 if(!(p=ResolveNativeAttributePlant41(key)))return true;
 LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1.f);p->mDoSpecialCountdown=2;return true;
}
bool SourceGatlingRage41Start(Plant*p,float seconds)
{
 if(!SourceGatlingRage41(p)||!Live(p)||!std::isfinite(seconds)||seconds<=0||seconds>5)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*d=GetNativePlantData(p);
 p->mStateCountdown=int(std::ceil(double(seconds)*100));d->batchRageTicks=uint16_t(p->mStateCountdown);d->batchMode=1;d->batchShotCount=0;
 p->mShootingCounter=0;d->shootSeconds=-1;(void)SourceGatlingRage41Volley(p);if(!(p=ResolveNativeAttributePlant41(key)))return true;
 d=GetNativePlantData(p);
 // Source SuperShoot's virtual Recover(maxHealth), skipped for keepShooting.
 if(!d->batchBagCount&&NativeSourcePlantRecoveryAllowed41(p)){p->mPlantHealth=p->mPlantMaxHealth;NativePlantHealthChanged(p);}
 return true;
}
bool SourceGatlingRage41Shot(Plant*p,Projectile** returned=nullptr)
{
 if(returned)*returned=nullptr;
 if(!SourceGatlingRage41(p))return false;auto*d=GetNativePlantData(p);
 //627CA0 consumes the actual integer draw even for keepShooting.
 const int draw=RandRangeInt(0,99);if(draw<2||d->batchBagCount){(void)SourceGatlingRage41Start(p,5);return true;}
 float x=0,y=0;int raw=0;if(!GetNativeSourcePlantNodePoint(p,"GatlingPea_head/Shoot",x,y)||!GetNativeSourceAttackDamage41(p,raw))return true;
 const uint16_t payload=SourceGatlingRage41Payload(p);
 if(d->batchShotCount<uint32_t((std::numeric_limits<int>::max)()))++d->batchShotCount;
 auto* bullet=SourceGatlingRage41Emit(p,payload,raw,x+.1f*float(kFusionBasePixelsX),y,6,0,0);
 if(returned)*returned=bullet;
 LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1.f);return true;
}
}
