// UltimateWinterMelon957: actual Shooter inheritance and its own Animator.
namespace {
using Winter957Phase=SourceWinterMelon957Phase;
bool Winter957(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==957&&FusionUsesSource41Plant(957);}
bool Winter957World(const Board*b)
{
 const auto*c=GetNativeContext(b);
 return NativeSourceDamage41WorldSupported(b)&&c&&c->sourceCampaign41Enabled&&
  c->sourceCampaign41Key.mode==0&&!c->adventureTeardown;
}
bool Winter957Active(Plant*p)
{return Winter957(p)&&Host(p)&&!p->mDead&&p->mIsOnBoard&&!p->mIsAsleep&&!p->mSquished&&
 p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE&&!NativePlantDisabled363(p)&&Winter957World(p->mBoard);}
bool Winter957Candidate(Plant*p,Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);const int status=z?GetNativeFusionZombieStatus(z):-1;
 // Actual CheckZombie adds no HP/collider/forward-X restriction.
 return z&&d&&!z->mDead&&!z->mNetGhost&&z->mBoard==p->mBoard&&z->mRow==p->mRow&&
  !z->mMindControlled&&!d->beforeDying&&status!=1&&GeneratedKernel41GroundStatus(status);
}
bool Winter957Shootable(Plant*p,bool&answer)
{
 float px=0,py=0;if(!GetNativeSourcePlantNodePoint(p,"",px,py))return false;
 const double vision=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(uint32_t uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||z->mDead)continue;
  // Inherited SearchUniqueZombie4D2790 has the same ordinary tail as1425:
  // no beforeDying test. This is separate from957's private CheckZombie.
  float x=0,y=0;if(z->mRow==p->mRow&&Source1425SearchTarget41(GetNativeFusionZombieStatus(z),z->mMindControlled)&&
   GetNativeSourceZombie269NodePoint(z,"",x,y)&&px<x&&x<vision){answer=true;return true;}
  if((d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21){answer=true;return true;}
 }
 answer=NativeGoldMagnet269CanTrigger(p);return true;
}
Zombie* Winter957Nearest(Plant*p,float mx,float my)
{
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 Zombie*nearest=nullptr;float best=(std::numeric_limits<float>::max)();
 const double pixelsY=GetNativeFusionPixelsY(p->mBoard);
 for(uint32_t uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);float x=0,y=0;
  if(!Winter957Candidate(p,z)||!GetNativeSourceZombie269NodePoint(z,"",x,y))continue;
  const float dx=float((x-mx)/kFusionBasePixelsX),dy=float((y-my)/pixelsY),distance=std::sqrt(dx*dx+dy*dy);
  if(distance<best){best=distance;nearest=z;}
 }
 return nearest;
}
bool Winter957TargetPoint(Zombie*z,float&x,float&y)
{
 const auto*c=GetNativeContext(z->mBoard);if(!c||!c->zombieVisuals)return false;
 std::array<MiasmaPoint41,8> polygon{};uint8_t count=0;bool enabled=false;
 // ColliderPosition reads bounds, even while the actual collider is disabled.
 if(!c->zombieVisuals->MiasmaRootCollider41(z,polygon,count,enabled,true)||!count)return false;
 float minimumX=polygon[0].x,maximumX=minimumX; y=polygon[0].y;
 for(uint8_t n=1;n<count;++n){minimumX=(std::min)(minimumX,float(polygon[n].x));maximumX=(std::max)(maximumX,float(polygon[n].x));y=(std::min)(y,float(polygon[n].y));}
 x=(minimumX+maximumX)*.5f;return true;
}
bool Winter957Relay(Plant*p,NativePlant41Key&relay,bool&found)
{
 found=false;
 // Source scans complete cells, not the native DataArray or nearest relay.
 for(int col=p->mPlantCol;col<p->mBoard->GetColumnCount();++col){
  std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,col,p->mRow,cell))return false;
  for(const auto&key:cell){NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts))continue;
   if(key.kind==1128||key.kind==916){relay=key;found=true;return true;}
  }
 }
 return true;
}
bool Winter957Shoot1(Plant*p)
{
 if(!Winter957Active(p))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 float mx=0,my=0,groundX=0,groundY=0;
 if(!GetNativeSourcePlantNodePoint(p,"WinterMelon",mx,my)||!p->GetShadowCenter(groundX,groundY))return false;
 auto*z=Winter957Nearest(p,mx,my);if(!z)return true; // Actual override returns null, including after a shot.
 NativePlant41Key relay;bool redirected=false;if(!Winter957Relay(p,relay,redirected))return false;
 FusionLobberPoint target{},velocity{};uint32_t relayUid=0;
 if(redirected){NativePlant41Facts f;if(!TryReadNativePlant41(relay,f)||f.dead||!f.rootBoardPointAvailable)return false;
  target={f.rootBoardX,f.rootBoardY-.75*GetNativeFusionPixelsY(p->mBoard)};relayUid=relay.fullUid;
 }else{float x=0,y=0,vx=0,vy=0;
  if(!Winter957TargetPoint(z,x,y)||!QueryNativeSourceZombieKinematics41(z,vx,vy))return false;
  target={x,y};velocity={vx,vy};
 }
 FusionLobberLaunch launch;
 // Source CalculateProjectileWithSpeed flightTime=1; it writes velocities
 // only. No Thrower near-spawn relocation and no1.5s aim sample are involved.
 if(!TryMakeFusionLobberVelocityLaunch({mx,my},target,velocity,1,nullptr,launch,GetNativeFusionPixelsY(p->mBoard)))return false;
 int damage=0;if(!GetNativeSourceAttackDamage41(p,damage)||damage<0||damage>(std::numeric_limits<int>::max)()/4)return false;
 const bool sputter=FusionSource41LobberMelonEnhanced(957,GetNativeDefenderPotKind(p));
 auto*q=EmitNativeSourceWinterMelon176_41(p->mBoard,p->mRow,groundY,launch,damage,957,.4f,sputter,p);
 if(!q)return false;
 if(relayUid)GetNativeContext(p->mBoard)->lobberPlantTargets[p->mBoard->mProjectiles.DataArrayGetID(q)]=relayUid;
 LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 // The ordinary source prefab's attributeFloat(+170) is0; raised RogueShooting
 // writers and their ExtraShoot branch remain outside Winter957World.
 return true;
}
bool Winter957AnimShoot(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p||!Winter957Active(p))return false;
 auto*d=GetNativePlantData(p);auto next=d->sourceWinterMelon95741.parent;SourceShooterParent41Plan plan;
 // Ordinary raw mode0 short-circuits CheckTalent43; Travel2004 is absent.
 if(!TrySourceShooterParent41(next,false,false,false,true,plan)||
    (plan.event5&&!NativeSourcePlantShootEvent5Bindings41(p->mBoard)))return false;
 d->sourceWinterMelon95741.parent=next;
 if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;
 p=ResolveNativeAttributePlant41(key);if(!p)return true;
 return !plan.shoot1||Winter957Shoot1(p);
}
bool Winter957AnimSummon(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return false;const auto*d=GetNativePlantData(p);
 const bool sputter=FusionSource41LobberMelonEnhanced(957,GetNativeDefenderPotKind(p));
 if(!SetNativeSourceWinterCloud41(key,sputter,uint8_t(d->batchBagCount)))return false;
 p=ResolveNativeAttributePlant41(key);if(!p)return true;
 auto*now=GetNativePlantData(p);now->sourceAttributeCount41=GeneratedLobber41Signed(uint32_t(now->sourceAttributeCount41)-30U);
 UpdateNativeSourceWinterMelonStage41(p);return true;
}
void Winter957Blend(SourceWinterMelon957State&s,Winter957Phase next,float duration)
{
 s.outgoing=s.phase;s.outgoingSeconds=s.seconds;s.blending=true;s.fadeElapsed=0;s.fadeDuration=duration;
 s.phase=next;s.seconds=0;
}
bool Winter957Transition(SourceWinterMelon957State&s)
{
 if(s.blending)return false;
 if(s.summonQueued){s.summonQueued=false;Winter957Blend(s,Winter957Phase::Summon,.25f);return true;}
 if(s.phase==Winter957Phase::Idle&&s.shooting){Winter957Blend(s,Winter957Phase::Preshoot,.25f);return true;}
 // This exit transition precedes shooting=false in the actual controller.
 if(s.phase==Winter957Phase::Preshoot&&s.seconds>=.6666667f){Winter957Blend(s,Winter957Phase::Shooting,.02f);return true;}
 if((s.phase==Winter957Phase::Preshoot||s.phase==Winter957Phase::Shooting)&&!s.shooting){Winter957Blend(s,Winter957Phase::Idle,.25f);return true;}
 if(s.phase==Winter957Phase::Summon&&s.seconds>=6){Winter957Blend(s,Winter957Phase::Idle,.25f);return true;}
 return false;
}
float Winter957Advance(Winter957Phase phase,float before,float delta)
{
 const float end=before+delta,duration=SourceWinterMelon957Duration(phase);
 return phase==Winter957Phase::Idle||phase==Winter957Phase::Shooting?(end>=duration?end-duration:end):(std::min)(end,duration);
}
bool Winter957Events(const NativePlant41Key&key,Winter957Phase phase,float before,float delta)
{
 const float after=before+delta;
 if(phase==Winter957Phase::Summon)return before<1&&after>=1?Winter957AnimSummon(key):true;
 if(phase!=Winter957Phase::Shooting)return true;
 constexpr float events[]={.33333334f,.6666667f,1.f,1.3333334f,1.6666666f,2.f};
 for(float marker:events){
  if(before<marker&&after>=marker&&!Winter957AnimShoot(key))return false;
  if(after>2&&after-2>=marker&&!Winter957AnimShoot(key))return false;
 }
 return true;
}
bool Winter957Animator(const NativePlant41Key&key)
{
 float remaining=.01f;
 // Each segment ends at a real clip exit or an existing fixed-duration fade.
 while(remaining>0){auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);auto&s=d->sourceWinterMelon95741;
  Winter957Transition(s);float dt=remaining;bool clipExit=false;
  if(s.blending)dt=(std::min)(dt,s.fadeDuration-s.fadeElapsed);
  else if(s.phase==Winter957Phase::Preshoot||s.phase==Winter957Phase::Summon){
   const float until=(SourceWinterMelon957Duration(s.phase)-s.seconds)/d->animationSpeed;
   clipExit=until<=dt;dt=(std::min)(dt,until);
  }
  if(dt<=0)return false;
  const auto phase=s.phase,outgoing=s.outgoing;const bool blend=s.blending;
  const float before=s.seconds,oldOutgoing=s.outgoingSeconds,clipDelta=dt*d->animationSpeed;
  s.seconds=clipExit?SourceWinterMelon957Duration(phase):Winter957Advance(phase,before,clipDelta);
  if(blend){s.outgoingSeconds=Winter957Advance(outgoing,oldOutgoing,clipDelta);s.fadeElapsed=(std::min)(s.fadeDuration,s.fadeElapsed+dt);}
  remaining=(std::max)(0.f,remaining-dt);
  if(!Winter957Events(key,phase,before,clipDelta))return false;
  if(blend&&!Winter957Events(key,outgoing,oldOutgoing,clipDelta))return false;
  p=ResolveNativeAttributePlant41(key);if(!p)return true;auto&now=GetNativePlantData(p)->sourceWinterMelon95741;
  if(now.blending&&now.fadeElapsed>=now.fadeDuration){
   // UlimateWinterMelon_summonEnd runs on actual OnStateExit, after the fade.
   if(now.outgoing==Winter957Phase::Summon)now.summoning=false;
   now.blending=false;now.outgoing=Winter957Phase::Idle;now.outgoingSeconds=now.fadeElapsed=now.fadeDuration=0;
  }
 }
 return true;
}
}

bool InitializeNativeSourceWinterMelon95741(Plant*p)
{
 if(!Winter957(p)||!Host(p)||p->mDead||!Winter957World(p->mBoard)||
    !InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
 auto*d=GetNativePlantData(p);auto&s=d->sourceWinterMelon95741;s={};s.ready=true;TryInitializeSourceShooterParent41(s.parent);
 d->animationSpeed=RandRangeFloat(.9f,1.1f);s.countdown=.5f*RandRangeFloat(.2f,.8f);
 d->sourceAttributeCount41=0;d->batchMode=d->batchShotCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;
 d->shootSeconds=-1;d->idleSeconds=0;p->mLaunchCounter=p->mStateCountdown=p->mShootingCounter=p->mDoSpecialCountdown=0;
 p->mState=STATE_READY;p->SetSleeping(false);UpdateNativeSourceWinterMelonStage41(p);return true;
}
bool UpdateNativeSourceWinterMelon95741(Plant*p)
{
 if(!Winter957(p))return false;
 if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 auto*d=GetNativePlantData(p);if(!d->sourceWinterMelon95741.ready)return true;
 if(!StepNativeSourceAttack41(p,.01f,1.f,false)||!Winter957Active(p))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!(p->mBoard->mMainCounter&1)){
  auto next=d->sourceWinterMelon95741.parent;bool direct=false;
  if(!TryBeginSourceShooterFixed41(next,.02f,true,direct))return true;d->sourceWinterMelon95741.parent=next;
  if(direct&&!Winter957AnimShoot(key))return true;
  p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
  if(!TryFinishSourceShooterFixed41(d->sourceWinterMelon95741.parent,.02f,true))return true;
 }
 auto&s=d->sourceWinterMelon95741;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(s.countdown<0){s.countdown=.5f*RandRangeFloat(.95f,1.05f);bool shoot=false;
  if(!Winter957Shootable(p,shoot))return true;s.shooting=shoot;
 }
 (void)Winter957Animator(key);return true;
}
bool TryActivateNativeSourceWinterMelon95741(Plant*p)
{
 // The real Mouse caller does not ask Plant.Active. A trigger queued while
 // disabled waits for the same Animator to resume; it is not lost or executed.
 if(!Winter957(p)||!Host(p)||p->mDead||!p->mIsOnBoard||!NativeSourcePlantListed41(p)||
    !Winter957World(p->mBoard)||!CanApplyNativeFusionGameplay(p->mBoard)||
    !GetNativePlantData(p)->sourceWinterMelon95741.ready)return false;
 auto*d=GetNativePlantData(p);auto&s=d->sourceWinterMelon95741;
 // Exact free Mouse.LeftClickWithNothing -> TrySummon. No money or cooldown.
 if(HasNativeSourceWinterCloud41(p->mBoard)||s.summoning||d->sourceAttributeCount41<=50)return false;
 s.summoning=true;s.summonQueued=true;return true;
}

NativeSourceZombieKinematicsScope41::NativeSourceZombieKinematicsScope41(Zombie*z)
{
 if(!z||z->mDead||z->mNetGhost||!z->mApp||z->mApp->NetIsClient()||z->mApp->mBoard!=z->mBoard||!Winter957World(z->mBoard))return;
 const auto*d=GetNativeSourceZombieData(z);auto*c=GetNativeContext(z->mBoard);
 if(!d||!d->instanceToken||!c||!c->lifetimeSerial)return;
 // The native actor already owns this translation/altitude. Constant model
 // anchors cancel in the delta; avoid evaluating every NPC pose twice/tick.
 x=z->mPosX;y=z->mPosY-z->mAltitude;if(!std::isfinite(x)||!std::isfinite(y))return;
 app=z->mApp;board=z->mBoard;uid=board->mZombies.DataArrayGetID(z);token=d->instanceToken;epoch=c->epoch;lifetime=c->lifetimeSerial;
}
NativeSourceZombieKinematicsScope41::~NativeSourceZombieKinematicsScope41()
{
 if(!app||app->mBoard!=board)return;auto*c=GetNativeContext(board);
 if(!c||c->epoch!=epoch||c->lifetimeSerial!=lifetime||c->adventureTeardown)return;
 auto*z=board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
 if(!z||z->mDead||!d||d->instanceToken!=token)return;
 const float nx=z->mPosX,ny=z->mPosY-z->mAltitude;
 const float vx=(nx-x)*100.f,vy=(ny-y)*100.f;if(!std::isfinite(vx)||!std::isfinite(vy))return;
 c->sourceZombieKinematics41[uid]={token,vx,vy};
}
bool QueryNativeSourceZombieKinematics41(const Zombie*z,float&vx,float&vy)
{
 if(!z||z->mDead||z->mNetGhost||!z->mApp||z->mApp->NetIsClient()||z->mApp->mBoard!=z->mBoard||!Winter957World(z->mBoard))return false;
 const auto*d=GetNativeSourceZombieData(z);const auto*c=GetNativeContext(z->mBoard);if(!d||!c)return false;
 const auto found=c->sourceZombieKinematics41.find(z->mBoard->mZombies.DataArrayGetID(const_cast<Zombie*>(z)));
 if(found==c->sourceZombieKinematics41.end()){
  if(z->mZombieAge>1)return false;vx=vy=0;return true; // Fresh native NPC has not moved yet.
 }
 if(found->second.token!=d->instanceToken)return false;vx=found->second.velocityX;vy=found->second.velocityY;return true;
}
void RemoveNativeSourceZombieKinematics41(Zombie*z)
{if(z)if(auto*c=GetNativeContext(z->mBoard))c->sourceZombieKinematics41.erase(z->mBoard->mZombies.DataArrayGetID(z));}
