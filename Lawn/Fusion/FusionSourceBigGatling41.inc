namespace {
bool SourceBigGatling41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1161&&FusionUsesSource41Plant(1161);}
bool SourceBigGatling41Projectile(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->sourceFromType41==1161&&d->kind==0&&d->sourceMovingWay41==0;}
bool SourceBigGatling41Target(const Projectile*p,Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return d&&z->mBoard==p->mBoard&&!z->mDead&&!z->mMindControlled&&z->mRow==p->mRow&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z));}
bool SourceBigGatling41Impact(Projectile*p,Zombie*z)
{
 if(!SourceBigGatling41Projectile(p))return false;if(!Host(p)||p->mDead)return true;
 if(z&&!SourceBigGatling41Target(p,z))return true;SourcePuffShooter41Call call(p,z);
 if(z){if(GetNativeProjectileData(p)->fireState){(void)ApplyNativeSourceFireZombieDamage41(p,z,true);}else{if(!CanApplyNativeSourceProjectileDamage41(p,z,0,call.raw,1161,false))return true;(void)ApplyNativeSourceProjectileDamage41(p,z,0,call.raw,1161,false);}}
 if(!call.Same())return true;
 call.app->AddTodParticle(call.x,call.y,call.order,PARTICLE_PEA_SPLAT);LawnNet::NetBroadcastParticle(call.app,call.x,call.y,call.order,PARTICLE_PEA_SPLAT);
 if((z=call.Z(true))){FusionSource41ArmorFacts armor;FusionSource41ImpactSoundPlan sound;
  if(QueryNativeSource41ArmorFacts(z,armor)&&TryPlanGarlic177ImpactSound41(GetNativeFusionZombieKind(z),armor,sound))for(uint8_t i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(call.app,uint16_t(sound.first[i]+RandRangeInt(0,sound.count[i]-1)),.5f,1.f);
 }else LawnNet::NetPlaySourceSound284(call.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if(auto*q=call.P())Retire(q);return true;
}
void SourceBigGatling41Shot(Plant*p)
{
 auto*d=GetNativePlantData(p);float x=0,y=0,speed=6,rate=0;int raw=0;
 if(!GetNativeSourcePlantNodePoint(p,"head/Shoot",x,y)||!GetNativeSourceAttackDamage41(p,raw)||!TryGetFusionGatlingMilestone(d->batchShotCount,speed,rate,true)||!EnsureNativeProjectileVisuals(p->mBoard,0))return;
 // Actual5BCE30 writes normalSpeed6/9/12 and three rootY offsets -.4,-.1,+.2.
 for(int i=0;i<3;++i){const float py=GetNativeFusionPixelsY(p->mBoard),at=y-(-.4f+.3f*i)*py;
  auto*q=p->mBoard->AddProjectile(int(x-20),int(at-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)continue;
  q->mMotionType=MOTION_STAR;q->mPosX=x-20;q->mPosY=at-20;q->mPosZ=0;q->mShadowY=at;
  q->mVelX=speed*float(kFusionBasePixelsX)*.01f;q->mVelY=q->mVelZ=q->mAccZ=0;q->mRotation=q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
  NativeProjectileData shot;shot.kind=0;shot.damage=raw;shot.sourceNormalSpeed41=speed;shot.specialType=speed==12?18:speed==9?17:16;
  if(!PrepareNativeProjectileSource41(shot,1161,0)||!MarkNativeSourceCapturedAttack41(shot,p)||!AttachNativeTravelProjectile369(p,q,shot))q->Die();
 }
 LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1.f);
}
}
