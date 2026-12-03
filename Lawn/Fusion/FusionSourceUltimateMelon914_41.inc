// UltimateMelon/UltimatePuff over the actual Thrower/Shooter receivers.
namespace {
bool UltimateMelon914Bindings41(Plant*p)
{
 if(!IsNativeSourceUltimateMelon914_41(p)||!Host(p)||p->mDead||!Winter957World(p->mBoard)||
  !NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 const bool puff=GetNativePlantData(p)->kind==952;
 for(uint16_t kind:puff?std::initializer_list<uint16_t>{159,160,161,162,163}:
  std::initializer_list<uint16_t>{72,61,62,63,64})if(!PrepareNativeGeneratedLobber41(p->mBoard,kind))return false;
 float x=0,y=0;return GetNativeSourcePlantNodePoint(p,"",x,y)&&GetNativeSourcePlantNodePoint(p,SourceUltimateMelon914Muzzle41(GetNativePlantData(p)->kind),x,y)&&
  LawnNet::NetSourceSound284Ready(p->mApp,3)&&LawnNet::NetSourceSound284Ready(p->mApp,4);
}
bool UltimateMelon914ExtraTargets41(Plant*p,std::vector<NativePoisonRecipient41>&targets)
{
 targets.clear();float px=0,py=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",px,py))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(uint32_t uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||!d||z->mDead||z->mRow!=p->mRow||z->mMindControlled||d->beforeDying||
   !FusionSource41ThrowerStatusAllowed(GetNativeFusionZombieStatus(z)))continue;
  std::array<MiasmaPoint41,8>poly{};uint8_t count=0;bool enabled=false;
  if(!QueryNativeSourceRawRootCollider41(z,poly,count,enabled))return false;if(!enabled)continue;
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
  NativePoisonRecipient41 ref;if(x>px&&CaptureNativePoisonRecipient41(z,ref))targets.push_back(ref);
 }return true;
}
void UltimateMelon914Extra41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;std::vector<NativePoisonRecipient41>targets;
 if(!UltimateMelon914ExtraTargets41(p,targets))return;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,SourceUltimateMelon914Muzzle41(GetNativePlantData(p)->kind),x,y))return;
 NativePlant41Key umbrella;bool hasUmbrella=false;if(!Thrower8Relay41(p,p->mRow,x,umbrella,hasUmbrella))return;
 NativePlant41Facts relay;if(hasUmbrella&&!TryReadNativePlant41(umbrella,relay))return;
 for(const auto&ref:targets){p=ResolveNativeAttributePlant41(key);if(!p)return;auto*z=ResolveNativePoisonRecipient41(ref);if(!z)continue;
  auto*d=GetNativePlantData(p);int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return;
  FusionLobberLaunch launch;bool aimRelay=false;
  if(hasUmbrella){float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return;aimRelay=zx>relay.rootBoardX;}
  if(aimRelay){if(!TryMakeFusionLobberVelocityLaunch({x,y},{relay.rootBoardX,relay.rootBoardY-.75*GetNativeFusionPixelsY(p->mBoard)},
    {},1.5f,nullptr,launch,GetNativeFusionPixelsY(p->mBoard)))return;}
  else if(!MakeNativeSourceLobberThrowTo41(p->mBoard,x,y,z,1.5f,launch))return;
  const bool star=!hasUmbrella&&d->sourceStarUp41;
  auto*q=EmitNativeSourceUltimateMelon914Projectile41(p->mBoard,p->mRow,NativeSourceLobberShadowY41(p->mBoard,x,p->mRow),
   launch,d->kind==952?159:72,raw,d->kind,false,star?9:0,0);
  if(q&&aimRelay)GetNativeContext(p->mBoard)->lobberPlantTargets[p->mBoard->mProjectiles.DataArrayGetID(q)]=umbrella.fullUid;
 }
}
void UltimateMelon914Unique41(Plant*p,Projectile*q)
{
 auto*d=GetNativePlantData(p);auto*shot=GetNativeProjectileData(q);if(!d||!shot||!SourceUltimateMelon914Bullet41(shot->kind))return;
 shot->sourceMelonButterP41=d->sourceButterP41;
 if(RandRangeInt(0,99)<d->sourceAttributeCount41)d->sourceAttack41.countdown=.2f;
 if(d->sourceStarUp41){shot->sourceBulletStatus41=9;shot->sourceProjectileScale41*=2;}
 if(RandRangeInt(0,99)<d->sourceAttributeCount41)UltimateMelon914Extra41(p); // TravelChallenge12 is false in the supported ordinary world.
}
bool UltimateMelon914Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{if(event!=FusionSourceGraph313Event::PlantAnimShoot41)return false;Projectile*q=nullptr;return InvokeNativeSourceUltimateMelon914_41(p,true,q);}
}
bool IsNativeSourceUltimateMelon914_41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&SourceUltimateMelon914Kind41(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool CanInvokeNativeSourceUltimateMelon914_41(const Plant*p)
{return IsNativeSourceUltimateMelon914_41(p)&&GetNativePlantData(p)->sourceAttack41.timeline.ready&&UltimateMelon914Bindings41(const_cast<Plant*>(p));}
bool InvokeNativeSourceUltimateMelon914_41(Plant*p,bool anim,Projectile*&q)
{
 q=nullptr;if(!CanInvokeNativeSourceUltimateMelon914_41(p))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 if(anim&&!DispatchNativeSourcePlantOnShoot41(p,true))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;
 q=Thrower41One(p,p->mRow,0,false,0,true);return true;
}
bool InitializeNativeSourceUltimateMelon914_41(Plant*p)
{
 if(!UltimateMelon914Bindings41(p))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(d->kind);if(!def)return false;
 const float speed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const float initial=def->attackIntervalSeconds*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,initial))return false;d=GetNativePlantData(p);
 d->animationSpeed=speed;d->sourceAttributeCount41=42;d->idleSeconds=0;d->shootSeconds=-1;d->batchShotCount=0;
 auto&t=d->sourceAttack41.timeline;t={};t.ready=true;t.phase=FindSourceUltimateMelon914Profile41(d->kind)->phases[0];
 d->sourceAttack41.countdown=0; // Actual inherited SuperMelon.Start, after factory RNG/OnCreate.
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool UpdateNativeSourceUltimateMelon914_41(Plant*p)
{
 if(!IsNativeSourceUltimateMelon914_41(p))return false;if(!Host(p)||p->mDead)return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter||!d->sourceAttack41.timeline.ready)return true;
 if(!StepNativeSourceAttack41(p,.01f,1,false))return true;
 const bool active=p->mIsOnBoard&&!p->mIsAsleep&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE&&!NativePlantDisabled363(p);
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(active){
  if(!(p->mBoard->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;
   if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
   if(direct){Projectile*q=nullptr;if(!InvokeNativeSourceUltimateMelon914_41(p,true,q))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);}
   if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
  auto&s=d->sourceAttack41;s.countdown-=.01f*(1.f+s.speedAdder);
  if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);if(Thrower8Enemy41(p,p->mRow))s.timeline.shootQueued=true;}
 }
 d->idleSeconds+=.01f*d->animationSpeed;
 (void)AdvanceNativeSourcePlantGraph41(key,*FindSourceUltimateMelon914Profile41(d->kind),.01f,false,UltimateMelon914Event41);return true;
}
bool GetNativeSourceUltimateMelon914Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!IsNativeSourceUltimateMelon914_41(p))return false;const auto*d=GetNativePlantData(p);const auto&profile=*FindSourceUltimateMelon914Profile41(d->kind);const auto&t=d->sourceAttack41.timeline;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,false))return false;FusionSourceGraph313Parameters input;
 if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&time){const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=clip.nativeTrack;
  const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));time=rate>0?float((double(loops)*clip.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
