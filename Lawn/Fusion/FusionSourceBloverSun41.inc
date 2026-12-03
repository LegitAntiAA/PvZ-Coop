namespace {
bool SourceBloverSun41Projectile(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==8&&d->sourceFromType41==1348&&d->sourceMovingWay41==5&&d->sourceBulletStatus41==3;}
bool SourceBloverSun41Target(const Projectile*p,Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return d&&z->mBoard==p->mBoard&&!z->mDead&&!d->beforeDying&&d->health>0&&!z->mMindControlled&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z));}
bool SourceBloverSun41Touches(Projectile*p,Zombie*z)
{
 std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool active=false;
 if(!QueryNativeMiasmaRootCollider41(z,points,count,active)||!active)return false;
 const double c=std::cos(p->mRotation),s=std::sin(p->mRotation),x=p->mPosX+20,y=p->mPosY+p->mPosZ+20,py=GetNativeFusionPixelsY(p->mBoard);
 for(uint8_t i=0;i<count;++i){const double dx=(points[i].x-x)/kFusionBasePixelsX,dy=-(points[i].y-y)/py;points[i]={float(c*dx+s*dy),float(-s*dx+c*dy)};}
 // Actual root .8 square at .5 scale; rotate the real target into bullet space.
 return GeneratedKernel41Touches(GeneratedKernel41Rect{-.2,-.2,.2,.2},std::span<const MiasmaPoint41>(points.data(),count));
}
bool SourceBloverSun41Impact(Projectile*p,Zombie*z)
{
 if(!SourceBloverSun41Projectile(p))return false;if(!Host(p)||p->mDead)return true;
 if(z&&!SourceBloverSun41Target(p,z))return true;SourcePuffShooter41Call call(p,z);
 if(z&&!CanApplyNativeSourceProjectileDamage41(p,z,0,call.raw,1348,false))return true;
 int value=0;if(!TryGetFusionSourceSunValue(13,value)||!NativeSourceSunCoinCanFit41(call.b,1))return true;
 // Bullet_smallSun42AED0/42AD10: status3 creates item13 before damage/land death.
 auto*coin=call.b->AddCoin(int(call.x),int(call.y),COIN_SMALLSUN,COIN_MOTION_FROM_PLANT,SEED_NONE,value);
 if(!NativeSourceSetCoinSunNull41(call.b)&&(!coin||!AttachNativeCoinValue(call.b,coin,value)))return true;
 p=call.P();z=call.Z();if(!p)return true;
 if(z)(void)ApplyNativeSourceProjectileDamage41(p,z,0,call.raw,1348,false);
 if(!call.Same())return true;
 call.app->AddTodParticle(call.x,call.y,call.order,PARTICLE_PEA_SPLAT);
 if((z=call.Z(true))){FusionSource41ArmorFacts armor;FusionSource41ImpactSoundPlan sound;
  if(QueryNativeSource41ArmorFacts(z,armor)&&TryPlanGarlic177ImpactSound41(GetNativeFusionZombieKind(z),armor,sound))
   for(uint8_t i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(call.app,uint16_t(sound.first[i]+RandRangeInt(0,sound.count[i]-1)),.5f,1.f);
 }else LawnNet::NetPlaySourceSound284(call.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if(auto*q=call.P())Retire(q);return true;
}
bool SourceBloverSun41Collision(Projectile*p)
{
 if(!SourceBloverSun41Projectile(p))return false;if(!Host(p)||p->mDead)return true;
 if(NativeShooterBatchProjectileExpired(p)){Retire(p);return true;}
 Zombie*z=nullptr;while(p->mBoard->IterateZombies(z))if(SourceBloverSun41Target(p,z)&&SourceBloverSun41Touches(p,z)){(void)SourceBloverSun41Impact(p,z);break;}return true;
}
}
bool EmitNativeSourceBloverSun41(Plant*p,int shot)
{
 const auto*d=GetNativePlantData(p);float x=0,y=0;int raw=0;
 if(!d||d->kind!=1348||!FusionUsesSource41Plant(1348)||!Live(p)||shot<1||shot>72||
    !GetNativeSourcePlantNodePoint(p,"Blover_head",x,y)||!GetNativeSourceAttackDamage41(p,raw)||!EnsureNativeProjectileVisuals(p->mBoard,8))return false;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)return false;
 const float angle=float(-shot*10*3.14159265358979323846/180.);
 q->mMotionType=MOTION_STAR;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mShadowY=y;
 q->mVelX=float(6*std::cos(angle)*kFusionBasePixelsX*.01);q->mVelY=float(-6*std::sin(angle)*GetNativeFusionPixelsY(p->mBoard)*.01);
 q->mVelZ=q->mAccZ=0;q->mRotation=angle;q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 NativeProjectileData data;data.kind=8;data.damage=raw;
 if(!PrepareNativeProjectileSource41(data,1348,5)){q->Die();return false;}data.sourceBulletStatus41=3;
 if(!MarkNativeSourceCapturedAttack41(data,p)||!AttachNativeTravelProjectile369(p,q,data)){q->Die();return false;}return true;
}
