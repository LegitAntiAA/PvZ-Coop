// IFVIronPuff5DE7C0..5E04E0. Included after the genuine Shooter33/Sniper cores.
namespace IFVIronPuff942Native41 {
bool Owned(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==942&&FusionUsesSource41Plant(942);}
bool Playing(const Plant*p){return p&&Host(p)&&!p->mDead&&p->mIsOnBoard&&!p->mBoard->mPaused&&!p->mBoard->mTimeStopCounter&&p->mApp->mGameScene==SCENE_PLAYING&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
SourceIFVIronPuff942Ref41 Capture(Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&d?SourceIFVIronPuff942Ref41{z->mNetId,d->instanceToken}:SourceIFVIronPuff942Ref41{};}
Zombie* Resolve(Board*b,SourceIFVIronPuff942Ref41 ref)
{if(!ref.id||!ref.token)return nullptr;Zombie*z=nullptr;while(b->IterateZombies(z)){const auto*d=GetNativeSourceZombieData(z);if(z&&!z->mDead&&d&&z->mNetId==ref.id&&d->instanceToken==ref.token)return z;}return nullptr;}
bool Check(Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||z->mMindControlled||d->beforeDying)return false;
 const int status=GetNativeFusionZombieStatus(z);if(status==1||status==12||status==21||status==23||status==24||status==44)return false;
 float x=0,y=0;bool enabled=false;return QueryNativeSourceZombieColCenter41(z,x,y,enabled)&&enabled;
}
bool Shadow(const Plant*p,float&x,float&y){return GetNativeSourcePlantNodePoint(p,"Shadow",x,y);}
bool CheckAir(Plant*p,Zombie*z)
{
 if(!z||z->mDead||z->mMindControlled||z->mRow!=p->mRow||GetNativeFusionZombieStatus(z)!=10)return false;
 float x=0,y=0,zx=0,zy=0,cx=0,cy=0;bool enabled=false;
 if(!Shadow(p,x,y)||!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy)||!QueryNativeSourceZombieColCenter41(z,cx,cy,enabled)||!enabled)return false;
 const float right=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85f*float(kFusionBasePixelsX);
 return zx>x&&zx<right;
}
bool PultSearch(Plant*p)
{
 float x=0,y=0;if(!Shadow(p,x,y))return false;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead||z->mMindControlled||z->mRow!=p->mRow||GetNativeFusionZombieStatus(z)!=10)continue;
  float zx=0,zy=0;if(GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy)&&zx>x)return true;}return false;
}
Zombie* Search(Plant*p,bool air)
{
 float x=0,y=0;if(!Shadow(p,x,y))return nullptr;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 Zombie*best=nullptr;double least=(std::numeric_limits<double>::max)();
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!(air?CheckAir(p,z):Check(z)))continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))continue;const double dx=(zx-x)/kFusionBasePixelsX,dy=(zy-y)/GetNativeFusionPixelsY(p->mBoard),distance=air?std::abs(dx):std::hypot(dx,dy);
  if(distance<least){least=distance;best=z;}}
 return best;
}
void SniperSearch(Plant*p)
{auto*z=Search(p,false);GetNativePlantData(p)->sourceIFVIronPuff942_41.sniper=Capture(z);p->mTargetZombieID=z?p->mBoard->ZombieGetID(z):ZOMBIEID_NULL;}
bool Bindings(Plant*p)
{
 if(!Owned(p)||!Host(p)||p->mDead||!p->mIsOnBoard||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;float x=0,y=0;
 for(auto path:{"Shadow","Shoot","Puff2/gun_lower /SniperShoot","Puff3/Pult/Shoot_1","Puff3/Pult","heart"})if(!GetNativeSourcePlantNodePoint(p,path,x,y))return false;
 return EnsureNativeProjectileVisuals(p->mBoard,90)&&EnsureNativeProjectileVisuals(p->mBoard,116)&&EnsureNativeSourceEffect269(p->mBoard,18)&&
  LawnNet::NetSourceSound284Ready(p->mApp,3)&&LawnNet::NetSourceSound284Ready(p->mApp,4)&&LawnNet::NetSourceSound284Ready(p->mApp,40);
}
bool Pierce(Plant*p,float targetX,float targetY,int count,int raw,int type)
{
 if(count==0)return true;Shooter33Owner41 owner(p);float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Puff2/gun_lower /SniperShoot",x,y))return false;
 const double dx=(targetX-x)/kFusionBasePixelsX,dy=-(targetY-y)/GetNativeFusionPixelsY(owner.key.board),length=std::hypot(dx,dy);
 // FromTo5DEEE0 is a render-only LineRenderer with its own electric_repeat
 // material. Its retained resource/parameters are explicit cosmetic debt.
 std::vector<SniperLeavesRayHit41> hits;if(!SniperLeavesRay41(owner.key.board,x,y,dx,dy,hits))return false;
 for(auto hit:hits){if(hit.distance>50)break;p=owner.P();if(!p)return true;auto*z=ResolveNativePoisonRecipient41(hit.recipient);if(!Check(z))continue;
  const int row=z->mRow;if(!CanApplyNativeSourceTypedDamage41(z,type,raw,942,false))return false;
  (void)ApplyNativeSourceTypedDamage41(z,type,raw,942,false);if(!owner.World())return true;
  const float hx=length?x+float(dx/length*hit.distance*kFusionBasePixelsX):x,hy=length?y-float(dy/length*hit.distance*GetNativeFusionPixelsY(owner.key.board)):y;
  (void)SpawnNativeSourceEffect269(owner.key.board,18,hx,hy,Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,row,0),true);
  count=SniperLeavesI32_41(uint32_t(count)-1u);if(count==0)break;
 }return true;
}
bool Shoot2(Plant*p)
{
 Shooter33Owner41 owner(p);auto*d=GetNativePlantData(p);auto*z=Resolve(owner.key.board,d->sourceIFVIronPuff942_41.sniper);
 const auto*zd=GetNativeSourceZombieData(z);
 if(!z||z->mMindControlled||zd->beforeDying||GetNativeFusionZombieStatus(z)==1){SniperSearch(p);z=Resolve(owner.key.board,GetNativePlantData(p)->sourceIFVIronPuff942_41.sniper);}
 if(!z)return true;float x=0,y=0;bool enabled=false;if(!QueryNativeSourceZombieColCenter41(z,x,y,enabled))return false;const int row=z->mRow;
 (void)SpawnNativeSourceEffect269(owner.key.board,18,x,y,Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,row,0),true);
 p=owner.P();if(!p)return true;d=GetNativePlantData(p);d->sourceAttributeCount41=SniperLeavesI32_41(uint32_t(d->sourceAttributeCount41)+1u);
 const bool critical=d->sourceAttributeCount41>=6;if(critical)d->sourceAttributeCount41=0;
 const int type=critical?14:4,raw=critical?1000000:SniperLeavesI32_41(uint32_t(d->sourceAttack41.damage)*5u);
 if(!CanApplyNativeSourceTypedDamage41(z,type,raw,942,false))return false;
 (void)ApplyNativeSourceTypedDamage41(z,type,raw,942,false);p=owner.P();if(!p)return true;d=GetNativePlantData(p);
 // Direct hit precedes the fresh damage/level reads used by the ray.
 if(!Pierce(p,x,y,d->sourceShootingLevel41,critical?1000000:SniperLeavesI32_41(uint32_t(d->sourceAttack41.damage)*5u),type))return false;
 if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,40,.2f,1.f);return true;
}
bool Shoot(Plant*p,unsigned channel,Projectile*&returned)
{
 returned=nullptr;if(channel==2)return Shoot2(p);float x=0,y=0;int raw=0;
 if(!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,channel==3?"Puff3/Pult/Shoot_1":"Shoot",x,y))return false;
 Shooter33Owner41 owner(p);
 if(channel==3)returned=CreateNativeSourceIronPeaAir116_41(p,x,y,GetNativePlantData(p)->sourceIFVIronPuff942_41.pultRadians,SniperLeavesI32_41(uint32_t(raw)*3u));
 else returned=CreateNativeSourceIFVIronPuff942Pea90_41(p,x,y,raw);
 if(!returned)return false;if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return true;
}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{Projectile*q=nullptr;switch(event){case FusionSourceGraph313Event::PlantAnimShoot41:return InvokeNativeSourceIFVIronPuff942Shoot41(p,1,true,q);case FusionSourceGraph313Event::PlantAnimShoot2_41:return InvokeNativeSourceIFVIronPuff942Shoot41(p,2,false,q);case FusionSourceGraph313Event::PlantAnimShoot3_41:return InvokeNativeSourceIFVIronPuff942Shoot41(p,3,false,q);default:return false;}}
void PultUpdate(Plant*p,float delta)
{
 auto&s=GetNativePlantData(p)->sourceIFVIronPuff942_41;auto*z=Resolve(p->mBoard,s.pult);
 if(!z){s.pult=Capture(Search(p,true));z=Resolve(p->mBoard,s.pult);}else if(!CheckAir(p,z)){s.pult={};z=nullptr;}
 if(!z)return;float x=0,y=0,zx=0,zy=0;bool enabled=false;if(!GetNativeSourcePlantNodePoint(p,"Puff3/Pult",x,y)||!QueryNativeSourceZombieColCenter41(z,zx,zy,enabled))return;
 float angle=std::atan2(float(-(zy-y)/GetNativeFusionPixelsY(p->mBoard)),float((zx-x)/kFusionBasePixelsX));if(angle<0)angle+=6.28318530718f;
 angle=(std::clamp)(angle,0.f,.7853981634f);s.pultRadians+=(angle-s.pultRadians)*(std::clamp)(delta*7.f,0.f,1.f);
}
}
bool IsNativeSourceIFVIronPuff942_41(const Plant*p){return IFVIronPuff942Native41::Owned(p);}
Projectile* CreateNativeSourceIFVIronPuff942Pea90_41(Plant*p,float x,float y,int raw)
{
 if(!IFVIronPuff942Native41::Owned(p)||!Host(p)||p->mDead||!p->mIsOnBoard||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!std::isfinite(x)||!std::isfinite(y)||raw<0)return nullptr;
 auto*b=p->mBoard;if(b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return nullptr;NativeProjectileData shot;shot.kind=90;shot.damage=raw;
 if(!PrepareNativeProjectileSource41(shot,942,0)||!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,MOTION_STRAIGHT)||!EnsureNativeProjectileVisuals(b,90))return nullptr;
 auto*q=b->AddProjectile(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,p->mRow,0),p->mRow,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=MOTION_STRAIGHT;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelY=q->mVelZ=q->mAccZ=q->mRotation=q->mRotationSpeed=0;
 q->mVelX=float(.06*kFusionBasePixelsX);q->mShadowY=y;q->mProjectileAge=q->mNumPierced=0;q->mTargetZombieID=ZOMBIEID_NULL;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 // SetBullet(...,null): no producer/fromPlant binding or captured-attack flag.
 if(!AttachNativeProjectile(b,q,shot)){q->Die();return nullptr;}return q;
}
bool InitializeNativeSourceIFVIronPuff942_41(Plant*p)
{
 using namespace IFVIronPuff942Native41;if(!Bindings(p))return false;auto*d=GetNativePlantData(p);if(d->sourceIFVIronPuff942_41.ready)return true;
 const float speed=RandRangeFloat(.9f,1.1f),sniper=RandRangeFloat(.5f,3.f),pult=RandRangeFloat(.5f,3.f);(void)RandRangeFloat(.9f,1.1f);
 SourcePlantAttack41State attack;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::Shooter,80,1.f,RandRangeFloat(.2f,.8f),attack))return false;
 attack.timeline.ready=true;attack.timeline.phase=SourceAttackPhase41::ShooterEmpty;d->sourceAttack41=std::move(attack);
 d->sourceIFVIronPuff942_41={};auto&s=d->sourceIFVIronPuff942_41;s.ready=true;s.sniperCountdown=sniper;s.pultCountdown=pult;
 // Actual prefab quaternion z=.76787245,w=.64060277, not an idle zero.
 s.pultRadians=2.f*std::atan2(.76787245f,.64060277f);
 for(auto&t:s.side){t.ready=true;t.phase=SourceAttackPhase41::ShooterEmpty;}
 d->animationSpeed=speed;d->idleSeconds=0;d->shootSeconds=-1;d->batchShotCount=d->batchMode=d->batchRageTicks=d->batchBagCount=0;d->sourceAttributeCount41=0;d->sourceAttribute41={};
 p->mTargetZombieID=ZOMBIEID_NULL;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool InvokeNativeSourceIFVIronPuff942Shoot41(Plant*p,unsigned channel,bool animation,Projectile*&returned)
{
 returned=nullptr;if(channel<1||channel>3||!IFVIronPuff942Native41::Bindings(p))return false;Shooter33Owner41 owner(p);
 if(animation&&channel==1){if(!DispatchNativeSourcePlantOnShoot41(p))return false;p=owner.P();if(!p)return true;}
 return IFVIronPuff942Native41::Shoot(p,channel,returned);
}
bool UpdateNativeSourceIFVIronPuff942_41(Plant*p)
{
 using namespace IFVIronPuff942Native41;if(!Owned(p))return false;if(!Playing(p))return true;Shooter33Owner41 owner(p);if(!StepNativeSourceAttack41(p,.01f,1.f,false))return true;
 p=owner.P();if(!p)return true;auto*d=GetNativePlantData(p);if(!d->sourceIFVIronPuff942_41.ready)return true;
 const bool active=NativeSourcePlantActiveOrdinary41(p)&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;
 if(active){
  if(!(owner.key.board->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
   if(direct){Projectile*q=nullptr;(void)InvokeNativeSourceIFVIronPuff942Shoot41(p,1,true,q);}p=owner.P();if(!p)return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
  d->sourceAttack41.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
  if(d->sourceAttack41.countdown<0){d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);if(Shooter33BaseShootable41(p))d->sourceAttack41.timeline.shootQueued=true;}
 }
 // The derived Update tests Animator.speed, independently of getActive and
 // attackSpeedAdder. Its cached sniper target is not base SearchZombie's result.
 if(NativeSourcePlantAnimatorStopped36341(p)||d->animationSpeed==0)return true;
 {const float step=.01f*GetNativeSourceAttackSpeedFactor41(p);auto&s=d->sourceIFVIronPuff942_41;
  s.sniperCountdown-=step;if(s.sniperCountdown<0){s.sniperCountdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f)*3.f;if(Resolve(owner.key.board,s.sniper))s.side[0].shootQueued=true;}
  s.pultCountdown-=step;if(s.pultCountdown<0){s.pultCountdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f)*2.f;if(PultSearch(p))s.side[1].shootQueued=true;}
  PultUpdate(p,.01f);auto*z=Resolve(owner.key.board,s.sniper);
  if(Check(z)){float x=0,y=0;bool enabled=false;if(QueryNativeSourceZombieColCenter41(z,x,y,enabled)){std::array<float,6>root;if(!GetNativeSourcePlantNodeTransform(p,"",root))return true;const double det=double(root[0])*root[3]-double(root[1])*root[2];if(!std::isfinite(det)||det==0)return true;const double dx=x-root[4],dy=y-root[5];s.heartActive=true;s.heartX=float((root[3]*dx-root[2]*dy)/det);s.heartY=float((-root[1]*dx+root[0]*dy)/det);s.heartRow=uint8_t(z->mRow);s.heartOrder=SniperLeavesI32_41(uint32_t(z->mRenderOrder)+1u);}}
  else{s.heartActive=false;SniperSearch(p);}
 }
 d->idleSeconds+=.01f*d->animationSpeed;
 const SourcePlantGraph41Profile*layers[]={&SourceIFVIronPuff942Graph41::profiles[0],&SourceIFVIronPuff942Graph41::profiles[1],&SourceIFVIronPuff942Graph41::profiles[2]};const bool secondary[]={false,false,false};
 (void)AdvanceNativeSourcePlantGraphs41(owner.key,layers,3,.01f,secondary,Event);return true;
}
// Each side has its own real parameter; the shared graph driver consumes the
// Animator trigger union after all three layers. Its main queue is not aliased.
bool ReadNativeSourceIFV942SideInput2_41(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!d||!IsNativeSourceIFVIronPuff942_41(p))return false;input.triggers=d->sourceIFVIronPuff942_41.side[0].shootQueued?FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot2):FusionSourceGraph313TriggerMask{};return true;}
bool ReadNativeSourceIFV942SideInput3_41(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!d||!IsNativeSourceIFVIronPuff942_41(p))return false;input.triggers=d->sourceIFVIronPuff942_41.side[1].shootQueued?FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantShoot3_41):FusionSourceGraph313TriggerMask{};return true;}
bool ConsumeNativeSourceIFV942Side2_41(Plant*p,FusionSourceGraph313TriggerMask consumed)
{if(!IsNativeSourceIFVIronPuff942_41(p))return false;if(consumed&FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot2))GetNativePlantData(p)->sourceIFVIronPuff942_41.side[0].shootQueued=false;return true;}
bool ConsumeNativeSourceIFV942Side3_41(Plant*p,FusionSourceGraph313TriggerMask consumed)
{if(!IsNativeSourceIFVIronPuff942_41(p))return false;if(consumed&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantShoot3_41))GetNativePlantData(p)->sourceIFVIronPuff942_41.side[1].shootQueued=false;return true;}
bool ReadNativeSourceIFV942Side2_41(const Plant*p,SourceAttackTimeline41&t,uint32_t&e){const auto*d=GetNativePlantData(p);if(!d||!IsNativeSourceIFVIronPuff942_41(p))return false;t=d->sourceIFVIronPuff942_41.side[0];e=d->sourceIFVIronPuff942_41.events[0];return true;}
bool WriteNativeSourceIFV942Side2_41(Plant*p,const SourceAttackTimeline41&t,uint32_t e){auto*d=GetNativePlantData(p);if(!d||!IsNativeSourceIFVIronPuff942_41(p))return false;d->sourceIFVIronPuff942_41.side[0]=t;d->sourceIFVIronPuff942_41.events[0]=e;return true;}
bool ReadNativeSourceIFV942Side3_41(const Plant*p,SourceAttackTimeline41&t,uint32_t&e){const auto*d=GetNativePlantData(p);if(!d||!IsNativeSourceIFVIronPuff942_41(p))return false;t=d->sourceIFVIronPuff942_41.side[1];e=d->sourceIFVIronPuff942_41.events[1];return true;}
bool WriteNativeSourceIFV942Side3_41(Plant*p,const SourceAttackTimeline41&t,uint32_t e){auto*d=GetNativePlantData(p);if(!d||!IsNativeSourceIFVIronPuff942_41(p))return false;d->sourceIFVIronPuff942_41.side[1]=t;d->sourceIFVIronPuff942_41.events[1]=e;return true;}
bool GetNativeSourceIFVIronPuff942Pose41(const Plant*p,unsigned layer,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!d||!IsNativeSourceIFVIronPuff942_41(p)||layer>2)return false;const auto&profile=SourceIFVIronPuff942Graph41::profiles[layer];
 const auto&t=layer?d->sourceIFVIronPuff942_41.side[layer-1]:d->sourceAttack41.timeline;const uint32_t events=layer?d->sourceIFVIronPuff942_41.events[layer-1]:d->batchShotCount;
 if(!SourcePlantGraph41TimelineValid(profile,t,events,false))return false;FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=clip.nullMotion?nullptr:clip.nativeTrack;const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));time=name&&rate>0?float((double(loops)*clip.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
