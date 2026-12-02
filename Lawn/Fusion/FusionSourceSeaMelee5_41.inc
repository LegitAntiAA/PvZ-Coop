// Actual Swordshroom42 / children and PassionFruit235 finite controllers.
namespace {
bool SeaMelee5Plant41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&FindSourceSeaMelee5_41Profile(d->kind);}
bool SeaMelee5Sword41(uint16_t kind){return kind==42||kind==1467||kind==1469;}
const char*SeaMelee5Muzzle41(uint16_t kind,bool second=false)
{return kind==235?"0/3/4":kind==960?(second?"head/ss2_1":"body/month2top "):"Shadow";}
bool SeaMelee5Bindings41(Plant*p)
{
 if(!SeaMelee5Plant41(p)||!Host(p)||p->mDead||!p->mIsOnBoard||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 const auto kind=GetNativePlantData(p)->kind;float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"",x,y)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||!GetNativeSourcePlantNodePoint(p,SeaMelee5Muzzle41(kind),x,y))return false;
 return kind==235?EnsureNativeProjectileVisuals(p->mBoard,130)&&EnsureNativeProjectileVisuals(p->mBoard,131):kind!=960||
  GetNativeSourcePlantNodePoint(p,SeaMelee5Muzzle41(kind,true),x,y)&&GetNativeSourcePlantNodePoint(p,"ssss2_1",x,y)&&EnsureNativeProjectileVisuals(p->mBoard,182);
}
bool SeaMelee5AssignAttribute41(Plant*p,float seconds)
{auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;if(!c||!TryAssignSourceAttributeCountdown41(*c,seconds,next))return false;*c=next;return true;}
bool Sea960Stem41(const Plant*p,float&x,float&y)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=960)return false;const auto&s=d->sourceSea960_41;
 if(!s.stemWritten)return GetNativeSourcePlantNodePoint(p,"ssss2_1",x,y);
 std::array<float,6> m{};if(!GetNativeSourcePlantNodeTransform(p,"",m))return false;
 x=m[0]*s.stemLocalX+m[2]*s.stemLocalY+m[4];y=m[1]*s.stemLocalX+m[3]*s.stemLocalY+m[5];return std::isfinite(x)&&std::isfinite(y);
}
bool Sea960SetStem41(Plant*p,float x,float y,int row)
{
 std::array<float,6> m{};if(!GetNativeSourcePlantNodeTransform(p,"",m))return false;
 const double det=double(m[0])*m[3]-double(m[1])*m[2];if(!std::isfinite(det)||std::abs(det)<1e-12)return false;
 const double dx=x-m[4],dy=y-m[5],lx=(dx*m[3]-dy*m[2])/det,ly=(dy*m[0]-dx*m[1])/det;
 if(!std::isfinite(lx)||!std::isfinite(ly)||row<0||row>5)return false;auto&s=GetNativePlantData(p)->sourceSea960_41;
 s.stemWritten=true;s.stemLocalX=float(lx);s.stemLocalY=float(ly);s.stemSortingRow=uint8_t(row);s.knockbackQueued=true;return true;
}
bool Sea960Knock41(Plant*p)
{
 float x=0,y=0;if(!Sea960Stem41(p,x,y))return false;Shooter33Owner41 owner(p);std::vector<NativePoisonRecipient41> area;
 if(!SeaMelee5Circle41(p->mBoard,x,y,1.f,area))return false;
 for(const auto&ref:area){p=owner.P(false);auto*z=ResolveNativePoisonRecipient41(ref);if(!p)return true;
  if(!z||z->mDead||z->mRow!=p->mRow||!ShooterGroup41Land(GetNativeFusionZombieStatus(z)))continue;
  if(!CanApplyNativeSourceKnockBackAllocated41(ref,0))return false;
  (void)ApplyNativeSourceKnockBackAllocated41(ref,3.f,0);if(!owner.World())return true;
  if((z=ResolveNativePoisonRecipient41(ref))&&!z->mDead)(void)SetNativeSourceKelped41(z,15.f,false);
 }return true;
}
bool Sea960Attribute41(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p||key.kind!=960)return false;auto*d=GetNativePlantData(p);
 d->sourceAttack41.timeline.shoot2Queued=true;
 if(!SeaMelee5AssignAttribute41(p,d->sourceSea960_41.status==2?25.f:15.f))return false;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 const float py=float(GetNativeFusionPixelsY(key.board));x+=float(kFusionBasePixelsX);y-=py;
 const std::array<MiasmaPoint41,4> box={MiasmaPoint41{x-3.f*float(kFusionBasePixelsX),y-1.5f*py},MiasmaPoint41{x+3.f*float(kFusionBasePixelsX),y-1.5f*py},MiasmaPoint41{x+3.f*float(kFusionBasePixelsX),y+1.5f*py},MiasmaPoint41{x-3.f*float(kFusionBasePixelsX),y+1.5f*py}};
 const auto*c=GetNativeContext(key.board);if(!c||!c->zombieVisuals)return false;std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!zd||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mRow!=p->mRow||!ShooterGroup41Land(GetNativeFusionZombieStatus(z)))continue;
  std::array<MiasmaPoint41,8> v{};uint8_t n=0;bool enabled=false;
  if(!c->zombieVisuals->MiasmaRootCollider41(z,v,n,enabled,true))return false;
  if(!enabled||n<3||!SourceMine41PolygonsTouch({box.data(),box.size()},{v.data(),n}))continue;
  if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;return Sea960SetStem41(p,x,y,z->mRow);
 }return true;
}
bool Sea960Change41(Plant*p,uint16_t incoming,bool eat)
{
 if(!SeaMelee5Plant41(p)||GetNativePlantData(p)->kind!=960||!Host(p)||p->mDead)return false;Shooter33Owner41 owner(p);
 auto*d=GetNativePlantData(p);if(incoming==8||incoming==10||incoming==11){
  if(!RecoverNativeSourcePlantTyped41(p,1000,0))return false;p=owner.P();if(!p)return true;d=GetNativePlantData(p);d->sourceSea960_41.status=incoming==8?2:incoming==10?1:3;
 }else if(incoming==19)d->sourceSea960_41.status=0;
 if(eat){const auto*c=GetNativePlantData(p);if(c&&c->sourceAttribute41.remaining>1.5f&&!SeaMelee5AssignAttribute41(p,1.5f))return false;
  LawnNet::NetPlaySourceSound284(owner.key.app,62,.5f,1.f);return EatNativeSourceSea960_41(p,5);}
 return true;
}
Projectile*SeaMelee5Shoot41(Plant*p,bool secondary,bool super=false)
{
 if(!SeaMelee5Bindings41(p))return nullptr;Shooter33Owner41 owner(p);auto*d=GetNativePlantData(p);const auto kind=d->kind;
 if(SeaMelee5Sword41(kind)){(void)Sword42Strike41(p,secondary);return nullptr;}
 float x=0,y=0;int raw=0;if(!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,SeaMelee5Muzzle41(kind,secondary),x,y))return nullptr;
 if(kind==960&&secondary){float homeX=0,homeY=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",homeX,homeY))return nullptr;
  const uint8_t mode=d->sourceSea960_41.status;
  auto*q=CreateNativeSourceTentacle960_41(owner.key,mode,raw,x,y,homeX+2.f*float(kFusionBasePixelsX),homeY-2.f*float(GetNativeFusionPixelsY(p->mBoard)),p->mRow);
  if(q&&(mode==0||mode==2))if((p=owner.P()))(void)Sea960Change41(p,19,false);return nullptr;
 }
 if(kind==235)x+=.1f*float(kFusionBasePixelsX);
 auto*q=CreateSeaMelee5Projectile41(p,kind==235?(super?131:130):182,raw,x,y);
 if(q&&owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,kind==960?57:uint16_t(RandRangeInt(3,4)),.5f,1.f);
 return q;
}
bool SeaMelee5AnimShoot41(Plant*p,Projectile*&returned,bool secondary=false)
{
 returned=nullptr;if(!SeaMelee5Bindings41(p))return false;if(secondary){returned=SeaMelee5Shoot41(p,true);return true;}Shooter33Owner41 owner(p);auto parent=GetNativePlantData(p)->sourceAttack41.parent;SourceShooterParent41Plan plan;
 if(!TrySourceShooterParent41(parent,false,false,false,true,plan))return false;GetNativePlantData(p)->sourceAttack41.parent=parent;
 if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;if((p=owner.P()))returned=SeaMelee5Shoot41(p,secondary);return true;
}
bool SeaMelee5Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 Projectile*q=nullptr;switch(event){
 case FusionSourceGraph313Event::PlantShoot1_41:(void)SeaMelee5Shoot41(p,false);return true;
 case FusionSourceGraph313Event::PlantShoot2_41:(void)SeaMelee5Shoot41(p,true);return true;
 case FusionSourceGraph313Event::PlantAnimShoot41:return SeaMelee5AnimShoot41(p,q);
 case FusionSourceGraph313Event::PlantAnimShoot2_41:return SeaMelee5AnimShoot41(p,q,true);
 case FusionSourceGraph313Event::PlantAnimKnockBack41:return Sea960Knock41(p);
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
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;
 if(kind==960){auto&s=d->sourceSea960_41;s={};s.ready=true;s.shoot2.ready=s.knockback.ready=true;s.shoot2.phase=s.knockback.phase=SourceAttackPhase41::ShooterEmpty;
  d->sourceAttribute41.ready=true;return SeaMelee5AssignAttribute41(p,15.f);}
 return true;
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
 if(kind==960){(void)AdvanceNativeAttributeClock41(p,.01f,Sea960Attribute41);p=owner.P();if(!p)return true;d=GetNativePlantData(p);}
 d->idleSeconds+=.01f*d->animationSpeed;
 if(kind==960){const SourcePlantGraph41Profile*layers[]={FindSourceSeaMelee5_41Profile(960),&SourceSeaMelee5_41::g960sProfile,&SourceSeaMelee5_41::g960kProfile};const bool secondary[]={true,false,false};
  (void)AdvanceNativeSourcePlantGraphs41(owner.key,layers,3,.01f,secondary,SeaMelee5Event41);}
 else (void)AdvanceNativeSourcePlantGraph41(owner.key,*FindSourceSeaMelee5_41Profile(kind),.01f,kind!=1467,SeaMelee5Event41);return true;
}
}
bool ReadNativeSea960Shoot2State41(const Plant*p,SourceAttackTimeline41&t,uint32_t&e)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=960)return false;t=d->sourceSea960_41.shoot2;e=d->sourceSea960_41.shoot2Events;return true;}
bool WriteNativeSea960Shoot2State41(Plant*p,const SourceAttackTimeline41&t,uint32_t e)
{auto*d=GetNativePlantData(p);if(!d||d->kind!=960)return false;d->sourceSea960_41.shoot2=t;d->sourceSea960_41.shoot2Events=e;return true;}
bool ReadNativeSea960KnockState41(const Plant*p,SourceAttackTimeline41&t,uint32_t&e)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=960)return false;t=d->sourceSea960_41.knockback;e=d->sourceSea960_41.knockbackEvents;return true;}
bool WriteNativeSea960KnockState41(Plant*p,const SourceAttackTimeline41&t,uint32_t e)
{auto*d=GetNativePlantData(p);if(!d||d->kind!=960)return false;d->sourceSea960_41.knockback=t;d->sourceSea960_41.knockbackEvents=e;return true;}
bool ReadNativeSea960Shoot2Input41(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=960)return false;input.triggers= d->sourceAttack41.timeline.shoot2Queued?FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot2):0;return true;}
bool ReadNativeSea960KnockInput41(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=960)return false;input.triggers=d->sourceSea960_41.knockbackQueued?FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantKnockback41):0;return true;}
bool ConsumeNativeSea960KnockInput41(Plant*p,FusionSourceGraph313TriggerMask consumed)
{auto*d=GetNativePlantData(p);if(!d||d->kind!=960)return false;if(consumed&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantKnockback41))d->sourceSea960_41.knockbackQueued=false;return true;}
bool EatNativeSourceSea960_41(Plant*p,int count)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=960||!FusionUsesSource41Plant(960)||!Host(p)||p->mDead)return false;Shooter33Owner41 owner(p);
 const uint32_t bits=uint32_t(d->sourceAttributeCount41)+uint32_t(count);GetNativePlantData(p)->sourceAttributeCount41=bits&0x80000000u?int(int64_t(bits)-0x100000000LL):int(bits);
 if(d->sourceSea960_41.status!=1)return true;std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(p->mBoard,plants))return false;const int row=p->mRow;
 for(auto key:plants){p=owner.P(false);if(!p)return true;auto*q=ResolveNativeAttributePlant41(key);if(q&&q!=p&&q->mRow==row)(void)AddNativeSourcePlantShield41(q,300.f);}return true;
}
bool CanFeedNativeSourceSea960_41(const Plant*p,uint16_t incoming)
{const auto*d=GetNativePlantData(p);return p&&!p->mDead&&p->mIsOnBoard&&d&&d->kind==960&&FusionUsesSource41Plant(960)&&d->sourceSea960_41.ready&&(incoming==8||incoming==10||incoming==11);}
bool FeedNativeSourceSea960_41(Plant*p,uint16_t incoming)
{return CanFeedNativeSourceSea960_41(p,incoming)&&Sea960Change41(p,incoming,true);}
bool GetNativeSourceSea960DamageInput41(Plant*p,int&input,bool&skipBase)
{
 auto*d=GetNativePlantData(p);if(!d||d->kind!=960||!FusionUsesSource41Plant(960)||!Host(p)||!d->sourceSea960_41.ready)return false;
 skipBase=d->sourceAttributeCount41>0;if(skipBase){--d->sourceAttributeCount41;input=1;}
 else input=(std::min)(input,d->sourceSea960_41.status==1?20:200);return true;
}
bool TryNativeSourceSea960Instead41(Plant*p,int raw)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=960||!FusionUsesSource41Plant(960)||!Host(p)||d->sourceSea960_41.status!=2)return false;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return true;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!zd||!z->mMindControlled||zd->beforeDying||GetNativeFusionZombieStatus(z)==1)continue;
  if(CanApplyNativeSourceTypedDamage41(z,4,raw,960,false))(void)ApplyNativeSourceTypedDamage41(z,4,raw,960,false);return true;}
 return false;
}
bool IsNativeSourceSeaMelee5Plant41(const Plant*p){return SeaMelee5Plant41(p);}
bool RestoreNativeSourceSeaMelee5Clock41(Plant*p)
{if(!SeaMelee5Plant41(p)||!Host(p)||p->mDead)return false;auto&s=GetNativePlantData(p)->sourceAttack41;s.countdown=s.interval;return true;}
bool InvokeNativeSourcePassionFruit235Super41(Plant*p,Projectile*&returned)
{returned=nullptr;if(!SeaMelee5Bindings41(p)||GetNativePlantData(p)->kind!=235)return false;returned=SeaMelee5Shoot41(p,false,true);return true;}
bool GetNativeSourceSea960Stem41(const Plant*p,float&x,float&y,int&row)
{if(!SeaMelee5Plant41(p)||GetNativePlantData(p)->kind!=960)return false;row=GetNativePlantData(p)->sourceSea960_41.stemSortingRow;return Sea960Stem41(p,x,y);}
bool GetNativeSourceSeaMelee5Pose41(const Plant*p,unsigned layer,SourceAttackTimelinePose41&out,bool&additive,float&weight)
{
 const auto*d=GetNativePlantData(p);if(!d||!SeaMelee5Plant41(p)||layer>2||layer&&d->kind!=960)return false;
 const auto*profile=layer==1?&SourceSeaMelee5_41::g960sProfile:layer==2?&SourceSeaMelee5_41::g960kProfile:FindSourceSeaMelee5_41Profile(d->kind);
 SourceAttackTimeline41 t;uint32_t events=0;if(!ReadNativeSourcePlantGraph41State(p,*profile,t,events)||!SourcePlantGraph41TimelineValid(*profile,t,events,!layer&&d->kind!=1467))return false;
 FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,*profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&time){const auto&clip=profile->graph->states[SourcePlantGraph41Index(*profile,phase)];state=clip.nullMotion?nullptr:clip.nativeTrack;
  const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));time=state&&rate>0?float((double(loops)*clip.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);additive=profile->additive;weight=1;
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
  // Source1303 remains held; do not substitute another sea mushroom.
  case 960:done=EatNativeSourceSea960_41(p,5);break;
  case 1303:return NativeSourceSeaFeed41Result::Refused;
  default:continue;}
  return done?NativeSourceSeaFeed41Result::Matched:NativeSourceSeaFeed41Result::Refused;
 }
 return NativeSourceSeaFeed41Result::None;
}
