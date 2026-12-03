namespace {
using ThrowPhase41=SourceAttackPhase41;
Projectile* DoomCorn1411Shoot2_41(Plant*);
struct SourceThrowerChild41Ref {
 LawnApp*app;Board*b;uint64_t serial;uint32_t epoch,uid;uint16_t net,kind;
 explicit SourceThrowerChild41Ref(Projectile*p):app(p->mApp),b(p->mBoard),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),net(p->mNetId),kind(GetNativeProjectileData(p)->kind){}
 bool Same()const{const auto*c=app&&app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial?GetNativeContext(b):nullptr;return serial&&c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile* Get()const{if(!Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*d=GetNativeProjectileData(p);
  return p&&!p->mDead&&p->mNetId==net&&d&&d->kind==kind&&d->sourceRevision41?p:nullptr;}
};
void UltimateMelon914Unique41(Plant*,Projectile*);
bool Thrower41PublicOwner(Plant*p)
{const auto*d=GetNativePlantData(p);return d&&Host(p)&&!p->mDead&&p->mIsOnBoard&&FusionUsesSource41Plant(d->kind)&&FindSourceThrowerEmission41(d->kind)&&Winter957World(p->mBoard);}
bool SourceThrower8_41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&FindSourceThrower41(d->kind);}
bool Thrower8Active41(Plant*p)
{return SourceThrower8_41(p)&&Host(p)&&!p->mDead&&p->mIsOnBoard&&!p->mIsAsleep&&!p->mSquished&&
 p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE&&!NativePlantDisabled363(p)&&Winter957World(p->mBoard);}
bool Thrower8Target41(Plant*p,Zombie*z,int row,float px,float vision)
{
 const auto*d=GetNativeSourceZombieData(z);if(!z||!d||z->mDead||z->mNetGhost||z->mMindControlled||d->beforeDying||
  !FusionSource41ThrowerStatusAllowed(GetNativeFusionZombieStatus(z))||(z->mRow!=row&&!FusionSource41ThrowerBossKind(d->kind)))return false;
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y)||x<=px||((GetNativePlantData(p)->kind!=1196&&GetNativePlantData(p)->kind!=940)&&x>=vision))return false;
 if((GetNativePlantData(p)->kind==1196||GetNativePlantData(p)->kind==940)&&x>=px+7.f*kFusionBasePixelsX)return false; // Actual MelonFume.CheckRange, PECE5C=7.
 const auto*c=GetNativeContext(p->mBoard);std::array<MiasmaPoint41,8> polygon{};uint8_t count=0;bool enabled=false;
 return c&&c->zombieVisuals&&c->zombieVisuals->MiasmaRootCollider41(z,polygon,count,enabled,true)&&enabled;
}
Zombie* Thrower8Enemy41(Plant*p,int row,bool store=true)
{
 if(IsNativeSourceCabbageCannon41(p))return SearchNativeSourceCabbageCannon41(p);
 float px=0,py=0;if(!GetNativeSourcePlantNodePoint(p,"",px,py))return nullptr;
 const float vision=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,row)+1.85*kFusionBasePixelsX);
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 const bool puff=GetNativePlantData(p)->kind==1203;
 Zombie*nearest=nullptr,*large=nullptr;float best=(std::numeric_limits<float>::max)(),largeBest=best;
 for(uint32_t uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!Thrower8Target41(p,z,row,px,vision))continue;
  float x=0,y=0;GetNativeSourceZombie269NodePoint(z,"",x,y);const float distance=std::abs(x-px);
  if(distance<best){nearest=z;best=distance;}
  if(puff&&!NativeSource41ZombieIsSmall(z)&&distance<largeBest){large=z;largeBest=distance;}}
 if(puff&&large)nearest=large;
 Zombie*stored=nearest;
 if(!stored)for(uint32_t uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(z&&d&&!z->mDead&&FusionSource41ThrowerBossKind(d->kind)&&GetNativeFusionZombieStatus(z)!=21){stored=z;break;}}
 if(store)p->mTargetZombieID=stored?p->mBoard->ZombieGetID(stored):ZombieID::ZOMBIEID_NULL;
 return puff?stored:nearest; // CornPuff returns its selected field, including Boss; base returns the original closest.
}
bool Thrower8Detect41(Plant*p)
{
 const auto*d=GetNativePlantData(p);
 if(d->kind!=1439)return Thrower8Enemy41(p,p->mRow,FindSourceThrower41(d->kind)->secondary!=0)!=nullptr;
 const int row=p->mRow,rows=GetNativeFusionRowCount(p->mBoard);
 for(int r=(std::max)(0,row-1);r<=(std::min)(rows-1,row+1);++r)if(Thrower8Enemy41(p,r,false))return true;
 return false;
}
bool Thrower8Relay41(Plant*p,int row,float mx,NativePlant41Key&out,bool&found)
{
 found=false;for(int col=p->mPlantCol;col<p->mBoard->GetColumnCount();++col){std::vector<NativePlant41Key> cell;
  if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,col,row,cell))return false;
  for(const auto&key:cell){if(key.kind!=1128&&key.kind!=916)continue;NativePlant41Facts f;
   if(TryReadNativePlant41(key,f)&&!f.dead&&f.rootBoardPointAvailable&&f.rootBoardX>mx){out=key;found=true;return true;}}
 }return true;
}
bool Thrower8PumpkinMelon41(Plant*p,int row,float mx,float my,float baseline,const SourceThrowerEmission41Profile&profile,bool enhanced)
{
 auto*pumpkin=p->mBoard->GetPumpkinAt(p->mPlantCol,row);auto*pd=GetNativePlantData(pumpkin);
 if(!pumpkin||!pd||pd->kind!=1352)return true;
 if(!FusionUsesSource41Plant(1352))return false;
 float px=0,py=0;if(!GetNativeSourcePlantNodePoint(p,"",px,py))return false;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 Zombie*nearest=nullptr;float best=(std::numeric_limits<float>::max)();
 for(uint32_t uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead||z->mMindControlled||z->mRow!=row||!GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)))continue;
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y)||x<=px)continue;
  const float dx=float((x-px)/kFusionBasePixelsX),dy=float((y-py)/GetNativeFusionPixelsY(p->mBoard)),distance=std::sqrt(dx*dx+dy*dy);
  if(distance<best){best=distance;nearest=z;}}
 if(!nearest)return true;
 if(pd->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound&&!InitializeNativeSourceAttack41(pumpkin,SourcePlantAttack41Policy::DamageOnly,0))return false;
 int damage=0;if(!GetNativeSourceAttackDamage41(pumpkin,damage))return false;
 NativePlant41Key relay;bool redirected=false;if(!Thrower8Relay41(p,row,mx,relay,redirected))return false;
 FusionLobberLaunch launch;const auto*d=GetNativePlantData(p);
 if(redirected){NativePlant41Facts f;if(!TryReadNativePlant41(relay,f)||!f.rootBoardPointAvailable||
   !TryMakeFusionLobberVelocityLaunch({mx,my},{f.rootBoardX,f.rootBoardY-.75*GetNativeFusionPixelsY(p->mBoard)},{},profile.flight,nullptr,launch,GetNativeFusionPixelsY(p->mBoard)))return false;
 }else if(!MakeNativeSourceLobberThrowTo41(p->mBoard,mx,my,nearest,profile.flight,launch))return false;
 auto*q=EmitLobberChild(p->mBoard,row,baseline,launch,59,damage,enhanced,0,true,d->kind,nullptr,.4f,true);
 if(q&&redirected)GetNativeContext(p->mBoard)->lobberPlantTargets[p->mBoard->mProjectiles.DataArrayGetID(q)]=relay.fullUid;
 return q!=nullptr;
}
Projectile* Thrower41One(Plant*p,int row,float dx,bool alternate,uint8_t status,bool publicCall)
{
 if(publicCall ? !Thrower41PublicOwner(p) : !Thrower8Active41(p))return nullptr;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return nullptr;
 const auto*d=GetNativePlantData(p);const auto*profile=FindSourceThrowerEmission41(d->kind);if(!profile)return nullptr;
 const bool waterCharged=d->kind==38&&d->sourceAttributeCount41>0;
 const uint16_t kind=alternate||waterCharged?profile->secondary:profile->primary;if(!kind)return nullptr;
 float mx=0,my=0,sx=0,sy=0;if(!GetNativeSourcePlantNodePoint(p,profile->muzzle,mx,my)||!p->GetShadowCenter(sx,sy))return nullptr;
 mx+=dx*float(kFusionBasePixelsX);auto*z=Thrower8Enemy41(p,row);NativePlant41Key relay;bool redirected=false;
 if(!Thrower8Relay41(p,row,mx,relay,redirected))return nullptr;
 const float baseline=sy+float(p->mBoard->GridToPixelY(p->mPlantCol,row)-p->mBoard->GridToPixelY(p->mPlantCol,p->mRow));
 FusionLobberPoint target{double(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,row)),baseline},velocity{};
 FusionLobberRect rect{};const FusionLobberRect*box=nullptr;uint32_t relayUid=0;
 if(redirected){NativePlant41Facts f;if(!TryReadNativePlant41(relay,f)||!f.rootBoardPointAvailable)return nullptr;
  target={f.rootBoardX,f.rootBoardY-.75*GetNativeFusionPixelsY(p->mBoard)};relayUid=relay.fullUid;
 }else if(z){float x=0,y=0,vx=0,vy=0;if(!Winter957TargetPoint(z,x,y)||!QueryNativeSourceZombieKinematics41(z,vx,vy))return nullptr;
  target={x,y};velocity={vx,vy};FusionAnimationBoxCollider303 collider;
  if(GetNativeSourceZombieBox313(z,collider)){rect={collider.aabb[0],collider.aabb[1],collider.aabb[2]-collider.aabb[0],collider.aabb[3]-collider.aabb[1]};box=&rect;}
 }
 FusionLobberLaunch launch;if(!TryMakeFusionLobberVelocityLaunch({mx,my},target,velocity,profile->flight,box,launch,GetNativeFusionPixelsY(p->mBoard)))return nullptr;
 int damage=0;if(!GetNativeSourceAttackDamage41(p,damage))return nullptr;
 if(alternate){if(damage>(std::numeric_limits<int>::max)()-20)return nullptr;damage+=20;}
 if(d->kind==1196||d->kind==940){const float extra=float(damage/2)*d->sourceMelonFumeTimer41;
  if(!std::isfinite(extra)||extra<0||double(extra)>(std::numeric_limits<int>::max)()-damage)return nullptr;damage+=int(extra);}
 if(SourceSolarLunar41Kind(d->kind)&&d->kind!=934){int light=0;if(!GetNativeSourcePlantLight31641(p,light))return nullptr;
  const int bonus=(std::min)(GeneratedLobber41Signed(uint32_t(light)*100U),500);damage=GeneratedLobber41Signed(uint32_t(damage)+uint32_t(bonus));if(damage<0)return nullptr;} // Actual Lunar.UniqueEffect; ordinary light is nonnegative.
 const bool enhanced=!alternate&&profile->melonPot&&(d->kind==940?GetNativeSourceMelonSputter41(p):GetNativeDefenderPotKind(p)==1125);
 const int capacity=kind==200?(std::clamp)(p->mBoard->mSunMoney/200+1,2,6):kind==260?1:0;
 const uint8_t variant=0; // Source71 stores its actual p separately from appearance variants.
 if(waterCharged){--GetNativePlantData(p)->sourceAttributeCount41;AddNativeSourceStarMissionCount41(p->mBoard,65);} // Actual WaterAloes.GetBulletType.
 auto*q=EmitLobberChild(p->mBoard,row,baseline,launch,kind,damage,enhanced,variant,true,d->kind,p,.4f,false,status,capacity,nullptr,d->kind==940?d->sourceShootingLevel41:0);
 if(!q)return nullptr;
 if(d->kind==940)q->mRotation=std::atan2(-q->mVelZ/float(GetNativeFusionPixelsY(p->mBoard)),q->mVelX/float(kFusionBasePixelsX));
 const SourceThrowerChild41Ref child(q);p=ResolveNativeAttributePlant41(key);if(!p)return child.Get();d=GetNativePlantData(p);
 if(relayUid)GetNativeContext(p->mBoard)->lobberPlantTargets[p->mBoard->mProjectiles.DataArrayGetID(q)]=relayUid;
 if(alternate&&d->kind==943){q=child.Get();if(q)GetNativeProjectileData(q)->sourceShootingLevel111_41=d->sourceShootingLevel41;} // Actual UniqueEffect2: Plant128 -> BulletFC, after factory/SetSpeed.
 if(alternate&&d->kind==1363)GetNativePlantData(p)->batchBagCount=0; // Actual GetBulletType2 hides its butter object.
 if(SourceUltimateMelon914Kind41(d->kind)){
  (void)Thrower8PumpkinMelon41(p,row,mx,my,baseline,*profile,enhanced);p=ResolveNativeAttributePlant41(key);if(!p)return child.Get();
  q=child.Get();if(q)UltimateMelon914Unique41(p,q);p=ResolveNativeAttributePlant41(key);
  if(p)LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1.f);return child.Get();
 }
 LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 (void)Thrower8PumpkinMelon41(p,row,mx,my,baseline,*profile,enhanced);
 p=ResolveNativeAttributePlant41(key);if(!p)return child.Get();d=GetNativePlantData(p);
 if(d->kind==1196||d->kind==940){auto*live=GetNativePlantData(p);SourceAttributeClock41 next;
  if(TryAssignSourceAttributeCountdown41(live->sourceAttribute41,1,next))live->sourceAttribute41=next;live->sourceMelonFumeTimer41=0;}
 if(d->kind==1126){GetNativeProjectileData(q)->sourceMelonButterP41=d->sourceButterP41;if(RandRangeInt(0,99)<42)p->mLaunchCounter=10;} // Its current native countdown receiver, not DamageOnly's neutral F32.
 return child.Get();
}
Projectile* Thrower8One41(Plant*p,int row,float dx,bool alternate,uint8_t status)
{return Thrower41One(p,row,dx,alternate,status,false);}
bool Thrower8AnimShoot41(const NativePlant41Key&key,bool alternate)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p||!Thrower8Active41(p))return false;
 if(!alternate){auto&parent=GetNativePlantData(p)->sourceAttack41.parent;auto next=parent;SourceShooterParent41Plan plan;
  if(!TrySourceShooterParent41(next,true,false,false,true,plan)||(plan.event5&&!NativeSourcePlantShootEvent5Bindings41(p->mBoard)))return false;
  parent=next;if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;
 }
 (void)ShootNativeSourceThrower8_41(p,alternate);return true;
}
void Thrower8Enter41(SourceAttackTimeline41&t,uint8_t phase,float fade)
{
 const auto previous=t.phase;const auto loops=t.loops;const float seconds=t.seconds;
 t.phase=ThrowPhase41(phase);t.seconds=0;t.loops=0;t.shotConsumed=false;
 t.blending=fade>0;t.outgoing=t.blending?previous:ThrowPhase41::Idle;t.outgoingLoops=t.blending?loops:0;
 t.outgoingSeconds=t.blending?seconds:0;t.fadeElapsed=0;t.fadeDuration=fade;
}
bool Thrower8Transition41(const SourceThrower41Profile&p,SourceAttackTimeline41&t)
{
 if(t.blending)return false;const uint8_t phase=uint8_t(t.phase);
 const bool canShoot=p.anyState||phase==kSourceThrowerIdle41;
 if(canShoot){const bool second=t.shoot2Queued&&(p.secondaryFirst||!t.shootQueued);
  if(second){t.shoot2Queued=false;Thrower8Enter41(t,kSourceThrowerShoot2_41,p.secondEntryFade);return true;}
  if(t.shootQueued){t.shootQueued=false;Thrower8Enter41(t,kSourceThrowerShoot41,p.entryFade);return true;}
 }
 if(phase==kSourceThrowerShoot41&&t.seconds>=p.exitAt*p.duration){Thrower8Enter41(t,kSourceThrowerIdle41,p.exitFade);return true;}
 if(phase==kSourceThrowerShoot2_41&&t.seconds>=p.secondExitAt*p.secondDuration){Thrower8Enter41(t,p.grow?kSourceThrowerGrow41:kSourceThrowerIdle41,p.secondExitFade);return true;}
 if(phase==kSourceThrowerGrow41&&t.seconds>=2){Thrower8Enter41(t,kSourceThrowerIdle41,0);return true;}return false;
}
float Thrower8Rate41(const SourceThrower41Profile&p,const SourcePlantAttack41State&s,float animationSpeed,uint8_t phase)
{return phase==kSourceThrowerGrow41||(phase==kSourceThrowerShoot2_41&&!p.secondSpeed)?1.f:
 phase==kSourceThrowerShoot41?SourceThrower41PotSpeed(p,s.interval,s.speedAdder,animationSpeed):animationSpeed;}
bool Thrower8Animator41(const NativePlant41Key&key)
{
 float left=.01f;
 while(left>0){auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);const auto&profile=*FindSourceThrower41(key.kind);auto&s=d->sourceAttack41;auto&t=s.timeline;
  Thrower8Transition41(profile,t);const uint8_t phase=uint8_t(t.phase),outgoing=uint8_t(t.outgoing);const bool blending=t.blending;
  const float rate=Thrower8Rate41(profile,s,d->animationSpeed,phase),outRate=Thrower8Rate41(profile,s,d->animationSpeed,outgoing);
  float dt=left,exitDt=-1;bool exit=false;
  if(blending)dt=(std::min)(dt,t.fadeDuration-t.fadeElapsed);
  else if(phase!=kSourceThrowerIdle41){const float at=phase==kSourceThrowerGrow41?2.f:phase==kSourceThrowerShoot2_41?profile.secondDuration*profile.secondExitAt:profile.duration*profile.exitAt;
   const float until=(at-t.seconds)/rate;exitDt=until;exit=until<=dt;dt=(std::min)(dt,until);}
  const float before=t.seconds,oldOutgoing=t.outgoingSeconds;
  const float marker=SourceThrower41Marker(profile,phase),oldMarker=SourceThrower41Marker(profile,outgoing);
  const float markerDt=(phase==kSourceThrowerShoot41||phase==kSourceThrowerShoot2_41)&&!t.shotConsumed&&before<marker?(marker-before)/rate:(std::numeric_limits<float>::max)();
  const float oldMarkerDt=blending&&(outgoing==kSourceThrowerShoot41||outgoing==kSourceThrowerShoot2_41)&&oldOutgoing<oldMarker?(oldMarker-oldOutgoing)/outRate:(std::numeric_limits<float>::max)();
  dt=(std::min)({dt,markerDt,oldMarkerDt});if(dt<=0)return false;
  exit=exit&&exitDt<=dt;const bool shot=markerDt<=dt,oldShot=oldMarkerDt<=dt;
  t.seconds=(std::min)(SourceThrower41Duration(profile,phase),before+dt*rate);
  if(exit)t.seconds=phase==kSourceThrowerGrow41?2.f:phase==kSourceThrowerShoot2_41?profile.secondDuration*profile.secondExitAt:profile.duration*profile.exitAt;
  if(phase==kSourceThrowerIdle41&&before+dt*rate>=2){t.seconds=before+dt*rate-2;++t.loops;}
  if(shot){t.seconds=marker;t.shotConsumed=true;}
  if(blending){t.outgoingSeconds=(std::min)(SourceThrower41Duration(profile,outgoing),oldOutgoing+dt*outRate);
   if(outgoing==kSourceThrowerIdle41&&oldOutgoing+dt*outRate>=2){t.outgoingSeconds=oldOutgoing+dt*outRate-2;++t.outgoingLoops;}
   if(oldShot)t.outgoingSeconds=oldMarker;t.fadeElapsed+=dt;}
  left=(std::max)(0.f,left-dt);
  if(shot&&!Thrower8AnimShoot41(key,phase==kSourceThrowerShoot2_41))return false;
  if(oldShot&&!Thrower8AnimShoot41(key,outgoing==kSourceThrowerShoot2_41))return false;
  p=ResolveNativeAttributePlant41(key);if(!p)return true;auto&now=GetNativePlantData(p)->sourceAttack41.timeline;
  if(now.blending&&now.fadeElapsed>=now.fadeDuration){now.blending=false;now.outgoing=ThrowPhase41::Idle;now.outgoingLoops=0;now.outgoingSeconds=now.fadeElapsed=now.fadeDuration=0;}
 }return true;
}
void StepIceCabbage1375_41(Plant*p)
{
 auto*d=GetNativePlantData(p);auto&s=d->sourceIceCabbage41;
 if(d->kind!=1375||!s.phase||s.startedNativeTick==p->mBoard->mMainCounter)return;
 if(s.phase==1){
  if(s.elapsed<3){d->sourceAttack41.interval=.2f;s.elapsed+=.01f;return;}
  d->animationSpeed=s.restoreSpeed;d->sourceAttack41.interval=GetNativeDefenderPotKind(p)==1112?2.f:3.f;s.phase=2;s.remaining=1.5f;return;
 }
 s.remaining-=.01f;if(s.remaining<=0){s={};d->batchMode=0;}
}
}
bool InitializeNativeSourceThrower8_41(Plant*p)
{
 if(!SourceThrower8_41(p)||!Host(p)||p->mDead||!Winter957World(p->mBoard))return false;
 auto*d=GetNativePlantData(p);const auto&profile=*FindSourceThrower41(d->kind);const float interval=LobberInterval(p,profile.interval);
 const float animationSpeed=RandRangeFloat(.9f,1.1f),initial=interval*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Thrower,initial))return false;
 d=GetNativePlantData(p);d->sourceAttack41.interval=interval;auto&t=d->sourceAttack41.timeline;t={};t.ready=true;t.phase=ThrowPhase41::ThrowerIdle;
 d->animationSpeed=animationSpeed;d->idleSeconds=0;d->shootSeconds=-1;
 d->batchMode=d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->sourceAttributeCount41=d->productionTicks=d->pendingProductionTicks=0;
 p->mLaunchCounter=p->mStateCountdown=p->mShootingCounter=p->mDoSpecialCountdown=0;p->mState=STATE_READY;p->SetSleeping(false);return true;
}
bool UpdateNativeSourceThrower8_41(Plant*p)
{
 if(!SourceThrower8_41(p))return false;
 if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 auto*d=GetNativePlantData(p);if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Thrower)return true;
 StepIceCabbage1375_41(p);const bool active=Thrower8Active41(p);
 if(!StepNativeSourceAttack41(p,.01f,1.f,false)||!active)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 d=GetNativePlantData(p);
 if(!(p->mBoard->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;
  if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct&&!Thrower8AnimShoot41(key,false))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceAttack41;s.countdown-=.01f*(1.f+s.speedAdder); // Actual signed UpdateAttackCountDown factor.
 if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);
  if(Thrower8Detect41(p)){const auto&profile=*FindSourceThrower41(d->kind);const int denominator=profile.secondary?GetNativeDefenderCornDenominator(p,4):0;
   const bool second=denominator&&RandRangeInt(0,denominator-1)==0;
   if(second){s.timeline.shoot2Queued=true;if(d->kind==1363)d->batchBagCount=1;}else s.timeline.shootQueued=true;}}
 d->idleSeconds+=.01f*d->animationSpeed;(void)Thrower8Animator41(key);return true;
}
bool RestoreNativeSourceThrower8_41AttackClock(Plant*p)
{if(!SourceThrower8_41(p)||!Host(p)||p->mDead||!p->mIsOnBoard)return false;auto&s=GetNativePlantData(p)->sourceAttack41;if(s.policy!=SourcePlantAttack41Policy::Thrower)return false;s.countdown=s.interval;return true;}
bool RefreshNativeSourceThrower8_41PotEffect(Plant*p)
{
 if(!SourceThrower8_41(p)||!Host(p)||p->mDead||NativeWorldRemainder269ShootingBoard(p->mBoard))return false;
 auto*d=GetNativePlantData(p);if(d->kind!=1375&&d->kind!=1378&&d->kind!=1439&&d->kind!=1491)return false;
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Thrower)return false;
 d->sourceAttack41.interval=LobberInterval(p,FindSourceThrower41(d->kind)->interval);return true;
}
Projectile* ShootNativeSourceThrower8_41(Plant*p,bool alternate)
{
 if(!Thrower8Active41(p))return nullptr;const auto*d=GetNativePlantData(p);
 if(d->kind==1411&&alternate)return DoomCorn1411Shoot2_41(p);
 if(d->kind==1491&&!alternate){auto&count=GetNativePlantData(p)->sourceAttributeCount41;
  count=GeneratedLobber41Signed(uint32_t(count)+1U);
  if(count==15){count=0;GetNativePlantData(p)->sourceAttack41.countdown=GetNativePlantData(p)->sourceAttack41.interval*10.f;}}
 if(d->kind==1439&&!alternate){NativePlant41Key key;if(!TryBindNativePlant41(p,key))return nullptr;const int row=p->mRow,rows=GetNativeFusionRowCount(p->mBoard);
  (void)Thrower8One41(p,row?row-1:row,row?0:.5f,false,0);p=ResolveNativeAttributePlant41(key);if(!p)return nullptr;
  (void)Thrower8One41(p,row<rows-1?row+1:row,row<rows-1?0:.5f,false,0);p=ResolveNativeAttributePlant41(key);if(!p)return nullptr;
  return Thrower8One41(p,row,0,false,9);}
 return Thrower8One41(p,p->mRow,0,alternate,0);
}
void FastShootNativeSourceIceCabbage1375_41(Plant*p)
{
 if(!SourceThrower8_41(p)||GetNativePlantData(p)->kind!=1375||!Host(p)||p->mDead||!p->mIsOnBoard)return;
 auto*d=GetNativePlantData(p);if(d->batchMode!=0)return;auto&s=d->sourceIceCabbage41;
 s.phase=1;s.elapsed=.01f;s.restoreSpeed=d->animationSpeed;s.remaining=0;s.startedNativeTick=p->mBoard->mMainCounter;
 d->batchMode=25;d->animationSpeed*=3;d->sourceAttack41.countdown=.2f;d->sourceAttack41.interval=.2f;
}
bool CanEmitNativeSourceLobberCopy41(Board*b,uint16_t kind,int report,int damage,bool enhanced,uint8_t status)
{
 return Winter957World(b)&&damage>=0&&((report==1363&&kind==55&&!enhanced&&!status)||(report==1343&&kind==59&&!status)||(report==1439&&(kind==242||kind==52)&&!enhanced&&!status)||
  (report==1378&&kind==203&&!enhanced&&status<=2))&&
  FusionUsesSource41Plant(uint16_t(report))&&
  (kind==55?(EnsureNativeProjectileVisuals(b,55)&&EnsureNativeGeneratedKernel41Effects(b,55)):
   kind==59?EnsureNativeProjectileVisuals(b,59):PrepareNativeGeneratedLobber41(b,kind));
}
Projectile* EmitNativeSourceLobberCopy41(Board*b,int row,float baseline,const FusionLobberLaunch&launch,uint16_t kind,int damage,int report,bool enhanced,uint8_t status)
{
 if(!CanEmitNativeSourceLobberCopy41(b,kind,report,damage,enhanced,status))return nullptr;
 return EmitLobberChild(b,row,baseline,launch,kind,damage,enhanced,0,true,report,nullptr,.4f,true,status);
}
bool MakeNativeSourceLobberThrowTo41(Board*b,float x,float y,Zombie*z,float flight,FusionLobberLaunch&out)
{
 if(!b||!z||z->mBoard!=b||z->mDead)return false;float tx=0,ty=0,vx=0,vy=0;
 if(!Winter957TargetPoint(z,tx,ty)||!QueryNativeSourceZombieKinematics41(z,vx,vy))return false;
 FusionLobberRect rect{};const FusionLobberRect*box=nullptr;FusionAnimationBoxCollider303 collider;
 if(GetNativeSourceZombieBox313(z,collider)){rect={collider.aabb[0],collider.aabb[1],collider.aabb[2]-collider.aabb[0],collider.aabb[3]-collider.aabb[1]};box=&rect;}
 return TryMakeFusionLobberVelocityLaunch({x,y},{tx,ty},{vx,vy},flight,box,out,GetNativeFusionPixelsY(b));
}
bool GetNativeSourceThrower8_41Pose(const Plant*p,SourceAttackTimelinePose41&out,float&potShootSpeed,float&fireSeconds)
{
 if(!SourceThrower8_41(p))return false;const auto*d=GetNativePlantData(p);const auto&profile=*FindSourceThrower41(d->kind);const auto&s=d->sourceAttack41;const auto&t=s.timeline;
 if(s.policy!=SourcePlantAttack41Policy::Thrower||!t.ready||d->animationSpeed<=0)return false;
 potShootSpeed=SourceThrower41PotSpeed(profile,s.interval,s.speedAdder,d->animationSpeed);
 fireSeconds=d->idleSeconds/d->animationSpeed;out={};out.state=SourceThrower41StateName(profile,uint8_t(t.phase));
 out.seconds=t.seconds/Thrower8Rate41(profile,s,d->animationSpeed,uint8_t(t.phase));
 if(t.blending){out.outgoing=SourceThrower41StateName(profile,uint8_t(t.outgoing));
  out.outgoingSeconds=t.outgoingSeconds/Thrower8Rate41(profile,s,d->animationSpeed,uint8_t(t.outgoing));out.incomingWeight=t.fadeElapsed/t.fadeDuration;}
 return true;
}
