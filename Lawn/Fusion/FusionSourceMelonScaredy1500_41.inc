// Actual MelonScaredy1500 over the existing native Plant and real melon268.
namespace {
bool MelonScaredy1500Active41(const Plant*p)
{return p&&Host(p)&&!p->mDead&&p->mIsOnBoard&&!p->mIsAsleep&&!p->mSquished&&p->mPlantHealth>0&&
 p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE&&!NativePlantDisabled363(p)&&Winter957World(p->mBoard);}
bool MelonScaredy1500Bindings41(Plant*p)
{
 if(!IsNativeSourceMelonScaredy1500_41(p)||!Host(p)||p->mDead||!p->mIsOnBoard||!Winter957World(p->mBoard)||
  !NativeSourcePlantShootEvent5Bindings41(p->mBoard)||!PrepareNativeGeneratedLobber41(p->mBoard,268))return false;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y)||!GetNativeSourcePlantNodePoint(p,"ScaredyShroom_head",x,y))return false;
 for(uint16_t sound:{3,4,104,105})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
 return true;
}
bool MelonScaredy1500Near41(Plant*p,bool&nearby)
{
 nearby=false;auto*pumpkin=p->mBoard->GetPumpkinAt(p->mPlantCol,p->mRow);
 if(const auto*d=GetNativePlantData(pumpkin);d&&d->kind==1200)return true;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;Zombie*z=nullptr;
 const float py=float(GetNativeFusionPixelsY(p->mBoard));
 while(p->mBoard->IterateZombies(z)){const auto*d=GetNativeSourceZombieData(z);const int status=GetNativeFusionZombieStatus(z);
  if(!z||z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mMindControlled||d->beforeDying||d->health<=0||
   status==1||status==22||status==23||status==24||status==44)continue;
  std::array<MiasmaPoint41,8>points{};uint8_t count=0;bool enabled=false;
  if(!QueryNativeSourceRawRootCollider41(z,points,count,enabled))return false;if(!enabled||count<3)continue;
  std::array<SourceAttackPoint41,8> polygon{};for(uint8_t i=0;i<count;++i)polygon[i]={(points[i].x-x)/kFusionBasePixelsX,-(points[i].y-y)/py};
  bool hit=false;if(!TrySource1425NearBox41(0,0,polygon.data(),count,hit))return false;if(hit){nearby=true;return true;}
 }return true;
}
Zombie* MelonScaredy1500ChargedTarget41(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return nullptr;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 const float vision=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
 double best=(std::numeric_limits<float>::max)();Zombie*selected=nullptr;
 for(uint32_t uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!d||d->health<=0||z->mMindControlled||d->beforeDying||!FusionSource41ThrowerStatusAllowed(GetNativeFusionZombieStatus(z)))continue;
  std::array<MiasmaPoint41,8>points{};uint8_t count=0;bool enabled=false;
  if(!QueryNativeSourceRawRootCollider41(z,points,count,enabled)||!enabled)continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"",zx,zy)||zx>=vision)continue;
  const double dx=(zx-x)/kFusionBasePixelsX,dy=(zy-y)/GetNativeFusionPixelsY(p->mBoard),distance=dx*dx+dy*dy;
  if(distance<best){best=distance;selected=z;}
 }return selected; // Actual all-row search permits targets behind the shooter.
}
bool MelonScaredy1500SelfSpeed41(Plant*p,float value)
{
 auto& s=GetNativePlantData(p)->sourceAttack41;const float previous=s.selfSpeedPresent?s.selfSpeed:0;
 s.selfSpeedPresent=true;s.selfSpeed=value;s.speedAdder+=value-previous;s.attributeSpeed=1.f+s.speedAdder;
 return SourcePlantAttack41StateValid(s);
}
bool MelonScaredy1500Fixed41(Plant*p)
{
 if(!MelonScaredy1500Active41(p))return true;auto*d=GetNativePlantData(p);auto&s=d->sourceMelonScaredy1500_41;bool nearby=false;
 if(!MelonScaredy1500Near41(p,nearby))return false;
 if(!nearby){if(s.scared)s.chargedShotPending=true;}
 else if(!s.scared){if(!s.chargedShotPending)s.chargeTime=0;s.chargedShotPending=false;
  if(!MelonScaredy1500SelfSpeed41(p,0))return false;d->sourceAttack41.countdown=d->sourceAttack41.interval;
  d->sourceAttack41.timeline.shootQueued=d->sourceAttack41.timeline.shoot2Queued=false;}
 s.scared=nearby;s.chargeReady=s.chargedShotPending&&MelonScaredy1500ChargedTarget41(p)!=nullptr;
 if(s.scared)s.chargeTime=(std::min)(s.chargeTime+.02f,10.f);return true;
}
const char* MelonScaredy1500Current41(const NativePlantData&d)
{
 const auto&profile=*FindSourceMelonScaredy1500_41Profile(1500);const auto&t=d.sourceAttack41.timeline;
 const int i=SourcePlantGraph41Index(profile,t.blending?t.outgoing:t.phase);return i>=0?profile.graph->states[i].name:"";
}
int MelonScaredy1500Round41(float value)
{
 const double v=value,lo=std::floor(v),fraction=v-lo;
 const double rounded=fraction<.5?lo:fraction>.5?lo+1:std::fmod(lo,2.)==0?lo:lo+1;
 if(!std::isfinite(rounded)||rounded<-2147483648.||rounded>=2147483648.)return (std::numeric_limits<int>::min)();return int(rounded);
}
Projectile* MelonScaredy1500Shoot1_41(Plant*p)
{
 if(!MelonScaredy1500Active41(p))return nullptr;auto*d=GetNativePlantData(p);auto&s=d->sourceMelonScaredy1500_41;
 if(s.scared||(!s.releasingCharge&&(s.chargedShotPending||std::string_view(MelonScaredy1500Current41(*d))=="chargedshoot")))return nullptr;
 auto*z=s.chargedShotPending?MelonScaredy1500ChargedTarget41(p):Thrower8Enemy41(p,p->mRow);if(!z)return nullptr;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return nullptr;
 float x=0,y=0;std::array<float,6>head{};if(!GetNativeSourcePlantNodeTransform(p,"ScaredyShroom_head",head))return nullptr;x=head[4];y=head[5];
 const float pixels=GetNativeSourcePixelsPerWorldUnit();SourcePultSprite41 sprite;
 sprite.x=std::hypot(head[0],head[1])/pixels/.4f;sprite.y=std::hypot(head[2],head[3])/pixels/.4f;sprite.angle=std::atan2(-head[1],head[0]);
 if(!SourcePultSpriteValid41(268,true,sprite))return nullptr;
 const bool charged=s.chargedShotPending;const int row=charged?z->mRow:p->mRow;
 NativePlant41Key relay;bool redirected=false;if(!charged&&!Thrower8Relay41(p,row,x,relay,redirected))return nullptr;
 FusionLobberLaunch launch;uint32_t relayUid=0;
 if(redirected){NativePlant41Facts f;if(!TryReadNativePlant41(relay,f)||!f.rootBoardPointAvailable||
  !TryMakeFusionLobberVelocityLaunch({x,y},{f.rootBoardX,f.rootBoardY-.75*GetNativeFusionPixelsY(p->mBoard)},{},1.5f,nullptr,launch,GetNativeFusionPixelsY(p->mBoard)))return nullptr;relayUid=relay.fullUid;
 }else if(!MakeNativeSourceLobberThrowTo41(p->mBoard,x,y,z,1.5f,launch))return nullptr;
 int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return nullptr;
 if(charged){const float fraction=(std::clamp)(s.chargeTime/(std::max)(.01f,10.f),0.f,1.f);
  const float multiplier=(std::max)(1.f,(1800.f/80.f)*fraction);raw=MelonScaredy1500Round41(multiplier*float(raw));}
 float sx=0,sy=0;if(!p->GetShadowCenter(sx,sy))return nullptr;
 const float baseline=sy+float(p->mBoard->GridToPixelY(p->mPlantCol,row)-p->mBoard->GridToPixelY(p->mPlantCol,p->mRow));
 auto*q=EmitLobberChild(p->mBoard,row,baseline,launch,268,raw,d->sourceMelonSputter41,0,true,1500,p,.4f,false,0,0,&sprite);if(!q)return nullptr;
 SourceThrowerChild41Ref child(q);p=ResolveNativeAttributePlant41(key);if(!p)return child.Get();d=GetNativePlantData(p);q->mTargetZombieID=redirected?ZombieID::ZOMBIEID_NULL:p->mBoard->ZombieGetID(z);
 if(relayUid)GetNativeContext(p->mBoard)->lobberPlantTargets[p->mBoard->mProjectiles.DataArrayGetID(q)]=relayUid;
 if(charged){s.chargedShotPending=false;s.chargeReady=false;d->sourceAttack41.countdown=d->sourceAttack41.interval;s.chargeTime=0;}
 else {const float previous=d->sourceAttack41.selfSpeedPresent?d->sourceAttack41.selfSpeed:0;
  if(!MelonScaredy1500SelfSpeed41(p,(std::min)((std::max)(0.f,.1f)+previous,(std::max)(0.f,2.f))))return child.Get();}
 (void)Thrower8PumpkinMelon41(p,row,x,y,baseline,*FindSourceThrowerEmission41(32),d->sourceMelonSputter41);
 if((p=ResolveNativeAttributePlant41(key)))LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1.f);return child.Get();
}
bool MelonScaredy1500Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 if(event==FusionSourceGraph313Event::PlantAnimShoot41){Projectile*q=nullptr;return InvokeNativeSourceMelonScaredy1500_41(p,true,q);}
 if(event!=FusionSourceGraph313Event::PlantAnimReleaseCharge41)return false;
 auto*d=GetNativePlantData(p);auto&s=d->sourceMelonScaredy1500_41;
 if(!MelonScaredy1500Active41(p)||s.scared||!s.chargedShotPending||std::string_view(MelonScaredy1500Current41(*d))!="chargedshoot"||!MelonScaredy1500ChargedTarget41(p))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;s.releasingCharge=true;Projectile*q=nullptr;
 const bool ok=InvokeNativeSourceMelonScaredy1500_41(p,true,q);
 if((p=ResolveNativeAttributePlant41(key)))GetNativePlantData(p)->sourceMelonScaredy1500_41.releasingCharge=false;return ok;
}
}
bool IsNativeSourceMelonScaredy1500_41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1500&&FusionUsesSource41Plant(1500);}
bool CanInvokeNativeSourceMelonScaredy1500_41(const Plant*p)
{return IsNativeSourceMelonScaredy1500_41(p)&&GetNativePlantData(p)->sourceAttack41.timeline.ready&&MelonScaredy1500Bindings41(const_cast<Plant*>(p));}
bool InvokeNativeSourceMelonScaredy1500_41(Plant*p,bool anim,Projectile*&q)
{
 q=nullptr;if(!CanInvokeNativeSourceMelonScaredy1500_41(p))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 if(anim&&!DispatchNativeSourcePlantOnShoot41(p,true))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;
 q=MelonScaredy1500Shoot1_41(p);return true;
}
bool InitializeNativeSourceMelonScaredy1500_41(Plant*p)
{
 if(!MelonScaredy1500Bindings41(p))return false;auto*d=GetNativePlantData(p);
 const float origin=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const float countdown=3.f*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,countdown))return false;d=GetNativePlantData(p);d->animationSpeed=origin;
 d->sourceMelonScaredy1500_41={};d->batchShotCount=0;auto&t=d->sourceAttack41.timeline;t={};t.ready=true;
 const auto&profile=*FindSourceMelonScaredy1500_41Profile(1500);t.phase=profile.phases[profile.graph->layers[0].defaultState];
 if(!TryInitializeSourceShooterParent41(d->sourceAttack41.parent))return false;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool ReadNativeSourceMelonScaredy1500Graph41(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!IsNativeSourceMelonScaredy1500_41(p))return false;
 input.plantNearZombie1500_41=d->sourceMelonScaredy1500_41.scared;input.plantChargeReady1500_41=d->sourceMelonScaredy1500_41.chargeReady;
 input.plantShootSpeed41=d->sourceAttack41.shootSpeedWritten?d->sourceAttack41.shootSpeed:1.f;return true;}
bool ConsumeNativeSourceMelonScaredy1500Graph41(Plant*p,FusionSourceGraph313TriggerMask){return IsNativeSourceMelonScaredy1500_41(p);}
bool UpdateNativeSourceMelonScaredy1500_41(Plant*p)
{
 if(!IsNativeSourceMelonScaredy1500_41(p))return false;if(!Host(p)||p->mDead)return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter||!d->sourceAttack41.timeline.ready)return true;
 if(!StepNativeSourceAttack41(p,.01f,1.f,false)||!MelonScaredy1500Active41(p)||!MelonScaredy1500Bindings41(p))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!(p->mBoard->mMainCounter&1)&&!MelonScaredy1500Fixed41(p))return true;
 auto&s=d->sourceAttack41;auto&own=d->sourceMelonScaredy1500_41;
 if(!own.scared){s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
  if(s.countdown<0&&!s.timeline.blending&&std::string_view(MelonScaredy1500Current41(*d))=="idle"){
   auto*z=own.chargedShotPending?MelonScaredy1500ChargedTarget41(p):Thrower8Enemy41(p,p->mRow);
   if(z){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);
    if(own.chargedShotPending)s.timeline.shoot2Queued=true;
    else{const float divisor=(std::max)(.01f,1.f+s.speedAdder),deadline=(std::max)(.04f,s.countdown/divisor-.06f);
     s.shootSpeedWritten=true;s.shootSpeed=(std::max)(d->animationSpeed,.5f/deadline);s.timeline.shootQueued=true;}
   }
  }
 }
 d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,*FindSourceMelonScaredy1500_41Profile(1500),.01f,true,MelonScaredy1500Event41);return true;
}
bool GetNativeSourceMelonScaredy1500Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!IsNativeSourceMelonScaredy1500_41(p))return false;const auto*d=GetNativePlantData(p);const auto&profile=*FindSourceMelonScaredy1500_41Profile(1500);const auto&t=d->sourceAttack41.timeline;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,true))return false;FusionSourceGraph313Parameters input;
 if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&time){const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=clip.nativeTrack;
  const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));time=rate>0?float((double(loops)*clip.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
