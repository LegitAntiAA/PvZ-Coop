namespace {
bool SourceFloatingSpore41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==263&&((d->sourceFromType41==1492||NativeCabbageFume1369Copy41(*d))&&d->sourceMovingWay41==8||NativeSourceProjectilePhysicalMode41(*d));}
bool SourceFloatingSpore41Target(const Projectile*p,Zombie*z)
{
 if(const auto*physical=GetNativeProjectileData(p);physical&&NativeSourceProjectilePhysicalMode41(*physical))return NativeSourceCurrentMovementCanHit41(p,z);const auto*d=GetNativeSourceZombieData(z);return d&&z->mBoard==p->mBoard&&!z->mDead&&!z->mMindControlled&&z->mRow==p->mRow&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&FusionSource41ThrowerStatusAllowed(GetNativeFusionZombieStatus(z));}
bool SourceFloatingSpore41Impact(Projectile*p,Zombie*z)
{
 if(NativeSourceCabbageFume1369HitBlocked41(p,z))return true;
 NativeSourceThrowHit1369Scope41 cabbageFumeScope41(p,z);

 if(!SourceFloatingSpore41(p))return false;if(!Host(p)||p->mDead)return true;
 if(z&&!SourceFloatingSpore41Target(p,z))return true;SourcePuffShooter41Call call(p,z);
 if(z&&!CanApplyNativeSourceProjectileDamage41(p,z,0,call.raw,call.report,false))return true;
 if(z)(void)ApplyNativeSourceProjectileDamage41(p,z,0,call.raw,call.report,false);if(!call.Same())return true;
 // Bullet263 uses actual Bullet_puff script (source prefab GUID347da017...); Type0, PS17, sound, Die.
 (void)SpawnNativeSourceEffect269(call.b,17,call.x,call.y,call.order,true); // Exact source PuffSplat17, using its finite existing wire mapping.
 if((z=call.Z(true))){FusionSource41ArmorFacts armor;FusionSource41ImpactSoundPlan sound;
  if(QueryNativeSource41ArmorFacts(z,armor)&&TryPlanGarlic177ImpactSound41(GetNativeFusionZombieKind(z),armor,sound))for(uint8_t i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(call.app,uint16_t(sound.first[i]+RandRangeInt(0,sound.count[i]-1)),.5f,1.f);
 }else LawnNet::NetPlaySourceSound284(call.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if(auto*q=call.P())Retire(q);return true;
}
bool MoveSourceFloatingSpore41(Projectile*p)
{
 if(!SourceFloatingSpore41(p))return false;if(!Host(p)||p->mDead)return true;
 if(NativeShooterBatchProjectileExpired(p)){Retire(p);return true;}
 if(p->mBoard->mMainCounter&1)return true;
 const float x=p->mPosX+20,py=float(GetNativeFusionPixelsY(p->mBoard));
 const float land=p->mBoard->StageHasRoof()?GetNativeFusionRoofRowY350(p->mBoard,x,p->mRow)+50.f:float(p->mBoard->GridToPixelY(0,p->mRow)+50);
 p->mShadowY=land;
 // Actual MoveWay_throw.PositionUpdate: root below land+.5 while velocity.y<0.
 if(p->mVelY>0&&p->mPosY+20>land-.5f*py){NativeSourceThrowLandEvent17Scope41 landed(p);(void)SourceFloatingSpore41Impact(p,nullptr);return true;}
 // PositionUpdate runs before the source50Hz physics step. The stored velocity
 // is pixels/native100Hz tick, including a real SetSpeed1369 horizontal return.
 p->mVelY+=2.f*p->mAccZ;p->mPosX+=2.f*p->mVelX;p->mPosY+=2.f*p->mVelY;
 p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 return true;
}
bool SourceFloatingSpore41Collision(Projectile*p)
{
 if(!SourceFloatingSpore41(p))return false;if(!Host(p)||p->mDead)return true;
 Zombie*z=nullptr;while(p->mBoard->IterateZombies(z))if(SourceFloatingSpore41Target(p,z)){
  std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool active=false,touch=false;
  if(!QueryNativeMiasmaRootCollider41(z,points,count,active)||!active)continue;
  const double px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(p->mBoard),x=p->mPosX+20,y=p->mPosY+20;
  for(uint8_t i=0;i<count;++i)points[i]={float((points[i].x-x)/px),float((points[i].y-y)/py)};
  if(TryMiasmaCirclePolygon41(0,0,.1,{points.data(),count},touch)&&touch){(void)SourceFloatingSpore41Impact(p,z);break;}
 }
 return true;
}
}
Projectile* EmitNativeSourceFloatingSpore41(Plant*p,float x,float y,int raw)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1492||!FusionUsesSource41Plant(1492)||!Live(p)||raw<0||!EnsureNativeProjectileVisuals(p->mBoard,263)||!EnsureNativeSourceEffect269(p->mBoard,17))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)return nullptr;
 const float py=float(GetNativeFusionPixelsY(p->mBoard));q->mMotionType=MOTION_LOBBED;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;
 q->mVelX=0;q->mVelY=1.2f*py*.01f;q->mAccZ=8.5f*py*.0001f;q->mVelZ=0;q->mRotation=q->mRotationSpeed=0;q->mShadowY=y;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 NativeProjectileData data;data.kind=263;data.damage=raw;
 if(!PrepareNativeProjectileSource41(data,1492,8)||!MarkNativeSourceCapturedAttack41(data,p)||!AttachNativeTravelProjectile369(p,q,data)){q->Die();return nullptr;}return q;
}
