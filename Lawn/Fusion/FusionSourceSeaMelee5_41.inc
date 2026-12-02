// Actual Swordshroom42 / children and PassionFruit235 finite controllers.
namespace {
bool SeaMelee5Plant41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&FindSourceSeaMelee5_41Profile(d->kind);}
bool SeaMelee5Sword41(uint16_t kind){return kind==42||kind==1467||kind==1469;}
const char*SeaMelee5Muzzle41(uint16_t kind){return kind==235?"0/3/4":"Shadow";}
bool SeaMelee5Bindings41(Plant*p)
{
 if(!SeaMelee5Plant41(p)||!Host(p)||p->mDead||!p->mIsOnBoard||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 const auto kind=GetNativePlantData(p)->kind;float x=0,y=0;
 return GetNativeSourcePlantNodePoint(p,"",x,y)&&GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&GetNativeSourcePlantNodePoint(p,SeaMelee5Muzzle41(kind),x,y)&&
  (kind!=235||EnsureNativeProjectileVisuals(p->mBoard,130)&&EnsureNativeProjectileVisuals(p->mBoard,131));
}
Projectile*SeaMelee5Shoot41(Plant*p,bool secondary,bool super=false)
{
 if(!SeaMelee5Bindings41(p))return nullptr;Shooter33Owner41 owner(p);const auto kind=GetNativePlantData(p)->kind;
 if(SeaMelee5Sword41(kind)){(void)Sword42Strike41(p,secondary);return nullptr;}
 float x=0,y=0;int raw=0;if(!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,SeaMelee5Muzzle41(kind),x,y))return nullptr;
 auto*q=CreateSeaMelee5Projectile41(p,super?131:130,raw,x+.1f*float(kFusionBasePixelsX),y);
 if(q&&owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return q;
}
bool SeaMelee5AnimShoot41(Plant*p,Projectile*&returned,bool secondary=false)
{
 returned=nullptr;if(!SeaMelee5Bindings41(p))return false;Shooter33Owner41 owner(p);auto parent=GetNativePlantData(p)->sourceAttack41.parent;SourceShooterParent41Plan plan;
 if(!TrySourceShooterParent41(parent,false,false,false,true,plan))return false;GetNativePlantData(p)->sourceAttack41.parent=parent;
 if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;if((p=owner.P()))returned=SeaMelee5Shoot41(p,secondary);return true;
}
bool SeaMelee5Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 Projectile*q=nullptr;switch(event){
 case FusionSourceGraph313Event::PlantShoot1_41:(void)SeaMelee5Shoot41(p,false);return true;
 case FusionSourceGraph313Event::PlantShoot2_41:(void)SeaMelee5Shoot41(p,true);return true;
 case FusionSourceGraph313Event::PlantAnimShoot41:return SeaMelee5AnimShoot41(p,q);
 case FusionSourceGraph313Event::PlantAnimSuperShoot41:(void)SeaMelee5Shoot41(p,false,true);return true;
 default:return false;}
}
bool InitializeSeaMelee5_41(Plant*p)
{
 if(!SeaMelee5Bindings41(p))return false;auto*d=GetNativePlantData(p);const auto kind=d->kind;
 const float speed=RandRangeFloat(.9f,1.1f),interval=kind==235?3.f:1.5f;
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,interval*RandRangeFloat(.95f,1.05f)))return false;
 d=GetNativePlantData(p);auto&t=d->sourceAttack41.timeline;t.ready=true;t.phase=SourceAttackPhase41::ShooterEmpty;
 //1467 has no shoot2 parameter: inherited Sword.Start's SetTrigger is a Unity no-op.
 t.shoot2Queued=kind==42||kind==1469;d->animationSpeed=speed;d->idleSeconds=0;d->shootSeconds=-1;d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=0;d->sourceAttributeCount41=0;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool SeaMelee5Shootable41(Plant*p)
{
 if(!SeaMelee5Sword41(GetNativePlantData(p)->kind))return Shooter33BaseShootable41(p);
 if(Sword42Search41(p))return true;std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(z&&!z->mDead&&d&&(d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;}
 return NativeGoldMagnet269CanTrigger(p);
}
bool UpdateSeaMelee5_41(Plant*p)
{
 if(!SeaMelee5Plant41(p))return false;if(!Host(p)||p->mDead)return true;auto*d=GetNativePlantData(p);const auto kind=d->kind;
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter)return true;
 const bool active=SeaMelee5Bindings41(p)&&!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p);
 if(!StepNativeSourceAttack41(p,.01f,1.f,false)||!active)return true;Shooter33Owner41 owner(p);
 if(!(p->mBoard->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;
  if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!SeaMelee5AnimShoot41(p,q))return true;}p=owner.P();if(!p)return true;d=GetNativePlantData(p);
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 d->sourceAttack41.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(d->sourceAttack41.countdown<0){d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);
  if(SeaMelee5Shootable41(p))d->sourceAttack41.timeline.shootQueued=true;}
 d->idleSeconds+=.01f*d->animationSpeed;
 (void)AdvanceNativeSourcePlantGraph41(owner.key,*FindSourceSeaMelee5_41Profile(kind),.01f,kind!=1467,SeaMelee5Event41);return true;
}
}
bool IsNativeSourceSeaMelee5Plant41(const Plant*p){return SeaMelee5Plant41(p);}
bool RestoreNativeSourceSeaMelee5Clock41(Plant*p)
{if(!SeaMelee5Plant41(p)||!Host(p)||p->mDead)return false;auto&s=GetNativePlantData(p)->sourceAttack41;s.countdown=s.interval;return true;}
bool InvokeNativeSourcePassionFruit235Super41(Plant*p,Projectile*&returned)
{returned=nullptr;if(!SeaMelee5Bindings41(p)||GetNativePlantData(p)->kind!=235)return false;returned=SeaMelee5Shoot41(p,false,true);return true;}
bool GetNativeSourceSeaMelee5Pose41(const Plant*p,unsigned layer,SourceAttackTimelinePose41&out,bool&additive,float&weight)
{
 const auto*d=GetNativePlantData(p);if(!d||!SeaMelee5Plant41(p)||layer)return false;
 const auto&profile=*FindSourceSeaMelee5_41Profile(d->kind);const auto&t=d->sourceAttack41.timeline;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,d->kind!=1467))return false;
 FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&time){const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=clip.nullMotion?nullptr:clip.nativeTrack;
  const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));time=state&&rate>0?float((double(loops)*clip.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);additive=profile.additive;weight=1;
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
NativeSourceSeaFeed41Result FeedNativeSourceSeaCell41(Board*b,int col,int row)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourcePlantDamage41WorldSupported(b))return NativeSourceSeaFeed41Result::Refused;
 if(col<0||row<0||col>=b->GetColumnCount()||row>=GetNativeFusionRowCount(b))return NativeSourceSeaFeed41Result::None;
 std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(b,col,row,cell))return NativeSourceSeaFeed41Result::Refused;
 for(auto key:cell){auto*p=ResolveNativeAttributePlant41(key);const auto*d=GetNativePlantData(p);if(!p||!d)continue;bool done=false;
  switch(d->kind){
  case 1291:done=FeedNativeSourceSeaFume41(p);break;
  case 1294:if(d->sourceScaredy41.empowered)continue;done=FeedNativeSourceScaredySea41(p);break;
  case 1297:case 1305:done=FeedNativeSourceSeaFed41(p);break;
  case 1334:done=RecoverNativeSourcePlantTyped41(p,p->mPlantMaxHealth/3,0);break;
  // These two actual classes are not Source41-admitted in this increment.
  // Their forthcoming genuine Eat handlers must be linked on admission.
  case 960:case 1303:return NativeSourceSeaFeed41Result::Refused;
  default:continue;}
  return done?NativeSourceSeaFeed41Result::Matched:NativeSourceSeaFeed41Result::Refused;
 }
 return NativeSourceSeaFeed41Result::None;
}
