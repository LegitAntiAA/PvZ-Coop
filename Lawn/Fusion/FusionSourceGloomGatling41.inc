namespace {
bool GloomGatling41Plant(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1484&&FusionUsesSource41Plant(1484);}
bool GloomGatling41Bindings(Plant*p)
{float x=0,y=0;return GloomGatling41Plant(p)&&Host(p)&&!p->mDead&&p->mIsOnBoard&&
 NativeSourcePlantDamage41WorldSupported(p->mBoard)&&NativeSourcePlantShootEvent5Bindings41(p->mBoard)&&
 GetNativeSourcePlantNodePoint(p,"Shoot",x,y)&&EnsureNativeProjectileVisuals(p->mBoard,257);}
bool GloomGatling41Shootable(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 const auto*c=GetNativeContext(p->mBoard);if(!c||!c->zombieVisuals)return false;std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||std::abs(z->mRow-p->mRow)>10||
   !FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,false))continue;
  std::array<MiasmaPoint41,8> polygon{};uint8_t count=0;bool active=false;
  if(!c->zombieVisuals->MiasmaRootCollider41(z,polygon,count,active,true)||!active||count<3)continue;
  for(unsigned i=0;i<count;++i){polygon[i].x=float((polygon[i].x-x)/kFusionBasePixelsX);polygon[i].y=float((polygon[i].y-y)/GetNativeFusionPixelsY(p->mBoard));}
  bool hit=false;if(TryMiasmaCirclePolygon41(0,0,20,{polygon.data(),count},hit)&&hit)return true;
 }
 // GloomShroom.SearchBoss is a real RET-null override. Only the inherited
 // final GoldMagnet predicate remains after its own circle search.
 return NativeGoldMagnet269CanTrigger(p);
}
Projectile* GloomGatling41Emit(Plant*p,float x,float y,float angle)
{
 int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return nullptr;NativeProjectileData shot;
 shot.kind=257;shot.damage=raw;shot.sourceTrackSpeed41=10;shot.sourceNormalSpeed41=5;
 if(!PrepareNativeProjectileSource41(shot,1484,5)||!MarkNativeSourceCapturedAttack41(shot,p))return nullptr;shot.sourcePierceMaxHits41=10;
 auto*b=p->mBoard;auto*q=b->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=MOTION_STAR;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mShadowY=y+.7f*float(GetNativeFusionPixelsY(b));q->mRotation=angle;q->mRotationSpeed=0;
 q->mVelX=float(std::cos(angle)*5*kFusionBasePixelsX*.01);q->mVelY=float(-std::sin(angle)*5*GetNativeFusionPixelsY(b)*.01);q->mVelZ=q->mAccZ=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}
 GetNativeContext(b)->sourceFlatShootingFloat41[b->mProjectiles.DataArrayGetID(q)]=.3f;return q;
}
bool GloomGatling41One(Plant*p,float x,float y)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 // The source sets rotation first, then Translate(.8,+/- .15,0) in SELF.
 // Ordinary shootingLevel0 makes the real per-bullet maxHitCount10.
 for(int degrees=0;degrees<360;degrees+=45){const float angle=float(degrees)*.017453292f;
  for(int side:{-1,1}){if(!(p=ResolveNativeAttributePlant41(key)))return true;
   const float localY=float(side)*.15f,dx=.8f*std::cos(angle)-localY*std::sin(angle),dy=.8f*std::sin(angle)+localY*std::cos(angle);
   (void)GloomGatling41Emit(p,x+dx*float(kFusionBasePixelsX),y-dy*float(GetNativeFusionPixelsY(key.board)),angle);
  }
 }
 return true;
}
bool GloomGatling41RunKeep(Plant*p,SourceDelayedAction41 action)
{
 NativePlant41Key key;if(!GloomGatling41Bindings(p)||!TryBindNativePlant41(p,key))return false;
 const float dx=RandRangeFloat(-.1f,.1f),dy=RandRangeFloat(-.1f,.1f);
 if(!GloomGatling41One(p,action.capturedX+dx*float(kFusionBasePixelsX),action.capturedY-dy*float(GetNativeFusionPixelsY(key.board))))return false;
 if(!ResolveNativeAttributePlant41(key))return true;
 if(action.index>1){--action.index;action.remaining=.1f;action.initialNativeTick=key.board->mMainCounter;GetNativeContext(key.board)->sourceDelayedActions41.push_back(action);}
 return true;
}
bool GloomGatling41Shoot1(Plant*p)
{
 NativePlant41Key key;float x=0,y=0;if(!GloomGatling41Bindings(p)||!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 if(!GloomGatling41One(p,x,y))return false;if(!(p=ResolveNativeAttributePlant41(key)))return true;
 LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 if(RandRangeFloat(0,1)>=.03f)return true;
 if(!(p=ResolveNativeAttributePlant41(key))||!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return true;
 SourceDelayedAction41 action;action.kind=SourceDelayedAction41Kind::GloomKeepOne;action.lifetimeSerial=key.lifetimeSerial;action.epoch=key.epoch;
 action.ownerFullUid=key.fullUid;action.ownerToken=key.instanceToken;action.ownerNetId=p->mNetId;action.capturedReport=1484;action.capturedX=x;action.capturedY=y;action.index=10;
 return GloomGatling41RunKeep(p,action); // Immediate first volley before its first100ms owner-cancelled wait.
}
bool GloomGatling41AnimShoot(Plant*p,Projectile*&returned)
{returned=nullptr;NativePlant41Key key;if(!GloomGatling41Bindings(p)||!TryBindNativePlant41(p,key)||!DispatchNativeSourcePlantOnShoot41(p))return false;
 return !(p=ResolveNativeAttributePlant41(key))||GloomGatling41Shoot1(p);}
bool GloomGatling41Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{if(event!=FusionSourceGraph313Event::PlantAnimShoot41)return false;Projectile*q=nullptr;return GloomGatling41AnimShoot(p,q);}
bool InitializeGloomGatling41(Plant*p)
{
 if(!GloomGatling41Bindings(p))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(1484);if(!def||!def->hasStats)return false;
 const float speed=RandRangeFloat(.9f,1.1f),countdown=def->attackIntervalSeconds*RandRangeFloat(.2f,.8f);
 SourcePlantAttack41State state;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::Shooter,def->damage,def->attackIntervalSeconds,countdown,state))return false;
 state.timeline.ready=true;state.timeline.phase=SourceAttackPhase41::ShooterEmpty;auto next=*d;next.sourceAttack41=std::move(state);
 next.animationSpeed=speed;next.idleSeconds=0;next.shootSeconds=-1;next.damageStage=0;next.batchMode=next.batchBagCount=next.batchShotCount=next.batchRageTicks=next.sourceAttributeCount41=0;
 if(!NativePlantSourceAttack41Valid(next))return false;*d=std::move(next);p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool UpdateGloomGatling41(Plant*p)
{
 if(!GloomGatling41Plant(p))return false;if(!Host(p)||p->mDead||!GloomGatling41Bindings(p))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter||!StepNativeSourceAttack41(p,.01f,1,false))return true;
 const bool active=!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p)&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;if(!active)return true;
 if(!(key.board->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!GloomGatling41AnimShoot(p,q))return true;}
  if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);if(GloomGatling41Shootable(p))s.timeline.shootQueued=true;}
 d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,SourceGloomGatling41Profile(),.01f,false,GloomGatling41Event);return true;
}
bool GreenPuff25741(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==257&&(d->sourceFromType41==1484||NativeSourceProjectilePhysicalMode41(*d));}
bool GreenPuff257Target41(const Projectile*p,Zombie*z)
{
 if(const auto*physical=GetNativeProjectileData(p);physical&&NativeSourceProjectilePhysicalMode41(*physical))return NativeSourceCurrentMovementCanHit41(p,z);const auto*d=GetNativeSourceZombieData(z);int team=0;return d&&!z->mDead&&z->mBoard==p->mBoard&&GetNativeFusionZombieHealth(z)>0&&
 TryReadNativeZombieTeam41(z,team)&&team==1&&ShooterGroup41Land(GetNativeFusionZombieStatus(z));}
bool GreenPuff257Hit41(Projectile*p,Zombie*z)
{
 if(!GreenPuff25741(p))return false;if(!Host(p)||p->mDead)return true;Shooter33ProjectileKey41 key(p);
 if(!z){LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);if((p=key.P()))Retire(p);return true;}
 if(!GreenPuff257Target41(p,z))return true;Shooter33ZombieKey41 victim(z);const auto shot=*GetNativeProjectileData(p);
 if(!CanApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false))return true;
 (void)ApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false);
 // Actual Particle168/currentvictimrow is a proven pure198/199 cosmetic
 // deferred independently; current armor sound and maxHitCount stay genuine.
 Shooter33ImpactSound41(key,victim);if((p=key.P())){++p->mNumPierced;if(p->mNumPierced>=shot.sourcePierceMaxHits41)Retire(p);}return true;
}
bool MoveGreenPuff25741(Projectile*p)
{
 if(!GreenPuff25741(p))return false;if(!Host(p)||p->mDead)return true;float age=0;bool expired=false;
 const auto*d=GetNativeProjectileData(p);if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(5,age,expired))return true;
 const double py=GetNativeFusionPixelsY(p->mBoard),sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
 const double sy=2.3-(p->mPosY+20-(p->mBoard->GridToPixelY(0,0)+50))/py,pitch=p->mBoard->StageHasRoof()||GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
 if(expired||sx< -12||sx>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||sy<2.3-pitch/py*(GetNativeFusionRowCount(p->mBoard)-1)-.6||sy>6.5){Retire(p);return true;}
 p->mVelX=float(std::cos(p->mRotation)*d->sourceNormalSpeed41*kFusionBasePixelsX*.01);p->mVelY=float(-std::sin(p->mRotation)*d->sourceNormalSpeed41*py*.01);
 // Source ShadowUpdate observes the old root before the physics integration.
 p->mShadowY=p->mPosY+20+.7f*float(py);
 if(!(p->mBoard->mMainCounter&1)){bool land=false;if(!StepNativeSourceFlatBulletRoof41(p,.02f,land))return true;if(land){GreenPuff257Hit41(p,nullptr);return true;}}
 p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
bool CollideGreenPuff25741(Projectile*p)
{
 if(!GreenPuff25741(p))return false;if(!Host(p)||p->mDead)return true;Shooter33ProjectileKey41 key(p);
 std::array<MiasmaPoint41,4> box;if(!Shooter33Box41(p,box))return true;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return true;
 std::unordered_set<uint32_t> contacts;const auto*c=GetNativeContext(key.board);if(!c||!c->zombieVisuals)return true;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead||!GetNativeSourceZombieData(z))continue;
  std::array<MiasmaPoint41,8> polygon{};uint8_t count=0;bool active=false;
  if(c->zombieVisuals->MiasmaRootCollider41(z,polygon,count,active,true)&&active&&count>=3&&
   SourceMine41PolygonsTouch({box.data(),box.size()},{polygon.data(),count}))contacts.insert(uid);
 }
 // Ignore=false retains physical pairs, including currently ineligible NPCs.
 // Commit Enter/Exit before damage callbacks; permanent-history kinds never
 // use this branch. Leaving and reentering the same full UID can hit again.
 auto*context=GetNativeContext(key.board);const auto previous=context->rollingHits[key.uid];context->rollingHits[key.uid]=contacts;
 for(auto uid:order)if(contacts.contains(uid)&&!previous.contains(uid)){
  if(!(p=key.P()))return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);if(z&&GreenPuff257Target41(p,z))GreenPuff257Hit41(p,z);
 }
 return true;
}
}
bool StepNativeSourceFlatBulletRoof41(Projectile*p,float fixedDelta,bool&landed)
{
 landed=false;const auto*d=GetNativeProjectileData(p);if(!p||!d||!d->sourceRevision41||!Host(p)||p->mDead||
  d->sourceMovingWay41==8||d->sourceMovingWay41==9||!std::isfinite(fixedDelta)||fixedDelta<0||fixedDelta>1)return false;
 auto*c=GetNativeContext(p->mBoard);const auto i=c->sourceFlatShootingFloat41.find(p->mBoard->mProjectiles.DataArrayGetID(p));
 if(i==c->sourceFlatShootingFloat41.end()||!std::isfinite(i->second))return false;
 const float x=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/float(kFusionBasePixelsX)-4.8f;
 if(p->mBoard->StageHasRoof()&&x<1.5f){const float velocity=p->mVelX/(float(kFusionBasePixelsX)*.01f);
  i->second-=fixedDelta*(velocity*.22f);landed=i->second<0;}
 return true;
}
bool IsNativeSourceGloomGatling41(const Plant*p){return GloomGatling41Plant(p);}
bool UpdateNativeSourceGloomGatling41(Plant*p){return UpdateGloomGatling41(p);}
void ResumeNativeSourceGloomGatling41(Board*b,const SourceDelayedAction41&action)
{
 if(!b||!b->mApp||b->mApp->NetIsClient()||!NativeSourcePlantDamage41WorldSupported(b)||GetNativeContextLifetimeSerial41(b)!=action.lifetimeSerial||GetNativeContext(b)->epoch!=action.epoch)return;
 NativePlant41Key key{b->mApp,b,action.ownerFullUid,action.ownerToken,action.epoch,action.lifetimeSerial,1484};auto*p=ResolveNativeAttributePlant41(key);
 if(!p||p->mNetId!=action.ownerNetId)return; // Actual owner destroy cancellation.
 (void)GloomGatling41RunKeep(p,action);
}
bool GetNativeSourceGloomGatling41Pose(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!GloomGatling41Plant(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;
 if(!t.ready&&d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound){out={};out.state="idle";return true;}
 const auto&profile=SourceGloomGatling41Profile();if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,false))return false;out={};
 out.state=profile.graph->states[SourcePlantGraph41Index(profile,t.phase)].nativeTrack;out.seconds=t.seconds/d->animationSpeed;
 if(t.blending){out.outgoing=profile.graph->states[SourcePlantGraph41Index(profile,t.outgoing)].nativeTrack;out.outgoingSeconds=t.outgoingSeconds/d->animationSpeed;out.incomingWeight=t.fadeElapsed/t.fadeDuration;}
 return true;
}
